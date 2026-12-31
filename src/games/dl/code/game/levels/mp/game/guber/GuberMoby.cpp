// Level image mp, .text piece game/guber/GuberMoby at 0x0061c2b0 (0x2a88 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(CreateSpawned, CreateSpawned);
SAME_AS_BOOT(SpawnInit, SpawnInit);
SHARED(DestroyNetMoby__9GuberMobyP12MobyInstance, DestroyNetMoby__9GuberMobyP12MobyInstance);
SAME_AS_BOOT(InitInstance___dupe4, InitInstance___dupe4);
SAME_AS_BOOT(GetMasterHandler, GetMasterHandler);
SHARED(Initialize__9GuberMoby, Initialize__9GuberMoby);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", IsMaster__9GuberMobyP12MobyInstance);
SAME_AS_BOOT(Update___dupe108, Update___dupe108);
SAME_AS_BOOT(GetBestMaster, GetBestMaster);
SAME_AS_BOOT(HandleEvent___dupe3, HandleEvent___dupe3);
SHARED(PlayerDropped__9GuberMobyii, PlayerDropped__9GuberMobyii);
SAME_AS_BOOT(HandleClassEvent, HandleClassEvent);
SAME_AS_BOOT(isNewMessage, isNewMessage);
SAME_AS_BOOT(OnBecomeMasterEvent, OnBecomeMasterEvent);
SAME_AS_BOOT(OnNoMasterEvent, OnNoMasterEvent);
SAME_AS_BOOT(OnTransferMasterEvent, OnTransferMasterEvent);
SAME_AS_BOOT(MakeNewMasterEvent, MakeNewMasterEvent);
SAME_AS_BOOT(MakeNewTransferMasterEvent, MakeNewTransferMasterEvent);
SAME_AS_BOOT(MakeNewNoMasterEvent, MakeNewNoMasterEvent);
SHARED(CreateEvent__9GuberMobyP12MobyInstanceiii, CreateEvent__9GuberMobyP12MobyInstanceiii);
SAME_AS_BOOT(func_0061D518, func_0044D930);
SHARED(FindEvent__9GuberMobyP12MobyInstanceib, FindEvent__9GuberMobyP12MobyInstanceib);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", IsMaster__5Guber);
SAME_AS_BOOT(GetMoby___dupe3, GetMoby___dupe3);
SAME_AS_BOOT(FriendlyToTeam___dupe3, FriendlyToTeam___dupe3);
SAME_AS_BOOT(GetTeam__9GuberMoby, GetTeam___dupe4);
SAME_AS_BOOT(Update__10TeamMaster, InitForCheats);
SAME_AS_BOOT(InitInstance__10TeamMaster, InitForCheats);
SHARED(InitInstance__15GuberMobyMaster, InitInstance__15GuberMobyMaster);
SHARED(Update__15GuberMobyMaster, Update__15GuberMobyMaster);
SHARED(GB_InitShots__Fv, GB_InitShots__Fv);
SHARED(GB_RegisterShotType__FiPFP5tShotG4vec4P12MobyInstance_v, GB_RegisterShotType__FiPFP5tShotG4vec4P12MobyInstance_v);
SHARED(GB_GetNewShot__Fv, GB_GetNewShot__Fv);
SHARED(GB_FreeShot__FP5tShot, GB_FreeShot__FP5tShot);
SHARED(GB_ShotTriggered__FP4HeroicP12MobyInstanceP4vec4b, GB_ShotTriggered__FP4HeroicP12MobyInstanceP4vec4b);
SHARED(GB_CreateNewShot__FUiUiibcUiiP4vec4T3, GB_CreateNewShot__FUiUiibcUiiP4vec4T3);
SHARED(func_0061DD28, func_0061DD28);
SHARED(GB_SpawnShotMoby__FR4vec4P5tShotP12MobyInstance, GB_SpawnShotMoby__FR4vec4P5tShotP12MobyInstance);
SHARED(GB_UpdateShots__Fv, GB_UpdateShots__Fv);
SHARED(SetBits__FPUciRiUc, SetBits__FPUciRiUc);
SHARED(GetBits__FPUcRiUc, GetBits__FPUcRiUc);
SHARED(GetCompressedPadDataBlock__9PadStreamPUc, GetCompressedPadDataBlock__9PadStreamPUc);
SHARED(func_0061E1E0, func_0061E1E0);
SHARED(UpdatePadInputStream__9PadStreamP3PADPUciP9PadStream, UpdatePadInputStream__9PadStreamP3PADPUciP9PadStream);
SHARED(DecompressPadDataBlock__9PadStreamUcPUc, DecompressPadDataBlock__9PadStreamUcPUc);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_InitGameController__FiP27LocalPlayerYourBaseGameDataP11CTFGameDataP18DeathMatchGameData);
SAME_AS_BOOT(func_0061ED30, func_00459750);
