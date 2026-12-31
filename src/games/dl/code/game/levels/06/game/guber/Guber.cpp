// Level image 06, .text piece game/guber/Guber at 0x0060f0d0 (0xc60 bytes).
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
SHARED(func_0060F1C0, CreateObject__5Guberiii);
SAME_AS_BOOT(ReserveObject, ReserveObject);
SAME_AS_BOOT(CreateReservedObject, CreateReservedObject);
SHARED(DeleteObject__5GuberP5Guber, DeleteObject__5GuberP5Guber);
SHARED(UpdateAll__5Guber, UpdateAll__5Guber);
SHARED(CreateMastersForDefaultObjects__5Guber, CreateMastersForDefaultObjects__5Guber);
SAME_AS_BOOT(GetUID, GetUID);
SAME_AS_BOOT(GetObject___dupe3, GetObject___dupe3);
SAME_AS_BOOT(SetMobyObjectPtrToMe, SetMobyObjectPtrToMe);
SAME_AS_BOOT(NewUniqueId, NewUniqueId);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/guber/Guber", func_0060F730);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/guber/Guber", func_0060F738);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/guber/Guber", func_0060F850);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/guber/Guber", func_0060F968);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/guber/Guber", func_0060FA80);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/guber/Guber", func_0060FB98);
SAME_AS_BOOT(func_0060FCB0, InitForCheats);
SAME_AS_BOOT(func_0060FCB8, InitForCheats);
SAME_AS_BOOT(func_0060FCC0, GetCurrentFrameRate);
SAME_AS_BOOT(GetTeam, GetTeam);
SAME_AS_BOOT(func_0060FCD0, InitForCheats);
SAME_AS_BOOT(func_0060FCD8, InitForCheats);
SAME_AS_BOOT(func_0060FCE0, GetCurrentFrameRate);
SHARED(Initialize__6Master, Initialize__6Master);
