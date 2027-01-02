#include "common.h"
#include "types.h"
#include "game_section.h"
#include "menuplanet.h"
#include "gameglobals.h"
#include "loaders.h"
#include "stats.h"
extern char arenaCurrentPoints[24] __asm__("D_0030B268");
extern char arenaNeededPoints[24] __asm__("D_0030B280");
extern char arenaCurrentPointText[48] __asm__("D_0030B208");
extern char arenaNeededPointText[48] __asm__("D_0030B238");
extern char arenaCurrentBadgeText[48] __asm__("D_0030B298");
extern char arenaNeededBadgeText[48] __asm__("D_0030B2C8");
extern char arenaSkillText[48] __asm__("D_0030B2F8");
extern char arenaBonusText[48] __asm__("D_0030B328");
char arenaBonusCurrent[8] __asm__("D_221850") GAME_GP_DATA = {};
char arenaBonusTotal[8] __asm__("D_221858") GAME_GP_DATA = {};
extern char currentPoints[24] __asm__("D_0030B118");
extern char neededPoints[24] __asm__("D_0030B130");
extern char currentPointText[48] __asm__("D_0030B0B8");
extern char neededPointText[48] __asm__("D_0030B0E8");
extern char currentBadgeText[48] __asm__("D_0030B148");
extern char neededBadgeText[48] __asm__("D_0030B178");
extern char skillText[48] __asm__("D_0030B1A8");
extern char bonusText[48] __asm__("D_0030B1D8");
extern char badgeFormat[] __asm__("D_21F968");
extern char bonusFormat[] __asm__("D_21F970");
char bonusCurrent[8] __asm__("D_221840") GAME_GP_DATA = {};
char bonusTotal[8] __asm__("D_221848") GAME_GP_DATA = {};
extern "C" {
	void GuiMain_SetupReward(ST_MissionRewardData *);
	void GuiMain_PrintCommaNumber(char *, int, bool);
	int MenuPlanet_GetBadgesOfType(int);
	int ST_GetNumAcquiredSkillPoints___dupe2(int);
	int g_planetIndex GAME_GP_DATA = 0;
}
#include "../imagebuffer.h"
#include "guber/Hero.h"
#include "guber/GadgetBox.h"
#include "pad.h"
#include "menuweapon.h"

extern weaponMenuPlayer_t players[] __asm__("D_30B7F8");
extern const weaponMenuIcon_t weapons[] __asm__("D_3D2180");
extern const weaponMenuItem_t omegas[] __asm__("D_3D2298");
extern const weaponMenuItem_t pool[] __asm__("D_3D22E0");
extern const int poolLabels[] __asm__("D_3D2320");
u8 initScale __asm__("D_21F978") GAME_GP_DATA = 1;
float poolX __asm__("D_21F97C") GAME_GP_DATA = 0.0f;
float poolY __asm__("D_21F980") GAME_GP_DATA = 0.0f;
float smallX __asm__("D_21F984") GAME_GP_DATA = 0.0f;
float smallY __asm__("D_21F988") GAME_GP_DATA = 0.0f;
float labelX __asm__("D_21F98C") GAME_GP_DATA = 0.0f;
float labelY __asm__("D_21F990") GAME_GP_DATA = 0.0f;
extern "C" {
	extern int MenuWeapon_Screen;
	extern int MenuWeapon_Edit;
	extern int *gNumLocalHeroes GAME_GP_DATA;
	extern Hero *MyHero;
	extern Hero *g_Hero[10];
	Hero *GB_GetLocalHeroFromSlot(int);
	void MenuWeapon_CreateWidgets();
	int GuiMain_GetSlotWeapon(int);
	int GuiMain_GetCurrentGadget(int);
	u32 GuiMain_GetOmegaColor(int);
	void MenuWeapon_UpdateAlphaList();
	void MenuWeapon_DeselectButton();
	void MenuWeapon_SelectWeapon();
	void MenuWeapon_SelectButton();
	bool HasGadget(GadgetBox *, int);
	int GetActivePostFXMod(GadgetBox *, int);
	bool HasMod(GadgetBox *, int);
	modPostFXDef_t *GetModPostFXDefDirectly(int);
	int NumModTotal(GadgetBox *, int);
}
extern wadinfo g_wad __asm__("D_001C2040");
extern char planetHelp[] __asm__("D_0030B088");
extern char shortHelpFormat[] __asm__("D_21F950");
extern char longHelpFormat[] __asm__("D_21F958");
extern "C" {
	int sprintf(char *, const char *, ...);
	void Create___dupe3(int *, int, int);
	DataSourceImageBuffer *PIB_GetImage(fileblock *, int);
}
extern u32 missionFlags[] __asm__("D_171C14");
extern "C" {
	extern _HeroSave HeroSave;
	extern LevelChunkDef LevelChunk __asm__("LevelChunk");
	bool Help_QueueMenuMessage(short, short);
	void FUN_0049e790(int, char *, void (*)(void *), int, int, bool, float, bool);
	void MenuPlanet_ChangePlanetCMD(void *);
	void FUN_004bdd90();
}
static inline bool missionBit(int flags, int bit)
{
	return (flags >> bit) & 1;
}


extern "C" {
	int FastDecTimer(int *);
	void MenuPlanet_HandleVO();
	void MenuPlanet_HandleInput();
	void MenuPlanet_UpdatePlanets();
	void MenuPlanet_UpdatePlanet();
	void MenuPlanet_UpdateCursor();
	void Screen_FadeOut(float);
	void SetAlpha(int, float);
	void Update___dupe61(void *);
}

typedef struct planetTravel {
	/* 0x00 */ void (*start)(int, int, int);
	/* 0x04 */ u32 unknown;
	/* 0x08 */ int (*available)();
} planetTravel_t;

typedef struct planetArena {
	/* 0x00 */ u8 unknown[0x18];
	/* 0x18 */ void (*prepare)();
} planetArena_t;

extern "C" {
	void *MobyGetInterface___dupe2(int, int, int);
	void GuiMain_SetMainMenuSoundFlag();
	void MF_SetupSwitchMissionIndex(int);
	void SwitchToLevel(int, int, int);
	int FUN_004beea0(int);
}

static inline void travelToPlanet(int level, int mission)
{
	planetTravel_t *travel = (planetTravel_t *)MobyGetInterface___dupe2(0x208a, 0, 0x14);
	if (!travel)
		travel = (planetTravel_t *)MobyGetInterface___dupe2(0x2766, 0, 0x14);
	if (travel && travel->start && travel->available && travel->available())
		travel->start(level, mission, 1);
	else
		SwitchToLevel(level, 1, mission);
}

static inline void changeTournament(int mission)
{
	planetArena_t *arena = (planetArena_t *)MobyGetInterface___dupe2(0x20a3, 16, 0x1c);
	if (arena && arena->prepare)
		arena->prepare();
	MF_SetupSwitchMissionIndex(mission);
}

extern planetEntry_t planetEntries[16] __asm__("D_0030B5B0");

typedef struct planetMission {
	/* 0x00 */ u8 data[8];
	/* 0x08 */ u8 flags;
	/* 0x09 */ u8 complete;
	/* 0x0a */ u8 stars;
	/* 0x0b */ u8 remaining;
} planetMission_t;

typedef struct planetLevel {
	/* 0x000 */ planetMission_t missions[64];
	/* 0x300 */ u8 flags;
	/* 0x301 */ u8 reserved[3];
} planetLevel_t;

typedef struct planetMissionDef {
	/* 0x00 */ u8 data[8];
	/* 0x08 */ int title;
	/* 0x0c */ u8 reserved[8];
	/* 0x14 */ int bonus;
	/* 0x18 */ u8 unknown[32];
	/* 0x38 */ int points;
	/* 0x3c */ int badge;
	/* 0x40 */ int required;
} planetMissionDef_t;

typedef struct planetLevelDef {
	/* 0x00 */ int id;
	/* 0x04 */ int name;
	/* 0x08 */ int subtitle;
	/* 0x0c */ int description;
	/* 0x10 */ u8 reserved[16];
	/* 0x20 */ int points;
	/* 0x24 */ int badge;
	/* 0x28 */ int required;
	/* 0x2c */ int armor;
} planetLevelDef_t;


