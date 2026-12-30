#!/usr/bin/env python3
"""List the Deadlocked functions still to decompile: boot INCLUDE_ASM and level image code.

Run from dl/ in a private container copy, after `make rom && make split`,
`make level-split LEVEL=<image>` and, for current match numbers, `make elf` and
`python3 ../tools/function_progress.py dl --elf build/boot_elf.elf` (writes build/progress):

  python3 ../tools/include_asm_inventory.py --image mp \\
      --out DOCS/levels/INCLUDE_ASM_INVENTORY.md --csv DOCS/levels/INCLUDE_ASM_INVENTORY_mp.csv

Without --out the Markdown goes to stdout and the CSV to DOCS/levels.

Inputs (paths relative to dl/):
  code/game/**/*.cpp, *.c          INCLUDE_ASM lines: what boot still has as assembly
  code/asm/{matchings,nonmatchings}/game/**/*.s
                                   boot split, one file per function: address and size
  build/progress/FUNCTIONS.csv     match status of compiled functions (function_progress.py);
                                   falls back to DOCS/progress/FUNCTIONS.csv (see --functions-csv)
  config/SCUS_974.65.yaml          boot file map; files in core.text stay resident
  config/levels/levels.txt         the level images and the overlay each comes from
  config/levels/<image>/overlay.yaml, reuse.txt
                                   the image's .text pieces and the boot files it links as objects
  build/levels/<image>/asm/**/*.s  the image's split: every function, its address and size
  ../assets/dl/boot.elf, ../assets/dl/levels/<id>/code/overlay.elf
                                   retail code, compared with tools/level_names.py's masking;
                                   every image's overlay is searched for the Images count

Every image function is put in one class:
  same     masked words equal a boot function's: decompile it in boot
  changed  a boot function changed for the image: it has a boot function's real name, or it
           sits in a boot file's piece, has MIN_WORDS words or more and is SIMILAR alike to one
           of that file's functions (difflib ratio of masked words)
  new      everything else: unknown/ pieces, moby update code that boot lacks, multiplayer
           guber classes, camera and sound table entries
"""
import argparse
import csv
import difflib
import re
import struct
import sys
from pathlib import Path

import level_config
import level_names

DL = level_names.DL
ASM_LINE = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/")
NONMATCHING = re.compile(r"^nonmatching (\S+), 0x([0-9A-Fa-f]+)", re.M)
INCLUDE_ASM = re.compile(r'^\s*INCLUDE_ASM\("([^"]+)",\s*(\w+)\s*\)', re.M)
DRAFT = re.compile(r"^\s*#ifndef (GAME_DRAFT_\w+)\s*$")
SUFFIX = re.compile(r"_[0-9a-f]{8}$")
# A function in a boot file's piece is a changed copy when at least this alike to one of the
# file's functions; short functions look alike too easily, so they need a name match.
SIMILAR = 0.8
HINT = 0.6
MIN_WORDS = 16
MANGLED = re.compile(r"^(\w+?)__(?:F|C\d|\d)")
PLAIN = re.compile(r"^\w+?__F")


def base_name(name):
	"""GCC 2.95 mangled name without its signature: Update__9LocalHero -> Update."""
	m = MANGLED.match(name)
	return m[1] if m else name


