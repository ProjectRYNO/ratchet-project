// Shared level code, .text piece game/guber/Vehicle.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_RegisterVehicleTypeByOClass__Fi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_InitShotTypesForVehicle__FP18VehicleInterface_t);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleGetBaseStruct__FiP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleSetupHealthAndDamage__FP11VehicleBasefff);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleSendPosRotMessage__FP11VehicleBaseibN22);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehiclePlayerDeletionHandler__FP4Heroi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleHandlePosRotUpdateMessage__FP30tNW_VehiclePosRotUpdateMessage);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", func_00616D10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", func_00616E70);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", func_00617838);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", func_00617920);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleCheckEnterVehicle__FRb);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleKickPlayerOut__FP11VehicleBaseP9LocalHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehiclePlayerAction__FP11VehicleBaseRb);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleUpdatePlayerPassenger__FP4Herob);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleCheckDeathHeight__FP11VehicleBasef);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleIsHeroInValidState__FP4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_UpdateRemoteVehicleMovement__FP11VehicleBase);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_UpdateVehicleMovement__FP11VehicleBasei);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehiclePreExplode__FP11VehicleBaseP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehiclePreExplodeByJoints__FP11VehicleBaseP12MobyInstanceiPi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleAssignColor__FP11VehicleBasei);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleHandleSplitScreenVisibility__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleRadarBlip__FP11VehicleBase);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleUpdateHeroStateValidity__FP11VehicleBase);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_UpdateVehicles__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehiclePrepForCollision__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleCleanUpAfterCollision__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_AutoGrabPlayers__FP12MobyInstancebT1);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GB_VehicleAttachFlag__FP11VehicleBaseP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", __11VehicleBase);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", __8tDR_Vars);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", InitInstance__4Team);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Vehicle", GetTeamColor__4Teami);
