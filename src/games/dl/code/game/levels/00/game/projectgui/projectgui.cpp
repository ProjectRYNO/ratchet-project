// Level image 00, .text piece game/projectgui/projectgui at 0x0061dc68 (0x798 bytes).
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
SAME_AS_BOOT(func_0061DCA8, func_00438C80);
SAME_AS_BOOT(GetMultiplayerMap, GetMultiplayerMap);
SAME_AS_BOOT(GetDigeRam, GB_GetSingleHero);
SAME_AS_BOOT(InitDigeRam, InitDigeRam);
SAME_AS_BOOT(GetCanvas, GetCanvas);
SAME_AS_BOOT(func_0061DDC8, func_00448F90);
SAME_AS_BOOT(func_0061DDD0, Ige_InitOnce);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/projectgui/projectgui", func_0061DE00);
SAME_AS_BOOT(func_0061DE50, Ige_Init);
SHARED(func_0061E110, func_0053FD10);
SAME_AS_BOOT(Ige_Update, Ige_RenderEnginePostDraws);
SAME_AS_BOOT(func_0061E1B0, Camera_DestroyReticule);
SAME_AS_BOOT(Ige_UpdateCanvas, Ige_UpdateCanvas);
SAME_AS_BOOT(func_0061E2A0, Ige_RenderEnginePostDraws);
SAME_AS_BOOT(func_0061E2D8, Ige_RenderEnginePostDraws);
SAME_AS_BOOT(Ige_RenderCanvas, Ige_RenderCanvas);
SAME_AS_BOOT(func_0061E3B0, func_00496B18);
SAME_AS_BOOT(HudState_SetState, HudState_SetState);
SAME_AS_BOOT(HudState_CheckStateTrigger, HudState_CheckStateTrigger);
