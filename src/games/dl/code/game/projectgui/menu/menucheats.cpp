#include "common.h"
#include "types.h"
#include "game_section.h"
#include "menucallbacks.h"
#include "menucheats.h"

typedef struct cheatFile {
	/* 0x00 */ int offset;
	/* 0x04 */ int length;
} cheatFile_t;

typedef struct movePlayer {
	/* 0x000 */ int state;
	/* 0x004 */ u8 remaining[0x158];
} movePlayer_t;

extern "C" {
	extern cheatPlayer_t cheatPlayers[4] __asm__("D_0031A960");
	extern cheatFile_t backgroundFiles[] __asm__("D_001CDAB8");
	struct moby;
	void SetFocus(cheatList_t *, int);
	bool Update___dupe61(cheatList_t *);
	void GetFocusRect(cheatList_t *, float &, float &, float &, float &);
	void GuiSupport_SetCursorTarget(int, int, float, float, float, float, bool);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	void GuiSupport_DetachCursor(int, int, int, bool);
	short sound_CorePlay(u32, u32, moby *);
	int sound_Update();
	void MenuCheats_UpdateCheatCB(cheatList_t *, cheatItem_t *, int);
	void MenuCheats_UpdateCursors();
	u32 MenuCheats_GetStatusColor(Cheat_s *);
	extern int MenuCheats_Screen;
	void ExitState(GuiState &state);
	void GuiSupport_ShowCursors(int player, int count);
	void GuiSupport_ShowFrames(int player, int count);
	void GuiSupport_SetFrameTarget___dupe2(int player, int frame, int target);
	void GuiMenu_StartNextScreen(int player);
	void FocusPrev(cheatList_t *list);
	void FocusNext(cheatList_t *list);
	u32 Element(int *panel, int index);
	void PIB_DropImage(DataSource *image);
	DataSource *PIB_GetImage(cheatFile_t *file, int sector);
	char *msg_string(int id);
	void MenuCheats_ClearWidgets();
	void MenuCheats_ChangeCheat(bool previous);
	void MenuCheats_UpdateCheatsList();
	void MenuCheats_UpdateCurrentCheat();
	void MenuCheats_HandleInput();
	void MenuCheats_SystemCancel();
	extern movePlayer_t movePlayers[4] __asm__("D_0031B050");
	extern Cheat_s cheats[12] __asm__("D_3D95C8");
	extern u8 CheatsActivated[14] GAME_GP_DATA;
	extern u8 originalCheats[14] __asm__("D_21DE40") GAME_GP_DATA;
	extern u8 usedCheats[] __asm__("D_21DE50") GAME_GP_DATA;
	extern u8 weatherOption __asm__("D_21DE39");
	extern int weather __asm__("D_2209DC");
	void InitForCheats(bool);
	extern int g_gameType;
	extern int g_gameRules;
	extern Cheat_s secondColor __asm__("D_3D9B68");
	extern u8 firstHudColor __asm__("D_21DE32");
	extern u8 secondHudColor __asm__("D_21DE33");
	extern char cheatTitle[] __asm__("D_0031A930");
	extern char D_21FAF0[];
	extern char D_21FAF8[];
	int sprintf(char *, const char *, ...);
	int FUN_004983e0();
	u32 GuiMain_GetTeamColor(int, int);
	int GuiMain_GetBaseFrame(int);
	int ST_GetTotalNumAcquiredSkillPoints();
	int ST_GetNumExterminatorCardsCollected();
	void SetFrame(int *, float, int);
	void Create___dupe3(int *, int, int);
	void Create___dupe2(cheatList_t *, cheatItem_t *, int, void (*)(cheatList_t *, cheatItem_t *, int), int, int);
	void SetShown(cheatList_t *, bool);
	void SetTarget___dupe2(cheatList_t *, u32, bool);
	void Insert(cheatList_t *, void *, int);
	void FUN_004d0ea8();
	void CheatActivationBookKeeping(Cheat_s &, bool);
	void FastMemSet(void *, int, int);
	void Init___dupe24(GuiState &);
	void Deinit___dupe25(GuiState &);
	void Update___dupe87(GuiState &);
	extern GuiState menuCheatsState0 __asm__("D_0031A8D0");
	int menuCheatsState0Ready __asm__("D_22198C") GAME_GP_DATA = 0;
	extern GuiState menuCheatsState1 __asm__("D_0031A8E8");
	int menuCheatsState1Ready __asm__("D_221990") GAME_GP_DATA = 0;
	extern GuiState menuCheatsState2 __asm__("D_0031A900");
	int menuCheatsState2Ready __asm__("D_221994") GAME_GP_DATA = 0;
	extern GuiState menuCheatsState3 __asm__("D_0031A918");
	int menuCheatsState3Ready __asm__("D_221998") GAME_GP_DATA = 0;
	extern GuiState *menuCheatsStateTable[4] __asm__("D_21FAE0");
	void Init___dupe25(GuiState &);
	void Deinit___dupe26(GuiState &);
	void Update___dupe88(GuiState &);
	extern GuiState menuHelplogState70 __asm__("D_0031AFF0");
	int menuHelplogState70Ready __asm__("D_2219AC") GAME_GP_DATA = 0;
	extern GuiState menuHelplogState71 __asm__("D_0031B008");
	int menuHelplogState71Ready __asm__("D_2219B0") GAME_GP_DATA = 0;
	extern GuiState menuHelplogState72 __asm__("D_0031B020");
	int menuHelplogState72Ready __asm__("D_2219B4") GAME_GP_DATA = 0;
	extern GuiState menuHelplogState73 __asm__("D_0031B038");
	int menuHelplogState73Ready __asm__("D_2219B8") GAME_GP_DATA = 0;
	extern GuiState *menuHelplogState7Table[4] __asm__("D_21FB00");
}

