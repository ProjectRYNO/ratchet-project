// Level image mp, .text piece game/guber/GuberMoby at 0x0061c2b0 (0x2a88 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(CreateSpawned, CreateSpawned);
SAME_AS_BOOT(SpawnInit, SpawnInit);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", DestroyNetMoby__9GuberMobyP12MobyInstance);
SAME_AS_BOOT(InitInstance___dupe4, InitInstance___dupe4);
SAME_AS_BOOT(GetMasterHandler, GetMasterHandler);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", Initialize__9GuberMoby);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", IsMaster__9GuberMobyP12MobyInstance);
SAME_AS_BOOT(Update___dupe108, Update___dupe108);
SAME_AS_BOOT(GetBestMaster, GetBestMaster);
SAME_AS_BOOT(HandleEvent___dupe3, HandleEvent___dupe3);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", PlayerDropped__9GuberMobyii);
SAME_AS_BOOT(HandleClassEvent, HandleClassEvent);
SAME_AS_BOOT(isNewMessage, isNewMessage);
SAME_AS_BOOT(OnBecomeMasterEvent, OnBecomeMasterEvent);
SAME_AS_BOOT(OnNoMasterEvent, OnNoMasterEvent);
SAME_AS_BOOT(OnTransferMasterEvent, OnTransferMasterEvent);
SAME_AS_BOOT(MakeNewMasterEvent, MakeNewMasterEvent);
SAME_AS_BOOT(MakeNewTransferMasterEvent, MakeNewTransferMasterEvent);
SAME_AS_BOOT(MakeNewNoMasterEvent, MakeNewNoMasterEvent);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", CreateEvent__9GuberMobyP12MobyInstanceiii);
SAME_AS_BOOT(func_0061D518, func_0044D930);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", FindEvent__9GuberMobyP12MobyInstanceib);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", IsMaster__5Guber);
SAME_AS_BOOT(GetMoby___dupe3, GetMoby___dupe3);
SAME_AS_BOOT(FriendlyToTeam___dupe3, FriendlyToTeam___dupe3);
SAME_AS_BOOT(GetTeam__9GuberMoby, GetMoby___dupe3);
SAME_AS_BOOT(Update__10TeamMaster, InitForCheats);
SAME_AS_BOOT(InitInstance__10TeamMaster, InitForCheats);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", InitInstance__15GuberMobyMaster);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", Update__15GuberMobyMaster);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_InitShots__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_RegisterShotType__FiPFP5tShotG4vec4P12MobyInstance_v);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_GetNewShot__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_FreeShot__FP5tShot);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_ShotTriggered__FP4HeroicP12MobyInstanceP4vec4b);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_CreateNewShot__FUiUiibcUiiP4vec4T3);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", func_0061DD28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_SpawnShotMoby__FR4vec4P5tShotP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_UpdateShots__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", SetBits__FPUciRiUc);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GetBits__FPUcRiUc);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GetCompressedPadDataBlock__9PadStreamPUc);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", func_0061E1E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", UpdatePadInputStream__9PadStreamP3PADPUciP9PadStream);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", DecompressPadDataBlock__9PadStreamUcPUc);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberMoby", GB_InitGameController__FiP27LocalPlayerYourBaseGameDataP11CTFGameDataP18DeathMatchGameData);
SAME_AS_BOOT(func_0061ED30, func_00459750);