extern "C" {
	void Clear(planetList_t *);
	void Insert(planetList_t *, void *, int);
	void SetFocus(planetList_t *, int);
	int MenuPlanet_SetupPlanetTourneyList();
	bool MenuPlanet_GetTournamentLocked(int);
	bool MenuPlanet_GetTournamentNew(int);
	int MenuPlanet_GetPlanetFocus();
	int MenuPlanet_GetStatusIcon(planetEntry_t *, bool);
	u32 MenuPlanet_GetStatusColor(planetEntry_t *, bool);
	bool IsGameInChallengeMode();
	extern planetLevel_t mf_levelStats[];
	u8 g_fromMissionScreen GAME_GP_DATA = 0;
	u8 g_fromPlanetScreen GAME_GP_DATA = 0;
	u8 g_fromOtherScreen GAME_GP_DATA = 0;
	u8 g_planetToSkillsScreen GAME_GP_DATA = 0;
	int g_focusIndex GAME_GP_DATA = 0;
	extern int mf_activeMissionIndex;
	extern int g_gameType;
	extern int g_gameRules;
	extern int Level;
	int MenuPlanet_GetCurrentTournament(int);
	bool MenuPlanet_GetTournamentComplete(int);
	int MenuPlanet_GetNumTotalBonusMissions(int);
	int MenuPlanet_GetNumCompletedBonusMissions(int);
	int MenuPlanet_GetNumTotalTournamentBonusMissions(int);
	int MenuPlanet_GetNumCompletedTournamentBonusMissions(int);
	int MenuPlanet_GetTournamentName(int);
	char *msg_string(int);
	extern int MenuPlanet_Screen;
	void FastMemSet(void *, int, int);
	void GuiMain_GoToState(int, int);
	void GuiMenu_GoToScreen(int, int);
	void GuiMenu_PushScreen(int, int);
	void GuiMenu_StartNextScreen(int player);
	void GuiSupport_ShowFrames(int, int);
	void GuiSupport_ShowCursors(int, int);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	void GuiSupport_DetachCursor(int, int, int, bool);
	void GuiSupport_SetFrameTarget___dupe2(int, int, int);
	void GuiSupport_SetCursorTarget(int, int, float, float, float, float, bool);
	void GetFocusRect(planetList_t *, float &, float &, float &, float &);
	void FocusNext(planetList_t *);
	void FocusPrev(planetList_t *);
	void Help_KillMenuMessage();
	void PIB_DropImage(DataSource *);
	void Create___dupe2(planetList_t *, planetItem_t *, int,
		void (*)(planetList_t *, planetItem_t *, int), int, int);
	void SetTarget___dupe2(planetList_t *, u32, bool);
	void SetShown(planetList_t *, bool);
	u32 Element(int *, int);
	int GuiMain_GetMenuCommand(int);
	u32 GuiMain_GetTeamColor(int, int);
	int ConvertLevelIndex(int);
	int ConvertMissionIndex(int, int);
	int GetLevelMissionCount(int);
	bool MF_IsMissionIndexVisibleToMenu(int, int);
	planetMissionDef_t *GetMissionDef(int);
	planetLevelDef_t *GetLevelDef(int);
	void FUN_004bda08();
	void FUN_004c04f8(planetEntry_t *);
	void MenuPlanet_UpdateForPlanet(planetEntry_t *);
	void MenuPlanet_ChangePlanet();
	void MenuPlanet_UpdatePlanetCB(planetList_t *, planetItem_t *, int);
	void MenuPlanet_CreateWidgets();
	void MenuPlanet_ClearWidgets();
	void MenuPlanet_Cancel();
	void MenuPlanet_SystemCancel();
	void MenuPlanet_Advance(bool);
	void MenuPlanet_HandleSkillsButton();
	int MenuPlanet_GetTournamentStartMission(int);
	int MenuPlanet_TestForTournamentFocus();
	int MenuPlanet_TestForCurrentLevelFocus();
	int MenuPlanet_TestForIncompletePlanet();
	int MenuPlanet_TestForNewPlanet();
	int MenuPlanet_TestForIncompleteCurrentDreadzoneMissions();
	int MenuPlanet_TestForPlanetIncompleteDreadMissions();
	extern u8 D_171B61[];
	extern u8 D_171B62[];
	extern u8 D_171B63[];
	extern u8 D_171B64[];
	extern u8 D_171B65[];
}

extern "C" {
	void Init___dupe18(GuiState &);
	void Deinit___dupe17(GuiState &);
	void Update___dupe78(GuiState &);
	extern GuiState menuPlanetState0 __asm__("D_0030B028");
	int menuPlanetState0Ready __asm__("D_22182C") GAME_GP_DATA = 0;
	extern GuiState menuPlanetState1 __asm__("D_0030B040");
	int menuPlanetState1Ready __asm__("D_221830") GAME_GP_DATA = 0;
	extern GuiState menuPlanetState2 __asm__("D_0030B058");
	int menuPlanetState2Ready __asm__("D_221834") GAME_GP_DATA = 0;
	extern GuiState menuPlanetState3 __asm__("D_0030B070");
	int menuPlanetState3Ready __asm__("D_221838") GAME_GP_DATA = 0;
	extern GuiState *menuPlanetStateTable[4] __asm__("D_21F940");
	void FUN_004c1640(GuiState &);
	void Deinit___dupe18(GuiState &);
	void Update___dupe79(GuiState &);
	extern GuiState menuHelplogState30 __asm__("D_0030B698");
	int menuHelplogState30Ready __asm__("D_22186C") GAME_GP_DATA = 0;
	extern GuiState menuHelplogState31 __asm__("D_0030B6B0");
	int menuHelplogState31Ready __asm__("D_221870") GAME_GP_DATA = 0;
	extern GuiState menuHelplogState32 __asm__("D_0030B6C8");
	int menuHelplogState32Ready __asm__("D_221874") GAME_GP_DATA = 0;
	extern GuiState menuHelplogState33 __asm__("D_0030B6E0");
	int menuHelplogState33Ready __asm__("D_221878") GAME_GP_DATA = 0;
	extern GuiState *menuHelplogState3Table[4] __asm__("D_21F998");
}

extern "C" GAME_SECTION(GetMenuPlanetState) GuiState &GetMenuPlanetState(int index)
{
	if (!menuPlanetState0Ready) {
		initScreenState(&menuPlanetState0, Init___dupe18, Deinit___dupe17, Update___dupe78, 0, 0);
		register int ready __asm__("$3") = 1;
		menuPlanetState0Ready = ready;
	}
	if (!menuPlanetState1Ready) {
		initScreenState(&menuPlanetState1, Init___dupe18, Deinit___dupe17, Update___dupe78, 0, 0);
		register int ready __asm__("$3") = 1;
		menuPlanetState1Ready = ready;
	}
	if (!menuPlanetState2Ready) {
		initScreenState(&menuPlanetState2, Init___dupe18, Deinit___dupe17, Update___dupe78, 0, 0);
		register int ready __asm__("$3") = 1;
		menuPlanetState2Ready = ready;
	}
	if (!menuPlanetState3Ready) {
		initScreenState(&menuPlanetState3, Init___dupe18, Deinit___dupe17, Update___dupe78, 0, 0);
		register int ready __asm__("$3") = 1;
		menuPlanetState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuPlanetStateTable, sizeof(states));
	return *states[index];
}

static inline int getContainer(int *panel)
{
	return *panel;
}

static inline int getFrame(planetList_t *list)
{
	return list->frame;
}

static inline planetMission_t *planetMissionStats(int level, int mission)
{
	return &mf_levelStats[(level - 1) % 20].missions[mission];
}

static inline int planetDone(int i)
{
	return mf_levelStats[0].missions[i].complete;
}

static inline int levelFlags(planetLevel_t *level)
{
	return level->flags;
}

extern "C" GAME_SECTION(Init___dupe18) void Init___dupe18(GuiState &state)
{
	int player = GetCurrentCanvas();
	planetPlayer_t *data = &planetPlayers[player];
	data->alpha = 0.9f;
	MenuPlanet_CreateWidgets();
	Create___dupe2(&data->list, data->items, 19, MenuPlanet_UpdatePlanetCB, 50, 1);
	AddFrameToContainer(MenuPlanet_Screen, getFrame(&data->list));
	SetTarget___dupe2(&data->list, Element(&MenuPlanet_Screen, 8), true);
	SetShown(&data->list, true);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&MenuPlanet_Screen, 12));
	GuiSupport_ShowFrames(player, 1);
	GuiSupport_AttachCursor(player, 0, getContainer(&MenuPlanet_Screen), Element(&MenuPlanet_Screen, 12), false);
	GuiSupport_ShowCursors(player, 1);
	data->update = 7;
	data->closeDelay = 0;
	data->switching = 0;
	data->state = 0;
}