extern "C" GAME_SECTION(GetMenuCheatsState) GuiState &GetMenuCheatsState(int index)
{
	if (!menuCheatsState0Ready) {
		initScreenState(&menuCheatsState0, Init___dupe24, Deinit___dupe25, Update___dupe87, 0, 0);
		register int ready __asm__("$3") = 1;
		menuCheatsState0Ready = ready;
	}
	if (!menuCheatsState1Ready) {
		initScreenState(&menuCheatsState1, Init___dupe24, Deinit___dupe25, Update___dupe87, 0, 0);
		register int ready __asm__("$3") = 1;
		menuCheatsState1Ready = ready;
	}
	if (!menuCheatsState2Ready) {
		initScreenState(&menuCheatsState2, Init___dupe24, Deinit___dupe25, Update___dupe87, 0, 0);
		register int ready __asm__("$3") = 1;
		menuCheatsState2Ready = ready;
	}
	if (!menuCheatsState3Ready) {
		initScreenState(&menuCheatsState3, Init___dupe24, Deinit___dupe25, Update___dupe87, 0, 0);
		register int ready __asm__("$3") = 1;
		menuCheatsState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuCheatsStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(CheatActivationBookKeeping) void CheatActivationBookKeeping(Cheat_s &entry, bool prev)
{
	u8 *active = &CheatsActivated[entry.cheat];
	if (prev) {
		if (!*active)
			*active = entry.numOpts - 1;
		else
			--*active;
	} else {
		++*active;
		*active %= entry.numOpts;
	}
	if (CheatsActivated[entry.cheat])
		usedCheats[entry.cheat] = 1;
	if (entry.item)
		SetText(Element(&entry.item->panel, 2), msg_string(entry.options[CheatsActivated[entry.cheat]]));
}

extern "C" GAME_SECTION(MenuCheats_Init) void MenuCheats_Init()
{
	FastMemSet(cheatPlayers, 0, sizeof(cheatPlayers));
}

extern "C" GAME_SECTION(MenuCheats_Start) void MenuCheats_Start(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuCheatsState(player));
	StartThread___dupe3(GetMenuCheatsState(player));
	SetCurrentCanvas(previous);
	GuiMain_PlaySound(11);
}

extern "C" GAME_SECTION(MenuCheats_Stop) void MenuCheats_Stop(int player)
{
	cheatPlayers[player].iState = 2;
	GuiMain_PlaySound(12);
}

static inline int getFocus(cheatList_t *list)
{
	return list->focus;
}

static inline int getCount(cheatList_t *list)
{
	return list->count;
}

static inline int getContainer(int *panel)
{
	return *panel;
}

extern "C" GAME_SECTION(Init___dupe24) void Init___dupe24(GuiState &state)
{
	int player = GetCurrentCanvas();
	cheatPlayer_t *data = &cheatPlayers[player];
	FUN_004d0ea8();
	data->iState = 1;
	data->iCursor = 0;
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&MenuCheats_Screen, 10));
	GuiSupport_ShowFrames(player, 1);
	GuiSupport_AttachCursor(player, 0, getContainer(&MenuCheats_Screen), Element(&MenuCheats_Screen, 10), false);
	GuiSupport_ShowCursors(player, 1);
	if (getCount(&data->list) > 0)
		SetFocus(&data->list, 0);
	cheatFile_t *file = &backgroundFiles[4];
	data->image = PIB_GetImage(file, -1);
	SetTexture(Element(&MenuCheats_Screen, 2), 1);
	SetRectangleDataSource(Element(&MenuCheats_Screen, 2), *data->image);
	file = &backgroundFiles[5];
	data->plate = PIB_GetImage(file, -1);
	SetTexture(Element(&MenuCheats_Screen, 7), 1);
	SetRectangleDataSource(Element(&MenuCheats_Screen, 7), *data->plate);
	data->footer = PIB_GetImage(&backgroundFiles[0], -1);
	SetTexture(Element(&MenuCheats_Screen, 1), 1);
	SetRectangleDataSource(Element(&MenuCheats_Screen, 1), *data->footer);
	data->iUpdate = 7;
	// Preserve the 14 activation settings, including options without a list row.
	u8 *out = originalCheats;
	int i = 13;
	u8 *in = CheatsActivated;
	for (; i != -1; --i)
		*out++ = *in++;
}

