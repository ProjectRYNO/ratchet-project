// Level image 01, .text piece game/guber/Guber at 0x00666a50 (0xc60 bytes).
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
SHARED(func_00666B40, CreateObject__5Guberiii);
SAME_AS_BOOT(ReserveObject, ReserveObject);
SAME_AS_BOOT(CreateReservedObject, CreateReservedObject);
SHARED(DeleteObject__5GuberP5Guber, DeleteObject__5GuberP5Guber);
SHARED(UpdateAll__5Guber, UpdateAll__5Guber);
SHARED(CreateMastersForDefaultObjects__5Guber, CreateMastersForDefaultObjects__5Guber);
SAME_AS_BOOT(GetUID, GetUID);
SAME_AS_BOOT(GetObject___dupe3, GetObject___dupe3);
SAME_AS_BOOT(SetMobyObjectPtrToMe, SetMobyObjectPtrToMe);
SAME_AS_BOOT(NewUniqueId, NewUniqueId);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/Guber", func_006670B0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/Guber", func_006670B8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/Guber", func_006671D0);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/Guber", func_006672E8);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/Guber", func_00667400);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/Guber", func_00667518);
SAME_AS_BOOT(func_00667630, InitForCheats);
SAME_AS_BOOT(func_00667638, InitForCheats);
SAME_AS_BOOT(func_00667640, GetCurrentFrameRate);
SAME_AS_BOOT(GetTeam, GetTeam);
SAME_AS_BOOT(func_00667650, InitForCheats);
SAME_AS_BOOT(func_00667658, InitForCheats);
SAME_AS_BOOT(func_00667660, GetCurrentFrameRate);
SHARED(Initialize__6Master, Initialize__6Master);
