#!/usr/bin/env python3
"""Write the linker inputs for a level image that reuses boot objects.

config/levels/IMAGE/reuse.txt lists boot source files (one per line, as in the
split config, e.g. game/update/moby112) whose compiled boot object replaces the
image's assembly for that piece. Each listed file must be a whole piece of the
image's .text with no data of its own. The object's .text is padded to the piece's
exact size, so everything after it stays at its retail address.

Also writes the image's symbol files in linker script syntax, since the boot
objects reference names that the image's own assembly may not.

  level_link.py IMAGE BUILD_DIR OBJDUMP
                     write BUILD_DIR/IMAGE_link.ld and BUILD_DIR/link_*.ld
"""
import re
import subprocess
import sys
from pathlib import Path

DL = Path(__file__).resolve().parent.parent / "dl"
LEVELS = DL / "config" / "levels"
OBJECTS = Path("build") / "code"
PIECE = re.compile(r"^\s*- \[(0x[0-9A-Fa-f]+), \w+, ([\w./]+)\]", re.M)
SECTION = re.compile(r"^\s*\d+\s+(\S+)\s+([0-9a-f]+)\s", re.M)
DATA_SECTIONS = (".data", ".rodata", ".sdata", ".sbss", ".bss", ".lit4", ".lit8")


def reuse_list(image):
	path = LEVELS / image / "reuse.txt"
	if not path.exists():
		return []
	files = []
	for line in path.read_text().splitlines():
		line = line.split("#", 1)[0].strip()
		if line:
			files.append(line)
	return files


def text_pieces(image):
	"""Piece name -> size in bytes, for the image's .text segment."""
	text = (LEVELS / image / "overlay.yaml").read_text()
	block = text[text.index("  - name: text\n"):]
	block = block[:block.index("\n  - name:", 1)]
	pieces = [(int(a, 16), n) for a, n in PIECE.findall(block)]
	return {n: pieces[i + 1][0] - a for i, (a, n) in enumerate(pieces[:-1])}


def object_sections(path, objdump):
	out = subprocess.run([objdump, "-h", str(path)], capture_output=True, text=True, check=True).stdout
	return {name: int(size, 16) for name, size in SECTION.findall(out)}


def main():
	if len(sys.argv) != 4:
		raise SystemExit(__doc__)
	image, build, objdump = sys.argv[1], Path(sys.argv[2]), sys.argv[3]
	sizes = text_pieces(image)
	script = (build / f"{image}.ld").read_text()
	for name in reuse_list(image):
		if name not in sizes:
			raise SystemExit(f"{image}: {name} is not a .text piece in overlay.yaml")
		obj = OBJECTS / f"{name}.o"
		sections = object_sections(obj, objdump)
		data = [s for s, n in sections.items() if n and s.startswith(DATA_SECTIONS)]
		if data:
			raise SystemExit(f"{image}: {obj} has its own data ({', '.join(data)}); it cannot be reused yet")
		pad = sizes[name] - sections.get(".text", 0)
		if pad < 0:
			raise SystemExit(f"{image}: {obj} .text is larger than its piece by {-pad:#x} bytes")
		asm = f"{build}/asm/{name}.o"
		text = f"        {asm}(.text*);"
		if text not in script:
			raise SystemExit(f"{image}: {asm} not found in {image}.ld")
		script = script.replace(text, f"        {obj}(.text*);" + (f" . += {pad:#x};" if pad else ""))
		script = script.replace(f"{asm}(", f"{obj}(")
	(build / f"{image}_link.ld").write_text(script, newline="\n")
	# The image's symbols, with the // comments a linker script cannot hold.
	for kind in ("text", "data", "resident", "alias"):
		source = LEVELS / image / f"symbols_{kind}.txt"
		lines = source.read_text().splitlines() if source.exists() else []
		(build / f"link_{kind}.ld").write_text("".join(
			re.sub(r"\s*//.*$", "", l) + "\n" for l in lines if not l.startswith("//")), newline="\n")


if __name__ == "__main__":
	main()
