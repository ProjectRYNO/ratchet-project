#include "common.h"
#include "types.h"
#include "game_section.h"
#include "menucallbacks.h"

typedef struct statFile {
	/* 0x00 */ int offset;
	/* 0x04 */ int length;
} statFile_t;

typedef struct statEntry {
	/* 0x00 */ char *field;
	/* 0x04 */ char *valueText;
	/* 0x08 */ int value;
} statEntry_t;

typedef struct statEnemy {
	/* 0x00 */ int mobyNumber;
	/* 0x04 */ int count;
	/* 0x08 */ int display;
} statEnemy_t;

typedef struct statMission {
	/* 0x00 */ u8 data[9];
	/* 0x09 */ u8 completed;
	/* 0x0a */ u8 remaining[2];
} statMission_t;

typedef struct statLevels {
	/* 0x0000 */ statMission_t missions[0xf10 / 12];
	/* 0x0f0c */ u8 remaining[4];
	/* 0x0f10 */ u8 flags;
} statLevels_t;

typedef struct statItem {
	/* 0x00 */ u8 bEnabled;
	/* 0x04 */ int panel;
	/* 0x08 */ statEntry_t *pData;
	/* 0x0c */ u8 bDirty;
	/* 0x0d */ u8 bCreated;
	/* 0x10 */ float fOffset;
	/* 0x14 */ float fHalfSize;
} statItem_t;

typedef struct statList {
	/* 0x00 */ u8 box[0x2c];
	/* 0x2c */ u32 frame;
	/* 0x30 */ u8 reserved[4];
	/* 0x34 */ statItem_t *items;
	/* 0x38 */ u8 settings[0x18];
	/* 0x50 */ int count;
	/* 0x54 */ int focus;
	/* 0x58 */ int updates;
	/* 0x5c */ float idealOffset;
	/* 0x60 */ float offset;
	/* 0x64 */ int firstVisible;
	/* 0x68 */ int lastVisible;
} statList_t;

typedef struct statPlayer {
	/* 0x000 */ int iState;
	/* 0x004 */ int iUpdate;
	/* 0x008 */ DataSource *image;
	/* 0x00c */ statItem_t items[50];
	/* 0x4bc */ statList_t list;
} statPlayer_t;

extern "C" {
	extern statPlayer_t statPlayers[4] __asm__("D_0031D100");
	extern statFile_t backgroundFiles[] __asm__("D_001CDAF0");
	void SetTarget___dupe2(statList_t *, u32 target, bool jump);
	void SetShown(statList_t *, bool);
	bool Update___dupe61(statList_t *);
	void GetFocusRect(statList_t *, float &, float &, float &, float &);
	void GuiSupport_SetCursorTarget(int, int, float, float, float, float, bool);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	void GuiSupport_DetachCursor(int, int, int, bool);
	void MenuStats_UpdateItemCB(statList_t *, statItem_t *, int);
	void MenuStats_UpdateCursor();
	extern int MenuStats_Screen;
	void ExitState(GuiState &state);
	void GuiSupport_ShowCursors(int player, int count);
	void GuiSupport_ShowFrames(int player, int count);
	void GuiSupport_SetFrameTarget___dupe2(int player, int frame, int target);
	void GuiMenu_StartNextScreen(int player);
	int GuiMain_GetMenuCommand(int exception);
	void Create___dupe2(statList_t *list, statItem_t *items, int count,
		void (*update)(statList_t *, statItem_t *, int), int source, int bounds);
	void Create___dupe3(int *panel, int screen, int canvas);
	void FocusPrev(statList_t *list);
	void FocusNext(statList_t *list);
	u32 Element(int *panel, int index);
	void PIB_DropImage(DataSource *image);
	DataSource *PIB_GetImage(statFile_t *file, int sector);
	char *msg_string(int id);
	void MenuStats_CreateWidgets();
	void MenuStats_ClearWidgets();
	void MenuStats_ChangeStat(bool previous);
	void MenuStats_HandleInput();
	void MenuStats_SystemCancel();
	extern u8 statsOpen __asm__("D_21FC11");
	extern statLevels_t mf_levelStats;
	extern const int tournaments[4] __asm__("D_21FBE0");
	extern const int exterminators[3] __asm__("D_21FBF0");
	void FUN_004d64f0();
	void FastMemSet(void *, int, int);
	void Init___dupe28(GuiState &);
	void Deinit___dupe29(GuiState &);
	void Update___dupe92(GuiState &);
	extern GuiState menuStatsState0 __asm__("D_0031CD70");
	int menuStatsState0Ready __asm__("D_221A04") GAME_GP_DATA = 0;
	extern GuiState menuStatsState1 __asm__("D_0031CD88");
	int menuStatsState1Ready __asm__("D_221A08") GAME_GP_DATA = 0;
	extern GuiState menuStatsState2 __asm__("D_0031CDA0");
	int menuStatsState2Ready __asm__("D_221A0C") GAME_GP_DATA = 0;
	extern GuiState menuStatsState3 __asm__("D_0031CDB8");
	int menuStatsState3Ready __asm__("D_221A10") GAME_GP_DATA = 0;
	extern GuiState *menuStatsStateTable[4] __asm__("D_21FBC8");
}

