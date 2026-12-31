// Level image 00, .text piece game/guber/Targeting at 0x00702b58 (0x9e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GB_SetGunpointMobyIfTarget, GB_SetGunpointMobyIfTarget);
SAME_AS_BOOT(func_00702C00, func_00513568);
SHARED(func_00702C08, func_0062A4C0);
SAME_AS_BOOT(func_00702C48, mode_creditsInit);
SAME_AS_BOOT(func_00702C68, mode_creditsInit);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/Targeting", func_00702C88);
SHARED(func_00702CA8, GB_AssignMessageHandlers__Fv);
SHARED(func_00702D78, GB_NetEventSize__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00702D90, GB_FakeHeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00702DF8, func_0062A6A8);
SHARED(func_00702E10, func_0062A6C0);
SHARED(func_00702ED0, GB_HeroStateMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00702F60, GB_ShotSpawnMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00703140, GB_HeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00703218, GB_HeroWarpMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_007032A8, GB_MobyDestructMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00703320, GB_GadgetEventMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_007033C8, GB_VehiclePosRotUpdateMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00703430, GB_VehiclePosRotUpdateMessageSend__FP30tNW_VehiclePosRotUpdateMessage);
SHARED(func_00703488, GB_KillDeathMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_007034B8, GB_GetHitMessageCallback__FP21NetTypeConnectionInfoiiPv);
