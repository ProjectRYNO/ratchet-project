#!/usr/bin/env python3
"""Carry Deadlocked function names from the boot ELF into a level code image.

Each level overlay is the game relinked at new addresses, so a function keeps its
instructions while its addresses change. Words are compared with every address
field masked: jal/j targets, lui, and the immediate of addiu, ori and loads/stores
whose base is neither $zero nor $sp.

The master name list is the boot ELF's symbol files plus config/levels/names.txt,
which holds names first found in a level image (boot has no copy to match by).

  level_names.py apply IMAGE     write config/levels/IMAGE/symbols_*.txt
  level_names.py record IMAGE NAME ADDRESS SIZE [--only IMAGES]
                                 add a level-only function to names.txt

A names.txt entry names every image's single copy of its code. Where an image holds
several copies, only the image and address in the entry's at= field is named.
"""
import argparse
import hashlib
import re
import struct
from bisect import bisect_left
from pathlib import Path

DL = Path(__file__).resolve().parent.parent / "dl"
CONFIG = DL / "config"
LEVELS = CONFIG / "levels"
BOOT_SYMBOLS = ["symbols_core.text.txt", "symbols_text.txt", "symbols_net.text.txt", "symbols_bss.txt"]
# The boot image's level region (.lit to the end of .text); core and net.text stay resident.
LEVEL_LO, LEVEL_HI = 0x0021e180, 0x01e9a000
PLACEHOLDER = re.compile(r"^(?:FUN|func|LAB|D|jtbl)_[0-9A-Fa-f]+$")
SYMBOL = re.compile(r"^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)$")
MASKED_OPS = {0x08, 0x09, 0x0d, 0x19, 0x1e, 0x1f, 0x20, 0x21, 0x23, 0x24, 0x25, 0x27,
	0x28, 0x29, 0x2b, 0x31, 0x36, 0x37, 0x39, 0x3e, 0x3f}
KEY = 8
GP = 0x0022597f


def mask(word):
	op = word >> 26
	if op in (2, 3):
		return word & 0xfc000000
	if op == 0x0f:
		return word & 0xffff0000
	if op in MASKED_OPS and (word >> 21) & 31 not in (0, 29):
		return word & 0xffff0000
	return word


def digest(words):
	return hashlib.sha1(struct.pack(f"<{len(words)}I", *words)).hexdigest()[:16]


class Image:
	def __init__(self, path):
		data = Path(path).read_bytes()
		if data[:6] != b"\x7fELF\x01\x01":
			raise SystemExit(f"{path}: expected a little-endian ELF32")
		h = struct.unpack_from("<16sHHIIIIIHHHHHH", data)
		shoff, shentsize, shnum, shstrndx = h[6], h[11], h[12], h[13]
		names = struct.unpack_from("<10I", data, shoff + shstrndx * shentsize)
		self.sections = {}
		for i in range(shnum):
			s = struct.unpack_from("<10I", data, shoff + i * shentsize)
			name = data[names[4] + s[0]:].split(b"\0")[0].decode()
			if name:
				self.sections[name] = (s[3], s[5], data[s[4]:s[4] + s[5]] if s[1] != 8 else b"")
		self.text_addr, size, raw = self.sections[".text"]
		self.raw = struct.unpack_from(f"<{size // 4}I", raw)
		self.words = [mask(w) for w in self.raw]

	def section_of(self, address):
		for name, (addr, size, _) in self.sections.items():
			if addr <= address < addr + size:
				return name
		return None


def read_symbols(paths):
	symbols = []
	for path in paths:
		for line in Path(path).read_text().splitlines():
			m = SYMBOL.match(line)
			if m:
				symbols.append((int(m[2], 16), m[1], m[3]))
	return symbols


