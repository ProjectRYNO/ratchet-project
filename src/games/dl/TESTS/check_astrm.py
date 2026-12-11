#!/usr/bin/env python3
"""Verify compiled ASTRM definitions and every retail byte in both modules."""
import argparse
import hashlib
import json
from pathlib import Path

import yaml
from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parents[1]
MODULES = {
	'game/astrm/ee/src/astrm': (0x004393d0, 0x004395c0),
	'game/astrm/ee/src/gadgetcache': (0x004395c0, 0x00439ddc),
}
DEBRIS = {'func_004393F8', 'func_004394A0'}
GLOBALS = {
	'g_astrmmgr': 0x00206dc0,
	'g_s_astrm_callbacks': 0x002298a0,
	'g_s_gc_mgr': 0x0020b9c0,
	'g_s_gc_wad': 0x0020ba10,
	'MobyClassPtrs': 0x00242c00,
}


def loaded(elf, start, end):
	for segment in elf.iter_segments():
		base = segment['p_vaddr']
		if segment['p_type'] == 'PT_LOAD' and base <= start and end <= base + segment['p_filesz']:
			return segment.data()[start - base:end - base]
	raise AssertionError('range is not backed by loaded bytes: %#x..%#x' % (start, end))


def definition(elf, name):
	symbols = elf.get_section_by_name('.symtab').get_symbol_by_name(name) or []
	defined = [symbol for symbol in symbols if isinstance(symbol['st_shndx'], int)]
	assert len(defined) == 1, 'missing/ambiguous compiled definition: ' + name
	return defined[0]


def main():
	parser = argparse.ArgumentParser(description=__doc__)
	parser.add_argument('original', type=Path)
	parser.add_argument('rebuilt', type=Path)
	parser.add_argument('object_root', type=Path, help='snapshot build/code')
	parser.add_argument('--report', type=Path)
	args = parser.parse_args()
	manifest = yaml.safe_load((ROOT / 'config/decompiled_functions.yaml').read_text())
	rows = []
	with args.original.open('rb') as original_file, args.rebuilt.open('rb') as rebuilt_file:
		original, rebuilt = ELFFile(original_file), ELFFile(rebuilt_file)
		for name, address in GLOBALS.items():
			symbols = rebuilt.get_section_by_name('.symtab').get_symbol_by_name(name) or []
			assert any(symbol['st_value'] == address for symbol in symbols), 'global moved/missing: ' + name
		for owner, (start, end) in MODULES.items():
			before, after = loaded(original, start, end), loaded(rebuilt, start, end)
			assert before == after, '%s: %d differing bytes' % (owner, sum(a != b for a, b in zip(before, after)))
			compiled_object = args.object_root / (owner + '.cpp.o')
			with compiled_object.open('rb') as object_file:
				obj = ELFFile(object_file)
				for slot in manifest['objects'][owner]['slots']:
					name = slot['section'][len('.game_'):]
					if name in DEBRIS:
						assert name not in manifest['functions'], 'debris counted as a function'
						continue
					compiled = name in manifest['functions']
					if compiled:
						assert manifest['functions'][name] == slot['start']
						local, linked = definition(obj, name), definition(rebuilt, name)
						assert linked['st_value'] == slot['start'], 'entry moved: ' + name
						assert obj.get_section(local['st_shndx']).name == slot['section'], 'wrong compiled section: ' + name
						assert local['st_info']['type'] == linked['st_info']['type'] == 'STT_FUNC'
						assert 0 < linked['st_size'] <= slot['end'] - slot['start'], 'slot overflow: ' + name
					rows.append(dict(name=name, source='code/' + owner + '.cpp', address=hex(slot['start']),
						end=hex(slot['end']), compiled=compiled, differing_bytes=0))
	assert len(rows) == 14, 'unexpected real-function inventory'
	compiled = sum(row['compiled'] for row in rows)
	report = dict(compiled_functions=compiled, total_functions=len(rows), retained_functions=len(rows) - compiled,
		module_bytes=sum(end - start for start, end in MODULES.values()), differing_bytes=0,
		debris_entries=len(DEBRIS), functions=rows,
		original_sha256=hashlib.sha256(args.original.read_bytes()).hexdigest(),
		rebuilt_sha256=hashlib.sha256(args.rebuilt.read_bytes()).hexdigest())
	if args.report:
		args.report.parent.mkdir(parents=True, exist_ok=True)
		args.report.write_text(json.dumps(report, indent=2) + '\n')
	print('PASS: ASTRM %d/%d compiled functions byte-exact; all %d module bytes match; %d debris entries excluded' %
		(compiled, len(rows), report['module_bytes'], len(DEBRIS)))


if __name__ == '__main__':
	main()
