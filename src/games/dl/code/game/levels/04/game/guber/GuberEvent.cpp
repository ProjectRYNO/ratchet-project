// Level image 04, .text piece game/guber/GuberEvent at 0x006594d0 (0x3498 bytes).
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
SAME_AS_BOOT(func_00659598, func_00438C80);
SAME_AS_BOOT(FindEvent, FindEvent);
SAME_AS_BOOT(EventExists__10GuberEventP5Guberi, EventExists);
SAME_AS_BOOT(func_00659610, func_00438C80);
SHARED(func_00659618, Update__10GuberEvent);
SHARED(func_006596E8, PostUpdate__10GuberEvent);
SHARED(func_006597E0, NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
SHARED(func_00659858, DispatchEvent__10GuberEventP10GuberEvent);
SAME_AS_BOOT(AllocEvent, AllocEvent);
SHARED(FreeEvent__10GuberEventP10GuberEvent, FreeEvent__10GuberEventP10GuberEvent);
SHARED(reset__10GuberEvent, reset__10GuberEvent);
SAME_AS_BOOT(write___dupe2, write___dupe2);
SAME_AS_BOOT(read___dupe2, read___dupe2);
SAME_AS_BOOT(setEventTimes, setEventTimes);
SHARED(func_00659A70, getEventSize__10GuberEvent);
SHARED(func_00659A88, ReNewMe__10RemoteHero);
SHARED(func_00659AF8, GetPlayerInput__10RemoteHero);
SHARED(func_0065A200, UpdateRemotePad__10RemoteHero);
SHARED(func_0065A250, UpdateBehaviorCameraPosRot__10RemoteHero);
SHARED(func_0065A570, DoBehavior__10RemoteHero);
SHARED(func_0065A650, Remote_CanUseQuickselect__FP10RemoteHero);
SHARED(func_0065A718, Remote_WantsToUseQuickselect__FP10RemoteHero);
SHARED(func_0065A7A0, SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
SHARED(func_0065A828, Update__10RemoteHero);
SHARED(func_0065B448, UpdateSynchronization__10RemoteHero);
SHARED(func_0065BBC8, UpdateGadgetsOwned__10RemoteHero);
SHARED(func_0065BD38, UpdateGadgetEvents__10RemoteHeroi);
SHARED(func_0065BD70, ZeroMovement__10RemoteHero);
SHARED(func_0065BDA0, AllowRemoteLedgeGrab__10RemoteHero);
SHARED(func_0065BDE0, AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_0065BE18, SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_0065BF50, func_00_006EE920);
SHARED(func_0065C858, GB_RemoteHeroDeletionCallback__FP10tNW_Player);
SHARED(func_0065C948, func_00_006EF318);
