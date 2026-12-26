"""The `@stackargs` profile marker: drop the front function from a compiled file.

SN's v1.36 has a bug that the game's compiler did not have: it works out where a function's incoming stack arguments
are with the register save sizes that the PREVIOUS function of the file left behind. A file here holds one function,
so there is none, and a function that saves its s-registers with sq (STACK_ARGS, include/stack_args.h) reads its stack
arguments 8 bytes a register too low.

tools/cc.sh therefore compiles a @stackargs file with `-include tools/stack_args_front.h`, one fixed function that saves
every s-register with sq, and this step removes that function from the assembly again. It removes the whole function and
nothing else: no instruction of the file's own functions is added, changed or moved.

Usage: stack_args.py INPUT.s OUTPUT.s
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

FRONT = "stack_args_front"


def drop_front(text: str) -> str:
    """TEXT without the front function: from its .globl (or the first line that names it) to its .end or .size."""
    lines = text.splitlines(keepends=True)
    named = [i for i, line in enumerate(lines) if re.search(r"\b%s\b" % FRONT, line)]
    code = [i for i in named if not lines[i].lstrip().startswith(("#", ".stab"))]
    if not code or not any(re.match(r"\s*\.ent\s+%s\b" % FRONT, lines[i]) for i in code):
        raise ValueError(f"no function {FRONT} in the assembly: was tools/stack_args_front.h included?")
    end = next((i for i in code if re.match(r"\s*\.end\s+%s\b" % FRONT, lines[i])), None)
    if end is None:
        raise ValueError(f"{FRONT} has no .end")
    if any(re.match(r"\s*\.ent\s+(?!%s\b)" % FRONT, line) for line in lines[code[0]:end]):
        raise ValueError(f"another function starts inside {FRONT}")
    keep = lines[:code[0]] + lines[end + 1:]
    keep = [line for line in keep if not re.search(r"\bstack_args_(front|callee)\b", line)]
    # Drop debug records whose labels lived in the removed function (C++ emits
    # begin/end block stabs just before the function's .globl line).
    defined = set()
    for line in keep:
        m = re.match(r"\s*(\$L\w+):", line)
        if m:
            defined.add(m.group(1))
    out = []
    for line in keep:
        if re.match(r"\s*\.stab", line):
            refs = set(re.findall(r"\$L\w+", line))
            if refs - defined:
                continue
        out.append(line)
    return "".join(out)


def main() -> int:
    if len(sys.argv) != 3:
        sys.exit("usage: stack_args.py INPUT.s OUTPUT.s")
    try:
        text = drop_front(Path(sys.argv[1]).read_text(encoding="latin-1"))
    except ValueError as error:
        sys.exit(f"stack_args: {error}")
    Path(sys.argv[2]).write_text(text, encoding="latin-1", newline="\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
