// Level image 11, .text piece game/update/moby6249 at 0x004432d0 (0x2680 bytes).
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
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby6249", func_004439E0);
SHARED(func_00443A00, func_00406080);
SHARED(func_00443F38, func_004065B8);
SAME_AS_BOOT(func_00444028, InitForCheats);
SHARED(func_00444030, func_0040A0C0);
SHARED(UpdateMoby_6295__FP12MobyInstance, UpdateMoby_6295__FP12MobyInstance);
SAME_AS_BOOT(func_004446D8, SpawnMoby_6295);
SAME_AS_BOOT(func_00444830, SpawnMoby_6295s);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby6249", func_00444AD8);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby6249", UpdateMoby_6298__FP12MobyInstance);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby6249", func_00445398);
SAME_AS_BOOT(func_00445948, func_0044D930);
