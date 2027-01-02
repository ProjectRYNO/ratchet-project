#include "common.h"
#include "types.h"
#include "game_section.h"
#include "menucallbacks.h"

typedef struct cutawayFile {
	/* 0x00 */ int offset;
	/* 0x04 */ int length;
} cutawayFile_t;

typedef struct cutawayItem {
	/* 0x00 */ u8 bEnabled;
	/* 0x04 */ int panel;
	/* 0x08 */ int *pData;
	/* 0x0c */ u8 bDirty;
	/* 0x0d */ u8 bCreated;
	/* 0x10 */ float fOffset;
	/* 0x14 */ float fHalfSize;
} cutawayItem_t;

typedef struct cutawayList {
	/* 0x00 */ u8 box[0x34];
	/* 0x34 */ cutawayItem_t *items;
	/* 0x38 */ u8 settings[0x18];
	/* 0x50 */ int count;
	/* 0x54 */ int focus;
	/* 0x58 */ int updates;
	/* 0x5c */ float idealOffset;
	/* 0x60 */ float offset;
	/* 0x64 */ int firstVisible;
	/* 0x68 */ int lastVisible;
} cutawayList_t;

typedef struct cutawayPlayer {
	/* 0x000 */ int iState;
	/* 0x004 */ int iCursor;
	/* 0x008 */ int iUpdate;
	/* 0x00c */ cutawayItem_t items[7];
	/* 0x0b4 */ cutawayList_t list;
	/* 0x120 */ DataSource *image;
} cutawayPlayer_t;

extern "C" {
	extern cutawayPlayer_t cutaways[4] __asm__("D_00321650");
	extern int cutawayIndices[7] __asm__("D_00321AE0");
	extern cutawayFile_t cutawayFiles[] __asm__("D_001CE1B0");
	extern char cutawayText[48] __asm__("D_00321620");
	extern char cutawayFormat[] __asm__("D_21FC60");
	extern int MenuRobotCutaways_Screen;
	void FastMemSet(void *dst, int value, int size);
	void ExitState(GuiState &state);
	void GuiSupport_ShowCursor(int player, int cursor);
	void GuiSupport_HideCursor(int player, int cursor);
	void GuiSupport_ShowFrames(int player, int count);
	void GuiSupport_SetFrameTarget___dupe2(int player, int frame, int target);
	void GuiMenu_StartNextScreen(int player);
	int GuiMain_GetMenuCommand(int exception);
	void Create___dupe2(cutawayList_t *list, cutawayItem_t *items, int count,
		void (*update)(cutawayList_t *, cutawayItem_t *, int), int source, int bounds);
	void Create___dupe3(int *panel, int screen, int canvas);
	void Clear(cutawayList_t *list);
	void Insert(cutawayList_t *list, void *data, int index);
	void FocusPrev(cutawayList_t *list);
	void FocusNext(cutawayList_t *list);
	u32 Element(int *panel, int index);
	void PIB_DropImage(DataSource *image);
	DataSource *PIB_GetImage(cutawayFile_t *file, int sector);
	char *msg_string(int id);
	int sprintf(char *dst, const char *fmt, ...);
	void MenuRobotCutaways_CreateWidgets();
	void MenuRobotCutaways_ClearWidgets();
	void MenuRobotCutaways_ChangeCutaway(bool previous);
	void MenuRobotCutaways_SetupCutawayList();
	void MenuRobotCutaways_UpdateCutaway();
	void MenuRobotCutaways_HandleInput();
	void MenuRobotCutaways_SystemCancel();
	void Init___dupe32(GuiState &);
	void Deinit___dupe33(GuiState &);
	void Update___dupe95(GuiState &);
	extern GuiState menuRobotCutawaysState0 __asm__("D_003215C0");
	int menuRobotCutawaysState0Ready __asm__("D_221B54") GAME_GP_DATA = 0;
	extern GuiState menuRobotCutawaysState1 __asm__("D_003215D8");
	int menuRobotCutawaysState1Ready __asm__("D_221B58") GAME_GP_DATA = 0;
	extern GuiState menuRobotCutawaysState2 __asm__("D_003215F0");
	int menuRobotCutawaysState2Ready __asm__("D_221B5C") GAME_GP_DATA = 0;
	extern GuiState menuRobotCutawaysState3 __asm__("D_00321608");
	int menuRobotCutawaysState3Ready __asm__("D_221B60") GAME_GP_DATA = 0;
	extern GuiState *menuRobotCutawaysStateTable[4] __asm__("D_21FC50");
}

