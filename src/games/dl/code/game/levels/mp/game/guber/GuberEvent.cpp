// Level image mp, .text piece game/guber/GuberEvent at 0x00611338 (0x3910 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(CreateEvent, CreateEvent);
SAME_AS_BOOT(func_00611400, func_00438C80);
SAME_AS_BOOT(FindEvent, FindEvent);
SAME_AS_BOOT(EventExists__10GuberEventP5Guberi, EventExists);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", CancelEvent__10GuberEventP10GuberEvent);
SHARED(Update__10GuberEvent, Update__10GuberEvent);
SHARED(PostUpdate__10GuberEvent, PostUpdate__10GuberEvent);
SHARED(NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv, NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
SHARED(DispatchEvent__10GuberEventP10GuberEvent, DispatchEvent__10GuberEventP10GuberEvent);
SAME_AS_BOOT(AllocEvent, AllocEvent);
SHARED(FreeEvent__10GuberEventP10GuberEvent, FreeEvent__10GuberEventP10GuberEvent);
SHARED(reset__10GuberEvent, reset__10GuberEvent);
SAME_AS_BOOT(write___dupe2, write___dupe2);
SAME_AS_BOOT(read___dupe2, read___dupe2);
SAME_AS_BOOT(setEventTimes, setEventTimes);
SHARED(getEventSize__10GuberEvent, getEventSize__10GuberEvent);
SHARED(ReNewMe__10RemoteHero, ReNewMe__10RemoteHero);
SHARED(GetPlayerInput__10RemoteHero, GetPlayerInput__10RemoteHero);
SHARED(UpdateRemotePad__10RemoteHero, UpdateRemotePad__10RemoteHero);
SHARED(UpdateBehaviorCameraPosRot__10RemoteHero, UpdateBehaviorCameraPosRot__10RemoteHero);
SHARED(DoBehavior__10RemoteHero, DoBehavior__10RemoteHero);
SHARED(Remote_CanUseQuickselect__FP10RemoteHero, Remote_CanUseQuickselect__FP10RemoteHero);
SHARED(Remote_WantsToUseQuickselect__FP10RemoteHero, Remote_WantsToUseQuickselect__FP10RemoteHero);
SHARED(SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero, SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
SHARED(Update__10RemoteHero, Update__10RemoteHero);
SHARED(UpdateSynchronization__10RemoteHero, UpdateSynchronization__10RemoteHero);
SHARED(UpdateGadgetsOwned__10RemoteHero, UpdateGadgetsOwned__10RemoteHero);
SHARED(UpdateGadgetEvents__10RemoteHeroi, UpdateGadgetEvents__10RemoteHeroi);
SHARED(ZeroMovement__10RemoteHero, ZeroMovement__10RemoteHero);
SHARED(AllowRemoteLedgeGrab__10RemoteHero, AllowRemoteLedgeGrab__10RemoteHero);
SHARED(AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM, AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
SHARED(SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM, SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", GB_MaintainMyGadgetQueue__FP10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", GB_UpdateNet__FP10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", GB_RemoteHeroCreationCallback__FP10tNW_Player);
SHARED(GB_RemoteHeroDeletionCallback__FP10tNW_Player, GB_RemoteHeroDeletionCallback__FP10tNW_Player);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", func_00614C28);
SAME_AS_BOOT(IsMyLookCamDisabled__10RemoteHero, GetCurrentFrameRate);