def words_of(raw, lo, address, size):
	"""Masked words of a function with its trailing zero words dropped."""
	i = (address - lo) // 4
	words = [level_names.mask(w) for w in raw[i:i + size // 4]]
	while words and words[-1] == 0:
		words.pop()
	return tuple(words)


def read_s(path):
	"""Functions in one split .s file: [(name, address, size)]."""
	text = path.read_text(errors="replace")
	found = []
	for m in NONMATCHING.finditer(text):
		# The first instruction after the label gives the address.
		for line in text[m.end():].splitlines():
			a = ASM_LINE.match(line)
			if a:
				found.append((m[1], int(a[1], 16), int(m[2], 16)))
				break
			if line.startswith("nonmatching "):
				break
	return found


def read_split(root):
	"""Every function in a split tree: {path.s: [(name, address, size)]}."""
	return {path: read_s(path) for path in sorted(root.rglob("*.s"))}


def segment_blocks(yaml_text):
	"""{segment name: (rom start, vram, [(rom, kind, file)])} from a splat yaml."""
	out = {}
	for block in re.split(r"\n(?=  - name:)", yaml_text):
		m = re.match(r"  - name: (\S+)", block)
		start = re.search(r"^    start: (0x[0-9A-Fa-f]+)", block, re.M)
		vram = re.search(r"^    vram: (0x[0-9A-Fa-f]+)", block, re.M)
		if not (m and start and vram):
			continue
		files = [(int(f[0], 16), f[1], f[2]) for f in
			re.findall(r"^      - \[(0x[0-9A-Fa-f]+), (\w+), ([\w./]+)\]", block, re.M)]
		out[m[1]] = (int(start[1], 16), int(vram[1], 16), files)
	return out


def read_csv_status(path):
	"""{name: (slot_match, differing_bytes)} for compiled functions."""
	status = {}
	if not path.exists():
		return status
	with open(path, newline="", encoding="utf-8") as f:
		for row in csv.DictReader(f):
			if row["implementation"] == "compiled":
				status[row["name"]] = (row["slot_match"], row["differing_bytes"])
	return status


def status_text(state, measured):
	if state == "asm":
		return "INCLUDE_ASM"
	match, diff = measured or ("not_measured", "")
	if match == "matching":
		return "C, exact"
	if match == "nonmatching":
		return f"C, {diff} bytes differ"
	return "C, not measured"


def read_reuse(path):
	if not path.exists():
		return set()
	return {l.split("#", 1)[0].strip() for l in path.read_text().splitlines()} - {""}


class Boot:
	def __init__(self, assets, csv_path):
		self.elf = level_names.Image(assets / "boot.elf")
		self.status = read_csv_status(csv_path)
		blocks = segment_blocks((DL / "config" / "SCUS_974.65.yaml").read_text())
		self.core_files = {f for _, kind, f in blocks["core.text"][2] if kind in ("c", "cpp")}
		self.level_files = level_config.boot_files()
		# Every split boot function, with the source file it belongs to.
		self.functions = []
		for sub, state in (("matchings", "compiled"), ("nonmatchings", "asm")):
			root = DL / "code" / "asm" / sub
			for path, found in read_split(root / "game").items():
				key = path.parent.relative_to(root).as_posix()
				for name, address, size in found:
					# The file is named for the source's function; the label can differ (libc_exit: exit).
					self.functions.append(dict(name=name, stem=path.stem, address=address, size=size,
						file=key, state=state))
		lo = self.elf.text_addr
		hi = lo + 4 * len(self.elf.raw)
		self.by_key = {}
		self.by_name = {}
		self.by_base = {}
		self.by_file = {}
		for f in self.functions:
			self.by_name.setdefault(f["name"], f)
			self.by_base.setdefault(base_name(f["name"]), []).append(f)
			self.by_file.setdefault(f["file"], []).append(f)
			if lo <= f["address"] < hi:
				f["words"] = words_of(self.elf.raw, lo, f["address"], f["size"])
				self.by_key.setdefault(f["words"], []).append(f)

	def describe(self, f):
		return status_text(f["state"], self.status.get(f["stem"], self.status.get(f["name"])))

	def include_asm(self):
		"""INCLUDE_ASM entries from the source tree: [(source, split file, name, draft)]."""
		out = []
		for path in sorted((DL / "code" / "game").rglob("*")):
			# code/game/levels/ holds level-image sources, which the boot ELF does not contain.
			if path.suffix not in (".c", ".cpp") or path.relative_to(DL / "code" / "game").parts[0] == "levels":
				continue
			text = path.read_text(errors="replace")
			lines = text.splitlines()
			for m in INCLUDE_ASM.finditer(text):
				folder = m[1].split("/code/asm/nonmatchings/", 1)[-1]
				line = text.count("\n", 0, m.start())
				draft = DRAFT.match(lines[line - 1]) if line else None
				out.append((path.relative_to(DL).as_posix(), folder, m[2], draft[1] if draft else ""))
		return out


class Level:
	def __init__(self, image, assets):
		levels = level_names.parse_levels()
		if image not in levels:
			raise SystemExit(f"{image}: not in config/levels/levels.txt")
		self.image = image
		self.elf = level_names.Image(assets / "levels" / levels[image][0] / "code" / "overlay.elf")
		config = DL / "config" / "levels" / image
		self.reuse = read_reuse(config / "reuse.txt")
		blocks = segment_blocks((config / "overlay.yaml").read_text())
		start, vram, files = blocks["text"]
		lo = self.elf.text_addr
		hi = lo + 4 * len(self.elf.raw)
		self.pieces = []
		for i, (rom, _, name) in enumerate(files):
			end = files[i + 1][0] + vram - start if i + 1 < len(files) else hi
			self.pieces.append(dict(name=name, address=rom + vram - start, end=end))
		asm = DL / "build" / "levels" / image / "asm"
		if not asm.is_dir():
			raise SystemExit(f"{asm}: run `make level-split LEVEL={image}` first")
		self.functions = []
		for piece in self.pieces:
			path = asm / f"{piece['name']}.s"
			if not path.exists():
				raise SystemExit(f"{path}: missing; rerun `make level-split LEVEL={image}`")
			found = read_s(path)
			piece["functions"] = []
			for name, address, size in found:
				f = dict(name=name, address=address, size=size, piece=piece["name"],
					words=words_of(self.elf.raw, lo, address, size))
				piece["functions"].append(f)
				self.functions.append(f)
		self.piece_of = {p["name"]: p for p in self.pieces}
		self.tags = self.table_tags()

	def table_tags(self):
		"""Functions the image's moby, camera and sound tables point at."""
		tags = {}

		def table(name):
			address, size, raw = self.elf.sections[name]
			return struct.unpack_from(f"<{size // 4}I", raw)

		w = table("lvl.vtbl")
		for i in range(0, len(w) - 2, 3):
			if w[i] == 0xffffffff:
				break
			tags.setdefault(w[i + 1], []).append(f"update of moby class {w[i]} (0x{w[i]:x})")
		w = table("lvl.camvtbl")
		for i in range(0, len(w) - 4, 5):
			if w[i] == 0xffffffff:
				break
			for role, target in zip(("Activate", "Init", "Update", "Exit"), w[i + 1:i + 5]):
				tags.setdefault(target, []).append(f"camera type {w[i]} {role}")
		w = table("lvl.sndvtbl")
		for i in range(0, len(w) - 1, 2):
			if w[i] == 0xffffffff:
				break
			tags.setdefault(w[i + 1], []).append(f"sound table entry {w[i]}")
		return tags

	def mark(self, boot):
		"""Set each piece's state: reused, unchanged (whole masked boot file), changed or unknown."""
		files = boot.level_files
		boot_end = boot.elf.text_addr + 4 * len(boot.elf.words)
		for piece in self.pieces:
			key = SUFFIX.sub("", piece["name"])
			piece["file"] = "" if key.startswith("unknown/") else key
			piece["state"] = "changed" if piece["file"] else ""
			for k, (lo, kind, name) in enumerate(files):
				if name != key:
					continue
				hi = files[k + 1][0] if k + 1 < len(files) else boot_end
				words = boot.elf.words[(lo - boot.elf.text_addr) // 4:(hi - boot.elf.text_addr) // 4]
				while words and words[-1] == 0:
					words = words[:-1]
				at = (piece["address"] - self.elf.text_addr) // 4
				if words and self.elf.words[at:at + len(words)] == words:
					piece["state"] = "unchanged"
			if piece["name"] in self.reuse:
				piece["state"] = "reused"
		for f in self.functions:
			f["state"] = self.piece_of[f["piece"]]["state"]

	def presence(self, assets, functions):
		"""Count the level images whose .text holds each function's masked code."""
		for f in functions:
			f["images"] = 1
		for image, (source, _) in level_names.parse_levels().items():
			if image == self.image:
				continue
			other = level_names.Image(assets / "levels" / source / "code" / "overlay.elf")
			hay = struct.pack(f"<{len(other.words)}I", *other.words)
			for f in functions:
				if not f["words"]:
					continue
				needle = struct.pack(f"<{len(f['words'])}I", *f["words"])
				at = hay.find(needle)
				while at >= 0 and at % 4:
					at = hay.find(needle, at + 1)
				if at >= 0:
					f["images"] += 1


def classify(boot, level):
	for f in level.functions:
		key = SUFFIX.sub("", f["piece"])
		f["file"] = key if not key.startswith("unknown/") else ""
		f["tags"] = list(level.tags.get(f["address"], []))
		same = boot.by_key.get(f["words"]) if f["words"] else None
		if same:
			pick = [b for b in same if b["name"] == f["name"]] or [b for b in same if b["file"] == key] or same
			f["cls"], f["boot"], f["ratio"] = "same", pick[0], 1.0
			continue
		# Placeholder names (func_<address>) say nothing: boot and image addresses differ.
		named = None if level_names.PLACEHOLDER.match(f["name"]) else boot.by_name.get(f["name"])
		if not named and PLAIN.match(f["name"]):
			# A plain function named with its signature (Foo__Fi) is boot's Foo in the same file.
			bases = [b for b in boot.by_base.get(base_name(f["name"]), []) if "words" in b and b["file"] == key]
			named = bases[0] if bases else None
		if named and "words" in named:
			f["cls"], f["boot"] = "changed", named
			f["ratio"] = difflib.SequenceMatcher(None, f["words"], named["words"], autojunk=False).ratio()
			continue
		best, ratio = None, 0.0
		n = len(f["words"])
		for b in boot.by_file.get(key, []) if f["file"] else []:
			m = len(b.get("words", ()))
			if not m or not n or not 0.5 <= m / n <= 2:
				continue
			sm = difflib.SequenceMatcher(None, f["words"], b["words"], autojunk=False)
			if sm.real_quick_ratio() < max(ratio, HINT) or sm.quick_ratio() < max(ratio, HINT):
				continue
			r = sm.ratio()
			if r > ratio:
				best, ratio = b, r
		if best and ratio >= SIMILAR and n >= MIN_WORDS:
			f["cls"], f["boot"], f["ratio"] = "changed", best, ratio
		else:
			f["cls"], f["boot"], f["ratio"] = "new", None, 0.0
			if best and n >= MIN_WORDS:
				f["tags"].append(f"resembles `{best['name']}` ({ratio * 100:.0f}%)")


def h(n):
	return f"0x{n:x}"


def kb(n):
	return f"{n / 1024:.1f} KB" if n >= 1024 else f"{n} B"


def table(head, rows):
	out = ["| " + " | ".join(head) + " |", "| " + " | ".join(
		"---:" if c.split()[0] in ("Size", "Functions", "Similar", "Images", "Changed", "New", "Left", "Only",
			"Same", "Files", "Boot", "Drafts", "Compiled", "Bytes") else "---"
		for c in head) + " |"]
	out += ["| " + " | ".join(str(c) for c in r) + " |" for r in rows]
	return "\n".join(out)


def report(boot, level, assets, csv_path, functions_csv):
	image = level.image
	entries = boot.include_asm()
	sizes = {(f["file"], f["stem"]): (f["address"], f["size"]) for f in boot.functions if f["state"] == "asm"}
	missing = [e for e in entries if (e[1], e[2]) not in sizes]
	if missing:
		sys.exit(f"{len(missing)} INCLUDE_ASM entries have no split .s (first {missing[0]}); run `make split`")
	level.mark(boot)
	classify(boot, level)
	left = [f for f in level.functions if f["cls"] != "same"]
	level.presence(assets, left)
	images = len(level_names.parse_levels())
	same_keys = {f["words"] for f in level.functions if f["cls"] == "same"}
	states = {}
	for p in level.pieces:
		if p["file"]:
			states.setdefault(p["file"], set()).add(p["state"])

	def mp_state(key):
		if key in boot.core_files:
			return "core (resident)"
		found = states.get(key, set())
		for state, text in (("reused", "reused"), ("unchanged", "unchanged, not reused"), ("changed", "changed")):
			if state in found:
				return text
		return f"no {image} piece"

	files = {}
	for source, key, name, draft in entries:
		address, size = sizes[(key, name)]
		d = files.setdefault(key, dict(source=source, count=0, bytes=0, drafts=0, same=0))
		d["count"] += 1
		d["bytes"] += size
		d["drafts"] += bool(draft)
	for f in boot.functions:
		if f["state"] == "asm" and f["file"] in files and f.get("words") in same_keys:
			files[f["file"]]["same"] += 1
	order = {"reused": 0, "unchanged, not reused": 1, "changed": 2, f"no {image} piece": 3, "core (resident)": 4}

	def under(key):
		"""Compiled functions of a boot file below 100%."""
		out = []
		for f in boot.by_file.get(key, []):
			if f["state"] == "compiled":
				match, diff = boot.status.get(f["stem"], boot.status.get(f["name"], ("not_measured", "")))
				if match == "nonmatching":
					out.append((f["name"], f["address"], f["size"], diff))
		return sorted(out, key=lambda x: x[1])

	out = []
	w = out.append
	w(f"# What is left to decompile: boot INCLUDE_ASM and level image `{image}`\n")
	w(f"Generated by `tools/include_asm_inventory.py --image {image}`; do not edit by hand. "
		"Regenerate it with the commands at the end. The full per-function list, boot and "
		f"`{image}`, is [{csv_path.name}]({csv_path.name}).\n")
	w(f"Match status of compiled boot code comes from `{functions_csv}`. A function counts as "
		"finished at 98% or better (simple functions at 100%). A boot file that a level image links "
		"as an object must be byte-exact, though: one function under 100% stops the image from "
		"reusing the whole file. Inside a level source (`code/game/levels/<image>/`), a function the "
		"same as boot is a `SAME_AS_BOOT` line and links boot's compiled function when it meets that "
		"bar. A function that two or more images have and boot does not is a `SHARED` line, "
		"decompiled once in `code/game/levels/shared/` and linked into each image the same way; the "
		"image's own functions are INCLUDE_ASM lines until they get C.\n")

	# Summary.
	groups = {"core": [0, 0, 0], "update": [0, 0, 0], "other": [0, 0, 0]}
	for key, d in files.items():
		g = "core" if key in boot.core_files else "update" if key.startswith("game/update/") else "other"
		groups[g][0] += 1
		groups[g][1] += d["count"]
		groups[g][2] += d["bytes"]

	def count(fs):
		return [len(fs), kb(sum(f["size"] for f in fs))]

	by_cls = {c: [f for f in level.functions if f["cls"] == c] for c in ("same", "changed", "new")}
	same_asm = [f for f in by_cls["same"] if f["boot"]["state"] == "asm"]
	same_c = [f for f in by_cls["same"] if f["boot"]["state"] != "asm"]
	only = [f for f in left if f["images"] == 1]
	everywhere = [f for f in left if f["images"] == images]
	pieces_placed = [p for p in level.pieces if p["file"]]
	w("## Summary\n")
	w(table(["Group", "Files", "Functions", "Size"], [
		["Boot INCLUDE_ASM in `game/`, outside `game/update/` and core", groups["other"][0], groups["other"][1], kb(groups["other"][2])],
		["Boot INCLUDE_ASM in `game/update/` (moby and camera update code)", groups["update"][0], groups["update"][1], kb(groups["update"][2])],
		["Boot INCLUDE_ASM in core (`game/lib*`, resident, never in a level image)", groups["core"][0], groups["core"][1], kb(groups["core"][2])],
		[f"`{image}` functions, all", len(level.pieces), *count(level.functions)],
		[f"`{image}` same as boot, boot has it as INCLUDE_ASM", "", *count(same_asm)],
		[f"`{image}` same as boot, boot has it in C", "", *count(same_c)],
		[f"`{image}` changed from boot", "", *count(by_cls["changed"])],
		[f"`{image}` new (no boot copy)", "", *count(by_cls["new"])],
		[f"... changed or new, found in all {images} level images", "", *count(everywhere)],
		[f"... changed or new, found only in `{image}`", "", *count(only)],
	]))
	w("")
	w(f"`{image}` has {len(level.pieces)} `.text` pieces. {len(pieces_placed)} are named for boot files "
		f"({len(states)} distinct), {sum(p['state'] in ('reused', 'unchanged') for p in level.pieces)} of them "
		f"unchanged from boot and {sum(p['state'] == 'reused' for p in level.pieces)} linked as boot objects "
		f"(`config/levels/{image}/reuse.txt`). The other {len(level.pieces) - len(pieces_placed)} are `unknown/` "
		"pieces with no boot file.\n")
	w("Words used below:\n")
	w(f"- **reused**: `reuse.txt` links the boot object into `{image}`, so the boot file must stay "
		"byte-exact. **unchanged, not reused**: the image holds the same code as the whole boot file but "
		"still links assembly, usually because a compiled function is under 100% (next section). "
		f"**changed**: the image has its own version of the file. **no {image} piece**: no piece is named "
		f"for the file; some of its functions can still appear elsewhere in the image (`Same in {image}`).")
	w("- **same**: the function's words equal a boot function's with address fields masked, as "
		"`tools/level_names.py` compares them. Decompile it in boot; the level source's "
		"`SAME_AS_BOOT` line stays as it is.")
	w(f"- **changed**: a boot function changed for the image. It has a boot function's name, or it sits "
		f"in a boot file's piece, is at least {MIN_WORDS} words long and its masked words are at least "
		f"{int(SIMILAR * 100)}% alike to one of that file's functions (`Similar`, difflib ratio).")
	w("- **new**: no boot copy: `unknown/` pieces, moby update code boot does not have, the multiplayer "
		"guber classes, camera and sound table entries. A note `resembles X (NN%)` names the closest "
		f"function of the piece's boot file when it is {int(HINT * 100)}% or more alike.")
	w(f"- **Images**: how many of the {images} level images contain the function's masked code, searched "
		f"in each retail overlay's `.text`. {images} means shared gameplay code, 1 means only `{image}`. "
		"Changed or new code with 2 or more is usually a `SHARED` line in the level source (code an "
		"image holds twice stays its own); the level source says which.")
	w("- **Drafts**: functions with an unfinished `#ifndef GAME_DRAFT_...` replacement in the source.\n")

	# Cheap wins.
	w(f"## Cheap wins: boot files `{image}` would reuse if they were exact\n")
	w(f"These boot files are unchanged in `{image}` but not in `reuse.txt`. The listed compiled "
		"functions meet the 98% rule in boot but are not byte-exact. Matching them to 100% lets the image "
		"link the boot object. Files with no such function are held back for another reason (hard-coded "
		"boot addresses or `$gp` offsets, layout, build); see LEVELS_WORK.md task 1.\n")
	rows = []
	for key in sorted(k for k, v in states.items() if "unchanged" in v):
		u = under(key)
		if u:
			for name, address, size, diff in u:
				rows.append([f"`{key}`", f"`{name}`", h(address), h(size), diff])
		else:
			rows.append([f"`{key}`", "(none under 100%)", "", "", ""])
	w(table(["File", "Function", "Address", "Size", "Bytes differ"], rows))
	w("")

	def file_rows(keys):
		rows = []
		for key in sorted(keys, key=lambda k: (order[mp_state(k)], -files[k]["bytes"], k)):
			d = files[key]
			rows.append([f"`{d['source']}`", mp_state(key), d["count"], kb(d["bytes"]),
				d["same"] if key not in boot.core_files else "", d["drafts"] or "", len(under(key)) or ""])
		return rows

	head = ["Source", image, "Functions", "Size", f"Same in {image}", "Drafts", "Compiled under 100%"]
	w("## Boot INCLUDE_ASM by file\n")
	w(f"Files `{image}` links as objects come first, then files it holds unchanged, then changed files, "
		f"each by size. `Same in {image}` counts the file's INCLUDE_ASM functions that `{image}` holds "
		"unchanged: decompiling them in boot covers the image too. Every function is in the CSV "
		"(`section` = `boot`).\n")
	w("### `game/` outside `game/update/`\n")
	w(table(head, file_rows([k for k in files if not k.startswith("game/update/") and k not in boot.core_files])))
	w("")
	w("### `game/update/` (moby and camera update code)\n")
	w("Not worked on yet. Each file is one moby class (`moby<class>`) or camera type (`camera<type>`).\n")
	w(table(head, file_rows([k for k in files if k.startswith("game/update/")])))
	w("")
	w("### Core libraries (resident)\n")
	w("Core stays loaded under every level, so level images never contain these.\n")
	w(table(head, file_rows([k for k in files if k in boot.core_files])))
	w("")

	# Level image.
	w(f"## `{image}` .text\n")
	w(f"Every function in the `{image}` split (`build/levels/{image}/asm`), compared with every boot "
		f"function. A piece named for a boot file runs until the next boot file's first matched function, "
		"so a changed piece can hold a long run of new code (`game/update/moby9479` in `mp` holds update "
		"code for dozens of moby classes boot does not have). The `Moby classes` column lists the classes "
		"whose update function, from `lvl.vtbl`, is in the piece.\n")
	pieces = []
	for p in level.pieces:
		fs = p["functions"]
		c = {k: sum(f["size"] for f in fs if f["cls"] == k) for k in ("same", "changed", "new")}
		n = {k: sum(1 for f in fs if f["cls"] == k) for k in ("same", "changed", "new")}
		c["only"] = sum(f["size"] for f in fs if f["cls"] != "same" and f["images"] == 1)
		classes = sorted({int(t.split()[4]) for f in fs for t in f["tags"] if t.startswith("update of moby class")})
		pieces.append((p, c, n, classes))
	pieces.sort(key=lambda x: (-(x[1]["changed"] + x[1]["new"]), x[0]["address"]))

	def class_list(classes):
		if len(classes) > 6:
			return f"{len(classes)}: " + ", ".join(map(str, classes[:5])) + ", ..."
		return ", ".join(map(str, classes))

	w(f"### Pieces by bytes left to write\n")
	w(f"`Left` is changed plus new; `Only {image}` is the part of it no other image has. Pieces with "
		"nothing left are in the next table.\n")
	rows = []
	for p, c, n, classes in pieces:
		if c["changed"] + c["new"] == 0:
			continue
		rows.append([f"`{p['name']}`", h(p["address"]), p["state"] or "unknown", n["changed"], n["new"],
			kb(c["changed"] + c["new"]), kb(c["only"]), n["same"], kb(c["same"]), class_list(classes)])
	w(table(["Piece", "Address", "Piece state", "Changed", "New", "Left", f"Only {image}", "Same",
		"Same size", "Moby classes"], rows))
	w("")
	w(f"### Pieces whose functions are all the same as boot\n")
	w("Nothing image-specific to write: decompile these in boot. `Boot asm` counts the functions boot "
		"still has as INCLUDE_ASM.\n")
	rows = []
	for p, c, n, classes in sorted(pieces, key=lambda x: (-x[1]["same"], x[0]["address"])):
		if c["changed"] + c["new"]:
			continue
		asm = [f for f in p["functions"] if f["boot"]["state"] == "asm"]
		rows.append([f"`{p['name']}`", p["state"], n["same"], kb(c["same"]), len(asm) or "",
			kb(sum(f["size"] for f in asm)) if asm else ""])
	w(table(["Piece", "Piece state", "Functions", "Size", "Boot asm", "Boot asm size"], rows))
	w("")
	w(f"### Changed and new functions, per piece\n")
	w("Pieces in the order of the table above; functions by address. `Note` gives the table entry that "
		"points at a function, or the boot function a changed one resembles and its boot status.\n")
	for p, c, n, classes in pieces:
		fs = [f for f in p["functions"] if f["cls"] != "same"]
		if not fs:
			continue
		w(f"#### `{p['name']}`\n")
		w(f"{kb(c['changed'] + c['new'])} left: {n['changed']} changed, {n['new']} new; {n['same']} same as boot. "
			f"Piece state: {p['state'] or 'unknown'}.\n")
		rows = []
		for f in fs:
			note = list(f["tags"])
			if f["boot"]:
				b = f["boot"]
				rel = "same name" if b["name"] == f["name"] else f"like `{b['name']}`"
				note.append(f"{rel} in `{b['file']}` ({boot.describe(b)})")
			rows.append([f"`{f['name']}`", h(f["address"]), h(f["size"]), f["cls"],
				f"{f['ratio'] * 100:.0f}%" if f["cls"] == "changed" else "", f["images"], "; ".join(note)])
		w(table(["Function", "Address", "Size", "Class", "Similar", "Images", "Note"], rows))
		w("")

	w("## Regenerate\n")
	w("In the container, in a private copy of `src/games` (not the shared `/ProjectRYNO` checkout), from `dl/`:\n")
	w("```sh\nmake rom && make split\n"
		f"make level-split LEVEL={image}\n"
		"make -j16 elf && python3 ../tools/function_progress.py dl --elf build/boot_elf.elf   # writes build/progress\n"
		f"python3 ../tools/include_asm_inventory.py --image {image} \\\n"
		f"    --out DOCS/levels/INCLUDE_ASM_INVENTORY.md --csv DOCS/levels/{csv_path.name}\n```\n")
	md = "\n".join(out) + "\n"

	rows = []
	for source, key, name, draft in entries:
		address, size = sizes[(key, name)]
		rows.append(dict(section="boot", piece="", file=key, name=name, address=h(address), size=h(size),
			cls="INCLUDE_ASM", similar="", images="", boot_function=name, boot_file=key,
			boot_status="INCLUDE_ASM", state=mp_state(key), note=draft))
	for f in level.functions:
		b = f["boot"]
		rows.append(dict(section=image, piece=f["piece"], file=f["file"], name=f["name"], address=h(f["address"]),
			size=h(f["size"]), cls=f["cls"], similar=f"{f['ratio'] * 100:.0f}" if b else "",
			images=f.get("images", ""), boot_function=b["name"] if b else "", boot_file=b["file"] if b else "",
			boot_status=boot.describe(b) if b else "", state=f["state"] or "unknown", note="; ".join(f["tags"])))
	return md, rows


def main():
	ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	ap.add_argument("--image", default="mp", help="level image from config/levels/levels.txt (default mp)")
	ap.add_argument("--out", type=Path, help="write the Markdown here (default: stdout)")
	ap.add_argument("--csv", type=Path, help="write the per-function CSV here "
		"(default: INCLUDE_ASM_INVENTORY_<image>.csv beside --out, else in DOCS/levels)")
	ap.add_argument("--functions-csv", type=Path, help="function_progress.py output "
		"(default build/progress/FUNCTIONS.csv, else DOCS/progress/FUNCTIONS.csv)")
	ap.add_argument("--assets", type=Path, default=DL.parent / "assets" / "dl")
	args = ap.parse_args()
	functions_csv = args.functions_csv
	if functions_csv is None:
		functions_csv = DL / "build" / "progress" / "FUNCTIONS.csv"
		if not functions_csv.exists():
			functions_csv = DL / "DOCS" / "progress" / "FUNCTIONS.csv"
	csv_path = args.csv or ((args.out.parent if args.out else DL / "DOCS" / "levels") /
		f"INCLUDE_ASM_INVENTORY_{args.image}.csv")
	boot = Boot(args.assets, functions_csv)
	level = Level(args.image, args.assets)
	try:
		shown = functions_csv.resolve().relative_to(DL).as_posix()
	except ValueError:
		shown = functions_csv.as_posix()
	md, rows = report(boot, level, args.assets, csv_path, shown)
	if args.out:
		args.out.write_text(md, newline="\n")
	else:
		sys.stdout.write(md)
	with open(csv_path, "w", newline="", encoding="utf-8") as f:
		writer = csv.DictWriter(f, fieldnames=list(rows[0]), lineterminator="\n")
		writer.writeheader()
		writer.writerows(rows)
	print(f"{args.image}: {len(level.functions)} functions; wrote {csv_path}", file=sys.stderr)


if __name__ == "__main__":
	main()
