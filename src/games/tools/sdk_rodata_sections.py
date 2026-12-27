#!/usr/bin/env python3
"""Give each SDK function's jump table / literal block its own read-only section.

ee-gcc 2.9 writes switch tables and string literals into a shared `.rdata`
section (the assembler turns it into one `.rodata` output section).  Retail
places each function's table at a fixed address in the main read-only data
segment, so the linker must be able to place them per function.

This tool rewrites each standalone `.rdata` block in the generated assembly
into a section named after the function that references its labels:

    .rdata                         -> .section .mpeg__getpic.rodata,"a",@progbits
    .rdata  (printfloat literals)  -> .section .kerneldata_printfloat,"a",@progbits

The contents, alignment and order are unchanged.  Every resulting section has
a registered rodata slot in config/decompiled_functions.yaml.
"""
import re
import sys

LABEL_RE = re.compile(r'^(\$L\w+|\$LC\w+):')
SECTION_RE = re.compile(r'^\s*\.section\s+([^,\s]+)')
FAMILIES = ('.kernel_', '.mpeg_', '.graph_', '.cdvd_', '.pad_', '.vu0_',
            '.scf_', '.mrpc_', '.mc_', '.dma_', '.mtap_')


def section_at(lines, index):
    """Return the code section containing line `index` (or None outside SDK code)."""
    current = None
    for i, line in enumerate(lines):
        match = SECTION_RE.match(line)
        if match:
            name = match.group(1)
            current = name if name.startswith(FAMILIES) else None
        elif re.match(r'^\s*\.(?:text|data|bss|rdata)\b', line):
            current = None
        if i == index:
            return current
    return None


def rewrite(text):
    lines = text.splitlines(keepends=True)
    # Cache the section of every line once; the file can be large.
    section_of = [None] * len(lines)
    current = None
    for i, line in enumerate(lines):
        match = SECTION_RE.match(line)
        if match:
            name = match.group(1)
            current = name if name.startswith(FAMILIES) else None
        elif re.match(r'^\s*\.(?:text|data|bss|rdata)\b', line):
            current = None
        section_of[i] = current
    out = []
    i = 0
    while i < len(lines):
        line = lines[i]
        if line.strip() != '.rdata':
            out.append(line)
            i += 1
            continue
        j = i + 1
        while j < len(lines) and not (SECTION_RE.match(lines[j]) or
                                      re.match(r'^\s*\.(?:text|data|bss)\b', lines[j])):
            j += 1
        labels = []
        for k in range(i + 1, j):
            match = LABEL_RE.match(lines[k])
            if match:
                labels.append(match.group(1))
        if not labels:
            raise SystemExit('sdk_rodata_sections: .rdata block at line %d has no label' % (i + 1))
        owners = set()
        for label in labels:
            pat = re.compile(r'(?<![\w$])' + re.escape(label) + r'(?!\w)')
            found = {section_of[k] for k, l in enumerate(lines)
                     if section_of[k] and pat.search(l) and k != i}
            if not found:
                raise SystemExit('sdk_rodata_sections: %s is not referenced by an SDK section' % label)
            owners |= found
        if len(owners) != 1:
            raise SystemExit('sdk_rodata_sections: labels in block at line %d have owners %s'
                             % (i + 1, sorted(owners)))
        owner = owners.pop()
        section = '.kerneldata_printfloat' if owner == '.kernel_printfloat' else owner + '.rodata'
        out.append('.section %s,"a",@progbits\n' % section)
        out.extend(lines[i + 1:j])
        i = j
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
