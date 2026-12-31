// Level image 07, .text piece game/guber/GuberEvent at 0x00644b00 (0x3498 bytes).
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
SAME_AS_BOOT(func_00644BC8, func_00438C80);
SAME_AS_BOOT(FindEvent, FindEvent);
SAME_AS_BOOT(EventExists__10GuberEventP5Guberi, EventExists);
SAME_AS_BOOT(func_00644C40, func_00438C80);
SHARED(func_00644C48, Update__10GuberEvent);
SHARED(func_00644D18, PostUpdate__10GuberEvent);
SHARED(func_00644E10, NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
SHARED(func_00644E88, DispatchEvent__10GuberEventP10GuberEvent);
SAME_AS_BOOT(AllocEvent, AllocEvent);
SHARED(FreeEvent__10GuberEventP10GuberEvent, FreeEvent__10GuberEventP10GuberEvent);
SHARED(reset__10GuberEvent, reset__10GuberEvent);
SAME_AS_BOOT(write___dupe2, write___dupe2);
SAME_AS_BOOT(read___dupe2, read___dupe2);
SAME_AS_BOOT(setEventTimes, setEventTimes);
SHARED(func_006450A0, getEventSize__10GuberEvent);
SHARED(func_006450B8, ReNewMe__10RemoteHero);
SHARED(func_00645128, GetPlayerInput__10RemoteHero);
SHARED(func_00645830, UpdateRemotePad__10RemoteHero);
SHARED(func_00645880, UpdateBehaviorCameraPosRot__10RemoteHero);
SHARED(func_00645BA0, DoBehavior__10RemoteHero);
SHARED(func_00645C80, Remote_CanUseQuickselect__FP10RemoteHero);
SHARED(func_00645D48, Remote_WantsToUseQuickselect__FP10RemoteHero);
SHARED(func_00645DD0, SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
SHARED(func_00645E58, Update__10RemoteHero);
SHARED(func_00646A78, UpdateSynchronization__10RemoteHero);
SHARED(func_006471F8, UpdateGadgetsOwned__10RemoteHero);
SHARED(func_00647368, UpdateGadgetEvents__10RemoteHeroi);
SHARED(func_006473A0, ZeroMovement__10RemoteHero);
SHARED(func_006473D0, AllowRemoteLedgeGrab__10RemoteHero);
SHARED(func_00647410, AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_00647448, SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_00647580, func_00_006EE920);
SHARED(func_00647E88, GB_RemoteHeroDeletionCallback__FP10tNW_Player);
SHARED(func_00647F78, func_00_006EF318);
