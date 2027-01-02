#include "common.h"
#include "types.h"
#include "game_section.h"
#include "menucallbacks.h"
#include "wad.h"
#include "stats.h"
#include "missionfunc.h"
#include "gameglobals.h"
#include "projectgui/imagebuffer.h"

typedef struct arenaEntry {
	/* 0x00 */ u8 locked;
	/* 0x01 */ u8 complete;
	/* 0x02 */ u8 isNew;
	/* 0x04 */ int link;
	/* 0x08 */ int type;
	/* 0x0c */ int headerTag;
} arenaEntry_t;

typedef struct arenaGroup {
	/* 0x00 */ int title;
	/* 0x04 */ int count;
	/* 0x08 */ int missions[10];
	/* 0x30 */ int finalMission;
} arenaGroup_t;

typedef struct arenaMissionDef {
	/* 0x00 */ u8 data[8];
	/* 0x08 */ int title;
	/* 0x0c */ int description;
	/* 0x10 */ u8 reserved[4];
	/* 0x14 */ int bonus;
} arenaMissionDef_t;

typedef struct arenaItem {
	/* 0x00 */ u8 bEnabled;
	/* 0x04 */ int panel;
	/* 0x08 */ arenaEntry_t *pData;
	/* 0x0c */ u8 bDirty;
	/* 0x0d */ u8 bCreated;
	/* 0x10 */ float fOffset;
	/* 0x14 */ float fHalfSize;
} arenaItem_t;

typedef struct arenaList {
	/* 0x00 */ u8 box[0x2c];
	/* 0x2c */ u32 frame;
	/* 0x30 */ u8 reserved[4];
	/* 0x34 */ arenaItem_t *items;
	/* 0x38 */ u8 settings[0x18];
	/* 0x50 */ int count;
	/* 0x54 */ int focus;
	/* 0x58 */ int updates;
	/* 0x5c */ float idealOffset;
	/* 0x60 */ float offset;
	/* 0x64 */ int firstVisible;
	/* 0x68 */ int lastVisible;
} arenaList_t;

typedef struct arenaPlayer {
	/* 0x000 */ int state;
	/* 0x004 */ float openLerp;
	/* 0x008 */ int closeDelay;
	/* 0x00c */ u8 switching;
	/* 0x010 */ int update;
	/* 0x014 */ u8 mission;
	/* 0x015 */ char level[64];
	/* 0x055 */ char infoPoints[12];
	/* 0x064 */ arenaItem_t items[66];
	/* 0x694 */ arenaEntry_t entries[66];
	/* 0xab4 */ arenaList_t list;
	/* 0xb20 */ DataSource *top;
	/* 0xb24 */ DataSource *bottom;
	/* 0xb28 */ DataSource *footer;
	/* 0xb2c */ int planet;
} arenaPlayer_t;

typedef struct arenaTransport {
	/* 0x00 */ void (*LeavePlanet)(int, int, bool);
	/* 0x04 */ void (*ArrivePlanet)();
	/* 0x08 */ MobyInstance *(*GetTransportMoby)();
	/* 0x0c */ void (*CleanUp)();
	/* 0x10 */ bool (*IsTakingOff)();
} arenaTransport_t;

typedef struct arenaLevelDef {
	/* 0x00 */ int id;
	/* 0x04 */ int title;
	/* 0x08 */ int description;
} arenaLevelDef_t;