def boot_functions(boot, symbols):
	"""Boot .text functions as (address, name, masked words), trailing nop padding dropped."""
	lo, hi = boot.text_addr, boot.text_addr + 4 * len(boot.words)
	starts = sorted({(a, n) for a, n, rest in symbols if lo <= a < hi and "type:func" in rest})
	out = []
	for i, (address, name) in enumerate(starts):
		end = starts[i + 1][0] if i + 1 < len(starts) else hi
		words = boot.words[(address - lo) // 4:(end - lo) // 4]
		while len(words) > 2 and words[-1] == 0 and words[-2] == 0:
			words = words[:-1]
		if words:
			out.append((address, name, words))
	return out


def read_names_txt():
	path = LEVELS / "names.txt"
	entries = []
	if path.exists():
		for line in path.read_text().splitlines():
			line = line.split("#", 1)[0].split()
			if line:
				only, at = None, None
				for extra in line[4:]:
					if extra.startswith("at="):
						image, address = extra[3:].split(":")
						at = (image, int(address, 16))
					else:
						only = extra.split(",")
				entries.append((line[0], int(line[1], 16), line[2], line[3], only, at))
	return entries


def index_windows(words, length):
	index = {}
	for i in range(len(words) - length + 1):
		index.setdefault(tuple(words[i:i + length]), []).append(i)
	return index


def longest_increasing(pairs):
	"""Keep the anchors whose image order agrees with boot order (patience LIS)."""
	tails, links, best = [], [None] * len(pairs), []
	for i, (_, pos) in enumerate(pairs):
		k = bisect_left([pairs[t][1] for t in tails], pos)
		links[i] = tails[k - 1] if k else None
		tails[k:k + 1] = [i]
	i = tails[-1] if tails else None
	while i is not None:
		best.append(pairs[i])
		i = links[i]
	return best[::-1]


def place(boot, image, functions):
	"""Return {boot address: image word index} for functions found in the image."""
	indexes = {}
	candidates = {}
	for address, name, words in functions:
		length = min(KEY, len(words))
		if length not in indexes:
			indexes[length] = index_windows(image.words, length)
		hits = [i for i in indexes[length].get(tuple(words[:length]), [])
			if image.words[i:i + len(words)] == words]
		if hits:
			candidates[address] = hits
	order = [a for a, _, _ in functions]
	placed = {a: h[0] for a, h in candidates.items() if len(h) == 1}
	kept = dict(longest_increasing(sorted(placed.items())))
	sizes = {a: len(w) for a, _, w in functions}
	# Resolve repeated code by its neighbours: the image keeps boot's function order.
	changed = True
	while changed:
		changed = False
		anchors = sorted(kept)
		for address in order:
			if address in kept or address not in candidates:
				continue
			k = bisect_left(anchors, address)
			lo = kept[anchors[k - 1]] + sizes[anchors[k - 1]] if k else 0
			hi = kept[anchors[k]] if k < len(anchors) else len(image.words)
			hits = [i for i in candidates[address] if lo <= i and i + sizes[address] <= hi]
			if len(hits) == 1:
				kept[address] = hits[0]
				anchors.insert(k, address)
				changed = True
	return kept, candidates


def follow_calls(boot, image, functions, kept):
	"""Name call targets: the same jal in a matched function names the image's callee."""
	lo = boot.text_addr
	targets = {}
	for address, name, words in functions:
		if address not in kept:
			continue
		base = (address - lo) // 4
		for j in range(len(words)):
			bw, iw = boot.raw[base + j], image.raw[kept[address] + j]
			if bw >> 26 in (2, 3) and iw >> 26 == bw >> 26:
				src = (bw & 0x3ffffff) << 2
				dst = (iw & 0x3ffffff) << 2
				targets.setdefault(src, set()).add(dst)
	return {src: dst.pop() for src, dst in targets.items() if len(dst) == 1}


def sext(value):
	return value - 0x10000 if value & 0x8000 else value


def follow_addresses(boot, image, functions, kept):
	"""Pair boot and image addresses built by the same lui/offset or $gp code.

	Both copies of a matched function run the same instructions, so tracking lui
	values through either copy gives the same expression; a pair is two addresses
	the function computes at the same instruction.
	"""
	lo = boot.text_addr
	pairs = {}
	for address, name, words in functions:
		if address not in kept:
			continue
		base = (address - lo) // 4
		hi_b, hi_i = {}, {}
		for j in range(len(words)):
			bw, iw = boot.raw[base + j], image.raw[kept[address] + j]
			op, rs, rt = bw >> 26, (bw >> 21) & 31, (bw >> 16) & 31
			if op == 0x0f:
				hi_b[rt], hi_i[rt] = (bw & 0xffff) << 16, (iw & 0xffff) << 16
				continue
			if op in MASKED_OPS:
				if rs == 28:
					b, i = GP + sext(bw & 0xffff), GP + sext(iw & 0xffff)
				elif rs in hi_b:
					if op == 0x0d:
						b, i = hi_b[rs] | (bw & 0xffff), hi_i[rs] | (iw & 0xffff)
					else:
						b, i = hi_b[rs] + sext(bw & 0xffff), hi_i[rs] + sext(iw & 0xffff)
				else:
					b = None
				if b is not None:
					pairs.setdefault(b & 0xffffffff, set()).add(i & 0xffffffff)
			# Forget a register once something else is written to it.
			if op == 0 or op == 0x1c:
				hi_b.pop((bw >> 11) & 31, None)
				hi_i.pop((bw >> 11) & 31, None)
			elif op not in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17,
					0x28, 0x29, 0x2b, 0x1f, 0x39, 0x3e, 0x3f, 0x10, 0x11, 0x12):
				hi_b.pop(rt, None)
				hi_i.pop(rt, None)
	return {b: i.pop() for b, i in pairs.items() if len(i) == 1}


