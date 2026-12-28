// GAME_EXTRA_FLAGS: -ffast-math
/* retail mode_level was built with -ffast-math (matching retail flags); mode_doChange uses min.s */
#include "common.h"
#include "game_section.h"
#include "wad.h"
#include "draw.h"
#include "gameglobals.h"
#include "globals.h"


extern int pendingGameMode __asm__("pendingGameMode");
extern int Level __asm__("Level");
extern int OcclMode __asm__("OcclMode");
void Freeze_SetFreezeOcclusion(int) __asm__("Freeze_SetFreezeOcclusion");
void MODELEVEL_HandleOcclusionExceptions() __asm__("MODELEVEL_HandleOcclusionExceptions");

/* Retail's table spans levels 0xb..0x1d, and level 0xb leaves OcclMode unchanged. */
extern int g_gameType __asm__("g_gameType");
extern int gameMode __asm__("gameMode");
extern int lastGameMode __asm__("lastGameMode");
extern int modeRequestDelayCounter __asm__("modeRequestDelayCounter");
extern int rmc_arg0 __asm__("rmc_arg0");
extern int rmc_arg1 __asm__("rmc_arg1");
extern char *rmc_callback_flag __asm__("rmc_callback_flag");
extern int screenMode __asm__("screenMode");
extern int pendingScreenMode __asm__("pendingScreenMode");
extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");
/* unsized, so its address is set up apart from the load, as retail does */
extern int LevelChunk[] __asm__("LevelChunk");
extern unsigned char InEndgame __asm__("InEndgame");
extern float SceneScreenFade __asm__("SceneScreenFade");
extern float ScreenFade[2] __asm__("ScreenFade");
extern int gFadeVolumes[6] __asm__("gFadeVolumes");
extern void *pPuzzleMaster __asm__("D_21FC90");
extern int vu1_bufSize __asm__("vu1_bufSize");
extern SceneDef Scene __asm__("Scene");
extern ViewContext VC __asm__("VC");
extern music_Globals Music __asm__("Music");
extern MEMSLOTS MemSlots __asm__("D_0023AB00");
extern wadinfo g_wad __asm__("D_001C2040");
void WPN_KillAllSoundsForPendingScene(void *) __asm__("WPN_KillAllSoundsForPendingScene");
int MCSTATE_GetState() __asm__("MCSTATE_GetState");
void Mode_PauseUnInit() __asm__("Mode_PauseUnInit");
void mode_freezeUnInit() __asm__("mode_freezeUnInit");
void mode_movieUnInit() __asm__("mode_movieUnInit");
void mode_sceneUnInit() __asm__("mode_sceneUnInit");
void Camera_SetFov(float, float, float, float, int, int, int) __asm__("Camera_SetFov");
void UpdateViewContext() __asm__("UpdateViewContext");
void UnInitModeGadgetPuzzle() __asm__("UnInitModeGadgetPuzzle");
void WPN_UpgradeModeUnInit() __asm__("WPN_UpgradeModeUnInit");
void mode_lobbyUnInit() __asm__("mode_lobbyUnInit");
void mode_creditsUnInit() __asm__("mode_creditsUnInit");
void ResetTieLightingCache() __asm__("ResetTieLightingCache");
void GUI_SetMap(int, int) __asm__("GUI_SetMap");
void RefreshPauseModeCoolDown(int) __asm__("RefreshPauseModeCoolDown");
int GetLastFreezeDialogType() __asm__("GetLastFreezeDialogType");
void Mode_PauseInit(int) __asm__("Mode_PauseInit");
void mode_freezeInit(int, int) __asm__("mode_freezeInit");
void mode_movieInit(int) __asm__("mode_movieInit");
void music_Pause(int) __asm__("music_Pause");
void music_Sync(int) __asm__("music_Sync");
int GetMovieOffset(int) __asm__("GetMovieOffset");
void VU1_setBufSizeByLevel() __asm__("VU1_setBufSizeByLevel");
void LoadAsync(int, char *, int, int, int *, void *, void *) __asm__("LoadAsync");
void Delt(float *, float, float) __asm__("Delt");
void mode_sceneInit(int) __asm__("mode_sceneInit");
void InitModeGadgetPuzzle(void *, int) __asm__("InitModeGadgetPuzzle");
void WPN_UpgradeModeInit(void *) __asm__("WPN_UpgradeModeInit");
void mode_lobbyInit() __asm__("mode_lobbyInit");
void mpMemcardModeInit(int) __asm__("mpMemcardModeInit");
void mode_creditsInit() __asm__("mode_creditsInit");
void FadeToBlack(int, int) __asm__("FadeToBlack");
void mode_doChange() __asm__("mode_doChange");

GAME_SECTION(MODELEVEL_HandleOcclusionExceptions) void MODELEVEL_HandleOcclusionExceptions()
{
	if ((unsigned int)(pendingGameMode - 3) < 2) {
		switch (Level) {
		case 0x12:
		case 0x14:
		case 0x1a:
		case 0x1d:
			OcclMode = 2;
			break;
		case 0xb:
			break;
		}
		Freeze_SetFreezeOcclusion(OcclMode);
	}
}

