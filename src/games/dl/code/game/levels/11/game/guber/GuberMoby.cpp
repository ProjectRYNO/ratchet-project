// Level image 11, .text piece game/guber/GuberMoby at 0x0065e8c8 (0x24a0 bytes).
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
SAME_AS_BOOT(func_0065EC80, func_00438C80);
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
SHARED(func_0065FA40, CreateEvent__9GuberMobyP12MobyInstanceiii);
SAME_AS_BOOT(func_0065FAA0, func_0044D930);
SHARED(func_0065FAA8, FindEvent__9GuberMobyP12MobyInstanceib);
SAME_AS_BOOT(GetMoby___dupe3, GetMoby___dupe3);
SAME_AS_BOOT(FriendlyToTeam___dupe3, FriendlyToTeam___dupe3);
SAME_AS_BOOT(func_0065FB28, GetTeam___dupe4);
SAME_AS_BOOT(func_0065FB30, InitForCheats);
SAME_AS_BOOT(func_0065FB38, InitForCheats);
SHARED(func_0065FB40, InitInstance__15GuberMobyMaster);
SHARED(func_0065FBA0, Update__15GuberMobyMaster);
SHARED(func_0065FC48, GB_InitShots__Fv);
SHARED(func_0065FCD8, GB_RegisterShotType__FiPFP5tShotG4vec4P12MobyInstance_v);
SHARED(func_0065FCF0, GB_GetNewShot__Fv);
SHARED(func_0065FD50, GB_FreeShot__FP5tShot);
SHARED(func_0065FDD8, GB_ShotTriggered__FP4HeroicP12MobyInstanceP4vec4b);
SHARED(func_0065FED0, GB_CreateNewShot__FUiUiibcUiiP4vec4T3);
SHARED(func_00660278, func_0061DD28);
SHARED(func_00660288, GB_SpawnShotMoby__FR4vec4P5tShotP12MobyInstance);
SHARED(func_006602D0, GB_UpdateShots__Fv);
SHARED(func_00660448, SetBits__FPUciRiUc);
SHARED(func_00660578, GetBits__FPUcRiUc);
SHARED(func_00660680, GetCompressedPadDataBlock__9PadStreamPUc);
SHARED(func_00660730, func_0061E1E0);
SHARED(UpdatePadInputStream__9PadStreamP3PADPUciP9PadStream, UpdatePadInputStream__9PadStreamP3PADPUciP9PadStream);
SHARED(func_00660A58, DecompressPadDataBlock__9PadStreamUcPUc);
SHARED(func_00660D58, func_00_006F78F0);
