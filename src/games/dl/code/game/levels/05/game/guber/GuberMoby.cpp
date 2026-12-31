// Level image 05, .text piece game/guber/GuberMoby at 0x0068a5e0 (0x24a0 bytes).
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
SAME_AS_BOOT(func_0068A998, func_00438C80);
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
SHARED(func_0068B758, CreateEvent__9GuberMobyP12MobyInstanceiii);
SAME_AS_BOOT(func_0068B7B8, func_0044D930);
SHARED(func_0068B7C0, FindEvent__9GuberMobyP12MobyInstanceib);
SAME_AS_BOOT(GetMoby___dupe3, GetMoby___dupe3);
SAME_AS_BOOT(FriendlyToTeam___dupe3, FriendlyToTeam___dupe3);
SAME_AS_BOOT(func_0068B840, GetTeam___dupe4);
SAME_AS_BOOT(func_0068B848, InitForCheats);
SAME_AS_BOOT(func_0068B850, InitForCheats);
SHARED(func_0068B858, InitInstance__15GuberMobyMaster);
SHARED(func_0068B8B8, Update__15GuberMobyMaster);
SHARED(func_0068B960, GB_InitShots__Fv);
SHARED(func_0068B9F0, GB_RegisterShotType__FiPFP5tShotG4vec4P12MobyInstance_v);
SHARED(func_0068BA08, GB_GetNewShot__Fv);
SHARED(func_0068BA68, GB_FreeShot__FP5tShot);
SHARED(func_0068BAF0, GB_ShotTriggered__FP4HeroicP12MobyInstanceP4vec4b);
SHARED(func_0068BBE8, GB_CreateNewShot__FUiUiibcUiiP4vec4T3);
SHARED(func_0068BF90, func_0061DD28);
SHARED(func_0068BFA0, GB_SpawnShotMoby__FR4vec4P5tShotP12MobyInstance);
SHARED(func_0068BFE8, GB_UpdateShots__Fv);
SHARED(func_0068C160, SetBits__FPUciRiUc);
SHARED(func_0068C290, GetBits__FPUcRiUc);
SHARED(func_0068C398, GetCompressedPadDataBlock__9PadStreamPUc);
SHARED(func_0068C448, func_0061E1E0);
SHARED(UpdatePadInputStream__9PadStreamP3PADPUciP9PadStream, UpdatePadInputStream__9PadStreamP3PADPUciP9PadStream);
SHARED(func_0068C770, DecompressPadDataBlock__9PadStreamUcPUc);
SHARED(func_0068CA70, func_00_006F78F0);
