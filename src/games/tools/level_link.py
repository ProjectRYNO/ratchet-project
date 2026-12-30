#!/usr/bin/env python3
"""Write the linker inputs for a level image that reuses boot objects.

config/levels/IMAGE/reuse.txt lists boot source files (one per line, as in the
split config, e.g. game/update/moby112) whose compiled boot object replaces the
image's assembly for that piece. Each listed file must be a whole piece of the
image's .text with no data of its own. The object's .text is padded to the piece's
exact size, so everything after it stays at its retail address.

A file with compiled functions has them in per-function sections (.game_NAME), which
boot places at registered addresses (config/decompiled_functions.yaml). The file is
unchanged from boot, so the same layout is used, moved to the piece's address.
Jump tables of compiled functions (.game_NAME.rodata) live in the image's .data,
whose assembly already holds their bytes. Each table is checked word by word
against the retail data, then placed NOLOAD at its retail address, so the code's
references resolve there and the image keeps its own bytes.

Also writes the image's symbol files in linker script syntax, since the boot
objects reference names that the image's own assembly may not. Every undefined
symbol a reused object references is also read back from the retail overlay: each
relocation (jal, %hi/%lo pair, $gp offset) at the object's address gives the value
the symbol must have there. These go to link_inferred.ld. An object whose
references disagree, or disagree with the image's named symbols, is refused.
Boot placeholder names (D_21ED90) can mean a different address than the image's
label of the same name (for names it references and names it defines), and
boot's assembly sometimes reaches a variable as an
offset from an unrelated placeholder, which then needs a different value in each
object. So each object is linked as a copy in BUILD_DIR/reuse/ with its placeholder
names prefixed by the file (boot.game.update.moby3709.D_0022597F).

  level_link.py IMAGE BUILD_DIR OBJDUMP OVERLAY
                     write BUILD_DIR/IMAGE_link.ld and BUILD_DIR/link_*.ld
"""
import re
import struct
import subprocess
import sys
from pathlib import Path

import yaml

import level_names

DL = Path(__file__).resolve().parent.parent / "dl"
LEVELS = DL / "config" / "levels"
OBJECTS = Path("build") / "code"
PIECE = re.compile(r"^\s*- \[(0x[0-9A-Fa-f]+), \w+, ([\w./]+)\]", re.M)
SECTION = re.compile(r"^\s*\d+\s+(\S+)\s+([0-9a-f]+)\s", re.M)
# Sections the image link discards or that hold no loaded bytes.
IGNORED = (".reginfo", ".mdebug", ".comment", ".pdr", ".gnu", ".note", ".mips", ".discard")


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
	"""Piece name -> (address, size in bytes), for the image's .text segment."""
	text = (LEVELS / image / "overlay.yaml").read_text()
	block = text[text.index("  - name: text\n"):]
	following = block[block.index("\n  - name:", 1):]
	block = block[:block.index("\n  - name:", 1)]
	start = int(re.search(r"start: (0x[0-9A-Fa-f]+)", block)[1], 16)
	vram = int(re.search(r"vram: (0x[0-9A-Fa-f]+)", block)[1], 16)
	pieces = [(int(a, 16), n) for a, n in PIECE.findall(block)]
	# The last piece runs to the start of the next segment.
	pieces.append((int(re.search(r"start: (0x[0-9A-Fa-f]+)", following)[1], 16), None))
	return {n: (a - start + vram, pieces[i + 1][0] - a) for i, (a, n) in enumerate(pieces[:-1])}


def object_sections(path, objdump):
	out = subprocess.run([objdump, "-h", str(path)], capture_output=True, text=True, check=True).stdout
	return {name: int(size, 16) for name, size in SECTION.findall(out)}


GP = 0x0022597f
R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16 = 2, 4, 5, 6, 7
SHN_UNDEF, SHN_COMMON = 0, 0xfff2
STT_SECTION = 3


def retail_data(image, address):
	"""The retail word at an address in any of the image's loaded sections."""
	for start, size, data in image.sections.values():
		if data and start <= address < start + size:
			return struct.unpack_from("<I", data, address - start)[0]
	return None


