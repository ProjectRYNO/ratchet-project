#include "common.h"
#include "types.h"
#include "game_section.h"
#include "menucallbacks.h"

typedef struct helplogFile {
	/* 0x00 */ int offset;
	/* 0x04 */ int length;
} helplogFile_t;

typedef struct helplogEntry {
	/* 0x00 */ char name[48];
	/* 0x30 */ int id;
} helplogEntry_t;

typedef struct helplogItem {
	/* 0x00 */ u8 bEnabled;
	/* 0x04 */ int panel;
	/* 0x08 */ helplogEntry_t *pData;
	/* 0x0c */ u8 bDirty;
	/* 0x0d */ u8 bCreated;
	/* 0x10 */ float fOffset;
	/* 0x14 */ float fHalfSize;
} helplogItem_t;

typedef struct helplogList {
	/* 0x00 */ u8 box[0x2c];
	/* 0x2c */ u32 frame;
	/* 0x30 */ u8 reserved[4];
	/* 0x34 */ helplogItem_t *items;
	/* 0x38 */ u8 settings[0x18];
	/* 0x50 */ int count;
	/* 0x54 */ int focus;
	/* 0x58 */ int updates;
	/* 0x5c */ float idealOffset;
	/* 0x60 */ float offset;
	/* 0x64 */ int firstVisible;
	/* 0x68 */ int lastVisible;
} helplogList_t;

typedef struct helplogPlayer {
	/* 0x000 */ int iState;
	/* 0x004 */ int iCursor;
	/* 0x008 */ int iUpdate;
	/* 0x00c */ DataSource *image;
	/* 0x010 */ DataSource *footer;
	/* 0x014 */ helplogItem_t items[100];
	/* 0x974 */ helplogList_t list;
} helplogPlayer_t;

extern "C" {
	extern helplogPlayer_t helplogPlayers[4] __asm__("D_00316D00");
	extern helplogEntry_t helplogEntries[100] __asm__("D_00319480");
	extern helplogFile_t backgroundFiles[] __asm__("D_001CDAB8");
	struct moby;
	void SetTarget___dupe2(helplogList_t *, u32 target, bool jump);
	void SetShown(helplogList_t *, bool);
	void SetFocus(helplogList_t *, int);
	bool Update___dupe61(helplogList_t *);
	void GetFocusRect(helplogList_t *, float &, float &, float &, float &);
	void GuiSupport_SetCursorTarget(int, int, float, float, float, float, bool);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	void GuiSupport_DetachCursor(int, int, int, bool);
	int GuiMain_GetBaseFrame(int);
	void SetFrame(int *, float, int);
	short sound_CorePlay(u32, u32, moby *);
	int sound_Update();
	void MenuHelplog_UpdateHelplogCB(helplogList_t *, helplogItem_t *, int);
	void MenuHelplog_UpdateCursors();
	u32 MenuHelplog_GetStatusColor(helplogEntry_t *);
	extern int MenuHelplog_Screen;
	void ExitState(GuiState &state);
	void GuiSupport_ShowCursors(int player, int count);
	void GuiSupport_ShowFrames(int player, int count);
	void GuiSupport_SetFrameTarget___dupe2(int player, int frame, int target);
	void GuiMenu_StartNextScreen(int player);
	int GuiMain_GetMenuCommand(int exception);
	void Create___dupe2(helplogList_t *list, helplogItem_t *items, int count,
		void (*update)(helplogList_t *, helplogItem_t *, int), int source, int bounds);
	void Create___dupe3(int *panel, int screen, int canvas);
	void Insert(helplogList_t *list, void *data, int index);
	void FocusPrev(helplogList_t *list);
	void FocusNext(helplogList_t *list);
	u32 Element(int *panel, int index);
	void PIB_DropImage(DataSource *image);
	DataSource *PIB_GetImage(helplogFile_t *file, int sector);
	char *msg_string(int id);
	void MenuHelplog_CreateWidgets();
	void MenuHelplog_ClearWidgets();
	void MenuHelplog_ChangeHelplog(bool previous);
	void MenuHelplog_UpdateHelplogList();
	void MenuHelplog_UpdateCurrentHelplog();
	void MenuHelplog_HandleInput();
	void MenuHelplog_SystemCancel();
	extern u16 HelpLog[];
	extern int HelpLogPos;
	extern char *HelpMsgs;
	void FastMemZero(void *, int);
	u32 strlen(const char *);
	char *strncpy(char *, const char *, u32);
	void FastMemSet(void *, int, int);
	void MenuHelplog_Truncate(const char *, char *, u32);
	bool MenuHelplog_CheckIfEmptyText(char *);
	void Init___dupe23(GuiState &);
	void Deinit___dupe24(GuiState &);
	void Update___dupe86(GuiState &);
	extern GuiState menuHelplogState0 __asm__("D_00316CA0");
	int menuHelplogState0Ready __asm__("MenuHelplogState0_guard") GAME_GP_DATA = 0;
	extern GuiState menuHelplogState1 __asm__("D_00316CB8");
	int menuHelplogState1Ready __asm__("MenuHelplogState1_guard") GAME_GP_DATA = 0;
	extern GuiState menuHelplogState2 __asm__("D_00316CD0");
	int menuHelplogState2Ready __asm__("MenuHelplogState2_guard") GAME_GP_DATA = 0;
	extern GuiState menuHelplogState3 __asm__("D_00316CE8");
	int menuHelplogState3Ready __asm__("MenuHelplogState3_guard") GAME_GP_DATA = 0;
	extern GuiState *menuHelplogStateTable[4] __asm__("D_21FAD0");
}

