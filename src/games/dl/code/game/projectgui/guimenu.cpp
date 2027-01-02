#include "common.h"
#include "game_section.h"
#include "ige/facadeapi/facadeApi.h"
#include "guber/Hero.h"
#include "pad.h"

#include "ige/core/core.h"
struct GuiMenu_CommonData_s {
	/* 0x00 */ int iShown;
	/* 0x04 */ int iScreenMode;
};

struct GuiMenu_PlayerData_s {
	/* 0x00 */ u8 bShown;
	/* 0x01 */ u8 bExit;
	/* 0x04 */ int iScreen;
	/* 0x08 */ int iNextScreen;
	/* 0x0c */ int iPushedCount;
	/* 0x10 */ int vPushedScreens[10];
	/* 0x38 */ int iState;
};

struct GuiMenu_Screen_s {
	/* 0x00 */ void (*fcInit)();
	/* 0x04 */ void (*fcReset)(int);
	/* 0x08 */ void (*fcStart)(int);
	/* 0x0c */ void (*fcStop)(int);
};

extern GuiMenu_PlayerData_s players[4] __asm__("D_00306DC0");
extern GuiMenu_Screen_s screens[37] __asm__("GuiMenu_Screens");
extern GuiMenu_CommonData_s commonData __asm__("GuiMenu_CommonData");
extern u8 InFrontEnd __asm__("InFrontEnd");
extern int g_gameType __asm__("g_gameType");
extern int g_gameRules __asm__("g_gameRules");
extern int screenMode __asm__("screenMode");
extern int pendingScreenMode __asm__("pendingScreenMode");
extern short helpMessages[] __asm__("HelpDataMessages");
void FastMemSet(void *, int, int) __asm__("FastMemSet");
void ResetState(GuiState *) __asm__("ResetState");
struct CameraTrainingInterface {
	/* 0x00 */ void (*RestoreOriginalHeroPad)();
	/* 0x04 */ void (*AcquireTrainingHeroPad)();
	/* 0x08 */ bool (*IsHeroInTraining)();
};
CameraTrainingInterface *MobyGetInterface(int, int, int) __asm__("MobyGetInterface___dupe2");
extern int gameMode __asm__("gameMode");
extern "C" {
void GuiMenu_ShowPlayer(int);
void GuiMenu_HidePlayer(int);
void GuiMain_NoInput(int, int, int);
void ClearPadInput(PAD *);
void InitPadRing(PAD *);
void Init___dupe2(GuiState &);
void Deinit___dupe2(GuiState &);
void Update___dupe57(GuiState &);
GuiState &GetMenuState(int);
void GuiMenu_StartCurrentScreen(int);
void GuiMenu_GoToScreen(int, int);
void GuiMenu_CloseMenu(int, int);
void GuiMain_PlaySound(int);
void GuiMain_PopState(int);
void GuiMain_StartNextState(int);
void GuiMain_SetMainMenuSoundFlag();
Hero *GB_GetLocalHeroFromSlot(int);
}

extern GuiState menuState0 __asm__("D_00306D60");
int menuReady0 __asm__("D_22158C") GAME_GP_DATA = 0;
extern GuiState menuState1 __asm__("D_00306D78");
int menuReady1 __asm__("D_221590") GAME_GP_DATA = 0;
extern GuiState menuState2 __asm__("D_00306D90");
int menuReady2 __asm__("D_221594") GAME_GP_DATA = 0;
extern GuiState menuState3 __asm__("D_00306DA8");
int menuReady3 __asm__("D_221598") GAME_GP_DATA = 0;
struct menuStateTable {
	/* 0x00 */ GuiState *states[4];
};
extern menuStateTable menuStates __asm__("D_21F630");

extern "C" GAME_SECTION(GetMenuState) GuiState &GetMenuState(int iIndex)
{
	if (!menuReady0) {
		GuiState_GuiState(&menuState0, Init___dupe2, Deinit___dupe2, Update___dupe57, 0, 0);
		menuReady0 = 1;
	}
	if (!menuReady1) {
		GuiState_GuiState(&menuState1, Init___dupe2, Deinit___dupe2, Update___dupe57, 0, 0);
		menuReady1 = 1;
	}
	if (!menuReady2) {
		GuiState_GuiState(&menuState2, Init___dupe2, Deinit___dupe2, Update___dupe57, 0, 0);
		menuReady2 = 1;
	}
	if (!menuReady3) {
		GuiState_GuiState(&menuState3, Init___dupe2, Deinit___dupe2, Update___dupe57, 0, 0);
		menuReady3 = 1;
	}
	menuStateTable vGS = menuStates;
	return *vGS.states[iIndex];
}

