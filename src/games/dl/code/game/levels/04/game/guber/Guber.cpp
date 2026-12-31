// Level image 04, .text piece game/guber/Guber at 0x006168d0 (0xc60 bytes).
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
SHARED(func_006169C0, CreateObject__5Guberiii);
SAME_AS_BOOT(ReserveObject, ReserveObject);
SAME_AS_BOOT(CreateReservedObject, CreateReservedObject);
SHARED(DeleteObject__5GuberP5Guber, DeleteObject__5GuberP5Guber);
SHARED(UpdateAll__5Guber, UpdateAll__5Guber);
SHARED(CreateMastersForDefaultObjects__5Guber, CreateMastersForDefaultObjects__5Guber);
SAME_AS_BOOT(GetUID, GetUID);
SAME_AS_BOOT(GetObject___dupe3, GetObject___dupe3);
SAME_AS_BOOT(SetMobyObjectPtrToMe, SetMobyObjectPtrToMe);
SAME_AS_BOOT(NewUniqueId, NewUniqueId);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/guber/Guber", func_00616F30);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/guber/Guber", func_00616F38);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/guber/Guber", func_00617050);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/guber/Guber", func_00617168);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/guber/Guber", func_00617280);
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/guber/Guber", func_00617398);
SAME_AS_BOOT(func_006174B0, InitForCheats);
SAME_AS_BOOT(func_006174B8, InitForCheats);
SAME_AS_BOOT(func_006174C0, GetCurrentFrameRate);
SAME_AS_BOOT(GetTeam, GetTeam);
SAME_AS_BOOT(func_006174D0, InitForCheats);
SAME_AS_BOOT(func_006174D8, InitForCheats);
SAME_AS_BOOT(func_006174E0, GetCurrentFrameRate);
SHARED(Initialize__6Master, Initialize__6Master);