extern "C" GAME_SECTION(GetMenuHelplogState) GuiState &GetMenuHelplogState(int index)
{
	if (!menuHelplogState0Ready) {
		initScreenState(&menuHelplogState0, Init___dupe23, Deinit___dupe24, Update___dupe86, 0, 0);
		register int ready __asm__("$3") = 1;
		menuHelplogState0Ready = ready;
	}
	if (!menuHelplogState1Ready) {
		initScreenState(&menuHelplogState1, Init___dupe23, Deinit___dupe24, Update___dupe86, 0, 0);
		register int ready __asm__("$3") = 1;
		menuHelplogState1Ready = ready;
	}
	if (!menuHelplogState2Ready) {
		initScreenState(&menuHelplogState2, Init___dupe23, Deinit___dupe24, Update___dupe86, 0, 0);
		register int ready __asm__("$3") = 1;
		menuHelplogState2Ready = ready;
	}
	if (!menuHelplogState3Ready) {
		initScreenState(&menuHelplogState3, Init___dupe23, Deinit___dupe24, Update___dupe86, 0, 0);
		register int ready __asm__("$3") = 1;
		menuHelplogState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuHelplogStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(MenuHelplog_Init) void MenuHelplog_Init()
{
	FastMemSet(helplogPlayers, 0, sizeof(helplogPlayers));
}

extern "C" GAME_SECTION(MenuHelplog_Start) void MenuHelplog_Start(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuHelplogState(player));
	StartThread___dupe3(GetMenuHelplogState(player));
	SetCurrentCanvas(previous);
	GuiMain_PlaySound(11);
}

extern "C" GAME_SECTION(MenuHelplog_Stop) void MenuHelplog_Stop(int player)
{
	helplogPlayers[player].iState = 2;
	GuiMain_PlaySound(12);
}

static inline int getCount(helplogList_t *list)
{
	return list->count;
}

static inline void addFrame(int *screen, int frame)
{
	AddFrameToContainer(*screen, frame);
}

static inline int getFrame(helplogList_t *list)
{
	return list->frame;
}

static inline int getContainer(int *panel)
{
	return *panel;
}

extern "C" GAME_SECTION(Init___dupe23) void Init___dupe23(GuiState &state)
{
	int player = GetCurrentCanvas();
	helplogPlayer_t *data = &helplogPlayers[player];
	MenuHelplog_CreateWidgets();
	data->iState = 1;
	data->iCursor = 0;
	Create___dupe2(&data->list, data->items, 100, MenuHelplog_UpdateHelplogCB, 30, 1);
	addFrame(&MenuHelplog_Screen, getFrame(&data->list));
	SetTarget___dupe2(&data->list, Element(&MenuHelplog_Screen, 9), true);
	SetShown(&data->list, true);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&MenuHelplog_Screen, 10));
	GuiSupport_ShowFrames(player, 1);
	GuiSupport_AttachCursor(player, 0, getContainer(&MenuHelplog_Screen), Element(&MenuHelplog_Screen, 10), false);
	GuiSupport_ShowCursors(player, 1);
	for (int i = HelpLogPos - 1; i >= 0; --i) {
		if (HelpLog[i] == 0x28f6 || HelpLog[i] == 0x28f8)
			continue;
		char *text = msg_string(HelpLog[i]);
		if (MenuHelplog_CheckIfEmptyText(text))
			continue;
		helplogEntry_t *entry = &helplogEntries[i];
		Insert(&data->list, entry, -1);
		MenuHelplog_Truncate(text, entry->name, sizeof(entry->name));
		entry->id = HelpLog[i];
	}
	if (getCount(&data->list) > 0)
		SetFocus(&data->list, 0);
	data->image = PIB_GetImage(&backgroundFiles[7], -1);
	SetTexture(Element(&MenuHelplog_Screen, 7), 1);
	SetRectangleDataSource(Element(&MenuHelplog_Screen, 7), *data->image);
	data->footer = PIB_GetImage(&backgroundFiles[0], -1);
	SetTexture(Element(&MenuHelplog_Screen, 1), 1);
	SetRectangleDataSource(Element(&MenuHelplog_Screen, 1), *data->footer);
	data->iUpdate = 7;
}

