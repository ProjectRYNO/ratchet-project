// Level image 00, .text piece game/guber/GuberFunc at 0x006a9160 (0xfa0 bytes).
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
SAME_AS_BOOT(func_006A91C8, func_00510C50);
SAME_AS_BOOT(GB_GetHeroFromUID, GB_GetHeroFromUID);
SHARED(GB_GetHeroMobyClass__Fi, GB_GetHeroMobyClass__Fi);
SAME_AS_BOOT(GB_IsMobyAHero, GB_IsMobyAHero);
SHARED(func_006A9338, _FigureOutIntelligentFrameRate__Fv);
SHARED(func_006A9470, GB_StartGame__Fv);
SHARED(func_006A9550, GB_HeroPause__Fib);
SHARED(func_006A9588, GB_Init__Fv);
SHARED(func_006A95F8, GB_LocalOnlyInit__Fv);
SHARED(func_006A9690, GB_InitNetBogeys__Fv);
SHARED(func_006A96C0, GB_AddNetBogey__FP12MobyInstancei);
SHARED(func_006A9748, GB_RemoveNetBogey__FP12MobyInstance);
SHARED(func_006A97A8, GB_InitHookShot__Fv);
SHARED(func_006A98C0, GB_Shutdown__Fv);
SAME_AS_BOOT(func_006A9918, func_0044D930);
SAME_AS_BOOT(GB_GetDistSquaredToClosestPlayer3D, GB_GetDistSquaredToClosestPlayer3D);
SAME_AS_BOOT(func_006A99A8, func_00510DD8);
SAME_AS_BOOT(GB_GetHeroMobyController, GB_GetHeroMobyController);
SAME_AS_BOOT(GB_AssignLocalPlayerToWeapon, GB_AssignLocalPlayerToWeapon);
SHARED(GB_HandleSplitScreenVisibility__Fv, GB_HandleSplitScreenVisibility__Fv);
SAME_AS_BOOT(GB_IsCoopLevel__Fv, GB_IsCoopLevel);
SHARED(GB_IsSplitScreenLevel__Fv, GB_IsSplitScreenLevel__Fv);
SAME_AS_BOOT(func_006A9E88, func_0044E1C0);
SHARED(GB_LocalOnlyUpdate__Fv, GB_LocalOnlyUpdate__Fv);
SAME_AS_BOOT(func_006A9EF0, mode_creditsInit);
SAME_AS_BOOT(GB_GetDamager, GB_GetDamager);
SAME_AS_BOOT(GB_GetHeroDamager, GB_GetHeroDamager);
SAME_AS_BOOT(GB_IsClientAlive, GB_IsClientAlive);
SAME_AS_BOOT(func_006AA078, func_004636B8);
SHARED(func_006AA088, Initialize__5Guber);
SHARED(func_006AA0D8, UpdateConnectionInfo__5Guberii);