extern "C" GAME_SECTION(GetMenuRobotCutawaysState) GuiState &GetMenuRobotCutawaysState(int index)
{
	if (!menuRobotCutawaysState0Ready) {
		initScreenState(&menuRobotCutawaysState0, Init___dupe32, Deinit___dupe33, Update___dupe95, 0, 0);
		register int ready __asm__("$3") = 1;
		menuRobotCutawaysState0Ready = ready;
	}
	if (!menuRobotCutawaysState1Ready) {
		initScreenState(&menuRobotCutawaysState1, Init___dupe32, Deinit___dupe33, Update___dupe95, 0, 0);
		register int ready __asm__("$3") = 1;
		menuRobotCutawaysState1Ready = ready;
	}
	if (!menuRobotCutawaysState2Ready) {
		initScreenState(&menuRobotCutawaysState2, Init___dupe32, Deinit___dupe33, Update___dupe95, 0, 0);
		register int ready __asm__("$3") = 1;
		menuRobotCutawaysState2Ready = ready;
	}
	if (!menuRobotCutawaysState3Ready) {
		initScreenState(&menuRobotCutawaysState3, Init___dupe32, Deinit___dupe33, Update___dupe95, 0, 0);
		register int ready __asm__("$3") = 1;
		menuRobotCutawaysState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuRobotCutawaysStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(MenuRobotCutaways_Init) void MenuRobotCutaways_Init()
{
	FastMemSet(cutaways, 0, sizeof(cutaways));
}

extern "C" GAME_SECTION(MenuRobotCutaways_Start) void MenuRobotCutaways_Start(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuRobotCutawaysState(player));
	StartThread___dupe3(GetMenuRobotCutawaysState(player));
	SetCurrentCanvas(previous);
	GuiMain_PlaySound(11);
}

extern "C" GAME_SECTION(MenuRobotCutaways_Stop) void MenuRobotCutaways_Stop(int player)
{
	cutaways[player].iState = 1;
	GuiMain_PlaySound(12);
}

extern "C" GAME_SECTION(Init___dupe32) void Init___dupe32(GuiState &state)
{
	int player = GetCurrentCanvas();
	cutawayPlayer_t *data = &cutaways[player];
	MenuRobotCutaways_CreateWidgets();
	data->iCursor = 0;
	data->iState = 0;
	Create___dupe2(&data->list, data->items, 7, 0, 0, 0);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&MenuRobotCutaways_Screen, 6));
	GuiSupport_ShowFrames(player, 1);
	GuiSupport_HideCursor(player, 0);
	Clear(&data->list);
	data->iUpdate = 7;
}

extern "C" GAME_SECTION(Deinit___dupe33) void Deinit___dupe33(GuiState &state)
{
	int player = GetCurrentCanvas();
	cutawayPlayer_t *data = &cutaways[player];
	data->iUpdate = 0;
	MenuRobotCutaways_ClearWidgets();
	GuiSupport_ShowCursor(player, 0);
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(Update___dupe95) void Update___dupe95(GuiState &state)
{
	cutawayPlayer_t *data = &cutaways[GetCurrentCanvas()];
	switch (data->iState) {
	case 0:
		data->iState = 2;
		break;
	case 1:
		ExitState(state);
		break;
	case 2:
		MenuRobotCutaways_HandleInput();
		break;
	}
	if (data->iUpdate & 1)
		MenuRobotCutaways_SetupCutawayList();
	if (data->iUpdate & 2)
		MenuRobotCutaways_UpdateCutaway();
}

extern "C" GAME_SECTION(MenuRobotCutaways_SetupCutawayList) void MenuRobotCutaways_SetupCutawayList()
{
	cutawayPlayer_t *data = &cutaways[GetCurrentCanvas()];
	Clear(&data->list);
	for (int i = 0; i < 7; ++i) {
		Insert(&data->list, &cutawayIndices[i], -1);
		cutawayIndices[i] = i;
	}
	data->iUpdate &= ~1;
}

static inline cutawayItem_t *getFocusedItem(cutawayList_t *list)
{
	if (list->focus < 0)
		return 0;
	return &list->items[list->focus];
}

extern "C" GAME_SECTION(MenuRobotCutaways_UpdateCutaway) void MenuRobotCutaways_UpdateCutaway()
{
	cutawayPlayer_t *data = &cutaways[GetCurrentCanvas()];
	cutawayList_t *list = &data->list;
	if (list->count > 0) {
		if (data->image) {
			PIB_DropImage(data->image);
			data->image = 0;
		}
		// Retail assumes a nonempty list has a focused item.
		cutawayItem_t *item = getFocusedItem(list);
		int *index = item->pData;
		data->image = PIB_GetImage(&cutawayFiles[*index], -1);
		SetRectangleDataSource(Element(&MenuRobotCutaways_Screen, 4), *data->image);
	}
	data->iUpdate &= ~2;
}

extern "C" GAME_SECTION(MenuRobotCutaways_HandleInput) void MenuRobotCutaways_HandleInput()
{
	int player = GetCurrentCanvas();
	bool previous = false;
	switch (GuiMain_GetMenuCommand(6)) {
	case 2:
		GuiMenu_PopScreen(player);
		break;
	case 7:
		previous = true;
		// Fall through.
	case 8:
		MenuRobotCutaways_ChangeCutaway(previous);
		break;
	case 13:
		MenuRobotCutaways_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuRobotCutaways_SystemCancel) void MenuRobotCutaways_SystemCancel()
{
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuRobotCutaways_CreateWidgets) void MenuRobotCutaways_CreateWidgets()
{
	Create___dupe3(&MenuRobotCutaways_Screen, 55, -1);
	SetCanvasLayer(15, MenuRobotCutaways_Screen);
	SetText(Element(&MenuRobotCutaways_Screen, 3), msg_string(0x31d5));
	sprintf(cutawayText, cutawayFormat, msg_string(0x3265), msg_string(0x2350));
	SetText(Element(&MenuRobotCutaways_Screen, 2), cutawayText);
	SetTexture(Element(&MenuRobotCutaways_Screen, 4), 1);
}

extern "C" GAME_SECTION(MenuRobotCutaways_ClearWidgets) void MenuRobotCutaways_ClearWidgets()
{
	cutawayPlayer_t *data = &cutaways[GetCurrentCanvas()];
	ClearCanvasLayer(15);
	if (data->image) {
		PIB_DropImage(data->image);
		data->image = 0;
	}
}

extern "C" GAME_SECTION(MenuRobotCutaways_ChangeCutaway) void MenuRobotCutaways_ChangeCutaway(bool previous)
{
	cutawayPlayer_t *data = &cutaways[GetCurrentCanvas()];
	cutawayList_t *list = &data->list;
	if (list->count > 1) {
		if (previous)
			FocusPrev(list);
		else
			FocusNext(list);
		GuiMain_PlaySound(0);
		data->iUpdate |= 2;
	}
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D9DB8,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