extern "C" GAME_SECTION(GuiMenu_Init) void GuiMenu_Init()
{
	FastMemSet(players, 0, sizeof(players));
	FastMemSet(&commonData, 0, sizeof(commonData));
	for (int iPlayer = 0; iPlayer < 4; ++iPlayer) {
		if (InFrontEnd) {
			players[iPlayer].iScreen = 32;
			players[iPlayer].iNextScreen = 32;
		} else {
			players[iPlayer].iScreen = 1;
			players[iPlayer].iNextScreen = 1;
		}
	}
	for (int i = 0; i < 37; ++i) {
		if (screens[i].fcInit)
			screens[i].fcInit();
	}
}

extern "C" GAME_SECTION(GuiMenu_Start) void GuiMenu_Start(int iPlayer)
{
	if (g_gameType != 1)
		iPlayer = 0;
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(iPlayer);
	ResetState(&GetMenuState(iPlayer));
	StartThread(GetMenuState(iPlayer));
	SetCurrentCanvas(iTmp);
}

extern "C" GAME_SECTION(GuiMenu_Stop) void GuiMenu_Stop(int iPlayer)
{
	if (g_gameType != 1)
		iPlayer = 0;
	players[iPlayer].bExit = true;
}

extern "C" GAME_SECTION(Init___dupe2) void Init___dupe2(GuiState &rThis)
{
	GuiMenu_PlayerData_s *pData = &players[GetCurrentCanvas()];
	pData->iState = 0;
	pData->iPushedCount = 0;
	if (g_gameType == 0 && g_gameRules == 1) {
		if (pendingScreenMode != -1) {
			commonData.iScreenMode = pendingScreenMode;
			pendingScreenMode = 0;
		} else {
			commonData.iScreenMode = screenMode;
			screenMode = 0;
		}
	}
}

extern "C" GAME_SECTION(Deinit___dupe2) void Deinit___dupe2(GuiState &rThis)
{
	int iPlayer = GetCurrentCanvas();
	GuiMenu_PlayerData_s *pData = &players[iPlayer];
	helpMessages[0x222c / 2] = 0;
	if (g_gameType == 0 && g_gameRules == 1)
		pendingScreenMode = commonData.iScreenMode;
	while (pData->iPushedCount > 0) {
		GuiMenu_Screen_s *screen = &screens[--pData->iPushedCount];
		if (screen->fcReset)
			screen->fcReset(iPlayer);
	}
	GuiMain_StartNextState(iPlayer);
}

extern "C" GAME_SECTION(Update___dupe57) void Update___dupe57(GuiState &rThis)
{
	int iPlayer = GetCurrentCanvas();
	Hero *pHero = GB_GetLocalHeroFromSlot(iPlayer);
	GuiMenu_PlayerData_s *pData = &players[iPlayer];
	switch (pData->iState) {
	case 0:
		if (InFrontEnd || g_gameType == 1 || gameMode == 3) {
			CameraTrainingInterface *pInterface = MobyGetInterface(0x2120, 0, 12);
			if (pInterface && pInterface->RestoreOriginalHeroPad)
				pInterface->RestoreOriginalHeroPad();
			GuiMenu_ShowPlayer(iPlayer);
			pData->iState = 2;
		}
		break;
	case 1:
		pHero->timers.noInput = 5;
		GuiMain_NoInput(iPlayer, 5, 0);
		if (g_gameType == 1) {
			int vLagSaved[7];
			for (int i = 0; i < 7; ++i)
				vLagSaved[i] = pHero->pPad->bits_Lagged[i];
			ClearPadInput(pHero->pPad);
			InitPadRing(pHero->pPad);
			for (int i = 0; i < 7; ++i)
				pHero->pPad->bits_Lagged[i] = vLagSaved[i];
		} else {
			ClearPadInput(pHero->pPad);
			InitPadRing(pHero->pPad);
		}
		if (!pData->iScreen) {
			CameraTrainingInterface *pInterface = MobyGetInterface(0x2120, 0, 12);
			if (pInterface && pInterface->AcquireTrainingHeroPad)
				pInterface->AcquireTrainingHeroPad();
			ExitState(&rThis);
		}
		break;
	case 2:
		pHero->timers.noInput = 5;
		if (pData->bExit) {
			GuiMenu_HidePlayer(iPlayer);
			pData->iState = 1;
			pData->bExit = false;
		}
		break;
	}
}

