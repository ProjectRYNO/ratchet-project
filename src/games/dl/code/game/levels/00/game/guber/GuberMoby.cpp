// Level image 00, .text piece game/guber/GuberMoby at 0x006f5790 (0x2170 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(SpawnInit, SpawnInit);
SAME_AS_BOOT(func_006F5838, func_0044D930);
SAME_AS_BOOT(InitInstance___dupe4, InitInstance___dupe4);
SAME_AS_BOOT(GetMasterHandler, GetMasterHandler);
SHARED(Initialize__9GuberMoby, Initialize__9GuberMoby);
SAME_AS_BOOT(func_006F59C8, func_00438C80);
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
SAME_AS_BOOT(func_006F6788, func_00540A90);
SAME_AS_BOOT(GetMoby___dupe3, GetMoby___dupe3);
SAME_AS_BOOT(FriendlyToTeam___dupe3, FriendlyToTeam___dupe3);
SAME_AS_BOOT(func_006F67D0, GetTeam___dupe4);
SAME_AS_BOOT(func_006F67D8, InitForCheats);
SAME_AS_BOOT(func_006F67E0, InitForCheats);
SHARED(func_006F67E8, InitInstance__15GuberMobyMaster);
SHARED(func_006F6848, Update__15GuberMobyMaster);
SHARED(func_006F68F0, GB_InitShots__Fv);
SHARED(func_006F6980, GB_GetNewShot__Fv);
SHARED(func_006F69E0, GB_FreeShot__FP5tShot);
SHARED(func_006F6A68, GB_CreateNewShot__FUiUiibcUiiP4vec4T3);
SHARED(func_006F6E10, func_0061DD28);
SHARED(func_006F6E20, GB_SpawnShotMoby__FR4vec4P5tShotP12MobyInstance);
SHARED(func_006F6E68, GB_UpdateShots__Fv);
SHARED(func_006F6FE0, SetBits__FPUciRiUc);
SHARED(func_006F7110, GetBits__FPUcRiUc);
SHARED(func_006F7218, GetCompressedPadDataBlock__9PadStreamPUc);
SHARED(func_006F72C8, func_0061E1E0);
SHARED(UpdatePadInputStream__9PadStreamP3PADPUciP9PadStream, UpdatePadInputStream__9PadStreamP3PADPUciP9PadStream);
SHARED(func_006F75F0, DecompressPadDataBlock__9PadStreamUcPUc);
SHARED(func_006F78F0, func_00_006F78F0);