def table_mismatches(obj, table, base, placed, image):
	"""Words of a jump table that would differ from the retail data at base."""
	data = obj.bytes[table]
	relocs = {offset: info for offset, info in obj.relocs.get(table, [])}
	bad = []
	for offset in range(0, len(data) - 3, 4):
		mine = struct.unpack_from("<I", data, offset)[0]
		if offset in relocs:
			info = relocs[offset]
			if info & 0xff != R_MIPS_32:
				return [base + offset]
			_, shndx, _, _, value = obj.symbols[info >> 8]
			section = obj.names[shndx] if shndx < len(obj.names) else None
			if section not in placed:
				return [base + offset]
			mine = placed[section] + value + mine
		if retail_data(image, base + offset) != mine & 0xffffffff:
			bad.append(base + offset)
	return bad


def sext16(value):
	return (value & 0xffff) - ((value & 0x8000) << 1)


class Relocatable:
	"""Sections, symbols and REL relocations of an ELF32 little-endian object."""

	def __init__(self, path):
		data = Path(path).read_bytes()
		shoff, shentsize, shnum, shstrndx = struct.unpack_from("<I10xHHH", data, 0x20)
		headers = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]
		def name(table, offset):
			start = headers[table][4] + offset
			return data[start:data.index(b"\0", start)].decode()
		self.names = [name(shstrndx, h[0]) for h in headers]
		self.bytes = {self.names[i]: data[h[4]:h[4] + h[5]] for i, h in enumerate(headers) if h[1] != 8}
		self.symbols = []
		self.relocs = {}
		for i, h in enumerate(headers):
			if h[1] == 2:  # SHT_SYMTAB
				for k in range(h[5] // 16):
					st_name, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", data, h[4] + 16 * k)
					self.symbols.append((name(h[6], st_name), shndx, info & 0xf, info >> 4, value))
		for i, h in enumerate(headers):
			if h[1] == 9:  # SHT_REL
				target = self.names[h[7]]
				self.relocs[target] = [struct.unpack_from("<II", data, h[4] + 8 * k) for k in range(h[5] // 8)]


def infer(obj, placed, retail, text_addr, tables=()):
	"""Undefined symbol -> set of values implied by the retail words at the object's address.

	References to the object's own jump table sections are inferred the same way,
	keyed by section name.
	"""
	found = {}
	def word(section, offset):
		return struct.unpack_from("<I", obj.bytes[section], offset)[0]
	def retail_word(address):
		return retail[(address - text_addr) // 4]
	for section, base in placed.items():
		pending, last_hi = [], {}
		for offset, info in obj.relocs.get(section, []):
			sym, kind = info >> 8, info & 0xff
			name, shndx, kind_of, bind, _ = obj.symbols[sym]
			if kind_of == STT_SECTION and shndx < len(obj.names) and obj.names[shndx] in tables:
				name = obj.names[shndx]
			# Undefined symbols, and the file's own uninitialized globals (common), which the
			# image keeps at its own addresses.
			elif shndx not in (SHN_UNDEF, SHN_COMMON) or not name:
				continue
			mine, theirs = word(section, offset), retail_word(base + offset)
			if kind == R_MIPS_26:
				value = ((base + offset + 4) & 0xf0000000) | ((theirs & 0x3ffffff) << 2)
				found.setdefault(name, set()).add(value - ((mine & 0x3ffffff) << 2))
			elif kind == R_MIPS_HI16:
				pending.append((name, mine, theirs))
			elif kind == R_MIPS_LO16:
				# Every %hi before this %lo pairs with it; later %lo reuse the last %hi.
				his = [(m, t) for n, m, t in pending if n == name] or ([last_hi[name]] if name in last_hi else [])
				for hi_mine, hi_theirs in his:
					addend = ((hi_mine & 0xffff) << 16) + sext16(mine)
					value = ((hi_theirs & 0xffff) << 16) + sext16(theirs)
					found.setdefault(name, set()).add((value - addend) & 0xffffffff)
				if his:
					last_hi[name] = his[-1]
				pending = [p for p in pending if p[0] != name]
			elif kind == R_MIPS_GPREL16:
				value = GP + sext16(theirs)
				found.setdefault(name, set()).add((value - sext16(mine)) & 0xffffffff)
	return found


LABEL = re.compile(r"^\s*[gad]label\s+(\S+)")
WORD = re.compile(r"^\s*/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s")


def piece_labels(path):
	"""Global labels the image's assembly for a piece defines, with their addresses."""
	labels, pending = {}, []
	for line in Path(path).read_text().splitlines():
		m = LABEL.match(line)
		if m:
			pending.append(m[1])
			continue
		m = WORD.match(line)
		if m and pending:
			for name in pending:
				labels[name] = int(m[1], 16)
			pending = []
	return labels


def mismatches(obj, placed, retail, text_addr):
	"""Words of the object that differ from the retail image.

	A word with a relocation may differ in its address field. Any other word is final,
	so it must be identical: a hard-coded boot address (inline asm) cannot move.
	"""
	bad = []
	for section, base in placed.items():
		data = obj.bytes[section]
		relocated = {offset for offset, _ in obj.relocs.get(section, [])}
		for offset in range(0, len(data) - 3, 4):
			mine = struct.unpack_from("<I", data, offset)[0]
			theirs = retail[(base + offset - text_addr) // 4]
			if offset in relocated:
				same = level_names.mask(mine) == level_names.mask(theirs)
			else:
				same = mine == theirs
			if not same:
				bad.append(base + offset)
	return bad


def read_values(path):
	values = {}
	for line in path.read_text().splitlines():
		m = re.match(r"\s*([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", line)
		if m:
			values[m[1]] = int(m[2], 16)
	return values


def main():
	if len(sys.argv) != 5:
		raise SystemExit(__doc__)
	image, build, objdump, overlay = sys.argv[1], Path(sys.argv[2]), sys.argv[3], sys.argv[4]
	objcopy = objdump.replace("objdump", "objcopy")
	retail = level_names.Image(overlay)
	# The image's symbols, with the // comments a linker script cannot hold.
	for kind in ("text", "data", "resident"):
		source = LEVELS / image / f"symbols_{kind}.txt"
		lines = source.read_text().splitlines() if source.exists() else []
		(build / f"link_{kind}.ld").write_text("".join(
			re.sub(r"\s*//.*$", "", l) + "\n" for l in lines if not l.startswith("//")), newline="\n")
	named = {}
	for kind in ("resident", "data", "text"):
		named.update(read_values(build / f"link_{kind}.ld"))
	inferred, replaced, nolo = {}, {}, []
	pieces = text_pieces(image)
	slotted = yaml.safe_load((DL / "config" / "decompiled_functions.yaml").read_text()).get("objects", {})
	script = (build / f"{image}.ld").read_text()
	for name in reuse_list(image):
		if name not in pieces:
			raise SystemExit(f"{image}: {name} is not a .text piece in overlay.yaml")
		address, size = pieces[name]
		source = OBJECTS / f"{name}.o"
		obj = build / "reuse" / f"{name}.o"
		sections = {s: n for s, n in object_sections(source, objdump).items() if n and not s.startswith(IGNORED)}
		bounds = slotted.get(name, {"slots": []})
		slots = sorted(bounds["slots"], key=lambda slot: slot["start"])
		others = {slot["object"] for slot in slots} - {name}
		if others:
			raise SystemExit(f"{image}: {name} has slots from other objects ({', '.join(sorted(others))})")
		slot_sections = {slot["section"] for slot in slots if slot["object"] == name}
		tables = {t for t in sections if re.fullmatch(r"(\.game_\w+)\.rodata(\.\d+)?", t)
			and re.fullmatch(r"(\.game_\w+)\.rodata(\.\d+)?", t)[1] in slot_sections}
		unplaced = set(sections) - {".text"} - slot_sections - tables
		if unplaced:
			raise SystemExit(f"{image}: {source} has sections that cannot be placed yet: {', '.join(sorted(unplaced))}")
		lines = [f"        {obj}(.text*);"]
		placed = {".text": address} if ".text" in sections else {}
		if slots:
			# Boot's layout for the file, moved to the piece's address.
			delta = address - bounds["text_start"]
			# Boot's allocation can include padding after the last function; the
			# functions themselves must fit in the piece.
			used = max(slot["start"] + sections.get(slot["section"], 0) for slot in slots) - bounds["text_start"]
			if used > size:
				raise SystemExit(f"{image}: {name} needs {used:#x} bytes from boot's layout, "
					f"more than its piece ({size:#x})")
			for slot in slots:
				placed[slot["section"]] = slot["start"] + delta
				lines += [
					f'        ASSERT(ABSOLUTE(.) <= 0x{slot["start"] + delta:X}, "{name}: code overlaps {slot["section"]}");',
					f'        . = ABSOLUTE(0x{slot["start"] + delta:X});',
					f'        {obj}({slot["section"]});',
					f'        ASSERT(ABSOLUTE(.) <= 0x{slot["end"] + delta:X}, "{name}: {slot["section"]} exceeds its slot");',
				]
			lines += [
				f'        ASSERT(ABSOLUTE(.) <= 0x{address + size:X}, "{name} exceeds its piece");',
				f'        . = ABSOLUTE(0x{address + size:X});',
			]
		else:
			pad = size - sections.get(".text", 0)
			if pad < 0:
				raise SystemExit(f"{image}: {source} .text is larger than its piece by {-pad:#x} bytes")
			if pad:
				lines[0] += f" . += {pad:#x};"
		relocatable = Relocatable(source)
		# Compiled functions under the 98% rule match boot only in logic, not bytes, and
		# hard-coded boot addresses do not move.
		bad = mismatches(relocatable, placed, retail.raw, retail.text_addr)
		if bad:
			raise SystemExit(f"{image}: {name} differs from the retail image in {len(bad)} words, "
				f"first at {bad[0]:#010x}")
		values = infer(relocatable, placed, retail.raw, retail.text_addr, tables)
		for table in sorted(tables):
			found = values.pop(table, set())
			if len(found) != 1:
				raise SystemExit(f"{image}: {name} jump table {table} has no single retail address")
			base = found.pop()
			bad = table_mismatches(relocatable, table, base, placed, retail)
			if bad:
				raise SystemExit(f"{image}: {name} jump table {table} differs from the retail data "
					f"in {len(bad)} words, first at {bad[0]:#010x}")
			nolo.append(f"    .reuse.{len(nolo)} 0x{base:X} (NOLOAD) : {{ {obj}({table}) }}")
		prefix = "boot." + name.replace("/", ".") + "."
		renames = {n: prefix + n for n in values if level_names.PLACEHOLDER.match(n)}
		# Labels the object defines under placeholder names (func_00440F88) are boot
		# addresses too; the image can have its own label of that name elsewhere.
		renames.update({n: prefix + n for n, shndx, _, bind, _ in relocatable.symbols
			if shndx not in (SHN_UNDEF, SHN_COMMON) and bind != 0 and level_names.PLACEHOLDER.match(n)})
		# A named variable whose references in this object all agree on a different
		# address is boot assembly reaching another variable as an offset from it
		# (LocalHostId + 0x2DAC). It gets this object's own value; boot should name
		# the real variable.
		offset_bases = sorted(n for n, v in values.items() if n not in renames and len(v) == 1
			and ((n in named and named[n] not in v) or (n in inferred and inferred[n] not in v)))
		for n in offset_bases:
			renames[n] = prefix + n
		if offset_bases:
			print(f"{image}: {name} reaches other variables through {', '.join(offset_bases)}")
		bad = sorted(n for n, v in values.items() if len(v) > 1)
		if bad:
			raise SystemExit(f"{image}: {name} references disagree with the retail image: {', '.join(bad[:5])}")
		for n, v in values.items():
			inferred[renames.get(n, n)] = next(iter(v))
		obj.parent.mkdir(parents=True, exist_ok=True)
		table = obj.with_suffix(".renames")
		table.write_text("".join(f"{a} {b}\n" for a, b in sorted(renames.items())), newline="\n")
		subprocess.run([objcopy, f"--redefine-syms={table}", str(source), str(obj)], check=True)
		# The rest of the image (jump tables, pointers) still names the piece's labels.
		replaced.update(piece_labels(f"{build}/asm/{name}.s"))
		asm = f"{build}/asm/{name}.o"
		text = f"        {asm}(.text*);"
		if text not in script:
			raise SystemExit(f"{image}: {asm} not found in {image}.ld")
		script = script.replace(text, "\n".join(lines))
		script = script.replace(f"{asm}(", f"{obj}(")
	if nolo:
		# Jump tables: the image's .data already holds their bytes.
		script = script.replace("    /DISCARD/ :", "\n".join(nolo) + "\n    /DISCARD/ :", 1)
	(build / f"{image}_link.ld").write_text(script, newline="\n")
	(build / "link_replaced.ld").write_text("/* Labels of the assembly replaced by boot objects. */\n" + "".join(
		f"{n} = 0x{v:08x};\n" for n, v in sorted(replaced.items())), newline="\n")
	(build / "link_inferred.ld").write_text("/* Symbols read back from the retail overlay. */\n" + "".join(
		f"{n} = 0x{v:08x};\n" for n, v in sorted(inferred.items()) if n not in named), newline="\n")


if __name__ == "__main__":
	main()
