#include "common.h"
#include "types.h"
#include "game_section.h"
#include "menucallbacks.h"

typedef struct characterFile {
	/* 0x00 */ int offset;
	/* 0x04 */ int length;
} characterFile_t;

typedef struct characterEntry {
	/* 0x00 */ char *description;
	/* 0x04 */ int imageIndex;
} characterEntry_t;

typedef struct characterItem {
	/* 0x00 */ u8 bEnabled;
	/* 0x04 */ int panel;
	/* 0x08 */ characterEntry_t *pData;
	/* 0x0c */ u8 bDirty;
	/* 0x0d */ u8 bCreated;
	/* 0x10 */ float fOffset;
	/* 0x14 */ float fHalfSize;
} characterItem_t;

typedef struct characterList {
	/* 0x00 */ u8 box[0x34];
	/* 0x34 */ characterItem_t *items;
	/* 0x38 */ u8 settings[0x18];
	/* 0x50 */ int count;
	/* 0x54 */ int focus;
	/* 0x58 */ int updates;
	/* 0x5c */ float idealOffset;
	/* 0x60 */ float offset;
	/* 0x64 */ int firstVisible;
	/* 0x68 */ int lastVisible;
} characterList_t;

typedef struct characterPlayer {
	/* 0x000 */ int iState;
	/* 0x004 */ int iCursor;
	/* 0x008 */ int iUpdate;
	/* 0x00c */ DataSource *image;
	/* 0x010 */ DataSource *footer;
	/* 0x014 */ DataSource *textBackground;
	/* 0x018 */ characterItem_t items[6];
	/* 0x0a8 */ characterList_t list;
} characterPlayer_t;

extern "C" {
	extern characterPlayer_t characterPlayers[4] __asm__("D_00321140");
	extern characterEntry_t MenuCharacters_CharactersList[6];
	extern characterFile_t backgroundFiles[] __asm__("D_001CDAB8");
	void MenuCharacters_SetupCharacters();
	extern characterFile_t characterFiles[] __asm__("D_001CE2F8");
	extern char characterText[48] __asm__("D_00321110");
	extern char characterFormat[] __asm__("D_21FC48");
	extern int MenuCharacters_Screen;
	void FastMemSet(void *dst, int value, int size);
	void ExitState(GuiState &state);
	void GuiSupport_ShowCursor(int player, int cursor);
	void GuiSupport_HideCursor(int player, int cursor);
	void GuiSupport_ShowFrames(int player, int count);
	void GuiSupport_SetFrameTarget___dupe2(int player, int frame, int target);
	void GuiMenu_StartNextScreen(int player);
	int GuiMain_GetMenuCommand(int exception);
	void Create___dupe2(characterList_t *list, characterItem_t *items, int count,
		void (*update)(characterList_t *, characterItem_t *, int), int source, int bounds);
	void Create___dupe3(int *panel, int screen, int canvas);
	void Clear(characterList_t *list);
	void Insert(characterList_t *list, void *data, int index);
	void FocusPrev(characterList_t *list);
	void FocusNext(characterList_t *list);
	u32 Element(int *panel, int index);
	void PIB_DropImage(DataSource *image);
	DataSource *PIB_GetImage(characterFile_t *file, int sector);
	char *msg_string(int id);
	int sprintf(char *dst, const char *fmt, ...);
	void MenuCharacters_CreateWidgets();
	void MenuCharacters_ClearWidgets();
	void MenuCharacters_ChangeCharacter(bool previous);
	void MenuCharacters_UpdateCharacterList();
	void MenuCharacters_UpdateCharacter();
	void MenuCharacters_HandleInput();
	void MenuCharacters_SystemCancel();
	void Init___dupe31(GuiState &);
	void Deinit___dupe32(GuiState &);
	void Update___dupe94(GuiState &);
	extern GuiState menuCharactersState0 __asm__("D_003210B0");
	int menuCharactersState0Ready __asm__("D_221B34") GAME_GP_DATA = 0;
	extern GuiState menuCharactersState1 __asm__("D_003210C8");
	int menuCharactersState1Ready __asm__("D_221B38") GAME_GP_DATA = 0;
	extern GuiState menuCharactersState2 __asm__("D_003210E0");
	int menuCharactersState2Ready __asm__("D_221B3C") GAME_GP_DATA = 0;
	extern GuiState menuCharactersState3 __asm__("D_003210F8");
	int menuCharactersState3Ready __asm__("D_221B40") GAME_GP_DATA = 0;
	extern GuiState *menuCharactersStateTable[4] __asm__("D_21FC38");
}

