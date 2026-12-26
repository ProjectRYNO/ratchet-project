#!/usr/bin/env python3
"""Map OpenRAC rac4-decomp functions to ProjectRYNO dl functions and verify each pair.

usage: py -3 -I src/games/tools/openrac_map.py src/games/dl OPENRAC_CHECKOUT \
           src/games/dl/DOCS/symbols/OPENRAC_FUNCTION_MAP.tsv
(also writes OPENRAC_FUNCTION_MAP_REJECTED.tsv beside it)

OpenRAC rac4-decomp (MIT) is a separate Deadlocked decompilation of the same NTSC-U disc (SCUS-97465).
Every OpenRAC function row in config/us/map.tsv that lies in the main image is paired with the
ProjectRYNO function that starts at the same address, and is kept only when:
  1. exactly one OpenRAC source claims the address, and exactly one ProjectRYNO function starts there
     (identical copies of one function under two asm directories count as one);
  2. the sizes are equal;
  3. verified_by "bytes": OpenRAC's committed fingerprint (config/us/functions.tsv; SHA-1 of the
     function's words with only address fields masked, its tools/inventory.py identity()) equals the
     fingerprint computed here from the retail words in ProjectRYNO's code/asm/nonmatchings/*.s;
     verified_by "address": OpenRAC has no fingerprint for the function, but it is in the game .text
     section, where every one of the fingerprinted functions agrees byte for byte.
Anything else (core.text and net.text without fingerprints, different boundaries, different sizes)
goes to the _REJECTED file with the reason. The script reads OpenRAC's committed tables only and runs
none of OpenRAC's code.
"""
import hashlib, os, re, struct, sys

ryno, orac, out_path = sys.argv[1:4]
rej_path = out_path[:-4] + "_REJECTED.tsv" if out_path.endswith(".tsv") else out_path + ".rejected"


def openrac_commit():
	g = os.path.join(orac, ".git")
	try:
		head = open(os.path.join(g, "HEAD")).read().strip()
		if head.startswith("ref: "):
			ref = head[5:]
			rp = os.path.join(g, *ref.split("/"))
			if os.path.exists(rp):
				return open(rp).read().strip()
			for line in open(os.path.join(g, "packed-refs")):
				if line.strip().endswith(" " + ref):
					return line.split()[0]
		return head
	except OSError:
		return "unknown"

# --- OpenRAC identity()/fingerprint(), reimplemented from tools/inventory.py (US disc constants) ---
MEM = {0x1A, 0x1B, 0x1E, 0x1F, *range(0x20, 0x30), 0x31, 0x36, 0x37, 0x39, 0x3E, 0x3F}
RESIDENT_END = 0x21E180
NET_TEXT = 0x1E9A000


def is_resident(a):
	return a < RESIDENT_END or a >= NET_TEXT


def identity(w, address):
	w = list(w)
	while w and w[-1] == 0:
		w.pop()
	hi = RESIDENT_END >> 16
	net_hi = NET_TEXT >> 16
	tainted, grew = set(), True
	while grew:
		grew = False
		for x in w:
			op, rs, rt, rd = x >> 26, (x >> 21) & 31, (x >> 16) & 31, (x >> 11) & 31
			new = None
			if op == 0x0F and 0x10 <= x & 0xFFFF < 0x200:
				new = rt
			elif op in (0x09, 0x19) and rs in tainted:
				new = rt
			elif op == 0 and x & 0x3F in (0x21, 0x2D, 0x25) and (rs in tainted or rt in tainted):
				new = rd
			if new and new not in tainted:
				tainted.add(new)
				grew = True
	out, resident = [], {}
	for k, x in enumerate(w):
		op, rs, rt, imm = x >> 26, (x >> 21) & 31, (x >> 16) & 31, x & 0xFFFF
		if op in (2, 3):
			target = ((address + 4 * k) & 0xF0000000) | ((x & 0x3FFFFFF) << 2)
			if not (address and is_resident(target)):
				x &= 0xFC000000
		elif op == 0x0F:
			resident[rt] = 0x10 <= imm < hi or net_hi <= imm < 0x200
			if 0x10 <= imm < 0x200 and not resident[rt]:
				x &= 0xFFFF0000
		elif rs in resident and resident[rs] and (op in MEM or op in (0x09, 0x0D, 0x19)) and rs != 29:
			pass
		elif rs == 28 and op >= 8:
			x &= 0xFFFF0000
		elif (op in MEM or op in (0x09, 0x0D, 0x19)) and rs != 29:
			small = imm < 0x1000 or imm >= 0xF000
			if rs in tainted or (rs != 0 and op != 0x0D and not small):
				x &= 0xFFFF0000
		out.append(x)
	return struct.pack("<%dI" % len(out), *out)


