// Level image 10, .text piece game/guber/GuberEvent at 0x00666ee0 (0x3498 bytes).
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
SAME_AS_BOOT(func_00666FA8, func_00438C80);
SAME_AS_BOOT(FindEvent, FindEvent);
SAME_AS_BOOT(EventExists__10GuberEventP5Guberi, EventExists);
SAME_AS_BOOT(func_00667020, func_00438C80);
SHARED(func_00667028, Update__10GuberEvent);
SHARED(func_006670F8, PostUpdate__10GuberEvent);
SHARED(func_006671F0, NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
SHARED(func_00667268, DispatchEvent__10GuberEventP10GuberEvent);
SAME_AS_BOOT(AllocEvent, AllocEvent);
SHARED(FreeEvent__10GuberEventP10GuberEvent, FreeEvent__10GuberEventP10GuberEvent);
SHARED(reset__10GuberEvent, reset__10GuberEvent);
SAME_AS_BOOT(write___dupe2, write___dupe2);
SAME_AS_BOOT(read___dupe2, read___dupe2);
SAME_AS_BOOT(setEventTimes, setEventTimes);
SHARED(func_00667480, getEventSize__10GuberEvent);
SHARED(func_00667498, ReNewMe__10RemoteHero);
SHARED(func_00667508, GetPlayerInput__10RemoteHero);
SHARED(func_00667C10, UpdateRemotePad__10RemoteHero);
SHARED(func_00667C60, UpdateBehaviorCameraPosRot__10RemoteHero);
SHARED(func_00667F80, DoBehavior__10RemoteHero);
SHARED(func_00668060, Remote_CanUseQuickselect__FP10RemoteHero);
SHARED(func_00668128, Remote_WantsToUseQuickselect__FP10RemoteHero);
SHARED(func_006681B0, SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
SHARED(func_00668238, Update__10RemoteHero);
SHARED(func_00668E58, UpdateSynchronization__10RemoteHero);
SHARED(func_006695D8, UpdateGadgetsOwned__10RemoteHero);
SHARED(func_00669748, UpdateGadgetEvents__10RemoteHeroi);
SHARED(func_00669780, ZeroMovement__10RemoteHero);
SHARED(func_006697B0, AllowRemoteLedgeGrab__10RemoteHero);
SHARED(func_006697F0, AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_00669828, SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_00669960, func_00_006EE920);
SHARED(func_0066A268, GB_RemoteHeroDeletionCallback__FP10tNW_Player);
SHARED(func_0066A358, func_00_006EF318);
