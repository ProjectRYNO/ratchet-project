// Level image mp, .text piece unknown/0062a250 at 0x0062a250 (0xba0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_0062A250, func_00438C80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_UpdateTargeting__FP9LocalHero);
SAME_AS_BOOT(func_0062A410, GB_SetGunpointMobyIfTarget);
SAME_AS_BOOT(func_0062A4B8, func_00513568);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", func_0062A4C0);
SAME_AS_BOOT(func_0062A500, mode_creditsInit);
SAME_AS_BOOT(func_0062A520, mode_creditsInit);
SAME_AS_BOOT(func_0062A540, func_004393F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_AssignMessageHandlers__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_NetEventSize__FP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_FakeHeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", func_0062A6A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", func_0062A6C0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_HeroStateMessageCallback__FP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_ShotSpawnMessageCallback__FP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_HeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_HeroWarpMessageCallback__FP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_MobyDestructMessageCallback__FP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_GadgetEventMessageCallback__FP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_VehiclePosRotUpdateMessageCallback__FP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_VehiclePosRotUpdateMessageSend__FP30tNW_VehiclePosRotUpdateMessage);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_KillDeathMessageCallback__FP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_GetHitMessageCallback__FP21NetTypeConnectionInfoiiPv);
