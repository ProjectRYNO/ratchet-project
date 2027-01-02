#include "common.h"
#include "types.h"
#include "game_section.h"
#include "menucallbacks.h"

typedef struct conceptFile {
	/* 0x00 */ int offset;
	/* 0x04 */ int length;
} conceptFile_t;

typedef struct conceptItem {
	/* 0x00 */ u8 bEnabled;
	/* 0x04 */ int panel;
	/* 0x08 */ int *pData;
	/* 0x0c */ u8 bDirty;
	/* 0x0d */ u8 bCreated;
	/* 0x10 */ float fOffset;
	/* 0x14 */ float fHalfSize;
} conceptItem_t;

typedef struct conceptList {
	/* 0x00 */ u8 box[0x34];
	/* 0x34 */ conceptItem_t *items;
	/* 0x38 */ u8 settings[0x18];
	/* 0x50 */ int count;
	/* 0x54 */ int focus;
	/* 0x58 */ int updates;
	/* 0x5c */ float idealOffset;
	/* 0x60 */ float offset;
	/* 0x64 */ int firstVisible;
	/* 0x68 */ int lastVisible;
} conceptList_t;

typedef struct conceptPlayer {
	/* 0x000 */ int iState;
	/* 0x004 */ int iCursor;
	/* 0x008 */ int iUpdate;
	/* 0x00c */ DataSource *image;
	/* 0x010 */ conceptItem_t items[34];
	/* 0x340 */ conceptList_t list;
} conceptPlayer_t;

extern "C" {
	extern conceptPlayer_t conceptPlayers[4] __asm__("D_00320178");
	extern int conceptIndices[34] __asm__("D_00321028");
	extern conceptFile_t conceptFiles[] __asm__("D_001CE1E8");
	extern char conceptText[48] __asm__("D_00320148");
	extern char conceptFormat[] __asm__("D_21FC30");
	extern int MenuConceptArt_Screen;
	void FastMemSet(void *dst, int value, int size);
	void ExitState(GuiState &state);
	void GuiSupport_ShowCursor(int player, int cursor);
	void GuiSupport_HideCursor(int player, int cursor);
	void GuiSupport_ShowFrames(int player, int count);
	void GuiSupport_SetFrameTarget___dupe2(int player, int frame, int target);
	void GuiMenu_StartNextScreen(int player);
	int GuiMain_GetMenuCommand(int exception);
	void Create___dupe2(conceptList_t *list, conceptItem_t *items, int count,
		void (*update)(conceptList_t *, conceptItem_t *, int), int source, int bounds);
	void Create___dupe3(int *panel, int screen, int canvas);
	void Clear(conceptList_t *list);
	void Insert(conceptList_t *list, void *data, int index);
	void FocusPrev(conceptList_t *list);
	void FocusNext(conceptList_t *list);
	u32 Element(int *panel, int index);
	void PIB_DropImage(DataSource *image);
	DataSource *PIB_GetImage(conceptFile_t *file, int sector);
	char *msg_string(int id);
	int sprintf(char *dst, const char *fmt, ...);
	void MenuConceptArt_CreateWidgets();
	void MenuConceptArt_ClearWidgets();
	void MenuConceptArt_ChangeArt(bool previous);
	void MenuConceptArt_SetupConceptArtList();
	void MenuConceptArt_UpdateArt();
	void MenuConceptArt_HandleInput();
	void MenuConceptArt_SystemCancel();
	void Init___dupe30(GuiState &);
	void Deinit___dupe31(GuiState &);
	void Update___dupe93(GuiState &);
	extern GuiState menuConceptArtState0 __asm__("D_003200E8");
	int menuConceptArtState0Ready __asm__("D_221B14") GAME_GP_DATA = 0;
	extern GuiState menuConceptArtState1 __asm__("D_00320100");
	int menuConceptArtState1Ready __asm__("D_221B18") GAME_GP_DATA = 0;
	extern GuiState menuConceptArtState2 __asm__("D_00320118");
	int menuConceptArtState2Ready __asm__("D_221B1C") GAME_GP_DATA = 0;
	extern GuiState menuConceptArtState3 __asm__("D_00320130");
	int menuConceptArtState3Ready __asm__("D_221B20") GAME_GP_DATA = 0;
	extern GuiState *menuConceptArtStateTable[4] __asm__("D_21FC20");
}

