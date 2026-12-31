// Shared level code, .text piece game/guber/GuberFunc.
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Shared level code". Each function here is in two or more level images (and not in
// boot); their level sources list it as SHARED(name, shared_name). Decompile it here,
// once: every image links the compiled function. INCLUDE_ASM points at the split of the
// first image that has it (mp, then 00, 01, ...); a trailing comment names the .s file
// when the shared name was qualified. Write C with GAME_SECTION and the shared name, exact
// to the letter, and check it with that image's level-check, then every image that lists it.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_GetHeroMobyClass__Fi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", _FigureOutIntelligentFrameRate__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_StartGame__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_HeroPause__Fib);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_Init__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_LocalOnlyInit__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_InitNetBogeys__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_GetFirstEmptyReqIdx__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_AddNetBogey__FP12MobyInstancei);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_RemoveNetBogey__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_InitHookShot__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_Shutdown__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", func_005CDCB8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_HandleSplitScreenVisibility__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_IsSplitScreenLevel__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_LocalOnlyUpdate__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", Initialize__5Guber);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", UpdateConnectionInfo__5Guberii);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/GuberFunc", func_01_00666830); // func_00666830.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/GuberFunc", func_01_00666888); // func_00666888.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/GuberFunc", func_01_00666908); // func_00666908.s
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/guber/GuberFunc", func_05_0063C670); // func_0063C670.s
