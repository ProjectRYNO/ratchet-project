// Level image 11, .text piece game/guber/Guber at 0x00611388 (0xc60 bytes).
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
SHARED(func_00611478, CreateObject__5Guberiii);
SAME_AS_BOOT(ReserveObject, ReserveObject);
SAME_AS_BOOT(CreateReservedObject, CreateReservedObject);
SHARED(DeleteObject__5GuberP5Guber, DeleteObject__5GuberP5Guber);
SHARED(UpdateAll__5Guber, UpdateAll__5Guber);
SHARED(CreateMastersForDefaultObjects__5Guber, CreateMastersForDefaultObjects__5Guber);
SAME_AS_BOOT(GetUID, GetUID);
SAME_AS_BOOT(GetObject___dupe3, GetObject___dupe3);
SAME_AS_BOOT(SetMobyObjectPtrToMe, SetMobyObjectPtrToMe);
SAME_AS_BOOT(NewUniqueId, NewUniqueId);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/guber/Guber", func_006119E8);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/guber/Guber", func_006119F0);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/guber/Guber", func_00611B08);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/guber/Guber", func_00611C20);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/guber/Guber", func_00611D38);
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/guber/Guber", func_00611E50);
SAME_AS_BOOT(func_00611F68, InitForCheats);
SAME_AS_BOOT(func_00611F70, InitForCheats);
SAME_AS_BOOT(func_00611F78, GetCurrentFrameRate);
SAME_AS_BOOT(GetTeam, GetTeam);
SAME_AS_BOOT(func_00611F88, InitForCheats);
SAME_AS_BOOT(func_00611F90, InitForCheats);
SAME_AS_BOOT(func_00611F98, GetCurrentFrameRate);
SHARED(Initialize__6Master, Initialize__6Master);
