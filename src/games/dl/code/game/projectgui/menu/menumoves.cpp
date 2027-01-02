#include "common.h"
#include "types.h"
#include "game_section.h"
#include "menucallbacks.h"

typedef struct moveFile {
	/* 0x00 */ int offset;
	/* 0x04 */ int length;
} moveFile_t;

typedef struct moveEntry {
	/* 0x00 */ u8 locked;
	/* 0x04 */ int titleId;
	/* 0x08 */ int descId;
	/* 0x0c */ int plateId;
} moveEntry_t;

typedef struct moveItem {
	/* 0x00 */ u8 bEnabled;
	/* 0x04 */ int panel;
	/* 0x08 */ moveEntry_t *pData;
	/* 0x0c */ u8 bDirty;
	/* 0x0d */ u8 bCreated;
	/* 0x10 */ float fOffset;
	/* 0x14 */ float fHalfSize;
} moveItem_t;

typedef struct moveList {
	/* 0x00 */ u8 box[0x2c];
	/* 0x2c */ u32 frame;
	/* 0x30 */ u8 reserved[4];
	/* 0x34 */ moveItem_t *items;
	/* 0x38 */ u8 settings[0x18];
	/* 0x50 */ int count;
	/* 0x54 */ int focus;
	/* 0x58 */ int updates;
	/* 0x5c */ float idealOffset;
	/* 0x60 */ float offset;
	/* 0x64 */ int firstVisible;
	/* 0x68 */ int lastVisible;
} moveList_t;

typedef struct movePlayer {
	/* 0x000 */ int iState;
	/* 0x004 */ int iCursor;
	/* 0x008 */ int iUpdate;
	/* 0x00c */ DataSource *image;
	/* 0x010 */ DataSource *plate;
	/* 0x014 */ DataSource *footer;
	/* 0x018 */ moveItem_t items[9];
	/* 0x0f0 */ moveList_t list;
} movePlayer_t;

extern "C" {
	extern movePlayer_t movePlayers[4] __asm__("D_0031B050");
	extern moveEntry_t moveEntries[9] __asm__("D_0031B5C0");
	extern moveFile_t backgroundFiles[] __asm__("D_001CDAB8");
	struct moby;
	void SetTarget___dupe2(moveList_t *, u32 target, bool jump);
	void SetShown(moveList_t *, bool);
	void SetFocus(moveList_t *, int);
	bool Update___dupe61(moveList_t *);
	void GetFocusRect(moveList_t *, float &, float &, float &, float &);
	void GuiSupport_SetCursorTarget(int, int, float, float, float, float, bool);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	void GuiSupport_DetachCursor(int, int, int, bool);
	int GuiMain_GetBaseFrame(int);
	void SetFrame(int *, float, int);
	short sound_CorePlay(u32, u32, moby *);
	int sound_Update();
	void MenuMoves_UpdateMoveCB(moveList_t *, moveItem_t *, int);
	void MenuMoves_UpdateCursors();
	u32 MenuMoves_GetStatusColor(moveEntry_t *);
	int MenuMoves_GetTitleID(int);
	int MenuMoves_GetDescID(int);
	int MenuMoves_GetPlateID(int);
	extern moveFile_t moveFiles[] __asm__("D_001CDED8");
	extern int MenuMoves_Screen;
	void ExitState(GuiState &state);
	void GuiSupport_ShowCursors(int player, int count);
	void GuiSupport_ShowFrames(int player, int count);
	void GuiSupport_SetFrameTarget___dupe2(int player, int frame, int target);
	void GuiMenu_StartNextScreen(int player);
	int GuiMain_GetMenuCommand(int exception);
	void Create___dupe2(moveList_t *list, moveItem_t *items, int count,
		void (*update)(moveList_t *, moveItem_t *, int), int source, int bounds);
	void Create___dupe3(int *panel, int screen, int canvas);
	void Insert(moveList_t *list, void *data, int index);
	void FocusPrev(moveList_t *list);
	void FocusNext(moveList_t *list);
	u32 Element(int *panel, int index);
	void PIB_DropImage(DataSource *image);
	DataSource *PIB_GetImage(moveFile_t *file, int sector);
	char *msg_string(int id);
	void MenuMoves_CreateWidgets();
	void MenuMoves_ClearWidgets();
	void MenuMoves_ChangeMove(bool previous);
	void MenuMoves_UpdateMovesList();
	void MenuMoves_UpdateCurrentMove();
	void MenuMoves_HandleInput();
	void MenuMoves_SystemCancel();
}

