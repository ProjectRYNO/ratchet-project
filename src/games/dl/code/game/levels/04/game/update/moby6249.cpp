// Level image 04, .text piece game/update/moby6249 at 0x00442ed8 (0x2680 bytes).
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
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/update/moby6249", func_004435E8);
SHARED(func_00443608, func_00406080);
SHARED(func_00443B40, func_004065B8);
SAME_AS_BOOT(func_00443C30, InitForCheats);
SHARED(func_00443C38, func_0040A0C0);
SHARED(UpdateMoby_6295__FP12MobyInstance, UpdateMoby_6295__FP12MobyInstance);
SAME_AS_BOOT(func_004442E0, SpawnMoby_6295);
SAME_AS_BOOT(func_00444438, SpawnMoby_6295s);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/update/moby6249", func_004446E0);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/update/moby6249", UpdateMoby_6298__FP12MobyInstance);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/update/moby6249", func_00444FA0);
SAME_AS_BOOT(func_00445550, func_0044D930);
