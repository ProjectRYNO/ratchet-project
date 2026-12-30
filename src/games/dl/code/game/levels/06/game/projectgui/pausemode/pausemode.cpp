// Level image 06, .text piece game/projectgui/pausemode/pausemode at 0x005bd388 (0xa60 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(Pause_ClearExitFromElsewhere, Global_ClearSaveErrorInSpaceTransition);
SAME_AS_BOOT(func_005BD390, func_004D3038);
SAME_AS_BOOT(Mode_PauseInit, Mode_PauseInit);
SAME_AS_BOOT(Pause_InitGenericBuffers, Pause_InitGenericBuffers);
SAME_AS_BOOT(AllocateGenericBuffersOnInit, AllocateGenericBuffersOnInit);
SAME_AS_BOOT(InitPauseMode, InitPauseMode);
SAME_AS_BOOT(Init___dupe26, Init___dupe26);
SAME_AS_BOOT(Update___dupe90, mode_creditsInit);
SAME_AS_BOOT(DeInit, InitForCheats);
SAME_AS_BOOT(func_005BD6E8, InitForCheats);
SHARED(Pause_PreRender2__Fv, Pause_PreRender2__Fv);
SAME_AS_BOOT(func_005BD750, func_00438C80);
SAME_AS_BOOT(PreRender, mode_creditsInit);
SAME_AS_BOOT(Mode_PauseUnInit, Mode_PauseUnInit);
SAME_AS_BOOT(Update_HudBitsRepeat, Update_HudBitsRepeat);
SHARED(func_005BD9D0, func_0057D958);
SAME_AS_BOOT(ProcessPauseExitRequest, ProcessPauseExitRequest);
SAME_AS_BOOT(func_005BDBC0, func_004D36D0);
SAME_AS_BOOT(GetPauseModeEntryState, GetPauseModeEntryState);
SAME_AS_BOOT(func_005BDC30, func_00438C80);
SAME_AS_BOOT(PIB_reset, PIB_reset);
SAME_AS_BOOT(func_005BDDC0, func_004D38D0);
