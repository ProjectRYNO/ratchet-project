// Level image 08, .text piece game/guber/GuberEvent at 0x0065c5a8 (0x3498 bytes).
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
SAME_AS_BOOT(func_0065C670, func_00438C80);
SAME_AS_BOOT(FindEvent, FindEvent);
SAME_AS_BOOT(EventExists__10GuberEventP5Guberi, EventExists);
SAME_AS_BOOT(func_0065C6E8, func_00438C80);
SHARED(func_0065C6F0, Update__10GuberEvent);
SHARED(func_0065C7C0, PostUpdate__10GuberEvent);
SHARED(func_0065C8B8, NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
SHARED(func_0065C930, DispatchEvent__10GuberEventP10GuberEvent);
SAME_AS_BOOT(AllocEvent, AllocEvent);
SHARED(FreeEvent__10GuberEventP10GuberEvent, FreeEvent__10GuberEventP10GuberEvent);
SHARED(reset__10GuberEvent, reset__10GuberEvent);
SAME_AS_BOOT(write___dupe2, write___dupe2);
SAME_AS_BOOT(read___dupe2, read___dupe2);
SAME_AS_BOOT(setEventTimes, setEventTimes);
SHARED(func_0065CB48, getEventSize__10GuberEvent);
SHARED(func_0065CB60, ReNewMe__10RemoteHero);
SHARED(func_0065CBD0, GetPlayerInput__10RemoteHero);
SHARED(func_0065D2D8, UpdateRemotePad__10RemoteHero);
SHARED(func_0065D328, UpdateBehaviorCameraPosRot__10RemoteHero);
SHARED(func_0065D648, DoBehavior__10RemoteHero);
SHARED(func_0065D728, Remote_CanUseQuickselect__FP10RemoteHero);
SHARED(func_0065D7F0, Remote_WantsToUseQuickselect__FP10RemoteHero);
SHARED(func_0065D878, SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
SHARED(func_0065D900, Update__10RemoteHero);
SHARED(func_0065E520, UpdateSynchronization__10RemoteHero);
SHARED(func_0065ECA0, UpdateGadgetsOwned__10RemoteHero);
SHARED(func_0065EE10, UpdateGadgetEvents__10RemoteHeroi);
SHARED(func_0065EE48, ZeroMovement__10RemoteHero);
SHARED(func_0065EE78, AllowRemoteLedgeGrab__10RemoteHero);
SHARED(func_0065EEB8, AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_0065EEF0, SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_0065F028, func_00_006EE920);
SHARED(func_0065F930, GB_RemoteHeroDeletionCallback__FP10tNW_Player);
SHARED(func_0065FA20, func_00_006EF318);