extern "C" {
	extern char arenaLevelTitle[48] __asm__("D_0030B8D0");
	extern char arenaLevelFormat[] __asm__("D_21F9E8");
	arenaLevelDef_t *GetLevelDef(int);
	int ConvertToLevelIndex(int);
	void Clear(arenaList_t *);
	void Insert(arenaList_t *, void *, int);
	void SetFocus(arenaList_t *, int);
	int MenuArena_GetStatusIcon(arenaEntry_t *, bool);
	int FastDecTimer(int &);
	void Screen_FadeOut(float);
	bool Update___dupe61(arenaList_t *);

	void GuiMain_SetMainMenuSoundFlag();
	void MF_SetupSwitchMissionIndex(int);
	void SwitchToLevel(int, bool, int);
	void *MobyGetInterface___dupe2(int, int, int);
	extern arenaGroup_t groups[5] __asm__("D_0030D038");
	extern char rewardPoints[48] __asm__("D_0030B900");
	extern char rewardBolts[48] __asm__("D_0030B930");
	extern int rewardIds[2] __asm__("D_21FA08");
	int MF_AllocatePointReward(int level, int mission);
	int MF_AllocateMissionBoltReward(int level, int mission);
	int ST_GetMissionRewards(ST_MissionRewardData *, int, int, bool);

	extern _HeroSave HeroSave;
	extern char arenaPoints[24] __asm__("D_0030B990");
	extern char arenaBolts[24] __asm__("D_0030B9A8");
	extern ST_MissionRewardData arenaArmor __asm__("D_0030B9C0");
	extern char badgeFormat[] __asm__("D_21FA00");
	void GuiMain_PrintCommaNumber(char *, int, bool);
	void GuiMain_SetupReward(ST_MissionRewardData *);
	char greenCount[8] __asm__("D_2218A8") GAME_GP_DATA = {};
	char blueCount[8] __asm__("D_2218B0") GAME_GP_DATA = {};
	char goldCount[8] __asm__("D_2218B8") GAME_GP_DATA = {};
	char blackCount[8] __asm__("D_2218C0") GAME_GP_DATA = {};
	extern char arenaTitle[] __asm__("D_0030B960");
	extern char arenaFormat[] __asm__("D_21F9F0");
	extern fileblock arenaImages[] __asm__("D_001CDAB8");
	int sprintf(char *, const char *, ...);
	void Create___dupe3(int *, int, int);
	ST_MissionRewardData *ST_GetMissionRewardData(int);
	DataSourceImageBuffer *PIB_GetImage(fileblock *, int);
	void MenuArena_SetupStanding();
	void SetValidator(arenaList_t *, bool (*)(int));
	void SetTarget___dupe2(arenaList_t *, u32, bool);
	void SetShown(arenaList_t *, bool);
	void GuiSupport_SetFrameTarget___dupe2(int, int, u32);
	void GuiSupport_AttachCursor(int, int, u32, u32, bool);
	extern arenaPlayer_t arenaPlayers[2] __asm__("D_0030B9D8");
	extern u8 g_missionsToSkillsScreen;
	extern u8 g_fromPlanetScreen;
	extern u8 g_fromMissionScreen;
	extern u8 g_fromOtherScreen;
	extern int mf_activeMissionIndex;
	extern int g_gameType;
	extern int g_gameRules;
	extern int Level;
	extern int LevelChunk[];
	void FastMemSet(void *, int, int);
	void GuiMain_GoToState(int, int);
	void GuiMenu_GoToScreen(int, int);
	void GuiMenu_PushScreen(int, int);
	void FUN_0049e790(int, char *, void (*)(void *), int, int, bool, float, bool);
	void FUN_004c72e0();
	int ConvertMissionIndex(int level, int mission);
	arenaMissionDef_t *GetMissionDef(int);
	void MenuArena_HandleMissionStarCount(arenaItem_t *, bool, int);
	void MenuArena_SetupArenaGroups();
	void MenuArena_HandleSelect();
	void MenuArena_HandleSkillsButton();
	void MenuArena_CancelConfirmationCMD(void *);
	void MenuArena_SystemCancelConfirmationCMD(void *);
	void MenuArena_ChangeMissionCMD(void *);
	void MenuArena_ChangeMission();
	void MenuArena_SwitchFromHere();
	bool MenuArena_ValidItem(int);
	int MenuArena_GetArenaFocus();
	int MenuArena_TestForNewBonusMatch();
	int MenuArena_TestForIncompleteBonusMatch();
	int MenuArena_TestForCurrentBonusMatch();
	int MenuArena_DetermineCurrentTournament();
	int MenuArena_DetermineTournamentFocus();
	bool MenuArena_IsCurrentTournmentComplete();
	bool MenuArena_IsMissionInHub(int);
	void GetFocusRect(arenaList_t *, float &, float &, float &, float &);
	void GuiSupport_SetCursorTarget(int, int, float, float, float, float, bool);
	void GuiSupport_DetachCursor(int, int, int, bool);
	void SetFrame(int *, float, int);
	void MenuArena_UpdateArenaCB(arenaList_t *, arenaItem_t *, int);
	void MenuArena_UpdateCursors();
	u32 MenuArena_GetStatusColor(arenaEntry_t *, bool);
	extern int MenuArena_Screen;
	void GuiSupport_ShowCursors(int player, int count);
	void GuiSupport_ShowFrames(int player, int count);
	void GuiMenu_StartNextScreen(int player);
	int GuiMain_GetMenuCommand(int exception);
	void Create___dupe2(arenaList_t *list, arenaItem_t *items, int count,
		void (*update)(arenaList_t *, arenaItem_t *, int), int source, int bounds);
	void FocusPrev(arenaList_t *list);
	void FocusNext(arenaList_t *list);
	u32 Element(int *panel, int index);
	void PIB_DropImage(DataSource *image);
	char *msg_string(int id);
	void MenuArena_CreateWidgets();
	void MenuArena_ClearWidgets();
	void MenuArena_ChangeArena(bool previous);
	void MenuArena_UpdateArenaList();
	void MenuArena_UpdateCurrentArena();
	void MenuArena_HandleInput();
	void MenuArena_SystemCancel();
	void Init___dupe19(GuiState &);
	void Deinit___dupe19(GuiState &);
	void Update___dupe80(GuiState &);
	extern GuiState menuArenaState0 __asm__("D_0030B870");
	int menuArenaState0Ready __asm__("D_221894") GAME_GP_DATA = 0;
	extern GuiState menuArenaState1 __asm__("D_0030B888");
	int menuArenaState1Ready __asm__("D_221898") GAME_GP_DATA = 0;
	extern GuiState menuArenaState2 __asm__("D_0030B8A0");
	int menuArenaState2Ready __asm__("D_22189C") GAME_GP_DATA = 0;
	extern GuiState menuArenaState3 __asm__("D_0030B8B8");
	int menuArenaState3Ready __asm__("D_2218A0") GAME_GP_DATA = 0;
	extern GuiState *menuArenaStateTable[4] __asm__("D_21F9D8");
}

extern "C" GAME_SECTION(GetMenuArenaState) GuiState &GetMenuArenaState(int index)
{
	if (!menuArenaState0Ready) {
		initScreenState(&menuArenaState0, Init___dupe19, Deinit___dupe19, Update___dupe80, 0, 0);
		register int ready __asm__("$3") = 1;
		menuArenaState0Ready = ready;
	}
	if (!menuArenaState1Ready) {
		initScreenState(&menuArenaState1, Init___dupe19, Deinit___dupe19, Update___dupe80, 0, 0);
		register int ready __asm__("$3") = 1;
		menuArenaState1Ready = ready;
	}
	if (!menuArenaState2Ready) {
		initScreenState(&menuArenaState2, Init___dupe19, Deinit___dupe19, Update___dupe80, 0, 0);
		register int ready __asm__("$3") = 1;
		menuArenaState2Ready = ready;
	}
	if (!menuArenaState3Ready) {
		initScreenState(&menuArenaState3, Init___dupe19, Deinit___dupe19, Update___dupe80, 0, 0);
		register int ready __asm__("$3") = 1;
		menuArenaState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuArenaStateTable, sizeof(states));
	return *states[index];
}

static inline int getCount(arenaList_t *list)
{
	return list->count;
}