extern "C" GAME_SECTION(GetMenuStatsState) GuiState &GetMenuStatsState(int index)
{
	if (!menuStatsState0Ready) {
		initScreenState(&menuStatsState0, Init___dupe28, Deinit___dupe29, Update___dupe92, 0, 0);
		register int ready __asm__("$3") = 1;
		menuStatsState0Ready = ready;
	}
	if (!menuStatsState1Ready) {
		initScreenState(&menuStatsState1, Init___dupe28, Deinit___dupe29, Update___dupe92, 0, 0);
		register int ready __asm__("$3") = 1;
		menuStatsState1Ready = ready;
	}
	if (!menuStatsState2Ready) {
		initScreenState(&menuStatsState2, Init___dupe28, Deinit___dupe29, Update___dupe92, 0, 0);
		register int ready __asm__("$3") = 1;
		menuStatsState2Ready = ready;
	}
	if (!menuStatsState3Ready) {
		initScreenState(&menuStatsState3, Init___dupe28, Deinit___dupe29, Update___dupe92, 0, 0);
		register int ready __asm__("$3") = 1;
		menuStatsState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuStatsStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(MenuStats_Init) void MenuStats_Init()
{
	FastMemSet(statPlayers, 0, sizeof(statPlayers));
}

extern "C" GAME_SECTION(MenuStats_Start) void MenuStats_Start(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuStatsState(player));
	StartThread___dupe3(GetMenuStatsState(player));
	SetCurrentCanvas(previous);
	GuiMain_PlaySound(11);
}

extern "C" GAME_SECTION(MenuStats_Stop) void MenuStats_Stop(int player)
{
	statPlayers[player].iState = 1;
	GuiMain_PlaySound(12);
}

static inline void addFrame(int *screen, int frame)
{
	AddFrameToContainer(*screen, frame);
}

static inline int getFrame(statList_t *list)
{
	return list->frame;
}

static inline int getContainer(int *panel)
{
	return *panel;
}

extern "C" GAME_SECTION(Init___dupe28) void Init___dupe28(GuiState &state)
{
	int player = GetCurrentCanvas();
	statPlayer_t *data = &statPlayers[player];
	MenuStats_CreateWidgets();
	Create___dupe2(&data->list, data->items, 50, MenuStats_UpdateItemCB, 42, 1);
	addFrame(&MenuStats_Screen, getFrame(&data->list));
	SetTarget___dupe2(&data->list, Element(&MenuStats_Screen, 1), true);
	SetShown(&data->list, true);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&MenuStats_Screen, 8));
	GuiSupport_ShowFrames(player, 1);
	GuiSupport_AttachCursor(player, 0, getContainer(&MenuStats_Screen), Element(&MenuStats_Screen, 8), false);
	GuiSupport_ShowCursors(player, 1);
	data->iState = 0;
	data->iUpdate = 7;
}

