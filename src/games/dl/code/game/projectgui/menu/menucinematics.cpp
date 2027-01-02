#include "common.h"
#include "types.h"
#include "game_section.h"
#include "menucallbacks.h"

typedef struct cinematicFile {
	/* 0x00 */ int offset;
	/* 0x04 */ int length;
} cinematicFile_t;

typedef struct cinematicEntry {
	/* 0x00 */ u8 locked;
	/* 0x04 */ int imageIndex;
	/* 0x08 */ int index;
} cinematicEntry_t;

typedef struct cinematicItem {
	/* 0x00 */ u8 bEnabled;
	/* 0x04 */ int panel;
	/* 0x08 */ cinematicEntry_t *pData;
	/* 0x0c */ u8 bDirty;
	/* 0x0d */ u8 bCreated;
	/* 0x10 */ float fOffset;
	/* 0x14 */ float fHalfSize;
} cinematicItem_t;

typedef struct cinematicList {
	/* 0x00 */ u8 box[0x2c];
	/* 0x2c */ u32 frame;
	/* 0x30 */ u8 reserved[4];
	/* 0x34 */ cinematicItem_t *items;
	/* 0x38 */ u8 settings[0x18];
	/* 0x50 */ int count;
	/* 0x54 */ int focus;
	/* 0x58 */ int updates;
	/* 0x5c */ float idealOffset;
	/* 0x60 */ float offset;
	/* 0x64 */ int firstVisible;
	/* 0x68 */ int lastVisible;
} cinematicList_t;

typedef struct cinematicPlayer {
	/* 0x000 */ int iState;
	/* 0x004 */ int iCursor;
	/* 0x008 */ int iUpdate;
	/* 0x00c */ DataSource *image;
	/* 0x010 */ DataSource *background;
	/* 0x014 */ DataSource *footer;
	/* 0x018 */ cinematicItem_t items[21];
	/* 0x210 */ cinematicList_t list;
	/* 0x27c */ int pendingMovie;
} cinematicPlayer_t;

extern "C" {
	extern cinematicPlayer_t cinematicPlayers[4] __asm__("D_0030ECC0");
	extern cinematicEntry_t cinematicEntries[21] __asm__("D_0030F6C0");
	extern cinematicFile_t backgroundFiles[] __asm__("D_001CDAB8");
	struct movieQueue;
	struct moby;
	extern movieQueue gMovieQueue;
	extern u32 MoviesPlayedRecord[];
	bool QueueMovie(movieQueue *, int movie);
	bool PlayNextQueuedMovie(movieQueue *);
	bool IsGameInChallengeMode();
	void SetTarget___dupe2(cinematicList_t *, u32 target, bool jump);
	void SetShown(cinematicList_t *, bool);
	void SetFocus(cinematicList_t *, int);
	bool Update___dupe61(cinematicList_t *);
	void GetFocusRect(cinematicList_t *, float &, float &, float &, float &);
	void GuiSupport_SetCursorTarget(int, int, float, float, float, float, bool);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	void GuiSupport_DetachCursor(int, int, int, bool);
	int GuiMain_GetBaseFrame(int);
	void SetFrame(int *, float, int);
	short sound_CorePlay(u32, u32, moby *);
	int sound_Update();
	void MenuCinematics_HandleSelection();
	void MenuCinematics_UpdateCinematicCB(cinematicList_t *, cinematicItem_t *, int);
	void MenuCinematics_UpdateCursors();
	u32 MenuCinematics_GetStatusColor(cinematicEntry_t *);
	u8 MenuCinematics_ValidItem(cinematicEntry_t *);
	int MenuCinematics_GetTitleID(int);
	int MenuCinematics_GetMovieID(int);
	extern cinematicFile_t cinematicFiles[] __asm__("D_001CDD48");
	extern char cinematicText[48] __asm__("D_0030EC90");
	extern char cinematicFormat[] __asm__("D_21FAA8");
	extern int MenuCinematics_Screen;
	void FastMemSet(void *dst, int value, int size);
	void ExitState(GuiState &state);
	void GuiSupport_ShowFrames(int player, int count);
	void GuiSupport_SetFrameTarget___dupe2(int player, int frame, int target);
	void GuiMenu_StartNextScreen(int player);
	int GuiMain_GetMenuCommand(int exception);
	void Create___dupe2(cinematicList_t *list, cinematicItem_t *items, int count,
		void (*update)(cinematicList_t *, cinematicItem_t *, int), int source, int bounds);
	void Create___dupe3(int *panel, int screen, int canvas);
	void Clear(cinematicList_t *list);
	void Insert(cinematicList_t *list, void *data, int index);
	void FocusPrev(cinematicList_t *list);
	void FocusNext(cinematicList_t *list);
	u32 Element(int *panel, int index);
	void PIB_DropImage(DataSource *image);
	DataSource *PIB_GetImage(cinematicFile_t *file, int sector);
	char *msg_string(int id);
	int sprintf(char *dst, const char *fmt, ...);
	void MenuCinematics_CreateWidgets();
	void MenuCinematics_ClearWidgets();
	void MenuCinematics_ChangeCinematic(bool previous);
	void MenuCinematics_UpdateCinematicsList();
	void MenuCinematics_UpdateCurrentCinematic();
	void MenuCinematics_HandleInput();
	void MenuCinematics_SystemCancel();
	void Init___dupe21(GuiState &);
	void Deinit___dupe22(GuiState &);
	void Update___dupe84(GuiState &);
	extern GuiState menuCinematicsState0 __asm__("D_0030EC30");
	int menuCinematicsState0Ready __asm__("D_22192C") GAME_GP_DATA = 0;
	extern GuiState menuCinematicsState1 __asm__("D_0030EC48");
	int menuCinematicsState1Ready __asm__("D_221930") GAME_GP_DATA = 0;
	extern GuiState menuCinematicsState2 __asm__("D_0030EC60");
	int menuCinematicsState2Ready __asm__("D_221934") GAME_GP_DATA = 0;
	extern GuiState menuCinematicsState3 __asm__("D_0030EC78");
	int menuCinematicsState3Ready __asm__("D_221938") GAME_GP_DATA = 0;
	extern GuiState *menuCinematicsStateTable[4] __asm__("D_21FA98");
}

