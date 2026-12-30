// Level image 13, .text piece game/update/moby6249 at 0x0042cf18 (0x74a8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(M6249_UpdateDamage, M6249_UpdateDamage);
SHARED(UpdateMoby_6249__FP12MobyInstance, UpdateMoby_6249__FP12MobyInstance);
SAME_AS_BOOT(SpawnMoby6249, SpawnMoby6249);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby6249", func_0042D628);
SHARED(func_0042D648, func_00406080);
SHARED(func_0042DB80, func_004065B8);
SAME_AS_BOOT(func_0042DC70, InitForCheats);
SHARED(func_0042DC78, func_004066B0);
SHARED(func_0042DDC8, func_00406800);
SAME_AS_BOOT(func_0042EE08, func_0054C248);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby6249", func_0042EE10);
SHARED(func_0042F120, func_00407B58);
SHARED(func_0042F3E8, func_00407E20);
SHARED(func_0042F438, func_00407E70);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby6249", func_0042F760);
SAME_AS_BOOT(func_0042F790, M8263_DrawScreenFlash);
SHARED(func_0042F7E0, func_00408218);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby6249", func_0042FD68);
SHARED(func_0042FF80, func_004089B8);
SHARED(func_00430A28, func_00409460);
SAME_AS_BOOT(func_00431118, func_0053E158);
SHARED(func_00431120, func_00409B58);
SHARED(func_004313A8, func_00409DE0);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby6249", func_00431628);
SHARED(func_00431688, func_0040A0C0);
SHARED(UpdateMoby_6295__FP12MobyInstance, UpdateMoby_6295__FP12MobyInstance);
SAME_AS_BOOT(func_00431D30, SpawnMoby_6295);
SAME_AS_BOOT(func_00431E88, SpawnMoby_6295s);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby6249", func_00432130);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby6249", func_00432268);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby6249", func_00432658);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby6249", func_004328D8);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby6249", func_00432AE0);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby6249", func_00432D28);
SAME_AS_BOOT(func_00433040, M3303_CapBolt);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby6249", func_00433068);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby6249", UpdateMoby_6298__FP12MobyInstance);
INCLUDE_ASM("build/levels/13/asm/nonmatchings/game/update/moby6249", func_00433E08);
SAME_AS_BOOT(func_004343B8, func_0044D930);
