// Level image mp, .text piece game/guber/GuberFunc at 0x005cd3d0 (0x1310 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GB_GetLocalHeroFromSlot, GB_GetLocalHeroFromSlot);
SAME_AS_BOOT(GB_GetSingleHero, GB_GetSingleHero);
SAME_AS_BOOT(GB_GetLocalBotFromSlot, GetCurrentFrameRate);
SAME_AS_BOOT(GB_GetHeroFromPlayerIndex, GB_GetHeroFromPlayerIndex);
SAME_AS_BOOT(GB_GetLocalHeroFromHero, GB_GetLocalHeroFromHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", func_005CD438);
SAME_AS_BOOT(GB_GetHeroFromUID, GB_GetHeroFromUID);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_GetHeroMobyClass__Fi);
SAME_AS_BOOT(GB_IsMobyAHero, GB_IsMobyAHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", _FigureOutIntelligentFrameRate__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_StartGame__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_HeroPause__Fib);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_Init__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_LocalOnlyInit__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_InitNetBogeys__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_GetFirstEmptyReqIdx__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_AddNetBogey__FP12MobyInstancei);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_RemoveNetBogey__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_UpdateNetBogeys__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_InitHookShot__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_Shutdown__Fv);
SAME_AS_BOOT(func_005CDC28, func_0044D930);
SAME_AS_BOOT(func_005CDC30, GB_GetDistSquaredToClosestPlayer3D);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", func_005CDCB8);
SAME_AS_BOOT(GB_GetHeroMobyController, GetObject___dupe3);
SAME_AS_BOOT(GB_AssignLocalPlayerToWeapon__FP12MobyInstancePP4Hero, GB_AssignLocalPlayerToWeapon);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_HandleSplitScreenVisibility__Fv);
SAME_AS_BOOT(GB_IsCoopLevel__Fv, GB_IsCoopLevel);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_IsSplitScreenLevel__Fv);
SAME_AS_BOOT(GB_HandleSMChange__Fv, mode_creditsInit);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_Update__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_LocalOnlyUpdate__Fv);
SAME_AS_BOOT(GB_PostUpdate__Fv, mode_creditsInit);
SAME_AS_BOOT(GB_GetDamager, GB_GetDamager);
SAME_AS_BOOT(GB_GetHeroDamager, GB_GetHeroDamager);
SAME_AS_BOOT(GB_IsClientAlive, GB_IsClientAlive);
SAME_AS_BOOT(func_005CE658, func_004636B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", Initialize__5Guber);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", UpdateConnectionInfo__5Guberii);