extern "C" GAME_SECTION(GetMenuConceptArtState) GuiState &GetMenuConceptArtState(int index)
{
	if (!menuConceptArtState0Ready) {
		initScreenState(&menuConceptArtState0, Init___dupe30, Deinit___dupe31, Update___dupe93, 0, 0);
		register int ready __asm__("$3") = 1;
		menuConceptArtState0Ready = ready;
	}
	if (!menuConceptArtState1Ready) {
		initScreenState(&menuConceptArtState1, Init___dupe30, Deinit___dupe31, Update___dupe93, 0, 0);
		register int ready __asm__("$3") = 1;
		menuConceptArtState1Ready = ready;
	}
	if (!menuConceptArtState2Ready) {
		initScreenState(&menuConceptArtState2, Init___dupe30, Deinit___dupe31, Update___dupe93, 0, 0);
		register int ready __asm__("$3") = 1;
		menuConceptArtState2Ready = ready;
	}
	if (!menuConceptArtState3Ready) {
		initScreenState(&menuConceptArtState3, Init___dupe30, Deinit___dupe31, Update___dupe93, 0, 0);
		register int ready __asm__("$3") = 1;
		menuConceptArtState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuConceptArtStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(MenuConceptArt_Init) void MenuConceptArt_Init()
{
	FastMemSet(conceptPlayers, 0, sizeof(conceptPlayers));
}

extern "C" GAME_SECTION(MenuConceptArt_Start) void MenuConceptArt_Start(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuConceptArtState(player));
	StartThread___dupe3(GetMenuConceptArtState(player));
	SetCurrentCanvas(previous);
	GuiMain_PlaySound(11);
}

extern "C" GAME_SECTION(MenuConceptArt_Stop) void MenuConceptArt_Stop(int player)
{
	conceptPlayers[player].iState = 1;
	GuiMain_PlaySound(12);
}

extern "C" GAME_SECTION(Init___dupe30) void Init___dupe30(GuiState &state)
{
	int player = GetCurrentCanvas();
	conceptPlayer_t *data = &conceptPlayers[player];
	MenuConceptArt_CreateWidgets();
	data->iCursor = 0;
	data->iState = 0;
	Create___dupe2(&data->list, data->items, 34, 0, 0, 0);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&MenuConceptArt_Screen, 6));
	GuiSupport_ShowFrames(player, 1);
	GuiSupport_HideCursor(player, 0);
	Clear(&data->list);
	data->iUpdate = 7;
}

extern "C" GAME_SECTION(Deinit___dupe31) void Deinit___dupe31(GuiState &state)
{
	int player = GetCurrentCanvas();
	conceptPlayer_t *data = &conceptPlayers[player];
	data->iUpdate = 0;
	MenuConceptArt_ClearWidgets();
	GuiSupport_ShowCursor(player, 0);
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(Update___dupe93) void Update___dupe93(GuiState &state)
{
	conceptPlayer_t *data = &conceptPlayers[GetCurrentCanvas()];
	switch (data->iState) {
	case 0:
		data->iState = 2;
		break;
	case 1:
		ExitState(state);
		break;
	case 2:
		MenuConceptArt_HandleInput();
		break;
	}
	if (data->iUpdate & 1)
		MenuConceptArt_SetupConceptArtList();
	if (data->iUpdate & 2)
		MenuConceptArt_UpdateArt();
}

extern "C" GAME_SECTION(MenuConceptArt_HandleInput) void MenuConceptArt_HandleInput()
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
		MenuConceptArt_ChangeArt(previous);
		break;
	case 13:
		MenuConceptArt_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuConceptArt_SystemCancel) void MenuConceptArt_SystemCancel()
{
	GuiMain_SetMainMenuSoundFlag();
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuConceptArt_CreateWidgets) void MenuConceptArt_CreateWidgets()
{
	Create___dupe3(&MenuConceptArt_Screen, 55, -1);
	SetCanvasLayer(15, MenuConceptArt_Screen);
	SetText(Element(&MenuConceptArt_Screen, 3), msg_string(0x31d4));
	sprintf(conceptText, conceptFormat, msg_string(0x3265), msg_string(0x2350));
	SetText(Element(&MenuConceptArt_Screen, 2), conceptText);
	SetTexture(Element(&MenuConceptArt_Screen, 4), 1);
}

extern "C" GAME_SECTION(MenuConceptArt_ClearWidgets) void MenuConceptArt_ClearWidgets()
{
	conceptPlayer_t *data = &conceptPlayers[GetCurrentCanvas()];
	ClearCanvasLayer(15);
	if (data->image) {
		PIB_DropImage(data->image);
		data->image = 0;
	}
}

extern "C" GAME_SECTION(MenuConceptArt_SetupConceptArtList) void MenuConceptArt_SetupConceptArtList()
{
	conceptPlayer_t *data = &conceptPlayers[GetCurrentCanvas()];
	Clear(&data->list);
	for (int i = 0; i < 34; ++i) {
		Insert(&data->list, &conceptIndices[i], -1);
		conceptIndices[i] = i;
	}
	data->iUpdate &= ~1;
}

static inline conceptItem_t *getFocusedItem(conceptList_t *list)
{
	if (list->focus < 0)
		return 0;
	return &list->items[list->focus];
}

extern "C" GAME_SECTION(MenuConceptArt_UpdateArt) void MenuConceptArt_UpdateArt()
{
	conceptPlayer_t *data = &conceptPlayers[GetCurrentCanvas()];
	conceptList_t *list = &data->list;
	if (list->count > 0) {
		if (data->image) {
			PIB_DropImage(data->image);
			data->image = 0;
		}
		// Retail assumes a nonempty list has a focused item.
		conceptItem_t *item = getFocusedItem(list);
		int *index = item->pData;
		data->image = PIB_GetImage(&conceptFiles[*index], -1);
		SetRectangleDataSource(Element(&MenuConceptArt_Screen, 4), *data->image);
	}
	data->iUpdate &= ~2;
}

extern "C" GAME_SECTION(MenuConceptArt_ChangeArt) void MenuConceptArt_ChangeArt(bool previous)
{
	conceptPlayer_t *data = &conceptPlayers[GetCurrentCanvas()];
	conceptList_t *list = &data->list;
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
JUNK_ASM(func_004D8B78,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
