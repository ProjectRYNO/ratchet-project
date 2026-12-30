// Level image 07, .text piece unknown/00643618 at 0x00643618 (0x14e8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(func_00643618, func_00515710);
SAME_AS_BOOT(func_00643620, InitForCheats);
SHARED(func_00643628, SendGetHitMessage__9LocalHeroR4vec4bScT2);
SHARED(func_006436E8, UpdateNetData__9LocalHero);
SHARED(func_00643780, UpdateHeroes__9LocalHero);
SHARED(func_006437F0, Create__9LocalHeroii);
SHARED(func_00643860, CreateCampaignHero__9LocalHeroi);
SHARED(func_00643B98, CreateMultiHero__9LocalHeroi);
SAME_AS_BOOT(func_006447D0, InitForCheats);
SAME_AS_BOOT(func_006447D8, func_0044A408);
SHARED(func_006447E0, __4Hero);
SAME_AS_BOOT(func_00644A70, IsTrackingRegisters);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/unknown/00643618", func_00644A78);
SHARED(func_00644A80, Initialize__10GuberEvent);
