// Level image 05, .text piece game/guber/GuberEvent at 0x0067fca0 (0x3498 bytes).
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
SAME_AS_BOOT(func_0067FD68, func_00438C80);
SAME_AS_BOOT(FindEvent, FindEvent);
SAME_AS_BOOT(EventExists__10GuberEventP5Guberi, EventExists);
SAME_AS_BOOT(func_0067FDE0, func_00438C80);
SHARED(func_0067FDE8, Update__10GuberEvent);
SHARED(func_0067FEB8, PostUpdate__10GuberEvent);
SHARED(func_0067FFB0, NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
SHARED(func_00680028, DispatchEvent__10GuberEventP10GuberEvent);
SAME_AS_BOOT(AllocEvent, AllocEvent);
SHARED(FreeEvent__10GuberEventP10GuberEvent, FreeEvent__10GuberEventP10GuberEvent);
SHARED(reset__10GuberEvent, reset__10GuberEvent);
SAME_AS_BOOT(write___dupe2, write___dupe2);
SAME_AS_BOOT(read___dupe2, read___dupe2);
SAME_AS_BOOT(setEventTimes, setEventTimes);
SHARED(func_00680240, getEventSize__10GuberEvent);
SHARED(func_00680258, ReNewMe__10RemoteHero);
SHARED(func_006802C8, GetPlayerInput__10RemoteHero);
SHARED(func_006809D0, UpdateRemotePad__10RemoteHero);
SHARED(func_00680A20, UpdateBehaviorCameraPosRot__10RemoteHero);
SHARED(func_00680D40, DoBehavior__10RemoteHero);
SHARED(func_00680E20, Remote_CanUseQuickselect__FP10RemoteHero);
SHARED(func_00680EE8, Remote_WantsToUseQuickselect__FP10RemoteHero);
SHARED(func_00680F70, SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
SHARED(func_00680FF8, Update__10RemoteHero);
SHARED(func_00681C18, UpdateSynchronization__10RemoteHero);
SHARED(func_00682398, UpdateGadgetsOwned__10RemoteHero);
SHARED(func_00682508, UpdateGadgetEvents__10RemoteHeroi);
SHARED(func_00682540, ZeroMovement__10RemoteHero);
SHARED(func_00682570, AllowRemoteLedgeGrab__10RemoteHero);
SHARED(func_006825B0, AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_006825E8, SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
SHARED(func_00682720, func_00_006EE920);
SHARED(func_00683028, GB_RemoteHeroDeletionCallback__FP10tNW_Player);
SHARED(func_00683118, func_00_006EF318);