static inline int getCount(moveList_t *list)
{
	return list->count;
}

static inline void addFrame(int *screen, int frame)
{
	AddFrameToContainer(*screen, frame);
}

static inline int getFrame(moveList_t *list)
{
	return list->frame;
}

static inline int getContainer(int *panel)
{
	return *panel;
}

extern "C" GAME_SECTION(Init___dupe25) void Init___dupe25(GuiState &state)
{
	int player = GetCurrentCanvas();
	movePlayer_t *data = &movePlayers[player];
	MenuMoves_CreateWidgets();
	data->iState = 1;
	data->iCursor = 0;
	Create___dupe2(&data->list, data->items, 9, MenuMoves_UpdateMoveCB, 39, 1);
	addFrame(&MenuMoves_Screen, getFrame(&data->list));
	SetTarget___dupe2(&data->list, Element(&MenuMoves_Screen, 10), true);
	SetShown(&data->list, true);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&MenuMoves_Screen, 13));
	GuiSupport_ShowFrames(player, 1);
	GuiSupport_AttachCursor(player, 0, getContainer(&MenuMoves_Screen), Element(&MenuMoves_Screen, 13), false);
	GuiSupport_ShowCursors(player, 1);
	moveEntry_t *entry = moveEntries;
	for (int i = 0; i < 9; ++i, ++entry) {
		Insert(&data->list, entry, -1);
		entry->titleId = MenuMoves_GetTitleID(i);
		entry->descId = MenuMoves_GetDescID(i);
		entry->plateId = MenuMoves_GetPlateID(i);
	}
	if (getCount(&data->list) > 0)
		SetFocus(&data->list, 0);
	data->image = PIB_GetImage(&backgroundFiles[8], -1);
	SetTexture(Element(&MenuMoves_Screen, 4), 1);
	SetRectangleDataSource(Element(&MenuMoves_Screen, 4), *data->image);
	SetTexture(Element(&MenuMoves_Screen, 11), 1);
	data->footer = PIB_GetImage(&backgroundFiles[0], -1);
	SetTexture(Element(&MenuMoves_Screen, 1), 1);
	SetRectangleDataSource(Element(&MenuMoves_Screen, 1), *data->footer);
	data->iUpdate = 7;
}

