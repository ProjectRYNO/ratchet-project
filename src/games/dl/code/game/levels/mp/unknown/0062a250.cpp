// Level image mp, .text piece unknown/0062a250 at 0x0062a250 (0xba0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_0062A250, func_00438C80);
SHARED(GB_UpdateTargeting__FP9LocalHero, GB_UpdateTargeting__FP9LocalHero);
SAME_AS_BOOT(func_0062A410, GB_SetGunpointMobyIfTarget);
SAME_AS_BOOT(func_0062A4B8, func_00513568);
SHARED(func_0062A4C0, func_0062A4C0);
SAME_AS_BOOT(func_0062A500, mode_creditsInit);
SAME_AS_BOOT(func_0062A520, mode_creditsInit);
SAME_AS_BOOT(func_0062A540, func_004393F8);
SHARED(GB_AssignMessageHandlers__Fv, GB_AssignMessageHandlers__Fv);
SHARED(GB_NetEventSize__FP21NetTypeConnectionInfoiiPv, GB_NetEventSize__FP21NetTypeConnectionInfoiiPv);
SHARED(GB_FakeHeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv, GB_FakeHeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0062A6A8, func_0062A6A8);
SHARED(func_0062A6C0, func_0062A6C0);
SHARED(GB_HeroStateMessageCallback__FP21NetTypeConnectionInfoiiPv, GB_HeroStateMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(GB_ShotSpawnMessageCallback__FP21NetTypeConnectionInfoiiPv, GB_ShotSpawnMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(GB_HeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv, GB_HeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(GB_HeroWarpMessageCallback__FP21NetTypeConnectionInfoiiPv, GB_HeroWarpMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(GB_MobyDestructMessageCallback__FP21NetTypeConnectionInfoiiPv, GB_MobyDestructMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(GB_GadgetEventMessageCallback__FP21NetTypeConnectionInfoiiPv, GB_GadgetEventMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(GB_VehiclePosRotUpdateMessageCallback__FP21NetTypeConnectionInfoiiPv, GB_VehiclePosRotUpdateMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(GB_VehiclePosRotUpdateMessageSend__FP30tNW_VehiclePosRotUpdateMessage, GB_VehiclePosRotUpdateMessageSend__FP30tNW_VehiclePosRotUpdateMessage);
SHARED(GB_KillDeathMessageCallback__FP21NetTypeConnectionInfoiiPv, GB_KillDeathMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(GB_GetHitMessageCallback__FP21NetTypeConnectionInfoiiPv, GB_GetHitMessageCallback__FP21NetTypeConnectionInfoiiPv);