static inline arenaItem_t *getArenaItem(arenaList_t *list, int index)
{
	if (index < 0)
		index = list->focus;
	if (index < 0)
		return 0;
	return &list->items[index];
}

extern "C" GAME_SECTION(Init___dupe19) void Init___dupe19(GuiState &)
{
	int player = GetCurrentCanvas();
	arenaPlayer_t *data = &arenaPlayers[player];
	MenuArena_SetupArenaGroups();
	MenuArena_CreateWidgets();
	arenaList_t *list = &data->list;
	Create___dupe2(list, data->items, 66, MenuArena_UpdateArenaCB, 48, 1);
	AddFrameToContainer(MenuArena_Screen, list->frame);
	SetValidator(list, MenuArena_ValidItem);
	SetTarget___dupe2(list, Element(&MenuArena_Screen, 14), true);
	SetShown(list, true);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&MenuArena_Screen, 15));
	GuiSupport_ShowFrames(player, 1);
	int frame = MenuArena_Screen;
	GuiSupport_AttachCursor(player, 0, frame, Element(&MenuArena_Screen, 15), false);
	GuiSupport_ShowCursors(player, 1);
	arenaPlayers[player].update = 7;
	data->closeDelay = 0;
	data->switching = false;
	data->state = 0;
}

extern "C" GAME_SECTION(Deinit___dupe19) void Deinit___dupe19(GuiState &state)
{
	int player = GetCurrentCanvas();
	arenaPlayer_t *data = &arenaPlayers[player];
	arenaPlayers[player].update = 0;
	GuiSupport_DetachCursor(player, 0, MenuArena_Screen, false);
	MenuArena_ClearWidgets();
	if (data->switching)
		GuiMain_GoToState(player, 0);
	else
		GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(Update___dupe80) void Update___dupe80(GuiState &state)
{
	int player = GetCurrentCanvas();
	arenaPlayer_t *data = &arenaPlayers[player];
	switch (data->state) {
	case 0:
		data->state = 1;
		break;
	case 1:
		MenuArena_HandleInput();
		break;
	case 2:
		if (FastDecTimer(data->closeDelay)) {
			ExitState(&state);
		} else {
			Screen_FadeOut(0.05f);
			float alpha = (data->closeDelay - 10.0f) / 20.0f;
			alpha = (alpha <? 1.0f) >? 0.0f;
			SetAlpha(MenuArena_Screen, alpha);
		}
		break;
	}
	if (arenaPlayers[player].update & 4)
		MenuArena_UpdateArenaList();
	Update___dupe61(&data->list);
	if (arenaPlayers[player].update & 2)
		MenuArena_UpdateCurrentArena();
	if (arenaPlayers[player].update & 1)
		MenuArena_UpdateCursors();
}

extern "C" GAME_SECTION(MenuArena_SwitchFromHere) void MenuArena_SwitchFromHere()
{
	arenaPlayer_t *data = &arenaPlayers[0];
	GuiSupport_ShowFrames(0, 0);
	GuiSupport_ShowCursors(0, 0);
	data->closeDelay = 30;
	data->switching = 1;
	GuiMenu_GoToScreen(0, 0);
}

extern "C" GAME_SECTION(MenuArena_ValidItem) bool MenuArena_ValidItem(int index)
{
	arenaPlayer_t *data = &arenaPlayers[GetCurrentCanvas()];
	arenaItem_t *item = getArenaItem(&data->list, index);
	return item->pData->type != 1;
}

extern "C" GAME_SECTION(MenuArena_UpdateArenaCB) void MenuArena_UpdateArenaCB(arenaList_t *list, arenaItem_t *item, int index)
{
	arenaPlayer_t *data = &arenaPlayers[GetCurrentCanvas()];
	arenaEntry_t *entry = item->pData;
	bool complete = false;
	int stars = 0;
	if (entry->type == 1) {
		SetText(Element(&item->panel, 9), msg_string(entry->headerTag));
		SetVisibility(Element(&item->panel, 9), true);
		SetVisibility(Element(&item->panel, 3), false);
		SetVisibility(Element(&item->panel, 2), false);
	} else {
		arenaMissionDef_t *def = GetMissionDef(ConvertMissionIndex(data->planet, entry->link));
		SetText(Element(&item->panel, 3), msg_string(def->title));
		MF_MissionSave *mission = MF_GetMissionStat(data->planet, entry->link);
		complete = mission->completes != 0;
		if (complete)
			stars = mission->difficulty;
	}
	if (index == list->focus)
		SetColor(Element(&item->panel, 3), 0x80d0d0d0);
	else
		SetColor(Element(&item->panel, 3), MenuArena_GetStatusColor(entry, false));
	MenuArena_HandleMissionStarCount(item, complete, stars);
}

extern "C" GAME_SECTION(MenuArena_HandleMissionStarCount) void MenuArena_HandleMissionStarCount(arenaItem_t *item, bool complete, int stars)
{
	SetTexture(Element(&item->panel, 8), 0x7546);
	SetTexture(Element(&item->panel, 7), 0x7546);
	SetTexture(Element(&item->panel, 6), 0x7546);
	SetTexture(Element(&item->panel, 5), 0x7546);
	SetTexture(Element(&item->panel, 4), 0x7546);
	SetVisibility(Element(&item->panel, 8), false);
	SetVisibility(Element(&item->panel, 7), false);
	SetVisibility(Element(&item->panel, 6), false);
	SetVisibility(Element(&item->panel, 5), false);
	SetVisibility(Element(&item->panel, 4), false);
	if (complete) {
		switch (stars) {
		case 5:
			SetVisibility(Element(&item->panel, 4), true);
			// Fall through.
		case 4:
			SetVisibility(Element(&item->panel, 5), true);
			// Fall through.
		case 3:
			SetVisibility(Element(&item->panel, 6), true);
			// Fall through.
		case 2:
			SetVisibility(Element(&item->panel, 7), true);
			// Fall through.
		case 1:
			SetVisibility(Element(&item->panel, 8), true);
			break;
		}
	}
}

extern "C" GAME_SECTION(MenuArena_UpdateCursors) void MenuArena_UpdateCursors()
{
	int player = GetCurrentCanvas();
	arenaPlayer_t *data = &arenaPlayers[player];
	float x, y, w, h;
	GetFocusRect(&data->list, x, y, w, h);
	GuiSupport_SetCursorTarget(player, 0, x, y, w, h, false);
	GuiSupport_ShowCursors(player, 1);
	arenaPlayers[player].update &= ~1;
}

extern "C" GAME_SECTION(MenuArena_SetupArenaGroups) void MenuArena_SetupArenaGroups()
{
	arenaGroup_t *group;
	int matchIndex;

	group = &groups[0];
	matchIndex = 0;
	group->title = 0x30f3;
	group->missions[matchIndex++] = 8;
	group->missions[matchIndex++] = 37;
	group->missions[matchIndex++] = 10;
	group->missions[matchIndex++] = 11;
	group->count = matchIndex;
	group->finalMission = 37;

	group = &groups[1];
	matchIndex = 0;
	group->title = 0x30f4;
	group->missions[matchIndex++] = 13;
	group->missions[matchIndex++] = 9;
	group->missions[matchIndex++] = 15;
	group->missions[matchIndex++] = 12;
	group->missions[matchIndex++] = 14;
	group->count = matchIndex;
	group->finalMission = 15;

	group = &groups[2];
	matchIndex = 0;
	group->title = 0x30f5;
	group->missions[matchIndex++] = 17;
	group->missions[matchIndex++] = 18;
	group->missions[matchIndex++] = 23;
	group->missions[matchIndex++] = 16;
	group->missions[matchIndex++] = 19;
	group->missions[matchIndex++] = 20;
	group->count = matchIndex;
	group->finalMission = 23;

	group = &groups[3];
	matchIndex = 0;
	group->title = 0x30f6;
	group->missions[matchIndex++] = 21;
	group->missions[matchIndex++] = 25;
	group->missions[matchIndex++] = 38;
	group->missions[matchIndex++] = 22;
	group->missions[matchIndex++] = 24;
	group->count = matchIndex;
	group->finalMission = 38;

	group = &groups[4];
	matchIndex = 0;
	group->title = 0x30f7;
	group->missions[matchIndex++] = 28;
	group->missions[matchIndex++] = 34;
	group->missions[matchIndex++] = 39;
	group->missions[matchIndex++] = 26;
	group->missions[matchIndex++] = 36;
	group->count = matchIndex;
	group->finalMission = 39;
}

static inline int arenaMissingFlag(int planet, int match, int bit)
{
	return ((MF_GetMissionStat(planet, match)->status >> bit) & 1) ^ 1;
}

static inline int arenaWon(int planet, int match)
{
	return MF_GetMissionStat(planet, match)->completes != 0;
}

static inline int arenaOptionalIcon(int optional, arenaEntry_t *entry)
{
	typedef struct arenaIcon {
		/* 0x00 */ u8 value;
	} arenaIcon_t;
	arenaIcon_t result = {0};
	if (optional)
		result.value = entry->isNew != 0;
	return result.value;
}

static inline void arenaUpdate(int player)
{
	arenaPlayers[player].update |= 2;
	arenaPlayers[player].update &= ~4;
}

static inline arenaItem_t *getLastArenaItem(arenaList_t *list, int index)
{
	int row = index - 1;
	if (row < 0) {
		row = list->focus;
		if (row < 0)
			return 0;
	}
	return &list->items[row];
}

extern "C" GAME_SECTION(MenuArena_UpdateArenaList) void MenuArena_UpdateArenaList()
{
	int focus;
	int player = GetCurrentCanvas();
	arenaPlayer_t *data = &arenaPlayers[player];
	arenaLevelDef_t *level = GetLevelDef(1);
	if (level) {
		int memoryIndex = 0;
		int slot = 0;
		int i, j;
		arenaEntry_t *entry;
		arenaItem_t *item;
		Clear(&data->list);
		sprintf(arenaLevelTitle, arenaLevelFormat, msg_string(0x3008), msg_string(level->title));
		SetText(Element(&MenuArena_Screen, 45), arenaLevelTitle);
		SetText(Element(&MenuArena_Screen, 30), msg_string(level->description));
		data->planet = ConvertToLevelIndex(1);
		for (i = 0; i < 5; ++i) {
			arenaGroup_t *group = &groups[i];
			int valid, status, locked, groupKnown;
			register int groupStatus __asm__("$3");
			int match = group->missions[0];
			if (!i)
				match = group->missions[2];
			valid = match >= 8;
			groupStatus = mf_levelStats[0].mission[match].status;
			groupKnown = groupStatus & 1;
			locked = ((groupStatus >> 1) & 1) ^ 1;
			if (!valid || !groupKnown || locked)
				continue;
			entry = &data->entries[memoryIndex++];
			entry->type = 1;
			entry->headerTag = group->title;
			Insert(&data->list, entry, -1);
			item = getLastArenaItem(&data->list, getCount(&data->list));
			SetVisibility(Element(&item->panel, 2), false);
			int inserted = 0;
			for (j = 0; j < group->count; ++j) {
				int isNew, isLocked;
				int missionKnown, complete, finalComplete, bonus, completeFlag, icon;
				match = group->missions[j];
				valid = match >= 8;
				status = MF_GetMissionStat(slot + 1, match)->status;
				missionKnown = status & 1;
				locked = ((status >> 1) & 1) ^ 1;
				complete = MF_GetMissionStat(slot + 1, match)->completes != 0;
				finalComplete = MF_GetMissionStat(slot + 1, group->finalMission)->completes != 0;
				if (!valid || !missionKnown || locked || (complete && !finalComplete))
					continue;
				entry = &data->entries[memoryIndex++];
				Insert(&data->list, entry, -1);
				bonus = GetMissionDef(ConvertMissionIndex(data->planet, match))->bonus != 0;
				if (bonus && !inserted) {
					inserted = entry->type = 1;
					entry->headerTag = 0x3471;
					entry = &data->entries[memoryIndex++];
					Insert(&data->list, entry, -1);
				}
				item = getLastArenaItem(&data->list, getCount(&data->list));
				entry->link = match;
				completeFlag = arenaWon(data->planet, match);
				entry->complete = completeFlag;
				isNew = arenaMissingFlag(data->planet, match, 2);
				entry->isNew = isNew;
				isLocked = arenaMissingFlag(data->planet, match, 1);
				entry->locked = isLocked;
				entry->type = 0;
				if (completeFlag)
					goto enabled;
				if ((u8)isNew)
					goto enabled;
				if ((u8)isLocked)
					goto enabled;
				if (bonus) {
				enabled:
					icon = MenuArena_GetStatusIcon(entry, arenaOptionalIcon(bonus, entry));
					if (icon) {
						SetVisibility(Element(&item->panel, 2), true);
						SetTexture(Element(&item->panel, 2), icon);
						SetColor(Element(&item->panel, 2), MenuArena_GetStatusColor(entry, false));
					} else {
						SetVisibility(Element(&item->panel, 2), false);
					}
				} else {
					SetVisibility(Element(&item->panel, 2), false);
				}
			}
		}
	}
	focus = MenuArena_GetArenaFocus();
	SetFocus(&data->list, focus);
	arenaUpdate(player);
}

extern "C" GAME_SECTION(MenuArena_GetArenaFocus) int MenuArena_GetArenaFocus()
{
	int focus = MenuArena_TestForCurrentBonusMatch();
	if (focus == -1) {
		if (MenuArena_IsCurrentTournmentComplete()) {
			focus = MenuArena_TestForIncompleteBonusMatch();
			if (focus == -1)
				focus = MenuArena_TestForNewBonusMatch();
		} else {
			focus = MenuArena_DetermineTournamentFocus();
		}
	}
	return focus == -1 ? 0 : focus;
}

extern "C" GAME_SECTION(MenuArena_IsCurrentTournmentComplete) bool MenuArena_IsCurrentTournmentComplete()
{
	arenaGroup_t *group = &groups[MenuArena_DetermineCurrentTournament()];
	arenaPlayer_t *data = &arenaPlayers[GetCurrentCanvas()];
	return MF_GetMissionStat(data->planet, group->finalMission)->completes != 0;
}

extern "C" GAME_SECTION(MenuArena_DetermineCurrentTournament) int MenuArena_DetermineCurrentTournament()
{
	arenaPlayer_t *data = &arenaPlayers[GetCurrentCanvas()];
	int current = -1;
	for (int i = 0; i < 5; ++i) {
		int status = MF_GetMissionStat(data->planet, groups[i].missions[0])->status;
		if ((status >> 1) & 1)
			current = i;
	}
	return current;
}

extern "C" GAME_SECTION(MenuArena_GetTournamentHubMission) int MenuArena_GetTournamentHubMission(int tournament)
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
	return mission;
}

