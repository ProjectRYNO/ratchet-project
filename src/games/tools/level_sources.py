#!/usr/bin/env python3
"""Level-only C++ sources for a level image's .text pieces.

A .text piece of a level image is built from C++ when
code/game/levels/IMAGE/PIECE.cpp exists (PIECE as in overlay.yaml, e.g.
game/camera or unknown/0061c190). The file is compiled like a boot game object
(SN GCC 2.95.3, tools/game_asm_parts.py), so every function, INCLUDE_ASM or C,
has its own .game_NAME section. tools/level_link.py places each section at the
function's retail address in the image.

  level_sources.py init ASSETS
      For every level image (each must be split), write or update the wrapper of
      each piece that is not unchanged from boot, and the shared sources. A
      function the same as boot is SAME_AS_BOOT(name, boot_name). One that two or
      more images have (the same masked words, once in each) is
      SHARED(name, shared_name) and is listed in code/game/levels/shared/PIECE.cpp,
      PIECE being the first image's piece (mp, then 00, 01, ...). Every other
      function is the image's own INCLUDE_ASM. C is never overwritten.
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
# ee-as reports some words it cannot build (ldc1 on the R5900) as an internal error.
ERROR = re.compile(r"^(.+?):(\d+): (?:Error:|Internal error)")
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
			name = current[0]
			# A function that a branch from elsewhere reaches is named after splat's local label
			# (00 0x570a5c, from the DNAS code); C needs a placeholder name.
			if name.startswith(".L"):
				name = f"func_{vram:08X}"
				local = re.compile(re.escape(current[0]) + r"\b")
				body = [local.sub(name, l) for l in body]
			out.append((name, vram, body))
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
		same = twins(retail.raw, bodies, funcs, retail.text_addr, boot)
		same_lines += [f"{piece} {name} {same[name]}\n" for name, _, _ in funcs if name in same]
		text = (SOURCES / image / f"{piece}.cpp").read_text()
		marked = dict(MARK.findall(text))
		covered = (set(re.findall(r'^INCLUDE_ASM\("[^"]+", (\w+)\);', text, re.M)) | set(SECTION.findall(text))
			| set(marked) | set(dict(SHARE.findall(text))))
		names = {f[0] for f in funcs}
		missing = names - covered
		extra = covered - names
		# A marker on a function that is not the same as boot (or names the wrong boot function).
		wrong = {n for n, b in marked.items() if n in names and same.get(n) != b}
		unmarked = {n for n in same if n in re.findall(r'^INCLUDE_ASM\("[^"]+", (\w+)\);', text, re.M)}
		if missing or extra or wrong or unmarked:
			print(f"{image}: code/game/levels/{image}/{piece}.cpp is out of date ({len(missing)} missing, "
				f"{len(extra)} extra, {len(wrong)} wrong SAME_AS_BOOT, {len(unmarked)} same as boot but INCLUDE_ASM); "
				"run make level-sources (after level-split of every image)")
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
		# A round that fails to assemble always turns a line into .byte, so only the rounds that
		# compare with retail count (ee-as stops at its first internal error, one word a round).
		rounds = 0
		while True:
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
			rounds += 1
			if rounds == 8:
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


# An operand that can hold an address: a symbol (%hi, %lo, %gp_rel), an offset from $gp, or
# the halves splat writes for a 32-bit value it cannot name, (0xX >> 16) and (0xX & 0xFFFF).
ADDRESS_OPERAND = re.compile(r"%(?:hi|lo|gp_rel)\(|\(\$(?:gp|28)\)|\(0x[0-9A-Fa-f]+ (?:>> 16|\& 0xFFFF)\)")
BYTE_WORD = re.compile(r"^\s*\.byte\s+0x[0-9A-Fa-f]+(?:\s*,\s*0x[0-9A-Fa-f]+){3}\s*$")


def address_words(lines):
	"""Per word of a split function: whether the word can hold an address.

	Those are the words with a symbol operand, a $gp offset, or a j/jal target, and the
	offsets from a register that holds an address: one set by lui, and what addiu, ori,
	addu, daddu or or make from it (splat leaves the %lo of a distant lui as a number).
	Every other word (offsets from a loaded pointer or an argument, constants, branches)
	must be the same in two copies of one function. The masked comparison
	(level_names.mask) cannot tell them apart. Registers are followed along branches: a
	word counts when a register may hold an address on any path to it.
	"""
	# (word, operand text) per word, None for a .byte word; label -> index of the next word.
	code, labels = [], {}
	for line in lines:
		m = COMMENT.match(line)
		if m:
			code.append((int.from_bytes(bytes.fromhex(m[3]), "little"), line[m.end():]))
		elif BYTE_WORD.match(line):
			code.append(None)
		else:
			label = re.match(r"\s*(\.L\w+):", line)
			if label:
				labels[label[1]] = len(code)
	# Successors: the next word, a branch's target (reached after its delay slot).
	succ = [{i + 1} if i + 1 < len(code) else set() for i in range(len(code))]
	for i, entry in enumerate(code[:-1]):
		if entry is None:
			continue
		word, operands = entry
		op, funct = word >> 26, word & 0x3f
		target = next((labels[t] for t in re.findall(r"\.L\w+", operands) if t in labels), None)
		if target is not None:
			succ[i + 1].add(target)
		if (op == 0 and funct == 0x08) or op == 2 or (op == 4 and (word >> 16) & 0x3ff == 0):
			# jr, j and b continue only at the target (or nowhere), after the delay slot.
			succ[i + 1].discard(i + 2)
	ins = [None] * len(code)
	out = [False] * len(code)
	# Code reached only through a jump table (no label) gets every register that may hold
	# an address on the way to it: the table is dispatched from code walked already.
	for start in range(len(code)):
		if ins[start] is not None:
			continue
		ins[start] = frozenset().union(*(s for s in ins[:start] if s is not None))
		work = [start]
		while work:
			step(work, code, succ, ins, out)
	return out


def step(work, code, succ, ins, out):
	"""One word of address_words' walk: apply it to the registers that may hold an
	address, mark it, and pass the result on to its successors."""
	i = work.pop()
	held = set(ins[i])
	entry = code[i]
	address = False
	if entry is not None:
		word, operands = entry
		op, rs, rt, rd = word >> 26, (word >> 21) & 31, (word >> 16) & 31, (word >> 11) & 31
		# lui is the high half of an address or of a constant; the mask hides it too.
		address = op in (2, 3, 0x0f) or bool(ADDRESS_OPERAND.search(operands))
		if op == 0x0f:
			held.add(rt)
		elif op in (0x08, 0x09, 0x0d, 0x18, 0x19):
			# addi, addiu, ori, daddi, daddiu: an address plus an offset is an address.
			address = address or rs in held
			(held.add if rs in held else held.discard)(rt)
		elif op in MEMORY_OPS:
			address = address or rs in held
			if op in GPR_LOADS:
				held.discard(rt)
		elif op == 0 and word & 0x3f in (0x21, 0x2d, 0x25):
			# addu, daddu, or: an address plus an index is an address.
			(held.add if rs in held or rt in held else held.discard)(rd)
		elif op == 0 and word & 0x3f == 0x09:
			held -= CALLER_SAVED
		elif op == 0:
			held.discard(rd)
		elif op == 3:
			held -= CALLER_SAVED
		elif op in (0x0a, 0x0b, 0x0c, 0x0e, 0x1a, 0x1b):
			held.discard(rt)
	out[i] = out[i] or address
	for j in succ[i]:
		if j < 0 or j >= len(code):
			continue
		merged = frozenset(held) | (ins[j] or frozenset())
		if ins[j] is None or merged != ins[j]:
			ins[j] = merged
			work.append(j)


# Loads and stores whose low 16 bits are an offset from a base register.
GPR_LOADS = {0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x37, 0x1e, 0x1a, 0x1b, 0x26, 0x22}
MEMORY_OPS = GPR_LOADS | {0x28, 0x29, 0x2b, 0x2a, 0x2e, 0x3f, 0x1f, 0x2c, 0x2d, 0x31, 0x39, 0x35, 0x3d, 0x36, 0x3e}
# Registers a call may change: at, v0-v1, a0-a3, t0-t9, ra.
CALLER_SAVED = set(range(1, 16)) | {24, 25, 31}


def same_code(raw_a, lo_a, address_a, raw_b, lo_b, address_b, addresses):
	"""Whether two functions with the same masked words also agree on every word that
	cannot hold an address (addresses is address_words of the first)."""
	i, j = (address_a - lo_a) // 4, (address_b - lo_b) // 4
	return all(is_address or raw_a[i + k] == raw_b[j + k] for k, is_address in enumerate(addresses)
		if i + k < len(raw_a) and j + k < len(raw_b))


def split_function(path, name, cache={}):
	"""The lines of one function in a split .s file (glabel to endlabel)."""
	if path not in cache:
		cache[path] = Path(path).read_text().splitlines()
	lines = cache[path]
	start = next((i for i, l in enumerate(lines) if re.match(rf"\s*glabel\s+{re.escape(name)}\s*$", l)), None)
	if start is None:
		return []
	end = next((i for i in range(start, len(lines)) if re.match(rf"\s*endlabel\s+{re.escape(name)}\s*$", lines[i])), len(lines))
	return lines[start:end]


def boot_bodies(boot):
	"""Masked words of every split boot function -> [(name, .s path, address)] (the masked
	test is tools/include_asm_inventory.py's; twins() then checks the other words)."""
	import include_asm_inventory as inventory
	bodies = {}
	end = boot.text_addr + 4 * len(boot.raw)
	for sub in ("matchings", "nonmatchings"):
		for path, found in inventory.read_split(DL / "code" / "asm" / sub / "game").items():
			for name, address, size in found:
				if boot.text_addr <= address < end:
					words = inventory.words_of(boot.raw, boot.text_addr, address, size)
					if words:
						bodies.setdefault(words, []).append((name, path, address))
	return bodies


def twins(image_words, bodies, funcs, text_addr, boot):
	"""Function name -> the boot function with the same code, for one piece.

	Masked words find the candidates. Words that cannot hold an address must then be
	equal too: a level's own version of a boot function often differs only in a struct
	offset, which the mask hides.
	"""
	import include_asm_inventory as inventory
	out = {}
	for name, vram, body in funcs:
		m = next((SIZE.match(l) for l in body if SIZE.match(l)), None)
		if m:
			words = inventory.words_of(image_words, text_addr, vram, int(m[1], 16))
			for bname, path, address in bodies.get(words, ()):
				addresses = address_words(split_function(path, bname))[:len(words)]
				if addresses and same_code(boot.raw, boot.text_addr, address, image_words, text_addr, vram, addresses):
					out[name] = bname
					break
	return out


SHARED_DIR = SOURCES / "shared"


def image_order():
	"""Level images, mp first: the first image with a shared function owns it."""
	return sorted(level_names.parse_levels(), key=lambda image: (image != "mp", image))


def compatible(owner, other):
	"""Whether two copies of the same masked words are plausibly one function.

	Masked words hide what a reference points at, so two small functions that read
	different variables look the same. Copies in two pieces named for different boot
	files, or with two different real names, are not taken as one function.
	"""
	(_, opiece, oname), (_, piece, name) = owner, other
	unknown = opiece.startswith("unknown/") or piece.startswith("unknown/")
	if opiece != piece and not unknown:
		return False
	placeholder = re.compile(r"^func_[0-9A-Fa-f]{8}$")
	if not placeholder.match(oname) and not placeholder.match(name):
		import level_proto_names
		return level_proto_names.base_name(oname) == level_proto_names.base_name(name)
	return True


def plan(assets):
	"""For every level image: its source pieces, and which functions are shared.

	Needs every image's split (make level-split LEVEL=<image>). Returns
	(images, shared, files): images[image] = [(piece, funcs, same)] with same the boot
	twins of the piece; shared[(image, name)] = shared_name; files[shared_piece] =
	[(shared_name, owner_image, owner_piece)] in owner order.
	"""
	import include_asm_inventory as inventory
	order = image_order()
	missing = [i for i in order if not (DL / "build" / "levels" / i / "asm").is_dir()]
	if missing:
		raise SystemExit(f"no split for {', '.join(missing)}: run make level-split LEVEL=<image> for each first")
	bodies = None
	images, seen, raws = {}, {}, {}
	for image in order:
		same_pieces, boot, img = unchanged(image, assets)
		raws[image] = img
		if bodies is None:
			bodies = boot_bodies(boot)
		pieces = text_pieces(image)
		build = DL / "build" / "levels" / image
		images[image] = []
		for piece in (p for p in pieces if p not in same_pieces):
			funcs = functions(build / "asm" / f"{piece}.s")
			same = twins(img.raw, bodies, funcs, img.text_addr, boot)
			images[image].append((piece, funcs, same))
			for name, vram, body in funcs:
				m = next((SIZE.match(l) for l in body if SIZE.match(l)), None)
				words = inventory.words_of(img.raw, img.text_addr, vram, int(m[1], 16)) if m else ()
				if name not in same and words:
					seen.setdefault(words, []).append((image, piece, name))
	vram = {(image, name): v for image, entries in images.items() for _, funcs, _ in entries for name, v, _ in funcs}
	addresses = {(image, name): address_words(body) for image, entries in images.items()
		for _, funcs, _ in entries for name, _, body in funcs}
	groups = []
	for words, copies in seen.items():
		counts = {}
		for image, _, _ in copies:
			counts[image] = counts.get(image, 0) + 1
		# Code repeated within one image is not shared from it: which copy is which is unknown.
		copies = [c for c in copies if counts[c[0]] == 1]
		if len({c[0] for c in copies}) < 2:
			continue
		# Copies whose other words differ too (a struct offset, a constant) are different
		# functions: each class of equal copies is its own group, owned by its first image.
		classes = []
		for c in sorted(copies, key=lambda c: order.index(c[0])):
			for members in classes:
				owner = members[0]
				if compatible(owner, c) and same_code(raws[owner[0]].raw, raws[owner[0]].text_addr,
						vram[(owner[0], owner[2])], raws[c[0]].raw, raws[c[0]].text_addr,
						vram[(c[0], c[2])], addresses[(owner[0], owner[2])][:len(words)]):
					members.append(c)
					break
			else:
				classes.append([c])
		groups += [(members[0], members) for members in classes if len(members) >= 2]
	# In owner order, so the first owner of a name keeps it.
	groups.sort(key=lambda g: (order.index(g[0][0]), vram[(g[0][0], g[0][2])]))
	shared, files, names = {}, {}, {}
	for owner, members in groups:
		oimage, opiece, oname = owner
		# Placeholder names are addresses, which repeat from image to image: a shared one
		# names its owner unless that is mp (func_01_004734A0).
		m = re.fullmatch(r"func_([0-9A-Fa-f]{8})", oname)
		if m and oimage != "mp":
			oname = f"func_{oimage}_{m[1]}"
		elif oname in names:
			# One name for two different functions in two images (a level's own version of a
			# function): the later owner's copy is named for its image.
			oname = f"{oname}_{oimage}"
		if oname in names:
			raise SystemExit(f"shared name {oname} is used by two different functions "
				f"({names[oname]} and {opiece})")
		names[oname] = opiece
		files.setdefault(opiece, []).append((oname, oimage, opiece, owner[2]))
		for image, _, name in members:
			shared[(image, name)] = oname
	# Shared files list their functions in the owners' order.
	for piece in files:
		files[piece].sort(key=lambda f: (order.index(f[1]), vram[(f[1], f[3])]))
	return images, shared, files


def init(assets):
	"""Write or update every level image's wrappers and the shared sources."""
	images, shared, files = plan(assets)
	written = updated = 0
	for image, entries in images.items():
		pieces = text_pieces(image)
		for piece, funcs, same in entries:
			path = SOURCES / image / f"{piece}.cpp"
			folder = asm_folder(image, "build/levels/" + image, piece)
			def entry(name, folder=folder, same=same, image=image):
				if name in same:
					return f"SAME_AS_BOOT({name}, {same[name]});"
				if (image, name) in shared:
					return f"SHARED({name}, {shared[(image, name)]});"
				return f'INCLUDE_ASM("{folder}", {name});'
			if path.exists():
				updated += update(path, [f[0] for f in funcs], entry)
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
			] + [entry(name) for name, _, _ in funcs]
			path.parent.mkdir(parents=True, exist_ok=True)
			path.write_text("\n".join(lines) + "\n", newline="\n")
			written += 1
		own = sum(1 for _, funcs, same in entries for name, _, _ in funcs
			if name not in same and (image, name) not in shared)
		print(f"{image}: {len(entries)} level sources; {own} functions of its own, "
			f"{sum(1 for k in shared if k[0] == image)} shared, {sum(len(s) for _, _, s in entries)} same as boot")
	for piece, entries in files.items():
		path = SHARED_DIR / f"{piece}.cpp"
		where = {name: (owner, opiece, local) for name, owner, opiece, local in entries}
		def entry(name, where=where):
			owner, opiece, local = where[name]
			line = f'INCLUDE_ASM("{asm_folder(owner, "build/levels/" + owner, opiece)}", {name});'
			# A qualified placeholder (func_01_004734A0): the owner's file keeps its own name.
			return line if local == name else f"{line} // {local}.s"
		if path.exists():
			updated += update(path, [e[0] for e in entries], entry, SHARED_HEADER)
			continue
		lines = [
			f"// Shared level code, .text piece {piece}.",
			"// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,",
			*SHARED_HEADER,
			'#include "common.h"',
			'#include "game_section.h"',
			'#include "level_source.h"',
			"",
		] + [entry(name) for name, _, _, _ in entries]
		path.parent.mkdir(parents=True, exist_ok=True)
		path.write_text("\n".join(lines) + "\n", newline="\n")
		written += 1
	# Shared files whose functions are all gone.
	for path in sorted(SHARED_DIR.rglob("*.cpp")) if SHARED_DIR.is_dir() else []:
		piece = path.relative_to(SHARED_DIR).with_suffix("").as_posix()
		if piece not in files:
			print(f"{path.relative_to(DL)}: no shared functions left; delete it once its C has moved")
	print(f"wrote {written} sources, updated {updated}; {len(files)} shared sources with "
		f"{sum(len(e) for e in files.values())} functions")


