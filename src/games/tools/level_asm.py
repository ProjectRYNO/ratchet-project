#!/usr/bin/env python3
"""Assemble a level image's split assembly, keeping bytes the assembler rejects.

Level images keep some data inside .text, which splat disassembles as instructions
the R5900 assembler refuses (sdc1, lld, scd, swc2 and similar). Each rejected line
carries its original bytes in splat's comment, so it is rewritten as a .byte
directive and the file is assembled again until it assembles cleanly. A $gp-relative
operand splat could not name, a branch or word naming a local label defined in
another piece, and a call to an address that starts no function (both data in .text)
are also kept as their original bytes.

  level_asm.py SOURCE.s OBJECT.o [assembler arguments...]
"""
import re
import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
from asm_preprocess import bytes_directive, preprocess_line  # noqa: E402

ERROR = re.compile(r"^\{standard input\}:(\d+): Error:")
# splat writes a $gp-relative operand with no symbol as the address's low half, which
# is not the gp offset; $gp is fixed, so the original word is already correct.
GP_LOW = re.compile(r"\$gp\b.*\(0x[0-9A-Fa-f]+ & 0xFFFF\)|\(0x[0-9A-Fa-f]+ & 0xFFFF\)\(\$gp\)")
LOCAL = re.compile(r"\.L[0-9A-Fa-f]{8}\b")
# splat's short-form name for a call target that starts no function (data in .text).
NOT_FUNC = re.compile(r"\bfunc_[0-9A-Fa-f]{1,7}\b")
COMMENT = re.compile(r"^(\s*)/\*\s*\w+\s+\w+\s+([0-9A-Fa-f]{8})\s*\*/")


def mismatched(lines, output, assembler):
	"""Lines whose assembled word differs from splat's recorded original word.

	Data in .text can disassemble as an instruction that encodes back differently
	(unused bits set in a VU op, for example). Words with relocations are skipped;
	the linker fills those in.
	"""
	expected = []
	section = None
	for number, line in enumerate(lines):
		m = re.match(r"\s*\.section\s+(\S+?),?\s", line + " ")
		if m:
			section = m[1]
		m = COMMENT.match(line)
		if m and section in (".text", None):
			expected.append((number, bytes.fromhex(m[2])))
	if not expected:
		return []
	prefix = assembler[:-2] if assembler.endswith("as") else assembler
	binary = output + ".text.bin"
	subprocess.run([prefix + "objcopy", "-O", "binary", "-j", ".text", output, binary], check=True)
	data = Path(binary).read_bytes()
	Path(binary).unlink()
	relocs = set()
	dump = subprocess.run([prefix + "objdump", "-r", "-j", ".text", output], capture_output=True, text=True).stdout
	for row in dump.splitlines():
		m = re.match(r"^([0-9a-f]{8})\s+R_", row)
		if m:
			relocs.add(int(m[1], 16) & ~3)
	wrong = []
	for offset, (number, word) in enumerate(expected):
		at = 4 * offset
		if at not in relocs and data[at:at + 4] != word:
			wrong.append(number)
	return wrong


def main():
	source, output, assembler = sys.argv[1], sys.argv[2], sys.argv[3:]
	lines = [preprocess_line(line) for line in Path(source).read_text().splitlines(keepends=True)]
	lines = [re.sub(r"^\s*\.(?:ent|end)\b.*", "", line) for line in lines]
	# Local labels this file defines; a reference to any other one is a data word in
	# .text that only looks like a branch into a neighbouring piece.
	defined = {m[0] for line in lines for m in [re.match(r"\s*(\.L[0-9A-Fa-f]{8}):", line)] if m}
	for i, line in enumerate(lines):
		m = COMMENT.match(line)
		if m and (GP_LOW.search(line) or NOT_FUNC.search(line.split("*/", 1)[-1]) or any(l not in defined for l in LOCAL.findall(line.split("*/", 1)[-1]))):
			lines[i] = f"{m[1]}{bytes_directive(m[2])}\n"
	for _ in range(8):
		run = subprocess.run(assembler + ["-", "-o", output], input="".join(lines), text=True, capture_output=True)
		failed = sorted({int(m[1]) for m in map(ERROR.match, run.stderr.splitlines()) if m})
		if run.returncode == 0:
			wrong = mismatched(lines, output, assembler[0])
			if not wrong:
				sys.stderr.write(run.stderr)
				return 0
			for number in wrong:
				m = COMMENT.match(lines[number])
				lines[number] = f"{m[1]}{bytes_directive(m[2])}\n"
			continue
		fixed = 0
		for number in failed:
			m = COMMENT.match(lines[number - 1])
			if m:
				lines[number - 1] = f"{m[1]}{bytes_directive(m[2])}\n"
				fixed += 1
		if not fixed:
			break
	sys.stderr.write(run.stderr)
	return run.returncode or 1


if __name__ == "__main__":
	raise SystemExit(main())
