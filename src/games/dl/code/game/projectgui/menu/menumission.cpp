#include "common.h"
#include "game_section.h"
#include "menucallbacks.h"
#include "menumission.h"
#include "missionfunc.h"
#include "stats.h"
#include "gameglobals.h"
extern char standingPoints[24] __asm__("D_0030A630");
extern char standingBolts[24] __asm__("D_0030A648");
extern char rewardPoints[48] __asm__("D_0030A690");
extern char rewardBolts[48] __asm__("D_0030A6C0");
extern char badgeFormat[] __asm__("D_21F918");
extern int rewardIcons[2] __asm__("D_21F920");
char badge0[8] __asm__("D_221800") GAME_GP_DATA = {};
char badge1[8] __asm__("D_221808") GAME_GP_DATA = {};
char badge2[8] __asm__("D_221810") GAME_GP_DATA = {};
char badge3[8] __asm__("D_221818") GAME_GP_DATA = {};
extern "C" {
	extern _HeroSave HeroSave;
	ST_MissionRewardData *ST_GetMissionRewardData___dupe2(ST_RewardType, int);
	int ST_GetMissionRewards(ST_MissionRewardData *, int, int, bool);
	void GuiMain_SetupReward(ST_MissionRewardData *);
	void GuiMain_PrintCommaNumber(char *, int, bool);
	int MF_AllocatePointReward(int, int);
	int MF_AllocateMissionBoltReward(int, int);
	int sprintf(char *, const char *, ...);
}
typedef struct missionTravel {
	/* 0x00 */ void (*start)(int, int, int);
	/* 0x04 */ void *unknown;
	/* 0x08 */ int (*available)();
} missionTravel_t;

extern "C" {
	void GuiMain_GoToState(int, int);
	void GuiMenu_StartNextScreen(int);
	void GuiSupport_DetachCursor(int, int, int, bool);
	void MenuMission_ClearWidgets();
	void MenuMission_HandleMissionStarCount(ctlListItem_t *, int, int);
	void MenuMission_ChangeMissionCMD(void *);
	void Help_KillMenuMessage();
	extern int g_gameType;
	extern int g_gameRules;
	void *MobyGetInterface___dupe2(int, int, int);
	void SwitchToLevel(int, int, int);
	void MF_SetupSwitchMissionIndex(int);
	char *msg_string(int);
	void FUN_0049e790(int, char *, void (*)(void *), int, int, bool, float, bool);
}

#include "guber/LevelBox.h"
extern char missionTitle[48] __asm__("D_0030A660");
extern char missionFormat[] __asm__("D_21F900");
extern wadinfo g_wad __asm__("D_001C2040");
extern char helpText[48] __asm__("D_0030A600");
extern char helpFormat[] __asm__("D_21F908");
extern "C" {
	void MenuMission_SetupStanding();
	ST_MissionRewardData *ST_GetMissionRewardData(int);
	void Create___dupe3(int *, int, int);
	DataSourceImageBuffer *PIB_GetImage(fileblock *, int);
}
extern missionEntry_t entries[] __asm__("D_0030AC28");
extern "C" {
	bool MF_IsMissionIndexVisibleToMenu(int, int);
	int MenuMission_GetMissionFocus();
	int MenuMission_GetStatusIcon(missionEntry_t *, int);
	u32 MenuMission_GetStatusColor(missionEntry_t *, int);
}

