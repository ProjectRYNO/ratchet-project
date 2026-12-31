// Shared level code, .text piece game/mobyutil.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_MobyIsBarnyardAnimal__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_setSubState__FP12MobyInstancei);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00502490);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00502510);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_005025B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00502678);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00502718);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00502790);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_005028B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_005029A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00502B08);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00503068);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00503188);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_005031B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_005033A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00503640);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00503668);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00503E58);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00504058);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00504298);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00504DE0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00504E28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_005051D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_LimitSpeed__FfRff);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00505E10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00505EB0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_DyTriBounceOff__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_005071F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00507240);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_005086E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00508768);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00508F20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00509610);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_005099A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00509D90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050A0F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050A7E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050A858);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050A8D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050A930);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050AA00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050B1B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050B228);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050C9B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050D2C0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050D2D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_scaleRelativeZ__FP12MobyInstanceG4vec4fP4mtx4);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050D828);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050DCD8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050DFE0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050E230);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050E2B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050E7E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050E9E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050EAA8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050EB28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050EF68);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050F008);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050F058);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_0050F190);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_ValidateBogey__FP12MobyInstanceP9BogeyVarsT0b);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_UpdateAccum__FP9BogeyVarsP12MobyInstanceiG4vec4i);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_UpdateBogey__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_GetBogeyLOSAccum__FP12MobyInstanceT0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_SetBogeyTarget__FP12MobyInstanceP9BogeyVarsi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_ClearBogeyTarget__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_ForceAllAware__FP12MobyInstancei);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_ClearBogeySystem__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_GetFirstTarget__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_CheckShotClear__FP12MobyInstanceG4vec4ff);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_LockBogey__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00510A00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00510A68);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00510AE0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00510C78);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00510E38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00510E48);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00510EE8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00510F80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00510FB0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00511068);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_InitCommandVars__FP12MobyInstance12CommandTypesbT2Pv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_005121E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", func_00512220);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_GetRandomShadowPoint__FP12MobyInstancei);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/mobyutil", MB_CopyMobyTeamTex__FP12MobyInstanceT0);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/mobyutil", func_00_005F08A0); // func_005F08A0.s
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/mobyutil", func_00_005F0900); // func_005F0900.s
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/mobyutil", func_00_005F0A78); // func_005F0A78.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", MB_ProcessBossActTuning__FP12MobyInstancei);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", MB_setStateNew__FP12MobyInstanceii);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", MB_setStateType__FP12MobyInstancei);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005926C8); // func_005926C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_00592EB8); // func_00592EB8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_00592F60); // func_00592F60.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_00594A10); // func_00594A10.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_00598520); // func_00598520.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_00598810); // func_00598810.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_0059B0C0); // func_0059B0C0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_0059B8E0); // func_0059B8E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_0059BFB8); // func_0059BFB8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_0059BFE0); // func_0059BFE0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_0059C0F0); // func_0059C0F0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_0059C8D8); // func_0059C8D8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_0059C988); // func_0059C988.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_0059CCB0); // func_0059CCB0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_0059D3F8); // func_0059D3F8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_0059EF68); // func_0059EF68.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_0059FCD8); // func_0059FCD8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A0158); // func_005A0158.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A02C0); // func_005A02C0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A07A0); // func_005A07A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A07A8); // func_005A07A8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A0A30); // func_005A0A30.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A0AD8); // func_005A0AD8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A0CC0); // func_005A0CC0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", MB_ForceBogeyTarget__FP12MobyInstanceT0i);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A4770); // func_005A4770.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A4CF0); // func_005A4CF0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A4D00); // func_005A4D00.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A4D30); // func_005A4D30.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A4D58); // func_005A4D58.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", Bot_GetWeaponDamage__F14BotAbilityEnum);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", Bot_GetMaxHealth__Fv);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A5438); // func_005A5438.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A5440); // func_005A5440.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A54F0); // func_005A54F0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A5538); // func_005A5538.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A5790); // func_005A5790.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A5850); // func_005A5850.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A5878); // func_005A5878.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A5928); // func_005A5928.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", func_01_005A5A08); // func_005A5A08.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", MB_GetFirePosition__FP12MobyInstancei);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", MB_GetWanderPoint__FP12MobyInstanceG4vec4f);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", MB_FakeDeath__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", MB_ReviveFakeDeath__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/mobyutil", MB_GetNearestCoverMoby__FG4vec4);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/mobyutil", func_02_00550CF8); // func_00550CF8.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/mobyutil", func_02_00551648); // func_00551648.s
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/mobyutil", func_06_0053F778); // func_0053F778.s
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/mobyutil", func_07_0053ECA8); // func_0053ECA8.s
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/mobyutil", func_07_0053ECC0); // func_0053ECC0.s
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/mobyutil", func_07_0053EFC0); // func_0053EFC0.s