extern "C" GAME_SECTION(MenuArena_IsMissionInHub) bool MenuArena_IsMissionInHub(int mission)
{
	return mission < 8;
}

extern "C" GAME_SECTION(MenuArena_DetermineTournamentFocus) int MenuArena_DetermineTournamentFocus()
{
	arenaPlayer_t *data = &arenaPlayers[GetCurrentCanvas()];
	int focus = -1;
	int target = -1;
	int tournament = MenuArena_DetermineCurrentTournament();
	int active = mf_activeMissionIndex;
	if (MenuArena_IsMissionInHub(active)) {
		arenaGroup_t *group = &groups[tournament];
		bool searching = true;
		for (int i = 0; i < group->count; ++i) {
			if (searching && !MF_GetMissionStat(1, group->missions[i])->completes) {
				target = group->missions[i];
				searching = false;
			}
		}
	} else {
		target = active;
	}
	for (int j = 0; j < getCount(&data->list); ++j) {
		if (focus == -1) {
			arenaEntry_t *entry = getArenaItem(&data->list, j)->pData;
			if (entry->type == 1)
				continue;
			if (entry->link == target)
				focus = j;
		}
	}
	return focus;
}

extern "C" GAME_SECTION(MenuArena_TestForCurrentBonusMatch) int MenuArena_TestForCurrentBonusMatch()
{
	arenaPlayer_t *data = &arenaPlayers[GetCurrentCanvas()];
	int active = mf_activeMissionIndex;
	int focus = -1;
	for (int i = 0; i < getCount(&data->list); ++i) {
		if (focus == -1) {
			arenaEntry_t *entry = getArenaItem(&data->list, i)->pData;
			if (entry->type == 1)
				continue;
			if (entry->link == active)
				focus = i;
		}
	}
	return focus;
}

