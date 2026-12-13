#!/usr/bin/env python3
"""Verify all Guber retail module bytes and actual compiled definitions, not fallbacks."""
import argparse
import hashlib
import json
import re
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
			assert loaded(original, start, end) == loaded(rebuilt, start, end), owner + ': linked bytes differ'
			module_bytes += end - start
			source = (ROOT / ('code/' + owner + '.cpp')).read_text()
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
					assert local['st_size'] == linked['st_size'] == entry['size'], name + ': function size differs'
					assert obj.get_section(local['st_shndx']).name == '.game_' + name
				rows.append(dict(name=name, module=owner, address=hex(entry['start']), size=hex(entry['size']), status=status, differing_bytes=0))
			if obj is not None:
				object_file.close()
		for owner, bounds in manifest.get('rodata', {}).items():
			for slot in bounds.get('slots', []):
				if not slot['object'].startswith('game/guber/'):
					continue
				start, end = slot['start'], slot['end']
				assert loaded(original, start, end) == loaded(rebuilt, start, end), slot['section'] + ': data differs'
				with (args.object_root / (slot['object'] + '.cpp.o')).open('rb') as table_file:
					table_obj = ELFFile(table_file)
					section = table_obj.get_section_by_name(slot['section'])
					assert section is not None and section['sh_size'] == end - start, 'missing/incorrect compiled table'
				tables.append(dict(section=slot['section'], start=hex(start), end=hex(end), differing_bytes=0))
	# Vehicle's old 0x53e118 slot contains an epilogue and GB_VehicleCheckBadHotSpot.
	assert [(r['address'], r['size']) for r in rows if r['name'] in
		('func_0053E118', 'GB_VehicleCheckBadHotSpot')] == [('0x53e118', '0x8'), ('0x53e120', '0x38')]
	assert len(rows) == 472, 'retail inventory changed: review ownership/boundaries explicitly'
	compiled = sum(row['status'] == 'compiled' for row in rows)
	debris = sum(row['status'] == 'debris' for row in rows)
	report = dict(compiled_functions=compiled, total_entries=len(rows), classified_debris=debris,
		retained_assembly_entries=len(rows)-compiled-debris, module_bytes=module_bytes, differing_bytes=0, compiled_tables=tables,
		original_sha256=hashlib.sha256(args.original.read_bytes()).hexdigest(),
		rebuilt_sha256=hashlib.sha256(args.rebuilt.read_bytes()).hexdigest(), entries=rows)
	if args.report:
		args.report.write_text(json.dumps(report, indent=2) + '\n')
	print('PASS: %d compiled Guber functions; all %d module bytes match retail; %d classified debris entries' % (compiled, module_bytes, debris))


if __name__ == '__main__':
	main()
