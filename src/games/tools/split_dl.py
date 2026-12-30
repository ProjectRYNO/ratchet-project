#!/usr/bin/env python3
"""Run splat and preserve Deadlocked's instruction and ELF memory layout.

Only generated INCLUDE_ASM wrappers/empty stubs are refreshed. Files containing
actual C/C++ implementations are retained. Original wrappers are backed up once
under build/split_source_backup before splat regenerates them.
"""
import argparse
import os
import re
import subprocess
import sys
from pathlib import Path

import yaml

from asm_preprocess import preprocess_line
from vu_split import convert as vu_convert


def is_generated_wrapper(text):
    text = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)
    text = re.sub(r"INCLUDE_(?:ASM|RODATA)\([^;]*\);", "", text)
    text = re.sub(r"\bvoid\s+\w+\s*\(\s*(?:void)?\s*\)\s*\{\s*\}", "", text)
    text = re.sub(r'^\s*#include\s+"common.h"\s*$', "", text, flags=re.M)
    text = re.sub(r"^\s*#(?:ifdef ALLOW_NONMATCHING|else|endif)\s*$", "", text, flags=re.M)
    return not text.strip()


def normalize_assembly(text, crt0=False):
    # Splat's per-function .align 3 inserts bytes before functions that were
    # originally only four-byte aligned. The ROM already contains all padding.
    text = re.sub(r"^\.align 3$", ".align 2", text, flags=re.M)
    text = re.sub(r"^\s*\.(?:ent|end)\b[^\n]*", "", text, flags=re.M)
    text = "".join(preprocess_line(line, crt0) for line in text.splitlines(keepends=True))

    def branch(match):
        # EE binutils 2.14 cannot relocate bgezal to a symbol in another object.
        # Express its original PC-relative displacement as an assembler operand.
        word = int.from_bytes(bytes.fromhex(match[1]), "little")
        offset = word & 0xFFFF
        if offset & 0x8000:
            offset -= 0x10000
        return match[0].rsplit(",", 1)[0] + f", . + ({4 + 4 * offset})"

    return re.sub(r"/\*\s*\w+\s+\w+\s+(\w{8})\s*\*/\s+bgezal\s+[^\n]+", branch, text)


def carve_rodata(text, slots, base=".rodata"):
    """Move the retail bytes of each registered rodata slot into their own section.

    The bytes before, between and after slots go to `<base>` and `<base>.after_<end>`, which
    the linker script places around the compiled tables. The retail slot bytes go to
    `<base>.slot_<start>`, which is not placed (the compiled table replaces it). The base is
    `.rodata`, or `.data` for the data segment that holds the game's jump tables.
    """
    bounds = sorted([(s["start"], f"{base}.slot_{s['start']:08X}") for s in slots]
                    + [(s["end"], f"{base}.after_{s['end']:08X}") for s in slots])
    section = base
    label_section = {}
    out = []
    # A string pool can end within a literal word (e.g. "asinf\0" followed
    # by two retail padding bytes). Split only literal words, never relocations,
    # so the padding remains in the original object outside the compiled slot.
    boundaries = {address for address, _ in bounds}
    lines = []
    for line in text.splitlines(keepends=True):
        match = re.fullmatch(r"(\s*)/\* ([0-9A-F]+) ([0-9A-F]{8}) ([0-9A-F]{8}) \*/ \.word (0x[0-9A-Fa-f]+)\s*", line)
        if match:
            indent, rom, address, raw, value = match.groups()
            rom, address = int(rom, 16), int(address, 16)
            cuts = sorted(b - address for b in boundaries if address < b < address + 4)
            if cuts:
                data = int(value, 16).to_bytes(4, 'little')
                if data.hex().upper() != raw:
                    raise SystemExit("literal rodata word differs from split annotation")
                for a, b in zip([0] + cuts, cuts + [4]):
                    values = ', '.join(f'0x{x:02X}' for x in data[a:b])
                    lines.append(f'{indent}/* {rom+a:X} {address+a:08X} {data[a:b].hex().upper()} */ .byte {values}\n')
                continue
        lines.append(line)
    # Labels belong with the data that follows them, so a boundary switches sections before
    # the `nonmatching`/`dlabel` lines that introduce the first data line at that address.
    following = [None] * len(lines)
    address = None
    for index in range(len(lines) - 1, -1, -1):
        match = re.match(r"\s*/\* \w+ ([0-9A-F]{8}) ", lines[index])
        if match:
            address = int(match[1], 16)
        following[index] = address
    for index, line in enumerate(lines):
        if re.match(r"\s*(?:/\* |nonmatching\s|dlabel\s)", line) and following[index] is not None:
            address = following[index]
            while bounds and bounds[0][0] <= address:
                if bounds[0][0] < address:
                    raise SystemExit(f"rodata slot boundary 0x{bounds[0][0]:08X} is inside a data line")
                section = bounds.pop(0)[1]
                out.append(f'.section {section}, "{"aw" if base == ".data" else "a"}"\n')
                if address % 4:
                    # gas would align the first `.word` and so the whole section; the data
                    # is already at its retail addresses, so turn auto-alignment off.
                    out.append('.align 0\n')
        match = re.match(r"\s*dlabel\s+(\S+)", line)
        if match:
            label_section[match[1]] = section
        match = re.match(r"\s*enddlabel\s+(\S+)", line)
        if match and label_section.get(match[1]) != section:
            # A retail symbol split by a slot boundary has no single-section size.
            continue
        out.append(line)
    if bounds:
        raise SystemExit(f"rodata slot boundary 0x{bounds[0][0]:08X} not found")
    return "".join(out)