extern missionPlayer_t players[1] __asm__("D_0030A6F0");
extern int screen __asm__("MenuMission_Screen");
extern "C" {
	u8 g_missionsToSkillsScreen GAME_GP_DATA = 0;
	extern u8 g_fromOtherScreen;
	extern u8 g_fromPlanetScreen;
	extern u8 g_fromMissionScreen;
	extern int mf_activeMissionIndex;
	extern int Level;
	extern int g_planetIndex;
	void GuiMenu_PushScreen(int, int);
	void GuiMenu_GoToScreen(int, int);
	void GuiSupport_ShowFrames(int, int);
	void GuiSupport_ShowCursors(int, int);
	void GuiSupport_SetCursorTarget(int, int, float, float, float, float, int);
	void GuiSupport_SetFrameTarget___dupe2(int, int, int);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	void PIB_DropImage(DataSourceImageBuffer *);
	int GuiMain_GetMenuCommand(int);
	u32 GuiMain_GetTeamColor(int, int);
	int Element(int *, int);
	void MenuMission_UpdateMissionCB(CtlList *, ctlListItem_t *, int);
	bool MenuMission_ValidItem(int);
	void MenuMission_CreateWidgets();
	void MenuMission_HandleVO();
	void MenuMission_HandleInput();
	void MenuMission_HandleSelection();
	void MenuMission_HandleSkillsButton();
	void MenuMission_AdvanceMission(bool);
	void MenuMission_UpdateMissions();
	void MenuMission_UpdateMission();
	void MenuMission_UpdateCursor();
	void MenuMission_Cancel();
	void MenuMission_SystemCancel();
	void MenuMission_ChangeMission();
	int MenuMission_TestForCurrentMission();
	int MenuMission_TestForIncompleteMission();
	int MenuMission_TestForNewMission();
	int FastDecTimer(int *);
	void Screen_FadeOut(float);
}


extern "C" bool Help_QueueMenuMessage(short, short);
extern u32 missionFlags[] __asm__("D_171C14");


extern "C" {
	void Init___dupe17(GuiState &);
	void Deinit___dupe16(GuiState &);
	void Update___dupe77(GuiState &);
	extern GuiState menuMissionState0 __asm__("D_0030A5A0");
	int menuMissionState0Ready __asm__("D_2217EC") GAME_GP_DATA = 0;
	extern GuiState menuMissionState1 __asm__("D_0030A5B8");
	int menuMissionState1Ready __asm__("D_2217F0") GAME_GP_DATA = 0;
	extern GuiState menuMissionState2 __asm__("D_0030A5D0");
	int menuMissionState2Ready __asm__("D_2217F4") GAME_GP_DATA = 0;
	extern GuiState menuMissionState3 __asm__("D_0030A5E8");
	int menuMissionState3Ready __asm__("D_2217F8") GAME_GP_DATA = 0;
	extern GuiState *menuMissionStateTable[4] __asm__("D_21F8F0");
}

extern "C" GAME_SECTION(GetMenuMissionState) GuiState &GetMenuMissionState(int index)
{
	if (!menuMissionState0Ready) {
		initScreenState(&menuMissionState0, Init___dupe17, Deinit___dupe16, Update___dupe77, 0, 0);
		register int ready __asm__("$3") = 1;
		menuMissionState0Ready = ready;
	}
	if (!menuMissionState1Ready) {
		initScreenState(&menuMissionState1, Init___dupe17, Deinit___dupe16, Update___dupe77, 0, 0);
		register int ready __asm__("$3") = 1;
		menuMissionState1Ready = ready;
	}
	if (!menuMissionState2Ready) {
		initScreenState(&menuMissionState2, Init___dupe17, Deinit___dupe16, Update___dupe77, 0, 0);
		register int ready __asm__("$3") = 1;
		menuMissionState2Ready = ready;
	}
	if (!menuMissionState3Ready) {
		initScreenState(&menuMissionState3, Init___dupe17, Deinit___dupe16, Update___dupe77, 0, 0);
		register int ready __asm__("$3") = 1;
		menuMissionState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuMissionStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(MenuMission_Init) void MenuMission_Init()
{
	FastMemSet(players, 0, sizeof(players));
}

extern "C" GAME_SECTION(MenuMission_Start) void MenuMission_Start(int player)
{
	int old = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuMissionState(player));
	StartThread___dupe3(GetMenuMissionState(player));
	SetCurrentCanvas(old);
	if (!g_missionsToSkillsScreen)
		GuiMain_PlaySound(5);
	else
		g_missionsToSkillsScreen = false;
	if (mf_activeMissionIndex == -1 && !g_fromPlanetScreen)
		g_fromMissionScreen = true;
}

extern "C" GAME_SECTION(MenuMission_Stop) void MenuMission_Stop(int player)
{
	players[player].state = 2;
	if (!g_missionsToSkillsScreen) {
		if (g_fromPlanetScreen)
			GuiMain_PlaySound(8);
		else
			GuiMain_PlaySound(6);
	}
}

extern "C" GAME_SECTION(Init___dupe17) void Init___dupe17(GuiState &)
{
	int player = GetCurrentCanvas();
	missionPlayer_t &data = players[player];
	MenuMission_CreateWidgets();
	CtlList *list = &data.list;
	list->Create(data.items, 50, MenuMission_UpdateMissionCB, 48, 1);
	AddFrameToContainer(screen, list->m_iHandle);
	list->SetValidator(MenuMission_ValidItem);
	list->SetTarget(Element(&screen, 14), true);
	list->SetShown(true);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&screen, 15));
	GuiSupport_ShowFrames(player, 1);
	int container = screen;
	GuiSupport_AttachCursor(player, 0, container, Element(&screen, 15), false);
	GuiSupport_ShowCursors(player, 1);
	data.state = 0;
	data.updates = 7;
	data.change = false;
	data.timer = 0;
}