extern "C" GAME_SECTION(Deinit___dupe29) void Deinit___dupe29(GuiState &state)
{
	int player = GetCurrentCanvas();
	statPlayer_t *data = &statPlayers[player];
	data->iUpdate = 0;
	GuiSupport_DetachCursor(player, 0, MenuStats_Screen, false);
	MenuStats_ClearWidgets();
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(Update___dupe92) void Update___dupe92(GuiState &state)
{
	statPlayer_t *data = &statPlayers[GetCurrentCanvas()];
	switch (data->iState) {
	case 0:
		data->iState = 2;
		break;
	case 1:
		ExitState(state);
		break;
	case 2:
		MenuStats_HandleInput();
		break;
	}
	if (data->iUpdate & 1)
		FUN_004d64f0();
	Update___dupe61(&data->list);
	if (data->iUpdate & 2)
		MenuStats_UpdateCursor();
}

extern "C" GAME_SECTION(MenuStats_HandleInput) void MenuStats_HandleInput()
{
	int player = GetCurrentCanvas();
	bool previous = false;
	switch (GuiMain_GetMenuCommand(6)) {
	case 2:
		GuiMenu_PopScreen(player);
		break;
	case 5:
		previous = true;
		// Fall through.
	case 6:
		MenuStats_ChangeStat(previous);
		break;
	case 13:
		MenuStats_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuStats_SystemCancel) void MenuStats_SystemCancel()
{
	statsOpen = 0;
	GuiMain_SetMainMenuSoundFlag();
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuStats_ChangeStat) void MenuStats_ChangeStat(bool previous)
{
	statPlayer_t *data = &statPlayers[GetCurrentCanvas()];
	statList_t *list = &data->list;
	if (list->count > 1) {
		if (previous)
			FocusPrev(list);
		else
			FocusNext(list);
		GuiMain_PlaySound(0);
		data->iUpdate |= 2;
	}
}

extern "C" GAME_SECTION(MenuStats_UpdateItemCB) void MenuStats_UpdateItemCB(statList_t *list, statItem_t *item, int index)
{
	statEntry_t *entry = item->pData;
	SetText(Element(&item->panel, 2), entry->field);
	SetText(Element(&item->panel, 3), entry->valueText);
	if (index == list->focus) {
		SetColor(Element(&item->panel, 2), 0x80d0d0d0);
		SetColor(Element(&item->panel, 3), 0x80d0d0d0);
	} else {
		SetColor(Element(&item->panel, 2), 0x80808080);
		SetColor(Element(&item->panel, 3), 0x80808080);
	}
}

extern "C" GAME_SECTION(MenuStats_UpdateCursor) void MenuStats_UpdateCursor()
{
	int player = GetCurrentCanvas();
	statPlayer_t *data = &statPlayers[player];
	float x, y, w, h;
	GetFocusRect(&data->list, x, y, w, h);
	GuiSupport_SetCursorTarget(player, 0, x, y, w, h, false);
	data->iUpdate &= ~2;
}

extern "C" GAME_SECTION(MenuStats_CreateWidgets) void MenuStats_CreateWidgets()
{
	statPlayer_t *data = &statPlayers[GetCurrentCanvas()];
	Create___dupe3(&MenuStats_Screen, 41, -1);
	SetCanvasLayer(15, MenuStats_Screen);
	SetText(Element(&MenuStats_Screen, 10), msg_string(0x2350));
	SetText(Element(&MenuStats_Screen, 9), msg_string(0x31ce));
	SetText(Element(&MenuStats_Screen, 11), msg_string(0x2f0b));
	data->image = PIB_GetImage(backgroundFiles, -1);
	SetTexture(Element(&MenuStats_Screen, 4), 1);
	SetRectangleDataSource(Element(&MenuStats_Screen, 4), *data->image);
}

extern "C" GAME_SECTION(MenuStats_ClearWidgets) void MenuStats_ClearWidgets()
{
	statPlayer_t *data = &statPlayers[GetCurrentCanvas()];
	ClearCanvasLayer(15);
	PIB_DropImage(data->image);
	data->image = 0;
}

typedef struct statKill {
	/* 0x00 */ int mobyNumber;
	/* 0x04 */ int count;
} statKill_t;

typedef struct statRecord {
	/* 0x000 */ u8 reserved[0xbc];
	/* 0x0bc */ u32 kills[14];
	/* 0x0f4 */ u8 rest[0x1ac];
} statRecord_t;

typedef struct statSave {
	/* 0x00 */ u8 reserved[12];
	/* 0x0c */ int bolts;
	/* 0x10 */ u8 other[17];
	/* 0x21 */ u8 stats[5];
} statSave_t;

extern "C" {
	extern statEntry_t statEntries[50] __asm__("D_0031E5A0");
	extern char statBuffer0[24] __asm__("D_0031CDD0");
	extern char statBuffer1[24] __asm__("D_0031CDE8");
	extern char statBuffer2[24] __asm__("D_0031CE00");
	extern char statBuffer3[24] __asm__("D_0031CE18");
	extern char statBuffer4[24] __asm__("D_0031CE30");
	extern char statBuffer5[24] __asm__("D_0031CE48");
	extern char statBuffer6[24] __asm__("D_0031CE60");
	extern char statBuffer7[24] __asm__("D_0031CE78");
	extern char statBuffer8[24] __asm__("D_0031CE90");
	extern char enemyText[30][20] __asm__("D_0031CEA8");
	extern char statFormat[] __asm__("D_21FBD8");
	extern int statPair[] __asm__("D_21DA90");
	extern statKill_t ST_EnemyKills[];
	extern statRecord_t ST_PlayerStatistics[];
	extern statSave_t HeroSave;
	extern int g_gameType;
	extern int g_gameRules;
	int sprintf(char *, const char *, ...);
	void Clear(statList_t *);
	void Insert(statList_t *, void *, int);
	void GuiMain_PrintCommaNumber(char *, int, bool);
	int ST_GetTotalNumAcquiredSkillPoints();
	int ST_GetNumDifficultyStars();
	int MenuStats_GetBattleDomeTournamentsWon();
	int MenuStats_GetExterminatorsDefeated();
	int MenuStats_GetTotalNumberPossibleStars();
	void MenuStats_AddKillCount(statEnemy_t *, int, int, int);
	char *MenuStats_OClassTagLookup(int);
	char pairA[16] __asm__("D_221A18") GAME_GP_DATA = {0};
	char pairB[16] __asm__("D_221A28") GAME_GP_DATA = {0};
	char viperText[16] __asm__("D_221A38") GAME_GP_DATA = {0};
	char magmaText[16] __asm__("D_221A48") GAME_GP_DATA = {0};
	char b6Text[16] __asm__("D_221A58") GAME_GP_DATA = {0};
	char arbiterText[16] __asm__("D_221A68") GAME_GP_DATA = {0};
	char fusionText[16] __asm__("D_221A78") GAME_GP_DATA = {0};
	char mineGunText[16] __asm__("D_221A88") GAME_GP_DATA = {0};
	char holoText[16] __asm__("D_221A98") GAME_GP_DATA = {0};
	char miniText[16] __asm__("D_221AA8") GAME_GP_DATA = {0};
	char flailText[16] __asm__("D_221AB8") GAME_GP_DATA = {0};
	char bfgText[16] __asm__("D_221AC8") GAME_GP_DATA = {0};
}


extern "C" GAME_SECTION(FUN_004d64f0) void FUN_004d64f0()
{
	// Retail reads the mode again for each weapon after formatting the previous value.
	const volatile int &gameType = g_gameType;
	statPlayer_t *data = &statPlayers[GetCurrentCanvas()];
	statEntry_t *entry;
	int i = 0;
	statEnemy_t enemies[30];
	int numEnemies = 0;
	Clear(&data->list);
	GuiMain_PrintCommaNumber(statBuffer0, HeroSave.bolts, false);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x31d7);
	entry->valueText = statBuffer0;
	GuiMain_PrintCommaNumber(statBuffer1, ST_GetTotalNumAcquiredSkillPoints(), false);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x31d8);
	entry->valueText = statBuffer1;
	int first = statPair[0];
	int second = statPair[1];
	GuiMain_PrintCommaNumber(pairA, first, false);
	GuiMain_PrintCommaNumber(pairB, second, false);
	sprintf(statBuffer2, statFormat, pairA, pairB);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x31d9);
	entry->valueText = statBuffer2;
	GuiMain_PrintCommaNumber(statBuffer3, MenuStats_GetExterminatorsDefeated(), false);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x320a);
	entry->valueText = statBuffer3;
	GuiMain_PrintCommaNumber(statBuffer4, MenuStats_GetBattleDomeTournamentsWon(), false);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x31da);
	entry->valueText = statBuffer4;
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	GuiMain_PrintCommaNumber(statBuffer5, HeroSave.stats[4] + HeroSave.stats[1] + HeroSave.stats[2] + HeroSave.stats[0] + HeroSave.stats[3], false);
	entry->field = msg_string(0x320b);
	entry->valueText = statBuffer5;
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	GuiMain_PrintCommaNumber(statBuffer6, ST_GetNumDifficultyStars(), false);
	GuiMain_PrintCommaNumber(statBuffer7, MenuStats_GetTotalNumberPossibleStars(), false);
	sprintf(statBuffer8, statFormat, statBuffer6, statBuffer7);
	entry->field = msg_string(0x3266);
	entry->valueText = statBuffer8;
	for (int k = 0; ST_EnemyKills[k].mobyNumber != -1; ++k) {
		enemies[k].mobyNumber = ST_EnemyKills[k].mobyNumber;
		enemies[k].count = ST_EnemyKills[k].count;
		if (enemies[k].mobyNumber != 0x26e1)
			enemies[k].display = 1;
		else
			enemies[k].display = 0;
		++numEnemies;
	}
	MenuStats_AddKillCount(enemies, 0x2758, 0x2051, numEnemies);
	MenuStats_AddKillCount(enemies, 0x2473, 0x242c, numEnemies);
	for (int j = 0; j < numEnemies; ++j) {
		if (enemies[j].display) {
			entry = &statEntries[i++];
			Insert(&data->list, entry, -1);
			entry->field = MenuStats_OClassTagLookup(enemies[j].mobyNumber);
			GuiMain_PrintCommaNumber(enemyText[j], enemies[j].count, false);
			entry->valueText = enemyText[j];
		}
	}

	u32 viperNum = ST_PlayerStatistics[0].kills[0];
	if (!gameType && g_gameRules == 1)
		viperNum += ST_PlayerStatistics[1].kills[0];
	GuiMain_PrintCommaNumber(viperText, viperNum, false);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x22fb);
	entry->valueText = viperText;

	u32 magmaNum = ST_PlayerStatistics[0].kills[1];
	if (!gameType && g_gameRules == 1)
		magmaNum += ST_PlayerStatistics[1].kills[1];
	GuiMain_PrintCommaNumber(magmaText, magmaNum, false);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x22fc);
	entry->valueText = magmaText;

	u32 b6Num = ST_PlayerStatistics[0].kills[5];
	if (!gameType && g_gameRules == 1)
		b6Num += ST_PlayerStatistics[1].kills[5];
	GuiMain_PrintCommaNumber(b6Text, b6Num, false);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x22f8);
	entry->valueText = b6Text;

	u32 arbiterNum = ST_PlayerStatistics[0].kills[2];
	if (!gameType && g_gameRules == 1)
		arbiterNum += ST_PlayerStatistics[1].kills[2];
	GuiMain_PrintCommaNumber(arbiterText, arbiterNum, false);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x22f7);
	entry->valueText = arbiterText;

	u32 fusionNum = ST_PlayerStatistics[0].kills[3];
	if (!gameType && g_gameRules == 1)
		fusionNum += ST_PlayerStatistics[1].kills[3];
	GuiMain_PrintCommaNumber(fusionText, fusionNum, false);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x22fd);
	entry->valueText = fusionText;

	u32 mineGunNum = ST_PlayerStatistics[0].kills[4];
	if (!gameType && g_gameRules == 1)
		mineGunNum += ST_PlayerStatistics[1].kills[4];
	GuiMain_PrintCommaNumber(mineGunText, mineGunNum, false);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x22f9);
	entry->valueText = mineGunText;

	u32 holoNum = ST_PlayerStatistics[0].kills[6];
	if (!gameType && g_gameRules == 1)
		holoNum += ST_PlayerStatistics[1].kills[6];
	GuiMain_PrintCommaNumber(holoText, holoNum, false);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x25b7);
	entry->valueText = holoText;

	u32 miniNum = ST_PlayerStatistics[0].kills[7];
	if (!gameType && g_gameRules == 1)
		miniNum += ST_PlayerStatistics[1].kills[7];
	GuiMain_PrintCommaNumber(miniText, miniNum, false);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x25b6);
	entry->valueText = miniText;

	u32 flailNum = ST_PlayerStatistics[0].kills[13];
	if (!gameType && g_gameRules == 1)
		flailNum += ST_PlayerStatistics[1].kills[13];
	GuiMain_PrintCommaNumber(flailText, flailNum, false);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x22fa);
	entry->valueText = flailText;

	u32 bfgNum = ST_PlayerStatistics[0].kills[8];
	if (!gameType && g_gameRules == 1)
		bfgNum += ST_PlayerStatistics[1].kills[8];
	GuiMain_PrintCommaNumber(bfgText, bfgNum, false);
	entry = &statEntries[i++];
	Insert(&data->list, entry, -1);
	entry->field = msg_string(0x25bc);
	entry->valueText = bfgText;
	data->iUpdate |= 2;
	data->iUpdate &= ~1;
}

