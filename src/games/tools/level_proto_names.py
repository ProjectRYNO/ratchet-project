#!/usr/bin/env python3
"""Name a level image's unnamed functions from the prototype's function order.

The prototype debug dump (dlfuncs.txt) lists every source file the prototype linked,
with its functions in order, including level-only files such as guber/RemoteHero.cpp.
Retail level images keep almost the same order. Between two functions the image
already names (anchors), if the number of unnamed functions equals the number of
prototype functions not yet named anywhere in the image, they are named in order.
Gaps that do not count out exactly are left alone. A gap entry with no jump or
branch is debris of a function retail dropped (D21): it keeps its place in the
count but gets no name.

Before that, the image's moby class table names update functions. lvl.vtbl holds
(class, update function, function table) triples ending at class -1, and the
prototype names each class's update UpdateMoby_<class>. A function is named this way
only when its classes give exactly one prototype name.

Names are written to config/levels/names.txt with a comment giving the method and
source file, so they reach every image with the same code. Run after
`make level-split LEVEL=IMAGE`.

  level_proto_names.py IMAGE --proto PATH/TO/dlfuncs.txt [--assets DIR] [--dry-run]
"""
import argparse
import re
import struct
from bisect import bisect_left
from pathlib import Path

import level_names

DL = Path(__file__).resolve().parent.parent / "dl"
FILE = re.compile(r"^// FILE -- (?:X:/rcb/code/stable/)?(.+?)(?:\.cpp|\.c|\.s)?\s*$")
FUNC = re.compile(r"^[A-Za-z_][^;(]*?\b([A-Za-z_$][\w$]*)\s*\([^;]*\)\s*\{")
GLABEL = re.compile(r"^glabel\s+(\S+)")
WORD = re.compile(r"^\s*/\*\s*\w+\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s*\*/")
# splat writes words it cannot disassemble (VU0 macro ops, data) as four .byte values.
BYTES = re.compile(r"^\s*\.byte\s+0x([0-9A-Fa-f]{2}),\s*0x([0-9A-Fa-f]{2}),\s*0x([0-9A-Fa-f]{2}),\s*0x([0-9A-Fa-f]{2})\s*$")


def base_name(name):
	"""The unmangled name boot symbols use: `Update__9LocalHero` -> `Update`."""
	name = re.sub(r"___dupe\d*$", "", name)
	m = re.match(r"^(.+?)__(?=[FCQt0-9])", name)
	return m[1] if m else name


def has_control_flow(words):
	"""Whether any word is a jump or branch (jr, jalr, j, jal, b*, bc0/1/2)."""
	for word in words:
		op = word >> 26
		if op == 0 and (word & 0x3f) in (0x08, 0x09):
			return True
		if op in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17):
			return True
		if op in (0x10, 0x11, 0x12) and (word >> 21) & 0x1f == 0x08:
			return True
	return False


def proto_order(path):
	"""Prototype functions in link order as [(mangled name, base name, file)]."""
	out, current = [], None
	for line in Path(path).read_text(errors="replace").splitlines():
		m = FILE.match(line)
		if m:
			current = m[1]
			continue
		m = FUNC.match(line)
		if m and current and not m[1].startswith(("_GLOBAL_", "__", "_$_")):
			out.append((m[1], base_name(m[1]), current))
	return out


def image_functions(image):
	"""Functions splat found in the image's .text, as sorted [(address, name, words)]."""
	asm = DL / "build" / "levels" / image / "asm"
	funcs = []
	for path in asm.rglob("*.s"):
		# nonmatchings/ holds per-function copies for level sources (level_sources.py asm).
		if "/data/" in path.as_posix() or path.parent.name == "net.text" or "nonmatchings" in path.parts:
			continue
		piece = path.relative_to(asm).with_suffix("").as_posix()
		piece = None if piece.startswith(("unknown/", "text/")) else re.sub(r"_[0-9a-f]{8}$", "", piece)
		name, start, words = None, None, []
		for line in path.read_text().splitlines():
			m = GLABEL.match(line)
			if m:
				if name:
					funcs.append((start, name, words, piece))
				name, start, words = m[1], None, []
				continue
			m = WORD.match(line)
			if m and name:
				if start is None:
					# Any .byte words before the first commented word belong to the function too.
					start = int(m[1], 16) - 4 * len(words)
				words.append(int.from_bytes(bytes.fromhex(m[2]), "little"))
				continue
			m = BYTES.match(line)
			if m and name:
				words.append(int.from_bytes(bytes.fromhex("".join(m.groups())), "little"))
		if name and start is not None:
			funcs.append((start, name, words, piece))
	return sorted(f for f in funcs if f[0] is not None)


def moby_classes(image, assets):
	"""Update function address -> moby classes, from the image's lvl.vtbl."""
	source = level_names.parse_levels()[image][0]
	overlay = level_names.Image(assets / "levels" / source / "code" / "overlay.elf")
	if "lvl.vtbl" not in overlay.sections:
		return {}
	_, size, data = overlay.sections["lvl.vtbl"]
	words = struct.unpack_from(f"<{size // 4}I", data)
	classes = {}
	for i in range(0, len(words) - 2, 3):
		if words[i] == 0xffffffff:
			break
		if words[i + 1]:
			classes.setdefault(words[i + 1], []).append(words[i])
	return classes