def fingerprint(w, address):
	return hashlib.sha1(identity(w, address)).hexdigest()[:16]


# --- ProjectRYNO: every function's retail words from its splat .s ---
WORD = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/")
BYTES = re.compile(r"^\s*\.byte 0x([0-9A-F]{2}), 0x([0-9A-F]{2}), 0x([0-9A-F]{2}), 0x([0-9A-F]{2})\s*$", re.I)
HEAD = re.compile(r"^nonmatching ([A-Za-z_0-9$.]+), 0x([0-9A-Fa-f]+)")
ours = {}   # address -> (name, size, words, relpath)
asm_root = os.path.join(ryno, "code", "asm", "nonmatchings")
for d, _, files in os.walk(asm_root):
	for f in files:
		if not f.endswith(".s"):
			continue
		p = os.path.join(d, f)
		name = size = start = None
		words = []
		for line in open(p, errors="replace"):
			m = HEAD.match(line)
			if m:
				name, size = m.group(1), int(m.group(2), 16)
				continue
			if line.startswith("endlabel"):
				break
			m = WORD.match(line)
			if m:
				if start is None:
					start = int(m.group(1), 16)
				words.append(int.from_bytes(bytes.fromhex(m.group(2)), "little"))
				continue
			m = BYTES.match(line)
			if m and start is not None:
				words.append(int.from_bytes(bytes(int(g, 16) for g in m.groups()), "little"))
		if name is None or start is None:
			continue
		if len(words) * 4 != size:
			print("warning: %s has %d words for size 0x%x" % (p, len(words), size), file=sys.stderr)
		rel = os.path.relpath(p, ryno).replace(os.sep, "/")
		ours.setdefault(start, []).append((name, size, words, rel))

# --- OpenRAC committed tables ---
fps = {}
for line in open(os.path.join(orac, "config", "us", "functions.tsv")):
	if line.startswith("#"):
		continue
	c = line.rstrip("\n").split("\t")
	if len(c) >= 4 and c[0].startswith("func_"):
		fps[c[0]] = (int(c[2]), c[3])
names = {}
for line in open(os.path.join(orac, "config", "names.tsv"), encoding="utf-8"):
	c = line.rstrip("\n").split("\t")
	if len(c) >= 2 and c[0].startswith("func_"):
		names[c[0]] = c[1]
rows, seen = [], set()
for line in open(os.path.join(orac, "config", "us", "map.tsv"), encoding="utf-8"):
	if line.startswith("#") or not line.strip():
		continue
	c = line.rstrip("\n").split("\t")
	if len(c) < 6:
		continue
	src_name, src_file, status, cat, places, close = c[:6]
	for pl in ([] if places == "-" else places.split(",")):
		prog, sec, a, n = pl.split(":")
		if prog != "main":
			continue
		rows.append((int(a, 16), int(n), sec, src_name, src_file, status, cat, close))

verified, rejected = [], []
# several OpenRAC sources claiming one address are ambiguous
claims = {}
for r in rows:
	claims.setdefault(r[0], set()).add(r[4])
