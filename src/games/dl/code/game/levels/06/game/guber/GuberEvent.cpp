// Level image 06, .text piece game/guber/GuberEvent at 0x00651cd0 (0x3498 bytes).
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
SAME_AS_BOOT(func_00651D98, func_00438C80);
SAME_AS_BOOT(FindEvent, FindEvent);
SAME_AS_BOOT(EventExists__10GuberEventP5Guberi, EventExists);
SAME_AS_BOOT(func_00651E10, func_00438C80);
SHARED(func_00651E18, Update__10GuberEvent);
SHARED(func_00651EE8, PostUpdate__10GuberEvent);
SHARED(func_00651FE0, NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
SHARED(func_00652058, DispatchEvent__10GuberEventP10GuberEvent);
SAME_AS_BOOT(AllocEvent, AllocEvent);
SHARED(FreeEvent__10GuberEventP10GuberEvent, FreeEvent__10GuberEventP10GuberEvent);
SHARED(reset__10GuberEvent, reset__10GuberEvent);
SAME_AS_BOOT(write___dupe2, write___dupe2);
SAME_AS_BOOT(read___dupe2, read___dupe2);
SAME_AS_BOOT(setEventTimes, setEventTimes);
SHARED(func_00652270, getEventSize__10GuberEvent);
SHARED(func_00652288, ReNewMe__10RemoteHero);
SHARED(func_006522F8, GetPlayerInput__10RemoteHero);
SHARED(func_00652A00, UpdateRemotePad__10RemoteHero);
SHARED(func_00652A50, UpdateBehaviorCameraPosRot__10RemoteHero);
SHARED(func_00652D70, DoBehavior__10RemoteHero);
SHARED(func_00652E50, Remote_CanUseQuickselect__FP10RemoteHero);
SHARED(func_00652F18, Remote_WantsToUseQuickselect__FP10RemoteHero);
SHARED(func_00652FA0, SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
SHARED(func_00653028, Update__10RemoteHero);
SHARED(func_00653C48, UpdateSynchronization__10RemoteHero);
SHARED(func_006543C8, UpdateGadgetsOwned__10RemoteHero);
SHARED(func_00654538, UpdateGadgetEvents__10RemoteHeroi);
SHARED(func_00654570, ZeroMovement__10RemoteHero);
SHARED(func_006545A0, AllowRemoteLedgeGrab__10RemoteHero);
SHARED(func_006545E0, AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_00654618, SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_00654750, func_00_006EE920);
SHARED(func_00655058, GB_RemoteHeroDeletionCallback__FP10tNW_Player);
SHARED(func_00655148, func_00_006EF318);
