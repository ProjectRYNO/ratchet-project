"""Audit the retail InitBodyState dispatcher and trace shared case paths."""
import argparse
from collections import Counter, defaultdict
from pathlib import Path
import re
import struct

from elftools.elf.elffile import ELFFile
from check_astrm import loaded

START = 0x5301f8
END = 0x534a14
TABLE = 0x3d42b0
COUNT = 154
DISPATCH = 0x53032c
COMMON = 0x534728


def analyze(elf):
	code = loaded(elf, START, END)
	def word(pc):
		assert START <= pc < END and pc % 4 == 0, hex(pc)
		return struct.unpack_from('<I', code, pc - START)[0]

	# sltiu v0,s0,count and beqz v0,default followed by a table lookup.
	assert word(0x53030c) >> 16 == 0x2e02
	count = word(0x53030c) & 0xffff
	assert count == COUNT
	assert word(0x530310) == 0x10400000 | ((COMMON - 0x530314) // 4)
	assert word(0x530318) >> 16 == 0x3c02 and word(0x530320) >> 16 == 0x2442
	table = ((word(0x530318) & 0xffff) << 16) + signed(word(0x530320))
	assert table == TABLE and word(DISPATCH) == 0x00800008
	data = loaded(elf, table, table + count * 4)
	cases = defaultdict(list)
	for state, (target,) in enumerate(struct.iter_unpack('<I', data)):
		assert DISPATCH + 8 <= target <= COMMON and target % 4 == 0
		cases[target].append(state)
	assert len(cases) == 55

	# Walk both possible outcomes. Count delay slots once per address, including
	# branch-likely slots, which only execute on the taken path.
	def trace(entry):
		pending = [entry]
		visited, slots, calls, exits = set(), set(), set(), set()
		while pending:
			pc = pending.pop()
			if pc in visited:
				continue
			if pc >= COMMON:
				assert pc < END
				exits.add(pc)
				continue
			assert pc >= DISPATCH + 8, hex(pc)
			visited.add(pc)
			w = word(pc)
			op = w >> 26
			if op == 3 or (op == 0 and w & 63 == 9):
				calls.add(pc)
				pending.append(pc + 8)
			elif op == 2:
				pending.append((w & 0x3ffffff) << 2)
			elif op in (1, 4, 5, 6, 7, 20, 21, 22, 23) or w >> 21 == 0x228:
				pending.append(pc + 4 + signed(w) * 4)
				if op != 4 or (w >> 21 & 31) != (w >> 16 & 31):
					pending.append(pc + 8)
			else:
				assert not (op == 0 and w & 63 == 8), hex(pc)
				pending.append(pc + 4)
				continue
			slots.add(pc + 4)
		return visited | slots, calls, exits

	return {entry: (states, *trace(entry)) for entry, states in sorted(cases.items())}


def signed(w):
	return (w & 0x7fff) - (w & 0x8000)


def check_object(obj, result):
	"""Check case grouping and layout separately, before any link relocations."""
	section = obj.get_section_by_name('.game_InitBodyState')
	rodata = obj.get_section_by_name('.rodata')
	relocs = obj.get_section_by_name('.rel.rodata')
	assert section and rodata and relocs, 'expected an unlinked SN InitBodyState object'
	symbols = obj.get_section(relocs['sh_link'])
	offsets = sorted(r['r_offset'] for r in relocs.iter_relocations()
		if r['r_info_type'] == 2 and symbols.get_symbol(r['r_info_sym'])['st_shndx'] ==
		obj.get_section_index(section.name))
	assert len(offsets) == 154 and offsets == list(range(offsets[0], offsets[0] + 616, 4)), 'table relocations'
	entries = struct.unpack_from('<154I', rodata.data(), offsets[0])
	groups = defaultdict(list)
	for index, target in enumerate(entries):
		assert target % 4 == 0 and target < section.data_size, hex(target)
		groups[target].append(index)
	expected = [states for states, *_ in result.values()]
	assert [groups[k] for k in sorted(groups)] == expected, 'handler groups or order differ'
	print(f'All {len(groups)} handler groups appear in retail order')
	mismatches = 0
	for pc, (states, *_) in result.items():
		offset = entries[states[0]]
		delta = offset - (pc - START)
		if delta:
			mismatches += len(states)
			print(f'{pc:06x}  {delta:+4d} bytes  {len(states):2d} entries')
	print(f'{mismatches} of 154 table offsets differ')
	if mismatches:
		raise SystemExit(1)


def check_linked(original, linked, result, details=False):
	"""Compare every byte after relocation, including the default table entries."""
	table_end = TABLE + COUNT * 4
	expected = loaded(original, TABLE, table_end)
	actual = loaded(linked, TABLE, table_end)
	entries = sum(expected[i:i+4] != actual[i:i+4] for i in range(0, len(expected), 4))
	print(f'{entries} of {COUNT} linked table entries differ')

	expected = loaded(original, START, END)
	actual = loaded(linked, START, END)
	# Use contiguous layout ranges. Execution paths can share instructions.
	bounds = [START, *result, END]
	words = 0
	for start, end in zip(bounds, bounds[1:]):
		offsets = [i for i in range(start - START, end - START, 4)
			if expected[i:i+4] != actual[i:i+4]]
		if offsets:
			words += len(offsets)
			print(f'{start:06x}  {len(offsets):4d} words differ  first {START + offsets[0]:06x}')
			if details:
				retail = [struct.unpack_from('<I', expected, i)[0] for i in offsets]
				draft = [struct.unpack_from('<I', actual, i)[0] for i in offsets]
				# Count duplicate words once per occurrence, within this range only.
				common = Counter(retail) & Counter(draft)
				print(f'  {sum(common.values())} differing words also occur at other offsets')
				print('  address   retail    draft')
				for i, old, new in zip(offsets, retail, draft):
					print(f'  {START + i:06x}    {old:08x}  {new:08x}')
	different = sum(a != b for a, b in zip(expected, actual))
	print(f'{words} of {(END - START) // 4} words differ ({different} bytes)')
	if entries or words:
		raise SystemExit(1)


def main():
	parser = argparse.ArgumentParser(description=__doc__)
	parser.add_argument('original', type=Path)
	parser.add_argument('--state', type=lambda s: int(s, 0))
	parser.add_argument('--candidate', type=Path, nargs='+', help='draft and any included case fragments')
	mode = parser.add_mutually_exclusive_group()
	mode.add_argument('--linked', type=Path, help='compare relocated function and table bytes')
	mode.add_argument('--object', type=Path, help='check the unlinked compiler output against retail')
	parser.add_argument('--details', action='store_true', help='show linked instruction words and per-range overlap')
	args = parser.parse_args()
	if args.details and not args.linked:
		parser.error('--details requires --linked')
	with args.original.open('rb') as f:
		original = ELFFile(f)
		result = analyze(original)
		if args.linked:
			with args.linked.open('rb') as other:
				check_linked(original, ELFFile(other), result, args.details)
			return
	if args.object:
		with args.object.open('rb') as f:
			check_object(ELFFile(f), result)
		return
	if args.state is not None and not 0 <= args.state < 154:
		parser.error('state outside dispatch table')
	if args.candidate:
		header = Path(__file__).resolve().parents[1] / 'code/game/guber/HeroInitBodyState.h'
		values = {name: int(value) for name, value in
			re.findall(r'(HERO_STATE_\w+)\s*=\s*(\d+)', header.read_text())}
		labels = []
		for path in args.candidate:
			# Count only top-level state labels. The attack cases include
			# another switch on hero->state with some of the same labels.
			source = re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"', '', path.read_text(), flags=re.S)
			dispatch = re.search(r'\bswitch\s*\(\s*state\s*\)\s*{', source)
			if dispatch:
				source = source[dispatch.end():]
			depth = 0
			for token in re.finditer(r'[{}]|\bcase\s+(0x[\da-fA-F]+|\d+|HERO_STATE_\w+)\s*:', source):
				if token[0] == '{':
					depth += 1
				elif token[0] == '}':
					depth -= 1
					if depth < 0:
						break
				elif depth == 0:
					labels.append(values[token[1]] if token[1].startswith("HERO_STATE_") else int(token[1], 0))
		if len(set(labels)) != len(labels) or any(x >= 154 for x in labels):
			parser.error('duplicate or out-of-range state label')
		remaining = set(range(154)) - set(result[COMMON][0]) - set(labels)
		print(f'{len(labels)} explicit draft labels, {len(remaining)} non-default labels missing')
		result = {pc: (sorted(set(states) & remaining), pcs, calls, exits)
			for pc, (states, pcs, calls, exits) in result.items() if remaining.intersection(states)}
	print('target  bytes  calls  states (hex)  |  common exits')
	for entry, (states, pcs, calls, exits) in result.items():
		if args.state is None or args.state in states:
			print(f'{entry:06x}  {len(pcs)*4:5}  {len(calls):5}  ' +
				' '.join(f'{s:02x}' for s in states) + '  |  ' +
				' '.join(f'{pc:06x}' for pc in sorted(exits)))
	if args.state is not None or args.candidate:
		return
	all_pcs = set().union(*(r[1] for r in result.values()))
	missing = set(range(DISPATCH + 8, COMMON, 4)) - all_pcs
	print(f'{len(result)} targets, {len(result[COMMON][0])} default states, '
		f'{len(all_pcs)*4} reachable switch bytes, {len(missing)} unvisited words')
	if missing:
		print(' '.join(hex(pc) for pc in sorted(missing)))


if __name__ == '__main__':
	main()
