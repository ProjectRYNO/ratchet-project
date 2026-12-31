// Level image 00, .text piece game/guber/GuberEvent at 0x006ebea0 (0x3498 bytes).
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
SAME_AS_BOOT(func_006EBF68, func_00438C80);
SAME_AS_BOOT(FindEvent, FindEvent);
SAME_AS_BOOT(EventExists__10GuberEventP5Guberi, EventExists);
SAME_AS_BOOT(func_006EBFE0, func_00438C80);
SHARED(func_006EBFE8, Update__10GuberEvent);
SHARED(func_006EC0B8, PostUpdate__10GuberEvent);
SHARED(func_006EC1B0, NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
SHARED(func_006EC228, DispatchEvent__10GuberEventP10GuberEvent);
SAME_AS_BOOT(AllocEvent, AllocEvent);
SHARED(FreeEvent__10GuberEventP10GuberEvent, FreeEvent__10GuberEventP10GuberEvent);
SHARED(reset__10GuberEvent, reset__10GuberEvent);
SAME_AS_BOOT(write___dupe2, write___dupe2);
SAME_AS_BOOT(read___dupe2, read___dupe2);
SAME_AS_BOOT(setEventTimes, setEventTimes);
SHARED(func_006EC440, getEventSize__10GuberEvent);
SHARED(func_006EC458, ReNewMe__10RemoteHero);
SHARED(func_006EC4C8, GetPlayerInput__10RemoteHero);
SHARED(func_006ECBD0, UpdateRemotePad__10RemoteHero);
SHARED(func_006ECC20, UpdateBehaviorCameraPosRot__10RemoteHero);
SHARED(func_006ECF40, DoBehavior__10RemoteHero);
SHARED(func_006ED020, Remote_CanUseQuickselect__FP10RemoteHero);
SHARED(func_006ED0E8, Remote_WantsToUseQuickselect__FP10RemoteHero);
SHARED(func_006ED170, SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
SHARED(func_006ED1F8, Update__10RemoteHero);
SHARED(func_006EDE18, UpdateSynchronization__10RemoteHero);
SHARED(func_006EE598, UpdateGadgetsOwned__10RemoteHero);
SHARED(func_006EE708, UpdateGadgetEvents__10RemoteHeroi);
SHARED(func_006EE740, ZeroMovement__10RemoteHero);
SHARED(func_006EE770, AllowRemoteLedgeGrab__10RemoteHero);
SHARED(func_006EE7B0, AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_006EE7E8, SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_006EE920, func_00_006EE920);
SHARED(func_006EF228, GB_RemoteHeroDeletionCallback__FP10tNW_Player);
SHARED(func_006EF318, func_00_006EF318);