def same_data(boot, image, b, i, size):
	"""Compare initialized data; a word pointing into the same level section in both counts as equal."""
	bsec, isec = boot.section_of(b), image.section_of(i)
	bb = boot.sections[bsec][2][b - boot.sections[bsec][0]:][:size]
	ib = image.sections[isec][2][i - image.sections[isec][0]:][:size]
	if len(bb) != size or len(ib) != size:
		return False
	if b % 4 or i % 4 or size % 4:
		return bb == ib
	for bw, iw in zip(struct.unpack(f"<{size // 4}I", bb), struct.unpack(f"<{size // 4}I", ib)):
		if bw != iw and not (LEVEL_LO <= bw < LEVEL_HI and boot.section_of(bw) is not None
				and boot.section_of(bw) == image.section_of(iw)):
			return False
	return True


def map_data(boot, image, symbols, pairs, boot_lo, boot_hi, image_lo, image_hi):
	"""Place each named boot data symbol where every reference into it moved by one delta."""
	data = sorted((a, n, rest) for a, n, rest in symbols if boot_lo <= a < boot_hi)
	starts = [a for a, _, _ in data]
	deltas, refs, exact, reach = {}, {}, set(), {}
	for b, i in pairs.items():
		if boot_lo <= b < boot_hi and image_lo <= i < image_hi:
			k = bisect_left(starts, b + 1) - 1
			if k >= 0:
				deltas.setdefault(k, set()).add(i - b)
				refs[k] = refs.get(k, 0) + 1
				reach[k] = max(reach.get(k, 0), b - starts[k])
				if b == starts[k]:
					exact.add(k)
	moved = {k: next(iter(d)) for k, d in deltas.items() if len(d) == 1 and k in exact}
	out = []
	for k, found in deltas.items():
		a, n, rest = data[k]
		# A lone reference into the middle of a symbol could belong to an unnamed neighbour.
		if len(found) != 1 or not (k in exact or refs[k] > 1) or PLACEHOLDER.match(n):
			continue
		delta = next(iter(found))
		section = boot.section_of(a)
		if section is None or image.section_of(a + delta) != section:
			continue
		if boot.sections[section][2]:
			# Initialized data must hold the same first word, or, when it is reached
			# only past its first byte, the same bytes up to the furthest reference.
			end = starts[k + 1] if k + 1 < len(starts) else boot_hi
			size = 4 if k in exact else reach[k] + 4
			if not same_data(boot, image, a, a + delta, min(size, end - a)):
				continue
		elif k not in exact and not moved.get(k - 1) == delta == moved.get(k + 1):
			# Uninitialized data reached only past its first byte keeps its name when
			# the boot symbols on both sides moved by the same delta.
			continue
		out.append((a + delta, n, rest))
	return out


