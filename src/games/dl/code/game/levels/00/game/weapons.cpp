// Level image 00, .text piece game/weapons at 0x0067a870 (0x5ad0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(WPN_DrawReticule, WPN_DrawReticule);
SAME_AS_BOOT(func_0067AF30, func_00478E20);
SAME_AS_BOOT(WPN_MP_CalcProjectileVelocity, WPN_MP_CalcProjectileVelocity);
SAME_AS_BOOT(WPN_CalculateTrajectory, WPN_CalculateTrajectory);
SAME_AS_BOOT(WPN_AddGravity, WPN_AddGravity);
SAME_AS_BOOT(WPN_GetUp, WPN_GetUp);
SAME_AS_BOOT(WPN_MP_AddGravity, WPN_MP_AddGravity);
SAME_AS_BOOT(WPN_MP_GetUp, WPN_MP_GetUp);
SAME_AS_BOOT(func_0067C080, func_004EA5E0);
SAME_AS_BOOT(WPN_CacheTarget, WPN_CacheTarget);
SAME_AS_BOOT(WPN_CheckCacheForTargetable, WPN_CheckCacheForTargetable);
SAME_AS_BOOT(func_0067C160, func_004EA6C0);
SAME_AS_BOOT(WPN_UpdateCachedTargets, WPN_UpdateCachedTargets);
SAME_AS_BOOT(WPN_ClearCachedTargets, WPN_ClearCachedTargets);
SAME_AS_BOOT(WPN_AttachVelOrientExternal, WPN_AttachVelOrientExternal);
SAME_AS_BOOT(WPN_RemoveVelOrientExternal, WPN_RemoveVelOrientExternal);
SAME_AS_BOOT(WPN_VelOrientExternal, WPN_VelOrientExternal);
SHARED(func_0067C578, func_0059F3E8);
SHARED(func_0067C7B8, func_0059F628);
SAME_AS_BOOT(WPN_KillAllSoundsForPendingScene, WPN_KillAllSoundsForPendingScene);
SAME_AS_BOOT(func_0067C8C8, func_004EAB68);
SAME_AS_BOOT(WPN_SetUpgradeGadgetMode, WPN_SetUpgradeGadgetMode);
SAME_AS_BOOT(WPN_UpgradeModeInit, WPN_UpgradeModeInit);
SAME_AS_BOOT(WPN_UpgradeModeUnInit, WPN_UpgradeModeUnInit);
SAME_AS_BOOT(WPN_SetOClass, WPN_SetOClass);
SAME_AS_BOOT(WPN_CreateMoby, WPN_CreateMoby);
SAME_AS_BOOT(WPN_DeleteMoby, WPN_DeleteMoby);
SAME_AS_BOOT(WPN_UpgradeModeUpdate, WPN_UpgradeModeUpdate);
SAME_AS_BOOT(WPN_PostFX_Showcase, WPN_PostFX_Showcase);
SAME_AS_BOOT(WPN_PostFX_Screen, WPN_PostFX_Screen);
SAME_AS_BOOT(WPN_FontTicker, WPN_FontTicker);
SAME_AS_BOOT(WPN_FontScroll, WPN_FontScroll);
SAME_AS_BOOT(WPN_drawIcon, WPN_drawIcon);
SAME_AS_BOOT(WPN_IsUpgradeMoby, WPN_IsUpgradeMoby);
SAME_AS_BOOT(func_0067F550, func_0044D930);
SAME_AS_BOOT(WPN_ShowcaseGadget, WPN_ShowcaseGadget);
SAME_AS_BOOT(WPN_Showcase_Side, WPN_Showcase_Side);
SAME_AS_BOOT(WPN_Showcase_Visor, WPN_Showcase_Visor);
SAME_AS_BOOT(WPN_ShowcaseGadgets, WPN_ShowcaseGadgets);
SAME_AS_BOOT(WPN_UpgradeDrawFx, WPN_UpgradeDrawFx);
SHARED(func_0067FAE0, func_005A2988);
SHARED(func_0067FB70, func_005A2A18);
SAME_AS_BOOT(WPN_AddHeroExternal_Pos, WPN_AddHeroExternal_Pos);
SHARED(func_0067FDF0, func_005A2D20);
SAME_AS_BOOT(func_0067FE50, func_00449BE8);
SHARED(func_0067FE68, func_005A3280);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/weapons", func_0067FF20);
SAME_AS_BOOT(WPN_RC3InitWeaponsOnMovingTrain, WPN_RC3InitWeaponsOnMovingTrain);
SAME_AS_BOOT(func_0067FF98, func_0047F540);
SAME_AS_BOOT(WPN_BangelizeWeapons, WPN_BangelizeWeapons);
SAME_AS_BOOT(WPN_TurnOnHoloShields, WPN_TurnOnHoloShields);
SAME_AS_BOOT(WPN_TurnOffHoloShields, WPN_TurnOffHoloShields);
SAME_AS_BOOT(func_00680328, func_0047F540);
