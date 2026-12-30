// Level image 01, .text piece game/guber/GuberEvent at 0x006a96c0 (0x3498 bytes).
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
SAME_AS_BOOT(func_006A9788, func_00438C80);
SAME_AS_BOOT(FindEvent, FindEvent);
SAME_AS_BOOT(EventExists__10GuberEventP5Guberi, EventExists);
SAME_AS_BOOT(func_006A9800, func_00438C80);
SHARED(func_006A9808, Update__10GuberEvent);
SHARED(func_006A98D8, PostUpdate__10GuberEvent);
SHARED(func_006A99D0, NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
SHARED(func_006A9A48, DispatchEvent__10GuberEventP10GuberEvent);
SAME_AS_BOOT(AllocEvent, AllocEvent);
SHARED(FreeEvent__10GuberEventP10GuberEvent, FreeEvent__10GuberEventP10GuberEvent);
SHARED(reset__10GuberEvent, reset__10GuberEvent);
SAME_AS_BOOT(write___dupe2, write___dupe2);
SAME_AS_BOOT(read___dupe2, read___dupe2);
SAME_AS_BOOT(setEventTimes, setEventTimes);
SHARED(func_006A9C60, getEventSize__10GuberEvent);
SHARED(func_006A9C78, ReNewMe__10RemoteHero);
SHARED(func_006A9CE8, GetPlayerInput__10RemoteHero);
SHARED(func_006AA3F0, UpdateRemotePad__10RemoteHero);
SHARED(func_006AA440, UpdateBehaviorCameraPosRot__10RemoteHero);
SHARED(func_006AA760, DoBehavior__10RemoteHero);
SHARED(func_006AA840, Remote_CanUseQuickselect__FP10RemoteHero);
SHARED(func_006AA908, Remote_WantsToUseQuickselect__FP10RemoteHero);
SHARED(func_006AA990, SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
SHARED(func_006AAA18, Update__10RemoteHero);
SHARED(func_006AB638, UpdateSynchronization__10RemoteHero);
SHARED(func_006ABDB8, UpdateGadgetsOwned__10RemoteHero);
SHARED(func_006ABF28, UpdateGadgetEvents__10RemoteHeroi);
SHARED(func_006ABF60, ZeroMovement__10RemoteHero);
SHARED(func_006ABF90, AllowRemoteLedgeGrab__10RemoteHero);
SHARED(func_006ABFD0, AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_006AC008, SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_006AC140, func_00_006EE920);
SHARED(func_006ACA48, GB_RemoteHeroDeletionCallback__FP10tNW_Player);
SHARED(func_006ACB38, func_00_006EF318);
