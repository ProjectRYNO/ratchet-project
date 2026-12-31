// Level image 07, .text piece game/guber/Guber at 0x00602158 (0xc60 bytes).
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
SHARED(func_00602248, CreateObject__5Guberiii);
SAME_AS_BOOT(ReserveObject, ReserveObject);
SAME_AS_BOOT(CreateReservedObject, CreateReservedObject);
SHARED(DeleteObject__5GuberP5Guber, DeleteObject__5GuberP5Guber);
SHARED(UpdateAll__5Guber, UpdateAll__5Guber);
SHARED(CreateMastersForDefaultObjects__5Guber, CreateMastersForDefaultObjects__5Guber);
SAME_AS_BOOT(GetUID, GetUID);
SAME_AS_BOOT(GetObject___dupe3, GetObject___dupe3);
SAME_AS_BOOT(SetMobyObjectPtrToMe, SetMobyObjectPtrToMe);
SAME_AS_BOOT(NewUniqueId, NewUniqueId);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/guber/Guber", func_006027B8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/guber/Guber", func_006027C0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/guber/Guber", func_006028D8);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/guber/Guber", func_006029F0);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/guber/Guber", func_00602B08);
INCLUDE_ASM("build/levels/07/asm/nonmatchings/game/guber/Guber", func_00602C20);
SAME_AS_BOOT(func_00602D38, InitForCheats);
SAME_AS_BOOT(func_00602D40, InitForCheats);
SAME_AS_BOOT(func_00602D48, GetCurrentFrameRate);
SAME_AS_BOOT(GetTeam, GetTeam);
SAME_AS_BOOT(func_00602D58, InitForCheats);
SAME_AS_BOOT(func_00602D60, InitForCheats);
SAME_AS_BOOT(func_00602D68, GetCurrentFrameRate);
SHARED(Initialize__6Master, Initialize__6Master);
