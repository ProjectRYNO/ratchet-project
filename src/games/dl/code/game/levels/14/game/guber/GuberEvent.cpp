// Level image 14, .text piece game/guber/GuberEvent at 0x006671a0 (0x3498 bytes).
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
SAME_AS_BOOT(func_00667268, func_00438C80);
SAME_AS_BOOT(FindEvent, FindEvent);
SAME_AS_BOOT(EventExists__10GuberEventP5Guberi, EventExists);
SAME_AS_BOOT(func_006672E0, func_00438C80);
SHARED(func_006672E8, Update__10GuberEvent);
SHARED(func_006673B8, PostUpdate__10GuberEvent);
SHARED(func_006674B0, NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
SHARED(func_00667528, DispatchEvent__10GuberEventP10GuberEvent);
SAME_AS_BOOT(AllocEvent, AllocEvent);
SHARED(FreeEvent__10GuberEventP10GuberEvent, FreeEvent__10GuberEventP10GuberEvent);
SHARED(reset__10GuberEvent, reset__10GuberEvent);
SAME_AS_BOOT(write___dupe2, write___dupe2);
SAME_AS_BOOT(read___dupe2, read___dupe2);
SAME_AS_BOOT(setEventTimes, setEventTimes);
SHARED(func_00667740, getEventSize__10GuberEvent);
SHARED(func_00667758, ReNewMe__10RemoteHero);
SHARED(func_006677C8, GetPlayerInput__10RemoteHero);
SHARED(func_00667ED0, UpdateRemotePad__10RemoteHero);
SHARED(func_00667F20, UpdateBehaviorCameraPosRot__10RemoteHero);
SHARED(func_00668240, DoBehavior__10RemoteHero);
SHARED(func_00668320, Remote_CanUseQuickselect__FP10RemoteHero);
SHARED(func_006683E8, Remote_WantsToUseQuickselect__FP10RemoteHero);
SHARED(func_00668470, SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
SHARED(func_006684F8, Update__10RemoteHero);
SHARED(func_00669118, UpdateSynchronization__10RemoteHero);
SHARED(func_00669898, UpdateGadgetsOwned__10RemoteHero);
SHARED(func_00669A08, UpdateGadgetEvents__10RemoteHeroi);
SHARED(func_00669A40, ZeroMovement__10RemoteHero);
SHARED(func_00669A70, AllowRemoteLedgeGrab__10RemoteHero);
SHARED(func_00669AB0, AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_00669AE8, SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_00669C20, func_00_006EE920);
SHARED(func_0066A528, GB_RemoteHeroDeletionCallback__FP10tNW_Player);
SHARED(func_0066A618, func_00_006EF318);
