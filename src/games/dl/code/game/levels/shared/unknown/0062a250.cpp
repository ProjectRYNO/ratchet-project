// Shared level code, .text piece unknown/0062a250.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", GB_UpdateTargeting__FP9LocalHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0062a250", func_0062A4C0);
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
