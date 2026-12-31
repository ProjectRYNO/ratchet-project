// Level image mp, .text piece game/guber/GuberFunc at 0x005cd3d0 (0x1310 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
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
SHARED(GB_GetHeroMobyClass__Fi, GB_GetHeroMobyClass__Fi);
SAME_AS_BOOT(GB_IsMobyAHero, GB_IsMobyAHero);
SHARED(_FigureOutIntelligentFrameRate__Fv, _FigureOutIntelligentFrameRate__Fv);
SHARED(GB_StartGame__Fv, GB_StartGame__Fv);
SHARED(GB_HeroPause__Fib, GB_HeroPause__Fib);
SHARED(GB_Init__Fv, GB_Init__Fv);
SHARED(GB_LocalOnlyInit__Fv, GB_LocalOnlyInit__Fv);
SHARED(GB_InitNetBogeys__Fv, GB_InitNetBogeys__Fv);
SHARED(GB_GetFirstEmptyReqIdx__Fv, GB_GetFirstEmptyReqIdx__Fv);
SHARED(GB_AddNetBogey__FP12MobyInstancei, GB_AddNetBogey__FP12MobyInstancei);
SHARED(GB_RemoveNetBogey__FP12MobyInstance, GB_RemoveNetBogey__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_UpdateNetBogeys__Fv);
SHARED(GB_InitHookShot__Fv, GB_InitHookShot__Fv);
SHARED(GB_Shutdown__Fv, GB_Shutdown__Fv);
SAME_AS_BOOT(func_005CDC28, func_0044D930);
SAME_AS_BOOT(func_005CDC30, GB_GetDistSquaredToClosestPlayer3D);
SHARED(func_005CDCB8, func_005CDCB8);
SAME_AS_BOOT(GB_GetHeroMobyController, GB_GetHeroMobyController);
SAME_AS_BOOT(GB_AssignLocalPlayerToWeapon__FP12MobyInstancePP4Hero, GB_AssignLocalPlayerToWeapon);
SHARED(GB_HandleSplitScreenVisibility__Fv, GB_HandleSplitScreenVisibility__Fv);
SAME_AS_BOOT(GB_IsCoopLevel__Fv, GB_IsCoopLevel);
SHARED(GB_IsSplitScreenLevel__Fv, GB_IsSplitScreenLevel__Fv);
SAME_AS_BOOT(GB_HandleSMChange__Fv, mode_creditsInit);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberFunc", GB_Update__Fv);
SHARED(GB_LocalOnlyUpdate__Fv, GB_LocalOnlyUpdate__Fv);
SAME_AS_BOOT(GB_PostUpdate__Fv, mode_creditsInit);
SAME_AS_BOOT(GB_GetDamager, GB_GetDamager);
SAME_AS_BOOT(GB_GetHeroDamager, GB_GetHeroDamager);
SAME_AS_BOOT(GB_IsClientAlive, GB_IsClientAlive);
SAME_AS_BOOT(func_005CE658, func_004636B8);
SHARED(Initialize__5Guber, Initialize__5Guber);
SHARED(UpdateConnectionInfo__5Guberii, UpdateConnectionInfo__5Guberii);
