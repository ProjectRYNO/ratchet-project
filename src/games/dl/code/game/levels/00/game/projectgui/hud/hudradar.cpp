// Level image 00, .text piece game/projectgui/hud/hudradar at 0x00631800 (0x3d10 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetHudRadarState, GetMenuSkinScreenState);
SAME_AS_BOOT(InitCommon, InitForCheats);
SAME_AS_BOOT(DeinitCommon, DeinitCommon);
SAME_AS_BOOT(UpdateCommon, UpdateCommon);
SHARED(HudRadar_FindSlot__FP12MobyInstance, HudRadar_FindSlot__FP12MobyInstance);
SHARED(HudRadar_RegisterBlip__FP12MobyInstanceii, HudRadar_RegisterBlip__FP12MobyInstanceii);
SAME_AS_BOOT(HudRadar_GetBlipColor, HudRadar_GetBlipColor);
SAME_AS_BOOT(GetRadarHudState, GetMenuState);
SAME_AS_BOOT(Init___dupe7, Init___dupe7);
SAME_AS_BOOT(Deinit___dupe6, Deinit___dupe6);
SAME_AS_BOOT(Update___dupe68, Update___dupe68);
SAME_AS_BOOT(HudRadar_UpdateOpen, HudRadar_UpdateOpen);
SAME_AS_BOOT(HudRadar_ProjectMapPoint, HudRadar_ProjectMapPoint);
SAME_AS_BOOT(HudRadar_ClipPointRectangular, HudRadar_ClipPointRectangular);
SAME_AS_BOOT(HudRadar_ClipPointOctagonal, HudRadar_ClipPointOctagonal);
SAME_AS_BOOT(HudRadar_SetSelectInstructions, HudRadar_SetSelectInstructions);
SAME_AS_BOOT(HudRadar_SetSelectPrompt, HudRadar_SetSelectPrompt);
SAME_AS_BOOT(HudRadar_StartSelect, HudRadar_StartSelect);
SAME_AS_BOOT(HudRadar_StopSelect, HudRadar_StopSelect);
SAME_AS_BOOT(HudRadar_IsActive, HudRadar_IsActive);
SAME_AS_BOOT(HudRadar_IsNodeSelected, HudRadar_IsNodeSelected);
SAME_AS_BOOT(HudRadar_ValidSelection, HudRadar_ValidSelection);
SAME_AS_BOOT(HudRadar_UpdateCursor, HudRadar_UpdateCursor);
SAME_AS_BOOT(HudRadar_MoveCursor, HudRadar_MoveCursor);
SAME_AS_BOOT(HudRadar_SelectResponse, HudRadar_SelectResponse);
SAME_AS_BOOT(HudRadar_SlideTo, HudRadar_SlideTo);
SAME_AS_BOOT(HudRadar_UpdateMap, HudRadar_UpdateMap);
SAME_AS_BOOT(HudRadar_UpdateImage, HudRadar_UpdateImage);
SAME_AS_BOOT(HudRadar_UpdateBlips, HudRadar_UpdateBlips);
SAME_AS_BOOT(HudRadar_UpdateBlip, HudRadar_UpdateBlip);
SAME_AS_BOOT(HudRadar_ValidObjective, HudRadar_ValidObjective);
SAME_AS_BOOT(HudRadar_UpdateNearest, HudRadar_UpdateNearest);
SAME_AS_BOOT(HudRadar_UpdateTransition, HudRadar_UpdateTransition);
SAME_AS_BOOT(HudRadar_CreateWidgets, HudRadar_CreateWidgets);
SAME_AS_BOOT(HudRadar_ClearWidgets, HudRadar_ClearWidgets);
SAME_AS_BOOT(HudRadar_Init, HudRadar_Init);
SAME_AS_BOOT(HudRadar_Show, HudInfo_Show);
SAME_AS_BOOT(HudRadar_Hide, HudInfo_Hide);
SAME_AS_BOOT(HudRadar_Show___dupe2, HudInfo_Show___dupe2);
SAME_AS_BOOT(HudRadar_Hide___dupe2, HudRadar_Hide___dupe2);
SAME_AS_BOOT(HudRadar_SetMap, HudRadar_SetMap);
SAME_AS_BOOT(func_00635508, func_004AE038);