def runtime_linker_script(text, config, replacements=None):
    replacements = replacements or {}
    rodata_lines = {}
    for obj, bounds in replacements.get("rodata", {}).items():
        base = ".data" if obj.endswith(".data") else ".rodata"
        placed = [f"        build/code/{obj}.o({base});"]
        for slot in sorted(bounds["slots"], key=lambda s: s["start"]):
            placed += [
                f'        ASSERT(ABSOLUTE(.) <= 0x{slot["start"]:X}, "data overlaps {slot["section"]}");',
                f'        . = ABSOLUTE(0x{slot["start"]:X});',
                f'        build/code/{slot["object"]}.o({slot["section"]});',
                f'        ASSERT(ABSOLUTE(.) <= 0x{slot["end"]:X}, "{slot["section"]} exceeds its original allocation");',
                f'        . = ABSOLUTE(0x{slot["end"]:X});',
                f'        build/code/{obj}.o({base}.after_{slot["end"]:08X});',
            ]
        rodata_lines[f"        build/code/{obj}.o({base}*);"] = placed
    # Splat's AT(ROM offset) is for ROM images. A PS2 ELF needs physical load
    # addresses equal to virtual addresses, with two independent PT_LOADs.
    text = re.sub(r" AT\([^)]*\)", "", text)
    lines = ["PHDRS { main PT_LOAD FLAGS(7); net PT_LOAD FLAGS(7); }"]
    current = None
    for line in text.splitlines():
        if line in rodata_lines:
            lines += rodata_lines.pop(line)
            continue
        for obj, bounds in replacements.get("objects", {}).items():
            if line.strip() == f"build/code/{obj}.o(.text*);":
                lines.append(f'        ASSERT(ABSOLUTE(.) == 0x{bounds["text_start"]:X}, "{obj} moved from its original address");')
                lines.append(line)
                for slot in bounds.get("slots", []):
                    lines.append(f'        ASSERT(ABSOLUTE(.) <= 0x{slot["start"]:X}, "code overlaps {slot["section"]}");')
                    lines.append(f'        . = ABSOLUTE(0x{slot["start"]:X});')
                    lines.append(f'        build/code/{slot["object"]}.o({slot["section"]});')
                    lines.append(f'        ASSERT(ABSOLUTE(.) <= 0x{slot["end"]:X}, "{slot["section"]} exceeds its original allocation");')
                    lines.append(f'        . = ABSOLUTE(0x{slot["end"]:X});')
                lines.append(f'        ASSERT(ABSOLUTE(.) <= 0x{bounds["text_end"]:X}, "{obj} exceeds its original allocation");')
                line = f'        . = ABSOLUTE(0x{bounds["text_end"]:X});'
        match = re.match(r"    (\.[\w]+)\s", line)
        if match:
            current = match[1]
        if line == "    }" and current:
            line += " :net" if current.startswith(".net_") else " :main"
            current = None
        lines.append(line)
    if rodata_lines:
        raise SystemExit(f"rodata object not in linker script: {next(iter(rodata_lines))}")
    # Do not let --no-check-sections hide the kind of overflow that broke the
    # previous build. These are bounds, not copied bytes or forced entrypoints.
    assertions = []
    for name, address in replacements.get("functions", {}).items():
        assertions.append(f'ASSERT({name} == 0x{address:X}, "compiled {name} moved from its original address")')
    segments = config["segments"]
    for segment, following in zip(segments, segments[1:]):
        if segment["type"] in ("pad", "bss"):
            continue
        end = following["start"] if isinstance(following, dict) else following[0]
        section = "." + segment["name"].replace(".", "_")
        assertions.append(f'ASSERT(SIZEOF({section}) <= 0x{end-segment["start"]:X}, "{section} exceeds its original allocation")')
    return "\n".join(lines + assertions) + "\n"


