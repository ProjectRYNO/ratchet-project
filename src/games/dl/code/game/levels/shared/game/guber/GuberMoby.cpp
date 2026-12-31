// Shared level code, .text piece game/guber/GuberMoby.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", DestroyNetMoby__9GuberMobyP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", Initialize__9GuberMoby);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", PlayerDropped__9GuberMobyii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", CreateEvent__9GuberMobyP12MobyInstanceiii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", FindEvent__9GuberMobyP12MobyInstanceib);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", InitInstance__15GuberMobyMaster);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", Update__15GuberMobyMaster);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_InitShots__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_RegisterShotType__FiPFP5tShotG4vec4P12MobyInstance_v);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_GetNewShot__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_FreeShot__FP5tShot);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_ShotTriggered__FP4HeroicP12MobyInstanceP4vec4b);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_CreateNewShot__FUiUiibcUiiP4vec4T3);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", func_0061DD28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_SpawnShotMoby__FR4vec4P5tShotP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_UpdateShots__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", SetBits__FPUciRiUc);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GetBits__FPUcRiUc);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GetCompressedPadDataBlock__9PadStreamPUc);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", func_0061E1E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", UpdatePadInputStream__9PadStreamP3PADPUciP9PadStream);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", DecompressPadDataBlock__9PadStreamUcPUc);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/GuberMoby", func_00_006F78F0); // func_006F78F0.s