extern "C" GAME_SECTION(GetMenuCharactersState) GuiState &GetMenuCharactersState(int index)
{
	if (!menuCharactersState0Ready) {
		initScreenState(&menuCharactersState0, Init___dupe31, Deinit___dupe32, Update___dupe94, 0, 0);
		register int ready __asm__("$3") = 1;
		menuCharactersState0Ready = ready;
	}
	if (!menuCharactersState1Ready) {
		initScreenState(&menuCharactersState1, Init___dupe31, Deinit___dupe32, Update___dupe94, 0, 0);
		register int ready __asm__("$3") = 1;
		menuCharactersState1Ready = ready;
	}
	if (!menuCharactersState2Ready) {
		initScreenState(&menuCharactersState2, Init___dupe31, Deinit___dupe32, Update___dupe94, 0, 0);
		register int ready __asm__("$3") = 1;
		menuCharactersState2Ready = ready;
	}
	if (!menuCharactersState3Ready) {
		initScreenState(&menuCharactersState3, Init___dupe31, Deinit___dupe32, Update___dupe94, 0, 0);
		register int ready __asm__("$3") = 1;
		menuCharactersState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuCharactersStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(MenuCharacters_Init) void MenuCharacters_Init()
{
	FastMemSet(characterPlayers, 0, sizeof(characterPlayers));
}

extern "C" GAME_SECTION(MenuCharacters_Start) void MenuCharacters_Start(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuCharactersState(player));
	StartThread___dupe3(GetMenuCharactersState(player));
	SetCurrentCanvas(previous);
	GuiMain_PlaySound(11);
}

extern "C" GAME_SECTION(MenuCharacters_Stop) void MenuCharacters_Stop(int player)
{
	characterPlayers[player].iState = 1;
	GuiMain_PlaySound(12);
}

extern "C" GAME_SECTION(Init___dupe31) void Init___dupe31(GuiState &state)
{
	int player = GetCurrentCanvas();
	characterPlayer_t *data = &characterPlayers[player];
	MenuCharacters_CreateWidgets();
	data->iCursor = 0;
	data->iState = 0;
	Create___dupe2(&data->list, data->items, 6, 0, 0, 0);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&MenuCharacters_Screen, 5));
	GuiSupport_ShowFrames(player, 1);
	GuiSupport_HideCursor(player, 0);
	Clear(&data->list);
	data->iUpdate = 7;
}

extern "C" GAME_SECTION(Deinit___dupe32) void Deinit___dupe32(GuiState &state)
{
	int player = GetCurrentCanvas();
	characterPlayer_t *data = &characterPlayers[player];
	data->iUpdate = 0;
	MenuCharacters_ClearWidgets();
	GuiSupport_ShowCursor(player, 0);
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(Update___dupe94) void Update___dupe94(GuiState &state)
{
	characterPlayer_t *data = &characterPlayers[GetCurrentCanvas()];
	switch (data->iState) {
	case 0:
		data->iState = 2;
		break;
	case 1:
		ExitState(state);
		break;
	case 2:
		MenuCharacters_HandleInput();
		break;
	}
	if (data->iUpdate & 1)
		MenuCharacters_UpdateCharacterList();
	if (data->iUpdate & 2)
		MenuCharacters_UpdateCharacter();
}

extern "C" GAME_SECTION(MenuCharacters_HandleInput) void MenuCharacters_HandleInput()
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
		MenuCharacters_ChangeCharacter(previous);
		break;
	case 13:
		MenuCharacters_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuCharacters_SystemCancel) void MenuCharacters_SystemCancel()
{
	GuiMain_SetMainMenuSoundFlag();
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuCharacters_CreateWidgets) void MenuCharacters_CreateWidgets()
{
	characterPlayer_t *data = &characterPlayers[GetCurrentCanvas()];
	Create___dupe3(&MenuCharacters_Screen, 52, -1);
	SetCanvasLayer(15, MenuCharacters_Screen);
	sprintf(characterText, characterFormat, msg_string(0x3265), msg_string(0x2350));
	SetText(Element(&MenuCharacters_Screen, 8), characterText);
	SetText(Element(&MenuCharacters_Screen, 7), msg_string(0x3264));
	data->footer = PIB_GetImage(&backgroundFiles[0], -1);
	SetTexture(Element(&MenuCharacters_Screen, 1), 1);
	SetRectangleDataSource(Element(&MenuCharacters_Screen, 1), *data->footer);
	data->textBackground = PIB_GetImage(&backgroundFiles[222], -1);
	SetTexture(Element(&MenuCharacters_Screen, 0), 1);
	SetRectangleDataSource(Element(&MenuCharacters_Screen, 0), *data->textBackground);
	SetTexture(Element(&MenuCharacters_Screen, 2), 1);
	SetTextAreaAutoScrollControl(Element(&MenuCharacters_Screen, 6), true, true, true,
		false, false, false, false, 0);
	SetDropShadow(Element(&MenuCharacters_Screen, 6), true);
	SetTextAreaScrollSpeeds(Element(&MenuCharacters_Screen, 6), 0.00031f, 360, 10);
}

