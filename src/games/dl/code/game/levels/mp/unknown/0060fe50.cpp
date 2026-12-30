// Level image mp, .text piece unknown/0060fe50 at 0x0060fe50 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_0060FE50, func_00515710);
SAME_AS_BOOT(func_0060FE58, InitForCheats);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", SendGetHitMessage__9LocalHeroR4vec4bScT2);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", UpdateNetData__9LocalHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", UpdateHeroes__9LocalHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", Create__9LocalHeroii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", CreateCampaignHero__9LocalHeroi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(CreateBotHero__9LocalHeroi, InitForCheats);
SAME_AS_BOOT(func_00611010, func_0044A408);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", __4Hero);
SAME_AS_BOOT(getSlot__9LocalHero, IsTrackingRegisters);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", __10FpsCamVars);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", Initialize__10GuberEvent);
