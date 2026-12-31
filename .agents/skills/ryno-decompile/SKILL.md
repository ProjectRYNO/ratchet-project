---
name: ryno-decompile
description: Recover a ProjectRYNO retail function as C/C++ and integrate it into the fixed-address mixed assembly build. Use for INCLUDE_ASM replacements and behavioral corrections to decompiled functions.
---

# Decompile a retail function

Use [the shared game workflow](../../guides/GAME_WORKFLOW.md) for every game.
The concrete manifests, symbols, tools, and tests below describe Deadlocked;
verify or implement equivalents for the selected game rather than copying its
addresses. Require strict executable matching before calling a change complete.

Read [AGENTS.md](../../../AGENTS.md), the
[source conventions](../../../docs/decompilation/STYLE.md), and the
[validation workflow](../../guides/DEADLOCKED.md).

## Establish the function

Use Ghidra first when it is available. Confirm the active program is the intended
retail revision, not the prototype or another overlay. Record the address, name,
size/boundaries, callers, referenced globals, and original owning source file.
Select the program explicitly on tool calls; qualify address spaces for overlays.
Locate the same address/name in the split assembly and symbol/config files.

For Deadlocked, look the function up in
`src/games/dl/DOCS/symbols/OPENRAC_FUNCTION_MAP.tsv`. A row gives the OpenRAC
`rac4-decomp` C file that builds to the same retail bytes. Read that file and its headers
for the logic and the inline-asm idioms, then translate them to our names, types and
headers. Rows in `OPENRAC_FUNCTION_MAP_REJECTED.tsv` are not proven to be the same
function. See `src/games/dl/DOCS/symbols/OPENRAC.md` (DECISIONS.md D30). Integrate under
D29: 100% for a short or easy function, at least 98% for a troublesome one (harder,
bigger, or taking a long time), with the same logic and slot either way. A function left
at 98% or more but not 100% gets a comment directly above it, so it can be taken to
100% later:
`/* Not byte-exact yet: N instruction words differ from retail (cause, if known). */`
Remove the comment when the function becomes exact.

Read decompiled output together with instructions. Check delay slots, signed and
unsigned loads/comparisons, narrowing, 64-bit arguments/results, register-passed
arguments, struct returns, callbacks, and observable store/call order. Recover
callback signatures from actual callers; do not turn unknown arguments into void.
Consult prototype code and matching library sources for names and intent, but
verify retail differences. If reusing upstream code, preserve its attribution and
license requirements. An external reimplementation is not proof of PS2 ABI behavior.

## Implement and place

Keep the function in its original translation unit. Replace only its INCLUDE_ASM
entry, retaining untouched functions. Use the established EE C/C++ dialect
(GCC 3.2.3 for game code; SCE ee-gcc 2.96 for SVO3 and iksemel, per DECISIONS.md K07;
C++98-compatible code), correct C linkage for assembly-facing names,
and verified globals/types. Do not assume host pointer or integer widths.

Name every type, global, helper, and overload with its real retail/prototype name.
Never carry worker or test-file tags into source (`AK_vec4`, `NetInfoAJ`,
`FadeToBlackAM`, `/* ===== AJ additions ===== */`); those prefixes are only for
scratch file names. Merge into an existing declaration when the name is taken, and
use a descriptive name plus a comment only for a view that matching truly requires
(see INSTRUCTIONS.md invariant 11).

Keep inline assembly to a minimum (decision D28). In Deadlocked game code, try plain C++,
then the helpers in `code/game/mathfunc_inline.h`, and only then a single-operation asm
macro. Add register pins (`register T x __asm__("$3")`) only where matching fails without
them. Read [GAME_VU0.md](../../../src/games/dl/DOCS/libraries/GAME_VU0.md) before writing either.

Line breaks can change the schedule. The game build uses `-g`, and its line notes can
move instructions, so putting statements on one line, or splitting them, can change
the output. If a matched function has several statements on one line, keep them there
and add a comment saying why (see `MB_scaleRelativeXY` in `code/game/mobyutil.cpp`).

Callee-saved registers can come out swapped (`$16`/`$17`, `$f20`-`$f23`). GCC 2.95's
global allocator gives the first free register to the pseudo with the highest priority,
`floor_log2(refs) * refs / live_length`. Add `-dg -dl` to a test file (a
`// GAME_EXTRA_FLAGS: -dg -dl` first line) to see each pseudo's refs and live length in
the `.lreg` dump that is written to `src/games/dl`. One extra reference that emits no
code, `__asm__("" : : "r"(&var));`, can flip the order without moving any instruction.
`sound_CamOfs` in `code/game/sound.cpp` matched this way after a `$17` pin left a
`%hi` load in the wrong register. Pinning a plain copy of a parameter rarely holds,
because CSE substitutes the parameter's pseudo back into the uses.

A flag that retail tests with `andi $2, $2, 0xff` after a `bc1fl`/`daddu $2, $0, $0`
pair comes from an `int` result stored in a `u8`. A `bool` variable gives no mask, and an
`int` assigned to a `bool` gives `sltu`. See `zWithin` and `DistBetweenPoints` in
`code/game/path.cpp`. When two `pextuw` reads of incoming vector arguments should both use
the argument registers (`$4`, `$5`), `vecZFloat` (`pextuw` + `mtc1` in one statement)
keeps reload from copying the second one back out of a VU register.