INCLUDE = re.compile(r'^INCLUDE_ASM\("([^"]+)", (\w+)\);')
SECTION = re.compile(r"(?:GAME_SECTION|JUNK_ASM)\((\w+)")


HEADER = [
	'// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot',
	"// function boot_name byte for byte: decompile it in boot's source. SHARED(name,",
	"// shared_name) marks one that other level images have too: decompile it once, in",
	"// code/game/levels/shared/. The build links the compiled function, or the split's",
	"// assembly. INCLUDE_ASM lines are this image's own.",
]
SHARED_HEADER = [
	'// "Shared level code". Each function here is in two or more level images (and not in',
	"// boot); their level sources list it as SHARED(name, shared_name). Decompile it here,",
	"// once: every image links the compiled function. INCLUDE_ASM points at the split of the",
	"// first image that has it (mp, then 00, 01, ...); a trailing comment names the .s file",
	"// when the shared name was qualified. Write C with GAME_SECTION and the shared name, exact",
	"// to the letter, and check it with that image's level-check, then every image that lists it.",
]
MARK = re.compile(r"^SAME_AS_BOOT\((\w+), (\w+)\);", re.M)
SHARE = re.compile(r"^SHARED\((\w+), (\w+)\);", re.M)


def listed(line):
	"""The function an INCLUDE_ASM, SAME_AS_BOOT or SHARED line is for, or None."""
	m = INCLUDE.match(line)
	if m:
		return m[2]
	m = MARK.match(line) or SHARE.match(line)
	return m[1] if m else None