extern "C" GAME_SECTION(Deinit___dupe16) void Deinit___dupe16(GuiState &)
{
	Help_KillMenuMessage();
	int player = GetCurrentCanvas();
	missionPlayer_t &data = players[player];
	data.updates = 0;
	GuiSupport_DetachCursor(player, 0, screen, false);
	MenuMission_ClearWidgets();
	if (data.change) {
		CtlList *list = &data.list;
		int focus = list->m_iFocus;
		int level = ConvertToLevelIndex(g_planetIndex);
		if (!g_gameType) {
			register int rules __asm__("$2") = g_gameRules;
			if (rules == 1)
				level += 20;
		}
		int mission = ((missionEntry_t *)missionEntryAt(list, focus)->pData)->index;
		if (Level != level) {
			missionTravel_t *travel = (missionTravel_t *)MobyGetInterface___dupe2(0x208a, 0, 20);
			if (!travel)
				travel = (missionTravel_t *)MobyGetInterface___dupe2(0x2766, 0, 20);
			if (travel && travel->start && travel->available && travel->available())
				travel->start(level, mission, 1);
			else
				SwitchToLevel(level, 1, mission);
		} else {
			MF_SetupSwitchMissionIndex(mission);
		}
		GuiMain_GoToState(player, 0);
	} else {
		GuiMenu_StartNextScreen(player);
	}
}

extern "C" GAME_SECTION(Update___dupe77) void Update___dupe77(GuiState &state)
{
	missionPlayer_t &data = players[GetCurrentCanvas()];
	switch (data.state) {
	case 0:
		data.state = 1;
		break;
	case 1:
		MenuMission_HandleVO();
		MenuMission_HandleInput();
		break;
	case 2:
		if (FastDecTimer(&data.timer))
			ExitState(&state);
		else {
			Screen_FadeOut(0.05f);
			float alpha = (data.timer - 10.0f) / 20.0f;
			alpha = (alpha <? 1.0f) >? 0.0f;
			SetAlpha(screen, alpha);
		}
		break;
	}
	if (data.updates & 2)
		MenuMission_UpdateMissions();
	if (data.updates & 1)
		MenuMission_UpdateMission();
	data.list.Update();
	if (data.updates & 4)
		MenuMission_UpdateCursor();
}

