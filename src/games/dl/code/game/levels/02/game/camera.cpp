// Level image 02, .text piece game/camera at 0x004e7d40 (0x5858 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(Camera_InitFovSystem, Camera_InitFovSystem);
SAME_AS_BOOT(Camera_SetFov, Camera_SetFov);
SAME_AS_BOOT(Camera_UpdateFov, Camera_UpdateFov);
SHARED(func_004E80A0, func_004AED40);
SAME_AS_BOOT(func_004E80B8, func_0044D930);
SAME_AS_BOOT(BackupCurrentCam, BackupCurrentCam);
SHARED(RegisterCamPostUpdFunc__FiPv, RegisterCamPostUpdFunc__FiPv);
SAME_AS_BOOT(ExecuteCamPostUpdFuncs, ExecuteCamPostUpdFuncs);
SAME_AS_BOOT(Camera_FindCameraOfType, Camera_FindCameraOfType);
SAME_AS_BOOT(Cam_InterpVecs, Cam_InterpVecs);
SAME_AS_BOOT(Cam_InterpValues, Cam_InterpValues);
SHARED(func_004E8588, func_004AF228);
SAME_AS_BOOT(Cam_InterpAngles, Cam_InterpAngles);
SAME_AS_BOOT(Camera_DeactivateCurrent, Camera_DeactivateCurrent);
SAME_AS_BOOT(Camera_handleCollWithHero, Camera_handleCollWithHero);
SHARED(Camera_CollOff__Fi, Camera_CollOff__Fi);
SHARED(Camera_CollOn__Fi, Camera_CollOn__Fi);
SAME_AS_BOOT(Camera_runSetupToNewCam, Camera_Exit);
SAME_AS_BOOT(Camera_switchToNewCam, Camera_switchToNewCam);
SAME_AS_BOOT(Camera_ActivationCheckPriority, Camera_ActivationCheckPriority);
SAME_AS_BOOT(Camera_Exit, Camera_Exit);
SAME_AS_BOOT(UpdateAllCameras, UpdateAllCameras);
SAME_AS_BOOT(Camera_Pos2Polar3d, Camera_Pos2Polar3d);
SAME_AS_BOOT(Camera_InitBlenderPolarHero, Camera_InitBlenderPolarHero);
SAME_AS_BOOT(Camera_CopyLastQuatToPolar, Camera_CopyLastQuatToPolar);
SAME_AS_BOOT(Camera_CopyLastPolarToQuat, Camera_CopyLastPolarToQuat);
SAME_AS_BOOT(Camera_InitBlender, Camera_InitBlender);
SAME_AS_BOOT(Camera_BlendCamsPosQuat, Camera_BlendCamsPosQuat);
SAME_AS_BOOT(Camera_BlendCamsPolQuat, Camera_BlendCamsPolQuat);
SAME_AS_BOOT(Camera_BlendCams, Camera_BlendCams);
SAME_AS_BOOT(HandleCameraShake, HandleCameraShake);
SAME_AS_BOOT(Camera_UpdateHeroInfo, Camera_UpdateHeroInfo);
SAME_AS_BOOT(HandleCameraUnderWaterOverlay, HandleCameraUnderWaterOverlay);
SAME_AS_BOOT(Cam_HandleHotspots, Cam_HandleHotspots);
SHARED(func_004EB120, func_004B1DC0);
SAME_AS_BOOT(Camera_HandleScreenFade, Camera_HandleScreenFade);
SAME_AS_BOOT(Camera_HandleScreenFlash, Camera_HandleScreenFlash);
SAME_AS_BOOT(Camera_CopyGameCameraToRenderCamera, Camera_CopyGameCameraToRenderCamera);
SAME_AS_BOOT(UpdateCamera, UpdateCamera);
SHARED(Camera_GetTypeIndex__Fi, Camera_GetTypeIndex__Fi);
SAME_AS_BOOT(Camera_resetToFollow, Camera_resetToFollow);
SHARED(func_004EB940, func_004B25E0);
SHARED(func_004EBC80, func_004B2920);
SHARED(func_004EBD20, func_004B29C0);
SHARED(func_004EBE00, func_004B2AA0);
SHARED(func_004EBFF0, func_004B2C90);
SHARED(func_004EC000, func_004B2CA0);
SHARED(func_004EC328, func_004B2FC8);
SAME_AS_BOOT(func_004ECA20, Camera_DestroyReticule);
SHARED(func_004ECA30, func_004B36D0);
SHARED(func_004ECB20, func_004B37C0);
SHARED(func_004ECD40, func_004B39E0);
SHARED(func_004ECEB0, func_004B3B50);
SAME_AS_BOOT(Camera_UpdateFog, InitForCheats);
SHARED(Camera_IsInCutsceneAny__Fv, Camera_IsInCutsceneAny__Fv);
SHARED(Camera_IsInCutscene__Fi, Camera_IsInCutscene__Fi);
SAME_AS_BOOT(Camera_StartShake, Camera_StartShake);
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/camera", func_004ED508);
SHARED(func_004ED510, func_004B41B0);
SHARED(func_004ED540, func_00_005A0308);