extern "C" GAME_SECTION(MenuHelplog_CheckIfEmptyText) bool MenuHelplog_CheckIfEmptyText(char *text)
{
	return text == HelpMsgs;
}

extern "C" GAME_SECTION(Deinit___dupe24) void Deinit___dupe24(GuiState &state)
{
	int player = GetCurrentCanvas();
	helplogPlayer_t *data = &helplogPlayers[player];
	data->iUpdate = 0;
	GuiSupport_DetachCursor(player, 0, MenuHelplog_Screen, false);
	MenuHelplog_ClearWidgets();
	if (data->image) {
		PIB_DropImage(data->image);
		data->image = 0;
	}
	if (data->footer) {
		PIB_DropImage(data->footer);
		data->footer = 0;
	}
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(Update___dupe86) void Update___dupe86(GuiState &state)
{
	int player = GetCurrentCanvas();
	helplogPlayer_t *data = &helplogPlayers[player];
	switch (data->iState) {
	case 1:
		data->iState = 0;
		break;
	case 2:
		ExitState(state);
		break;
	case 0:
		MenuHelplog_HandleInput();
		break;
	}
	if (data->iUpdate & 1)
		MenuHelplog_UpdateHelplogList();
	if (data->iUpdate & 2)
		MenuHelplog_UpdateCurrentHelplog();
	Update___dupe61(&data->list);
	if (data->iUpdate & 4)
		MenuHelplog_UpdateCursors();
}

extern "C" GAME_SECTION(MenuHelplog_UpdateHelplogCB) void MenuHelplog_UpdateHelplogCB(helplogList_t *list, helplogItem_t *item, int index)
{
	helplogEntry_t *entry = item->pData;
	SetText(Element(&item->panel, 2), entry->name);
	if (index == list->focus)
		SetColor(Element(&item->panel, 2), 0x80d0d0d0);
	else
		SetColor(Element(&item->panel, 2), MenuHelplog_GetStatusColor(entry));
}

extern "C" GAME_SECTION(MenuHelplog_UpdateHelplogList) void MenuHelplog_UpdateHelplogList()
{
	helplogPlayer_t *data = &helplogPlayers[GetCurrentCanvas()];
	data->iUpdate &= ~1;
}

static inline helplogItem_t *getFocusedItem(helplogList_t *list)
{
	if (list->focus < 0)
		return 0;
	return &list->items[list->focus];
}

extern "C" GAME_SECTION(MenuHelplog_UpdateCurrentHelplog) void MenuHelplog_UpdateCurrentHelplog()
{
	helplogPlayer_t *data = &helplogPlayers[GetCurrentCanvas()];
	if (getCount(&data->list) > 0) {
		helplogEntry_t *entry = getFocusedItem(&data->list)->pData;
		SetText(Element(&MenuHelplog_Screen, 13), msg_string(entry->id));
		SetVisibility(Element(&MenuHelplog_Screen, 13), true);
	} else {
		SetVisibility(Element(&MenuHelplog_Screen, 13), false);
	}
	data->iUpdate &= ~2;
}

extern "C" GAME_SECTION(MenuHelplog_UpdateCursors) void MenuHelplog_UpdateCursors()
{
	int player = GetCurrentCanvas();
	helplogPlayer_t *data = &helplogPlayers[player];
	float x, y, w, h;
	GetFocusRect(&data->list, x, y, w, h);
	GuiSupport_SetCursorTarget(player, 0, x, y, w, h, false);
	data->iUpdate &= ~4;
}

extern "C" GAME_SECTION(MenuHelplog_GetStatusColor) u32 MenuHelplog_GetStatusColor(helplogEntry_t *item)
{
	return 0x80808080;
}

extern "C" GAME_SECTION(MenuHelplog_Truncate) void MenuHelplog_Truncate(const char *src, char *dst, u32 desired)
{
	// Retail assumes a nonempty message with at least one non-space character.
	const u8 *bytes = (const u8 *)src;
	FastMemZero(dst, desired);
	u32 capacity = 48;
	u32 srcLen = strlen(src);
	bool ellipsis = false;
	if (capacity < desired)
		desired = capacity;
	if (srcLen < desired) {
		desired = srcLen;
	} else {
		ellipsis = true;
		// Leave room for three dots and the terminator, preserving two-byte glyphs.
		desired -= 4;
		u32 actual = 0;
		while (actual < desired) {
			if (bytes[actual] & 0x80) {
				if (actual <= desired - 2)
					actual += 2;
				else
					break;
			} else {
				++actual;
			}
		}
		desired = actual;
	}
	u32 dstLen = desired - 1;
	for (;;) {
		if (dstLen) {
			if (bytes[dstLen] != ' ' || (bytes[dstLen - 1] & 0x80))
				break;
			--dstLen;
		} else {
			if (bytes[0] == ' ')
				--dstLen;
			else
				break;
		}
	}
	strncpy(dst, src, dstLen + 1);
	if (ellipsis) {
		dst[dstLen + 1] = '.';
		dst[dstLen + 2] = '.';
		dst[dstLen + 3] = '.';
		dst[dstLen + 4] = 0;
	}
}

extern "C" GAME_SECTION(MenuHelplog_ChangeHelplog) void MenuHelplog_ChangeHelplog(bool previous)
{
	helplogPlayer_t *data = &helplogPlayers[GetCurrentCanvas()];
	helplogList_t *list = &data->list;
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

extern "C" GAME_SECTION(MenuHelplog_HandleInput) void MenuHelplog_HandleInput()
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
		MenuHelplog_ChangeHelplog(previous);
		break;
	case 13:
		MenuHelplog_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuHelplog_SystemCancel) void MenuHelplog_SystemCancel()
{
	GuiMain_SetMainMenuSoundFlag();
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuHelplog_CreateWidgets) void MenuHelplog_CreateWidgets()
{
	int player = GetCurrentCanvas();
	Create___dupe3(&MenuHelplog_Screen, 35, -1);
	SetCanvasLayer(15, MenuHelplog_Screen);
	SetFrame(&MenuHelplog_Screen, GuiMain_GetBaseFrame(player), -1);
	SetText(Element(&MenuHelplog_Screen, 11), msg_string(0x2350));
	SetText(Element(&MenuHelplog_Screen, 12), msg_string(0x237d));
	SetTextAreaAutoScrollControl(Element(&MenuHelplog_Screen, 13), true, true, true,
		false, false, false, false, 0);
	SetDropShadow(Element(&MenuHelplog_Screen, 13), true);
	SetTextAreaScrollSpeeds(Element(&MenuHelplog_Screen, 13), 0.00031f, 180, 10);
}

extern "C" GAME_SECTION(MenuHelplog_ClearWidgets) void MenuHelplog_ClearWidgets()
{
	ClearCanvasLayer(15);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004CFEE0,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
