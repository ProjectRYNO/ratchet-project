#!/usr/bin/env python3
"""Level-only C++ sources for a level image's .text pieces.

A .text piece of a level image is built from C++ when
code/game/levels/IMAGE/PIECE.cpp exists (PIECE as in overlay.yaml, e.g.
game/camera or unknown/0061c190). The file is compiled like a boot game object
(SN GCC 2.95.3, tools/game_asm_parts.py), so every function, INCLUDE_ASM or C,
has its own .game_NAME section. tools/level_link.py places each section at the
function's retail address in the image.

  level_sources.py init IMAGE BUILD_DIR ASSETS [PIECE...]
      Write the wrapper for each piece (default: every piece that is not
      unchanged from boot). Existing files are never overwritten.
  level_sources.py asm IMAGE BUILD_DIR OVERLAY AS [AS ARGS...]
      After a split, write BUILD_DIR/asm/nonmatchings/PIECE/NAME.s for every piece
      that has a source. Each function is assembled the way game_asm_parts.py
      does it; a word that assembles differently from the retail image is
      written as .byte, the same rules as tools/level_asm.py.

INCLUDE_ASM paths are relative to the game directory (the build's working
directory), so a copy of the tree builds its own assembly.
"""
import re
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
import level_names  # noqa: E402
from asm_preprocess import bytes_directive, preprocess_line  # noqa: E402
from level_asm import GP_LOW, LOCAL, NOT_FUNC  # noqa: E402
from level_link import LEVELS, Relocatable, text_pieces  # noqa: E402

DL = TOOLS.parent / "dl"
SOURCES = DL / "code" / "game" / "levels"
# rom, vram and word, as splat writes them before each instruction.
COMMENT = re.compile(r"^(\s*)/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s*\*/")
GLABEL = re.compile(r"^\s*glabel\s+(\S+)")
ENDLABEL = re.compile(r"^\s*endlabel\s+(\S+)")
NONMATCHING = re.compile(r"^\s*nonmatching\s+(\S+?),")
SIZE = re.compile(r"^\s*nonmatching\s+\S+?,\s*(0x[0-9A-Fa-f]+)")
ERROR = re.compile(r"^(.+?):(\d+): Error:")
R_MIPS_HI16 = 5


def source_pieces(image):
	"""Pieces with a C++ source, in no particular order."""
	root = SOURCES / image
	if not root.is_dir():
		return []
	return sorted(p.relative_to(root).with_suffix("").as_posix() for p in root.rglob("*.cpp"))


def asm_folder(image, build, piece):
	return f"{build}/asm/nonmatchings/{piece}"


def functions(path):
	"""[(name, vram, lines)] for a .text piece, each from its nonmatching line to endlabel.

	Words outside the functions are zero padding, which the linker's slot fill
	restores, so they are dropped; any other word there is an error.
	"""
	lines = [preprocess_line(line) for line in Path(path).read_text().splitlines(keepends=True)]
	lines = [re.sub(r"^\s*\.(?:ent|end)\b.*", "", line) for line in lines]
	out, current, start = [], None, None
	for i, line in enumerate(lines):
		m = NONMATCHING.match(line)
		if m and current is None:
			start = i
			continue
		m = GLABEL.match(line)
		if m and current is None:
			current = (m[1], start if start is not None else i)
			continue
		m = ENDLABEL.match(line)
		if m and current is not None and m[1] == current[0]:
			body = lines[current[1]:i + 1]
			words = [COMMENT.match(l) for l in body]
			vram = next((int(w[2], 16) for w in words if w), None)
			if vram is None:
				raise SystemExit(f"{path}: {current[0]} has no instructions")
			out.append((current[0], vram, body))
			current, start = None, None
			continue
		m = COMMENT.match(line)
		if m and current is None and int(m[3], 16) != 0:
			raise SystemExit(f"{path}:{i + 1}: a nonzero word outside any function")
	return out


def keep_bytes(lines):
	"""Lines that must stay the original bytes before assembling (tools/level_asm.py)."""
	defined = {m[1] for line in lines for m in [re.match(r"\s*(\.L[0-9A-Fa-f]{8}):", line)] if m}
	for i, line in enumerate(lines):
		m = COMMENT.match(line)
		if not m:
			continue
		insn = line.split("*/", 1)[-1]
		if GP_LOW.search(line) or NOT_FUNC.search(insn) or any(l not in defined for l in LOCAL.findall(insn)):
			lines[i] = f"{m[1]}{bytes_directive(m[3])}\n"


