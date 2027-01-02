#include "common.h"
#include "types.h"
#include "game_section.h"
#include "menucallbacks.h"

typedef struct skillFile {
	/* 0x00 */ int offset;
	/* 0x04 */ int length;
} skillFile_t;

typedef struct skillEntry {
	/* 0x00 */ u8 locked;
	/* 0x04 */ int titleId;
	/* 0x08 */ int descId;
	/* 0x0c */ u8 completed;
	/* 0x0d */ char bolts[64];
} skillEntry_t;

typedef struct skillItem {
	/* 0x00 */ u8 bEnabled;
	/* 0x04 */ int panel;
	/* 0x08 */ skillEntry_t *pData;
	/* 0x0c */ u8 bDirty;
	/* 0x0d */ u8 bCreated;
	/* 0x10 */ float fOffset;
	/* 0x14 */ float fHalfSize;
} skillItem_t;

typedef struct skillList {
	/* 0x00 */ u8 box[0x2c];
	/* 0x2c */ u32 frame;
	/* 0x30 */ u8 reserved[4];
	/* 0x34 */ skillItem_t *items;
	/* 0x38 */ u8 settings[0x18];
	/* 0x50 */ int count;
	/* 0x54 */ int focus;
	/* 0x58 */ int updates;
	/* 0x5c */ float idealOffset;
	/* 0x60 */ float offset;
	/* 0x64 */ int firstVisible;
	/* 0x68 */ int lastVisible;
} skillList_t;

typedef struct skillPlayer {
	/* 0x000 */ int iState;
	/* 0x004 */ int iCursor;
	/* 0x008 */ int iUpdate;
	/* 0x00c */ DataSource *image;
	/* 0x010 */ DataSource *plate;
	/* 0x014 */ DataSource *footer;
	/* 0x018 */ skillItem_t items[165];
	/* 0x0f90 */ skillList_t list;
	/* 0x0ffc */ char acquired[64];
} skillPlayer_t;

typedef struct skillPointInfo {
	/* 0x00 */ int name;
	/* 0x04 */ int desc;
	/* 0x08 */ int difficulty;
	/* 0x0c */ int bolts;
	/* 0x10 */ int xp;
	/* 0x14 */ u8 completed;
} skillPointInfo_t;

typedef struct skillLevel {
	/* 0x00 */ int level;
	/* 0x04 */ int name;
	/* 0x08 */ int title;
	/* 0x0c */ u8 remaining[0x2c];
} skillLevel_t;