static inline u8 missionCompleted(statMission_t *mission)
{
	return mission->completed;
}

extern "C" GAME_SECTION(MenuStats_GetBattleDomeTournamentsWon) int MenuStats_GetBattleDomeTournamentsWon()
{
	int missions[4];
	__builtin_memcpy(missions, tournaments, sizeof(missions));
	int count = 0;
	for (int i = 0; i < 4; ++i) {
		if (missionCompleted(&mf_levelStats.missions[missions[i]]))
			++count;
	}
	return count;
}

extern "C" GAME_SECTION(MenuStats_AddKillCount) void MenuStats_AddKillCount(statEnemy_t *enemies, int ghostMoby, int realMoby, int size)
{
	int ghost = -1;
	int real = -1;
	for (int i = 0; i < size; ++i) {
		if (enemies[i].mobyNumber == ghostMoby)
			ghost = i;
		if (enemies[i].mobyNumber == realMoby)
			real = i;
	}
	if (ghost >= 0 && real >= 0) {
		enemies[real].count += enemies[ghost].count;
		enemies[ghost].display = 0;
	}
}

extern "C" GAME_SECTION(MenuStats_GetExterminatorsDefeated) int MenuStats_GetExterminatorsDefeated()
{
	int missions[3];
	__builtin_memcpy(missions, exterminators, sizeof(missions));
	int count = 0;
	for (int i = 0; i < 3; ++i) {
		if (missionCompleted(&mf_levelStats.missions[missions[i]]))
			++count;
	}
	int flags = mf_levelStats.flags;
	return count + ((flags >> 3) & 1);
}