extern "C" GAME_SECTION(MenuArena_TestForIncompleteBonusMatch) int MenuArena_TestForIncompleteBonusMatch()
{
	arenaPlayer_t *data = &arenaPlayers[GetCurrentCanvas()];
	int focus = -1;
	for (int i = 0; i < getCount(&data->list); ++i) {
		if (focus == -1) {
			arenaEntry_t *entry = getArenaItem(&data->list, i)->pData;
			if (entry->type == 1)
				continue;
			arenaMissionDef_t *mission = GetMissionDef(ConvertMissionIndex(data->planet, entry->link));
			if (!mission->bonus)
				continue;
			if (entry->complete)
				continue;
			if (!entry->isNew)
				focus = i;
		}
	}
	return focus;
}

extern "C" GAME_SECTION(MenuArena_TestForNewBonusMatch) int MenuArena_TestForNewBonusMatch()
{
	arenaPlayer_t *data = &arenaPlayers[GetCurrentCanvas()];
	int focus = -1;
	for (int i = 0; i < getCount(&data->list); ++i) {
		if (focus == -1) {
			arenaEntry_t *entry = getArenaItem(&data->list, i)->pData;
			if (entry->type == 1)
				continue;
			arenaMissionDef_t *mission = GetMissionDef(ConvertMissionIndex(data->planet, entry->link));
			if (!mission->bonus)
				continue;
			if (entry->isNew)
				focus = i;
		}
	}
	return focus;
}