extern "C" GAME_SECTION(GetMenuCinematicsState) GuiState &GetMenuCinematicsState(int index)
{
	if (!menuCinematicsState0Ready) {
		initScreenState(&menuCinematicsState0, Init___dupe21, Deinit___dupe22, Update___dupe84, 0, 0);
		register int ready __asm__("$3") = 1;
		menuCinematicsState0Ready = ready;
	}
	if (!menuCinematicsState1Ready) {
		initScreenState(&menuCinematicsState1, Init___dupe21, Deinit___dupe22, Update___dupe84, 0, 0);
		register int ready __asm__("$3") = 1;
		menuCinematicsState1Ready = ready;
	}
	if (!menuCinematicsState2Ready) {
		initScreenState(&menuCinematicsState2, Init___dupe21, Deinit___dupe22, Update___dupe84, 0, 0);
		register int ready __asm__("$3") = 1;
		menuCinematicsState2Ready = ready;
	}
	if (!menuCinematicsState3Ready) {
		initScreenState(&menuCinematicsState3, Init___dupe21, Deinit___dupe22, Update___dupe84, 0, 0);
		register int ready __asm__("$3") = 1;
		menuCinematicsState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuCinematicsStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(MenuCinematics_Init) void MenuCinematics_Init()
{
	FastMemSet(cinematicPlayers, 0, sizeof(cinematicPlayers));
}

extern "C" GAME_SECTION(MenuCinematics_Start) void MenuCinematics_Start(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuCinematicsState(player));
	StartThread___dupe3(GetMenuCinematicsState(player));
	SetCurrentCanvas(previous);
	GuiMain_PlaySound(11);
	cinematicPlayers[player].pendingMovie = -1;
}

extern "C" GAME_SECTION(MenuCinematics_Stop) void MenuCinematics_Stop(int player)
{
	cinematicPlayers[player].iState = 2;
	GuiMain_PlaySound(12);
}

static inline int getCount(cinematicList_t *list)
{
	return list->count;
}

static inline void addFrame(int *screen, int frame)
{
	AddFrameToContainer(*screen, frame);
}

static inline int getFrame(cinematicList_t *list)
{
	return list->frame;
}

static inline int getContainer(int *panel)
{
	return *panel;
}

extern "C" GAME_SECTION(Init___dupe21) void Init___dupe21(GuiState &state)
{
	int player = GetCurrentCanvas();
	cinematicPlayer_t *data = &cinematicPlayers[player];
	MenuCinematics_CreateWidgets();
	data->iState = 1;
	data->iCursor = 0;
	Create___dupe2(&data->list, data->items, 21, MenuCinematics_UpdateCinematicCB, 30, 1);
	addFrame(&MenuCinematics_Screen, getFrame(&data->list));
	SetTarget___dupe2(&data->list, Element(&MenuCinematics_Screen, 9), true);
	SetShown(&data->list, true);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&MenuCinematics_Screen, 10));
	GuiSupport_ShowFrames(player, 1);
	GuiSupport_AttachCursor(player, 0, getContainer(&MenuCinematics_Screen), Element(&MenuCinematics_Screen, 10), false);
	Clear(&data->list);
	for (int i = 0; i < 21; ++i) {
		bool unlocked = false;
		u32 movie = MenuCinematics_GetMovieID(i);
		if ((MoviesPlayedRecord[movie >> 5] & (1 << (movie & 31))) || IsGameInChallengeMode())
			unlocked = true;
		if (unlocked) {
			Insert(&data->list, &cinematicEntries[i], -1);
			cinematicEntries[i].index = i;
			cinematicEntries[i].imageIndex = i;
			cinematicEntries[i].locked = false;
		}
	}
	if (getCount(&data->list) > 0)
		SetFocus(&data->list, 0);
	SetTexture(Element(&MenuCinematics_Screen, 3), 1);
	data->background = PIB_GetImage(&backgroundFiles[6], -1);
	SetTexture(Element(&MenuCinematics_Screen, 7), 1);
	SetRectangleDataSource(Element(&MenuCinematics_Screen, 7), *data->background);
	data->footer = PIB_GetImage(&backgroundFiles[0], -1);
	SetTexture(Element(&MenuCinematics_Screen, 1), 1);
	SetRectangleDataSource(Element(&MenuCinematics_Screen, 1), *data->footer);
	data->iUpdate = 7;
}

