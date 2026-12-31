#!/usr/bin/env python3
"""level_test.py IMAGE SRC.cpp [--show FUNC]: tools/game_test.py for level image functions.

Compiles SRC (a level source, a shared source or a scratch file) exactly as game_test.py does and
compares each .game_<fn> section with fn's split assembly in
GASM/build/levels/IMAGE/asm/nonmatchings/ (GASM defaults to /ProjectRYNO/dl; point it at a
private tree that has run `make level-split LEVEL=IMAGE`). For a shared source, IMAGE is the
owner its INCLUDE_ASM paths name; a qualified shared name (func_01_004734A0) is looked up by the
file named in its line's comment. INCLUDE_ASM lines compile to nothing, so only C is compared.
Relocated fields are masked: the image's addresses are proven by `make level-check` only.
"""
import glob, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import game_test


def main():
	if len(sys.argv) < 3:
		raise SystemExit(__doc__)
	image = sys.argv.pop(1)
	root = os.environ.get("GASM", "/ProjectRYNO/dl")
	asm = f"{root}/build/levels/{image}/asm/nonmatchings"
	if not os.path.isdir(asm):
		raise SystemExit(f"{asm} not found: run make level-split LEVEL={image} in {root}")
	src = sys.argv[1]
	# Shared sources: name -> .s file, from `INCLUDE_ASM(..., name); // file.s` lines.
	aliases = dict((n, f[:-2]) for n, f in re.findall(
		r'^INCLUDE_ASM\("[^"]+", (\w+)\); // (\w+\.s)$', open(src, errors="replace").read(), re.M))

	def retail_one(fn):
		paths = glob.glob(f"{asm}/**/{aliases.get(fn, fn)}.s", recursive=True)
		if not paths:
			return None
		head = open(paths[0]).read().split("endlabel")[0]
		words = []
		for m in re.finditer(r"/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/\s*(.*)|^\s*\.byte\s+(0x[0-9A-Fa-f]+(?:\s*,\s*0x[0-9A-Fa-f]+){3})\s*$", head, re.M):
			if m[1]:
				w = m[1]
				words.append((int(w[6:8] + w[4:6] + w[2:4] + w[:2], 16), m[2].strip()))
			else:
				b = [int(x, 16) for x in m[3].split(",")]
				words.append((b[0] | b[1] << 8 | b[2] << 16 | b[3] << 24, ".byte"))
		return words, paths[0]

	game_test.retail_one = retail_one
	# Level functions are placed at their retail addresses, never in merged manifest slots.
	game_test.merged_slot = lambda fn: None
	return game_test.main()


if __name__ == "__main__":
	sys.exit(main())