extern "C" {
	extern int mf_activeMissionIndex;
	extern u8 g_planetToSkillsScreen;
	extern u8 g_missionsToSkillsScreen;
	extern u8 g_fromPlanetScreen;
	extern u8 g_fromMissionScreen;
	u8 g_fromOtherScreen __asm__("g_fromOtherScreen") GAME_GP_DATA = 0;
	extern int g_planetIndex;
	extern int Level;
	extern char boltFormat[] __asm__("D_21FAC0");
	extern char countFormat[] __asm__("D_21FAC8");
	int ConvertLevelIndex(int);
	int ConvertToLevelIndex(int);
	skillLevel_t *GetLevelDef(int);
	int ST_GetNumAcquiredSkillPoints___dupe2(int);
	void ST_GetSkillPointInfo(int, int, skillPointInfo_t &);
	void FastMemSet(void *, int, int);
	int sprintf(char *, const char *, ...);
	extern skillPlayer_t skillPlayers[4] __asm__("D_0030F820");
	extern skillEntry_t skillEntries[] __asm__("D_00313910");
	extern skillFile_t backgroundFiles[] __asm__("D_001CDAB8");
	struct moby;
	void SetTarget___dupe2(skillList_t *, u32 target, bool jump);
	void SetShown(skillList_t *, bool);
	void SetFocus(skillList_t *, int);
	bool Update___dupe61(skillList_t *);
	void GetFocusRect(skillList_t *, float &, float &, float &, float &);
	void GuiSupport_SetCursorTarget(int, int, float, float, float, float, bool);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	void GuiSupport_DetachCursor(int, int, int, bool);
	int GuiMain_GetBaseFrame(int);
	void SetFrame(int *, float, int);
	short sound_CorePlay(u32, u32, moby *);
	int sound_Update();
	void MenuSkills_UpdateSkillCB(skillList_t *, skillItem_t *, int);
	void MenuSkills_UpdateCursors();
	u32 MenuSkills_GetStatusColor(skillEntry_t *);
	extern skillFile_t skillFiles[] __asm__("D_001CDA20");
	extern int MenuSkills_Screen;
	void ExitState(GuiState &state);
	void GuiSupport_ShowCursors(int player, int count);
	void GuiSupport_ShowFrames(int player, int count);
	void GuiSupport_SetFrameTarget___dupe2(int player, int frame, int target);
	void GuiMenu_StartNextScreen(int player);
	int GuiMain_GetMenuCommand(int exception);
	void Create___dupe2(skillList_t *list, skillItem_t *items, int count,
		void (*update)(skillList_t *, skillItem_t *, int), int source, int bounds);
	void Create___dupe3(int *panel, int screen, int canvas);
	void Insert(skillList_t *list, void *data, int index);
	void FocusPrev(skillList_t *list);
	void FocusNext(skillList_t *list);
	u32 Element(int *panel, int index);
	void PIB_DropImage(DataSource *image);
	DataSource *PIB_GetImage(skillFile_t *file, int sector);
	char *msg_string(int id);
	void MenuSkills_CreateWidgets();
	void MenuSkills_ClearWidgets();
	void MenuSkills_ChangeSkill(bool previous);
	void MenuSkills_UpdateSkillsList();
	void MenuSkills_UpdateCurrentSkill();
	void MenuSkills_HandleInput();
	void MenuSkills_SystemCancel();
	void Init___dupe22(GuiState &);
	void Deinit___dupe23(GuiState &);
	void Update___dupe85(GuiState &);
	extern GuiState menuSkillsState0 __asm__("D_0030F7C0");
	int menuSkillsState0Ready __asm__("MenuSkillsState0_guard") GAME_GP_DATA = 0;
	extern GuiState menuSkillsState1 __asm__("D_0030F7D8");
	int menuSkillsState1Ready __asm__("MenuSkillsState1_guard") GAME_GP_DATA = 0;
	extern GuiState menuSkillsState2 __asm__("D_0030F7F0");
	int menuSkillsState2Ready __asm__("MenuSkillsState2_guard") GAME_GP_DATA = 0;
	extern GuiState menuSkillsState3 __asm__("D_0030F808");
	int menuSkillsState3Ready __asm__("MenuSkillsState3_guard") GAME_GP_DATA = 0;
	extern GuiState *menuSkillsStateTable[4] __asm__("D_21FAB0");
}