extern "C" GAME_SECTION(Deinit___dupe22) void Deinit___dupe22(GuiState &state)
{
	int player = GetCurrentCanvas();
	cinematicPlayer_t *data = &cinematicPlayers[player];
	data->iUpdate = 0;
	GuiSupport_DetachCursor(player, 0, MenuCinematics_Screen, false);
	MenuCinematics_ClearWidgets();
	if (data->image) {
		PIB_DropImage(data->image);
		data->image = 0;
	}
	if (data->background) {
		PIB_DropImage(data->background);
		data->background = 0;
	}
	if (data->footer) {
		PIB_DropImage(data->footer);
		data->footer = 0;
	}
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(Update___dupe84) void Update___dupe84(GuiState &state)
{
	int player = GetCurrentCanvas();
	cinematicPlayer_t *data = &cinematicPlayers[player];
	if (cinematicPlayers[player].pendingMovie != -1) {
		if (cinematicPlayers[player].pendingMovie >= 0)
			MoviesPlayedRecord[(u32)cinematicPlayers[player].pendingMovie >> 5] &= ~(1 << (cinematicPlayers[player].pendingMovie & 31));
		cinematicPlayers[player].pendingMovie = -1;
	}
	switch (data->iState) {
	case 1:
		data->iState = 0;
		break;
	case 2:
		ExitState(state);
		break;
	case 0:
		MenuCinematics_HandleInput();
		break;
	}
	if (data->iUpdate & 1)
		MenuCinematics_UpdateCinematicsList();
	if (data->iUpdate & 2)
		MenuCinematics_UpdateCurrentCinematic();
	Update___dupe61(&data->list);
	if (data->iUpdate & 4)
		MenuCinematics_UpdateCursors();
}

extern "C" GAME_SECTION(MenuCinematics_UpdateCinematicCB) void MenuCinematics_UpdateCinematicCB(cinematicList_t *list, cinematicItem_t *item, int index)
{
	cinematicEntry_t *entry = item->pData;
	SetText(Element(&item->panel, 2), msg_string(MenuCinematics_GetTitleID(entry->index)));
	if (index == list->focus)
		SetColor(Element(&item->panel, 2), 0x80d0d0d0);
	else
		SetColor(Element(&item->panel, 2), MenuCinematics_GetStatusColor(entry));
}

extern "C" GAME_SECTION(MenuCinematics_UpdateCinematicsList) void MenuCinematics_UpdateCinematicsList()
{
	cinematicPlayer_t *data = &cinematicPlayers[GetCurrentCanvas()];
	data->iUpdate &= ~1;
}

static inline cinematicItem_t *getFocusedItem(cinematicList_t *list)
{
	if (list->focus < 0)
		return 0;
	return &list->items[list->focus];
}

extern "C" GAME_SECTION(MenuCinematics_UpdateCurrentCinematic) void MenuCinematics_UpdateCurrentCinematic()
{
	cinematicPlayer_t *data = &cinematicPlayers[GetCurrentCanvas()];
	cinematicList_t *list = &data->list;
	if (list->count > 0) {
		cinematicEntry_t *entry = getFocusedItem(list)->pData;
		cinematicFile_t *file = &cinematicFiles[entry->imageIndex];
		if (data->image) {
			PIB_DropImage(data->image);
			data->image = 0;
		}
		data->image = PIB_GetImage(file, -1);
		SetRectangleDataSource(Element(&MenuCinematics_Screen, 3), *data->image);
	}
	data->iUpdate &= ~2;
}

extern "C" GAME_SECTION(MenuCinematics_UpdateCursors) void MenuCinematics_UpdateCursors()
{
	int player = GetCurrentCanvas();
	cinematicPlayer_t *data = &cinematicPlayers[player];
	float x, y, w, h;
	GetFocusRect(&data->list, x, y, w, h);
	GuiSupport_SetCursorTarget(player, 0, x, y, w, h, false);
	data->iUpdate &= ~4;
}

extern "C" GAME_SECTION(MenuCinematics_GetStatusColor) u32 MenuCinematics_GetStatusColor(cinematicEntry_t *item)
{
	return !item->locked ? 0x80808080 : 0x80404040;
}

extern "C" GAME_SECTION(MenuCinematics_ValidItem) u8 MenuCinematics_ValidItem(cinematicEntry_t *item)
{
	// The menu stores its lock flag as a single byte.
	return item->locked ^ 1;
}

extern "C" GAME_SECTION(MenuCinematics_ChangeCinematic) void MenuCinematics_ChangeCinematic(bool previous)
{
	cinematicPlayer_t *data = &cinematicPlayers[GetCurrentCanvas()];
	cinematicList_t *list = &data->list;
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

extern "C" GAME_SECTION(MenuCinematics_HandleInput) void MenuCinematics_HandleInput()
{
	int player = GetCurrentCanvas();
	bool previous = false;
	switch (GuiMain_GetMenuCommand(6)) {
	case 1:
		MenuCinematics_HandleSelection();
		break;
	case 2:
		GuiMenu_PopScreen(player);
		break;
	case 5:
		previous = true;
		// Fall through.
	case 6:
		MenuCinematics_ChangeCinematic(previous);
		break;
	case 13:
		MenuCinematics_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuCinematics_HandleSelection) void MenuCinematics_HandleSelection()
{
	int player = GetCurrentCanvas();
	cinematicPlayer_t *data = &cinematicPlayers[player];
	cinematicList_t *list = &data->list;
	if (list->count > 0) {
		cinematicEntry_t *entry = getFocusedItem(list)->pData;
		if (MenuCinematics_ValidItem(entry)) {
			u32 movie = MenuCinematics_GetMovieID(entry->index);
			if (!(MoviesPlayedRecord[movie >> 5] & (1 << (movie & 31))))
				cinematicPlayers[player].pendingMovie = movie;
			QueueMovie(&gMovieQueue, movie);
			PlayNextQueuedMovie(&gMovieQueue);
		}
	}
}

extern "C" GAME_SECTION(MenuCinematics_SystemCancel) void MenuCinematics_SystemCancel()
{
	GuiMain_SetMainMenuSoundFlag();
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuCinematics_CreateWidgets) void MenuCinematics_CreateWidgets()
{
	int player = GetCurrentCanvas();
	Create___dupe3(&MenuCinematics_Screen, 29, -1);
	SetCanvasLayer(15, MenuCinematics_Screen);
	SetFrame(&MenuCinematics_Screen, GuiMain_GetBaseFrame(player), -1);
	sprintf(cinematicText, cinematicFormat, msg_string(0x234f), msg_string(0x2350));
	SetText(Element(&MenuCinematics_Screen, 11), cinematicText);
	SetText(Element(&MenuCinematics_Screen, 12), msg_string(0x235f));
}

extern "C" GAME_SECTION(MenuCinematics_ClearWidgets) void MenuCinematics_ClearWidgets()
{
	ClearCanvasLayer(15);
}

extern "C" GAME_SECTION(MenuCinematics_GetTitleID) int MenuCinematics_GetTitleID(int index)
{
	extern const int titleIds[] __asm__("D_3D27D8");
	return titleIds[index];
}

extern "C" GAME_SECTION(MenuCinematics_GetMovieID) int MenuCinematics_GetMovieID(int index)
{
	extern const int movieIds[] __asm__("D_3D2830");
	return movieIds[index];
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004CE440,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