extern "C" GAME_SECTION(MenuMission_HandleVO) void MenuMission_HandleVO()
{
	if (missionBit(mf_levelStats[3].status, 3)) {
		Help_QueueMenuMessage(0x294f, 0x2c6);
		Help_QueueMenuMessage(0x2f98, 0x66e);
	}
	if (missionBit(mf_levelStats[13].status, 3) && Level != 15) {
		Help_QueueMenuMessage(0x3310, 0x75b);
		u32 flagged = missionFlags[0] & 0x20000000;
		if (flagged)
			Help_QueueMenuMessage(0x2962, 0x2d9);
	}
	if (missionBit(mf_levelStats[1].status, 3))
		Help_QueueMenuMessage(0x2f97, 0x66d);
	if (missionBit(mf_levelStats[13].status, 1) && !missionBit(mf_levelStats[13].status, 3))
		Help_QueueMenuMessage(0x3379, 0x7c4);
	if (missionBit(mf_levelStats[10].status, 1) && !missionBit(mf_levelStats[10].status, 3))
		Help_QueueMenuMessage(0x333c, 0x787);
	if (missionBit(mf_levelStats[6].status, 1) && !missionBit(mf_levelStats[6].status, 3))
		Help_QueueMenuMessage(0x2f37, 0x61a);
	if (missionBit(mf_levelStats[5].status, 1) && !missionBit(mf_levelStats[5].status, 3))
		Help_QueueMenuMessage(0x2f34, 0x618);
	if (missionBit(mf_levelStats[4].status, 1) && !missionBit(mf_levelStats[4].status, 3))
		Help_QueueMenuMessage(0x2f30, 0x614);
	if (missionBit(mf_levelStats[3].status, 1) && !missionBit(mf_levelStats[3].status, 3))
		Help_QueueMenuMessage(0x2f33, 0x617);
	if (HeroSave.points >= 15000 && HeroSave.greenBadges >= 4)
		Help_QueueMenuMessage(0x2f43, 0x625);
	if (HeroSave.points >= 50000 && HeroSave.blueBadges >= 2)
		Help_QueueMenuMessage(0x2f4a, 0x62c);
	if (HeroSave.points >= 100000 && HeroSave.goldBadges >= 2)
		Help_QueueMenuMessage(0x2fa2, 0x677);
	if (HeroSave.points >= 150000 && HeroSave.blackBadges >= 2)
		Help_QueueMenuMessage(0x2f91, 0x667);
}

