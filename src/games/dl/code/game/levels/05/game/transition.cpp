// Level image 05, .text piece game/transition at 0x00616328 (0x31d0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(Transition_GetDropshipTexture, Transition_GetDropshipTexture);
SAME_AS_BOOT(Transition_GetLandStalkerTexture, Transition_GetLandStalkerTexture);
SAME_AS_BOOT(Transition_GetLevelTo, GetLastFreezeDialogType);
SAME_AS_BOOT(Transition_GetLevelFrom, GetLastFreezeDialogType);
SAME_AS_BOOT(Transition_LoadSoundBank, Transition_LoadSoundBank);
SAME_AS_BOOT(Transition_PlaySound_cb, astrmCompleteProc_GetSpu2CoreStatus);
SAME_AS_BOOT(Transition_PlaySound, Transition_PlaySound);
SHARED(func_00616578, func_005A7E70);
SHARED(func_006165D8, func_005A7ED0);
SAME_AS_BOOT(Transition_UnloadSounds, Transition_UnloadSounds);
SAME_AS_BOOT(Transition_LoadWad, Transition_LoadWad);
SAME_AS_BOOT(Transition_LoadSounds, Transition_LoadSounds);
SAME_AS_BOOT(Transition_LoadPlanetTex, Transition_LoadPlanetTex);
SAME_AS_BOOT(Transition_InitPlanetTex, Transition_InitPlanetTex);
SAME_AS_BOOT(Transition_ParseMovie, Transition_ParseMovie);
SAME_AS_BOOT(Transition_CleanupMovie, Transition_CleanupMovie);
SAME_AS_BOOT(Transition_Draw, Transition_Draw);
SAME_AS_BOOT(Transition_PostDraw, Transition_PostDraw);
SAME_AS_BOOT(Transition_Update, Transition_Update);
SAME_AS_BOOT(Transition_DefaultDraw, Transition_DefaultDraw);
SAME_AS_BOOT(Transition_DrawSky, Transition_DrawSky);
SAME_AS_BOOT(Transition_SetupForFrontend, Transition_SetupForFrontend);
SAME_AS_BOOT(Transition_Pre, Transition_Pre);
SAME_AS_BOOT(Transition_Post, Transition_Post);
SAME_AS_BOOT(Transition_DoTransition, Transition_DoTransition);
SAME_AS_BOOT(Transition_UpdateMovieCamera, Transition_UpdateMovieCamera);
SAME_AS_BOOT(Transition_DrawClankEffects, Transition_DrawClankEffects);
SAME_AS_BOOT(Transition_MovieRobotEyeGlow, Transition_MovieRobotEyeGlow);
SAME_AS_BOOT(Transition_UpdateClankEffects, Transition_UpdateClankEffects);
SAME_AS_BOOT(Transition_UpdateMovieMobys, Transition_UpdateMovieMobys);
SAME_AS_BOOT(Transition_UpdateMovie, Transition_UpdateMovie);
SAME_AS_BOOT(Transition_SetupMovieIds, Transition_SetupMovieIds);
SAME_AS_BOOT(Transition_ResetPlayedMovies, Transition_ResetPlayedMovies);
SAME_AS_BOOT(Transition_GetMovieId, Transition_GetMovieId);
SAME_AS_BOOT(Transition_SetupFirstMovie, Transition_SetupFirstMovie);
SAME_AS_BOOT(Transition_SetupNextMovie, Transition_SetupNextMovie);
SAME_AS_BOOT(func_00618FB8, func_004F4FF0);
SAME_AS_BOOT(Transition_GetNumMoviesPlayed, GetLastFreezeDialogType);
SAME_AS_BOOT(Transition_ResetParticles, Transition_ResetParticles);
SAME_AS_BOOT(Transition_UpdateScreenFade, Transition_UpdateScreenFade);
SAME_AS_BOOT(Transition_SetScreenFade, Transition_SetScreenFade);
SAME_AS_BOOT(Transition_QueueMidSceneOrMovie, Transition_QueueMidSceneOrMovie);
SAME_AS_BOOT(Transition_SetupMidSceneOrMovie, Transition_SetupMidSceneOrMovie);
SAME_AS_BOOT(Transition_UpdateMidSceneOrMovie, Transition_UpdateMidSceneOrMovie);
SAME_AS_BOOT(Transition_DoMovieMpeg, Transition_DoMovieMpeg);
SAME_AS_BOOT(Transition_DoMovieNpc, InitForCheats);
SAME_AS_BOOT(Transition_SetKeepLastFrame, FontClampScale);
SAME_AS_BOOT(Transition_DisplayPassBlur, Transition_DisplayPassBlur);
