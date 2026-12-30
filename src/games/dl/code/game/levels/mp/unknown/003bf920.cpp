// Level image mp, .text piece unknown/003bf920 at 0x003bf920 (0x4218 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(UpdateMoby_8299__FP12MobyInstance, UpdateMoby_8299__FP12MobyInstance);
SHARED(func_003BFCB8, func_003BFCB8);
SHARED(func_003BFDF8, func_003BFDF8);
SAME_AS_BOOT(func_003C03E0, M8299_Attach);
SAME_AS_BOOT(func_003C03F8, M8299_Unattach);
SAME_AS_BOOT(func_003C0410, M8299_IsAttached);
SHARED(func_003C0420, func_003C0420);
SHARED(func_003C0520, func_003C0520);
SHARED(func_003C0588, func_003C0588);
SHARED(func_003C05D8, func_003C05D8);
SHARED(func_003C08E8, func_003C08E8);
SHARED(func_003C0B80, func_003C0B80);
SHARED(func_003C1310, func_003C1310);
SHARED(func_003C1890, func_003C1890);
SHARED(func_003C1CC8, func_003C1CC8);
SHARED(func_003C1D30, func_003C1D30);
SHARED(func_003C1FC0, func_003C1FC0);
SHARED(func_003C20C0, func_003C20C0);
SHARED(func_003C21A0, func_003C21A0);
SHARED(func_003C2760, func_003C2760);
SHARED(func_003C2C98, func_003C2C98);
SHARED(func_003C3020, func_003C3020);
SHARED(func_003C3A48, func_003C3A48);