def apply(image_name, assets):
	levels = parse_levels()
	if image_name not in levels:
		raise SystemExit(f"{image_name}: not in config/levels/levels.txt")
	source = levels[image_name][0]
	boot = Image(assets / "boot.elf")
	image = Image(assets / "levels" / source / "code" / "overlay.elf")
	symbols = read_symbols(CONFIG / f for f in BOOT_SYMBOLS)
	functions = boot_functions(boot, symbols)
	kept, candidates = place(boot, image, functions)
	names = {a: n for a, n, _ in functions}
	out = {}
	for address, index in kept.items():
		out[image.text_addr + 4 * index] = names[address]
	# Calls into named boot functions the masked comparison could not place.
	text_lo, text_hi = image.text_addr, image.text_addr + 4 * len(image.words)
	calls = follow_calls(boot, image, functions, kept)
	for src, dst in calls.items():
		name = names.get(src)
		if name and src not in kept and text_lo <= dst < text_hi and dst not in out:
			out[dst] = name
	# Function pointers built with lui/addiu name their targets too.
	pairs = follow_addresses(boot, image, functions, kept)
	for src, dst in pairs.items():
		name = names.get(src)
		if name and src not in kept and text_lo <= dst < text_hi and dst not in out:
			out[dst] = name
	data = map_data(boot, image, symbols, pairs, LEVEL_LO, boot.text_addr, LEVEL_LO, image.text_addr)
	# Level-only names recorded from earlier work.
	recorded = read_names_txt()
	keys = {}
	if recorded:
		for i in range(len(image.words) - KEY + 1):
			keys.setdefault(digest(image.words[i:i + KEY]), []).append(i)
	for name, size, key, full, only, at in recorded:
		if only and image_name not in only:
			continue
		n = size // 4
		if n < KEY:
			hits = [i for i in range(len(image.words) - n + 1) if digest(image.words[i:i + n]) == full]
		else:
			hits = [i for i in keys.get(key, []) if digest(image.words[i:i + n]) == full]
		hits = [image.text_addr + 4 * i for i in hits]
		# Code repeated in an image is named only where it was recorded.
		if len(hits) > 1 and at and at[0] == image_name and at[1] in hits:
			hits = [at[1]]
		if len(hits) == 1 and (hits[0] not in out or PLACEHOLDER.match(out[hits[0]])):
			out[hits[0]] = name
	# One address per name: drop names that landed twice, and placeholder names.
	seen = {}
	for address, name in out.items():
		seen.setdefault(name, []).append(address)
	final = {a: n for a, n in out.items() if len(seen[n]) == 1 and not PLACEHOLDER.match(n)}
	resident = [(a, n, rest) for a, n, rest in symbols if not LEVEL_LO <= a < LEVEL_HI]
	target = LEVELS / image_name
	target.mkdir(parents=True, exist_ok=True)
	header = f"// Generated by tools/level_names.py apply {image_name}; do not edit.\n"
	(target / "symbols_text.txt").write_text(header + "".join(
		f"{n} = 0x{a:08x}; // type:func\n" for a, n in sorted(final.items())), newline="\n")
	(target / "symbols_data.txt").write_text(header +
		"// Level-image data placed from matched code that addresses it; see map_data.\n" + "".join(
		f"{n} = 0x{a:08x};{rest}\n" for a, n, rest in sorted(data)), newline="\n")
	(target / "symbols_resident.txt").write_text(header +
		"// Core and net.text stay loaded with every level, at their boot addresses.\n" + "".join(
		f"{n} = 0x{a:08x};{rest}\n" for a, n, rest in sorted(resident)), newline="\n")
	real = [f for f in functions if not PLACEHOLDER.match(f[1])]
	matched = sum(1 for a, _, _ in real if a in kept)
	called = len(final) - sum(1 for a in kept if not PLACEHOLDER.match(names[a]))
	covered = sum(len(w) for a, _, w in functions if a in kept)
	print(f"{image_name} ({source}): {len(final)} names written "
		f"({matched}/{len(real)} named boot functions matched, {called} more from calls); "
		f"{100 * covered / len(image.words):.1f}% of .text placed; {len(data)} data names")


def record(image_name, name, address, size, assets, only=None):
	levels = parse_levels()
	source = levels[image_name][0]
	image = Image(assets / "levels" / source / "code" / "overlay.elf")
	i = (address - image.text_addr) // 4
	words = image.words[i:i + size // 4]
	if len(words) != size // 4 or address % 4 or size % 4:
		raise SystemExit("address and size must be word aligned and inside .text")
	path = LEVELS / "names.txt"
	lines = path.read_text().splitlines() if path.exists() else []
	if any(l.split() and l.split()[0] == name for l in lines):
		raise SystemExit(f"{name} is already in names.txt")
	entry = f"{name} 0x{size:x} {digest(words[:KEY])} {digest(words)}"
	lines.append(entry + (f" {only}" if only else "") + f" at={image_name}:0x{address:08x}")
	path.write_text("\n".join(lines) + "\n", newline="\n")


def parse_levels():
	images = {}
	for line in (LEVELS / "levels.txt").read_text().splitlines():
		line = line.split("#", 1)[0].split()
		if line:
			images[line[0]] = (line[1], line[2:])
	return images


def main():
	ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	sub = ap.add_subparsers(dest="command", required=True)
	a = sub.add_parser("apply")
	a.add_argument("image")
	r = sub.add_parser("record")
	r.add_argument("image")
	r.add_argument("name")
	r.add_argument("address", type=lambda s: int(s, 0))
	r.add_argument("size", type=lambda s: int(s, 0))
	r.add_argument("--only", help="comma-separated images the name applies to (default: every image)")
	ap.add_argument("--assets", type=Path, default=DL.parent / "assets" / "dl",
		help="extracted assets (boot.elf and levels/<ID>/code/overlay.elf)")
	args = ap.parse_args()
	if args.command == "apply":
		apply(args.image, args.assets)
	else:
		record(args.image, args.name, args.address, args.size, args.assets, args.only)


if __name__ == "__main__":
	main()
