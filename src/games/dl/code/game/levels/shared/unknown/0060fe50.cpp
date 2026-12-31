// Shared level code, .text piece unknown/0060fe50.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", SendGetHitMessage__9LocalHeroR4vec4bScT2);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", UpdateNetData__9LocalHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", UpdateHeroes__9LocalHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", Create__9LocalHeroii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", CreateCampaignHero__9LocalHeroi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", CreateMultiHero__9LocalHeroi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", __4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", getSlot__9LocalHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0060fe50", Initialize__10GuberEvent);
