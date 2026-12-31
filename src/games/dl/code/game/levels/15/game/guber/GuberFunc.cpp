// Level image 15, .text piece game/guber/GuberFunc at 0x00633a10 (0x1220 bytes).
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
SAME_AS_BOOT(func_00633A78, func_00510C50);
SAME_AS_BOOT(GB_GetHeroFromUID, GB_GetHeroFromUID);
SHARED(GB_GetHeroMobyClass__Fi, GB_GetHeroMobyClass__Fi);
SAME_AS_BOOT(GB_IsMobyAHero, GB_IsMobyAHero);
SHARED(func_00633BE8, _FigureOutIntelligentFrameRate__Fv);
SHARED(func_00633D20, GB_StartGame__Fv);
SHARED(func_00633E00, GB_HeroPause__Fib);
SHARED(func_00633E38, GB_Init__Fv);
SHARED(func_00633EA8, GB_LocalOnlyInit__Fv);
SHARED(func_00633F40, GB_InitNetBogeys__Fv);
SHARED(func_00633F70, GB_GetFirstEmptyReqIdx__Fv);
SHARED(func_00633FA8, GB_AddNetBogey__FP12MobyInstancei);
SHARED(func_00634030, GB_RemoveNetBogey__FP12MobyInstance);
SHARED(func_00634090, GB_InitHookShot__Fv);
SHARED(func_006341A8, GB_Shutdown__Fv);
SHARED(func_00634200, func_05_0063C670);
SAME_AS_BOOT(func_00634298, GB_GetDistSquaredToClosestPlayer3D);
SHARED(func_00634320, func_005CDCB8);
SAME_AS_BOOT(GB_GetHeroMobyController, GB_GetHeroMobyController);
SAME_AS_BOOT(GB_AssignLocalPlayerToWeapon__FP12MobyInstancePP4Hero, GB_AssignLocalPlayerToWeapon);
SHARED(GB_HandleSplitScreenVisibility__Fv, GB_HandleSplitScreenVisibility__Fv);
SAME_AS_BOOT(GB_IsCoopLevel__Fv, GB_IsCoopLevel);
SHARED(GB_IsSplitScreenLevel__Fv, GB_IsSplitScreenLevel__Fv);
SAME_AS_BOOT(func_00634820, func_0044E1C0);
SHARED(GB_LocalOnlyUpdate__Fv, GB_LocalOnlyUpdate__Fv);
SAME_AS_BOOT(func_00634888, mode_creditsInit);
SAME_AS_BOOT(GB_GetDamager, GB_GetDamager);
SAME_AS_BOOT(GB_GetHeroDamager, GB_GetHeroDamager);
SAME_AS_BOOT(GB_IsClientAlive, GB_IsClientAlive);
SHARED(func_00634A10, func_01_00666830);
SHARED(func_00634A68, func_01_00666888);
SHARED(func_00634AE8, func_01_00666908);
SHARED(func_00634BB8, Initialize__5Guber);
SHARED(func_00634C08, UpdateConnectionInfo__5Guberii);
