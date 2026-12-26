#!/usr/bin/env python3
"""Verify all Guber retail module bytes and actual compiled definitions, not fallbacks."""
import argparse
import hashlib
import json
import re
import struct
from pathlib import Path
import yaml
from elftools.elf.elffile import ELFFile
from check_astrm import loaded

ROOT = Path(__file__).resolve().parents[1]


def defined_symbols(elf):
	symbols = {}
	for symbol in elf.get_section_by_name('.symtab').iter_symbols():
		if isinstance(symbol['st_shndx'], int):
			symbols.setdefault(symbol.name, []).append(symbol)
	return symbols


def definition(symbols, name):
	matches = symbols.get(name, [])
	assert len(matches) == 1, 'missing/ambiguous compiled definition: ' + name
	return matches[0]


def main():
	parser = argparse.ArgumentParser(description=__doc__)
	parser.add_argument('original', type=Path)
	parser.add_argument('rebuilt', type=Path)
	parser.add_argument('object_root', type=Path)
	parser.add_argument('--report', type=Path)
	args = parser.parse_args()
	inventory = json.loads((ROOT / 'TESTS/guber_inventory.json').read_text())
	manifest = yaml.safe_load((ROOT / 'config/decompiled_functions.yaml').read_text())
	rows = []
	module_bytes = 0
	tables = []
	with args.original.open('rb') as original_file, args.rebuilt.open('rb') as rebuilt_file:
		original, rebuilt = ELFFile(original_file), ELFFile(rebuilt_file)
		linked_symbols = defined_symbols(rebuilt)
		for module in inventory:
			owner = 'game/guber/' + module['module']
			start, end = module['start'], module['end']
			expected, actual = loaded(original, start, end), loaded(rebuilt, start, end)
			assert len(expected) == len(actual) == end - start, owner + ': truncated module'
			changed = {start + i for i, (x, y) in enumerate(zip(expected, actual)) if x != y}
			module_bytes += end - start
			source = (ROOT / ('code/' + owner + '.cpp')).read_text()
			# A disabled draft and its fallback share one retail entry.
			for guard in re.findall(r'^#ifdef (GUBER_DRAFT_\w+)$', source, re.M):
				if re.search(r'^#define ' + guard + r'\b', source, re.M):
					source = re.sub(r'^#else // ' + guard + r'\nINCLUDE_ASM\([^\n]+\);\n#endif', '', source, flags=re.M)
				else:
					source = re.sub(r'^#ifdef ' + guard + r'\n.*?^#else // ' + guard + r'\n', '', source, flags=re.M | re.S)
			compiled = set(re.findall(r'GAME_SECTION\((\w+)\)', source))
			debris = set(re.findall(r'JUNK_ASM\((\w+),', source))
			retained = set(re.findall(r'INCLUDE_ASM\([^,]+,\s*(\w+)\)', source))
			names = {item['name'] for item in module['entries']}
			assert names == compiled | debris | retained, owner + ': inventory/source differ'
			assert not (compiled & debris or compiled & retained or debris & retained)
			obj = None
			if compiled:
				object_file = (args.object_root / (owner + '.cpp.o')).open('rb')
				obj = ELFFile(object_file)
				object_symbols = defined_symbols(obj)
			for entry in module['entries']:
				name = entry['name']
				status = 'compiled' if name in compiled else 'debris' if name in debris else 'assembly'
				assert (name in manifest['functions']) == (status == 'compiled'), name + ': registration differs'
				if status == 'compiled':
					local, linked = definition(object_symbols, name), definition(linked_symbols, name)
					assert manifest['functions'][name] == linked['st_value'] == entry['start'], name + ': entry moved'
					assert local['st_info']['type'] == linked['st_info']['type'] == 'STT_FUNC'
					assert 0 < local['st_size'] == linked['st_size'] <= entry['size'], name + ': function exceeds slot or size differs between object and ELF'
					assert obj.get_section(local['st_shndx']).name == '.game_' + name
				delta = changed.intersection(range(entry['start'], entry['start'] + entry['size']))
				assert not delta or status == 'compiled', name + ': retained bytes differ'
				changed.difference_update(delta)
				rows.append(dict(name=name, module=owner, address=hex(entry['start']), size=hex(entry['size']), status=status,
					compiled_size=linked['st_size'] if status == 'compiled' else None,
					differing_words=len({address // 4 for address in delta}), differing_bytes=len(delta)))
			assert not changed, owner + ': bytes outside entries differ'
			if obj is not None:
				object_file.close()
		for owner, bounds in manifest.get('rodata', {}).items():
			for slot in bounds.get('slots', []):
				if not slot['object'].startswith('game/guber/'):
					continue
				start, end = slot['start'], slot['end']
				before, after = loaded(original, start, end), loaded(rebuilt, start, end)
				assert len(before) == len(after) == end - start
				if before != after:
					assert slot['function'] in ('DoBehavior', 'Transitions'), slot['section'] + ': data differs'
					target = definition(linked_symbols, slot['function'])
					lo = target['st_value']
					hi = lo + target['st_size']
					old, new = (struct.unpack('<154I', data) for data in (before, after))
					assert all(lo <= addr < hi and addr % 4 == 0 for addr in new), 'invalid switch destination'
					assert [old.index(addr) for addr in old] == [new.index(addr) for addr in new], 'switch state grouping changed'
				with (args.object_root / (slot['object'] + '.cpp.o')).open('rb') as table_file:
					table_obj = ELFFile(table_file)
					section = table_obj.get_section_by_name(slot['section'])
					assert section is not None and section['sh_size'] == end - start, 'missing/incorrect compiled table'
				tables.append(dict(section=slot['section'], start=hex(start), end=hex(end), differing_bytes=sum(a != b for a, b in zip(before, after))))
	# Vehicle's old 0x53e118 slot contains an epilogue and GB_VehicleCheckBadHotSpot.
	assert [(r['address'], r['size']) for r in rows if r['name'] in
		('func_0053E118', 'GB_VehicleCheckBadHotSpot')] == [('0x53e118', '0x8'), ('0x53e120', '0x38')]
	assert [(r['address'], r['size']) for r in rows if r['name'] in
		('func_00526518', 'mpFPSCam_NetTargeting')] == [('0x526518', '0x8'), ('0x526520', '0x814')]
	assert len(rows) == 473, 'retail inventory changed: review ownership/boundaries explicitly'
	compiled = sum(row['status'] == 'compiled' for row in rows)
	debris = sum(row['status'] == 'debris' for row in rows)
	differences = sum(row['differing_bytes'] for row in rows)
	table_differences = sum(table['differing_bytes'] for table in tables)
	size_changes = [row['name'] for row in rows if row['compiled_size'] and row['compiled_size'] != int(row['size'], 16)]
	# D29 uses same-offset instruction words. Simple functions must additionally be exact.
	below_98 = []
	for row in rows:
		if row['status'] != 'compiled':
			continue
		size = int(row['size'], 16)
		delta = row['differing_bytes']
		row['byte_match_percent'] = 100 * (size - delta) / size
		assert size > 0 and size % 4 == 0
		words = size // 4
		row['word_match_percent'] = 100 * (words - row['differing_words']) / words
		row['words_needed_for_98'] = max(0, row['differing_words'] - words // 50)
		if row['words_needed_for_98']:
			below_98.append(row['name'])
	report = dict(table_differing_bytes=table_differences, size_changes=size_changes, compiled_functions=compiled, total_entries=len(rows), classified_debris=debris,
		functions_below_98_percent=below_98,
		retained_assembly_entries=len(rows)-compiled-debris, module_bytes=module_bytes, differing_bytes=differences, compiled_tables=tables,
		original_sha256=hashlib.sha256(args.original.read_bytes()).hexdigest(),
		rebuilt_sha256=hashlib.sha256(args.rebuilt.read_bytes()).hexdigest(), entries=rows)
	if args.report:
		args.report.write_text(json.dumps(report, indent=2) + '\n')
	if differences or table_differences or size_changes:
		if size_changes:
			print('Compiled sizes differ: ' + ', '.join(size_changes))
		if table_differences:
			print('%d differing table bytes' % table_differences)
		for row in rows:
			if row['differing_bytes']:
				print('%s: %d differing words, %d differing bytes, %.3f%% word match, %d words needed for 98%%' % (
					row['name'], row['differing_words'], row['differing_bytes'], row['word_match_percent'], row['words_needed_for_98']))
		raise SystemExit('NONMATCH: %d Guber bytes differ from retail' % differences)
	print('PASS: %d compiled Guber functions; all %d module bytes match retail; %d classified debris entries' % (compiled, module_bytes, debris))


if __name__ == '__main__':
	main()