GAME_SECTION(mode_doChange) void mode_doChange()
{
	int fail;
	float fadeIdeal;
	float fade;
	int id;
	int i;
	void *masterMoby;

	if (g_gameType == 0) WPN_KillAllSoundsForPendingScene(0);
	lastGameMode = gameMode;
	if (pendingGameMode == -2) return;
	if (modeRequestDelayCounter > 0) {
		modeRequestDelayCounter--;
		return;
	}
	if (g_gameType == 0 && gameMode == 0) MCSTATE_GetState();
	switch (gameMode) {
	case 0:
		break;
	case 3:
		if (pendingGameMode != 4 || rmc_arg0 == 7) Mode_PauseUnInit();
		break;
	case 4:
		mode_freezeUnInit();
		break;
	case 1:
		mode_movieUnInit();
		goto reset;
	case 2:
		if (g_gameType != 0) break;
		mode_sceneUnInit();
	reset:
		VC.xratio = 0.62f;
		Camera_SetFov(1.11002934f, 0.005f, 0.2f, 0.0f, 0, 0, 3);
		UpdateViewContext();
		break;
	case 7:
		UnInitModeGadgetPuzzle();
		break;
	case 8:
		WPN_UpgradeModeUnInit();
		break;
	case 10:
		mode_lobbyUnInit();
		break;
	case 9:
		mode_creditsUnInit();
		break;
	case 15:
		screenMode = *gNumLocalHeroes - 1;
		ResetTieLightingCache();
		GUI_SetMap(Level, LevelChunk[0]);
		break;
	case 16:
		break;
	}
	RefreshPauseModeCoolDown(10);
	fail = 0;
	switch (pendingGameMode) {
	case 3:
		if (g_gameType != 0) {
			fail = 0;
			break;
		}
		if (lastGameMode != 4 || GetLastFreezeDialogType() == 7 || (lastGameMode == 4 && GetLastFreezeDialogType() == 10) || InEndgame) Mode_PauseInit(rmc_arg0);
	case 0:
		fail = 0;
		break;
	case 4:
		mode_freezeInit(rmc_arg0, rmc_arg1);
		break;
	case 1:
		mode_movieInit(rmc_arg1);
		fail = 0;
		break;
	case 2:
		if (gameMode == 1 || gameMode == 2) goto enter;
		if (Scene.pre_init == 0) {
			Scene.pre_init = 1;
			if (ScreenFade[0] > SceneScreenFade) SceneScreenFade = ScreenFade[0];
			music_Pause(0);
			music_Sync(0);
			if (SceneScreenFade < 0.25f) {
				id = GetMovieOffset(rmc_arg0);
				if (g_wad.levelscene.scenes[id].mobyload.length > 0) {
					if (Music.loading) music_Sync(1);
					VU1_setBufSizeByLevel();
					vu1_bufSize -= 0x1000;
					LoadAsync(0, (char *)MemSlots.vu1_chain[0] + vu1_bufSize, g_wad.levelscene.scenes[id].mobyload.offset + g_wad.levelscene.sector, 1, &g_wad.levelscene.hsize, 0, 0);
				}
			}
		}
		fadeIdeal = 1.1f;
		Delt(&SceneScreenFade, fadeIdeal, 0.050000004f);
		{
			/* fake match (register allocation): retail keeps the fade in $f0 and the 1.0 in $f1 */
			register float level __asm__("$f0") = SceneScreenFade;
			fade = level <? 1.0f;
		}
		ScreenFade[0] = fade;
		ScreenFade[1] = fade;
		for (i = 5; i >= 0; i--) gFadeVolumes[i] = (int)((1.0f - fade) * 1024.0f);
		if (SceneScreenFade >= fadeIdeal) {
			SceneScreenFade = 1.0f;
			if (screenMode != 0) {
				pendingScreenMode = 0;
				fail = 1;
			} else {
				mode_sceneInit(rmc_arg0);
				fail = 0;
			}
		} else {
			fail = 1;
		}
		break;
	enter:
		mode_sceneInit(rmc_arg0);
		break;
	case 7:
		{
			void *fallback = pPuzzleMaster;
			masterMoby = (void *)rmc_arg0;
			if (masterMoby == 0) masterMoby = fallback;
		}
		InitModeGadgetPuzzle(masterMoby, rmc_arg1);
		break;
	case 8:
		WPN_UpgradeModeInit(0);
		break;
	case 10:
		mode_lobbyInit();
		break;
	case 16:
		mpMemcardModeInit(rmc_arg0);
		break;
	case 9:
		mode_creditsInit();
		break;
	case 15:
		FadeToBlack(2, 0);
		break;
	}
	if (!fail) {
		if (rmc_callback_flag) *rmc_callback_flag = 1;
		gameMode = pendingGameMode;
		pendingGameMode = -2;
		rmc_callback_flag = 0;
	}
}

JUNK_ASM(func_0047F530,
	"\tslt $2, $0, $2\n"
	"\tnop\n");