starts = sorted(ours)
import bisect
def containing(a):
	k = bisect.bisect_right(starts, a) - 1
	if k >= 0:
		s0 = starts[k]
		for nm, sz, _, rp in ours[s0]:
			if s0 <= a < s0 + sz:
				return "inside ProjectRYNO %s (+0x%x)" % (nm, a - s0)
	return "no ProjectRYNO function covers it"
for a, n, sec, src_name, src_file, status, cat, close in sorted(rows):
	key = (a, src_file)
	if key in seen:
		continue
	seen.add(key)
	orac_key = cat.split(",")[0] if cat else src_name
	desc = names.get(orac_key, names.get(src_name, ""))
	info = (a, n, sec, orac_key, desc, src_file, status, close)
	if len(claims[a]) > 1:
		rejected.append(info + ("", "", "ambiguous: several OpenRAC sources claim this address"))
		continue
	cand = ours.get(a)
	if not cand:
		rejected.append(info + ("", "", "no ProjectRYNO function starts here; " + containing(a)))
		continue
	if len({(x[0], x[1], tuple(x[2])) for x in cand}) > 1:
		rejected.append(info + (",".join(x[0] for x in cand), ",".join(x[3] for x in cand), "several different ProjectRYNO functions start here"))
		continue
	rname, rsize, rwords, _ = cand[0]
	rpath = ",".join(sorted(x[3] for x in cand))
	if rsize != n:
		rejected.append(info + (rname, rpath, "size differs: ProjectRYNO 0x%x, OpenRAC 0x%x" % (rsize, n)))
		continue
	fp = fps.get(orac_key)
	if fp is not None:
		mine = fingerprint(rwords, a)
		if fp[1] != mine or fp[0] != n:
			rejected.append(info + (rname, rpath, "fingerprint differs: ProjectRYNO %s, OpenRAC %s" % (mine, fp[1])))
			continue
		verified.append(info + (rname, rpath, "bytes"))
	elif sec == ".text":
		verified.append(info + (rname, rpath, "address"))
	else:
		rejected.append(info + (rname, rpath, "same address and size, but OpenRAC has no fingerprint and %s has no byte evidence" % sec))

with open(out_path, "w", newline="\n", encoding="utf-8") as o:
	o.write("# OpenRAC rac4-decomp -> ProjectRYNO dl function map. Generated by src/games/tools/openrac_map.py; do not edit by hand.\n")
	o.write("# OpenRAC commit %s. %d pairs: %d verified by bytes, %d by address (see the script's docstring). Rejected rows: %s.\n" % (openrac_commit(), len(verified), sum(r[-1] == "bytes" for r in verified), sum(r[-1] == "address" for r in verified), os.path.basename(rej_path)))
	o.write("# ryno_name\taddress\tsize\tsection\tverified_by\topenrac_key\topenrac_name\topenrac_source\topenrac_status\topenrac_closeness\tryno_asm\n")
	for a, n, sec, k, desc, srcf, st, cl, rname, rpath, why in sorted(verified, key=lambda r: r[0]):
		o.write("%s\t0x%08x\t0x%x\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n" % (rname, a, n, sec, why, k, desc, srcf, st, cl, rpath))
with open(rej_path, "w", newline="\n", encoding="utf-8") as o:
	o.write("# OpenRAC main-image functions NOT paired with a ProjectRYNO function, and why. Generated by src/games/tools/openrac_map.py; OpenRAC commit %s.\n" % openrac_commit())
	o.write("# address\tsize\tsection\topenrac_key\topenrac_name\topenrac_source\topenrac_status\topenrac_closeness\tryno_name\tryno_asm\treason\n")
	for a, n, sec, k, desc, srcf, st, cl, rname, rpath, why in rejected:
		o.write("0x%08x\t0x%x\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n" % (a, n, sec, k, desc, srcf, st, cl, rname, rpath, why))
from collections import Counter
print("ours: %d start addresses; OpenRAC main rows: %d; mapped %d %s; rejected %d" % (len(ours), len(seen), len(verified), dict(Counter(r[-1] for r in verified)), len(rejected)))
print(Counter(r[-1].split(";")[0].split(":")[0] for r in rejected).most_common())