extern "C" GAME_SECTION(MenuCharacters_ClearWidgets) void MenuCharacters_ClearWidgets()
{
	characterPlayer_t *data = &characterPlayers[GetCurrentCanvas()];
	if (data->image) {
		PIB_DropImage(data->image);
		data->image = 0;
	}
	if (data->footer) {
		PIB_DropImage(data->footer);
		data->footer = 0;
	}
	if (data->textBackground) {
		PIB_DropImage(data->textBackground);
		data->textBackground = 0;
	}
	ClearCanvasLayer(15);
}

extern "C" GAME_SECTION(MenuCharacters_ChangeCharacter) void MenuCharacters_ChangeCharacter(bool previous)
{
	characterPlayer_t *data = &characterPlayers[GetCurrentCanvas()];
	characterList_t *list = &data->list;
	if (list->count > 1) {
		if (previous)
			FocusPrev(list);
		else
			FocusNext(list);
		GuiMain_PlaySound(0);
		data->iUpdate |= 2;
	}
}

extern "C" GAME_SECTION(MenuCharacters_UpdateCharacterList) void MenuCharacters_UpdateCharacterList()
{
	characterPlayer_t *data = &characterPlayers[GetCurrentCanvas()];
	MenuCharacters_SetupCharacters();
	Clear(&data->list);
	for (int i = 0; i < 6; ++i)
		Insert(&data->list, &MenuCharacters_CharactersList[i], -1);
	data->iUpdate |= 2;
	data->iUpdate &= ~1;
}

static inline characterItem_t *getFocusedItem(characterList_t *list)
{
	if (list->focus < 0)
		return 0;
	return &list->items[list->focus];
}

extern "C" GAME_SECTION(MenuCharacters_UpdateCharacter) void MenuCharacters_UpdateCharacter()
{
	characterPlayer_t *data = &characterPlayers[GetCurrentCanvas()];
	characterList_t *list = &data->list;
	if (list->count > 0) {
		// Retail assumes a nonempty list has a focused item.
		characterEntry_t *entry = getFocusedItem(list)->pData;
		if (data->image) {
			PIB_DropImage(data->image);
			data->image = 0;
		}
		data->image = PIB_GetImage(&characterFiles[entry->imageIndex], -1);
		SetRectangleDataSource(Element(&MenuCharacters_Screen, 2), *data->image);
		SetText(Element(&MenuCharacters_Screen, 6), entry->description);
	}
	data->iUpdate &= ~2;
}

extern "C" GAME_SECTION(MenuCharacters_SetupCharacters) void MenuCharacters_SetupCharacters()
{
	for (int i = 5; i >= 0; --i)
		MenuCharacters_CharactersList[i].imageIndex = i;
	MenuCharacters_CharactersList[0].description = msg_string(0x322a);
	MenuCharacters_CharactersList[0].imageIndex = 0;
	MenuCharacters_CharactersList[1].description = msg_string(0x322b);
	MenuCharacters_CharactersList[1].imageIndex = 1;
	MenuCharacters_CharactersList[2].description = msg_string(0x322c);
	MenuCharacters_CharactersList[2].imageIndex = 2;
	MenuCharacters_CharactersList[3].description = msg_string(0x322d);
	MenuCharacters_CharactersList[3].imageIndex = 3;
	MenuCharacters_CharactersList[4].description = msg_string(0x322e);
	MenuCharacters_CharactersList[4].imageIndex = 4;
	MenuCharacters_CharactersList[5].description = msg_string(0x322f);
	MenuCharacters_CharactersList[5].imageIndex = 5;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D95C0,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
