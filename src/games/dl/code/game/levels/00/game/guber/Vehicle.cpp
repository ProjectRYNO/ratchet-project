// Level image 00, .text piece game/guber/Vehicle at 0x006ef338 (0x6350 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GB_GetNumVehicles, GetLastFreezeDialogType);
SAME_AS_BOOT(GB_GetVehicle, GB_GetVehicle);
SAME_AS_BOOT(GB_GetVehicleForMoby, GB_GetVehicleForMoby);
SAME_AS_BOOT(func_006EF3C8, func_0053CCE0);
SHARED(GB_VehicleSendPosRotMessage__FP11VehicleBaseibN22, GB_VehicleSendPosRotMessage__FP11VehicleBaseibN22);
SAME_AS_BOOT(GB_VehicleSendMessage, GB_VehicleSendMessage);
SAME_AS_BOOT(GB_VehicleAssignPassenger, GB_VehicleAssignPassenger);
SAME_AS_BOOT(GB_VehicleExitPassenger, GB_VehicleExitPassenger);
SAME_AS_BOOT(GB_VehicleAssignDriver, GB_VehicleAssignDriver);
SAME_AS_BOOT(GB_VehicleExitDriver, GB_VehicleExitDriver);
SAME_AS_BOOT(ClearLocalPlayersWithThisFlag, ClearLocalPlayersWithThisFlag);
SAME_AS_BOOT(func_006F00B8, func_00459750);
SAME_AS_BOOT(HandleEvent__11VehicleBaseP10GuberEvent, HandleEvent___dupe2);
SHARED(GB_VehiclePlayerDeletionHandler__FP4Heroi, GB_VehiclePlayerDeletionHandler__FP4Heroi);
SHARED(GB_VehicleHandlePosRotUpdateMessage__FP30tNW_VehiclePosRotUpdateMessage, GB_VehicleHandlePosRotUpdateMessage__FP30tNW_VehiclePosRotUpdateMessage);
SAME_AS_BOOT(GB_GetVehicleFromUID, GB_GetVehicleFromUID);
SAME_AS_BOOT(func_006F0C88, func_0044A408);
SAME_AS_BOOT(func_006F0C90, GB_VehicleCheckBadHotSpot);
SHARED(func_006F0CC8, func_00616D10);
SHARED(func_006F0E28, func_00616E70);
SHARED(func_006F17F0, func_00617838);
SAME_AS_BOOT(GB_VehicleHandleDamage, GB_VehicleHandleDamage);
SAME_AS_BOOT(GB_VehicleCheckAllowDriver, GB_VehicleCheckAllowDriver);
SAME_AS_BOOT(GB_VehicleCheckAllowPassenger__FP11VehicleBaseP4Hero, GB_VehicleCheckAllowPassenger);
SHARED(GB_VehicleCheckEnterVehicle__FRb, GB_VehicleCheckEnterVehicle__FRb);
SHARED(GB_VehicleKickPlayerOut__FP11VehicleBaseP9LocalHero, GB_VehicleKickPlayerOut__FP11VehicleBaseP9LocalHero);
SHARED(GB_VehiclePlayerAction__FP11VehicleBaseRb, GB_VehiclePlayerAction__FP11VehicleBaseRb);
SHARED(GB_VehicleUpdatePlayerPassenger__FP4Herob, GB_VehicleUpdatePlayerPassenger__FP4Herob);
SAME_AS_BOOT(func_006F3928, func_0044D930);
SHARED(GB_VehicleIsHeroInValidState__FP4Hero, GB_VehicleIsHeroInValidState__FP4Hero);
SAME_AS_BOOT(GB_VehicleIsHeroInDeadVehicle, GB_VehicleIsHeroInDeadVehicle);
SAME_AS_BOOT(GB_VehicleCleanModReactions__FP11VehicleBase, GB_VehicleCleanModReactions);
SHARED(GB_UpdateRemoteVehicleMovement__FP11VehicleBase, GB_UpdateRemoteVehicleMovement__FP11VehicleBase);
SHARED(GB_UpdateVehicleMovement__FP11VehicleBasei, GB_UpdateVehicleMovement__FP11VehicleBasei);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/Vehicle", func_006F3E50);
SHARED(GB_VehicleAssignColor__FP11VehicleBasei, GB_VehicleAssignColor__FP11VehicleBasei);
SHARED(GB_VehicleHandleSplitScreenVisibility__Fv, GB_VehicleHandleSplitScreenVisibility__Fv);
SHARED(GB_VehicleRadarBlip__FP11VehicleBase, GB_VehicleRadarBlip__FP11VehicleBase);
SHARED(GB_VehicleUpdateHeroStateValidity__FP11VehicleBase, GB_VehicleUpdateHeroStateValidity__FP11VehicleBase);
SHARED(GB_UpdateVehicles__Fv, GB_UpdateVehicles__Fv);
SAME_AS_BOOT(func_006F5028, func_0044D930);
SAME_AS_BOOT(GB_VehicleShouldBeTargetedByTeam, GB_VehicleShouldBeTargetedByTeam);
SAME_AS_BOOT(GB_GetCOOPRespawnHoverBike, GB_GetCOOPRespawnHoverBike);
SHARED(GB_VehicleAttachFlag__FP11VehicleBaseP12MobyInstance, GB_VehicleAttachFlag__FP11VehicleBaseP12MobyInstance);
SAME_AS_BOOT(GB_VehicleHasPlayerLockedIn, GB_VehicleHasPlayerLockedIn);
SAME_AS_BOOT(FriendlyToTeam___dupe2, FriendlyToTeam___dupe3);
SAME_AS_BOOT(func_006F5598, GetMoby___dupe3);
SAME_AS_BOOT(func_006F55A0, GetMoby___dupe3);
SAME_AS_BOOT(func_006F55A8, mode_creditsInit);
SAME_AS_BOOT(func_006F55C8, mode_creditsInit);
SHARED(func_006F55E8, InitInstance__4Team);
SAME_AS_BOOT(func_006F5620, InitForCheats);
SHARED(func_006F5628, GetTeamColor__4Teami);
SAME_AS_BOOT(func_006F5670, GB_GetHeroFromPlayerIndex);
