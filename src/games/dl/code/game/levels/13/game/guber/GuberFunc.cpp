// Level image 13, .text piece game/guber/GuberFunc at 0x00629740 (0x1190 bytes).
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
SAME_AS_BOOT(func_006297A8, func_00510C50);
SAME_AS_BOOT(GB_GetHeroFromUID, GB_GetHeroFromUID);
SHARED(GB_GetHeroMobyClass__Fi, GB_GetHeroMobyClass__Fi);
SAME_AS_BOOT(GB_IsMobyAHero, GB_IsMobyAHero);
SHARED(func_00629918, _FigureOutIntelligentFrameRate__Fv);
SHARED(func_00629A50, GB_StartGame__Fv);
SHARED(func_00629B30, GB_HeroPause__Fib);
SHARED(func_00629B68, GB_Init__Fv);
SHARED(func_00629BD8, GB_LocalOnlyInit__Fv);
SHARED(func_00629C70, GB_InitNetBogeys__Fv);
SHARED(func_00629CA0, GB_GetFirstEmptyReqIdx__Fv);
SHARED(func_00629CD8, GB_AddNetBogey__FP12MobyInstancei);
SHARED(func_00629D60, GB_RemoveNetBogey__FP12MobyInstance);
SHARED(func_00629DC0, GB_InitHookShot__Fv);
SHARED(func_00629ED8, GB_Shutdown__Fv);
SAME_AS_BOOT(func_00629F30, func_0044D930);
SAME_AS_BOOT(func_00629F38, GB_GetDistSquaredToClosestPlayer3D);
SHARED(func_00629FC0, func_005CDCB8);
SAME_AS_BOOT(GB_GetHeroMobyController, GB_GetHeroMobyController);
SAME_AS_BOOT(GB_AssignLocalPlayerToWeapon__FP12MobyInstancePP4Hero, GB_AssignLocalPlayerToWeapon);
SHARED(GB_HandleSplitScreenVisibility__Fv, GB_HandleSplitScreenVisibility__Fv);
SAME_AS_BOOT(GB_IsCoopLevel__Fv, GB_IsCoopLevel);
SHARED(GB_IsSplitScreenLevel__Fv, GB_IsSplitScreenLevel__Fv);
SAME_AS_BOOT(func_0062A4C0, func_0044E1C0);
SHARED(GB_LocalOnlyUpdate__Fv, GB_LocalOnlyUpdate__Fv);
SAME_AS_BOOT(func_0062A528, mode_creditsInit);
SAME_AS_BOOT(GB_GetDamager, GB_GetDamager);
SAME_AS_BOOT(GB_GetHeroDamager, GB_GetHeroDamager);
SAME_AS_BOOT(GB_IsClientAlive, GB_IsClientAlive);
SHARED(func_0062A6B0, func_01_00666830);
SHARED(func_0062A708, func_01_00666888);
SHARED(func_0062A788, func_01_00666908);
SHARED(func_0062A858, Initialize__5Guber);
SHARED(func_0062A8A8, UpdateConnectionInfo__5Guberii);
