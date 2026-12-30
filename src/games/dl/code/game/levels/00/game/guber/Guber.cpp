// Level image 00, .text piece game/guber/Guber at 0x006aa100 (0xaf0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetObject___dupe2, GetObject___dupe2);
SHARED(func_006AA1F0, CreateObject__5Guberiii);
SAME_AS_BOOT(func_006AA300, func_00438C80);
SAME_AS_BOOT(CreateReservedObject, CreateReservedObject);
SHARED(UpdateAll__5Guber, UpdateAll__5Guber);
SHARED(CreateMastersForDefaultObjects__5Guber, CreateMastersForDefaultObjects__5Guber);
SAME_AS_BOOT(GetUID, GetUID);
SAME_AS_BOOT(GetObject___dupe3, GetObject___dupe3);
SAME_AS_BOOT(SetMobyObjectPtrToMe, SetMobyObjectPtrToMe);
SAME_AS_BOOT(NewUniqueId, NewUniqueId);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/Guber", func_006AA5F8);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/Guber", func_006AA710);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/Guber", func_006AA828);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/Guber", func_006AA940);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/Guber", func_006AAA58);
SAME_AS_BOOT(func_006AAB70, InitForCheats);
SAME_AS_BOOT(func_006AAB78, InitForCheats);
SAME_AS_BOOT(func_006AAB80, GetCurrentFrameRate);
SAME_AS_BOOT(GetTeam, GetTeam);
SAME_AS_BOOT(func_006AAB90, InitForCheats);
SAME_AS_BOOT(func_006AAB98, InitForCheats);
SAME_AS_BOOT(func_006AABA0, GetCurrentFrameRate);
SHARED(Initialize__6Master, Initialize__6Master);
