// Level image mp, .text piece game/weapons at 0x0059cec0 (0x6b78 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

/* Shield charger state (prototype weapons.cpp). */
extern float ShieldChargerHitPoints __asm__("D_0022328C");
extern int ShieldChargerInvinc __asm__("D_00223290");
int FastDecTimer(int &) __asm__("FastDecTimer");

SAME_AS_BOOT(WPN_DrawReticule, WPN_DrawReticule);
SAME_AS_BOOT(func_0059D580, func_00478E20);
SAME_AS_BOOT(WPN_MP_CalcProjectileVelocity, WPN_MP_CalcProjectileVelocity);
SHARED(WPN_MP_CalculateTrajectory__FP4HeroR4vec4T1fT1T1P12MobyInstancebPP12MobyInstancePii, WPN_MP_CalculateTrajectory__FP4HeroR4vec4T1fT1T1P12MobyInstancebPP12MobyInstancePii);
SAME_AS_BOOT(WPN_CalculateTrajectory, WPN_CalculateTrajectory);
SAME_AS_BOOT(WPN_AddGravity, WPN_AddGravity);
SAME_AS_BOOT(WPN_GetUp, WPN_GetUp);
SHARED(func_0059E8C8, func_0059E8C8);
SAME_AS_BOOT(WPN_MP_AddGravity, WPN_MP_AddGravity);
SAME_AS_BOOT(WPN_MP_GetUp, WPN_MP_GetUp);
SHARED(WPN_HandleProjectileDeflection__FR29WPN_ProjectileCollisionParamsi, WPN_HandleProjectileDeflection__FR29WPN_ProjectileCollisionParamsi);
SAME_AS_BOOT(func_0059EEF8, func_00438C80);
SAME_AS_BOOT(WPN_CacheTarget, WPN_CacheTarget);
SAME_AS_BOOT(WPN_CheckCacheForTargetable, WPN_CheckCacheForTargetable);
SAME_AS_BOOT(func_0059EFD0, func_004EA6C0);
SAME_AS_BOOT(WPN_UpdateCachedTargets, WPN_UpdateCachedTargets);
SAME_AS_BOOT(WPN_ClearCachedTargets, WPN_ClearCachedTargets);
SAME_AS_BOOT(WPN_AttachVelOrientExternal, WPN_AttachVelOrientExternal);
SAME_AS_BOOT(WPN_RemoveVelOrientExternal, WPN_RemoveVelOrientExternal);
SAME_AS_BOOT(WPN_VelOrientExternal, WPN_VelOrientExternal);
SHARED(func_0059F3E8, func_0059F3E8);
SHARED(func_0059F628, func_0059F628);
SAME_AS_BOOT(WPN_KillAllSoundsForPendingScene, WPN_KillAllSoundsForPendingScene);
SAME_AS_BOOT(func_0059F738, func_0047F540);
GAME_SECTION(WPN_DecShieldChargerInvincibilityTimer__Fv) void WPN_DecShieldChargerInvincibilityTimer(void)
{
	FastDecTimer(ShieldChargerInvinc);
}

GAME_SECTION(WPN_IsShieldChargerActive__Fv) float WPN_IsShieldChargerActive(void)
{
	return ShieldChargerHitPoints;
}

JUNK_ASM(func_0059F770,
	"\tsw $0, 0x0($28)\n");
GAME_SECTION(WPN_ZeroShieldCharger__Fv) void WPN_ZeroShieldCharger(void)
{
	ShieldChargerHitPoints = 0;
	ShieldChargerInvinc = 0;
}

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
SAME_AS_BOOT(func_005A23F8, func_0044D930);
SAME_AS_BOOT(WPN_ShowcaseGadget, WPN_ShowcaseGadget);
SAME_AS_BOOT(WPN_Showcase_Side, WPN_Showcase_Side);
SAME_AS_BOOT(WPN_Showcase_Visor, WPN_Showcase_Visor);
SAME_AS_BOOT(WPN_ShowcaseGadgets, WPN_ShowcaseGadgets);
SAME_AS_BOOT(WPN_UpgradeDrawFx, WPN_UpgradeDrawFx);
SHARED(func_005A2988, func_005A2988);
SHARED(func_005A2A18, func_005A2A18);
SAME_AS_BOOT(WPN_AddHeroExternal_Pos, WPN_AddHeroExternal_Pos);
SHARED(func_005A2C98, func_005A2C98);
SHARED(func_005A2D20, func_005A2D20);
SHARED(func_005A2D80, func_005A2D80);
SHARED(func_005A2FC0, func_005A2FC0);
SAME_AS_BOOT(func_005A3218, func_0044D930);
SHARED(func_005A3228, func_005A3228);
SHARED(func_005A3280, func_005A3280);
SAME_AS_BOOT(func_005A3338, func_004E2278);
SHARED(func_005A3348, func_005A3348);
SAME_AS_BOOT(WPN_RC3InitWeaponsOnMovingTrain, WPN_RC3InitWeaponsOnMovingTrain);
SAME_AS_BOOT(func_005A3480, func_0047F540);
SAME_AS_BOOT(WPN_BangelizeWeapons, WPN_BangelizeWeapons);
SHARED(WPN_Firing_WallCheck__FG4vec4T0P12MobyInstanceP4Hero, WPN_Firing_WallCheck__FG4vec4T0P12MobyInstanceP4Hero);
SAME_AS_BOOT(WPN_TurnOnHoloShields, WPN_TurnOnHoloShields);
SAME_AS_BOOT(WPN_TurnOffHoloShields, WPN_TurnOffHoloShields);
SAME_AS_BOOT(func_005A3A20, func_0047F540);
