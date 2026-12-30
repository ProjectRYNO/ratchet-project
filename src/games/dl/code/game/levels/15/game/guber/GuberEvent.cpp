// Level image 15, .text piece game/guber/GuberEvent at 0x00677830 (0x3498 bytes).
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
SAME_AS_BOOT(func_006778F8, func_00438C80);
SAME_AS_BOOT(FindEvent, FindEvent);
SAME_AS_BOOT(EventExists__10GuberEventP5Guberi, EventExists);
SAME_AS_BOOT(func_00677970, func_00438C80);
SHARED(func_00677978, Update__10GuberEvent);
SHARED(func_00677A48, PostUpdate__10GuberEvent);
SHARED(func_00677B40, NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
SHARED(func_00677BB8, DispatchEvent__10GuberEventP10GuberEvent);
SAME_AS_BOOT(AllocEvent, AllocEvent);
SHARED(FreeEvent__10GuberEventP10GuberEvent, FreeEvent__10GuberEventP10GuberEvent);
SHARED(reset__10GuberEvent, reset__10GuberEvent);
SAME_AS_BOOT(write___dupe2, write___dupe2);
SAME_AS_BOOT(read___dupe2, read___dupe2);
SAME_AS_BOOT(setEventTimes, setEventTimes);
SHARED(func_00677DD0, getEventSize__10GuberEvent);
SHARED(func_00677DE8, ReNewMe__10RemoteHero);
SHARED(func_00677E58, GetPlayerInput__10RemoteHero);
SHARED(func_00678560, UpdateRemotePad__10RemoteHero);
SHARED(func_006785B0, UpdateBehaviorCameraPosRot__10RemoteHero);
SHARED(func_006788D0, DoBehavior__10RemoteHero);
SHARED(func_006789B0, Remote_CanUseQuickselect__FP10RemoteHero);
SHARED(func_00678A78, Remote_WantsToUseQuickselect__FP10RemoteHero);
SHARED(func_00678B00, SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
SHARED(func_00678B88, Update__10RemoteHero);
SHARED(func_006797A8, UpdateSynchronization__10RemoteHero);
SHARED(func_00679F28, UpdateGadgetsOwned__10RemoteHero);
SHARED(func_0067A098, UpdateGadgetEvents__10RemoteHeroi);
SHARED(func_0067A0D0, ZeroMovement__10RemoteHero);
SHARED(func_0067A100, AllowRemoteLedgeGrab__10RemoteHero);
SHARED(func_0067A140, AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_0067A178, SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_0067A2B0, func_00_006EE920);
SHARED(func_0067ABB8, GB_RemoteHeroDeletionCallback__FP10tNW_Player);
SHARED(func_0067ACA8, func_00_006EF318);