extern "C" GAME_SECTION(GetMenuSkillsState) GuiState &GetMenuSkillsState(int index)
{
	if (!menuSkillsState0Ready) {
		initScreenState(&menuSkillsState0, Init___dupe22, Deinit___dupe23, Update___dupe85, 0, 0);
		register int ready __asm__("$3") = 1;
		menuSkillsState0Ready = ready;
	}
	if (!menuSkillsState1Ready) {
		initScreenState(&menuSkillsState1, Init___dupe22, Deinit___dupe23, Update___dupe85, 0, 0);
		register int ready __asm__("$3") = 1;
		menuSkillsState1Ready = ready;
	}
	if (!menuSkillsState2Ready) {
		initScreenState(&menuSkillsState2, Init___dupe22, Deinit___dupe23, Update___dupe85, 0, 0);
		register int ready __asm__("$3") = 1;
		menuSkillsState2Ready = ready;
	}
	if (!menuSkillsState3Ready) {
		initScreenState(&menuSkillsState3, Init___dupe22, Deinit___dupe23, Update___dupe85, 0, 0);
		register int ready __asm__("$3") = 1;
		menuSkillsState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuSkillsStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(MenuSkills_Init) void MenuSkills_Init()
{
	FastMemSet(skillPlayers, 0, sizeof(skillPlayers));
}

extern "C" GAME_SECTION(MenuSkills_Start) void MenuSkills_Start(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuSkillsState(player));
	StartThread___dupe3(GetMenuSkillsState(player));
	SetCurrentCanvas(previous);
	GuiMain_PlaySound(11);
}

extern "C" GAME_SECTION(MenuSkills_Stop) void MenuSkills_Stop(int player)
{
	skillPlayers[player].iState = 2;
	GuiMain_PlaySound(12);
}

static inline int getSkillCount(int planet)
{
	int level = ConvertToLevelIndex(planet);
	return level == 15 || level == 35 ? 0 : 15;
}

static inline int getCount(skillList_t *list)
{
	return list->count;
}

static inline void addFrame(int *screen, int frame)
{
	AddFrameToContainer(*screen, frame);
}

static inline int getFrame(skillList_t *list)
{
	return list->frame;
}

static inline int getContainer(int *panel)
{
	return *panel;
}

extern "C" GAME_SECTION(Init___dupe22) void Init___dupe22(GuiState &state)
{
	int player = GetCurrentCanvas();
	skillPlayer_t *data = &skillPlayers[player];
	skillPointInfo_t info;
	MenuSkills_CreateWidgets();
	if (!g_planetToSkillsScreen && !g_missionsToSkillsScreen)
		g_planetIndex = ConvertLevelIndex(Level);
	data->iState = 1;
	data->iCursor = 0;
	Create___dupe2(&data->list, data->items, getSkillCount(g_planetIndex), MenuSkills_UpdateSkillCB, 39, 1);
	addFrame(&MenuSkills_Screen, getFrame(&data->list));
	SetTarget___dupe2(&data->list, Element(&MenuSkills_Screen, 11), true);
	SetShown(&data->list, true);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&MenuSkills_Screen, 12));
	GuiSupport_ShowFrames(player, 1);
	GuiSupport_AttachCursor(player, 0, getContainer(&MenuSkills_Screen), Element(&MenuSkills_Screen, 12), false);
	GuiSupport_ShowCursors(player, 1);
	data->plate = PIB_GetImage(&skillFiles[ConvertToLevelIndex(g_planetIndex)], -1);
	SetTexture(Element(&MenuSkills_Screen, 13), 1);
	SetRectangleDataSource(Element(&MenuSkills_Screen, 13), *data->plate);
	for (int i = 0; i < getSkillCount(g_planetIndex); ++i) {
		ST_GetSkillPointInfo(ConvertToLevelIndex(g_planetIndex), i, info);
		skillEntry_t *entry = &skillEntries[i];
		Insert(&data->list, entry, -1);
		// Retail refreshes the skill information after insertion.
		ST_GetSkillPointInfo(ConvertToLevelIndex(g_planetIndex), i, info);
		entry->titleId = info.name;
		entry->descId = info.desc;
		entry->completed = info.completed;
		sprintf(entry->bolts, boltFormat, info.bolts, msg_string(0x282));
	}
	if (getCount(&data->list) > 0)
		SetFocus(&data->list, 0);
	data->image = PIB_GetImage(&backgroundFiles[14], -1);
	SetTexture(Element(&MenuSkills_Screen, 4), 1);
	SetRectangleDataSource(Element(&MenuSkills_Screen, 4), *data->image);
	data->footer = PIB_GetImage(&backgroundFiles[0], -1);
	SetTexture(Element(&MenuSkills_Screen, 1), 1);
	SetRectangleDataSource(Element(&MenuSkills_Screen, 1), *data->footer);
	sprintf(data->acquired, countFormat,
		ST_GetNumAcquiredSkillPoints___dupe2(ConvertToLevelIndex(g_planetIndex)),
		getSkillCount(g_planetIndex));
	SetText(Element(&MenuSkills_Screen, 17), data->acquired);
	skillLevel_t *level = GetLevelDef(g_planetIndex);
	SetText(Element(&MenuSkills_Screen, 18), 0);
	if (level)
		SetText(Element(&MenuSkills_Screen, 18), msg_string(level->title));
	data->iUpdate = 7;
}

