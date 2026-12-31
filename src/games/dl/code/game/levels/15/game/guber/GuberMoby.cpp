// Level image 15, .text piece game/guber/GuberMoby at 0x00681fb8 (0x24a0 bytes).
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
SAME_AS_BOOT(func_00682370, func_00438C80);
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
SHARED(func_00683130, CreateEvent__9GuberMobyP12MobyInstanceiii);
SAME_AS_BOOT(func_00683190, func_0044D930);
SHARED(func_00683198, FindEvent__9GuberMobyP12MobyInstanceib);
SAME_AS_BOOT(GetMoby___dupe3, GetMoby___dupe3);
SAME_AS_BOOT(FriendlyToTeam___dupe3, FriendlyToTeam___dupe3);
SAME_AS_BOOT(func_00683218, GetTeam___dupe4);
SAME_AS_BOOT(func_00683220, InitForCheats);
SAME_AS_BOOT(func_00683228, InitForCheats);
SHARED(func_00683230, InitInstance__15GuberMobyMaster);
SHARED(func_00683290, Update__15GuberMobyMaster);
SHARED(func_00683338, GB_InitShots__Fv);
SHARED(func_006833C8, GB_RegisterShotType__FiPFP5tShotG4vec4P12MobyInstance_v);
SHARED(func_006833E0, GB_GetNewShot__Fv);
SHARED(func_00683440, GB_FreeShot__FP5tShot);
SHARED(func_006834C8, GB_ShotTriggered__FP4HeroicP12MobyInstanceP4vec4b);
SHARED(func_006835C0, GB_CreateNewShot__FUiUiibcUiiP4vec4T3);
SHARED(func_00683968, func_0061DD28);
SHARED(func_00683978, GB_SpawnShotMoby__FR4vec4P5tShotP12MobyInstance);
SHARED(func_006839C0, GB_UpdateShots__Fv);
SHARED(func_00683B38, SetBits__FPUciRiUc);
SHARED(func_00683C68, GetBits__FPUcRiUc);
SHARED(func_00683D70, GetCompressedPadDataBlock__9PadStreamPUc);
SHARED(func_00683E20, func_0061E1E0);
SHARED(UpdatePadInputStream__9PadStreamP3PADPUciP9PadStream, UpdatePadInputStream__9PadStreamP3PADPUciP9PadStream);
SHARED(func_00684148, DecompressPadDataBlock__9PadStreamUcPUc);
SHARED(func_00684448, func_00_006F78F0);
