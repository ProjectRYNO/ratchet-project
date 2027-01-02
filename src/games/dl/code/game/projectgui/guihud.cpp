#include "common.h"
#include "game_section.h"
#include "projectgui/screenstate.h"
#include "ige/core/core.h"
#include "ige/facadeapi/facadeApi.h"
#include "guber/Hero.h"
#include "pad.h"

struct GuiHud_PanelData_s {
	/* 0x00 */ void (*fcInit)(void);
	/* 0x04 */ void (*fcShow)(int);
	/* 0x08 */ void (*fcHide)(int);

	void Init() { if (fcInit) fcInit(); }
	void Show(int i) { if (fcShow) fcShow(i); }
	void Hide(int i) { if (fcHide) fcHide(i); }
};

struct GuiHud_CommonData_s {
	/* 0x00 */ int iShowCommon;
	/* 0x04 */ u8 bShowBot;
	/* 0x08 */ int iFastTrans;
};

struct GuiHud_PlayerData_s {
	/* 0x00 */ u8 bShown;
	/* 0x01 */ u8 bExit;
	/* 0x04 */ int iPanels;
	/* 0x08 */ int iOpenPanels;
	/* 0x0c */ int iClosingPanels;
};

extern GuiHud_PanelData_s panels[11] __asm__("GuiHud_Panels");
extern GuiHud_CommonData_s hud __asm__("D_221578") GAME_GP_DATA;
extern GuiHud_PlayerData_s players[4] __asm__("D_00306D20");
extern int fastTrans __asm__("GuiHud_CommonData");
extern int g_gameType __asm__("g_gameType");
extern int g_gameRules __asm__("g_gameRules");
extern int gameMode __asm__("gameMode");
extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");
extern "C" {
void FastMemSet(void *, int, int);
void GuiSupport_ShowCursors(int, int);
void GuiSupport_ShowFrames(int, int);
void GuiHud_ShowPlayer(int);
void GuiHud_HidePlayer(int);
void GuiMain_StartNextState(int);
void GuiMenu_GoToScreen(int, int);
void GuiMain_PushState(int, int);
bool GuiMain_TakesInput(int, int);
bool GuiHud_CanEnterMenu(int);
Hero *GB_GetLocalHeroFromSlot(int);
float SlideDelt(float &, float, float, float);
}

extern "C" {
	void Init(GuiState &);
	void Enter(GuiState &);
	extern GuiState hudEnterState0 __asm__("D_00306C00");
	int hudEnterState0Ready __asm__("D_221544") GAME_GP_DATA = 0;
	extern GuiState hudEnterState1 __asm__("D_00306C18");
	int hudEnterState1Ready __asm__("D_221548") GAME_GP_DATA = 0;
	extern GuiState hudEnterState2 __asm__("D_00306C30");
	int hudEnterState2Ready __asm__("D_22154C") GAME_GP_DATA = 0;
	extern GuiState hudEnterState3 __asm__("D_00306C48");
	int hudEnterState3Ready __asm__("D_221550") GAME_GP_DATA = 0;
	extern GuiState *hudEnterStateTable[4] __asm__("D_21F5F8");
	void Update___dupe56(GuiState &);
	extern GuiState hudState0 __asm__("D_00306C60");
	int hudState0Ready __asm__("D_221554") GAME_GP_DATA = 0;
	extern GuiState hudState1 __asm__("D_00306C78");
	int hudState1Ready __asm__("D_221558") GAME_GP_DATA = 0;
	extern GuiState hudState2 __asm__("D_00306C90");
	int hudState2Ready __asm__("D_22155C") GAME_GP_DATA = 0;
	extern GuiState hudState3 __asm__("D_00306CA8");
	int hudState3Ready __asm__("D_221560") GAME_GP_DATA = 0;
	extern GuiState *hudStateTable[4] __asm__("D_21F608");
	void Deinit(GuiState &);
	void Exit___dupe2(GuiState &);
	extern GuiState hudExitState0 __asm__("D_00306CC0");
	int hudExitState0Ready __asm__("D_221564") GAME_GP_DATA = 0;
	extern GuiState hudExitState1 __asm__("D_00306CD8");
	int hudExitState1Ready __asm__("D_221568") GAME_GP_DATA = 0;
	extern GuiState hudExitState2 __asm__("D_00306CF0");
	int hudExitState2Ready __asm__("D_22156C") GAME_GP_DATA = 0;
	extern GuiState hudExitState3 __asm__("D_00306D08");
	int hudExitState3Ready __asm__("D_221570") GAME_GP_DATA = 0;
	extern GuiState *hudExitStateTable[4] __asm__("D_21F618");
}

