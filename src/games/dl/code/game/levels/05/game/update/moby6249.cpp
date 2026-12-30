// Level image 05, .text piece game/update/moby6249 at 0x00425f58 (0x74a8 bytes).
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
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby6249", func_00426668);
SHARED(func_00426688, func_00406080);
SHARED(func_00426BC0, func_004065B8);
SAME_AS_BOOT(func_00426CB0, InitForCheats);
SHARED(func_00426CB8, func_004066B0);
SHARED(func_00426E08, func_00406800);
SAME_AS_BOOT(func_00427E48, func_0054C248);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby6249", func_00427E50);
SHARED(func_00428160, func_00407B58);
SHARED(func_00428428, func_00407E20);
SHARED(func_00428478, func_00407E70);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby6249", func_004287A0);
SAME_AS_BOOT(func_004287D0, M8263_DrawScreenFlash);
SHARED(func_00428820, func_00408218);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby6249", func_00428DA8);
SHARED(func_00428FC0, func_004089B8);
SHARED(func_00429A68, func_00409460);
SAME_AS_BOOT(func_0042A158, func_0053E158);
SHARED(func_0042A160, func_00409B58);
SHARED(func_0042A3E8, func_00409DE0);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby6249", func_0042A668);
SHARED(func_0042A6C8, func_0040A0C0);
SHARED(UpdateMoby_6295__FP12MobyInstance, UpdateMoby_6295__FP12MobyInstance);
SAME_AS_BOOT(func_0042AD70, SpawnMoby_6295);
SAME_AS_BOOT(func_0042AEC8, SpawnMoby_6295s);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby6249", func_0042B170);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby6249", func_0042B2A8);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby6249", func_0042B698);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby6249", func_0042B918);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby6249", func_0042BB20);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby6249", func_0042BD68);
SAME_AS_BOOT(func_0042C080, M3303_CapBolt);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby6249", func_0042C0A8);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby6249", UpdateMoby_6298__FP12MobyInstance);
INCLUDE_ASM("build/levels/05/asm/nonmatchings/game/update/moby6249", func_0042CE48);
SAME_AS_BOOT(func_0042D3F8, func_0044D930);