extern "C" GAME_SECTION(MenuStats_OClassTagLookup) char * MenuStats_OClassTagLookup(int oClass)
{
	char *text = msg_string(-1);
	switch (oClass) {
	// Ghost kills for 0x2758 are merged into 0x2051 and have no separate label.
	case 0x2758:
		break;
	case 0x2051:
		text = msg_string(0x320c);
		break;
	case 0x2695:
		text = msg_string(0x320d);
		break;
	case 0x26e0:
		text = msg_string(0x320e);
		break;
	case 0x2473:
		text = msg_string(-1);
		break;
	case 0x2130:
		text = msg_string(0x3211);
		break;
	case 0x26cf:
		text = msg_string(0x3212);
		break;
	case 0x26d1:
		text = msg_string(0x3213);
		break;
	case 0x26d4:
		text = msg_string(0x3214);
		break;
	case 0x26d7:
		text = msg_string(0x3215);
		break;
	case 0x246d:
		text = msg_string(0x3629);
		break;
	case 0x20a1:
		text = msg_string(0x3216);
		break;
	case 0x26e1:
		text = msg_string(0x3217);
		break;
	case 0x2468:
		text = msg_string(0x362a);
		break;
	case 0x20f6:
		text = msg_string(0x32b9);
		break;
	case 0x2463:
		text = msg_string(0x362b);
		break;
	case 0x242c:
		text = msg_string(0x320f);
		break;
	case 0x23ff:
		text = msg_string(0x3210);
		break;
	case 0x99c:
		text = msg_string(0x32bb);
		break;
	case 0x243f:
		text = msg_string(0x32bd);
		break;
	case 0x24d3:
		text = msg_string(0x32b8);
		break;
	case 0x2570:
		text = msg_string(0x3220);
		break;
	case 0x20c4:
		text = msg_string(0x321f);
		break;
	case 0x24f9:
		text = msg_string(0x32bc);
		break;
	case 0x2722:
		text = msg_string(0x32b7);
		break;
	case 0x2039:
		text = msg_string(0x321d);
		break;
	case 0x205c:
		text = msg_string(0x321e);
		break;
	case 0x2008:
		text = msg_string(0x3219);
		break;
	case 0x2730:
		text = msg_string(0x321b);
		break;
	}
	return text;
}

extern "C" GAME_SECTION(MenuStats_GetTotalNumberPossibleStars) int MenuStats_GetTotalNumberPossibleStars()
{
	return 445;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D7248,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