Inspect `config/decompiled_functions.yaml`, `tools/split_dl.py`, and
`tools/gen_matching_symbols.py` (tools are under `src/games/tools`). Register the
function's real entry address and its placement within the owning object's bounds.
Use an existing slot entry as the schema example: object, section, start, end.
The section attribute in source must match the manifest. Preserve remaining
assembly/remnant slots, ordering, and padding. Adding a new object may require
supported object bounds as well as a function entry; do not invent spare space.

Resplit, then force compilation. Inspect symbol type, address, compiled size, and
object section. A slot overrun requires smaller equivalent code or an explicitly
justified placement design, not a larger end address that overlaps its neighbor.
Account for compiler-generated helpers, pools, and constants too. Avoid global
compiler-flag changes to fit one function. Missing implementations must fail to
link, not resolve to the original address through a fallback.

## Level overlay functions

Level images (`config/levels/levels.txt`) take C in level sources:
`code/game/levels/<image>/<piece>.cpp`, one per `.text` piece that differs from
boot, in every image. Each function has one line. An INCLUDE_ASM line is the
image's own code: decompile it there. A `SHARED(name, shared_name)` line is code
that other images have too (not boot): decompile `shared_name` once, in its
`code/game/levels/shared/<piece>.cpp`, and leave the SHARED lines alone. The shared
file's INCLUDE_ASM path names the owner image, whose split has the `.s` (the line's
comment gives the file when the name is qualified, as in `func_01_004734A0`). The C
must carry `GAME_SECTION(shared_name)` with that exact name; the C++ name is free.
Each image reads every referenced address from its own retail words, so the owner's
names work in all of them. Non-exact C needs real names for references at words
that differ. Check with the owner image's `level-check`, then with every image that
lists it (`grep -rl "SHARED(.*, shared_name);" code/game/levels`); each must pass.
The steps are in the README's "Decompiling a shared function". Check
[LEVELS_WORK.md](../../../src/games/dl/DOCS/levels/LEVELS_WORK.md) and claim the
piece first, and read "Level sources" and "Shared level code" in the
[level code README](../../../src/games/dl/DOCS/levels/README.md). Write C as in boot
(`GAME_SECTION(name)`, `__asm__("name")`); no slot registration is needed, because
each function is placed at its retail address in the image. In a fresh tree, run
`make level-split LEVEL=<image>` first, for every image you will check: it writes
the per-function assembly the INCLUDE_ASM lines read. Verify with
`make -j8 level-check LEVEL=<image>` (it also rebuilds the boot objects that
SAME_AS_BOOT lines link and the shared objects that SHARED lines link): a function that is not byte-exact yet is listed
in `build/levels/<image>/nonmatching.txt` and its slot's bytes are reported apart.
Debris works as in boot (DECISIONS.md D21). A `func_` entry that nothing
references and that has no `jr`, `j` or branch is replaced by
`JUNK_ASM(func_XXXXXXXX, "...")` with its retail instructions, in place of its
INCLUDE_ASM line. The wrappers keep such entries as INCLUDE_ASM until someone
reaches them. The 98% rule applies as in boot, including the "Not byte-exact yet"
comment above a function that is not exact. A `SAME_AS_BOOT(name, boot_name);` line is boot
code: recover `boot_name` in its boot source file under `code/game/` instead, and
leave the line as it is. The level link uses boot's compiled function, under the
same 98% rule, and the split's assembly when it cannot. A level image
picks up the boot object for a whole file only if the file is listed in that image's
`config/levels/<image>/reuse.txt`. After changing such a file, rerun
`make -j8 level-check LEVEL=<image>` for each image whose `reuse.txt` lists it. Name
a level-only function with `tools/level_names.py record` so every image that contains
it gets the name, then run `make level-split` for each image and `make level-sources` to update the wrappers.

## Demonstrate behavior

Run the strict original/rebuilt comparison, the ELF slot audit, and relevant
behavior checks from the workflow. Add focused
cases for new logic, boundaries, side effects, callback ordering, or ABI handling;
prefer original-versus-compiled comparison when the harness supports it. Do not
teach an interpreter to silently ignore unsupported instructions.

Record existing differences in undefined/malformed behavior as matching backlog,
not automatic exemptions. Do not introduce new deviations. Historical DL boot code
currently has these behaviors (preserve working code until reconciling matching):
explicit `__main()`, cache calls 0 and 2, bounded option decoding, and
deterministic reserved bits. For sound, read
[989snd notes](../../../src/games/dl/DOCS/sound/989SND_REUSE.md): this is the EE client,
not the IOP driver; callback user data is 64-bit and completion is reentrant.

Conclude with address/module, evidence, source/manifest changes, actual checks,
and remaining runtime uncertainty. Leave uncertain functions in assembly and
record what evidence is missing instead of claiming a completed decompilation.

Consult the [function tracker](../../../src/games/dl/DOCS/progress/README.md) and
[decision log](../../../docs/decompilation/DECISIONS.md) before choosing work.
After verification, refresh the tracker and preserve concrete research notes.