extern "C" GAME_SECTION(GuiMenu_ShowPlayer) void GuiMenu_ShowPlayer(int iPlayer)
{
	if (!players[iPlayer].bShown) {
		players[iPlayer].bShown = true;
		commonData.iShown++;
		GuiMenu_StartCurrentScreen(iPlayer);
	}
}

extern "C" GAME_SECTION(GuiMenu_HidePlayer) void GuiMenu_HidePlayer(int iPlayer)
{
	if (players[iPlayer].bShown) {
		commonData.iShown--;
		GuiMenu_GoToScreen(iPlayer, 0);
		players[iPlayer].bShown = false;
	}
}

extern "C" GAME_SECTION(GuiMenu_StartCurrentScreen) void GuiMenu_StartCurrentScreen(int iPlayer)
{
	GuiMenu_PlayerData_s *pData = &players[iPlayer];
	if (pData->bShown) {
		GuiMenu_Screen_s *screen = &screens[pData->iScreen];
		if (screen->fcStart)
			screen->fcStart(iPlayer);
	}
}

extern "C" GAME_SECTION(GuiMenu_StopCurrentScreen) void GuiMenu_StopCurrentScreen(int iPlayer)
{
	GuiMenu_PlayerData_s *pData = &players[iPlayer];
	if (pData->bShown) {
		GuiMenu_Screen_s *screen = &screens[pData->iScreen];
		if (screen->fcStop)
			screen->fcStop(iPlayer);
	}
}

extern "C" GAME_SECTION(GuiMenu_StartNextScreen) void GuiMenu_StartNextScreen(int iPlayer)
{
	if (g_gameType != 1)
		iPlayer = 0;
	GuiMenu_PlayerData_s *pData = &players[iPlayer];
	pData->iScreen = pData->iNextScreen;
	GuiMenu_StartCurrentScreen(iPlayer);
}

extern "C" GAME_SECTION(GuiMenu_GetScreen) int GuiMenu_GetScreen(int iPlayer)
{
	return players[iPlayer].iScreen;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_0049B140,
	"\tlw $2, 0x8($3)\n"
	"\tnop\n");

extern "C" GAME_SECTION(GuiMenu_GoToScreen) void GuiMenu_GoToScreen(int iPlayer, int iScreen)
{
	if (g_gameType != 1)
		iPlayer = 0;
	GuiMenu_PlayerData_s *pData = &players[iPlayer];
	pData->iNextScreen = iScreen;
	GuiMenu_StopCurrentScreen(iPlayer);
	pData->iScreen = iScreen;
}

extern "C" GAME_SECTION(GuiMenu_PushScreen) void GuiMenu_PushScreen(int iPlayer, int iScreen)
{
	if (g_gameType != 1)
		iPlayer = 0;
	GuiMenu_PlayerData_s *pData = &players[iPlayer];
	if (pData->iScreen != iScreen) {
		pData->vPushedScreens[pData->iPushedCount] = pData->iScreen;
		pData->iPushedCount++;
		GuiMenu_GoToScreen(iPlayer, iScreen);
	}
}

extern "C" GAME_SECTION(GuiMenu_PopScreen) void GuiMenu_PopScreen(int iPlayer)
{
	if (g_gameType != 1)
		iPlayer = 0;
	GuiMenu_PlayerData_s *pData = &players[iPlayer];
	GuiMenu_Screen_s *screen = &screens[pData->iScreen];
	if (screen->fcReset)
		screen->fcReset(iPlayer);
	if (pData->iPushedCount > 0)
		GuiMenu_GoToScreen(iPlayer, pData->vPushedScreens[--pData->iPushedCount]);
	else
		GuiMenu_CloseMenu(iPlayer, -1);
}

extern "C" GAME_SECTION(GuiMenu_CanCloseMenu) bool GuiMenu_CanCloseMenu(int iPlayer)
{
	if (InFrontEnd)
		return false;
	return GB_GetLocalHeroFromSlot(iPlayer)->pPad->disconnected != 1;
}

extern "C" GAME_SECTION(GuiMenu_CloseMenu) void GuiMenu_CloseMenu(int iPlayer, int iSound)
{
	if (!GuiMenu_CanCloseMenu(iPlayer))
		return;
	if (g_gameType == 0 && g_gameRules == 1 && !GuiMenu_CanCloseMenu(!iPlayer))
		return;
	GuiMain_SetMainMenuSoundFlag();
	if (iSound != -1)
		GuiMain_PlaySound(iSound);
	GuiMain_PopState(iPlayer);
}