def main():
	ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	ap.add_argument("image")
	ap.add_argument("--proto", type=Path, required=True, help="prototype dlfuncs.txt")
	ap.add_argument("--assets", type=Path, default=DL.parent / "assets" / "dl",
		help="extracted assets (levels/<ID>/code/overlay.elf)")
	ap.add_argument("--dry-run", action="store_true")
	args = ap.parse_args()
	proto = proto_order(args.proto)
	by_file, by_base = {}, {}
	for i, (_, base, source) in enumerate(proto):
		by_file.setdefault((base, source), []).append(i)
		by_base.setdefault(base, []).append(i)
	funcs = image_functions(args.image)
	if not funcs:
		raise SystemExit(f"no split assembly for {args.image}; run make level-split LEVEL={args.image}")
	unnamed = re.compile(r"^func_[0-9A-Fa-f]{8}$")
	named = []
	# Moby update functions from the class table. They also anchor the gap filling below.
	used = {name for _, name, _, _ in funcs}
	tabled, conflicts = {}, 0
	for address, classes in moby_classes(args.image, args.assets).items():
		hits = {i for c in classes for i in by_base.get(f"UpdateMoby_{c}", [])}
		if len(hits) != 1:
			continue
		mangled, base, source = proto[hits.pop()]
		tabled[address] = (mangled, source)
	for k, (address, name, words, piece) in enumerate(funcs):
		if address not in tabled:
			continue
		mangled, source = tabled[address]
		if not unnamed.match(name):
			conflicts += base_name(name) != base_name(mangled)
			continue
		if mangled in used:
			continue
		used.add(mangled)
		named.append((address, mangled, f"moby class table, {source}", words))
		funcs[k] = (address, mangled, words, piece)
	print(f"{args.image}: {len(named)} names from the moby class table, "
		f"{len(tabled) - len(named) - conflicts} already named, {conflicts} conflicting")
	# Each pass can anchor gaps the previous one could not count out.
	while True:
		# Anchors: named image functions with exactly one prototype entry of that name in
		# their source file (or in the whole prototype, outside boot files).
		anchors = []
		for k, (_, name, _, piece) in enumerate(funcs):
			if unnamed.match(name):
				continue
			hits = by_file.get((base_name(name), piece), []) if piece else by_base.get(base_name(name), [])
			if len(hits) == 1:
				anchors.append((k, hits[0]))
		matched = {p for _, p in anchors}
		tails, links = [], [None] * len(anchors)
		for j, (_, p) in enumerate(anchors):
			t = bisect_left([anchors[x][1] for x in tails], p)
			links[j] = tails[t - 1] if t else None
			tails[t:t + 1] = [j]
		chain, j = [], tails[-1] if tails else None
		while j is not None:
			chain.append(anchors[j])
			j = links[j]
		chain.reverse()
		found = []
		for (k0, p0), (k1, p1) in zip(chain, chain[1:]):
			gap = funcs[k0 + 1:k1]
			if not gap or not all(unnamed.match(f[1]) for f in gap):
				continue
			names = [proto[p] for p in range(p0 + 1, p1) if p not in matched]
			if len(names) != len(gap):
				continue
			for (address, _, words, _), (mangled, _, source) in zip(gap, names):
				# A fragment with no jump or branch cannot be a function (DECISIONS.md D21):
				# it is what is left of a prototype function retail dropped, so the count
				# still works out, but the name does not belong on it.
				if has_control_flow(words):
					found.append((address, mangled, f"prototype order, {source}", words))
		found = [f for f in found if f[1] not in {n for _, n, _, _ in named}]
		if not found:
			break
		named += found
		place = {a: m for a, m, _, _ in found}
		funcs = [(a, place.get(a, n), w, pc) for a, n, w, pc in funcs]
	found = named
	# A prototype name used twice (static functions in two files) names nothing.
	counts = {}
	for _, name, _, _ in found:
		counts[name] = counts.get(name, 0) + 1
	found = [f for f in found if counts[f[1]] == 1]
	lines = []
	path = DL / "config" / "levels" / "names.txt"
	existing = {l.split()[0] for l in path.read_text().splitlines() if l.strip() and not l.startswith("#")}
	for address, name, source, words in found:
		masked = [level_names.mask(w) for w in words]
		while len(masked) > 2 and masked[-1] == 0 and masked[-2] == 0:
			masked.pop()
		if name in existing:
			continue
		lines.append(f"{name} 0x{4 * len(masked):x} {level_names.digest(masked[:level_names.KEY])} "
			f"{level_names.digest(masked)} at={args.image}:0x{address:08x}  # {source}, first seen in {args.image}")
	print(f"{args.image}: {len(chain)} anchors in prototype order, {len(lines)} new names in all")
	if not args.dry_run and lines:
		with path.open("a", newline="\n") as f:
			f.write("\n".join(lines) + "\n")


if __name__ == "__main__":
	main()
