"""Expand the `uld` macro in compiler assembly as `ldr` then `ldl`.

Sony's ee-gcc 3.2-ee-040921 assembler expands an unaligned doubleword load as
`ldr rt,off(base)` then `ldl rt,off+7(base)`. The 2.96 assembler, which the
fixed-address link needs, emits `ldl` first. This rewrites each `uld` in place
so the 2.96 assembler produces the 3.2 order.
"""
import argparse
import re
import sys
from pathlib import Path

ULD = re.compile(r'^(\s*)uld\s+(\$\w+)\s*,\s*(-?(?:0x[0-9a-fA-F]+|\d+))?\((\$\w+)\)\s*$')


def expand(line):
    m = ULD.match(line)
    if not m:
        return None
    indent, rt, off, base = m.groups()
    if rt == base:
        raise ValueError(f'uld with rt == base needs $at: {line.strip()}')
    off = int(off, 0) if off else 0
    return [f'{indent}ldr\t{rt},{off}({base})', f'{indent}ldl\t{rt},{off + 7}({base})']


def convert(text):
    out = []
    for line in text.splitlines():
        if re.match(r'^\s*uld\b', line):
            new = expand(line)
            if new is None:
                raise ValueError(f'unsupported uld operand: {line.strip()}')
            out.extend(new)
        else:
            out.append(line)
    return '\n'.join(out) + '\n'


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('src')
    ap.add_argument('dst', nargs='?')
    args = ap.parse_args()
    try:
        text = convert(Path(args.src).read_text())
    except ValueError as e:
        sys.exit(f'{args.src}: {e}')
    Path(args.dst or args.src).write_text(text)


if __name__ == '__main__':
    main()
