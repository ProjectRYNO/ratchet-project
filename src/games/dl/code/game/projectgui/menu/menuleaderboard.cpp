#include "common.h"
#include "types.h"
#include "game_section.h"
#include "menucallbacks.h"

typedef struct rankFile {
	/* 0x00 */ int offset;
	/* 0x04 */ int length;
} rankFile_t;

typedef struct rankEntry {
	/* 0x00 */ char *field;
	/* 0x04 */ char *valueText;
	/* 0x08 */ int value;
} rankEntry_t;

typedef struct ranking {
	/* 0x00 */ char *name;
	/* 0x04 */ int score;
	/* 0x08 */ int status;
} ranking_t;

typedef struct rankInterface {
	/* 0x00 */ void (*update)(int rank);
} rankInterface_t;

typedef struct statMission {
	/* 0x00 */ u8 data[9];
	/* 0x09 */ u8 completed;
	/* 0x0a */ u8 remaining[2];
} statMission_t;

typedef struct statLevel {
	/* 0x000 */ statMission_t missions[64];
	/* 0x300 */ u8 flags;
	/* 0x301 */ u8 remaining[3];
} statLevel_t;

typedef struct rankItem {
	/* 0x00 */ u8 bEnabled;
	/* 0x04 */ int panel;
	/* 0x08 */ rankEntry_t *pData;
	/* 0x0c */ u8 bDirty;
	/* 0x0d */ u8 bCreated;
	/* 0x10 */ float fOffset;
	/* 0x14 */ float fHalfSize;
} rankItem_t;

typedef struct rankList {
	/* 0x00 */ u8 box[0x2c];
	/* 0x2c */ u32 frame;
	/* 0x30 */ u8 reserved[4];
	/* 0x34 */ rankItem_t *items;
	/* 0x38 */ u8 settings[0x18];
	/* 0x50 */ int count;
	/* 0x54 */ int focus;
	/* 0x58 */ int updates;
	/* 0x5c */ float idealOffset;
	/* 0x60 */ float offset;
	/* 0x64 */ int firstVisible;
	/* 0x68 */ int lastVisible;
} rankList_t;

typedef struct rankPlayer {
	/* 0x000 */ int iState;
	/* 0x004 */ int iUpdate;
	/* 0x008 */ DataSource *image;
	/* 0x00c */ rankItem_t items[50];
	/* 0x4bc */ rankList_t list;
} rankPlayer_t;

