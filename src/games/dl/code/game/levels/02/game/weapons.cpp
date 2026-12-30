// Level image 02, .text piece game/weapons at 0x005e4dc8 (0x6e68 bytes).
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
SAME_AS_BOOT(func_005E5488, func_00478E20);
SAME_AS_BOOT(WPN_MP_CalcProjectileVelocity, WPN_MP_CalcProjectileVelocity);
SHARED(WPN_MP_CalculateTrajectory__FP4HeroR4vec4T1fT1T1P12MobyInstancebPP12MobyInstancePii, WPN_MP_CalculateTrajectory__FP4HeroR4vec4T1fT1T1P12MobyInstancebPP12MobyInstancePii);
SAME_AS_BOOT(WPN_CalculateTrajectory, WPN_CalculateTrajectory);
SAME_AS_BOOT(WPN_AddGravity, WPN_AddGravity);
SAME_AS_BOOT(WPN_GetUp, WPN_GetUp);
SHARED(func_005E67D0, func_0059E8C8);
SAME_AS_BOOT(WPN_MP_AddGravity, WPN_MP_AddGravity);
SAME_AS_BOOT(WPN_MP_GetUp, WPN_MP_GetUp);
SHARED(WPN_HandleProjectileDeflection__FR29WPN_ProjectileCollisionParamsi, WPN_HandleProjectileDeflection__FR29WPN_ProjectileCollisionParamsi);
SHARED(WPN_GetJointManip__Fi, WPN_GetJointManip__Fi);
SHARED(WPN_AttachJointManipFromCache__FP12MobyInstancei, WPN_AttachJointManipFromCache__FP12MobyInstancei);
SHARED(WPN_RemoveJointManipFromCache__Fi, WPN_RemoveJointManipFromCache__Fi);
SAME_AS_BOOT(WPN_CacheTarget, WPN_CacheTarget);
SAME_AS_BOOT(WPN_CheckCacheForTargetable, WPN_CheckCacheForTargetable);
SAME_AS_BOOT(func_005E6FE0, func_004EA6C0);
SAME_AS_BOOT(WPN_UpdateCachedTargets, WPN_UpdateCachedTargets);
SAME_AS_BOOT(WPN_ClearCachedTargets, WPN_ClearCachedTargets);
SAME_AS_BOOT(WPN_AttachVelOrientExternal, WPN_AttachVelOrientExternal);
SAME_AS_BOOT(WPN_RemoveVelOrientExternal, WPN_RemoveVelOrientExternal);
SAME_AS_BOOT(WPN_VelOrientExternal, WPN_VelOrientExternal);
SHARED(func_005E73F8, func_0059F3E8);
SHARED(func_005E7638, func_0059F628);
SAME_AS_BOOT(WPN_KillAllSoundsForPendingScene, WPN_KillAllSoundsForPendingScene);
SAME_AS_BOOT(func_005E7748, func_004EAB68);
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
SAME_AS_BOOT(func_005EA3D0, func_0044D930);
SAME_AS_BOOT(WPN_ShowcaseGadget, WPN_ShowcaseGadget);
SAME_AS_BOOT(WPN_Showcase_Side, WPN_Showcase_Side);
SAME_AS_BOOT(WPN_Showcase_Visor, WPN_Showcase_Visor);
SAME_AS_BOOT(WPN_ShowcaseGadgets, WPN_ShowcaseGadgets);
SAME_AS_BOOT(WPN_UpgradeDrawFx, WPN_UpgradeDrawFx);
SHARED(func_005EA960, func_005A2988);
SHARED(func_005EA9F0, func_005A2A18);
SAME_AS_BOOT(WPN_AddHeroExternal_Pos, WPN_AddHeroExternal_Pos);
SHARED(func_005EAC70, func_005A2C98);
SHARED(func_005EACF8, func_005A2D20);
SHARED(func_005EAD58, func_005A2D80);
SHARED(func_005EAF98, func_005A2FC0);
SHARED(func_005EB1F0, func_01_0063B140);
SHARED(func_005EB268, func_01_0063B1B8);
SHARED(func_005EB298, func_01_0063B1E8);
SAME_AS_BOOT(func_005EB410, func_0044D930);
SHARED(func_005EB420, func_005A3228);
SHARED(func_005EB478, func_005A3280);
SAME_AS_BOOT(func_005EB530, func_004E2278);
SHARED(func_005EB540, func_005A3348);
SAME_AS_BOOT(WPN_RC3InitWeaponsOnMovingTrain, WPN_RC3InitWeaponsOnMovingTrain);
SAME_AS_BOOT(func_005EB678, func_0047F540);
SAME_AS_BOOT(WPN_BangelizeWeapons, WPN_BangelizeWeapons);
SHARED(WPN_Firing_WallCheck__FG4vec4T0P12MobyInstanceP4Hero, WPN_Firing_WallCheck__FG4vec4T0P12MobyInstanceP4Hero);
SAME_AS_BOOT(WPN_TurnOnHoloShields, WPN_TurnOnHoloShields);
SAME_AS_BOOT(WPN_TurnOffHoloShields, WPN_TurnOffHoloShields);
SAME_AS_BOOT(func_005EBC18, func_0047F540);
