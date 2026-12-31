// Level image 00, .text piece game/memcard at 0x005d7318 (0x3750 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(memcard_RestoreGame, memcard_RestoreGame);
SAME_AS_BOOT(memcard_ResetGame, memcard_ResetGame);
SAME_AS_BOOT(memcard_Update, memcard_Update);
SAME_AS_BOOT(memcard_MakeWholeSave, memcard_MakeWholeSave);
SAME_AS_BOOT(func_005D9D40, func_00438C80);
SAME_AS_BOOT(memcard_GetDataSize, memcard_GetDataSize);
SAME_AS_BOOT(_memcard_Checksum, _memcard_Checksum);
SAME_AS_BOOT(memcard_Checksum, memcard_Checksum);
SAME_AS_BOOT(memcard_TestChecksum, memcard_TestChecksum);
SAME_AS_BOOT(memcard_PrepData, memcard_PrepData);
SAME_AS_BOOT(memcard_RestoreInfo, memcard_RestoreInfo);
SAME_AS_BOOT(memcard_RestoreData, memcard_RestoreData);
SAME_AS_BOOT(memcard_LoadNet, memcard_LoadNet);
SAME_AS_BOOT(memcard_SaveNet, memcard_SaveNet);
SAME_AS_BOOT(memcard_LoadPatch, memcard_LoadPatch);
SAME_AS_BOOT(memcard_PatchLoaded, memcard_PatchLoaded);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/memcard", memcard_SavePatch__FPUcUi);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/memcard", memcard_PatchSaved__FPUc);
SAME_AS_BOOT(memcard_Save, memcard_Save);
SAME_AS_BOOT(memcard_cleanupbeforesession, InitForCheats);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/memcard", func_005DA7C8);
SAME_AS_BOOT(DNAS_ExtractPatch, DNAS_ExtractPatch);
