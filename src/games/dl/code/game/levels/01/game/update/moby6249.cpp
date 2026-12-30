// Level image 01, .text piece game/update/moby6249 at 0x0041ea98 (0x74a8 bytes).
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
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_0041F1A8);
SHARED(func_0041F1C8, func_00406080);
SHARED(func_0041F700, func_004065B8);
SAME_AS_BOOT(func_0041F7F0, InitForCheats);
SHARED(func_0041F7F8, func_004066B0);
SHARED(func_0041F948, func_00406800);
SAME_AS_BOOT(func_00420988, func_0054C248);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_00420990);
SHARED(func_00420CA0, func_00407B58);
SHARED(func_00420F68, func_00407E20);
SHARED(func_00420FB8, func_00407E70);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_004212E0);
SAME_AS_BOOT(func_00421310, M8263_DrawScreenFlash);
SHARED(func_00421360, func_00408218);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_004218E8);
SHARED(func_00421B00, func_004089B8);
SHARED(func_004225A8, func_00409460);
SAME_AS_BOOT(func_00422C98, func_0053E158);
SHARED(func_00422CA0, func_00409B58);
SHARED(func_00422F28, func_00409DE0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_004231A8);
SHARED(func_00423208, func_0040A0C0);
SHARED(UpdateMoby_6295__FP12MobyInstance, UpdateMoby_6295__FP12MobyInstance);
SAME_AS_BOOT(func_004238B0, SpawnMoby_6295);
SAME_AS_BOOT(func_00423A08, SpawnMoby_6295s);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_00423CB0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_00423DE8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_004241D8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_00424458);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_00424660);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_004248A8);
SAME_AS_BOOT(func_00424BC0, M3303_CapBolt);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_00424BE8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", UpdateMoby_6298__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/update/moby6249", func_00425988);
SAME_AS_BOOT(func_00425F38, func_0044D930);
