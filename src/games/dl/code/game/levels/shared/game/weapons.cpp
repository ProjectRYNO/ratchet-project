// Shared level code, .text piece game/weapons.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", WPN_MP_CalculateTrajectory__FP4HeroR4vec4T1fT1T1P12MobyInstancebPP12MobyInstancePii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", func_0059E8C8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", WPN_HandleProjectileDeflection__FR29WPN_ProjectileCollisionParamsi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", func_0059F3E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", func_0059F628);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", func_005A2988);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", func_005A2A18);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", func_005A2C98);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", func_005A2D20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", func_005A2D80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", func_005A2FC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", func_005A3228);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", func_005A3280);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", func_005A3348);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/weapons", WPN_Firing_WallCheck__FG4vec4T0P12MobyInstanceP4Hero);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/weapons", WPN_GetJointManip__Fi);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/weapons", WPN_AttachJointManipFromCache__FP12MobyInstancei);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/weapons", WPN_RemoveJointManipFromCache__Fi);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/weapons", func_01_0063B140); // func_0063B140.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/weapons", func_01_0063B1B8); // func_0063B1B8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/weapons", func_01_0063B1E8); // func_0063B1E8.s