extern "C" GAME_SECTION(Deinit___dupe17) void Deinit___dupe17(GuiState &state)
{
	Help_KillMenuMessage();
	int player = GetCurrentCanvas();
	planetPlayer_t *data = &planetPlayers[player];
	data->update = 0;
	GuiSupport_DetachCursor(player, 0, MenuPlanet_Screen, false);
	MenuPlanet_ClearWidgets();
	if (data->switching)
		GuiMain_GoToState(player, 0);
	else
		GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(Update___dupe78) void Update___dupe78(GuiState &state)
{
	planetPlayer_t &data = planetPlayers[GetCurrentCanvas()];
	switch (data.state) {
	case 0:
		data.state = 1;
		break;
	case 1:
		MenuPlanet_HandleInput();
		MenuPlanet_HandleVO();
		break;
	case 2:
		if (FastDecTimer(&data.closeDelay))
			ExitState(&state);
		else {
			Screen_FadeOut(0.1f);
			float alpha = (data.closeDelay - 20.0f) / 10.0f;
			alpha = (alpha <? 1.0f) >? 0.0f;
			SetAlpha(MenuPlanet_Screen, alpha);
		}
		break;
	}
	if (data.update & 2)
		MenuPlanet_UpdatePlanets();
	if (data.update & 4)
		MenuPlanet_UpdatePlanet();
	Update___dupe61(&data.list);
	register int updates __asm__("$3") = data.update;
	if (updates & 1)
		MenuPlanet_UpdateCursor();
}

extern "C" GAME_SECTION(MenuPlanet_HandleInput) void MenuPlanet_HandleInput()
{
	bool next = true;
	switch (GuiMain_GetMenuCommand(6)) {
	case 2:
		MenuPlanet_Cancel();
		break;
	case 5:
		next = false;
		// Fall through.
	case 6:
		MenuPlanet_Advance(next);
		break;
	case 1:
		FUN_004bda08();
		break;
	case 4:
		MenuPlanet_HandleSkillsButton();
		break;
	case 13:
		MenuPlanet_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuPlanet_Cancel) void MenuPlanet_Cancel()
{
	int player = GetCurrentCanvas();
	if (mf_activeMissionIndex != -1) {
		g_fromOtherScreen = 0;
		GuiMenu_PopScreen(player);
	}
}

extern "C" GAME_SECTION(MenuPlanet_SystemCancel) void MenuPlanet_SystemCancel()
{
	if (mf_activeMissionIndex != -1) {
		GuiMain_SetMainMenuSoundFlag();
		g_fromMissionScreen = 0;
		g_fromPlanetScreen = 0;
		g_fromOtherScreen = 0;
		GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
	}
}

extern "C" GAME_SECTION(FUN_004bda08) void FUN_004bda08()
{
	int player = GetCurrentCanvas();
	planetPlayer_t *data = &planetPlayers[player];
	if (getCount(&data->list) <= 0)
		return;
	planetEntry_t *entry = getPlanetItem(&data->list, -1)->pData;
	int focus = data->list.focus;
	if (entry->locked) {
		GuiMain_PlaySound(4);
		return;
	}
	register int divisor __asm__("$4") = 20;
	if (planetDone(8) <= 0 || planetDone(37) <= 0) {
		GuiMain_SetMainMenuSoundFlag();
		g_fromMissionScreen = 0;
		g_fromPlanetScreen = 0;
		g_fromOtherScreen = 0;
		GuiMenu_CloseMenu(player, -1);
		return;
	}
	int current = Level % divisor;
	int mission = mf_activeMissionIndex;
	int level = entry->type ? 1 : entry->link;
	GuiMain_PlaySound(7);
	if ((current == 1 && (mission >= 9 || LevelChunk.active_id) && entry->type == 1 && !entry->link) ||
		(current != 1 && entry->type == 1)) {
		FUN_0049e790(4, msg_string(0x362e), MenuPlanet_ChangePlanetCMD, 3, 0, false, -1.0f, false);
	} else if (!entry->isNew || (current == 1 && entry->type == 1 && entry->link) || current == level % 20) {
		g_focusIndex = focus;
		g_fromOtherScreen = 1;
		g_fromPlanetScreen = 1;
		if (entry->type == 1) {
			int start = FUN_004beea0(level);
			if (current == 1 && (mf_activeMissionIndex < 8 || LevelChunk.active_id))
				GuiMenu_PushScreen(player, 14);
			else {
				changeTournament(start);
				FUN_004bdd90();
			}
		} else {
			GuiMenu_PushScreen(player, 2);
		}
	} else if (entry->type == 1) {
		FUN_0049e790(player, msg_string(0x362e), MenuPlanet_ChangePlanetCMD, 3, 0, false, -1.0f, false);
	} else {
		FUN_0049e790(player, msg_string(0x3056), MenuPlanet_ChangePlanetCMD, 3, 0, false, -1.0f, false);
	}
}

extern "C" GAME_SECTION(MenuPlanet_HandleSkillsButton) void MenuPlanet_HandleSkillsButton()
{
	int player = GetCurrentCanvas();
	planetPlayer_t *data = &planetPlayers[player];
	g_planetToSkillsScreen = 1;
	g_focusIndex = data->list.focus;
	GuiMenu_PushScreen(player, 21);
}

extern "C" GAME_SECTION(MenuPlanet_ChangePlanetCMD) void MenuPlanet_ChangePlanetCMD(void *result)
{
	if (result)
		MenuPlanet_ChangePlanet();
	else
		GuiMain_PlaySound(12);
}

extern "C" GAME_SECTION(FUN_004bdd90) void FUN_004bdd90()
{
	planetPlayer_t *data = planetPlayers;
	g_fromMissionScreen = 0;
	g_fromPlanetScreen = 0;
	g_fromOtherScreen = 0;
	GuiSupport_ShowFrames(0, 0);
	GuiSupport_ShowCursors(0, 0);
	data->closeDelay = 30;
	data->switching = 1;
	GuiMenu_GoToScreen(0, 0);
}

extern "C" GAME_SECTION(MenuPlanet_ChangePlanet) void MenuPlanet_ChangePlanet()
{
	planetPlayer_t *data = &planetPlayers[0];
	planetEntry_t *entry = getPlanetItem(&data->list, -1)->pData;
	int arena = !g_gameType && g_gameRules == 1 ? 21 : 1;
	int current = Level % 20;
	int level = entry->type ? arena : entry->link;
	int mission = entry->type ? FUN_004beea0(entry->link) : 0;
	if (entry->isNew) {
		if (!entry->type)
			travelToPlanet(level, mission);
		else if (current == 1)
			changeTournament(mission);
		else
			SwitchToLevel(level, 1, -1);
closeMenu:
		FUN_004bdd90();
	} else if (current == 1) {
		GuiMain_SetMainMenuSoundFlag();
		changeTournament(mission);
		goto closeMenu;
	} else {
		GuiMain_SetMainMenuSoundFlag();
		travelToPlanet(level, mission);
		FUN_004bdd90();
	}
}

extern "C" GAME_SECTION(MenuPlanet_HandleVO) void MenuPlanet_HandleVO()
{
	for (int level = 2; level < 15; ++level) {
		int flags = levelFlags(&mf_levelStats[(level - 1) % 20]);
		if (missionBit(flags, 2) && !missionBit(flags, 3))
			Help_QueueMenuMessage(0x2fb4, 0x689);
	}
	if (missionBit(mf_levelStats[13].flags, 3) && Level != 15) {
		Help_QueueMenuMessage(0x3310, 0x75b);
		u32 flagged = missionFlags[0] & 0x20000000;
		if (flagged)
			Help_QueueMenuMessage(0x2962, 0x2d9);
	}
	if (missionBit(mf_levelStats[1].flags, 3)) {
		if (!missionBit(mf_levelStats[3].flags, 1))
			Help_QueueMenuMessage(0x2f4e, 0x630);
		Help_QueueMenuMessage(0x2f98, 0x66e);
	}
	if (missionBit(mf_levelStats[13].flags, 1) && !missionBit(mf_levelStats[13].flags, 3))
		Help_QueueMenuMessage(0x3379, 0x7c4);
	if (missionBit(mf_levelStats[10].flags, 1) && !missionBit(mf_levelStats[10].flags, 3))
		Help_QueueMenuMessage(0x333c, 0x787);
	if (missionBit(mf_levelStats[6].flags, 1) && !missionBit(mf_levelStats[6].flags, 3))
		Help_QueueMenuMessage(0x2f37, 0x61a);
	if (missionBit(mf_levelStats[5].flags, 1) && !missionBit(mf_levelStats[5].flags, 3))
		Help_QueueMenuMessage(0x2f34, 0x618);
	if (missionBit(mf_levelStats[4].flags, 1) && !missionBit(mf_levelStats[4].flags, 3))
		Help_QueueMenuMessage(0x2f30, 0x614);
	if (missionBit(mf_levelStats[3].flags, 1) && !missionBit(mf_levelStats[3].flags, 3))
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

extern "C" GAME_SECTION(MenuPlanet_CreateWidgets) void MenuPlanet_CreateWidgets()
{
	planetPlayer_t &data = planetPlayers[GetCurrentCanvas()];
	Create___dupe3(&MenuPlanet_Screen, 49, -1);
	SetCanvasLayer(15, MenuPlanet_Screen);
	SetText(Element(&MenuPlanet_Screen, 17), planetHelp);
	if (mf_activeMissionIndex == -1)
		sprintf(planetHelp, shortHelpFormat, msg_string(0x2ee9), msg_string(0x234f));
	else
		sprintf(planetHelp, longHelpFormat, msg_string(0x2ee9), msg_string(0x234f), msg_string(0x2350));
	SetColor(Element(&MenuPlanet_Screen, 17), 0x80808080);
	SetText(Element(&MenuPlanet_Screen, 18), msg_string(0x2ef1));
	SetText(Element(&MenuPlanet_Screen, 16), msg_string(0x111));
	SetColor(Element(&MenuPlanet_Screen, 16), 0x80808080);
	SetTexture(Element(&MenuPlanet_Screen, 9), 1);
	SetTexture(Element(&MenuPlanet_Screen, 11), 1);
	SetTexture(Element(&MenuPlanet_Screen, 26), 0x754b);
	SetColor(Element(&MenuPlanet_Screen, 26), 0x80808080);
	SetText(Element(&MenuPlanet_Screen, 27), msg_string(0x2eeb));
	float scale = data.alpha;
	float x = 0.0f;
	float y = 0.0f;
	SetText(Element(&MenuPlanet_Screen, 28), msg_string(0x2eec));
	SetText(Element(&MenuPlanet_Screen, 32), msg_string(0x2eed));
	GetScale(Element(&MenuPlanet_Screen, 28), x, y);
	SetScale(Element(&MenuPlanet_Screen, 28), scale * x, scale * y);
	GetScale(Element(&MenuPlanet_Screen, 29), x, y);
	SetScale(Element(&MenuPlanet_Screen, 29), scale * x, scale * y);
	GetScale(Element(&MenuPlanet_Screen, 32), x, y);
	SetScale(Element(&MenuPlanet_Screen, 32), scale * x, scale * y);
	GetScale(Element(&MenuPlanet_Screen, 33), x, y);
	SetScale(Element(&MenuPlanet_Screen, 33), scale * x, scale * y);
	SetText(Element(&MenuPlanet_Screen, 40), msg_string(0x2ef8));
	SetVisibility(Element(&MenuPlanet_Screen, 40), false);
	data.images[2] = PIB_GetImage(&g_wad.hud.gui_plates[5], -1);
	SetTexture(Element(&MenuPlanet_Screen, 7), 1);
	SetRectangleDataSource(Element(&MenuPlanet_Screen, 7), *data.images[2]);
	data.images[3] = PIB_GetImage(&g_wad.hud.gui_plates[4], -1);
	SetTexture(Element(&MenuPlanet_Screen, 6), 1);
	SetRectangleDataSource(Element(&MenuPlanet_Screen, 6), *data.images[3]);
	SetVisibility(Element(&MenuPlanet_Screen, 23), false);
}

static inline planetMission_t *planetMatchStats(int level, int mission)
{
	int index = (level - 1) % 20;
	return (planetMission_t *)((char *)mf_levelStats + (mission * sizeof(planetMission_t) + index * sizeof(planetLevel_t)));
}

static inline planetLevel_t *planetStats(int level)
{
	return &mf_levelStats[(level - 1) % 20];
}

/* Not byte-exact yet: 2 instruction words differ (subtract 20 and compare to 1 instead of comparing to 21). */
extern "C" GAME_SECTION(MenuPlanet_UpdatePlanets) void MenuPlanet_UpdatePlanets()
{
	planetPlayer_t *data = &planetPlayers[GetCurrentCanvas()];
	Clear(&data->list);
	int numPlanets = MenuPlanet_SetupPlanetTourneyList();
	for (int i = 0; i < numPlanets; ++i) {
		int link = planetEntries[i].link;
		if (planetEntries[i].type == 0) {
			planetEntries[i].locked = !missionBit(planetStats(link)->flags, 1);
			planetEntries[i].complete = missionBit(planetStats(link)->flags, 3);
			planetEntries[i].isNew = !missionBit(planetStats(link)->flags, 2);
			if (link == 1 || (u32)link - 20 == 1) {
				for (int j = 0; j < 8; ++j) {
					planetMissionDef_t *mission = GetMissionDef(ConvertMissionIndex(link, j));
					if (missionBit(planetMatchStats(link, j)->flags, 1) && !mission->bonus &&
						!missionBit(planetMatchStats(link, j)->flags, 2)) {
						planetEntries[i].isNew = true;
						break;
					}
				}
			}
		} else {
			planetEntries[i].locked = MenuPlanet_GetTournamentLocked(link);
			planetEntries[i].complete = MenuPlanet_GetTournamentComplete(link);
			if (!planetEntries[i].link && missionBit(levelFlags(&mf_levelStats[13]), 3))
				planetEntries[i].isNew = true;
			else
				planetEntries[i].isNew = MenuPlanet_GetTournamentNew(link);
		}
		if ((link == 14 && !missionBit(levelFlags(&mf_levelStats[13]), 0)) ||
			(link == 34 && !missionBit(levelFlags(&mf_levelStats[13]), 0))) {
			if (!IsGameInChallengeMode())
				continue;
		}
		planetEntry_t *entry = &planetEntries[i];
		Insert(&data->list, entry, -1);
		planetItem_t *item = getPlanetItem(&data->list, getCount(&data->list) - 1);
		// Keep the three status byte reads separate, as in retail.
		if (*(volatile u8 *)&entry->locked || entry->complete || *(volatile u8 *)&entry->isNew) {
			int icon = MenuPlanet_GetStatusIcon(entry, false);
			if (icon) {
				SetVisibility(Element(&item->panel, 2), true);
				SetTexture(Element(&item->panel, 2), icon);
				SetColor(Element(&item->panel, 2), MenuPlanet_GetStatusColor(entry, false));
			} else {
				SetVisibility(Element(&item->panel, 2), false);
			}
		} else {
			SetVisibility(Element(&item->panel, 2), false);
		}
	}
	SetTextAreaAutoScrollControl(Element(&MenuPlanet_Screen, 19), true, true, true, false, false, false, false, 0);
	SetDropShadow(Element(&MenuPlanet_Screen, 19), true);
	SetTextAreaScrollSpeeds(Element(&MenuPlanet_Screen, 19), 0.00031f, 180, 10);
	if (g_fromOtherScreen) {
		if (g_fromPlanetScreen) {
			g_fromOtherScreen = 0;
			g_fromPlanetScreen = 0;
			SetFocus(&data->list, g_focusIndex);
		} else if (g_fromMissionScreen) {
			SetFocus(&data->list, MenuPlanet_GetPlanetFocus());
			g_fromMissionScreen = 0;
		}
	} else {
		int focus = MenuPlanet_GetPlanetFocus();
		SetFocus(&data->list, focus);
	}
	if (g_planetToSkillsScreen) {
		g_planetToSkillsScreen = 0;
		SetFocus(&data->list, g_focusIndex);
	}
	data->update |= 5;
	data->update &= ~2;
}

extern "C" GAME_SECTION(MenuPlanet_SetupPlanetTourneyList) int MenuPlanet_SetupPlanetTourneyList()
{
	planetEntry_t *entries = planetEntries;
	register int last __asm__("$11") = 15;
	entries[0].link = 0;
	entries[0].type = 1;
	entries[1].link = 2;
	entries[1].type = 0;
	entries[2].link = 4;
	entries[2].type = 0;
	entries[3].link = 5;
	entries[3].type = 0;
	entries[4].link = 1;
	entries[4].type = 1;
	entries[5].link = 6;
	entries[5].type = 0;
	entries[6].link = 8;
	entries[6].type = 0;
	entries[7].link = 2;
	entries[7].type = 1;
	entries[8].link = 7;
	entries[8].type = 0;
	entries[9].link = 10;
	entries[9].type = 0;
	entries[10].link = 3;
	entries[10].type = 1;
	register int link __asm__("$14") = 11;
	entries[11].link = link;
	entries[11].type = 0;
	entries[12].link = 13;
	entries[12].type = 0;
	entries[13].link = 4;
	entries[13].type = 1;
	link = 14;
	entries[14].link = link;
	entries[14].type = 0;
	entries[15].link = last;
	entries[15].type = 0;
	if (!g_gameType && g_gameRules == 1) {
		for (int i = 15; i >= 0; --i) {
			int *level = &planetEntries[15 - i].link;
			if (!planetEntries[15 - i].type)
				*level += 20;
		}
	}
	return 15;
}

extern "C" GAME_SECTION(FUN_004beea0) int FUN_004beea0(int tournament)
{
	int mission = 1;
	switch (tournament) {
	case 0:
		mission = 1;
		break;
	case 1:
		mission = 2;
		break;
	case 2:
		mission = 3;
		break;
	case 3:
		mission = 4;
		break;
	case 4:
		mission = 5;
		break;
	}
	for (int i = 0; i < 7; ++i) {
		int flags = mf_levelStats[0].missions[i].flags;
		if ((flags >> 1) & 1)
			mission = i;
	}
	return mission;
}

extern "C" GAME_SECTION(MenuPlanet_GetTournamentStartMission) int MenuPlanet_GetTournamentStartMission(int tournament)
{
	int mission = 8;
	switch (tournament) {
	case 0:
		mission = 8;
		break;
	case 1:
		mission = 13;
		break;
	case 2:
		mission = 17;
		break;
	case 3:
		mission = 21;
		break;
	case 4:
		mission = 28;
		break;
	}
	return mission;
}

extern "C" GAME_SECTION(MenuPlanet_GetTournamentLocked) bool MenuPlanet_GetTournamentLocked(int tournament)
{
	int mission = MenuPlanet_GetTournamentStartMission(tournament);
	bool value = true;
	if (mission >= 0) {
		int flags = planetMissionStats(1, mission)->flags;
		bool unlocked = (flags >> 1) & 1;
		value = !unlocked;
	}
	return value;
}

extern "C" GAME_SECTION(MenuPlanet_GetTournamentNew) bool MenuPlanet_GetTournamentNew(int tournament)
{
	int mission = MenuPlanet_GetTournamentStartMission(tournament);
	bool value = false;
	if (mission > 0) {
		int flags = planetMissionStats(1, mission)->flags;
		bool seen = (flags >> 2) & 1;
		value = !seen;
	}
	return value;
}

extern "C" GAME_SECTION(MenuPlanet_GetTournamentComplete) bool MenuPlanet_GetTournamentComplete(int tournament)
{
	int mission = -1;
	switch (tournament) {
	case 0:
		mission = 37;
		break;
	case 1:
		mission = 15;
		break;
	case 2:
		mission = 23;
		break;
	case 3:
		mission = 38;
		break;
	case 4:
		mission = 39;
		break;
	}
	return mission > 0 && planetMissionStats(1, mission)->complete;
}

extern "C" GAME_SECTION(MenuPlanet_GetTournamentName) int MenuPlanet_GetTournamentName(int tournament)
{
	int text = -1;
	switch (tournament) {
	case 0:
		text = GetLevelDef(ConvertLevelIndex(1))->name;
		break;
	case 1:
		text = 0x3478;
		break;
	case 2:
		text = 0x347a;
		break;
	case 3:
		text = 0x347c;
		break;
	case 4:
		text = 0x347e;
		break;
	}
	return text;
}

extern "C" GAME_SECTION(MenuPlanet_GetTournamentDescription) int MenuPlanet_GetTournamentDescription(int tournament)
{
	int text = -1;
	switch (tournament) {
	case 0:
		text = GetLevelDef(ConvertLevelIndex(1))->description;
		break;
	case 1:
		text = 0x3479;
		break;
	case 2:
		text = 0x347b;
		break;
	case 3:
		text = 0x347d;
		break;
	case 4:
		text = 0x347f;
		break;
	}
	return text;
}

extern "C" GAME_SECTION(MenuPlanet_GetTournamentUnlockPoints) int MenuPlanet_GetTournamentUnlockPoints(int tournament)
{
	int points = 0;
	int mission = -1;
	switch (tournament) {
	case 0:
		mission = 2;
		break;
	case 1:
		mission = 3;
		break;
	case 2:
		mission = 4;
		break;
	case 3:
		mission = 5;
		break;
	case 4:
		mission = 6;
		break;
	}
	if (mission != -1)
		points = GetMissionDef(mission)->points;
	return points;
}

extern "C" GAME_SECTION(MenuPlanet_GetTournamentBadgeRequirements) void MenuPlanet_GetTournamentBadgeRequirements(int tournament, int &required, int &badge)
{
	required = 0;
	badge = -1;
	int mission = -1;
	switch (tournament) {
	case 0:
		mission = 2;
		break;
	case 1:
		mission = 3;
		break;
	case 2:
		mission = 4;
		break;
	case 3:
		mission = 5;
		break;
	case 4:
		mission = 6;
		break;
	}
	if (mission != -1) {
		planetMissionDef_t *def = GetMissionDef(mission);
		required = def->required;
		badge = def->badge;
	}
}

extern "C" GAME_SECTION(MenuPlanet_GetTournamentPlate) int MenuPlanet_GetTournamentPlate(int tournament)
{
	int plate = 0;
	switch (tournament) {
	case 0:
		break;
	case 2:
		plate = 1;
		break;
	case 3:
		plate = 2;
		break;
	case 4:
		plate = 3;
		break;
	}
	return plate;
}

extern "C" GAME_SECTION(MenuPlanet_GetPlanetFocus) int MenuPlanet_GetPlanetFocus()
{
	int focus = MenuPlanet_TestForTournamentFocus();
	if (focus == -1)
		focus = MenuPlanet_TestForCurrentLevelFocus();
	if (focus == -1)
		focus = MenuPlanet_TestForIncompletePlanet();
	if (focus == -1)
		focus = MenuPlanet_TestForNewPlanet();
	if (focus == -1)
		focus = MenuPlanet_TestForIncompleteCurrentDreadzoneMissions();
	if (focus == -1)
		focus = MenuPlanet_TestForPlanetIncompleteDreadMissions();
	return focus == -1 ? 0 : focus;
}

extern "C" GAME_SECTION(MenuPlanet_TestForPlanetIncompleteDreadMissions) int MenuPlanet_TestForPlanetIncompleteDreadMissions()
{
	planetPlayer_t *data = &planetPlayers[GetCurrentCanvas()];
	int focus = -1;
	bool searching = true;
	for (int i = 0; i < getCount(&data->list); ++i) {
		planetEntry_t *entry = getPlanetItem(&data->list, i)->pData;
		if (entry->locked)
			continue;
		int level = entry->link;
		register int total __asm__("$17");
		bool incomplete;
		if (!entry->type) {
			if (!g_gameType && g_gameRules == 1)
				level += 20;
			total = MenuPlanet_GetNumTotalBonusMissions(level);
			incomplete = total > MenuPlanet_GetNumCompletedBonusMissions(level);
		} else {
			total = MenuPlanet_GetNumTotalTournamentBonusMissions(level);
			incomplete = total > MenuPlanet_GetNumCompletedTournamentBonusMissions(level);
		}
		if (incomplete && searching) {
			focus = i;
			searching = false;
		}
	}
	return focus;
}

extern "C" GAME_SECTION(MenuPlanet_TestForIncompleteCurrentDreadzoneMissions) int MenuPlanet_TestForIncompleteCurrentDreadzoneMissions()
{
	planetPlayer_t *data = &planetPlayers[GetCurrentCanvas()];
	int focus = -1;
	bool looking = true;
	int tournament = MenuPlanet_GetCurrentTournament(mf_activeMissionIndex);
	bool incomplete;
	if (tournament == -1) {
		incomplete = MenuPlanet_GetNumTotalBonusMissions(Level) > MenuPlanet_GetNumCompletedBonusMissions(Level);
	} else {
		incomplete = MenuPlanet_GetNumTotalTournamentBonusMissions(tournament) > MenuPlanet_GetNumCompletedTournamentBonusMissions(tournament);
	}
	if (incomplete) {
		for (int i = 0; i < getCount(&data->list); ++i) {
			planetEntry_t *entry = getPlanetItem(&data->list, i)->pData;
			if (!entry->type) {
				int level = entry->link;
				if (!g_gameType && g_gameRules == 1)
					level += 20;
				if (level == Level)
					focus = i;
			} else if (entry->link == tournament && looking) {
				focus = i;
				looking = false;
			}
		}
	}
	return focus;
}

// The new and incomplete planet searches are in menuplanetSearch.cpp.

extern "C" GAME_SECTION(MenuPlanet_TestForCurrentLevelFocus) int MenuPlanet_TestForCurrentLevelFocus()
{
	planetPlayer_t *data = &planetPlayers[GetCurrentCanvas()];
	int focus = -1;
	int flags = levelFlags(&mf_levelStats[(Level - 1) % 20]);
	int complete = (flags >> 3) & 1;
	if (!complete) {
		for (int i = 0; i < getCount(&data->list); ++i) {
			planetEntry_t *entry = getPlanetItem(&data->list, i)->pData;
			int level = entry->link;
			if (!g_gameType && g_gameRules == 1)
				level += 20;
			if (level == Level && entry->type == 0)
				focus = i;
		}
	}
	return focus;
}

extern "C" GAME_SECTION(MenuPlanet_TestForTournamentFocus) int MenuPlanet_TestForTournamentFocus()
{
	planetPlayer_t *data = &planetPlayers[GetCurrentCanvas()];
	int focus = -1;
	int tournament = MenuPlanet_GetCurrentTournament(mf_activeMissionIndex);
	if (Level == 1 || Level == 21) {
		if (MenuPlanet_GetTournamentComplete(tournament)) {
			bool searching = true;
			for (int i = 0; i < getCount(&data->list); ++i) {
				planetEntry_t *entry = getPlanetItem(&data->list, i)->pData;
				// Reserve $8 only in this loop so its stride uses $9.
				__asm__("" : : : "$8");
				if (entry->isNew && !entry->locked && searching) {
					focus = i;
					searching = false;
				}
			}
		} else {
			for (int i = 0; i < getCount(&data->list); ++i) {
				planetEntry_t *entry = getPlanetItem(&data->list, i)->pData;
				if (entry->type == 1 && entry->link == tournament)
					focus = i;
			}
		}
	}
	return focus;
}

extern "C" GAME_SECTION(MenuPlanet_GetCurrentTournament) int MenuPlanet_GetCurrentTournament(int mission)
{
	int tournament = -1;
	if (mission == 0 || mission == 1 || mission == 8 || mission == 37 ||
		mission == 10 || mission == 11) {
		tournament = 0;
	} else if (mission == 2 || mission == 13 || mission == 9 || mission == 15 ||
		mission == 12 || mission == 14) {
		tournament = 1;
	} else if (mission == 3 || mission == 17 || mission == 18 || mission == 23 ||
		mission == 16 || mission == 19 || mission == 20) {
		tournament = 2;
	} else if (mission == 4 || mission == 21 || mission == 25 || mission == 38 ||
		mission == 22 || mission == 24) {
		tournament = 3;
	} else if (mission == 5 || mission == 28 || mission == 34 || mission == 39 ||
		mission == 26 || mission == 36) {
		tournament = 4;
	}
	return tournament;
}

extern "C" GAME_SECTION(MenuPlanet_UpdatePlanet) void MenuPlanet_UpdatePlanet()
{
	planetPlayer_t *data = &planetPlayers[GetCurrentCanvas()];
	if (getCount(&data->list) > 0) {
		planetEntry_t *entry = getPlanetItem(&data->list, -1)->pData;
		if (entry->type == 0)
			MenuPlanet_UpdateForPlanet(entry);
		else if (entry->type == 1)
			FUN_004c04f8(entry);
	}
	data->update &= ~4;
}

extern "C" GAME_SECTION(MenuPlanet_UpdateForPlanet) void MenuPlanet_UpdateForPlanet(planetEntry_t *entry)
{
	planetPlayer_t *data = &planetPlayers[GetCurrentCanvas()];
	planetLevelDef_t *level = GetLevelDef(ConvertLevelIndex(entry->link));
	if (entry->locked) {
		SetVisibility(Element(&MenuPlanet_Screen, 24), true);
		SetVisibility(Element(&MenuPlanet_Screen, 36), false);
		GuiMain_PrintCommaNumber(currentPoints, HeroSave.points, 0);
		GuiMain_PrintCommaNumber(neededPoints, level->points, 0);
		sprintf(currentPointText, msg_string(0x2ef6), currentPoints);
		sprintf(neededPointText, msg_string(0x2ef6), neededPoints);
		SetText(Element(&MenuPlanet_Screen, 29), currentPointText);
		SetText(Element(&MenuPlanet_Screen, 33), neededPointText);
		int required = level->required;
		if (required > 0) {
			int badges = MenuPlanet_GetBadgesOfType(level->badge);
			sprintf(currentBadgeText, badgeFormat, badges);
			sprintf(neededBadgeText, badgeFormat, required);
			SetText(Element(&MenuPlanet_Screen, 31), currentBadgeText);
			SetText(Element(&MenuPlanet_Screen, 35), neededBadgeText);
			ST_MissionRewardData badge;
			badge.iType = ST_RWRD_BADGE;
			badge.iSubType = level->badge;
			GuiMain_SetupReward(&badge);
			SetTexture(Element(&MenuPlanet_Screen, 30), badge.iIcon);
			SetTexture(Element(&MenuPlanet_Screen, 34), badge.iIcon);
			SetColor(Element(&MenuPlanet_Screen, 30), badge.iColor);
			SetColor(Element(&MenuPlanet_Screen, 34), badge.iColor);
			SetVisibility(Element(&MenuPlanet_Screen, 30), true);
			SetVisibility(Element(&MenuPlanet_Screen, 31), true);
			SetVisibility(Element(&MenuPlanet_Screen, 34), true);
			SetVisibility(Element(&MenuPlanet_Screen, 35), true);
		} else if (level->armor) {
			ST_MissionRewardData needed;
			ST_MissionRewardData current;
			needed.iType = ST_RWRD_ARMOR;
			current.iType = ST_RWRD_ARMOR;
			needed.iSubType = level->armor;
			current.iSubType = HeroSave.progressionArmorLevel;
			GuiMain_SetupReward(&needed);
			GuiMain_SetupReward(&current);
			SetText(Element(&MenuPlanet_Screen, 35), msg_string(needed.iName));
			SetText(Element(&MenuPlanet_Screen, 31), msg_string(current.iName));
			SetTexture(Element(&MenuPlanet_Screen, 34), needed.iIcon);
			SetTexture(Element(&MenuPlanet_Screen, 30), current.iIcon);
			SetColor(Element(&MenuPlanet_Screen, 34), needed.iColor);
			SetColor(Element(&MenuPlanet_Screen, 30), current.iColor);
			SetVisibility(Element(&MenuPlanet_Screen, 34), true);
			SetVisibility(Element(&MenuPlanet_Screen, 30), true);
			SetVisibility(Element(&MenuPlanet_Screen, 35), true);
			SetVisibility(Element(&MenuPlanet_Screen, 31), true);
		} else {
			SetVisibility(Element(&MenuPlanet_Screen, 30), false);
			SetVisibility(Element(&MenuPlanet_Screen, 31), false);
			SetVisibility(Element(&MenuPlanet_Screen, 34), false);
			SetVisibility(Element(&MenuPlanet_Screen, 35), false);
		}
		SetVisibility(Element(&MenuPlanet_Screen, 19), false);
	} else {
		SetVisibility(Element(&MenuPlanet_Screen, 24), false);
		SetVisibility(Element(&MenuPlanet_Screen, 36), true);
		SetText(Element(&MenuPlanet_Screen, 37), msg_string(level->subtitle));
		sprintf(skillText, msg_string(0x2eea), ST_GetNumAcquiredSkillPoints___dupe2(entry->link),
			(entry->link == 15 || entry->link == 35) ? 0 : 15);
		SetText(Element(&MenuPlanet_Screen, 39), skillText);
		SetVisibility(Element(&MenuPlanet_Screen, 39), true);
		if (entry->complete) {
			SetText(Element(&MenuPlanet_Screen, 40), msg_string(0x2ef8));
			SetVisibility(Element(&MenuPlanet_Screen, 40), true);
			int total = MenuPlanet_GetNumTotalBonusMissions(entry->link);
			if (total > 0) {
				int completed = MenuPlanet_GetNumCompletedBonusMissions(entry->link);
				sprintf(bonusCurrent, bonusFormat, completed);
				sprintf(bonusTotal, bonusFormat, total);
				sprintf(bonusText, msg_string(0x2ef7), bonusCurrent, bonusTotal);
				SetText(Element(&MenuPlanet_Screen, 38), bonusText);
				SetVisibility(Element(&MenuPlanet_Screen, 38), true);
			} else {
				SetVisibility(Element(&MenuPlanet_Screen, 38), false);
			}
		} else {
			SetVisibility(Element(&MenuPlanet_Screen, 40), false);
			SetVisibility(Element(&MenuPlanet_Screen, 38), false);
		}
		SetVisibility(Element(&MenuPlanet_Screen, 19), true);
	}
	if (data->images[0])
		PIB_DropImage(data->images[0]);
	data->images[0] = PIB_GetImage(&g_wad.hud.mission_plates_large[1 + (entry->link - 1) % 20], -1);
	SetRectangleDataSource(Element(&MenuPlanet_Screen, 9), *data->images[0]);
	if (data->images[1])
		PIB_DropImage(data->images[1]);
	data->images[1] = PIB_GetImage(&g_wad.hud.planets[1 + (entry->link - 1) % 20], -1);
	SetRectangleDataSource(Element(&MenuPlanet_Screen, 11), *data->images[1]);
	SetText(Element(&MenuPlanet_Screen, 19), msg_string(level->description));
	SetVisibility(Element(&MenuPlanet_Screen, 13), false);
	SetVisibility(Element(&MenuPlanet_Screen, 14), false);
	SetVisibility(Element(&MenuPlanet_Screen, 15), false);
	SetVisibility(Element(&MenuPlanet_Screen, 22), false);
	SetVisibility(Element(&MenuPlanet_Screen, 21), false);
	SetVisibility(Element(&MenuPlanet_Screen, 20), false);
	g_planetIndex = ConvertLevelIndex(entry->link);
}

extern "C" GAME_SECTION(FUN_004c04f8) void FUN_004c04f8(planetEntry_t *entry)
{
	planetPlayer_t *data = &planetPlayers[GetCurrentCanvas()];
	int arena = !g_gameType && g_gameRules == 1 ? 21 : 1;
	if (entry->locked) {
		SetVisibility(Element(&MenuPlanet_Screen, 24), true);
		SetVisibility(Element(&MenuPlanet_Screen, 36), false);
		GuiMain_PrintCommaNumber(arenaCurrentPoints, HeroSave.points, 0);
		GuiMain_PrintCommaNumber(arenaNeededPoints, MenuPlanet_GetTournamentUnlockPoints(entry->link), 0);
		sprintf(arenaCurrentPointText, msg_string(0x2ef6), arenaCurrentPoints);
		sprintf(arenaNeededPointText, msg_string(0x2ef6), arenaNeededPoints);
		SetText(Element(&MenuPlanet_Screen, 29), arenaCurrentPointText);
		SetText(Element(&MenuPlanet_Screen, 33), arenaNeededPointText);
		int required = 0;
		int type = 0;
		MenuPlanet_GetTournamentBadgeRequirements(entry->link, required, type);
		if (required > 0) {
			int badges = MenuPlanet_GetBadgesOfType(type);
			sprintf(arenaCurrentBadgeText, badgeFormat, badges);
			sprintf(arenaNeededBadgeText, badgeFormat, required);
			SetText(Element(&MenuPlanet_Screen, 31), arenaCurrentBadgeText);
			SetText(Element(&MenuPlanet_Screen, 35), arenaNeededBadgeText);
			ST_MissionRewardData badge;
			badge.iType = ST_RWRD_BADGE;
			badge.iSubType = type;
			GuiMain_SetupReward(&badge);
			SetTexture(Element(&MenuPlanet_Screen, 30), badge.iIcon);
			SetTexture(Element(&MenuPlanet_Screen, 34), badge.iIcon);
			SetColor(Element(&MenuPlanet_Screen, 30), badge.iColor);
			SetColor(Element(&MenuPlanet_Screen, 34), badge.iColor);
			SetVisibility(Element(&MenuPlanet_Screen, 30), true);
			SetVisibility(Element(&MenuPlanet_Screen, 31), true);
			SetVisibility(Element(&MenuPlanet_Screen, 34), true);
			SetVisibility(Element(&MenuPlanet_Screen, 35), true);
		} else {
			SetVisibility(Element(&MenuPlanet_Screen, 30), false);
			SetVisibility(Element(&MenuPlanet_Screen, 31), false);
			SetVisibility(Element(&MenuPlanet_Screen, 34), false);
			SetVisibility(Element(&MenuPlanet_Screen, 35), false);
		}
		SetVisibility(Element(&MenuPlanet_Screen, 19), false);
	} else {
		SetVisibility(Element(&MenuPlanet_Screen, 24), false);
		SetVisibility(Element(&MenuPlanet_Screen, 36), true);
		planetLevelDef_t *level = GetLevelDef(ConvertLevelIndex(arena));
		SetText(Element(&MenuPlanet_Screen, 37), msg_string(level->subtitle));
		if (!entry->link) {
			sprintf(arenaSkillText, msg_string(0x2eea), ST_GetNumAcquiredSkillPoints___dupe2(arena),
				(arena == 15 || arena == 35) ? 0 : 15);
			SetText(Element(&MenuPlanet_Screen, 39), arenaSkillText);
			SetVisibility(Element(&MenuPlanet_Screen, 39), true);
		} else {
			SetVisibility(Element(&MenuPlanet_Screen, 39), false);
		}
		if (entry->complete) {
			SetText(Element(&MenuPlanet_Screen, 40), msg_string(0x3480));
			SetVisibility(Element(&MenuPlanet_Screen, 40), true);
			int total = MenuPlanet_GetNumTotalTournamentBonusMissions(entry->link);
			if (total > 0) {
				int completed = MenuPlanet_GetNumCompletedTournamentBonusMissions(entry->link);
				sprintf(arenaBonusCurrent, bonusFormat, completed);
				sprintf(arenaBonusTotal, bonusFormat, total);
				sprintf(arenaBonusText, msg_string(0x2ef7), arenaBonusCurrent, arenaBonusTotal);
				SetText(Element(&MenuPlanet_Screen, 38), arenaBonusText);
				SetVisibility(Element(&MenuPlanet_Screen, 38), true);
			} else {
				SetVisibility(Element(&MenuPlanet_Screen, 38), false);
			}
		} else {
			SetVisibility(Element(&MenuPlanet_Screen, 40), false);
			SetVisibility(Element(&MenuPlanet_Screen, 38), false);
		}
		SetVisibility(Element(&MenuPlanet_Screen, 19), true);
	}
	if (data->images[0])
		PIB_DropImage(data->images[0]);
	if (!entry->link)
		data->images[0] = PIB_GetImage(&g_wad.hud.mission_plates_large[1 + entry->link % 20], -1);
	else
		data->images[0] = PIB_GetImage(&g_wad.hud.tourney_plates_large[MenuPlanet_GetTournamentPlate(entry->link)], -1);
	SetRectangleDataSource(Element(&MenuPlanet_Screen, 9), *data->images[0]);
	if (data->images[1])
		PIB_DropImage(data->images[1]);
	data->images[1] = PIB_GetImage(&g_wad.hud.planets[1], -1);
	SetRectangleDataSource(Element(&MenuPlanet_Screen, 11), *data->images[1]);
	SetText(Element(&MenuPlanet_Screen, 19), msg_string(MenuPlanet_GetTournamentDescription(entry->link)));
	SetVisibility(Element(&MenuPlanet_Screen, 13), false);
	SetVisibility(Element(&MenuPlanet_Screen, 14), false);
	SetVisibility(Element(&MenuPlanet_Screen, 15), false);
	SetVisibility(Element(&MenuPlanet_Screen, 22), false);
	SetVisibility(Element(&MenuPlanet_Screen, 21), false);
	SetVisibility(Element(&MenuPlanet_Screen, 20), false);
	g_planetIndex = ConvertLevelIndex(1);
}

extern "C" GAME_SECTION(MenuPlanet_GetNumCompletedBonusMissions) int MenuPlanet_GetNumCompletedBonusMissions(int level)
{
	int total = 0;
	int count = GetLevelMissionCount(ConvertLevelIndex(level));
	for (int i = 0; i < count; ++i) {
		planetMissionDef_t *mission = GetMissionDef(ConvertMissionIndex(level, i));
		if (mission->bonus == 1 && MF_IsMissionIndexVisibleToMenu(level, i) &&
			(mf_levelStats[(level - 1) % 20].missions + i)->complete)
			++total;
	}
	return total;
}

extern "C" GAME_SECTION(MenuPlanet_GetNumTotalBonusMissions) int MenuPlanet_GetNumTotalBonusMissions(int level)
{
	int total = 0;
	int count = GetLevelMissionCount(ConvertLevelIndex(level));
	for (int i = 0; i < count; ++i) {
		planetMissionDef_t *mission = GetMissionDef(ConvertMissionIndex(level, i));
		if (mission->bonus == 1 && MF_IsMissionIndexVisibleToMenu(level, i))
			++total;
	}
	return total;
}

extern "C" GAME_SECTION(MenuPlanet_GetNumCompletedTournamentBonusMissions) int MenuPlanet_GetNumCompletedTournamentBonusMissions(int tournament)
{
	int total = 0;
	int missions[3];
	int count = 0;
	switch (tournament) {
	case 0:
		missions[count++] = 10;
		missions[count++] = 11;
		break;
	case 1:
		missions[count++] = 12;
		missions[count++] = 14;
		break;
	case 2:
		missions[count++] = 16;
		missions[count++] = 19;
		missions[count++] = 20;
		break;
	case 3:
		missions[count++] = 22;
		missions[count++] = 24;
		break;
	case 4:
		missions[count++] = 26;
		missions[count++] = 36;
		break;
	}
	for (int i = 0; i < count; ++i) {
		if (planetMissionStats(1, missions[i])->complete)
			++total;
	}
	return total;
}

extern "C" GAME_SECTION(MenuPlanet_GetNumTotalTournamentBonusMissions) int MenuPlanet_GetNumTotalTournamentBonusMissions(int tournament)
{
	int count = 0;
	switch (tournament) {
	case 2:
		count = 3;
		break;
	case 0:
	case 1:
	case 3:
	case 4:
		count = 2;
		break;
	}
	return count;
}

extern "C" GAME_SECTION(MenuPlanet_GetStatusIcon) int MenuPlanet_GetStatusIcon(planetEntry_t *entry, bool bonus)
{
	if (entry->locked)
		return 0x7548;
	if (bonus)
		return 0x756e;
	if (!entry->isNew)
		return !entry->complete ? 0 : 0x754a;
	return 0x7546;
}

extern "C" GAME_SECTION(MenuPlanet_GetStatusColor) u32 MenuPlanet_GetStatusColor(planetEntry_t *entry, bool bonus)
{
	if (entry->locked)
		return 0x80808080;
	if (bonus)
		return 0x80d0d0d0;
	if (!entry->isNew)
		return !entry->complete ? 0x80808080 : 0x80d0d0d0;
	return GuiMain_GetTeamColor(4, 3);
}

extern "C" GAME_SECTION(MenuPlanet_UpdateCursor) void MenuPlanet_UpdateCursor()
{
	int player = GetCurrentCanvas();
	planetPlayer_t *data = &planetPlayers[player];
	float x, y, w, h;
	GetFocusRect(&data->list, x, y, w, h);
	GuiSupport_SetCursorTarget(player, 0, x, y, w, h, false);
	data->update &= ~1;
}

extern "C" GAME_SECTION(MenuPlanet_UpdatePlanetCB) void MenuPlanet_UpdatePlanetCB(planetList_t *list, planetItem_t *item, int index)
{
	planetEntry_t *entry = item->pData;
	if (!entry->type) {
		planetLevelDef_t *level = GetLevelDef(ConvertLevelIndex(entry->link));
		SetText(Element(&item->panel, 3), msg_string(level->name));
	} else {
		int name = MenuPlanet_GetTournamentName(entry->link);
		SetText(Element(&item->panel, 3), msg_string(name));
	}
	// Read status flags bytewise, as in the retail callback.
	const volatile planetEntry_t *status = entry;
	if (entry->locked || status->complete || entry->isNew)
		SetVisibility(Element(&item->panel, 2), true);
	else
		SetVisibility(Element(&item->panel, 2), false);
	if (index == list->focus)
		SetColor(Element(&item->panel, 3), 0x80d0d0d0);
	else
		SetColor(Element(&item->panel, 3), 0x80808080);
}

extern "C" GAME_SECTION(MenuPlanet_Advance) void MenuPlanet_Advance(bool next)
{
	planetPlayer_t *data = &planetPlayers[GetCurrentCanvas()];
	if (next)
		FocusNext(&data->list);
	else
		FocusPrev(&data->list);
	if (getCount(&data->list) > 0)
		GuiMain_PlaySound(9);
	data->update |= 5;
}

extern "C" GAME_SECTION(MenuPlanet_GetBadgesOfType) int MenuPlanet_GetBadgesOfType(int type)
{
	int count = 0;
	switch (type) {
	case 3:
		count = D_171B63[0];
		break;
	case 1:
		count = D_171B61[0];
		break;
	case 2:
		count = D_171B62[0];
		break;
	case 4:
		count = D_171B64[0];
		break;
	case 5:
		count = D_171B65[0];
		break;
	}
	return count;
}

extern "C" GAME_SECTION(MenuPlanet_ClearWidgets) void MenuPlanet_ClearWidgets()
{
	planetPlayer_t *data = &planetPlayers[GetCurrentCanvas()];
	ClearCanvasLayer(15);
	PIB_DropImage(data->images[0]);
	data->images[0] = 0;
	PIB_DropImage(data->images[1]);
	data->images[1] = 0;
	PIB_DropImage(data->images[2]);
	data->images[2] = 0;
	PIB_DropImage(data->images[3]);
	data->images[3] = 0;
}

extern "C" GAME_SECTION(MenuPlanet_Init) void MenuPlanet_Init()
{
	FastMemSet(planetPlayers, 0, sizeof(planetPlayer_t));
}

extern "C" GAME_SECTION(MenuPlanet_Start) void MenuPlanet_Start(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuPlanetState(player));
	StartThread___dupe3(GetMenuPlanetState(player));
	SetCurrentCanvas(previous);
	if (!g_fromPlanetScreen && !g_planetToSkillsScreen)
		GuiMain_PlaySound(5);
	planetPlayer_t *data = &planetPlayers[player];
	data->update |= 2;
}

extern "C" GAME_SECTION(MenuPlanet_Stop) void MenuPlanet_Stop(int player)
{
	planetPlayers[player].state = 2;
	if (!g_fromPlanetScreen && !g_planetToSkillsScreen)
		GuiMain_PlaySound(6);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004C14E8,
	"\taddu $2, $2, $5\n"
	"\tnop\n");

extern "C" GAME_SECTION(GetMenuHelplogState3) GuiState &GetMenuHelplogState3(int index)
{
	if (!menuHelplogState30Ready) {
		initScreenState(&menuHelplogState30, FUN_004c1640, Deinit___dupe18, Update___dupe79, 0, 0);
		register int ready __asm__("$3") = 1;
		menuHelplogState30Ready = ready;
	}
	if (!menuHelplogState31Ready) {
		initScreenState(&menuHelplogState31, FUN_004c1640, Deinit___dupe18, Update___dupe79, 0, 0);
		register int ready __asm__("$3") = 1;
		menuHelplogState31Ready = ready;
	}
	if (!menuHelplogState32Ready) {
		initScreenState(&menuHelplogState32, FUN_004c1640, Deinit___dupe18, Update___dupe79, 0, 0);
		register int ready __asm__("$3") = 1;
		menuHelplogState32Ready = ready;
	}
	if (!menuHelplogState33Ready) {
		initScreenState(&menuHelplogState33, FUN_004c1640, Deinit___dupe18, Update___dupe79, 0, 0);
		register int ready __asm__("$3") = 1;
		menuHelplogState33Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuHelplogState3Table, sizeof(states));
	return *states[index];
}

// D29: 529/534 words match retail (99.06%). SN loads the first hero via the
// incrementing pointer and uses likely branches to schedule the decrement
// and the next hero load. Both scans check ten slots. Only retail
// preloads the unused word past the last slot on loop exit.
/* Not byte-exact yet: 5 instruction words differ. */
extern "C" GAME_SECTION(FUN_004c1640) void FUN_004c1640(GuiState &)
{
	int player = GetCurrentCanvas();
	int active = -1;
	weaponMenuPlayer_t &data = players[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	data.state = 0;
	data.button = 0;
	data.omega = 0;
	data.pool = 0;
	data.weapon = 0;
	data.editPos = 0.0f;
	MenuWeapon_CreateWidgets();
	SetTexture(Element(&MenuWeapon_Screen, 29), 1);
	data.header = PIB_GetImage(&g_wad.hud.gui_plates[5], -1);
	SetTexture(Element(&MenuWeapon_Screen, 34), 1);
	SetRectangleDataSource(Element(&MenuWeapon_Screen, 34), *data.header);
	data.footer = PIB_GetImage(&g_wad.hud.gui_plates[4], -1);
	SetTexture(Element(&MenuWeapon_Screen, 33), 1);
	SetRectangleDataSource(Element(&MenuWeapon_Screen, 33), *data.footer);
	if (!g_gameType) {
		if (!g_gameRules) {
			active = MyHero->gadgets[0].id;
		} else if (g_gameRules == 1) {
			Hero **heroes = &g_Hero[0];
			for (int i = 0; i < 10; ++i) {
				Hero *local = *heroes++;
				if (local && (local->pPad->bits & 0x40))
					active = local->gadgets[0].id;
			}
		}
	}
	for (int p = 0; p < *gNumLocalHeroes; ++p)
		SetVisibility(Element(&MenuWeapon_Screen, 220 + p), false);
	data.weapon = -1;
	for (int i = 0; i < 10; ++i) {
		int id = GuiMain_GetSlotWeapon(i);
		SetVisibility(Element(&MenuWeapon_Screen, weapons[i].mod), false);
		if (HasGadget(hero->pGadgetBox, id)) {
			if (data.weapon < 0)
				data.weapon = i;
			if (id == active && id >= 0)
				data.weapon = i;
			for (int p = 0; p < *gNumLocalHeroes; ++p) {
				if (id == GuiMain_GetCurrentGadget(p)) {
					float x, y, unused;
					GetBoundingRectangle(Element(&MenuWeapon_Screen, weapons[i].icon), x, y, unused, unused);
					SetPosition(Element(&MenuWeapon_Screen, 220 + p), x, y);
					SetVisibility(Element(&MenuWeapon_Screen, 220 + p), true);
				}
			}
			SetVisibility(Element(&MenuWeapon_Screen, weapons[i].icon), true);
			SetTexture(Element(&MenuWeapon_Screen, weapons[i].icon), GadgetBox::GetGadgetDef(id, 0).icon);
			SetTexture(Element(&MenuWeapon_Screen, weapons[i].mod), 0x7581);
			int mod = GetActivePostFXMod(hero->pGadgetBox, id);
			if (mod) {
				SetVisibility(Element(&MenuWeapon_Screen, weapons[i].mod), true);
				SetColor(Element(&MenuWeapon_Screen, weapons[i].mod), GuiMain_GetOmegaColor(mod));
			}
		} else {
			SetVisibility(Element(&MenuWeapon_Screen, weapons[i].icon), false);
		}
	}
	MenuWeapon_UpdateAlphaList();
	for (int i = 1; i < 9; ++i) {
		if (HasMod(hero->pGadgetBox, i)) {
			SetTexture(Element(&MenuWeapon_Edit, omegas[i].icon), GetModPostFXDefDirectly(i)->icon);
		} else {
			SetTexture(Element(&MenuWeapon_Edit, omegas[i].icon), 0x754b);
			SetColor(Element(&MenuWeapon_Edit, omegas[i].icon), 0x80404040);
		}
	}
	if (initScale) {
		initScale = 0;
		GetScale(Element(&MenuWeapon_Edit, pool[0].icon), poolX, poolY);
		GetScale(Element(&MenuWeapon_Edit, poolLabels[0]), labelX, labelY);
		labelX *= 0.75f;
		labelY *= 0.75f;
		smallX = poolX * 0.75f;
		smallY = poolY * 0.75f;
	}
	for (int i = 0; i < 8; ++i) {
		SetScale(Element(&MenuWeapon_Edit, poolLabels[i]), labelX, labelY);
		if (NumModTotal(hero->pGadgetBox, i + 1)) {
			SetScale(Element(&MenuWeapon_Edit, pool[i].icon), smallX, smallY);
			SetVisibility(Element(&MenuWeapon_Edit, poolLabels[i]), true);
			SetTexture(Element(&MenuWeapon_Edit, pool[i].icon), GadgetBox::GetModBasicDefDirectly(i + 1).icon);
		} else {
			SetScale(Element(&MenuWeapon_Edit, pool[i].icon), poolX, poolY);
			SetVisibility(Element(&MenuWeapon_Edit, poolLabels[i]), false);
			SetColor(Element(&MenuWeapon_Edit, pool[i].icon), 0x80404040);
			SetTexture(Element(&MenuWeapon_Edit, pool[i].icon), 0x754b);
		}
	}
	for (int i = 0; i < 3; ++i) {
		data.button = i;
		MenuWeapon_DeselectButton();
	}
	data.button = 0;
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&MenuWeapon_Screen, 35));
	GuiSupport_ShowFrames(player, 1);
	int screen0 = MenuWeapon_Screen;
	GuiSupport_AttachCursor(player, 0, screen0, Element(&MenuWeapon_Screen, 35), false);
	int screen1 = MenuWeapon_Screen;
	GuiSupport_AttachCursor(player, 1, screen1, Element(&MenuWeapon_Screen, 35), false);
	GuiSupport_AttachCursor(player, 2, Element(&MenuWeapon_Edit, 41), Element(&MenuWeapon_Edit, 43), false);
	GuiSupport_AttachCursor(player, 3, Element(&MenuWeapon_Edit, 41), Element(&MenuWeapon_Edit, 43), false);
	MenuWeapon_SelectWeapon();
	MenuWeapon_SelectButton();
	GuiSupport_ShowCursors(player, 2);
	data.update = 0xff;
}
