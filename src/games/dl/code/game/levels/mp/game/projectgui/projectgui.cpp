// Level image mp, .text piece game/projectgui/projectgui at 0x0053f8b0 (0x770 bytes).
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
SAME_AS_BOOT(func_0053F8F0, func_00438C80);
SAME_AS_BOOT(GetMultiplayerMap, GetMultiplayerMap);
SAME_AS_BOOT(GetDigeRam, GB_GetSingleHero);
SAME_AS_BOOT(InitDigeRam, InitDigeRam);
SAME_AS_BOOT(GetCanvas, GetCanvas);
SAME_AS_BOOT(func_0053FA10, func_00448F90);
SAME_AS_BOOT(Ige_InitOnce, Ige_InitOnce);
SAME_AS_BOOT(func_0053FA48, func_0044D930);
SAME_AS_BOOT(func_0053FA50, Ige_Init);
SHARED(func_0053FD10, func_0053FD10);
SAME_AS_BOOT(Ige_Update, Ige_RenderEnginePostDraws);
SAME_AS_BOOT(Ige_PostUpdate__Fv, Camera_DestroyReticule);
SAME_AS_BOOT(Ige_UpdateCanvas, Ige_UpdateCanvas);
SAME_AS_BOOT(Ige_RenderEnginePreDraws__Fv, Ige_RenderEnginePostDraws);
SAME_AS_BOOT(Ige_RenderEnginePostDraws__Fv, Ige_RenderEnginePostDraws);
SAME_AS_BOOT(Ige_RenderCanvas, Ige_RenderCanvas);
SAME_AS_BOOT(func_0053FFB0, func_00496B18);
SAME_AS_BOOT(HudState_SetState, HudState_SetState);
SAME_AS_BOOT(HudState_CheckStateTrigger, HudState_CheckStateTrigger);
SAME_AS_BOOT(GUI_Startup__Fb, mode_creditsInit);
