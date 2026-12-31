// Level image 02, .text piece game/guber/GuberEvent at 0x00659640 (0x3498 bytes).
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
SAME_AS_BOOT(func_00659708, func_00438C80);
SAME_AS_BOOT(FindEvent, FindEvent);
SAME_AS_BOOT(EventExists__10GuberEventP5Guberi, EventExists);
SAME_AS_BOOT(func_00659780, func_00438C80);
SHARED(func_00659788, Update__10GuberEvent);
SHARED(func_00659858, PostUpdate__10GuberEvent);
SHARED(func_00659950, NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
SHARED(func_006599C8, DispatchEvent__10GuberEventP10GuberEvent);
SAME_AS_BOOT(AllocEvent, AllocEvent);
SHARED(FreeEvent__10GuberEventP10GuberEvent, FreeEvent__10GuberEventP10GuberEvent);
SHARED(reset__10GuberEvent, reset__10GuberEvent);
SAME_AS_BOOT(write___dupe2, write___dupe2);
SAME_AS_BOOT(read___dupe2, read___dupe2);
SAME_AS_BOOT(setEventTimes, setEventTimes);
SHARED(func_00659BE0, getEventSize__10GuberEvent);
SHARED(func_00659BF8, ReNewMe__10RemoteHero);
SHARED(func_00659C68, GetPlayerInput__10RemoteHero);
SHARED(func_0065A370, UpdateRemotePad__10RemoteHero);
SHARED(func_0065A3C0, UpdateBehaviorCameraPosRot__10RemoteHero);
SHARED(func_0065A6E0, DoBehavior__10RemoteHero);
SHARED(func_0065A7C0, Remote_CanUseQuickselect__FP10RemoteHero);
SHARED(func_0065A888, Remote_WantsToUseQuickselect__FP10RemoteHero);
SHARED(func_0065A910, SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
SHARED(func_0065A998, Update__10RemoteHero);
SHARED(func_0065B5B8, UpdateSynchronization__10RemoteHero);
SHARED(func_0065BD38, UpdateGadgetsOwned__10RemoteHero);
SHARED(func_0065BEA8, UpdateGadgetEvents__10RemoteHeroi);
SHARED(func_0065BEE0, ZeroMovement__10RemoteHero);
SHARED(func_0065BF10, AllowRemoteLedgeGrab__10RemoteHero);
SHARED(func_0065BF50, AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_0065BF88, SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_0065C0C0, func_00_006EE920);
SHARED(func_0065C9C8, GB_RemoteHeroDeletionCallback__FP10tNW_Player);
SHARED(func_0065CAB8, func_00_006EF318);