extern "C" {
	extern rankPlayer_t rankPlayers[4] __asm__("D_0031E898");
	extern rankFile_t backgroundFiles[] __asm__("D_001CE1A8");
	void SetTarget___dupe2(rankList_t *, u32 target, bool jump);
	void SetShown(rankList_t *, bool);
	bool Update___dupe61(rankList_t *);
	void GetFocusRect(rankList_t *, float &, float &, float &, float &);
	void GuiSupport_SetCursorTarget(int, int, float, float, float, float, bool);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	void GuiSupport_DetachCursor(int, int, int, bool);
	void MenuLeaderboard_UpdateItemCB(rankList_t *, rankItem_t *, int);
	void MenuLeaderboard_UpdateCursor();
	extern int MenuLeaderboard_Screen;
	void ExitState(GuiState &state);
	void GuiSupport_ShowCursors(int player, int count);
	void GuiSupport_ShowFrames(int player, int count);
	void GuiSupport_SetFrameTarget___dupe2(int player, int frame, int target);
	void GuiMenu_StartNextScreen(int player);
	int GuiMain_GetMenuCommand(int exception);
	void Create___dupe2(rankList_t *list, rankItem_t *items, int count,
		void (*update)(rankList_t *, rankItem_t *, int), int source, int bounds);
	void Create___dupe3(int *panel, int screen, int canvas);
	u32 Element(int *panel, int index);
	void PIB_DropImage(DataSource *image);
	DataSource *PIB_GetImage(rankFile_t *file, int sector);
	char *msg_string(int id);
	void MenuLeaderboard_CreateWidgets();
	void MenuLeaderboard_ClearWidgets();
	void MenuLeaderboard_HandleInput();
	void MenuLeaderboard_SystemCancel();
	u8 statsOpen __asm__("D_21FC11") GAME_GP_DATA = 0;
	u8 showCursor __asm__("D_21FC10") GAME_GP_DATA = 0;
	int playerRank __asm__("D_21FC14") GAME_GP_DATA = 0;
	char playerScore[16] __asm__("D_221AF8") GAME_GP_DATA = {0};
	extern rankEntry_t entries[11] __asm__("D_0031FD38");
	extern rankEntry_t playerEntry __asm__("D_0031FDBC");
	extern char scoreText[11][15] __asm__("D_00320030");
	void GuiMain_PrintCommaNumber(char *, int, bool);
	void Clear(rankList_t *);
	void SetFocus(rankList_t *, int);
	void Insert(rankList_t *, void *, int);
	extern ranking_t rankings[13] __asm__("D_0031FF90");
	extern char buttonText[64] __asm__("D_0031E858");
	extern char buttonFormat[] __asm__("D_21FC18");
	extern int score[] __asm__("D_171B4C");
	extern u8 defeatedAt[2] __asm__("D_21DE1C");
	extern statLevel_t mf_levelStats[];
	int GetLevelMissionCount(int);
	int ConvertLevelIndex(int);
	void *MobyGetInterface___dupe2(int, int, int);
	void Help_Kill();
	void Help_KillMenuMessage();
	void GuiSupport_HideCursor(int player, int cursor);
	void GuiMenu_PushScreen(int, int);
	void MenuLeaderboard_HandleStatsButton();
	void MenuLeaderboard_Cancel();
	void FUN_004d7bc0();
	void MenuLeaderboard_SetupInitialList();
	void MenuLeaderboard_UpdateLeaderboard();
	int MenuLeaderboard_SortLeaderboard();
	int MenuLeaderboard_GetNumCompletedMissions();
	char *MenuLeaderboard_GetStatus(int);
	u32 MenuLeaderboard_GetStatusColor(int);
	void FastMemSet(void *, int, int);
	int sprintf(char *, const char *, ...);
	void Init___dupe29(GuiState &);
	void Deinit___dupe30(GuiState &);
	void FUN_004d7628(GuiState &);
	extern GuiState menuLeaderboardState0 __asm__("D_0031E7F8");
	int menuLeaderboardState0Ready __asm__("D_221AE4") GAME_GP_DATA = 0;
	extern GuiState menuLeaderboardState1 __asm__("D_0031E810");
	int menuLeaderboardState1Ready __asm__("D_221AE8") GAME_GP_DATA = 0;
	extern GuiState menuLeaderboardState2 __asm__("D_0031E828");
	int menuLeaderboardState2Ready __asm__("D_221AEC") GAME_GP_DATA = 0;
	extern GuiState menuLeaderboardState3 __asm__("D_0031E840");
	int menuLeaderboardState3Ready __asm__("D_221AF0") GAME_GP_DATA = 0;
	extern GuiState *menuLeaderboardStateTable[4] __asm__("D_21FC00");
}

extern "C" GAME_SECTION(GetMenuLeaderboardState) GuiState &GetMenuLeaderboardState(int index)
{
	if (!menuLeaderboardState0Ready) {
		initScreenState(&menuLeaderboardState0, Init___dupe29, Deinit___dupe30, FUN_004d7628, 0, 0);
		register int ready __asm__("$3") = 1;
		menuLeaderboardState0Ready = ready;
	}
	if (!menuLeaderboardState1Ready) {
		initScreenState(&menuLeaderboardState1, Init___dupe29, Deinit___dupe30, FUN_004d7628, 0, 0);
		register int ready __asm__("$3") = 1;
		menuLeaderboardState1Ready = ready;
	}
	if (!menuLeaderboardState2Ready) {
		initScreenState(&menuLeaderboardState2, Init___dupe29, Deinit___dupe30, FUN_004d7628, 0, 0);
		register int ready __asm__("$3") = 1;
		menuLeaderboardState2Ready = ready;
	}
	if (!menuLeaderboardState3Ready) {
		initScreenState(&menuLeaderboardState3, Init___dupe29, Deinit___dupe30, FUN_004d7628, 0, 0);
		register int ready __asm__("$3") = 1;
		menuLeaderboardState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuLeaderboardStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(MenuLeaderboard_Init) void MenuLeaderboard_Init()
{
	FastMemSet(rankPlayers, 0, sizeof(rankPlayers));
}

extern "C" GAME_SECTION(MenuLeaderboard_Start) void MenuLeaderboard_Start(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuLeaderboardState(player));
	StartThread___dupe3(GetMenuLeaderboardState(player));
	SetCurrentCanvas(previous);
	if (!statsOpen)
		GuiMain_PlaySound(11);
	else
		statsOpen = 0;
}

extern "C" GAME_SECTION(MenuLeaderboard_Stop) void MenuLeaderboard_Stop(int player)
{
	rankPlayers[player].iState = 1;
	if (!statsOpen)
		GuiMain_PlaySound(6);
}

static inline void addFrame(int *screen, int frame)
{
	AddFrameToContainer(*screen, frame);
}

static inline int getFrame(rankList_t *list)
{
	return list->frame;
}

static inline int getContainer(int *panel)
{
	return *panel;
}

extern "C" GAME_SECTION(Init___dupe29) void Init___dupe29(GuiState &state)
{
	int player = GetCurrentCanvas();
	rankPlayer_t *data = &rankPlayers[player];
	MenuLeaderboard_CreateWidgets();
	Create___dupe2(&data->list, data->items, 50, MenuLeaderboard_UpdateItemCB, 54, 1);
	addFrame(&MenuLeaderboard_Screen, getFrame(&data->list));
	SetTarget___dupe2(&data->list, Element(&MenuLeaderboard_Screen, 1), true);
	SetShown(&data->list, true);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&MenuLeaderboard_Screen, 7));
	GuiSupport_ShowFrames(player, 1);
	GuiSupport_AttachCursor(player, 0, getContainer(&MenuLeaderboard_Screen), Element(&MenuLeaderboard_Screen, 7), false);
	GuiSupport_ShowCursors(player, 1);
	data->iState = 0;
	data->iUpdate = 7;
}