extern "C" GAME_SECTION(MenuArena_UpdateCurrentArena) void MenuArena_UpdateCurrentArena()
{
	int player = GetCurrentCanvas();
	arenaPlayer_t *data = &arenaPlayers[player];
	arenaList_t *list = &data->list;
	if (list->count > 0) {
		arenaItem_t *item = getArenaItem(list, -1);
		arenaEntry_t *entry = item->pData;
		if (entry) {
			arenaMissionDef_t *def = GetMissionDef(ConvertMissionIndex(data->planet, entry->link));
			SetText(Element(&MenuArena_Screen, 48), msg_string(def->description));
			SetVisibility(Element(&MenuArena_Screen, 48), true);
			int points = MF_AllocatePointReward(data->planet, entry->link);
			int bolts = MF_AllocateMissionBoltReward(data->planet, entry->link);
			GuiMain_PrintCommaNumber(rewardPoints, points, false);
			GuiMain_PrintCommaNumber(rewardBolts, bolts, false);
			SetText(Element(&MenuArena_Screen, 40), rewardPoints);
			SetText(Element(&MenuArena_Screen, 32), rewardBolts);
			SetText(Element(&MenuArena_Screen, 49), msg_string(0x300f));
			SetText(Element(&MenuArena_Screen, 50), msg_string(0x3010));
			SetVisibility(Element(&MenuArena_Screen, 40), true);
			SetVisibility(Element(&MenuArena_Screen, 32), true);
			ST_MissionRewardData rewards[2];
			int count = ST_GetMissionRewards(rewards, data->planet, entry->link, false);
			for (int i = 0; i < 2; ++i) {
				GuiMain_SetupReward(&rewards[i]);
				SetVisibility(Element(&MenuArena_Screen, rewardIds[i]), i < count);
				SetTexture(Element(&MenuArena_Screen, rewardIds[i]), rewards[i].iIcon);
				SetColor(Element(&MenuArena_Screen, rewardIds[i]), rewards[i].iColor);
			}
		}
	}
	arenaPlayers[player].update &= ~2;
}