extern "C" GAME_SECTION(MenuMission_HandleInput) void MenuMission_HandleInput()
{
	bool next = true;
	switch (GuiMain_GetMenuCommand(6)) {
	case 2:
		MenuMission_Cancel();
		break;
	case 5:
		next = false;
	case 6:
		MenuMission_AdvanceMission(next);
		break;
	case 1:
		MenuMission_HandleSelection();
		break;
	case 4:
		MenuMission_HandleSkillsButton();
		break;
	case 13:
		MenuMission_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuMission_HandleSelection) void MenuMission_HandleSelection()
{
	int player = GetCurrentCanvas();
	missionPlayer_t &data = players[player];
	CtlList *list = &data.list;
	if (list->m_iCount > 0) {
		missionEntry_t *entry = (missionEntry_t *)missionEntryAt(list)->pData;
		if (!entry->locked) {
			MissionDef *mission = GetMissionDef(ConvertMissionIndex(ConvertToLevelIndex(g_planetIndex), entry->index));
			bool change = mf_activeMissionIndex != entry->index;
			if (ConvertToLevelIndex(mission->level_id) != Level % 20) {
				GuiMain_PlaySound(7);
				FUN_0049e790(player, msg_string(0x3056), MenuMission_ChangeMissionCMD, 3, 0, false, -1.0f, false);
			} else if (change) {
				if (mf_activeMissionIndex == -1) {
					MenuMission_ChangeMission();
				} else {
					GuiMain_PlaySound(7);
					FUN_0049e790(player, msg_string(0x3057), MenuMission_ChangeMissionCMD, 3, 0, false, -1.0f, false);
				}
			} else {
				GuiMain_PlaySound(7);
				FUN_0049e790(player, msg_string(0x305b), MenuMission_ChangeMissionCMD, 3, 0, false, -1.0f, false);
			}
		} else {
			GuiMain_PlaySound(4);
		}
	}
}

extern "C" GAME_SECTION(MenuMission_ChangeMissionCMD) void MenuMission_ChangeMissionCMD(void *ok)
{
	if (ok) {
		GuiMain_PlaySound(14);
		MenuMission_ChangeMission();
	} else {
		GuiMain_PlaySound(12);
	}
}

extern "C" GAME_SECTION(MenuMission_ChangeMission) void MenuMission_ChangeMission()
{
	int player = GetCurrentCanvas();
	missionPlayer_t &data = players[player];
	GuiMain_SetMainMenuSoundFlag();
	g_fromMissionScreen = false;
	g_fromOtherScreen = false;
	g_fromPlanetScreen = false;
	GuiSupport_ShowFrames(player, 0);
	GuiSupport_ShowCursors(player, 0);
	data.timer = 30;
	data.change = true;
	GuiMenu_GoToScreen(player, 0);
}

extern "C" GAME_SECTION(MenuMission_AdvanceMission) void MenuMission_AdvanceMission(bool next)
{
	missionPlayer_t &data = players[GetCurrentCanvas()];
	CtlList *list;
	if (next) {
		list = &data.list;
		list->FocusNext();
	} else {
		list = &data.list;
		list->FocusPrev();
	}
	if (list->m_iCount > 1)
		GuiMain_PlaySound(10);
	else
		GuiMain_PlaySound(4);
	data.updates |= 5;
}

extern "C" GAME_SECTION(MenuMission_HandleSkillsButton) void MenuMission_HandleSkillsButton()
{
	if ((g_fromPlanetScreen || Level != 15) && Level != 35) {
		int player = GetCurrentCanvas();
		g_fromOtherScreen = true;
		g_fromMissionScreen = true;
		g_missionsToSkillsScreen = true;
		GuiMenu_PushScreen(player, 21);
	}
}

extern "C" GAME_SECTION(MenuMission_UpdateCursor) void MenuMission_UpdateCursor()
{
	int player = GetCurrentCanvas();
	missionPlayer_t &data = players[player];
	float x, y, w, h;
	data.list.GetFocusRect(x, y, w, h);
	GuiSupport_SetCursorTarget(player, 0, x, y, w, h, false);
	data.updates &= ~4;
}

extern "C" GAME_SECTION(MenuMission_Cancel) void MenuMission_Cancel()
{
	int player = GetCurrentCanvas();
	if (mf_activeMissionIndex == -1 && !g_fromPlanetScreen) {
		g_fromOtherScreen = true;
		GuiMenu_PushScreen(player, 3);
	} else if (!g_fromPlanetScreen) {
		g_fromMissionScreen = false;
		g_fromOtherScreen = false;
		GuiMenu_PopScreen(player);
	} else {
		g_fromMissionScreen = true;
		GuiMenu_PopScreen(player);
	}
}

extern "C" GAME_SECTION(MenuMission_SystemCancel) void MenuMission_SystemCancel()
{
	int player = GetCurrentCanvas();
	if (mf_activeMissionIndex != -1) {
		GuiMain_SetMainMenuSoundFlag();
		g_fromOtherScreen = false;
		g_fromMissionScreen = false;
		g_fromPlanetScreen = false;
		GuiMenu_CloseMenu(player, -1);
	}
}

extern "C" GAME_SECTION(MenuMission_CreateWidgets) void MenuMission_CreateWidgets()
{
	missionPlayer_t &data = players[GetCurrentCanvas()];
	Create___dupe3(&screen, 47, -1);
	SetCanvasLayer(15, screen);
	SetText(Element(&screen, 44), helpText);
	if ((!g_fromPlanetScreen && Level == 15) || Level == 35)
		sprintf(helpText, missionFormat, msg_string(0x234f), msg_string(0x2350));
	else
		sprintf(helpText, helpFormat, msg_string(0x2ee9), msg_string(0x234f), msg_string(0x2350));
	SetColor(Element(&screen, 44), 0x80808080);
	SetText(Element(&screen, 33), msg_string(0x3009));
	SetText(Element(&screen, 31), msg_string(0x300a));
	SetText(Element(&screen, 34), msg_string(0x300b));
	SetText(Element(&screen, 29), msg_string(0x305a));
	SetColor(Element(&screen, 34), 0x80808080);
	SetColor(Element(&screen, 29), 0x80808080);
	SetVisibility(Element(&screen, 16), false);
	SetVisibility(Element(&screen, 17), false);
	SetVisibility(Element(&screen, 18), false);
	SetText(Element(&screen, 43), msg_string(0x300c));
	SetText(Element(&screen, 35), msg_string(0x300d));
	SetText(Element(&screen, 39), msg_string(0x2f07));
	SetText(Element(&screen, 37), msg_string(0x2f08));
	SetText(Element(&screen, 46), msg_string(0x174));
	SetColor(Element(&screen, 43), 0x80808080);
	SetColor(Element(&screen, 39), 0x80808080);
	SetColor(Element(&screen, 37), 0x80808080);
	SetColor(Element(&screen, 35), 0x80808080);
	SetColor(Element(&screen, 46), 0x80808080);
	ST_MissionRewardData *reward = ST_GetMissionRewardData(7);
	SetTexture(Element(&screen, 19), reward->iIcon);
	SetColor(Element(&screen, 19), reward->iColor);
	reward = ST_GetMissionRewardData(8);
	SetTexture(Element(&screen, 20), reward->iIcon);
	SetColor(Element(&screen, 20), reward->iColor);
	reward = ST_GetMissionRewardData(9);
	SetTexture(Element(&screen, 21), reward->iIcon);
	SetColor(Element(&screen, 21), reward->iColor);
	reward = ST_GetMissionRewardData(10);
	SetTexture(Element(&screen, 22), reward->iIcon);
	SetColor(Element(&screen, 22), reward->iColor);
	SetTextAreaAutoScrollControl(Element(&screen, 48), true, true, true, false, false, false, false, 0);
	SetDropShadow(Element(&screen, 48), true);
	SetTextAreaScrollSpeeds(Element(&screen, 48), 0.00031f, 180, 10);
	MenuMission_SetupStanding();
	SetVisibility(Element(&screen, 48), false);
	SetVisibility(Element(&screen, 40), false);
	SetVisibility(Element(&screen, 32), false);
	data.top = PIB_GetImage(&g_wad.hud.gui_plates[5], -1);
	SetTexture(Element(&screen, 12), 1);
	SetRectangleDataSource(Element(&screen, 12), *data.top);
	data.bottom = PIB_GetImage(&g_wad.hud.gui_plates[4], -1);
	SetTexture(Element(&screen, 13), 1);
	SetRectangleDataSource(Element(&screen, 13), *data.bottom);
	SetText(Element(&screen, 52), msg_string(0x350f));
	SetText(Element(&screen, 53), msg_string(0x350e));
}

extern "C" GAME_SECTION(MenuMission_SetupStanding) void MenuMission_SetupStanding()
{
	GuiMain_PrintCommaNumber(standingPoints, HeroSave.points, 0);
	GuiMain_PrintCommaNumber(standingBolts, HeroSave.bolts, 0);
	SetText(Element(&screen, 38), standingPoints);
	SetText(Element(&screen, 36), standingBolts);
	SetColor(Element(&screen, 38), 0x80808080);
	SetColor(Element(&screen, 36), 0x80808080);
	int armor = ST_GetMissionRewardData___dupe2(ST_RWRD_ARMOR, HeroSave.progressionArmorLevel)->iName;
	SetText(Element(&screen, 42), msg_string(armor));
	SetColor(Element(&screen, 42), 0x80808080);
	sprintf(badge0, badgeFormat, HeroSave.greenBadges);
	sprintf(badge1, badgeFormat, HeroSave.blueBadges);
	sprintf(badge2, badgeFormat, HeroSave.goldBadges);
	sprintf(badge3, badgeFormat, HeroSave.blackBadges);
	SetText(Element(&screen, 24), badge0);
	SetText(Element(&screen, 25), badge1);
	SetText(Element(&screen, 26), badge2);
	SetText(Element(&screen, 27), badge3);
	SetColor(Element(&screen, 24), 0x80d0d0d0);
	SetColor(Element(&screen, 25), 0x80d0d0d0);
	SetColor(Element(&screen, 26), 0x80d0d0d0);
	SetColor(Element(&screen, 27), 0x80d0d0d0);
}

// MenuMission_UpdateMissions is in menumissionList.cpp.

extern "C" GAME_SECTION(MenuMission_GetMissionFocus) int MenuMission_GetMissionFocus()
{
	int focus = -1;
	if (Level == ConvertToLevelIndex(g_planetIndex))
		focus = MenuMission_TestForCurrentMission();
	if (focus == -1)
		focus = MenuMission_TestForIncompleteMission();
	if (focus == -1)
		focus = MenuMission_TestForCurrentMission();
	if (focus == -1)
		focus = MenuMission_TestForNewMission();
	return focus == -1 ? 0 : focus;
}

extern "C" GAME_SECTION(MenuMission_TestForCurrentMission) int MenuMission_TestForCurrentMission()
{
	missionPlayer_t &data = players[GetCurrentCanvas()];
	int active = mf_activeMissionIndex;
	int focus = -1;
	bool searching = true;
	if (active != -1) {
		for (int i = 0; i < missionCount(&data.list); ++i) {
			if (searching) {
				missionEntry_t *entry = (missionEntry_t *)missionEntryAt(&data.list, i)->pData;
				if (entry->type != 1 && entry->index == active) {
					focus = i;
					searching = false;
				}
			}
		}
	}
	return focus;
}

extern "C" GAME_SECTION(MenuMission_TestForIncompleteMission) int MenuMission_TestForIncompleteMission()
{
	missionPlayer_t &data = players[GetCurrentCanvas()];
	int focus = -1;
	for (int i = 0; i < missionCount(&data.list); ++i) {
		if (focus == -1) {
			missionEntry_t *entry = (missionEntry_t *)missionEntryAt(&data.list, i)->pData;
			if (entry->type != 1 && !entry->complete)
				focus = i;
		}
	}
	return focus;
}

extern "C" GAME_SECTION(MenuMission_TestForNewMission) int MenuMission_TestForNewMission()
{
	missionPlayer_t &data = players[GetCurrentCanvas()];
	int focus = -1;
	for (int i = 0; i < missionCount(&data.list); ++i) {
		if (focus == -1) {
			missionEntry_t *entry = (missionEntry_t *)missionEntryAt(&data.list, i)->pData;
			if (entry->type != 1 && entry->isNew)
				focus = i;
		}
	}
	return focus;
}

extern "C" GAME_SECTION(MenuMission_UpdateMissionCB) void MenuMission_UpdateMissionCB(CtlList *list, ctlListItem_t *item, int index)
{
	missionEntry_t *entry = (missionEntry_t *)item->pData;
	bool complete = false;
	int difficulty = 0;
	if (entry->type == 1) {
		SetText(Panel_Element(&item->pnlItem, 9), msg_string(entry->title));
		SetVisibility(Panel_Element(&item->pnlItem, 9), true);
		SetVisibility(Panel_Element(&item->pnlItem, 3), false);
		SetVisibility(Panel_Element(&item->pnlItem, 2), false);
	} else {
		int level = ConvertToLevelIndex(g_planetIndex);
		MissionDef *mission = GetMissionDef(ConvertMissionIndex(level, entry->index));
		SetText(Panel_Element(&item->pnlItem, 3), msg_string(mission->name_tag));
		MF_MissionSave *stat = MF_GetMissionStat(level, entry->index);
		complete = stat->completes != 0;
		if (complete)
			difficulty = stat->difficulty;
	}
	if (index == list->m_iFocus)
		SetColor(Panel_Element(&item->pnlItem, 3), 0x80d0d0d0);
	else
		SetColor(Panel_Element(&item->pnlItem, 3), 0x80808080);
	MenuMission_HandleMissionStarCount(item, complete, difficulty);
}

extern "C" GAME_SECTION(MenuMission_ValidItem) bool MenuMission_ValidItem(int index)
{
	missionPlayer_t &data = players[GetCurrentCanvas()];
	CtlList *list = &data.list;
	return ((missionEntry_t *)missionEntryAt(list, index)->pData)->type != 1;
}

extern "C" GAME_SECTION(MenuMission_HandleMissionStarCount) void MenuMission_HandleMissionStarCount(ctlListItem_t *item, int complete, int difficulty)
{
	SetTexture(Panel_Element(&item->pnlItem, 8), 0x7546);
	SetTexture(Panel_Element(&item->pnlItem, 7), 0x7546);
	SetTexture(Panel_Element(&item->pnlItem, 6), 0x7546);
	SetTexture(Panel_Element(&item->pnlItem, 5), 0x7546);
	SetTexture(Panel_Element(&item->pnlItem, 4), 0x7546);
	SetVisibility(Panel_Element(&item->pnlItem, 8), false);
	SetVisibility(Panel_Element(&item->pnlItem, 7), false);
	SetVisibility(Panel_Element(&item->pnlItem, 6), false);
	SetVisibility(Panel_Element(&item->pnlItem, 5), false);
	SetVisibility(Panel_Element(&item->pnlItem, 4), false);
	if (complete) {
		switch (difficulty) {
		case 5:
			SetVisibility(Panel_Element(&item->pnlItem, 4), true);
			// Fall through.
		case 4:
			SetVisibility(Panel_Element(&item->pnlItem, 5), true);
			// Fall through.
		case 3:
			SetVisibility(Panel_Element(&item->pnlItem, 6), true);
			// Fall through.
		case 2:
			SetVisibility(Panel_Element(&item->pnlItem, 7), true);
			// Fall through.
		case 1:
			SetVisibility(Panel_Element(&item->pnlItem, 8), true);
		}
	}
}

extern "C" GAME_SECTION(MenuMission_GetStatusIcon) int MenuMission_GetStatusIcon(missionEntry_t *entry, int current)
{
	if (entry->locked)
		return 0x754b;
	if (current)
		return 0x756e;
	if (!entry->isNew)
		return entry->complete ? 0x754a : 0;
	return 0x7546;
}

extern "C" GAME_SECTION(MenuMission_GetStatusColor) u32 MenuMission_GetStatusColor(missionEntry_t *entry, int current)
{
	if (entry->locked)
		return 0x80808080;
	if (current)
		return 0x80d0d0d0;
	if (!entry->isNew)
		return !entry->complete ? 0x80808080 : 0x80d0d0d0;
	return GuiMain_GetTeamColor(4, 3);
}

extern "C" GAME_SECTION(MenuMission_UpdateMission) void MenuMission_UpdateMission()
{
	missionPlayer_t &data = players[GetCurrentCanvas()];
	CtlList *list = &data.list;
	if (list->m_iCount > 0) {
		missionEntry_t *entry = (missionEntry_t *)missionEntryAt(list)->pData;
		if (entry) {
			int level = ConvertToLevelIndex(g_planetIndex);
			MissionDef *mission = GetMissionDef(ConvertMissionIndex(level, entry->index));
			SetText(Element(&screen, 48), msg_string(mission->desc_tag));
			SetVisibility(Element(&screen, 48), true);
			int points = MF_AllocatePointReward(level, entry->index);
			int bolts = MF_AllocateMissionBoltReward(level, entry->index);
			GuiMain_PrintCommaNumber(rewardPoints, points, 0);
			GuiMain_PrintCommaNumber(rewardBolts, bolts, 0);
			SetText(Element(&screen, 40), rewardPoints);
			SetText(Element(&screen, 32), rewardBolts);
			SetText(Element(&screen, 49), msg_string(0x300f));
			SetText(Element(&screen, 50), msg_string(0x3010));
			SetVisibility(Element(&screen, 40), true);
			SetVisibility(Element(&screen, 32), true);
			ST_MissionRewardData rewards[2];
			int count = ST_GetMissionRewards(rewards, level, entry->index, false);
			for (int i = 0; i < 2; ++i) {
				GuiMain_SetupReward(&rewards[i]);
				SetVisibility(Element(&screen, rewardIcons[i]), i < count);
				SetTexture(Element(&screen, rewardIcons[i]), rewards[i].iIcon);
				SetColor(Element(&screen, rewardIcons[i]), rewards[i].iColor);
			}
		}
	}
	data.updates |= 4;
	data.updates &= ~1;
}

extern "C" GAME_SECTION(MenuMission_ClearWidgets) void MenuMission_ClearWidgets()
{
	missionPlayer_t &data = players[GetCurrentCanvas()];
	ClearCanvasLayer(15);
	PIB_DropImage(data.top);
	data.top = 0;
	PIB_DropImage(data.bottom);
	data.bottom = 0;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004BD460,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
