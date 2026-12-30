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

A piece with a level source (code/game/levels/IMAGE/PIECE.cpp, see
tools/level_sources.py) is linked from BUILD_DIR/src/PIECE.o. Each of its
functions is a .game_NAME section, placed at the function's retail address and
checked against the retail words the same way. A function whose words differ
(C under the 98% rule) is still linked, inside its slot, and listed in
BUILD_DIR/nonmatching.txt; its references are not used to infer symbols.

A level source leaves out the functions that are the same as boot
(BUILD_DIR/same.txt). Each comes from boot's compiled function when boot has it
in C and it fits the slot (its symbols renamed per function), otherwise from the
split's assembly. Boot C under the 98% rule is linked too and listed in
nonmatching.txt, like level C. A SHARED(name, shared_name) line works the same way
with the shared source's object (build/levels/shared/src/PIECE.o, compiled from
code/game/levels/shared/PIECE.cpp without its INCLUDE_ASM). Both go into
BUILD_DIR/auto/PIECE.o.

  level_link.py IMAGE BUILD_DIR OBJDUMP OVERLAY [AS ARGS...]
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


def extract(source, keep, out):
	"""Write an object with only the sections in keep (old name -> new name) from source.

	objcopy -j refuses when a kept section's relocations name symbols defined in a
	dropped section (a variable in .data, a $LC constant in .rodata). Here each such
	symbol becomes an undefined global of the same name (a dropped section's own
	symbol gets the section's name), so infer() reads its value from the retail words.
	"""
	data = Path(source).read_bytes()
	ehdr = bytearray(data[:0x34])
	shoff, shentsize, shnum, shstrndx = struct.unpack_from("<I10xHHH", data, 0x20)
	headers = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]
	def text(table, offset):
		start = headers[table][4] + offset
		return data[start:data.index(b"\0", start)].decode()
	names = [text(shstrndx, h[0]) for h in headers]
	symtab = next(i for i, h in enumerate(headers) if h[1] == 2)
	symbols = [struct.unpack_from("<IIIBBH", data, headers[symtab][4] + 16 * k)
		for k in range(headers[symtab][5] // 16)]
	kept = [i for i, n in enumerate(names) if n in keep]
	if any(h[1] == 4 and h[7] in kept for h in headers):
		raise ValueError("has RELA relocations")
	rels = {h[7]: i for i, h in enumerate(headers) if h[1] == 9 and h[7] in kept}
	new_index = {old: k + 1 for k, old in enumerate(kept)}
	used = {info >> 8 for target in rels.values()
		for _, info in (struct.unpack_from("<II", data, headers[target][4] + 8 * k)
			for k in range(headers[target][5] // 8))}
	locals_, globals_, taken = [], [], set()
	for k, (st_name, value, size, info, other, shndx) in enumerate(symbols):
		if k == 0:
			continue
		name, bind, kind = text(headers[symtab][6], st_name), info >> 4, info & 0xf
		if shndx in new_index:
			entry = (name, value, size, info, other, new_index[shndx])
			(locals_ if bind == 0 else globals_).append((k, entry))
		elif shndx == SHN_UNDEF or shndx >= 0xff00:
			if k in used or bind != 0:
				(locals_ if bind == 0 else globals_).append((k, (name, value, size, info, other, shndx)))
		elif k in used:
			name = names[shndx] if kind == STT_SECTION else name
			while name in taken:
				name += "_"
			globals_.append((k, (name, 0, 0, 1 << 4, other, SHN_UNDEF)))
		else:
			continue
		taken.add(name)
	order = [(0, ("", 0, 0, 0, 0, 0))] + locals_ + globals_
	sym_index = {k: i for i, (k, _) in enumerate(order)}
	strtab = bytearray(b"\0")
	def add(table, s):
		offset = len(table)
		table += s.encode() + b"\0"
		return offset
	sym_bytes = b"".join(struct.pack("<IIIBBH", add(strtab, n) if n else 0, v, s, i, o, x)
		for _, (n, v, s, i, o, x) in order)
	shstr = bytearray(b"\0")
	sections = [(0, b"", (0,) * 10)]
	for old in kept:
		h = headers[old]
		body = b"" if h[1] == 8 else data[h[4]:h[4] + h[5]]
		sections.append((add(shstr, keep[names[old]]), body, h))
	rel_slots = {}
	for old in kept:
		if old in rels:
			h = headers[rels[old]]
			entries = [struct.unpack_from("<II", data, h[4] + 8 * k) for k in range(h[5] // 8)]
			body = b"".join(struct.pack("<II", o, (sym_index[i >> 8] << 8) | (i & 0xff)) for o, i in entries)
			rel_slots[len(sections)] = new_index[old]
			sections.append((add(shstr, ".rel" + keep[names[old]]), body, h))
	sym_slot = len(sections)
	sections.append((add(shstr, ".symtab"), sym_bytes, None))
	sections.append((add(shstr, ".strtab"), bytes(strtab), None))
	sections.append((add(shstr, ".shstrtab"), b"", None))
	sections[-1] = (sections[-1][0], bytes(shstr), None)
	body, offsets = bytearray(ehdr), []
	for _, chunk, _ in sections:
		while len(body) % 16:
			body.append(0)
		offsets.append(len(body))
		body += chunk
	while len(body) % 4:
		body.append(0)
	table_offset = len(body)
	for i, (name_offset, chunk, h) in enumerate(sections):
		if i == 0:
			fields = (0,) * 10
		elif i == sym_slot:
			fields = (name_offset, 2, 0, 0, offsets[i], len(chunk), sym_slot + 1, 1 + len(locals_), 4, 16)
		elif i > sym_slot:
			fields = (name_offset, 3, 0, 0, offsets[i], len(chunk), 0, 0, 1, 0)
		elif i in rel_slots:
			fields = (name_offset, 9, 0, 0, offsets[i], len(chunk), sym_slot, rel_slots[i], 4, 8)
		else:
			fields = (name_offset, h[1], h[2], 0, offsets[i], h[5], 0, 0, h[8], h[9])
		body += struct.pack("<10I", *fields)
	struct.pack_into("<I", body, 0x20, table_offset)
	struct.pack_into("<HHHH", body, 0x2e, 40, len(sections), len(sections) - 1, 0)
	struct.pack_into("<H", body, 0x32, len(sections) - 1)
	Path(out).write_bytes(bytes(body))


def infer(obj, placed, retail, text_addr, tables=(), skip=()):
	"""Undefined symbol -> set of values implied by the retail words at the object's address.

	References to the object's own jump table sections are inferred the same way,
	keyed by section name. Relocations at the addresses in skip (words that differ
	from retail) are not used.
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
			if base + offset in skip:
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


SOURCE_LABEL = re.compile(r"^\s*(?:[gadj]label|ehlabel)\s+(\S+)")


def source_labels(path):
	"""Every label a piece's assembly defines (jump table targets too), with its address."""
	labels, pending = {}, []
	for line in Path(path).read_text().splitlines():
		m = SOURCE_LABEL.match(line)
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
	if len(sys.argv) < 5:
		raise SystemExit(__doc__)
	image, build, objdump, overlay = sys.argv[1], Path(sys.argv[2]), sys.argv[3], sys.argv[4]
	# The assembler for level sources' left-out functions (the Makefile's LEVEL_SRC_AS).
	assembler = sys.argv[5:]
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
	import level_sources
	nonmatching = []
	reused = set(reuse_list(image))
	# Functions a level source leaves out because they are the same as boot (level_sources.py asm).
	twins = {}
	same_file = build / "same.txt"
	for line in (same_file.read_text().splitlines() if same_file.exists() else []):
		fields = line.split()
		if len(fields) == 3 and not line.startswith("#"):
			twins[(fields[0], fields[1])] = fields[2]
	manifest = yaml.safe_load((DL / "config" / "decompiled_functions.yaml").read_text())
	compiled = set(manifest.get("functions", {}))
	boot_object = {slot["section"][len(".game_"):]: slot["object"]
		for entry in slotted.values() for slot in entry.get("slots", [])}
	ld = objdump.replace("objdump", "ld")
	borrowed = shared_borrowed = fallback_count = 0
	# Why a left-out function used the split's assembly: function -> reason (BUILD_DIR/same_fallback.txt).
	why = {}
	# Shared level code (code/game/levels/shared/PIECE.cpp): shared name -> its piece. Each
	# compiles once, without its INCLUDE_ASM (build/levels/shared/src/PIECE.o holds only C).
	shared_piece = {}
	for path in sorted(level_sources.SHARED_DIR.rglob("*.cpp")) if level_sources.SHARED_DIR.is_dir() else []:
		text = path.read_text()
		spiece = path.relative_to(level_sources.SHARED_DIR).with_suffix("").as_posix()
		for n in [m[1] for m in re.finditer(r'^INCLUDE_ASM\("[^"]+", (\w+)\);', text, re.M)] + level_sources.SECTION.findall(text):
			shared_piece.setdefault(n, spiece)
	# Shared object -> {section: size}, read once. C without GAME_SECTION would never be linked.
	shared_sections = {}
	for spiece in sorted(set(shared_piece.values())):
		source = Path("build/levels/shared/src") / f"{spiece}.o"
		shared_sections[source] = object_sections(source, objdump) if source.exists() else {}
		if shared_sections[source].get(".text", 0):
			raise SystemExit(f"{image}: {source} has code in .text; each shared function needs"
				f" GAME_SECTION(name) (code/game/levels/shared/{spiece}.cpp)")

	def borrow_boot(piece, func, twin, start, end):
		"""Boot's compiled function twin for func (a SAME_AS_BOOT line), or None."""
		if twin not in compiled or twin not in boot_object:
			why[func] = f"{twin} is INCLUDE_ASM in boot"
			return None
		return borrow(func, twin, OBJECTS / f"{boot_object[twin]}.o", start, end, "boot")

	def borrow_shared(piece, func, twin, start, end):
		"""The shared source's compiled function twin for func (a SHARED line), or None."""
		if twin not in shared_piece:
			why[func] = f"{twin} is in no shared source (code/game/levels/shared/)"
			return None
		source = Path("build/levels/shared/src") / f"{shared_piece[twin]}.o"
		if f".game_{twin}" not in shared_sections[source]:
			why[func] = f"{twin} is INCLUDE_ASM in the shared source"
			return None
		return borrow(func, twin, source, start, end, "shared")

	def borrow(func, twin, source, start, end, kind):
		"""The compiled section for twin in source, made into an object for func at start, or None.

		Used when it fits the slot. A function that is not byte-exact must meet D29
		(at least 98% of its words, exact up to 0x100 bytes), have no jump table, and each symbol it references needs an
		image name or a value read from a word that matches retail. Its symbols are
		renamed per function, so they cannot clash with the image's.
		"""
		def no(reason):
			why[func] = f"{twin} {reason}"
			return None
		if not source.exists():
			return no(f"has no {kind} object ({source})")
		have = object_sections(source, objdump)
		section = f".game_{twin}"
		if section not in have:
			return no(f"has no section in its {kind} object")
		tables = [t for t in have if re.fullmatch(re.escape(section) + r"\.rodata(\.\d+)?", t)]
		out = build / "auto" / "fn" / f"{func}.o"
		out.parent.mkdir(parents=True, exist_ok=True)
		mine = f".game_{func}"
		try:
			extract(source, {section: mine, **{t: mine + t[len(section):] for t in tables}}, out)
		except ValueError as error:
			return no(f"cannot be taken out of its {kind} object: {error}")
		obj = Relocatable(out)
		if len(obj.bytes.get(mine, b"")) > end - start:
			return no("is larger than the slot")
		# Boot C under the 98% rule differs from retail here exactly as it does in boot.
		# It is linked anyway, and the link lists it in nonmatching.txt.
		bad = set(mismatches(obj, {mine: start}, retail.raw, retail.text_addr))
		if bad:
			# D29: at least 98% of the retail words identical at the same offset, and 100% for
			# a function of up to 0x100 bytes. Boot also holds unfinished C below the bar.
			total = (end - start) // 4
			match = (total - len(bad) - max(0, total - len(obj.bytes[mine]) // 4)) / total
			if end - start <= 0x100:
				return no(f"differs from retail in {len(bad)} words (small functions must be exact)")
			if match < 0.98:
				return no(f"differs from retail in {len(bad)} words ({100 * match:.1f}%, under 98%)")
		my_tables = {mine + t[len(section):] for t in tables}
		if bad and my_tables:
			return no(f"differs from retail in {len(bad)} words and has a jump table")
		# Only relocations at words that match retail give values, and in a function that is
		# not byte-exact only where both neighbours match too: in shifted code a word can
		# line up with a different retail instruction of the same form.
		values = infer(obj, {mine: start}, retail.raw, retail.text_addr, my_tables,
			{a for b in bad for a in (b - 4, b, b + 4)})
		if any(len(v) != 1 for v in values.values()):
			return no("has references that disagree")
		for table in my_tables:
			base = next(iter(values.pop(table, {None})))
			if base is None or table_mismatches(obj, table, base, {mine: start}, retail):
				return no("has a jump table that differs")
		prefix = f"{kind}.{func}."
		# Everything it defines, and every name the image does not have at the same address
		# (boot placeholders, boot-only names, offsets from a named variable): those get
		# this function's own value, so two borrowed functions cannot disagree.
		renames = {n: prefix + n for n, shndx, _, bind, _ in obj.symbols
			if n and shndx not in (SHN_UNDEF, SHN_COMMON) and bind != 0}
		renames.update({n: prefix + n for n, v in values.items() if n not in named or named[n] not in v})
		if bad:
			# The link reads no values back from a function that is not byte-exact, so
			# each reference needs an image name or a value from a word that matches.
			used = {obj.symbols[info >> 8][0] for _, info in obj.relocs.get(mine, [])
				if obj.symbols[info >> 8][1] in (SHN_UNDEF, SHN_COMMON)}
			unknown = sorted(n for n in used if n and n not in values and n not in named)
			if unknown:
				return no(f"differs from retail in {len(bad)} words and has references with no "
					f"retail value: {', '.join(unknown[:3])}")
			for n in values:
				if n in renames:
					inferred[renames[n]] = next(iter(values[n]))
		table = out.with_suffix(".renames")
		table.write_text("".join(f"{a} {b}\n" for a, b in sorted(renames.items())), newline="\n")
		subprocess.run([objcopy, f"--redefine-syms={table}", str(out)], check=True)
		return out

	for name in level_sources.source_pieces(image):
		if name not in pieces:
			raise SystemExit(f"{image}: code/game/levels/{image}/{name}.cpp is not a .text piece in overlay.yaml")
		if name in reused:
			raise SystemExit(f"{image}: {name} is in reuse.txt and has a level source; keep one")
		address, size = pieces[name]
		obj = build / "src" / f"{name}.o"
		auto = build / "auto" / f"{name}.o"
		own = {s: n for s, n in object_sections(obj, objdump).items() if n and not s.startswith(IGNORED)}
		funcs = level_sources.functions(f"{build}/asm/{name}.s")
		slots = [(f, vram, funcs[i + 1][1] if i + 1 < len(funcs) else address + size)
			for i, (f, vram, _) in enumerate(funcs)]
		left = [(f, start, end) for f, start, end in slots if f".game_{f}" not in own]
		# SHARED(name, shared_name) lines of this source.
		shares = dict(level_sources.SHARE.findall((level_sources.SOURCES / image / f"{name}.cpp").read_text()))
		missing = [f for f, _, _ in left if (name, f) not in twins and f not in shares]
		if missing:
			raise SystemExit(f"{image}: {obj} has no code for {', '.join(missing[:5])}"
				f"{' and more' if len(missing) > 5 else ''}; each function needs INCLUDE_ASM or C")
		# Left-out functions: the compiled boot or shared function where it can be linked, else
		# the split's assembly. A SHARED line wins over the boot test.
		parts, fallback = [], []
		for f, start, end in left:
			if f in shares:
				part = borrow_shared(name, f, shares[f], start, end)
				shared_borrowed += bool(part)
			else:
				part = borrow_boot(name, f, twins[(name, f)], start, end)
				borrowed += bool(part)
			if part:
				parts.append(part)
			else:
				fallback.append(f)
		fallback_count += len(fallback)
		auto.parent.mkdir(parents=True, exist_ok=True)
		folder = level_sources.asm_folder(image, build, name)
		asm = auto.with_suffix(".asm.s")
		asm.write_text("".join(f'.section .game_{f},"ax",@progbits\n.set noat\n.set noreorder\n'
			f'.include "{folder}/{f}.s"\n.set reorder\n.set at\n' for f in fallback), newline="\n")
		subprocess.run(assembler + [str(asm), "-o", str(auto.with_suffix(".asm.o"))], check=True)
		subprocess.run([ld, "-EL", "-r", "--no-warn-mismatch", str(auto.with_suffix(".asm.o"))]
			+ [str(p) for p in parts] + ["-o", str(auto)], check=True)
		automatic = {s: n for s, n in object_sections(auto, objdump).items() if n and not s.startswith(IGNORED)}
		holder = {}
		for objects, path in ((own, obj), (automatic, auto)):
			for s in objects:
				holder.setdefault(s, path)
		slot_sections = {f".game_{f}" for f, _, _ in slots}
		tables = {t for t in holder if re.fullmatch(r"(\.game_\w+)\.rodata(\.\d+)?", t)
			and re.fullmatch(r"(\.game_\w+)\.rodata(\.\d+)?", t)[1] in slot_sections}
		unplaced = set(holder) - slot_sections - tables
		if unplaced:
			raise SystemExit(f"{image}: {obj} has sections that cannot be placed yet: {', '.join(sorted(unplaced))}"
				" (a function outside GAME_SECTION, or data of its own)")
		lines = []
		for f, start, end in slots:
			section = f".game_{f}"
			lines += [
				f'        ASSERT(ABSOLUTE(.) <= 0x{start:X}, "{name}: code overlaps {section}");',
				f"        . = ABSOLUTE(0x{start:X});",
				f"        {holder[section]}({section});",
				f'        ASSERT(ABSOLUTE(.) <= 0x{end:X}, "{name}: {section} exceeds its slot");',
			]
		lines += [
			f'        ASSERT(ABSOLUTE(.) <= 0x{address + size:X}, "{name} exceeds its piece");',
			f"        . = ABSOLUTE(0x{address + size:X});",
		]
		defined = set()
		for path in (obj, auto):
			relocatable = Relocatable(path)
			placed = {f".game_{f}": start for f, start, _ in slots if holder[f".game_{f}"] == path}
			exact = {}
			for section, start in placed.items():
				bad = mismatches(relocatable, {section: start}, retail.raw, retail.text_addr)
				if bad:
					end = next(e for f, s0, e in slots if f".game_{f}" == section)
					nonmatching.append(f"0x{start:08x} 0x{end:08x} {len(bad)} {section[6:]} {name}")
				else:
					exact[section] = start
			mine = {t for t in tables if holder[t] == path}
			values = infer(relocatable, exact, retail.raw, retail.text_addr, mine)
			for table in sorted(mine):
				owner = re.fullmatch(r"(\.game_\w+)\.rodata(\.\d+)?", table)[1]
				if owner not in exact:
					raise SystemExit(f"{image}: {name} jump table {table} belongs to a function that is not "
						"byte-exact yet; its address cannot be read back from the retail code")
				found = values.pop(table, set())
				if len(found) != 1:
					raise SystemExit(f"{image}: {name} jump table {table} has no single retail address")
				base = found.pop()
				bad = table_mismatches(relocatable, table, base, placed, retail)
				if bad:
					raise SystemExit(f"{image}: {name} jump table {table} differs from the retail data "
						f"in {len(bad)} words, first at {bad[0]:#010x}")
				nolo.append(f"    .reuse.{len(nolo)} 0x{base:X} (NOLOAD) : {{ {path}({table}) }}")
			bad = sorted(n for n, v in values.items() if len(v) > 1 or (n in named and named[n] not in v))
			if bad:
				raise SystemExit(f"{image}: {name} references disagree with the retail image: {', '.join(bad[:5])}")
			for n, v in values.items():
				inferred[n] = next(iter(v))
			defined |= {n for n, shndx, _, bind, _ in relocatable.symbols if shndx not in (SHN_UNDEF, SHN_COMMON)}
		# Labels of functions now in C or taken from boot, and their jump table targets,
		# which the rest of the image still names.
		replaced.update({n: v for n, v in source_labels(f"{build}/asm/{name}.s").items() if n not in defined})
		piece_asm = f"{build}/asm/{name}.o"
		text = f"        {piece_asm}(.text*);"
		if text not in script:
			raise SystemExit(f"{image}: {piece_asm} not found in {image}.ld")
		script = script.replace(text, "\n".join(lines))
		script = script.replace(f"{piece_asm}(", f"{obj}(")
	(build / "same_fallback.txt").write_text("# function boot-or-shared-function reason: SAME_AS_BOOT or SHARED, linked from the split's assembly\n"
		+ "".join(f"{f} {r}\n" for f, r in sorted(why.items())), newline="\n")
	if borrowed or shared_borrowed or fallback_count:
		print(f"{image}: SAME_AS_BOOT and SHARED functions: {borrowed} linked from boot's compiled code, "
			f"{shared_borrowed} from the shared sources, {fallback_count} from the split's assembly")
	(build / "nonmatching.txt").write_text(
		"# start end differing-words function piece: level-source functions linked but not byte-exact\n"
		+ "".join(f"{line}\n" for line in nonmatching), newline="\n")
	if nonmatching:
		print(f"{image}: {len(nonmatching)} level-source functions are not byte-exact (see {build}/nonmatching.txt)")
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
