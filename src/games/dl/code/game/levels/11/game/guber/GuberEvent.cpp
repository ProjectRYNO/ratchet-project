// Level image 11, .text piece game/guber/GuberEvent at 0x00653f88 (0x3498 bytes).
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
SAME_AS_BOOT(func_00654050, func_00438C80);
SAME_AS_BOOT(FindEvent, FindEvent);
SAME_AS_BOOT(EventExists__10GuberEventP5Guberi, EventExists);
SAME_AS_BOOT(func_006540C8, func_00438C80);
SHARED(func_006540D0, Update__10GuberEvent);
SHARED(func_006541A0, PostUpdate__10GuberEvent);
SHARED(func_00654298, NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
SHARED(func_00654310, DispatchEvent__10GuberEventP10GuberEvent);
SAME_AS_BOOT(AllocEvent, AllocEvent);
SHARED(FreeEvent__10GuberEventP10GuberEvent, FreeEvent__10GuberEventP10GuberEvent);
SHARED(reset__10GuberEvent, reset__10GuberEvent);
SAME_AS_BOOT(write___dupe2, write___dupe2);
SAME_AS_BOOT(read___dupe2, read___dupe2);
SAME_AS_BOOT(setEventTimes, setEventTimes);
SHARED(func_00654528, getEventSize__10GuberEvent);
SHARED(func_00654540, ReNewMe__10RemoteHero);
SHARED(func_006545B0, GetPlayerInput__10RemoteHero);
SHARED(func_00654CB8, UpdateRemotePad__10RemoteHero);
SHARED(func_00654D08, UpdateBehaviorCameraPosRot__10RemoteHero);
SHARED(func_00655028, DoBehavior__10RemoteHero);
SHARED(func_00655108, Remote_CanUseQuickselect__FP10RemoteHero);
SHARED(func_006551D0, Remote_WantsToUseQuickselect__FP10RemoteHero);
SHARED(func_00655258, SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
SHARED(func_006552E0, Update__10RemoteHero);
SHARED(func_00655F00, UpdateSynchronization__10RemoteHero);
SHARED(func_00656680, UpdateGadgetsOwned__10RemoteHero);
SHARED(func_006567F0, UpdateGadgetEvents__10RemoteHeroi);
SHARED(func_00656828, ZeroMovement__10RemoteHero);
SHARED(func_00656858, AllowRemoteLedgeGrab__10RemoteHero);
SHARED(func_00656898, AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_006568D0, SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_00656A08, func_00_006EE920);
SHARED(func_00657310, GB_RemoteHeroDeletionCallback__FP10tNW_Player);
SHARED(func_00657400, func_00_006EF318);