extern "C" GAME_SECTION(Deinit___dupe26) void Deinit___dupe26(GuiState &state)
{
	int player = GetCurrentCanvas();
	movePlayer_t *data = &movePlayers[player];
	data->iUpdate = 0;
	GuiSupport_DetachCursor(player, 0, MenuMoves_Screen, false);
	MenuMoves_ClearWidgets();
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

extern "C" GAME_SECTION(Update___dupe88) void Update___dupe88(GuiState &state)
{
	int player = GetCurrentCanvas();
	movePlayer_t *data = &movePlayers[player];
	switch (data->iState) {
	case 1:
		data->iState = 0;
		break;
	case 2:
		ExitState(state);
		break;
	case 0:
		MenuMoves_HandleInput();
		break;
	}
	if (data->iUpdate & 1)
		MenuMoves_UpdateMovesList();
	if (data->iUpdate & 2)
		MenuMoves_UpdateCurrentMove();
	Update___dupe61(&data->list);
	if (data->iUpdate & 4)
		MenuMoves_UpdateCursors();
}

extern "C" GAME_SECTION(MenuMoves_UpdateMoveCB) void MenuMoves_UpdateMoveCB(moveList_t *list, moveItem_t *item, int index)
{
	moveEntry_t *entry = item->pData;
	SetText(Element(&item->panel, 2), msg_string(entry->titleId));
	if (index == list->focus)
		SetColor(Element(&item->panel, 2), 0x80d0d0d0);
	else
		SetColor(Element(&item->panel, 2), MenuMoves_GetStatusColor(entry));
}

extern "C" GAME_SECTION(MenuMoves_UpdateMovesList) void MenuMoves_UpdateMovesList()
{
	movePlayer_t *data = &movePlayers[GetCurrentCanvas()];
	data->iUpdate &= ~1;
}

static inline moveItem_t *getFocusedItem(moveList_t *list)
{
	if (list->focus < 0)
		return 0;
	return &list->items[list->focus];
}

extern "C" GAME_SECTION(MenuMoves_UpdateCurrentMove) void MenuMoves_UpdateCurrentMove()
{
	movePlayer_t *data = &movePlayers[GetCurrentCanvas()];
	moveEntry_t *entry = getFocusedItem(&data->list)->pData;
	SetText(Element(&MenuMoves_Screen, 16), msg_string(entry->descId));
	moveFile_t *file = &moveFiles[entry->plateId];
	if (data->plate) {
		PIB_DropImage(data->plate);
		data->plate = 0;
	}
	data->plate = PIB_GetImage(file, -1);
	SetRectangleDataSource(Element(&MenuMoves_Screen, 11), *data->plate);
	data->iUpdate &= ~2;
}

extern "C" GAME_SECTION(MenuMoves_UpdateCursors) void MenuMoves_UpdateCursors()
{
	int player = GetCurrentCanvas();
	movePlayer_t *data = &movePlayers[player];
	float x, y, w, h;
	GetFocusRect(&data->list, x, y, w, h);
	GuiSupport_SetCursorTarget(player, 0, x, y, w, h, false);
	data->iUpdate &= ~4;
}

extern "C" GAME_SECTION(MenuMoves_GetStatusColor) u32 MenuMoves_GetStatusColor(moveEntry_t *item)
{
	return !item->locked ? 0x80808080 : 0x80404040;
}

extern "C" GAME_SECTION(MenuMoves_ChangeMove) void MenuMoves_ChangeMove(bool previous)
{
	movePlayer_t *data = &movePlayers[GetCurrentCanvas()];
	moveList_t *list = &data->list;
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

extern "C" GAME_SECTION(MenuMoves_HandleInput) void MenuMoves_HandleInput()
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
		MenuMoves_ChangeMove(previous);
		break;
	case 13:
		MenuMoves_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuMoves_SystemCancel) void MenuMoves_SystemCancel()
{
	GuiMain_SetMainMenuSoundFlag();
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuMoves_CreateWidgets) void MenuMoves_CreateWidgets()
{
	int player = GetCurrentCanvas();
	Create___dupe3(&MenuMoves_Screen, 51, -1);
	SetCanvasLayer(15, MenuMoves_Screen);
	SetFrame(&MenuMoves_Screen, GuiMain_GetBaseFrame(player), -1);
	SetText(Element(&MenuMoves_Screen, 14), msg_string(0x2350));
	SetText(Element(&MenuMoves_Screen, 15), msg_string(0x2387));
	SetTextAreaAutoScrollControl(Element(&MenuMoves_Screen, 16), true, true, true,
		false, false, false, false, 0);
	SetDropShadow(Element(&MenuMoves_Screen, 16), true);
	SetTextAreaScrollSpeeds(Element(&MenuMoves_Screen, 16), 0.00031f, 180, 10);
}

extern "C" GAME_SECTION(MenuMoves_ClearWidgets) void MenuMoves_ClearWidgets()
{
	ClearCanvasLayer(15);
}

extern "C" GAME_SECTION(MenuMoves_GetTitleID) int MenuMoves_GetTitleID(int index)
{
	extern const int titleIds[] __asm__("D_3D2988");
	return titleIds[index];
}

extern "C" GAME_SECTION(MenuMoves_GetDescID) int MenuMoves_GetDescID(int index)
{
	extern const int descIds[] __asm__("D_3D29B0");
	return descIds[index];
}

extern "C" GAME_SECTION(MenuMoves_GetPlateID) int MenuMoves_GetPlateID(int index)
{
	extern const int plateIds[] __asm__("D_3D29D8");
	return plateIds[index];
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D20A0,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
