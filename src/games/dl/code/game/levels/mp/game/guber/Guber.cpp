// Level image mp, .text piece game/guber/Guber at 0x005ce6e0 (0xc60 bytes).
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
SHARED(CreateObject__5Guberiii, CreateObject__5Guberiii);
SAME_AS_BOOT(ReserveObject, ReserveObject);
SAME_AS_BOOT(CreateReservedObject, CreateReservedObject);
SHARED(DeleteObject__5GuberP5Guber, DeleteObject__5GuberP5Guber);
SHARED(UpdateAll__5Guber, UpdateAll__5Guber);
SHARED(CreateMastersForDefaultObjects__5Guber, CreateMastersForDefaultObjects__5Guber);
SAME_AS_BOOT(GetUID, GetUID);
SAME_AS_BOOT(GetObject___dupe3, GetObject___dupe3);
SAME_AS_BOOT(SetMobyObjectPtrToMe, SetMobyObjectPtrToMe);
SAME_AS_BOOT(NewUniqueId, NewUniqueId);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Guber", GetMpObjectFromMoby__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Guber", INIT_MPOBJECT_MEMORY__H1Z7Vehicle_i_v);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Guber", INIT_MPOBJECT_MEMORY__H1Z4Base_i_v);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Guber", INIT_MPOBJECT_MEMORY__H1Z4Team_i_v);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Guber", INIT_MPOBJECT_MEMORY__H1Z7Powerup_i_v);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Guber", INIT_MPOBJECT_MEMORY__H1Z9GuberMoby_i_v);
SAME_AS_BOOT(HandleEvent__5GuberP10GuberEvent, InitForCheats);
SAME_AS_BOOT(NotifyChildSpawned__5GuberP5Guber, InitForCheats);
SAME_AS_BOOT(FriendlyToTeam__5Guberi, GetCurrentFrameRate);
SAME_AS_BOOT(GetTeam, GetTeam);
SAME_AS_BOOT(InitInstance__7Vehicle, InitForCheats);
SAME_AS_BOOT(Update__7Vehicle, InitForCheats);
SAME_AS_BOOT(GetMoby__7Vehicle, GetCurrentFrameRate);
SHARED(Initialize__6Master, Initialize__6Master);
