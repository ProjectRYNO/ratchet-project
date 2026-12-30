// Level image mp, .text piece game/update/moby6249 at 0x00405950 (0x4f70 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(M6249_UpdateDamage, M6249_UpdateDamage);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", UpdateMoby_6249__FP12MobyInstance);
SAME_AS_BOOT(SpawnMoby6249, SpawnMoby6249);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00406060);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00406080);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_004065B8);
SAME_AS_BOOT(func_004066A8, InitForCheats);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_004066B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00406800);
SAME_AS_BOOT(func_00407840, func_0054C248);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00407848);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00407B58);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00407E20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00407E70);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00408198);
SAME_AS_BOOT(func_004081C8, M8263_DrawScreenFlash);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00408218);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_004087A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_004089B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00409460);
SAME_AS_BOOT(func_00409B50, func_0053E158);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00409B58);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00409DE0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_0040A060);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_0040A0C0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", UpdateMoby_6295__FP12MobyInstance);
SAME_AS_BOOT(func_0040A768, SpawnMoby_6295);
