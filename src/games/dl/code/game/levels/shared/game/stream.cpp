// Shared level code, .text piece game/stream.
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Shared level code". Each function here is in two or more level images (and not in
// boot); their level sources list it as SHARED(name, shared_name). Decompile it here,
// once: every image links the compiled function. INCLUDE_ASM points at the split of the
// first image that has it (mp, then 00, 01, ...); check C with that image's level-check.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/stream", func_005208F0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/stream", StopAllByType__15StreamInterface13STREAM_Type_eUiiPFPv_vPv);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/stream", func_01_005B6FC8); // func_005B6FC8.s
