// Level image 15, .text piece game/projectgui/projectgui at 0x005a52b8 (0x7b0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(Ige_GetMemoryMap, Ige_GetMemoryMap);
SAME_AS_BOOT(func_005A52F8, func_00438C80);
SAME_AS_BOOT(GetMultiplayerMap, GetMultiplayerMap);
SAME_AS_BOOT(GetDigeRam, GB_GetSingleHero);
SAME_AS_BOOT(InitDigeRam, InitDigeRam);
SAME_AS_BOOT(GetCanvas, GetCanvas);
SAME_AS_BOOT(func_005A5418, func_00448F90);
SAME_AS_BOOT(Ige_InitOnce, Ige_InitOnce);
SAME_AS_BOOT(func_005A5450, func_0044D930);
SAME_AS_BOOT(func_005A5458, Ige_Init);
SHARED(func_005A5718, func_0053FD10);
SAME_AS_BOOT(Ige_Update, Ige_RenderEnginePostDraws);
SAME_AS_BOOT(func_005A57B8, Camera_DestroyReticule);
SAME_AS_BOOT(Ige_UpdateCanvas, Ige_UpdateCanvas);
SAME_AS_BOOT(func_005A58A8, Ige_RenderEnginePostDraws);
SAME_AS_BOOT(func_005A58E0, Ige_RenderEnginePostDraws);
SAME_AS_BOOT(Ige_RenderCanvas, Ige_RenderCanvas);
SAME_AS_BOOT(func_005A59B8, func_00496B18);
SAME_AS_BOOT(HudState_SetState, HudState_SetState);
SAME_AS_BOOT(HudState_CheckStateTrigger, HudState_CheckStateTrigger);
SAME_AS_BOOT(func_005A5A08, mode_creditsInit);
SAME_AS_BOOT(func_005A5A28, mode_creditsInit);
SAME_AS_BOOT(func_005A5A48, mode_creditsInit);