extern "C" GAME_SECTION(MenuArena_GetStatusColor) u32 MenuArena_GetStatusColor(arenaEntry_t *entry, bool bonus)
{
	if (entry->locked)
		return 0x80404040;
	if (bonus)
		return 0x808080f0;
	if (!entry->isNew)
		return !entry->complete ? 0x80d0d0d0 : 0x80808080;
	return 0x8080f0f0;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004C7120,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(MenuArena_GetStatusIcon) int MenuArena_GetStatusIcon(arenaEntry_t *entry, bool bonus)
{
	if (entry->locked)
		return 0x754b;
	if (bonus)
		return 0x756e;
	if (!entry->isNew)
		return !entry->complete ? 0 : 0x754a;
	return 0x7546;
}

extern "C" GAME_SECTION(MenuArena_ChangeArena) void MenuArena_ChangeArena(bool previous)
{
	int player = GetCurrentCanvas();
	arenaPlayer_t *data = &arenaPlayers[player];
	if (getCount(&data->list) > 1) {
		if (previous)
			FocusPrev(&data->list);
		else
			FocusNext(&data->list);
		if (data->list.count > 1)
			GuiMain_PlaySound(10);
		else
			GuiMain_PlaySound(4);
		arenaPlayers[player].update |= 3;
	}
}

extern "C" GAME_SECTION(MenuArena_HandleInput) void MenuArena_HandleInput()
{
	bool previous = false;
	switch (GuiMain_GetMenuCommand(6)) {
	case 1:
		MenuArena_HandleSelect();
		break;
	case 2:
		FUN_004c72e0();
		break;
	case 5:
		previous = true;
		// Fall through.
	case 6:
		MenuArena_ChangeArena(previous);
		break;
	case 4:
		MenuArena_HandleSkillsButton();
		break;
	case 13:
		MenuArena_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(FUN_004c72e0) void FUN_004c72e0()
{
	int mission = mf_activeMissionIndex;
	if (mission == -1)
		return;
	int arena = !g_gameType && g_gameRules == 1 ? 21 : 1;
	if (Level == arena && mission < 8 && LevelChunk[0] == 1) {
		GuiMain_PlaySound(7);
		FUN_0049e790(4, msg_string(0x362e), MenuArena_CancelConfirmationCMD, 3, 0, false, -1.0f, false);
	} else {
		GuiMenu_PopScreen(GetCurrentCanvas());
	}
}

extern "C" GAME_SECTION(MenuArena_CancelConfirmationCMD) void MenuArena_CancelConfirmationCMD(void *arg)
{
	if (arg) {
		g_fromOtherScreen = 0;
		GuiMain_PlaySound(14);
		MenuArena_SwitchFromHere();
	} else {
		GuiMain_PlaySound(12);
	}
}

extern "C" GAME_SECTION(MenuArena_SystemCancel) void MenuArena_SystemCancel()
{
	int mission = mf_activeMissionIndex;
	if (mission == -1)
		return;
	int player = GetCurrentCanvas();
	int arena = !g_gameType && g_gameRules == 1 ? 21 : 1;
	if (Level == arena && mission < 8 && LevelChunk[0] == 1) {
		GuiMain_PlaySound(7);
		FUN_0049e790(4, msg_string(0x362e), MenuArena_SystemCancelConfirmationCMD, 3, 0, false, -1.0f, false);
	} else {
		GuiMain_SetMainMenuSoundFlag();
		g_fromMissionScreen = 0;
		g_fromPlanetScreen = 0;
		g_fromOtherScreen = 0;
		GuiMenu_CloseMenu(player, -1);
	}
}

extern "C" GAME_SECTION(MenuArena_SystemCancelConfirmationCMD) void MenuArena_SystemCancelConfirmationCMD(void *arg)
{
	if (arg) {
		GuiMain_SetMainMenuSoundFlag();
		g_fromMissionScreen = 0;
		g_fromPlanetScreen = 0;
		g_fromOtherScreen = 0;
		GuiMain_PlaySound(14);
		MenuArena_SwitchFromHere();
	} else {
		GuiMain_PlaySound(12);
	}
}

extern "C" GAME_SECTION(MenuArena_ChangeMission) void MenuArena_ChangeMission()
{
	arenaPlayer_t *data = &arenaPlayers[0];
	arenaEntry_t *entry = getArenaItem(&data->list, -1)->pData;
	g_fromMissionScreen = false;
	g_fromOtherScreen = false;
	g_fromPlanetScreen = false;
	GuiMain_SetMainMenuSoundFlag();
	MenuArena_SwitchFromHere();
	int current = Level % 20;
	int level = 1;
	if (!g_gameType && g_gameRules == 1)
		level = 21;
	int mission = entry->link;
	if (current == 1) {
		MF_SetupSwitchMissionIndex(mission);
	} else {
		arenaTransport_t *transport = (arenaTransport_t *)MobyGetInterface___dupe2(0x208a, 0, sizeof(arenaTransport_t));
		if (transport && transport->LeavePlanet && transport->GetTransportMoby && transport->GetTransportMoby())
			transport->LeavePlanet(level, mission, true);
		else
			SwitchToLevel(level, true, mission);
	}
}

extern "C" GAME_SECTION(MenuArena_ChangeMissionCMD) void MenuArena_ChangeMissionCMD(void *arg)
{
	if (arg) {
		GuiMain_PlaySound(14);
		MenuArena_ChangeMission();
	} else {
		GuiMain_PlaySound(12);
	}
}

static inline bool arenaMissionChanged(const bool &different, int active, arenaEntry_t *entry)
{
	return !different && active != entry->link;
}

extern "C" GAME_SECTION(MenuArena_HandleSelect) void MenuArena_HandleSelect()
{
	arenaPlayer_t *data = &arenaPlayers[GetCurrentCanvas()];
	arenaList_t *list = &data->list;
	if (list->count > 0) {
		arenaItem_t *item = getArenaItem(list, -1);
		arenaEntry_t *entry = item->pData;
		if (!entry->locked) {
			int active = mf_activeMissionIndex;
			bool different = Level % 20 != 1;
			bool change = arenaMissionChanged(different, active, entry);
			int prompt;
			if (different) {
				GuiMain_PlaySound(7);
				prompt = 0x3056;
			} else if (change) {
				if (active == -1 || (active < 8 && LevelChunk[0] == 1)) {
					MenuArena_ChangeMission();
					return;
				}
				GuiMain_PlaySound(7);
				prompt = 0x3057;
			} else {
				GuiMain_PlaySound(7);
				prompt = 0x305b;
			}
			FUN_0049e790(4, msg_string(prompt), MenuArena_ChangeMissionCMD, 3, 0, false, -1.0f, false);
		} else {
			GuiMain_PlaySound(4);
		}
	}
}

extern "C" GAME_SECTION(MenuArena_HandleSkillsButton) void MenuArena_HandleSkillsButton()
{
	int player = GetCurrentCanvas();
	g_fromMissionScreen = 1;
	g_fromOtherScreen = 1;
	g_missionsToSkillsScreen = 1;
	GuiMenu_PushScreen(player, 21);
}

extern "C" GAME_SECTION(MenuArena_CreateWidgets) void MenuArena_CreateWidgets()
{
	arenaPlayer_t *data = &arenaPlayers[GetCurrentCanvas()];
	Create___dupe3(&MenuArena_Screen, 47, -1);
	SetCanvasLayer(15, MenuArena_Screen);
	sprintf(arenaTitle, arenaFormat, msg_string(0x2ee9), msg_string(0x2350), msg_string(0x234f));
	SetText(Element(&MenuArena_Screen, 44), arenaTitle);
	SetColor(Element(&MenuArena_Screen, 44), 0x80d0d0d0);
	SetText(Element(&MenuArena_Screen, 33), msg_string(0x3009));
	SetText(Element(&MenuArena_Screen, 31), msg_string(0x300a));
	SetText(Element(&MenuArena_Screen, 34), msg_string(0x300b));
	SetText(Element(&MenuArena_Screen, 29), msg_string(0x305a));
	SetColor(Element(&MenuArena_Screen, 34), 0x80d0d0d0);
	SetColor(Element(&MenuArena_Screen, 29), 0x80d0d0d0);
	SetVisibility(Element(&MenuArena_Screen, 16), false);
	SetVisibility(Element(&MenuArena_Screen, 17), false);
	SetVisibility(Element(&MenuArena_Screen, 18), false);
	SetText(Element(&MenuArena_Screen, 43), msg_string(0x300c));
	SetText(Element(&MenuArena_Screen, 35), msg_string(0x300d));
	SetText(Element(&MenuArena_Screen, 39), msg_string(0x2f07));
	SetText(Element(&MenuArena_Screen, 37), msg_string(0x2f08));
	SetText(Element(&MenuArena_Screen, 46), msg_string(0x2f18));
	SetColor(Element(&MenuArena_Screen, 43), 0x80d0d0d0);
	SetColor(Element(&MenuArena_Screen, 39), 0x80d0d0d0);
	SetColor(Element(&MenuArena_Screen, 37), 0x80d0d0d0);
	SetColor(Element(&MenuArena_Screen, 35), 0x80d0d0d0);
	SetColor(Element(&MenuArena_Screen, 46), 0x80d0d0d0);
	ST_MissionRewardData *reward = ST_GetMissionRewardData(7);
	SetTexture(Element(&MenuArena_Screen, 19), reward->iIcon);
	SetColor(Element(&MenuArena_Screen, 19), reward->iColor);
	reward = ST_GetMissionRewardData(8);
	SetTexture(Element(&MenuArena_Screen, 20), reward->iIcon);
	SetColor(Element(&MenuArena_Screen, 20), reward->iColor);
	reward = ST_GetMissionRewardData(9);
	SetTexture(Element(&MenuArena_Screen, 21), reward->iIcon);
	SetColor(Element(&MenuArena_Screen, 21), reward->iColor);
	reward = ST_GetMissionRewardData(10);
	SetTexture(Element(&MenuArena_Screen, 22), reward->iIcon);
	SetColor(Element(&MenuArena_Screen, 22), reward->iColor);
	SetTextAreaAutoScrollControl(Element(&MenuArena_Screen, 48), true, true, true, false, false, false, false, false);
	SetDropShadow(Element(&MenuArena_Screen, 48), true);
	SetTextAreaScrollSpeeds(Element(&MenuArena_Screen, 48), 0.00031f, 180, 10);
	MenuArena_SetupStanding();
	SetVisibility(Element(&MenuArena_Screen, 48), false);
	SetVisibility(Element(&MenuArena_Screen, 40), false);
	SetVisibility(Element(&MenuArena_Screen, 32), false);
	data->top = PIB_GetImage(&arenaImages[1], -1);
	SetTexture(Element(&MenuArena_Screen, 12), 1);
	SetRectangleDataSource(Element(&MenuArena_Screen, 12), *data->top);
	data->footer = PIB_GetImage(&arenaImages[0], -1);
	SetTexture(Element(&MenuArena_Screen, 13), 1);
	SetRectangleDataSource(Element(&MenuArena_Screen, 13), *data->footer);
	SetText(Element(&MenuArena_Screen, 52), msg_string(0x350f));
	SetText(Element(&MenuArena_Screen, 53), msg_string(0x350e));
}

extern "C" GAME_SECTION(MenuArena_SetupStanding) void MenuArena_SetupStanding()
{
	GuiMain_PrintCommaNumber(arenaPoints, HeroSave.points, false);
	GuiMain_PrintCommaNumber(arenaBolts, HeroSave.bolts, false);
	SetText(Element(&MenuArena_Screen, 38), arenaPoints);
	SetText(Element(&MenuArena_Screen, 36), arenaBolts);
	SetColor(Element(&MenuArena_Screen, 38), 0x80d0d0d0);
	SetColor(Element(&MenuArena_Screen, 36), 0x80d0d0d0);
	arenaArmor.iType = ST_RWRD_ARMOR;
	arenaArmor.iSubType = HeroSave.progressionArmorLevel;
	GuiMain_SetupReward(&arenaArmor);
	SetText(Element(&MenuArena_Screen, 42), msg_string(arenaArmor.iName));
	SetColor(Element(&MenuArena_Screen, 42), 0x80d0d0d0);
	sprintf(greenCount, badgeFormat, HeroSave.greenBadges);
	sprintf(blueCount, badgeFormat, HeroSave.blueBadges);
	sprintf(goldCount, badgeFormat, HeroSave.goldBadges);
	sprintf(blackCount, badgeFormat, HeroSave.blackBadges);
	SetText(Element(&MenuArena_Screen, 24), greenCount);
	SetText(Element(&MenuArena_Screen, 25), blueCount);
	SetText(Element(&MenuArena_Screen, 26), goldCount);
	SetText(Element(&MenuArena_Screen, 27), blackCount);
	SetColor(Element(&MenuArena_Screen, 24), 0x80d0d0d0);
	SetColor(Element(&MenuArena_Screen, 25), 0x80d0d0d0);
	SetColor(Element(&MenuArena_Screen, 26), 0x80d0d0d0);
	SetColor(Element(&MenuArena_Screen, 27), 0x80d0d0d0);
}

extern "C" GAME_SECTION(MenuArena_ClearWidgets) void MenuArena_ClearWidgets()
{
	arenaPlayer_t *data = &arenaPlayers[GetCurrentCanvas()];
	ClearCanvasLayer(15);
	if (data->top) {
		PIB_DropImage(data->top);
		data->top = 0;
	}
	if (data->footer) {
		PIB_DropImage(data->footer);
		data->footer = 0;
	}
}

extern "C" GAME_SECTION(MenuArena_Init) void MenuArena_Init()
{
	FastMemSet(arenaPlayers, 0, sizeof(arenaPlayers));
}

extern "C" GAME_SECTION(MenuArena_Start) void MenuArena_Start(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuArenaState(player));
	StartThread___dupe3(GetMenuArenaState(player));
	SetCurrentCanvas(previous);
	if (!g_missionsToSkillsScreen)
		GuiMain_PlaySound(5);
	else
		g_missionsToSkillsScreen = 0;
	arenaPlayers[player].update |= 4;
}

extern "C" GAME_SECTION(MenuArena_Stop) void MenuArena_Stop(int player)
{
	arenaPlayers[player].state = 2;
	if (!g_missionsToSkillsScreen) {
		if (g_fromPlanetScreen)
			GuiMain_PlaySound(8);
		else
			GuiMain_PlaySound(6);
	}
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004C82C0,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