extern "C" GAME_SECTION(Deinit___dupe23) void Deinit___dupe23(GuiState &state)
{
	int player = GetCurrentCanvas();
	skillPlayer_t *data = &skillPlayers[player];
	data->iUpdate = 0;
	GuiSupport_DetachCursor(player, 0, MenuSkills_Screen, false);
	MenuSkills_ClearWidgets();
	if (data->image) {
		PIB_DropImage(data->image);
		data->image = 0;
	}
	if (data->plate) {
		PIB_DropImage(data->plate);
		data->plate = 0;
	}
	if (data->footer) {
		PIB_DropImage(data->footer);
		data->footer = 0;
	}
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(Update___dupe85) void Update___dupe85(GuiState &state)
{
	int player = GetCurrentCanvas();
	skillPlayer_t *data = &skillPlayers[player];
	switch (data->iState) {
	case 1:
		data->iState = 0;
		break;
	case 2:
		ExitState(state);
		break;
	case 0:
		MenuSkills_HandleInput();
		break;
	}
	if (data->iUpdate & 1)
		MenuSkills_UpdateSkillsList();
	if (data->iUpdate & 2)
		MenuSkills_UpdateCurrentSkill();
	Update___dupe61(&data->list);
	if (data->iUpdate & 4)
		MenuSkills_UpdateCursors();
}

extern "C" GAME_SECTION(MenuSkills_UpdateSkillCB) void MenuSkills_UpdateSkillCB(skillList_t *list, skillItem_t *item, int index)
{
	skillEntry_t *entry = item->pData;
	SetText(Element(&item->panel, 2), msg_string(entry->titleId));
	if (entry->completed) {
		SetVisibility(Element(&item->panel, 3), true);
		SetTexture(Element(&item->panel, 3), 0x754a);
	} else {
		SetVisibility(Element(&item->panel, 3), false);
	}
	if (index == list->focus)
		SetColor(Element(&item->panel, 2), 0x80d0d0d0);
	else
		SetColor(Element(&item->panel, 2), MenuSkills_GetStatusColor(entry));
}

extern "C" GAME_SECTION(MenuSkills_UpdateSkillsList) void MenuSkills_UpdateSkillsList()
{
	skillPlayer_t *data = &skillPlayers[GetCurrentCanvas()];
	data->iUpdate &= ~1;
}

static inline skillItem_t *getFocusedItem(skillList_t *list)
{
	if (list->focus < 0)
		return 0;
	return &list->items[list->focus];
}

extern "C" GAME_SECTION(MenuSkills_UpdateCurrentSkill) void MenuSkills_UpdateCurrentSkill()
{
	skillPlayer_t *data = &skillPlayers[GetCurrentCanvas()];
	skillEntry_t *entry = getFocusedItem(&data->list)->pData;
	SetText(Element(&MenuSkills_Screen, 16), msg_string(entry->descId));
	SetText(Element(&MenuSkills_Screen, 19), entry->bolts);
	data->iUpdate &= ~2;
}

extern "C" GAME_SECTION(MenuSkills_UpdateCursors) void MenuSkills_UpdateCursors()
{
	int player = GetCurrentCanvas();
	skillPlayer_t *data = &skillPlayers[player];
	float x, y, w, h;
	GetFocusRect(&data->list, x, y, w, h);
	GuiSupport_SetCursorTarget(player, 0, x, y, w, h, false);
	data->iUpdate &= ~4;
}

extern "C" GAME_SECTION(MenuSkills_GetStatusColor) u32 MenuSkills_GetStatusColor(skillEntry_t *item)
{
	return !item->completed ? 0x80808080 : 0x80404040;
}

extern "C" GAME_SECTION(MenuSkills_ChangeSkill) void MenuSkills_ChangeSkill(bool previous)
{
	skillPlayer_t *data = &skillPlayers[GetCurrentCanvas()];
	skillList_t *list = &data->list;
	if (list->count > 1) {
		if (previous)
			FocusPrev(list);
		else
			FocusNext(list);
		sound_CorePlay(0, 0, 0);
		sound_Update();
		data->iUpdate |= 6;
	}
}

extern "C" GAME_SECTION(MenuSkills_HandleInput) void MenuSkills_HandleInput()
{
	int player = GetCurrentCanvas();
	bool previous = false;
	switch (GuiMain_GetMenuCommand(6)) {
	case 1:
		break;
	case 2:
		GuiMenu_PopScreen(player);
		break;
	case 5:
		previous = true;
		// Fall through.
	case 6:
		MenuSkills_ChangeSkill(previous);
		break;
	case 13:
		MenuSkills_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuSkills_SystemCancel) void MenuSkills_SystemCancel()
{
	if (mf_activeMissionIndex == -1)
		return;
	GuiMain_SetMainMenuSoundFlag();
	g_planetToSkillsScreen = 0;
	g_missionsToSkillsScreen = 0;
	g_fromPlanetScreen = 0;
	g_fromMissionScreen = 0;
	g_fromOtherScreen = 0;
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuSkills_CreateWidgets) void MenuSkills_CreateWidgets()
{
	int player = GetCurrentCanvas();
	Create___dupe3(&MenuSkills_Screen, 38, -1);
	SetCanvasLayer(15, MenuSkills_Screen);
	SetFrame(&MenuSkills_Screen, GuiMain_GetBaseFrame(player), -1);
	SetText(Element(&MenuSkills_Screen, 14), msg_string(0x2350));
	SetText(Element(&MenuSkills_Screen, 15), msg_string(0x2383));
	SetTextAreaAutoScrollControl(Element(&MenuSkills_Screen, 16), true, true, true,
		false, false, false, false, 0);
	SetDropShadow(Element(&MenuSkills_Screen, 16), true);
	SetTextAreaScrollSpeeds(Element(&MenuSkills_Screen, 16), 0.00031f, 180, 10);
}

extern "C" GAME_SECTION(MenuSkills_ClearWidgets) void MenuSkills_ClearWidgets()
{
	ClearCanvasLayer(15);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004CF200,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