extern "C" GAME_SECTION(GetHudEnterState) GuiState &GetHudEnterState(int index)
{
	if (!hudEnterState0Ready) {
		initScreenState(&hudEnterState0, Init, 0, Enter, 0, 0);
		register int ready __asm__("$3") = 1;
		hudEnterState0Ready = ready;
	}
	if (!hudEnterState1Ready) {
		initScreenState(&hudEnterState1, Init, 0, Enter, 0, 0);
		register int ready __asm__("$3") = 1;
		hudEnterState1Ready = ready;
	}
	if (!hudEnterState2Ready) {
		initScreenState(&hudEnterState2, Init, 0, Enter, 0, 0);
		register int ready __asm__("$3") = 1;
		hudEnterState2Ready = ready;
	}
	if (!hudEnterState3Ready) {
		initScreenState(&hudEnterState3, Init, 0, Enter, 0, 0);
		register int ready __asm__("$3") = 1;
		hudEnterState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, hudEnterStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(GetHudState) GuiState &GetHudState(int index)
{
	if (!hudState0Ready) {
		initScreenState(&hudState0, 0, 0, Update___dupe56, 0, 0);
		register int ready __asm__("$3") = 1;
		hudState0Ready = ready;
	}
	if (!hudState1Ready) {
		initScreenState(&hudState1, 0, 0, Update___dupe56, 0, 0);
		register int ready __asm__("$3") = 1;
		hudState1Ready = ready;
	}
	if (!hudState2Ready) {
		initScreenState(&hudState2, 0, 0, Update___dupe56, 0, 0);
		register int ready __asm__("$3") = 1;
		hudState2Ready = ready;
	}
	if (!hudState3Ready) {
		initScreenState(&hudState3, 0, 0, Update___dupe56, 0, 0);
		register int ready __asm__("$3") = 1;
		hudState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, hudStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(GetHudExitState) GuiState &GetHudExitState(int index)
{
	if (!hudExitState0Ready) {
		initScreenState(&hudExitState0, 0, Deinit, Exit___dupe2, 0, 0);
		register int ready __asm__("$3") = 1;
		hudExitState0Ready = ready;
	}
	if (!hudExitState1Ready) {
		initScreenState(&hudExitState1, 0, Deinit, Exit___dupe2, 0, 0);
		register int ready __asm__("$3") = 1;
		hudExitState1Ready = ready;
	}
	if (!hudExitState2Ready) {
		initScreenState(&hudExitState2, 0, Deinit, Exit___dupe2, 0, 0);
		register int ready __asm__("$3") = 1;
		hudExitState2Ready = ready;
	}
	if (!hudExitState3Ready) {
		initScreenState(&hudExitState3, 0, Deinit, Exit___dupe2, 0, 0);
		register int ready __asm__("$3") = 1;
		hudExitState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, hudExitStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(GuiHud_SetGamePanels) void GuiHud_SetGamePanels(void)
{
	int mask;
	if (g_gameType == 1)
		mask = 0x133;
	else {
		mask = 0x37;
		if (g_gameType == 0 && g_gameRules == 1)
			mask = 0x3f;
	}
	for (int i = 0; i < *gNumLocalHeroes; ++i)
		players[i].iPanels = mask;
}

extern "C" GAME_SECTION(GuiHud_Init) void GuiHud_Init(void)
{
	FastMemSet(players, 0, sizeof(players));
	FastMemSet(&hud, 0, sizeof(hud));
	for (int i = 0; i < 11; ++i) {
		panels[i].Init();
	}
	GuiHud_SetGamePanels();
}

extern "C" GAME_SECTION(GuiHud_Start) void GuiHud_Start(int iPlayer)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(iPlayer);
	ResetState(&GetHudEnterState(iPlayer));
	StartThread(GetHudEnterState(iPlayer));
	SetCurrentCanvas(iTmp);
}

extern "C" GAME_SECTION(GuiHud_Stop) void GuiHud_Stop(int iPlayer)
{
	players[iPlayer].bExit = true;
}

extern "C" GAME_SECTION(Init) void Init(GuiState &rThis)
{
	int iPlayer = GetCurrentCanvas();
	GuiSupport_ShowCursors(iPlayer, 0);
	GuiSupport_ShowFrames(iPlayer, 0);
	GuiHud_ShowPlayer(iPlayer);
}

extern "C" GAME_SECTION(Enter) void Enter(GuiState &rThis)
{
	SwapTo(GetHudState(GetCurrentCanvas()));
	ExitState(&rThis);
}

extern "C" GAME_SECTION(GuiHud_CanEnterMenu) bool GuiHud_CanEnterMenu(int iPlayer)
{
	register u8 result __asm__("$3") = !gameMode && GuiMain_TakesInput(iPlayer, 0);
	return result;
}

extern "C" GAME_SECTION(GuiHud_WantsToEnterMenu) bool GuiHud_WantsToEnterMenu(int iPlayer)
{
	PAD *pad = GB_GetLocalHeroFromSlot(iPlayer)->pPad;
	return (pad->hudBitsOn & 0x800) || (g_gameType != 1 && pad->disconnected == 1);
}

extern "C" GAME_SECTION(Update___dupe56) void Update___dupe56(GuiState &rThis)
{
	int iPlayer = GetCurrentCanvas();
	GuiHud_PlayerData_s *pData = &players[iPlayer];
	if (!iPlayer && fastTrans > 0)
		fastTrans--;
	if (GuiHud_CanEnterMenu(iPlayer) && GuiHud_WantsToEnterMenu(iPlayer)) {
		if (g_gameType == 1) {
			GuiMenu_GoToScreen(iPlayer, 1);
			GuiMain_PushState(iPlayer, 2);
		} else if (g_gameType || g_gameRules != 1 || GuiHud_CanEnterMenu(!iPlayer)) {
			GuiMenu_GoToScreen(0, 1);
			GuiMain_PushState(0, 2);
		}
	}
	if (pData->bExit) {
		GuiHud_HidePlayer(iPlayer);
		SwapTo(GetHudExitState(iPlayer));
		ExitState(&rThis);
		pData->bExit = false;
	} else if ((pData->iOpenPanels & ~pData->iClosingPanels) != pData->iPanels) {
		int changes = pData->iOpenPanels ^ pData->iPanels;
		for (int i = 0; i < 11; ++i) {
			int bit = 1 << i;
			if (changes & bit) {
				if (pData->iPanels & bit) {
					pData->iOpenPanels |= bit;
					panels[i].Show(iPlayer);
				} else if (!(pData->iClosingPanels & bit)) {
					pData->iClosingPanels |= bit;
					panels[i].Hide(iPlayer);
				}
			}
		}
	}
}

extern "C" GAME_SECTION(Exit___dupe2) void Exit___dupe2(GuiState &rThis)
{
	int iPlayer = GetCurrentCanvas();
	GuiHud_PlayerData_s *pData = &players[iPlayer];
	if (!pData->iOpenPanels) {
		GuiMain_StartNextState(iPlayer);
		ExitState(&rThis);
	}
}

extern "C" GAME_SECTION(Deinit) void Deinit(GuiState &rThis)
{
}

extern "C" GAME_SECTION(GuiHud_SetPanelVisibility) void GuiHud_SetPanelVisibility(int iPlayer, int iPanels, bool bValue)
{
	GuiHud_PlayerData_s *pData = &players[iPlayer];
	if (bValue)
		pData->iPanels |= iPanels;
	else
		pData->iPanels &= ~iPanels;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_0049A6A8,
	"\tand $2, $3, $2\n"
	"\tnop\n");

extern "C" GAME_SECTION(GuiHud_PanelClosed) void GuiHud_PanelClosed(int iPlayer, int iPanel)
{
	GuiHud_PlayerData_s *pData = &players[iPlayer];
	pData->iOpenPanels &= ~iPanel;
	pData->iClosingPanels &= ~iPanel;
}

extern "C" GAME_SECTION(GuiHud_Lerp) bool GuiHud_Lerp(float &fLerp, float fTarget)
{
	if (fastTrans) {
		if (fLerp == fTarget)
			return false;
		fLerp = fTarget;
		return true;
	}
	return SlideDelt(fLerp, fTarget, 0.0f, 0.1f) != 0.0f;
}

extern "C" GAME_SECTION(GuiHud_ShowPlayer) void GuiHud_ShowPlayer(int iPlayer)
{
	GuiHud_PlayerData_s *pData = &players[iPlayer];
	if (!pData->bShown) {
		pData->bShown = true;
		for (int i = 0; i < 11; ++i) {
			if ((pData->iPanels & (1 << i)))
				panels[i].Show(iPlayer);
		}
		pData->iOpenPanels = pData->iPanels;
		pData->iClosingPanels = 0;
	}
}

extern "C" GAME_SECTION(GuiHud_HidePlayer) void GuiHud_HidePlayer(int iPlayer)
{
	GuiHud_PlayerData_s *pData = &players[iPlayer];
	if (pData->bShown) {
		pData->bShown = false;
		for (int i = 0; i < 11; ++i) {
			if ((pData->iOpenPanels & (1 << i)) && !(pData->iClosingPanels & (1 << i)))
				panels[i].Hide(iPlayer);
		}
		pData->iClosingPanels = pData->iOpenPanels;
	}
}
