// Level image mp, .text piece game/guber/GuberEvent at 0x00611338 (0x3910 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(CreateEvent, CreateEvent);
SAME_AS_BOOT(CreateMasterEvent__10GuberEventP5Guberii, func_00438C80);
SAME_AS_BOOT(FindEvent, FindEvent);
SAME_AS_BOOT(func_00611458, EventExists);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", CancelEvent__10GuberEventP10GuberEvent);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", Update__10GuberEvent);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", PostUpdate__10GuberEvent);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", DispatchEvent__10GuberEventP10GuberEvent);
SAME_AS_BOOT(AllocEvent, AllocEvent);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", FreeEvent__10GuberEventP10GuberEvent);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", reset__10GuberEvent);
SAME_AS_BOOT(write___dupe2, write___dupe2);
SAME_AS_BOOT(read___dupe2, read___dupe2);
SAME_AS_BOOT(setEventTimes, setEventTimes);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", getEventSize__10GuberEvent);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", ReNewMe__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", GetPlayerInput__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", UpdateRemotePad__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", UpdateBehaviorCameraPosRot__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", DoBehavior__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", Remote_CanUseQuickselect__FP10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", Remote_WantsToUseQuickselect__FP10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", Update__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", UpdateSynchronization__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", UpdateGadgetsOwned__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", UpdateGadgetEvents__10RemoteHeroi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", ZeroMovement__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", AllowRemoteLedgeGrab__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", GB_MaintainMyGadgetQueue__FP10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", GB_UpdateNet__FP10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", GB_RemoteHeroCreationCallback__FP10tNW_Player);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", GB_RemoteHeroDeletionCallback__FP10tNW_Player);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", func_00614C28);
SAME_AS_BOOT(IsMyLookCamDisabled__10RemoteHero, GetCurrentFrameRate);
