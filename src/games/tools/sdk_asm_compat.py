#!/usr/bin/env python3
"""Restore the compiler's FP-compare hazard nop in `_sceSnprintf`.

ee-gcc 2.9's MIPS backend writes the hazard nop after `c.eq.s` as a `#nop`
annotation. The 2.96 assembler used for the boot SDK drops that annotation,
whereas retail retains the nop. Turning only that annotation inside the
`_sceSnprintf` code section into a real `nop` reproduces retail's instruction
sequence; no other function or instruction is changed.
"""
import re
import sys

TARGET = '.kernel__sceSnprintf'


def rewrite(text):
    lines = text.splitlines(keepends=True)
    section = None
    out = []
    for i, line in enumerate(lines):
        match = re.match(r'^\s*\.section\s+([^,\s]+)', line)
        if match:
            section = match.group(1)
        elif re.match(r'^\s*\.(?:text|data|bss)\b', line):
            section = None
        if (section == TARGET and line.strip() == '#nop'
                and i > 0 and re.match(r'^\s*c\.eq\.s\b', lines[i - 1])):
            out.append('\tnop\n')
            continue
        out.append(line)
    return ''.join(out)


def main():
    path = sys.argv[1]
    with open(path, encoding='utf-8') as f:
        text = f.read()
    new = rewrite(text)
    if new != text:
        with open(path, 'w', encoding='utf-8', newline='\n') as f:
            f.write(new)


if __name__ == '__main__':
    main()