extern "C" GAME_SECTION(Deinit___dupe25) void Deinit___dupe25(GuiState &state)
{
	int player = GetCurrentCanvas();
	cheatPlayer_t *data = &cheatPlayers[player];
	data->iUpdate = 0;
	GuiSupport_DetachCursor(player, 0, MenuCheats_Screen, false);
	MenuCheats_ClearWidgets();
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
	InitForCheats(false);
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(Update___dupe87) void Update___dupe87(GuiState &state)
{
	int player = GetCurrentCanvas();
	cheatPlayer_t *data = &cheatPlayers[player];
	switch (data->iState) {
	case 1:
		data->iState = 0;
		weather = -weatherOption;
		break;
	case 2:
		ExitState(state);
		weather = -weatherOption;
		break;
	case 0:
		MenuCheats_HandleInput();
		break;
	}
	if (data->iUpdate & 1)
		MenuCheats_UpdateCheatsList();
	if (data->iUpdate & 2)
		MenuCheats_UpdateCurrentCheat();
	Update___dupe61(&data->list);
	if (data->iUpdate & 4)
		MenuCheats_UpdateCursors();
}

extern "C" GAME_SECTION(MenuCheats_CMDCheatCHEAT_GOOFY_HEADS) void MenuCheats_CMDCheatCHEAT_GOOFY_HEADS(void *pArg, bool prev)
{
	CheatActivationBookKeeping(*(Cheat_s *)pArg, prev);
}

extern "C" GAME_SECTION(MenuCheats_CMDCheatCHEAT_MIRROR_LEVELS) void MenuCheats_CMDCheatCHEAT_MIRROR_LEVELS(void *pArg, bool prev)
{
	CheatActivationBookKeeping(*(Cheat_s *)pArg, prev);
}

extern "C" GAME_SECTION(MenuCheats_CMDCheatCHEAT_HUD_COLORS) void MenuCheats_CMDCheatCHEAT_HUD_COLORS(void *pArg, bool prev)
{
	Cheat_s *entry = (Cheat_s *)pArg;
	Cheat_s *second = &secondColor;
	if (g_gameType || g_gameRules != 1 || !FUN_004983e0())
		CheatActivationBookKeeping(*entry, prev);
	else
		CheatActivationBookKeeping(*second, prev);
	SetText(Element(&entry->item->panel, 2), msg_string(0x1ba));
	u32 light = GuiMain_GetTeamColor(firstHudColor - 1, 1);
	u32 middle = GuiMain_GetTeamColor(firstHudColor - 1, 0);
	u32 dark = GuiMain_GetTeamColor(firstHudColor - 1, 2);
	SetVertexColors(Element(&entry->item->panel, 9), light, middle, middle, dark);
	light = GuiMain_GetTeamColor(secondHudColor - 1, 1);
	middle = GuiMain_GetTeamColor(secondHudColor - 1, 0);
	dark = GuiMain_GetTeamColor(secondHudColor - 1, 2);
	SetVertexColors(Element(&entry->item->panel, 6), light, middle, middle, dark);
	bool off = !firstHudColor;
	if (!g_gameType && g_gameRules == 1 && secondHudColor)
		off = false;
	SetVisibility(Element(&entry->item->panel, 2), off);
	SetVisibility(Element(&entry->item->panel, 7), !off);
	u32 id = Element(&entry->item->panel, 4);
	bool visible = false;
	if (!off) {
		register u8 coop __asm__("$2") = !g_gameType && g_gameRules == 1;
		visible = coop;
	}
	SetVisibility(id, visible);
}

// D21: orphaned stack adjustment after the HUD colors return.
// The callback pointer at 0x003d98b0 enters at 0x004d0830.
JUNK_ASM(func_004D0828,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(func_004D0830) void func_004D0830(void *pArg, bool prev)
{
	CheatActivationBookKeeping(*(Cheat_s *)pArg, prev);
}

extern "C" GAME_SECTION(MenuCheats_CMDCheatCHEAT_VEHICLE_MODS3) void MenuCheats_CMDCheatCHEAT_VEHICLE_MODS3(void *pArg, bool prev)
{
	CheatActivationBookKeeping(*(Cheat_s *)pArg, prev);
}

extern "C" GAME_SECTION(MenuCheats_CMDCheatCHEAT_VEHICLE_MODS4) void MenuCheats_CMDCheatCHEAT_VEHICLE_MODS4(void *pArg, bool prev)
{
	CheatActivationBookKeeping(*(Cheat_s *)pArg, prev);
}

extern "C" GAME_SECTION(MenuCheats_CMDCheatCHEAT_VEHICLE_MODS5) void MenuCheats_CMDCheatCHEAT_VEHICLE_MODS5(void *pArg, bool prev)
{
	CheatActivationBookKeeping(*(Cheat_s *)pArg, prev);
}

extern "C" GAME_SECTION(MenuCheats_CMDCheatCHEAT_WEATHER_FX) void MenuCheats_CMDCheatCHEAT_WEATHER_FX(void *pArg, bool prev)
{
	Cheat_s *entry = (Cheat_s *)pArg;
	CheatActivationBookKeeping(*entry, prev);
	if (CheatsActivated[entry->cheat] == 8) {
		if (!prev)
			++CheatsActivated[entry->cheat];
		else
			--CheatsActivated[entry->cheat];
	}
	if (entry)
		SetText(Element(&entry->item->panel, 2), msg_string(entry->options[CheatsActivated[entry->cheat]]));
	weather = -CheatsActivated[entry->cheat];
}

extern "C" GAME_SECTION(MenuCheats_CMDCheatCHEAT_GANGSTA_GUNS) void MenuCheats_CMDCheatCHEAT_GANGSTA_GUNS(void *pArg, bool prev)
{
	CheatActivationBookKeeping(*(Cheat_s *)pArg, prev);
}

extern "C" GAME_SECTION(MenuCheats_CMDCheatCHEAT_TROOPER_SKINS) void MenuCheats_CMDCheatCHEAT_TROOPER_SKINS(void *pArg, bool prev)
{
	CheatActivationBookKeeping(*(Cheat_s *)pArg, prev);
}

extern "C" GAME_SECTION(MenuCheats_CMDCheatCHEAT_NINJA) void MenuCheats_CMDCheatCHEAT_NINJA(void *pArg, bool prev)
{
	CheatActivationBookKeeping(*(Cheat_s *)pArg, prev);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D09D8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(MenuCheats_CMDCheatCHEAT_RATCHET_HEAD) void MenuCheats_CMDCheatCHEAT_RATCHET_HEAD(void *pArg, bool prev)
{
	CheatActivationBookKeeping(*(Cheat_s *)pArg, prev);
}

extern "C" GAME_SECTION(MenuCheats_UpdateCheatCB) void MenuCheats_UpdateCheatCB(cheatList_t *list, cheatItem_t *item, int index)
{
	Cheat_s *entry = item->pData;
	if (index == list->focus) {
		SetColor(Element(&item->panel, 3), 0x80d0d0d0);
		SetColor(Element(&item->panel, 2), 0x80d0d0d0);
	} else {
		SetColor(Element(&item->panel, 3), MenuCheats_GetStatusColor(entry));
		SetColor(Element(&item->panel, 2), MenuCheats_GetStatusColor(entry));
	}
}

extern "C" GAME_SECTION(MenuCheats_UpdateCheatsList) void MenuCheats_UpdateCheatsList()
{
	cheatPlayer_t *data = &cheatPlayers[GetCurrentCanvas()];
	data->iUpdate &= ~1;
}

extern "C" GAME_SECTION(MenuCheats_UpdateCurrentCheat) void MenuCheats_UpdateCurrentCheat()
{
	cheatPlayer_t *data = &cheatPlayers[GetCurrentCanvas()];
	data->iUpdate &= ~2;
}

extern "C" GAME_SECTION(MenuCheats_UpdateCursors) void MenuCheats_UpdateCursors()
{
	int player = GetCurrentCanvas();
	cheatPlayer_t *data = &cheatPlayers[player];
	float x, y, w, h;
	GetFocusRect(&data->list, x, y, w, h);
	GuiSupport_SetCursorTarget(player, 0, x, y, w, h, false);
	data->iUpdate &= ~4;
}

extern "C" GAME_SECTION(MenuCheats_GetStatusColor) u32 MenuCheats_GetStatusColor(Cheat_s *item)
{
	if (!item->locked)
		return !CheatsActivated[item->cheat] ? 0x80808080 : 0x8080f0f0;
	return 0x80404040;
}

extern "C" GAME_SECTION(MenuCheats_ChangeCheat) void MenuCheats_ChangeCheat(bool previous)
{
	cheatPlayer_t *data = &cheatPlayers[GetCurrentCanvas()];
	cheatList_t *list = &data->list;
	if (list->count > 1) {
		if (previous)
			FocusPrev(list);
		else
			FocusNext(list);
		if (!cheats[getFocus(&data->list)].locked)
			SetText(Element(&MenuCheats_Screen, 15), msg_string(cheats[getFocus(&data->list)].descId));
		else
			SetText(Element(&MenuCheats_Screen, 15), msg_string(0x16f));
		sound_CorePlay(0, 0, 0);
		sound_Update();
		data->iUpdate |= 6;
	}
}

// MenuCheats_HandleInput is compiled from menucheatsInput.c.

extern "C" GAME_SECTION(MenuCheats_SystemCancel) void MenuCheats_SystemCancel()
{
	GuiMain_SetMainMenuSoundFlag();
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

static inline u32 getFrame(cheatList_t *list)
{
	return list->frame;
}

static inline void addFrame(int *screen, u32 frame)
{
	AddFrameToContainer(*screen, frame);
}

extern "C" GAME_SECTION(FUN_004d0ea8) void FUN_004d0ea8()
{
	int player = GetCurrentCanvas();
	cheatPlayer_t *data = &cheatPlayers[player];
	Create___dupe3(&MenuCheats_Screen, 27, -1);
	SetCanvasLayer(15, MenuCheats_Screen);
	SetFrame(&MenuCheats_Screen, GuiMain_GetBaseFrame(player), -1);
	sprintf(cheatTitle, D_21FAF0, msg_string(0x234f), msg_string(0x2350));
	SetText(Element(&MenuCheats_Screen, 13), cheatTitle);
	SetText(Element(&MenuCheats_Screen, 14), msg_string(0x2355));
	SetText(Element(&MenuCheats_Screen, 12), msg_string(0x2357));
	SetText(Element(&MenuCheats_Screen, 11), msg_string(0x2356));
	if (!cheats[0].locked)
		SetText(Element(&MenuCheats_Screen, 15), msg_string(cheats[0].descId));
	else
		SetText(Element(&MenuCheats_Screen, 15), msg_string(0x16f));
	Create___dupe2(&data->list, data->items, 12, MenuCheats_UpdateCheatCB, 28, 1);
	addFrame(&MenuCheats_Screen, getFrame(&data->list));
	SetTarget___dupe2(&data->list, Element(&MenuCheats_Screen, 5), true);
	SetShown(&data->list, true);
	for (int i = 0; i < 12; ++i) {
		Cheat_s *entry = &cheats[i];
		Insert(&data->list, entry, -1);
		entry->item = &data->items[i];
		sprintf(entry->pointStr, D_21FAF8, entry->points);
		if (ST_GetTotalNumAcquiredSkillPoints() >= entry->points && entry->points != -1) {
			entry->locked = false;
			SetText(Element(&entry->item->panel, 3), msg_string(entry->titleId));
			SetText(Element(&entry->item->panel, 2), msg_string(entry->options[CheatsActivated[entry->cheat]]));
			if (entry->cheat == 2) {
				u32 light = GuiMain_GetTeamColor(firstHudColor - 1, 1);
				u32 middle = GuiMain_GetTeamColor(firstHudColor - 1, 0);
				u32 dark = GuiMain_GetTeamColor(firstHudColor - 1, 2);
				SetVertexColors(Element(&entry->item->panel, 9), light, middle, middle, dark);
				light = GuiMain_GetTeamColor(secondHudColor - 1, 1);
				middle = GuiMain_GetTeamColor(secondHudColor - 1, 0);
				dark = GuiMain_GetTeamColor(secondHudColor - 1, 2);
				SetVertexColors(Element(&entry->item->panel, 6), light, middle, middle, dark);
				bool off = !firstHudColor;
				if (!g_gameType) {
					register int coopRule __asm__("$2") = 1;
					if (g_gameRules == coopRule && secondHudColor)
						off = false;
				}
				SetVisibility(Element(&entry->item->panel, 2), off);
				SetVisibility(Element(&entry->item->panel, 7), !off);
				u32 id = Element(&entry->item->panel, 4);
				bool visible = false;
				if (!off) {
					register u8 coop __asm__("$2") = !g_gameType && g_gameRules == 1;
					visible = coop;
				}
				SetVisibility(id, visible);
			}
		} else if (entry->points != -1) {
			SetText(Element(&entry->item->panel, 3), msg_string(0x16f));
			SetText(Element(&entry->item->panel, 2), entry->pointStr);
			entry->locked = true;
			CheatsActivated[entry->cheat] = 0;
		} else if (ST_GetNumExterminatorCardsCollected() >= 6) {
			SetText(Element(&entry->item->panel, 3), msg_string(entry->titleId));
			SetText(Element(&entry->item->panel, 2), msg_string(entry->options[CheatsActivated[entry->cheat]]));
			entry->locked = false;
		} else {
			SetText(Element(&data->items[i].panel, 3), msg_string(0x16f));
			SetText(Element(&entry->item->panel, 2), msg_string(0x328f));
			entry->locked = true;
			CheatsActivated[entry->cheat] = 0;
		}
	}
}

extern "C" GAME_SECTION(MenuCheats_ClearWidgets) void MenuCheats_ClearWidgets()
{
	ClearCanvasLayer(15);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D14E8,
	"\taddu $2, $2, $5\n"
	"\tnop\n");

extern "C" GAME_SECTION(GetMenuHelplogState7) GuiState &GetMenuHelplogState7(int index)
{
	if (!menuHelplogState70Ready) {
		initScreenState(&menuHelplogState70, Init___dupe25, Deinit___dupe26, Update___dupe88, 0, 0);
		register int ready __asm__("$3") = 1;
		menuHelplogState70Ready = ready;
	}
	if (!menuHelplogState71Ready) {
		initScreenState(&menuHelplogState71, Init___dupe25, Deinit___dupe26, Update___dupe88, 0, 0);
		register int ready __asm__("$3") = 1;
		menuHelplogState71Ready = ready;
	}
	if (!menuHelplogState72Ready) {
		initScreenState(&menuHelplogState72, Init___dupe25, Deinit___dupe26, Update___dupe88, 0, 0);
		register int ready __asm__("$3") = 1;
		menuHelplogState72Ready = ready;
	}
	if (!menuHelplogState73Ready) {
		initScreenState(&menuHelplogState73, Init___dupe25, Deinit___dupe26, Update___dupe88, 0, 0);
		register int ready __asm__("$3") = 1;
		menuHelplogState73Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuHelplogState7Table, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(FUN_004d1640) void FUN_004d1640()
{
	FastMemSet(movePlayers, 0, sizeof(movePlayers));
}

extern "C" GAME_SECTION(MenuStats_Start6) void MenuStats_Start6(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuHelplogState7(player));
	StartThread___dupe3(GetMenuHelplogState7(player));
	SetCurrentCanvas(previous);
	GuiMain_PlaySound(11);
}

extern "C" GAME_SECTION(func_004D16D0) void func_004D16D0(int player)
{
	movePlayers[player].state = 2;
	GuiMain_PlaySound(12);
}