def write_asm(image, build, overlay, assembler):
	retail = level_names.Image(overlay)
	# overlay is ASSETS/levels/<id>/code/overlay.elf
	boot = level_names.Image(Path(overlay).parents[3] / "boot.elf")
	bodies = boot_bodies(boot)
	pieces = source_pieces(image)
	total = fixed = 0
	same_lines = []
	for piece in pieces:
		folder = Path(asm_folder(image, build, piece))
		folder.mkdir(parents=True, exist_ok=True)
		funcs = functions(f"{build}/asm/{piece}.s")
		same = twins(retail.raw, bodies, funcs, retail.text_addr)
		same_lines += [f"{piece} {name} {same[name]}\n" for name, _, _ in funcs if name in same]
		text = (SOURCES / image / f"{piece}.cpp").read_text()
		marked = dict(MARK.findall(text))
		covered = set(re.findall(r'^INCLUDE_ASM\("[^"]+", (\w+)\);', text, re.M)) | set(SECTION.findall(text)) | set(marked)
		names = {f[0] for f in funcs}
		missing = names - covered
		extra = covered - names
		# A marker on a function that is not the same as boot (or names the wrong boot function).
		wrong = {n for n, b in marked.items() if n in names and same.get(n) != b}
		unmarked = {n for n in same if n in re.findall(r'^INCLUDE_ASM\("[^"]+", (\w+)\);', text, re.M)}
		if missing or extra or wrong or unmarked:
			print(f"{image}: code/game/levels/{image}/{piece}.cpp is out of date ({len(missing)} missing, "
				f"{len(extra)} extra, {len(wrong)} wrong SAME_AS_BOOT, {len(unmarked)} same as boot but INCLUDE_ASM); "
				f"run make level-sources LEVEL={image}")
		files = {}
		# Line index -> vram, so a word that assembles wrongly can find its line.
		where = {}
		for name, vram, body in funcs:
			lines = ['.include "macro.inc"\n'] + body
			keep_bytes(lines)
			files[name] = (vram, lines)
			where[name] = {i: int(m[2], 16) for i, l in enumerate(lines) for m in [COMMENT.match(l)] if m}
		original = {name: [COMMENT.match(l) for l in lines] for name, (_, lines) in files.items()}
		check = folder.parent / (folder.name + ".check.s")
		obj = folder.parent / (folder.name + ".check.o")
		for _ in range(8):
			for name, (_, lines) in files.items():
				(folder / f"{name}.s").write_text("".join(lines), newline="\n")
			# The same file game_asm_parts.py writes for the object.
			parts = []
			for name in files:
				parts += [f'.section .game_{name},"ax",@progbits', ".set noat", ".set noreorder",
					f'.include "{folder}/{name}.s"', ".set reorder", ".set at"]
			check.write_text("\n".join(parts) + "\n", newline="\n")
			run = subprocess.run(assembler + [str(check), "-o", str(obj)], capture_output=True, text=True)
			if run.returncode:
				changed = 0
				for m in map(ERROR.match, run.stderr.splitlines()):
					if not m or not m[1].endswith(".s") or Path(m[1]).parent != folder:
						continue
					name, number = Path(m[1]).stem, int(m[2]) - 1
					word = original[name][number] if number < len(original[name]) else None
					if word:
						files[name][1][number] = f"{word[1]}{bytes_directive(word[3])}\n"
						changed += 1
				if not changed:
					raise SystemExit(f"{image}: {piece} does not assemble:\n{run.stderr}")
				fixed += changed
				continue
			assembled = Relocatable(obj)
			changed = 0
			for name, (vram, lines) in files.items():
				section = f".game_{name}"
				data = assembled.bytes.get(section, b"")
				relocated = {offset for offset, _ in assembled.relocs.get(section, [])}
				by_vram = {v: i for i, v in where[name].items()}
				# splat writes a few words as bare .byte lines; they have no address of their own.
				size = max(by_vram) + 4 - vram
				if len(data) < size:
					raise SystemExit(f"{image}: {piece} {name} assembles to {len(data):#x} bytes, retail has {size:#x}")
				for offset in range(0, size, 4):
					if offset in relocated:
						continue
					theirs = retail.raw[(vram + offset - retail.text_addr) // 4]
					if int.from_bytes(data[offset:offset + 4], "little") != theirs:
						number = by_vram.get(vram + offset)
						if number is None:
							raise SystemExit(f"{image}: {piece} {name} word at {vram + offset:#010x} differs and has no line")
						word = original[name][number]
						lines[number] = f"{word[1]}{bytes_directive(word[3])}\n"
						changed += 1
			if not changed:
				break
			fixed += changed
		else:
			raise SystemExit(f"{image}: {piece} still differs from retail after 8 rounds")
		check.unlink()
		obj.unlink()
		total += len(files)
	# Functions a level source may leave out: tools/level_link.py takes them from boot or the split.
	(Path(build) / "same.txt").write_text("# piece function boot-function: same as boot, masked\n"
		+ "".join(same_lines), newline="\n")
	print(f"{image}: assembly for {total} functions in {len(pieces)} level sources ({fixed} words kept as bytes); "
		f"{len(same_lines)} are the same as boot")


def unchanged(image, assets):
	"""Pieces whose words equal their whole boot file (tools/level_config.py's test)."""
	import level_config
	boot = level_names.Image(Path(assets) / "boot.elf")
	source = next(l.split()[1] for l in (LEVELS / "levels.txt").read_text().splitlines()
		if l.split() and l.split()[0] == image)
	img = level_names.Image(Path(assets) / "levels" / source / "code" / "overlay.elf")
	files = level_config.boot_files()
	boot_end = boot.text_addr + 4 * len(boot.words)
	spans = {}
	for k, (start, kind, name) in enumerate(files):
		end = files[k + 1][0] if k + 1 < len(files) else boot_end
		spans.setdefault(name, (start, end))
	same = set()
	for piece, (address, size) in text_pieces(image).items():
		if piece not in spans:
			continue
		lo, hi = spans[piece]
		words = boot.words[(lo - boot.text_addr) // 4:(hi - boot.text_addr) // 4]
		while words and words[-1] == 0:
			words = words[:-1]
		at = (address - img.text_addr) // 4
		if words and 4 * len(words) <= size and img.words[at:at + len(words)] == words:
			same.add(piece)
	return same, boot, img


def boot_bodies(boot):
	"""Masked words of every split boot function -> its name (tools/include_asm_inventory.py's test)."""
	import include_asm_inventory as inventory
	bodies = {}
	end = boot.text_addr + 4 * len(boot.raw)
	for sub in ("matchings", "nonmatchings"):
		for _, found in inventory.read_split(DL / "code" / "asm" / sub / "game").items():
			for name, address, size in found:
				if boot.text_addr <= address < end:
					words = inventory.words_of(boot.raw, boot.text_addr, address, size)
					if words:
						bodies.setdefault(words, name)
	return bodies


def twins(image_words, bodies, funcs, text_addr):
	"""Function name -> the boot function with the same masked words, for one piece."""
	import include_asm_inventory as inventory
	out = {}
	for name, vram, body in funcs:
		m = next((SIZE.match(l) for l in body if SIZE.match(l)), None)
		if m:
			words = inventory.words_of(image_words, text_addr, vram, int(m[1], 16))
			if words in bodies:
				out[name] = bodies[words]
	return out


def init(image, build, assets, wanted):
	same, boot, img = unchanged(image, assets)
	pieces = text_pieces(image)
	if not wanted:
		wanted = [p for p in pieces if p not in same]
	bodies = boot_bodies(boot)
	written = updated = 0
	for piece in wanted:
		if piece not in pieces:
			raise SystemExit(f"{image}: {piece} is not a .text piece in overlay.yaml")
		path = SOURCES / image / f"{piece}.cpp"
		funcs = functions(f"{build}/asm/{piece}.s")
		folder = asm_folder(image, "build/levels/" + image, piece)
		same = twins(img.raw, bodies, funcs, img.text_addr)
		if path.exists():
			updated += update(path, folder, [f[0] for f in funcs], same)
			continue
		address, size = pieces[piece]
		lines = [
			f"// Level image {image}, .text piece {piece} at 0x{address:08x} (0x{size:x} bytes).",
			"// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,",
			*HEADER,
			'#include "common.h"',
			'#include "game_section.h"',
			'#include "level_source.h"',
			"",
		]
		for name, vram, body in funcs:
			lines.append(f"SAME_AS_BOOT({name}, {same[name]});" if name in same else f'INCLUDE_ASM("{folder}", {name});')
		path.parent.mkdir(parents=True, exist_ok=True)
		path.write_text("\n".join(lines) + "\n", newline="\n")
		written += 1
		print(f"{path.relative_to(DL)}: {len(funcs) - len(same)} functions to decompile, {len(same)} same as boot")
	print(f"{image}: wrote {written} level sources, updated {updated}")


INCLUDE = re.compile(r'^INCLUDE_ASM\("([^"]+)", (\w+)\);')
SECTION = re.compile(r"(?:GAME_SECTION|JUNK_ASM)\((\w+)")


HEADER = [
	'// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot',
	"// function boot_name byte for byte: decompile it in boot's source. The build links",
	"// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.",
]
MARK = re.compile(r"^SAME_AS_BOOT\((\w+), (\w+)\);", re.M)


def update(path, folder, names, same):
	"""Bring an existing wrapper's INCLUDE_ASM and SAME_AS_BOOT lines in line with the piece.

	A function the same as boot gets SAME_AS_BOOT(name, boot_name); any other function
	without C gets INCLUDE_ASM. Lines are converted between the two as the boot match
	changes. Functions the split no longer has are dropped, or renamed in place when
	a new function takes the same position; new functions get a line before the next
	function's line. C (GAME_SECTION) is left alone. Returns 1 if the file changed.
	"""
	text = path.read_text()
	lines = text.split("\n")
	current = set(names)
	def entry(name):
		return f"SAME_AS_BOOT({name}, {same[name]});" if name in same else f'INCLUDE_ASM("{folder}", {name});'
	def listed(line):
		m = INCLUDE.match(line) or MARK.match(line)
		return (m[2] if m.re is INCLUDE else m[1]) if m else None
	covered = {listed(l) for l in lines if listed(l)} | {m for l in lines for m in SECTION.findall(l)}
	gone = [i for i, l in enumerate(lines) if listed(l) and listed(l) not in current]
	missing = [n for n in names if n not in covered]
	order = {n: k for k, n in enumerate(names)}
	def line_of(name):
		for i, l in enumerate(lines):
			if listed(l) == name or name in SECTION.findall(l):
				return i
		return None
	# A removed line whose neighbours bracket exactly one new function is a rename.
	for i in list(gone):
		before = [order[listed(l)] for l in lines[:i] if listed(l) in order]
		after = [order[listed(l)] for l in lines[i + 1:] if listed(l) in order]
		lo, hi = (max(before) if before else -1), (min(after) if after else len(names))
		between = [n for n in missing if lo < order[n] < hi]
		if len(between) == 1:
			print(f"{path.relative_to(DL)}: {listed(lines[i])} renamed to {between[0]}")
			lines[i] = entry(between[0])
			missing.remove(between[0])
			gone.remove(i)
	for i in sorted(gone, reverse=True):
		print(f"{path.relative_to(DL)}: dropped {listed(lines[i])}, no longer a function")
		del lines[i]
	for name in missing:
		later = [n for n in names[order[name] + 1:] if line_of(n) is not None]
		at = line_of(later[0]) if later else None
		if at is None or not listed(lines[at]):
			# The next function is C (or there is none): add at the end, which links the same.
			at = len(lines) - 1 if lines and lines[-1] == "" else len(lines)
		lines.insert(at, entry(name))
		print(f"{path.relative_to(DL)}: added {name}")
	# INCLUDE_ASM <-> SAME_AS_BOOT as the boot match says, and current boot names.
	converted = 0
	for i, l in enumerate(lines):
		name = listed(l)
		if name and name in current:
			want = entry(name)
			if NOTE.sub("", l) != want:
				converted += 1
			lines[i] = want
	stale = sorted(n for l in lines for n in SECTION.findall(l) if n not in current)
	for name in stale:
		print(f"{path.relative_to(DL)}: C function {name} is no longer a function of this piece; rename it by hand")
	for i, l in enumerate(lines[:8]):
		if l.startswith('// "Level sources".'):
			k = i + 1
			while k < len(lines) and lines[k].startswith("// ") and not lines[k].startswith("// Level image"):
				k += 1
			lines[i:k] = HEADER
			break
	if '#include "level_source.h"' not in lines:
		at = next((i + 1 for i, l in enumerate(lines) if l == '#include "game_section.h"'), 0)
		lines.insert(at, '#include "level_source.h"')
	new = "\n".join(lines)
	if new == text:
		return 0
	if converted:
		print(f"{path.relative_to(DL)}: {converted} lines changed between INCLUDE_ASM and SAME_AS_BOOT")
	path.write_text(new, newline="\n")
	return 1


NOTE = re.compile(r"\s*// same as boot \S+\s*$")


def main():
	if len(sys.argv) < 5 or sys.argv[1] not in ("init", "asm"):
		raise SystemExit(__doc__)
	command, image, build = sys.argv[1], sys.argv[2], Path(sys.argv[3])
	if command == "init":
		init(image, build, sys.argv[4], sys.argv[5:])
	else:
		if len(sys.argv) < 6:
			raise SystemExit(__doc__)
		write_asm(image, build, sys.argv[4], sys.argv[5:])


if __name__ == "__main__":
	main()