extern "C" GAME_SECTION(Deinit___dupe30) void Deinit___dupe30(GuiState &state)
{
	Help_KillMenuMessage();
	int player = GetCurrentCanvas();
	rankPlayer_t *data = &rankPlayers[player];
	data->iUpdate = 0;
	GuiSupport_DetachCursor(player, 0, MenuLeaderboard_Screen, false);
	GuiSupport_ShowCursors(player, 1);
	MenuLeaderboard_ClearWidgets();
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(FUN_004d7628) void FUN_004d7628(GuiState &state)
{
	rankPlayer_t *data = &rankPlayers[GetCurrentCanvas()];
	int previous = data->iState;
	switch (previous) {
	case 0:
		data->iState = 2;
		break;
	case 1:
		Help_Kill();
		ExitState(state);
		break;
	case 2:
		MenuLeaderboard_HandleInput();
		break;
	}
	if (data->iUpdate & 1)
		FUN_004d7bc0();
	Update___dupe61(&data->list);
	if (data->iUpdate & 2)
		MenuLeaderboard_UpdateCursor();
	if (!previous) {
		rankInterface_t *meter = (rankInterface_t *)MobyGetInterface___dupe2(0x26ca, 0, sizeof(rankInterface_t));
		if (meter && meter->update)
			meter->update(playerRank);
	}
}

extern "C" GAME_SECTION(MenuLeaderboard_HandleInput) void MenuLeaderboard_HandleInput()
{
	switch (GuiMain_GetMenuCommand(6)) {
	case 2:
		MenuLeaderboard_Cancel();
		break;
	case 4:
		MenuLeaderboard_HandleStatsButton();
		break;
	case 13:
		MenuLeaderboard_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuLeaderboard_Cancel) void MenuLeaderboard_Cancel()
{
	GuiMenu_PopScreen(GetCurrentCanvas());
}

extern "C" GAME_SECTION(MenuLeaderboard_SystemCancel) void MenuLeaderboard_SystemCancel()
{
	GuiMain_SetMainMenuSoundFlag();
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuLeaderboard_HandleStatsButton) void MenuLeaderboard_HandleStatsButton()
{
	statsOpen = 1;
	GuiMenu_PushScreen(GetCurrentCanvas(), 23);
}

extern "C" GAME_SECTION(MenuLeaderboard_UpdateItemCB) void MenuLeaderboard_UpdateItemCB(rankList_t *list, rankItem_t *item, int index)
{
	rankEntry_t *entry = item->pData;
	SetText(Element(&item->panel, 2), entry->field);
	SetText(Element(&item->panel, 3), MenuLeaderboard_GetStatus(entry->value));
	SetText(Element(&item->panel, 4), entry->valueText);
	SetColor(Element(&item->panel, 3), MenuLeaderboard_GetStatusColor(entry->value));
}

extern "C" GAME_SECTION(MenuLeaderboard_UpdateCursor) void MenuLeaderboard_UpdateCursor()
{
	int player = GetCurrentCanvas();
	rankPlayer_t *data = &rankPlayers[player];
	if (showCursor) {
		float x, y, w, h;
		GetFocusRect(&data->list, x, y, w, h);
		GuiSupport_SetCursorTarget(player, 0, x, y, w, h, false);
	} else {
		GuiSupport_HideCursor(player, 0);
	}
	data->iUpdate &= ~2;
}

extern "C" GAME_SECTION(MenuLeaderboard_CreateWidgets) void MenuLeaderboard_CreateWidgets()
{
	rankPlayer_t *data = &rankPlayers[GetCurrentCanvas()];
	Create___dupe3(&MenuLeaderboard_Screen, 53, -1);
	SetCanvasLayer(15, MenuLeaderboard_Screen);
	data->image = PIB_GetImage(backgroundFiles, -1);
	SetTexture(Element(&MenuLeaderboard_Screen, 4), 1);
	SetRectangleDataSource(Element(&MenuLeaderboard_Screen, 4), *data->image);
	SetText(Element(&MenuLeaderboard_Screen, 11), msg_string(0x31de));
	SetText(Element(&MenuLeaderboard_Screen, 10), msg_string(0x31db));
	SetText(Element(&MenuLeaderboard_Screen, 8), msg_string(0x31dc));
	SetText(Element(&MenuLeaderboard_Screen, 9), msg_string(0x31dd));
	SetText(Element(&MenuLeaderboard_Screen, 13), msg_string(0x3469));
	sprintf(buttonText, buttonFormat, msg_string(0x3467), msg_string(0x2350));
	SetText(Element(&MenuLeaderboard_Screen, 12), buttonText);
}

extern "C" GAME_SECTION(MenuLeaderboard_ClearWidgets) void MenuLeaderboard_ClearWidgets()
{
	rankPlayer_t *data = &rankPlayers[GetCurrentCanvas()];
	ClearCanvasLayer(15);
	if (data->image) {
		PIB_DropImage(data->image);
		data->image = 0;
	}
}

// D29: 95/96 words. The score lookup adds the same base and offset in reverse order.
/* Not byte-exact yet: 1 instruction word differs. */
extern "C" GAME_SECTION(FUN_004d7bc0) void FUN_004d7bc0()
{
	rankPlayer_t *data = &rankPlayers[GetCurrentCanvas()];
	MenuLeaderboard_SetupInitialList();
	MenuLeaderboard_UpdateLeaderboard();
	playerRank = MenuLeaderboard_SortLeaderboard();
	Clear(&data->list);
	for (int i = 0; i < 11; ++i) {
		rankEntry_t *entry = &entries[i];
		Insert(&data->list, entry, -1);
		entry->field = rankings[i].name;
		entry->value = rankings[i].status;
		GuiMain_PrintCommaNumber(scoreText[i], rankings[i].score, false);
		entry->valueText = scoreText[i];
	}
	register int stride __asm__("$18") = sizeof(ranking_t);
	if (playerRank < 11) {
		showCursor = 1;
		SetFocus(&data->list, playerRank);
	}
	Insert(&data->list, &playerEntry, -1);
	u8 *base = (u8 *)rankings;
	GuiMain_PrintCommaNumber(playerScore, ((ranking_t *)(base + playerRank * stride))->score, false);
	playerEntry.field = ((ranking_t *)(base + playerRank * stride))->name;
	playerEntry.value = rankings[playerRank].status;
	playerEntry.valueText = playerScore;
	data->iUpdate &= ~1;
}

extern "C" GAME_SECTION(MenuLeaderboard_SetupInitialList) void MenuLeaderboard_SetupInitialList()
{
	rankings[0].name = msg_string(0x31e3);
	rankings[0].score = 277550;
	rankings[0].status = 2;
	rankings[1].name = msg_string(0x31e4);
	rankings[1].score = 234400;
	rankings[1].status = 1;
	rankings[2].name = msg_string(0x31e5);
	rankings[2].score = 201700;
	rankings[2].status = 1;
	rankings[3].name = msg_string(0x31e6);
	rankings[3].score = 145800;
	rankings[3].status = 2;
	rankings[4].name = msg_string(0x31e7);
	rankings[4].score = 131300;
	rankings[4].status = 1;
	rankings[5].name = msg_string(0x31e8);
	rankings[5].score = 124900;
	rankings[5].status = 1;
	rankings[6].name = msg_string(0x31e9);
	rankings[6].score = 103100;
	rankings[6].status = 2;
	rankings[7].name = msg_string(0x31ea);
	rankings[7].score = 97000;
	rankings[7].status = 0;
	rankings[8].name = msg_string(0x31eb);
	rankings[8].score = 78400;
	rankings[8].status = 2;
	rankings[9].name = msg_string(0x31ec);
	rankings[9].score = 71200;
	rankings[9].status = 1;
	rankings[10].name = msg_string(0x31ed);
	rankings[10].score = 57000;
	rankings[10].status = 0;
	rankings[11].name = msg_string(0x31ee);
	rankings[11].score = 45000;
	rankings[11].status = 0;
	rankings[12].name = msg_string(0x2cf4);
	rankings[12].score = score[0];
	rankings[12].status = 0;
}

extern "C" GAME_SECTION(MenuLeaderboard_UpdateLeaderboard) void MenuLeaderboard_UpdateLeaderboard()
{
	int count = MenuLeaderboard_GetNumCompletedMissions();
	rankings[7].score += count * 110;
	rankings[10].score += count * 540;
	rankings[11].score += count * 970;
	if (!mf_levelStats[0].missions[23].completed) {
		rankings[6].score += count * 300;
	} else {
		int numMissions = defeatedAt[0];
		rankings[6].score += numMissions * 300;
		rankings[6].status = 1;
	}
	if (!mf_levelStats[0].missions[38].completed) {
		rankings[3].score += count * 400;
	} else {
		int numMissions = defeatedAt[1];
		rankings[3].score += numMissions * 400;
		rankings[3].status = 1;
	}
	if (!mf_levelStats[0].missions[39].completed) {
		rankings[0].score += count * 500;
	} else {
		int numMissions = defeatedAt[1];
		rankings[0].score += numMissions * 500;
		rankings[0].status = 1;
	}
	int flags = mf_levelStats[4].flags;
	if ((flags >> 3) & 1)
		rankings[8].status = 1;
}

extern "C" GAME_SECTION(MenuLeaderboard_SortLeaderboard) int MenuLeaderboard_SortLeaderboard()
{
	int player = 12;
	for (int i = 0; i < 12; ++i) {
		ranking_t current = rankings[i];
		int swap = i;
		for (int j = i; j < 13; ++j) {
			if (rankings[j].score > current.score) {
				current = rankings[j];
				swap = j;
			}
		}
		if (i != swap) {
			ranking_t temp = rankings[i];
			rankings[i] = rankings[swap];
			rankings[swap] = temp;
		}
		if (swap == player)
			player = i;
	}
	return player;
}

extern "C" GAME_SECTION(MenuLeaderboard_GetStatusColor) u32 MenuLeaderboard_GetStatusColor(int status)
{
	u32 result = 0x80808080;
	switch (status) {
	case 0:
		result = 0x80d0d0d0;
		break;
	case 1:
		result = 0x80808080;
		break;
	case 2:
		result = 0x807b00c9;
		break;
	}
	return result;
}

extern "C" GAME_SECTION(MenuLeaderboard_GetStatus) char * MenuLeaderboard_GetStatus(int status)
{
	char *result = msg_string(0x31df);
	switch (status) {
	case 0:
		result = msg_string(0x31e0);
		break;
	case 1:
		result = msg_string(0x31e1);
		break;
	case 2:
		result = msg_string(0x31df);
		break;
	}
	return result;
}

static inline int levelFlags(statLevel_t *level)
{
	return level->flags;
}

static inline u8 missionComplete(int level, int index)
{
	return (mf_levelStats[(level - 1) % 20].missions + index)->completed;
}

extern "C" GAME_SECTION(MenuLeaderboard_GetNumCompletedMissions) int MenuLeaderboard_GetNumCompletedMissions()
{
	int count = 0;
	for (int i = 0; i < 15; ++i) {
		int level = i + 1;
		int flags = levelFlags(&mf_levelStats[(level - 1) % 20]);
		if ((flags >> 1) & 1) {
			for (int j = 0; j < GetLevelMissionCount(ConvertLevelIndex(level)); ++j) {
				if (missionComplete(level, j))
					++count;
			}
		}
	}
	return count;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D8378,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