def split_vutext(root, opts, config):
    """Write .vutext's VIF chains and VU microcode as dvp-as source, built from it by the Makefile.

    vu_split.py only writes a file that dvp-as reassembles to the extracted segment byte for byte.
    The segment's assembly wrapper then includes the dvp-as output instead of the extracted blob.
    """
    segment = next((s for s in config["segments"] if isinstance(s, dict) and s.get("name") == "vutext"), None)
    if segment is None:
        return
    name = next(sub[2] for sub in segment["subsegments"] if sub[1] == "textbin")
    blob = root / "assets" / f"{name}.textbin.bin"
    wrappers = [p for p in (root / opts["asm_path"]).rglob("*.s") if p.as_posix().endswith(f"/{name}.s")]
    if len(wrappers) != 1:
        raise SystemExit(f"vutext: expected one wrapper for {name}, found {wrappers}")
    dvp = os.environ.get("PS2DEV_DIR", "/opt/ps2dev") + "/dvp/bin"
    try:
        source, summary = vu_convert(blob.read_bytes(), segment["vram"], dvp)
    except RuntimeError as e:
        raise SystemExit(str(e))
    (wrappers[0].parent / "vutext.vsm").write_text(source, newline="\n")
    text = wrappers[0].read_text()
    incbin, built = f"assets/{name}.textbin.bin", "build/vu/vutext.bin"
    # splat keeps an existing wrapper, so a later split finds it already rewritten.
    if text.count(incbin) == 1:
        wrappers[0].write_text(text.replace(incbin, built), newline="\n")
    elif text.count(built) != 1:
        raise SystemExit(f"vutext: {wrappers[0]} includes neither {incbin} nor {built}")
    print(summary)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("config", type=Path)
    args = ap.parse_args()
    config_path = args.config.resolve()
    config = yaml.safe_load(config_path.read_text())
    replacements_path = config_path.parent / "decompiled_functions.yaml"
    replacements = yaml.safe_load(replacements_path.read_text()) if replacements_path.exists() else {}
    opts = config["options"]
    root = (config_path.parent / opts["base_path"]).resolve()
    src = root / opts["src_path"]
    refreshed = []
    for path in src.rglob("*"):
        if path.suffix not in (".c", ".cpp"):
            continue
        original = path.read_bytes()
        if not is_generated_wrapper(original.decode("utf-8")):
            continue
        backup = root / "build/split_source_backup" / path.relative_to(src)
        backup.parent.mkdir(parents=True, exist_ok=True)
        if not backup.exists():
            backup.write_bytes(original)
        refreshed.append((path, original))
        path.unlink()
    try:
        subprocess.run([sys.executable, "-m", "splat", "split", str(config_path), "--disassemble-all"], cwd=root, check=True)
    except BaseException:
        for path, original in refreshed:
            path.write_bytes(original)
        raise
    for path in (root / opts["asm_path"]).rglob("*.s"):
        original = path.read_text()
        normalized = normalize_assembly(original, path.name == "crt0.s")
        # Level images keep their generated assembly under build/, outside src_path.
        if path.is_relative_to(root / opts["src_path"]):
            relative = path.relative_to(root / opts["src_path"]).with_suffix("").as_posix()
        else:
            relative = None
        if relative in replacements.get("rodata", {}):
            normalized = carve_rodata(normalized, replacements["rodata"][relative]["slots"], ".data" if relative.endswith(".data") else ".rodata")
        if normalized != original:
            path.write_text(normalized, newline="\n")
    split_vutext(root, opts, config)
    linker = root / opts["ld_script_path"]
    linker.write_text(runtime_linker_script(linker.read_text(), config, replacements), newline="\n")
    print(f"Refreshed {len(refreshed)} generated wrappers; backups: build/split_source_backup")


if __name__ == "__main__":
    main()