def update(path, names, entry, header=None):
	"""Bring an existing wrapper's INCLUDE_ASM, SAME_AS_BOOT and SHARED lines in line with the piece.

	entry(name) gives the line a function without C should have. Lines are converted
	as that changes (a boot match, a function becoming shared). Functions the split no
	longer has are dropped, or renamed in place when a new function takes the same
	position; new functions get a line before the next function's line. C
	(GAME_SECTION, JUNK_ASM) is left alone. Returns 1 if the file changed.
	"""
	header = header or HEADER
	text = path.read_text()
	lines = text.split("\n")
	current = set(names)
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
	# Lines follow entry(): INCLUDE_ASM, SAME_AS_BOOT or SHARED, with current names.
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
		if l.startswith(('// "Level sources".', '// "Shared level code".')):
			k = i + 1
			while k < len(lines) and lines[k].startswith("// ") and not lines[k].startswith("// Level image"):
				k += 1
			lines[i:k] = header
			break
	if '#include "level_source.h"' not in lines:
		at = next((i + 1 for i, l in enumerate(lines) if l == '#include "game_section.h"'), 0)
		lines.insert(at, '#include "level_source.h"')
	new = "\n".join(lines)
	if new == text:
		return 0
	if converted:
		print(f"{path.relative_to(DL)}: {converted} lines changed (INCLUDE_ASM, SAME_AS_BOOT, SHARED)")
	path.write_text(new, newline="\n")
	return 1


NOTE = re.compile(r"\s*// same as boot \S+\s*$")


def main():
	if len(sys.argv) == 3 and sys.argv[1] == "init":
		init(sys.argv[2])
	elif len(sys.argv) >= 6 and sys.argv[1] == "asm":
		write_asm(sys.argv[2], Path(sys.argv[3]), sys.argv[4], sys.argv[5:])
	else:
		raise SystemExit(__doc__)


if __name__ == "__main__":
	main()
