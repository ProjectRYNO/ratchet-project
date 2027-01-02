#include "common.h"
#include "game_section.h"
#include "menucallbacks.h"
#include "types.h"
#include "../../wad.h"

// The slot lookup uses all 20 adjacent entries including the four empty images.
typedef struct loadWad {
	/* 0x0000 */ u8 reserved[0xba58];
	/* 0xba58 */ fileblock guiPlates[23];
	/* 0xbb10 */ u8 pad[0x400];
	/* 0xbf10 */ fileblock saves[20];
} loadWad_t;

typedef struct loadHero {
	/* 0x00 */ int bolts;
	/* 0x04 */ u8 reserved[0x22];
	/* 0x26 */ u8 completes;
} loadHero_t;

typedef struct loadTime {
	/* 0x00 */ u8 bytes[8];
} loadTime_t;

typedef struct loadLevel {
	/* 0x00 */ int id;
	/* 0x04 */ int name;
} loadLevel_t;

typedef struct loadPlayer {
	/* 0x00 */ int state;
	/* 0x04 */ int slot;
	/* 0x08 */ int update;
	/* 0x0c */ u8 removed;
	/* 0x10 */ DataSource *image;
	/* 0x14 */ DataSource *background;
} loadPlayer_t;

typedef struct loadSlot {
	/* 0x00 */ int level;
	/* 0x04 */ int bolts;
	/* 0x08 */ int rank;
	/* 0x0c */ int elapsed;
	/* 0x10 */ loadTime_t time;
	/* 0x18 */ int difficulty;
	/* 0x1c */ int reserved;
} loadSlot_t;

typedef struct loadSave {
	/* 0x000 */ u8 reserved[0x34];
	/* 0x034 */ loadSlot_t slots[4];
	/* 0x0b4 */ u8 data[0x130];
	/* 0x1e4 */ int saved;
} loadSave_t;

typedef struct loadSlotUI {
	/* 0x00 */ int fields[5];
	/* 0x14 */ int cursor;
	/* 0x18 */ int icon;
	/* 0x1c */ int panel;
} loadSlotUI_t;

typedef struct loadImage {
	/* 0x000 */ char text[4][64];
	/* 0x100 */ DataSource *image;
} loadImage_t;

typedef struct loadBoot {
	/* 0x00 */ u8 reserved[0xbd];
	/* 0xbd */ u8 language;
} loadBoot_t;

typedef void (*loadCommand_t)(void *);

extern "C" {
	extern loadWad_t g_wad __asm__("D_001C2040");
	extern const char D_21FA48[];
	extern const char D_21FA50[];
	extern const char D_21FA60[];
	extern const char D_21FA70[];
	int ConvertLevelIndex(int);
	loadLevel_t *GetLevelDef(int);
	DataSource *PIB_GetImage(fileblock *, int);
	extern loadPlayer_t MenuLoad_PlayerData;
	extern int MenuLoad_Screen;
	int MenuLoad_MenuType GAME_GP_DATA = 0;
	int MenuLoad_DefaultDifficulty GAME_GP_DATA = 0;
	int savedLanguage __asm__("D_21FA30") GAME_GP_DATA = 0;
	extern loadSave_t D_171948;
	extern u8 D_171DF5[];
	extern int D_0023AB10[];
	extern loadBoot_t bootSettings;
	extern loadHero_t HeroSave;
	extern int TN_savedDifficultyLevel[1];
	extern int ElapsedTime[1];
	extern loadTime_t LastSaveTime;
	extern int Level;
	extern int savedLevel[1] __asm__("Level");
	extern int TN_difficultyLevel;
	extern int g_newlevel;
	extern int g_newlevelnum;
	extern u8 InFrontEnd;
	extern int g_gameType;
	extern int g_gameRules;
	extern int InTheEndOfGameSequence;
	extern loadSlotUI_t D_3D2618[];
	extern loadImage_t loadImages[4] __asm__("D_0030E5C8");
	extern char loadTitle[] __asm__("D_0030E598");
	extern char D_21FA78[];
	void FastMemSet(void *, int, int);
	void GuiMenu_StartNextScreen(int);
	void GuiSupport_DetachCursor(int, int, int, bool);
	void GuiSupport_SetCursorTarget___dupe2(int, int, int, bool);
	void GuiSupport_HideCursor(int, int);
	void GuiSupport_ShowCursor(int, int);
	void GuiSupport_ActivateCursor(int, int, bool);
	void GuiSupport_AbortDialog(int);
	bool GuiSupport_IsDialogShown(int);
	void FUN_0049e790(int, char *, loadCommand_t, int, int, bool, float, bool);
	int GuiMain_GetMenuCommand(int);
	bool GuiMain_CursorNext(int &, int, bool (*)(int));
	bool GuiMain_CursorPrev(int &, int, bool (*)(int));
	int GuiMain_GetBaseFrame(int);
	u32 GuiMain_GetTeamColor(int, int);
	void Create___dupe3(int *, int, int);
	void SetFrame(int *, float, int);
	u32 Element(int *, int);
	bool SetTexture2(u32, int);
	void PIB_DropImage(DataSource *);
	void RebuildMobyJointCache();
	bool DialogDifficulty_IsShown(int);
	void DialogDifficulty_Hide(int);
	int BootCampaign_GetMode();
	void SetLanguage(int);
	int MCSTATE_GetState();
	void MCSTATE_SetResponse(int);
	void MCSTATE_SaveGame(int, int);
	void MCSTATE_LoadGame(int);
	short sound_CorePlay(u32, u32, struct MobyInstance *);
	void sound_Update();
	char *msg_string(int);
	int sprintf(char *, const char *, ...);
	void MenuLoad_ChangeState(int state, bool keepDialog = false);
	void MenuLoad_CreateWidgets();
	void GuiSupport_SetFrameTarget___dupe2(int, int, int);
	void GuiSupport_ShowFrames(int, bool);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	void DialogDifficulty_Init();
	void MenuLoad_ClearWidgets();
	void MenuLoad_GiveAbortResponse();
	void MenuLoad_PopScreen();
	bool MenuLoad_IsCoop();
	bool MenuLoad_HasData(int);
	bool MenuLoad_IsValid(int);
	void MenuLoad_Deselect(int);
	void MenuLoad_Select(int);
	void MenuLoad_UpdateSlotDisplay(int);
	void MenuLoad_HandleInput();
	void MenuLoad_StartGame();
	bool MenuLoad_HasAnyData();
	void FUN_004ca948();
	void ExitState(GuiState &);
	bool MenuLoad_IsDialogShown();
	void MenuLoad_AbortDialog();
	void MenuLoad_ShowDialog(char *, loadCommand_t, int, int);
	void DialogDifficulty_Show(int, loadCommand_t, int);
	char *msg_string_mtap(int);
	int MCSTATE_SetCommand(int, int, int (*)(), int (*)());
	void memcard_MakeWholeSave(int);
	void memcard_RestoreGame(int);
	int func_004CB348();
	int FUN_004cb378();
	int MenuLoad_MCB_DoSave();
	int MenuLoad_MCB_SaveDone();
	void MenuLoad_DCB_NoSave(void *);
	void MenuLoad_DCB_ExitScreen(void *);
	void MenuLoad_DCB_Difficulty(void *);
	void MenuLoad_DCB_DifficultyNoSave(void *);
	void MenuLoad_DCB_Format(void *);
	void MenuLoad_DCB_CreateSave(void *);
	void MenuLoad_DCB_StartSave(void *);
	void MenuLoad_DCB_StartLoad(void *);
}

extern "C" {
	void FUN_004c97b8(GuiState &);
	void Deinit___dupe20(GuiState &);
	void Update___dupe82(GuiState &);
	extern GuiState menuLoadState0 __asm__("D_0030E538");
	int menuLoadState0Ready __asm__("D_2218E4") GAME_GP_DATA = 0;
	extern GuiState menuLoadState1 __asm__("D_0030E550");
	int menuLoadState1Ready __asm__("D_2218E8") GAME_GP_DATA = 0;
	extern GuiState menuLoadState2 __asm__("D_0030E568");
	int menuLoadState2Ready __asm__("D_2218EC") GAME_GP_DATA = 0;
	extern GuiState menuLoadState3 __asm__("D_0030E580");
	int menuLoadState3Ready __asm__("D_2218F0") GAME_GP_DATA = 0;
	extern GuiState *menuLoadStateTable[4] __asm__("D_21FA38");
}

extern "C" GAME_SECTION(GetMenuLoadState) GuiState &GetMenuLoadState(int index)
{
	if (!menuLoadState0Ready) {
		initScreenState(&menuLoadState0, FUN_004c97b8, Deinit___dupe20, Update___dupe82, 0, 0);
		register int ready __asm__("$3") = 1;
		menuLoadState0Ready = ready;
	}
	if (!menuLoadState1Ready) {
		initScreenState(&menuLoadState1, FUN_004c97b8, Deinit___dupe20, Update___dupe82, 0, 0);
		register int ready __asm__("$3") = 1;
		menuLoadState1Ready = ready;
	}
	if (!menuLoadState2Ready) {
		initScreenState(&menuLoadState2, FUN_004c97b8, Deinit___dupe20, Update___dupe82, 0, 0);
		register int ready __asm__("$3") = 1;
		menuLoadState2Ready = ready;
	}
	if (!menuLoadState3Ready) {
		initScreenState(&menuLoadState3, FUN_004c97b8, Deinit___dupe20, Update___dupe82, 0, 0);
		register int ready __asm__("$3") = 1;
		menuLoadState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuLoadStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(MenuLoad_InitLoad) void MenuLoad_InitLoad()
{
	FastMemSet(&MenuLoad_PlayerData, 0, sizeof(MenuLoad_PlayerData));
}

extern "C" GAME_SECTION(MenuLoad_StartLoad) void MenuLoad_StartLoad(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuLoadState(player));
	StartThread___dupe3(GetMenuLoadState(player));
	SetCurrentCanvas(previous);
	MenuLoad_MenuType = 0;
}

extern "C" GAME_SECTION(MenuLoad_StopLoad) void MenuLoad_StopLoad(int player)
{
	MenuLoad_PlayerData.state = 27;
	GuiMain_PlaySound(12);
}

extern "C" GAME_SECTION(MenuLoad_InitSave) void MenuLoad_InitSave()
{
	FastMemSet(&MenuLoad_PlayerData, 0, sizeof(MenuLoad_PlayerData));
}

extern "C" GAME_SECTION(MenuLoad_StartSave) void MenuLoad_StartSave(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuLoadState(player));
	StartThread___dupe3(GetMenuLoadState(player));
	SetCurrentCanvas(previous);
	MenuLoad_MenuType = 1;
}

extern "C" GAME_SECTION(FUN_004c9790) void FUN_004c9790(int player)
{
	MenuLoad_PlayerData.state = 27;
	GuiMain_PlaySound(12);
}

extern "C" GAME_SECTION(FUN_004c97b8) void FUN_004c97b8(GuiState &)
{
	MenuLoad_CreateWidgets();
	MenuLoad_PlayerData.slot = -1;
	if (!MenuLoad_MenuType)
		MenuLoad_PlayerData.state = 20;
	else
		MenuLoad_PlayerData.state = 4;
	for (int slot = 0; slot < 4; ++slot) {
		if (MenuLoad_IsValid(slot) && MenuLoad_PlayerData.slot == -1)
			MenuLoad_PlayerData.slot = slot;
		SetText(Element(&MenuLoad_Screen, D_3D2618[slot].fields[0]), loadImages[slot].text[0]);
		SetText(Element(&MenuLoad_Screen, D_3D2618[slot].fields[1]), loadImages[slot].text[1]);
		SetText(Element(&MenuLoad_Screen, D_3D2618[slot].fields[2]), loadImages[slot].text[2]);
		SetText(Element(&MenuLoad_Screen, D_3D2618[slot].fields[3]), loadImages[slot].text[3]);
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].fields[0]), false);
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].fields[1]), false);
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].fields[2]), false);
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].fields[3]), false);
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].panel), false);
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].icon), false);
		fileblock *image;
		if (MenuLoad_HasData(slot))
			image = &g_wad.saves[D_171948.slots[slot].level % 20];
		else
			image = &g_wad.saves[16 + slot];
		loadImages[slot].image = PIB_GetImage(image, -1);
		SetTexture2(Element(&MenuLoad_Screen, D_3D2618[slot].fields[4]), 1);
		SetRectangleDataSource(Element(&MenuLoad_Screen, D_3D2618[slot].fields[4]), *loadImages[slot].image);
	}
	GuiSupport_SetFrameTarget___dupe2(0, 0, Element(&MenuLoad_Screen, 12));
	GuiSupport_ShowFrames(0, true);
	int frame = MenuLoad_Screen;
	GuiSupport_AttachCursor(0, 0, frame, Element(&MenuLoad_Screen, 12), false);
	if (MenuLoad_PlayerData.slot == -1) {
		GuiSupport_HideCursor(0, 0);
	} else {
		GuiSupport_ActivateCursor(0, 0, true);
		GuiSupport_ShowCursor(0, 0);
	}
	MenuLoad_Select(MenuLoad_PlayerData.slot);
	fileblock *plate = &g_wad.guiPlates[16];
	MenuLoad_PlayerData.image = PIB_GetImage(plate, -1);
	SetTexture2(Element(&MenuLoad_Screen, 7), 1);
	SetRectangleDataSource(Element(&MenuLoad_Screen, 7), *MenuLoad_PlayerData.image);
	MenuLoad_PlayerData.background = PIB_GetImage(plate - 12, -1);
	SetTexture2(Element(&MenuLoad_Screen, 1), 1);
	SetRectangleDataSource(Element(&MenuLoad_Screen, 1), *MenuLoad_PlayerData.background);
	DialogDifficulty_Init();
	MenuLoad_GiveAbortResponse();
}

extern "C" GAME_SECTION(Update___dupe82) void Update___dupe82(GuiState &state)
{
	if (MenuLoad_PlayerData.state == 27) {
		ExitState(state);
		return;
	}
	switch (MenuLoad_PlayerData.state) {
	case 0:
	case 3:
	case 7:
	case 11:
	case 17:
	case 26:
		if (MCSTATE_GetState() == 6)
			MenuLoad_PlayerData.removed = 1;
		break;
	default:
		if (MCSTATE_GetState() == 6 || MenuLoad_PlayerData.removed) {
			MenuLoad_GiveAbortResponse();
			MenuLoad_ChangeState(0);
			MenuLoad_PlayerData.removed = 0;
		}
		break;
	}
	switch (MenuLoad_PlayerData.state) {
	case 0:
		if (MCSTATE_GetState() != 6) {
			if (!MenuLoad_MenuType)
				MenuLoad_ChangeState(20);
			else
				MenuLoad_ChangeState(4);
		}
		break;
	case 1:
		MenuLoad_HandleInput();
		break;
	case 4:
		if (MCSTATE_GetState() == 7 || MCSTATE_GetState() == 8)
			MenuLoad_ChangeState(5);
		else if (MCSTATE_GetState() == 11)
			MenuLoad_ChangeState(8);
		else if (MCSTATE_GetState() == 14)
			MenuLoad_ChangeState(9);
		else if (MCSTATE_GetState() == 21)
			MenuLoad_ChangeState(12);
		else if (MCSTATE_GetState() == 1 || MCSTATE_GetState() == 18)
			MenuLoad_ChangeState(8);
		break;
	case 6:
		if (MCSTATE_GetState() == 8)
			MCSTATE_SetResponse(1);
		else if (MCSTATE_GetState() == 19)
			MenuLoad_ChangeState(7);
		else if (MCSTATE_GetState() == 11)
			MenuLoad_ChangeState(8);
		break;
	case 8:
		if (MCSTATE_GetState() == 14)
			MenuLoad_ChangeState(9);
		else if (MCSTATE_GetState() == 21)
			MenuLoad_ChangeState(12);
		else if (MCSTATE_GetState() == 1 || MCSTATE_GetState() == 18) {
			sound_CorePlay(6, 0, 0);
			MenuLoad_ChangeState(1);
		}
		break;
	case 10:
		if (MCSTATE_GetState() == 15) {
			MCSTATE_SetResponse(1);
		} else if (MCSTATE_GetState() == 20) {
			sound_CorePlay(4, 0, 0);
			MenuLoad_ChangeState(11);
		} else if (MCSTATE_GetState() == 18) {
			MenuLoad_ChangeState(1);
		}
		break;
	case 15:
		if (MCSTATE_GetState() == 31)
			MCSTATE_SetResponse(1);
		else if (MCSTATE_GetState() == 25)
			MenuLoad_ChangeState(16, true);
		break;
	case 16:
		if (MCSTATE_GetState() == 1) {
			if (InFrontEnd || InTheEndOfGameSequence)
				MenuLoad_StartGame();
			else
				MenuLoad_ChangeState(1);
		} else if (MCSTATE_GetState() == 24) {
			MenuLoad_ChangeState(17);
		}
		break;
	case 20:
		if (MCSTATE_GetState() == 7 || MCSTATE_GetState() == 8 ||
			MCSTATE_GetState() == 14 || MCSTATE_GetState() == 21)
			MenuLoad_ChangeState(22);
		else if (MCSTATE_GetState() == 11 || MCSTATE_GetState() == 1 || MCSTATE_GetState() == 18)
			MenuLoad_ChangeState(21);
		break;
	case 21:
		if (MCSTATE_GetState() == 14 || MCSTATE_GetState() == 21) {
			MenuLoad_ChangeState(22);
		} else if (MCSTATE_GetState() == 1 || MCSTATE_GetState() == 18) {
			if (MenuLoad_HasAnyData()) {
				sound_CorePlay(6, 0, 0);
				MenuLoad_ChangeState(1);
			} else {
				MenuLoad_ChangeState(22);
			}
		}
		break;
	case 24:
		if (MCSTATE_GetState() == 23)
			MenuLoad_ChangeState(25, true);
		break;
	case 25:
		if (MCSTATE_GetState() == 1)
			MenuLoad_ChangeState(1);
		else if (MCSTATE_GetState() == 22)
			MenuLoad_ChangeState(26);
		break;
	case 26:
		break;
	}
	FUN_004ca948();
}

extern "C" GAME_SECTION(Deinit___dupe20) void Deinit___dupe20(GuiState &state)
{
	MenuLoad_GiveAbortResponse();
	if (DialogDifficulty_IsShown(0))
		DialogDifficulty_Hide(0);
	GuiSupport_DetachCursor(0, 0, MenuLoad_Screen, false);
	MenuLoad_ClearWidgets();
	if (MenuLoad_PlayerData.image) {
		PIB_DropImage(MenuLoad_PlayerData.image);
		MenuLoad_PlayerData.image = 0;
	}
	for (int i = 0; i < 4; ++i) {
		if (loadImages[i].image) {
			PIB_DropImage(loadImages[i].image);
			loadImages[i].image = 0;
		}
	}
	if (MenuLoad_PlayerData.background) {
		PIB_DropImage(MenuLoad_PlayerData.background);
		MenuLoad_PlayerData.background = 0;
	}
	GuiMenu_StartNextScreen(0);
	RebuildMobyJointCache();
}

extern "C" GAME_SECTION(MenuLoad_ChangeState) void MenuLoad_ChangeState(int state, bool keepDialog)
{
	if (!keepDialog && MenuLoad_IsDialogShown())
		MenuLoad_AbortDialog();
	if (DialogDifficulty_IsShown(0))
		DialogDifficulty_Hide(0);
	switch (state) {
	case 0:
		if (MenuLoad_MenuType == 1) {
			if (InFrontEnd)
				MenuLoad_ShowDialog(msg_string_mtap(0x19b), MenuLoad_DCB_NoSave, 3, 1);
			else
				MenuLoad_ShowDialog(msg_string_mtap(0x19d), MenuLoad_DCB_ExitScreen, 2, 0);
		} else {
			MenuLoad_ShowDialog(msg_string_mtap(0x195), MenuLoad_DCB_ExitScreen, 2, 0);
		}
		break;
	case 1:
		MenuLoad_PlayerData.update |= 1;
		break;
	case 2:
		DialogDifficulty_Show(0, MenuLoad_DCB_Difficulty, MenuLoad_DefaultDifficulty);
		break;
	case 3:
		DialogDifficulty_Show(0, MenuLoad_DCB_DifficultyNoSave, MenuLoad_DefaultDifficulty);
		break;
	case 5:
		MenuLoad_ShowDialog(msg_string_mtap(0x1a3), MenuLoad_DCB_Format, 3, 1);
		break;
	case 6:
		MCSTATE_SetCommand(5, 0, 0, 0);
		MenuLoad_ShowDialog(msg_string_mtap(0x1ad), 0, 1, 0);
		break;
	case 7:
		MCSTATE_SetResponse(3);
		MenuLoad_ShowDialog(msg_string_mtap(0x1b0), MenuLoad_DCB_ExitScreen, 2, 0);
		break;
	case 8:
		MCSTATE_SetCommand(6, 0, 0, 0);
		MenuLoad_ShowDialog(msg_string_mtap(0x1af), 0, 1, 0);
		break;
	case 9:
		MenuLoad_ShowDialog(msg_string_mtap(0x19f), MenuLoad_DCB_CreateSave, 3, 1);
		break;
	case 10:
		MCSTATE_SetCommand(4, 0, 0, 0);
		MenuLoad_ShowDialog(msg_string_mtap(0x1ae), 0, 1, 0);
		break;
	case 11:
		MCSTATE_SetResponse(3);
		MenuLoad_ShowDialog(msg_string_mtap(0x1b2), MenuLoad_DCB_ExitScreen, 2, 0);
		break;
	case 12:
		if (InFrontEnd)
			MenuLoad_ShowDialog(msg_string_mtap(0x3784), MenuLoad_DCB_NoSave, 3, 1);
		else
			MenuLoad_ShowDialog(msg_string_mtap(0x198), MenuLoad_DCB_ExitScreen, 2, 0);
		break;
	case 13:
		MenuLoad_ShowDialog(msg_string_mtap(0x30f2), MenuLoad_DCB_StartSave, 3, 0);
		break;
	case 14:
		MenuLoad_ShowDialog(msg_string_mtap(0x1a8), MenuLoad_DCB_StartSave, 3, 1);
		break;
	case 15:
		MCSTATE_SetCommand(2, MenuLoad_PlayerData.slot, MenuLoad_MCB_DoSave, MenuLoad_MCB_SaveDone);
		MenuLoad_ShowDialog(msg_string_mtap(0x1ab), 0, 1, 0);
		break;
	case 17:
		MCSTATE_SetResponse(3);
		MenuLoad_ShowDialog(msg_string_mtap(0x1b2), MenuLoad_DCB_StartSave, 2, 0);
		break;
	case 18:
		MenuLoad_ShowDialog(msg_string_mtap(0x1a1), MenuLoad_DCB_NoSave, 3, 1);
		break;
	case 19:
		MenuLoad_ShowDialog(msg_string(0x19a), MenuLoad_DCB_NoSave, 3, 1);
		break;
	case 21:
		MCSTATE_SetCommand(6, 0, 0, 0);
		MenuLoad_ShowDialog(msg_string_mtap(0x1af), 0, 1, 0);
		break;
	case 22:
		MenuLoad_ShowDialog(msg_string_mtap(0x195), MenuLoad_DCB_ExitScreen, 2, 0);
		break;
	case 23:
		MenuLoad_ShowDialog(msg_string_mtap(0x144), MenuLoad_DCB_StartLoad, 3, 1);
		break;
	case 24:
		memcard_MakeWholeSave(D_0023AB10[2]);
		MCSTATE_SetCommand(3, MenuLoad_PlayerData.slot, func_004CB348, FUN_004cb378);
		MenuLoad_ShowDialog(msg_string_mtap(0x1ac), 0, 1, 0);
		break;
	case 26:
		memcard_RestoreGame(D_0023AB10[2]);
		MCSTATE_SetResponse(3);
		MenuLoad_ShowDialog(msg_string_mtap(0x1b1), MenuLoad_DCB_StartSave, 2, 0);
		break;
	case 27:
		break;
	}
	MenuLoad_PlayerData.state = state;
}

extern "C" GAME_SECTION(MenuLoad_HandleInput) void MenuLoad_HandleInput()
{
	bool blip = false;
	switch (GuiMain_GetMenuCommand(6)) {
	case 2:
	case 13:
		MenuLoad_PopScreen();
		break;
	case 1:
		if (MenuLoad_MenuType == 1) {
			if (MenuLoad_HasData(MenuLoad_PlayerData.slot)) {
				sound_CorePlay(14, 0, 0);
				MenuLoad_ChangeState(14);
				break;
			}
			if (InFrontEnd) {
				MenuLoad_DefaultDifficulty = 1;
				MenuLoad_ChangeState(2);
			} else {
				MenuLoad_ChangeState(13);
			}
			sound_CorePlay(7, 0, 0);
		} else {
			if (InFrontEnd) {
				MenuLoad_DefaultDifficulty = D_171948.slots[MenuLoad_PlayerData.slot].difficulty;
				MenuLoad_ChangeState(2);
			} else {
				MenuLoad_ChangeState(23);
			}
			sound_CorePlay(7, 0, 0);
		}
		break;
	case 5:
		MenuLoad_Deselect(MenuLoad_PlayerData.slot);
		blip = GuiMain_CursorPrev(MenuLoad_PlayerData.slot, 4, MenuLoad_IsValid);
		MenuLoad_Select(MenuLoad_PlayerData.slot);
		break;
	case 6:
		MenuLoad_Deselect(MenuLoad_PlayerData.slot);
		blip = GuiMain_CursorNext(MenuLoad_PlayerData.slot, 4, MenuLoad_IsValid);
		MenuLoad_Select(MenuLoad_PlayerData.slot);
		break;
	}
	if (blip) {
		sound_CorePlay(0, 0, 0);
		sound_Update();
	}
}

extern "C" GAME_SECTION(MenuLoad_AbortDialog) void MenuLoad_AbortDialog()
{
	int canvas = InFrontEnd ? 0 : 4;
	GuiSupport_AbortDialog(canvas);
}

extern "C" GAME_SECTION(MenuLoad_ShowDialog) void MenuLoad_ShowDialog(char *message, loadCommand_t command, int mode, int selected)
{
	int canvas = InFrontEnd ? 0 : 4;
	FUN_0049e790(canvas, message, command, mode, selected, false, -1.0f, true);
}

extern "C" GAME_SECTION(MenuLoad_IsDialogShown) bool MenuLoad_IsDialogShown()
{
	int canvas = InFrontEnd ? 0 : 4;
	return GuiSupport_IsDialogShown(canvas);
}

extern "C" GAME_SECTION(MenuLoad_StartGame) void MenuLoad_StartGame()
{
	g_newlevel = 1;
	g_newlevelnum = MenuLoad_IsCoop() ? 21 : 1;
}

extern "C" GAME_SECTION(MenuLoad_PopScreen) void MenuLoad_PopScreen()
{
	if (InTheEndOfGameSequence)
		MenuLoad_StartGame();
	else
		GuiMenu_PopScreen(0);
}

extern "C" GAME_SECTION(MenuLoad_GiveAbortResponse) void MenuLoad_GiveAbortResponse()
{
	switch (MCSTATE_GetState()) {
	case 8:
	case 15:
	case 31:
		MCSTATE_SetResponse(2);
		break;
	case 7:
	case 22:
		MCSTATE_SetResponse(3);
		break;
	}
}

extern "C" GAME_SECTION(MenuLoad_IsCoop) bool MenuLoad_IsCoop()
{
	if (InFrontEnd)
		return BootCampaign_GetMode() == 1;
	register u8 coop __asm__("$2") = !g_gameType && g_gameRules == 1;
	return coop;
}

extern "C" GAME_SECTION(FUN_004ca948) void FUN_004ca948()
{
	if (MenuLoad_PlayerData.update & 1) {
		if (MenuLoad_PlayerData.slot != -1 && !MenuLoad_IsValid(MenuLoad_PlayerData.slot))
			MenuLoad_PlayerData.slot = -1;
		for (int i = 0; i < 4; ++i) {
			MenuLoad_UpdateSlotDisplay(i);
			if (MenuLoad_PlayerData.slot == -1 && MenuLoad_IsValid(i))
				MenuLoad_PlayerData.slot = i;
		}
		if (MenuLoad_PlayerData.slot == -1) {
			GuiSupport_HideCursor(0, 0);
		} else {
			GuiSupport_ActivateCursor(0, 0, true);
			GuiSupport_ShowCursor(0, 0);
		}
		MenuLoad_Select(MenuLoad_PlayerData.slot);
		MenuLoad_PlayerData.update &= ~1;
	}
}

extern "C" GAME_SECTION(MenuLoad_UpdateSlotDisplay) void MenuLoad_UpdateSlotDisplay(int slot)
{
	if (MenuLoad_HasData(slot)) {
		sprintf(loadImages[slot].text[0], D_21FA48, D_171948.slots[slot].bolts, msg_string(0x2f1f));
		int t = D_171948.slots[slot].elapsed / 60;
		int seconds = t % 60;
		t /= 60;
		int minutes = t % 60;
		int hours = t / 60;
		if (hours >= 1000) {
			hours = 999;
			minutes = 59;
			seconds = 59;
		}
		sprintf(loadImages[slot].text[1], D_21FA50, hours, minutes, seconds);
		loadTime_t time = D_171948.slots[slot].time;
		sprintf(loadImages[slot].text[2], D_21FA60, time.bytes[6], time.bytes[5], time.bytes[7]);
		loadLevel_t *level = GetLevelDef(ConvertLevelIndex(D_171948.slots[slot].level));
		sprintf(loadImages[slot].text[3], D_21FA70, msg_string(level->name));
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].fields[0]), true);
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].fields[1]), true);
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].fields[2]), true);
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].fields[3]), true);
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].panel), false);
		if (D_171948.slots[slot].rank > 0)
			SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].icon), true);
		else
			SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].icon), false);
		if (loadImages[slot].image) {
			PIB_DropImage(loadImages[slot].image);
			loadImages[slot].image = 0;
		}
		loadImages[slot].image = PIB_GetImage(&g_wad.saves[D_171948.slots[slot].level % 20], -1);
		SetRectangleDataSource(Element(&MenuLoad_Screen, D_3D2618[slot].fields[4]), *loadImages[slot].image);
	} else {
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].fields[0]), false);
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].fields[1]), false);
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].fields[2]), false);
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].fields[3]), false);
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].panel), true);
		SetText(Element(&MenuLoad_Screen, D_3D2618[slot].panel), msg_string(0x238));
		SetVisibility(Element(&MenuLoad_Screen, D_3D2618[slot].icon), false);
		if (loadImages[slot].image) {
			PIB_DropImage(loadImages[slot].image);
			loadImages[slot].image = 0;
		}
		loadImages[slot].image = PIB_GetImage(&g_wad.saves[16 + slot], -1);
		SetRectangleDataSource(Element(&MenuLoad_Screen, D_3D2618[slot].fields[4]), *loadImages[slot].image);
	}
}

extern "C" GAME_SECTION(MenuLoad_Deselect) void MenuLoad_Deselect(int slot)
{
}

extern "C" GAME_SECTION(MenuLoad_Select) void MenuLoad_Select(int slot)
{
	int player = GetCurrentCanvas();
	// With no save, slot -1 reads the word at 0x003d260c while the cursor is hidden.
	// Compute an EE address so the sentinel never indexes outside the UI array.
	u32 address = (u32)D_3D2618;
	address -= slot * -(int)sizeof(loadSlotUI_t);
	int cursor = *(const int *)(address + 0x14);
	GuiSupport_SetCursorTarget___dupe2(player, 0, Element(&MenuLoad_Screen, cursor), false);
}

extern "C" GAME_SECTION(MenuLoad_HasData) bool MenuLoad_HasData(int slot)
{
	return D_171948.slots[slot].level != -1;
}

extern "C" GAME_SECTION(MenuLoad_HasAnyData) bool MenuLoad_HasAnyData()
{
	for (int i = 0; i < 4; ++i) {
		if (MenuLoad_HasData(i))
			return true;
	}
	return false;
}

extern "C" GAME_SECTION(MenuLoad_IsValid) bool MenuLoad_IsValid(int slot)
{
	if (!MenuLoad_MenuType)
		return MenuLoad_HasData(slot);
	return true;
}

extern "C" GAME_SECTION(MenuLoad_DCB_ExitScreen) void MenuLoad_DCB_ExitScreen(void *arg)
{
	MenuLoad_PopScreen();
}

extern "C" GAME_SECTION(MenuLoad_DCB_Format) void MenuLoad_DCB_Format(void *arg)
{
	if (arg)
		MenuLoad_ChangeState(6);
	else if (InFrontEnd)
		MenuLoad_ChangeState(19);
	else
		MenuLoad_PopScreen();
}

extern "C" GAME_SECTION(MenuLoad_DCB_CreateSave) void MenuLoad_DCB_CreateSave(void *arg)
{
	if (arg) {
		MenuLoad_ChangeState(10);
	} else if (InFrontEnd) {
		MenuLoad_DefaultDifficulty = 1;
		MenuLoad_ChangeState(18);
	} else {
		MenuLoad_PopScreen();
	}
}

extern "C" GAME_SECTION(MenuLoad_DCB_StartSave) void MenuLoad_DCB_StartSave(void *arg)
{
	if (arg) {
		if (InFrontEnd) {
			MenuLoad_DefaultDifficulty = 1;
			sound_CorePlay(14, 0, 0);
			MenuLoad_ChangeState(2);
		} else {
			MenuLoad_ChangeState(15);
		}
	} else {
		sound_CorePlay(12, 0, 0);
		MenuLoad_ChangeState(1);
	}
}

extern "C" GAME_SECTION(MenuLoad_DCB_StartLoad) void MenuLoad_DCB_StartLoad(void *arg)
{
	if (arg) {
		MenuLoad_DefaultDifficulty = D_171948.slots[MenuLoad_PlayerData.slot].difficulty;
		MenuLoad_ChangeState(2);
	} else {
		MenuLoad_ChangeState(1);
	}
}

extern "C" GAME_SECTION(MenuLoad_DCB_NoSave) void MenuLoad_DCB_NoSave(void *arg)
{
	if (arg) {
		MenuLoad_DefaultDifficulty = 1;
		MenuLoad_ChangeState(3);
		sound_CorePlay(7, 0, 0);
	} else {
		MenuLoad_PopScreen();
	}
}

extern "C" GAME_SECTION(MenuLoad_DCB_Difficulty) void MenuLoad_DCB_Difficulty(void *arg)
{
	int level = (int)arg;
	DialogDifficulty_Hide(0);
	if (level == -1) {
		sound_CorePlay(8, 0, 0);
		MenuLoad_ChangeState(1);
	} else {
		TN_difficultyLevel = level;
		sound_CorePlay(14, 0, 0);
		if (!MenuLoad_MenuType)
			MenuLoad_ChangeState(24);
		else
			MenuLoad_ChangeState(15);
	}
}

extern "C" GAME_SECTION(MenuLoad_DCB_DifficultyNoSave) void MenuLoad_DCB_DifficultyNoSave(void *arg)
{
	int level = (int)arg;
	DialogDifficulty_Hide(0);
	if (level == -1) {
		MenuLoad_PopScreen();
	} else {
		TN_difficultyLevel = level;
		MenuLoad_StartGame();
	}
}

extern "C" GAME_SECTION(MenuLoad_MCB_DoSave) int MenuLoad_MCB_DoSave()
{
	MCSTATE_SaveGame(D_0023AB10[2], -1);
	return 0;
}

static inline void copyLoadTime(loadTime_t *dst, const loadTime_t *src)
{
	*dst = *src;
}

extern "C" GAME_SECTION(MenuLoad_MCB_SaveDone) int MenuLoad_MCB_SaveDone()
{
	int state = MCSTATE_GetState();
	if (state == 1) {
		int index = MenuLoad_PlayerData.slot;
		D_171948.saved = state;
		D_171948.slots[index].bolts = HeroSave.bolts;
		D_171948.slots[index].level = savedLevel[0];
		D_171948.slots[index].elapsed = ElapsedTime[0];
		copyLoadTime(&D_171948.slots[index].time, &LastSaveTime);
		D_171948.slots[index].rank = HeroSave.completes;
		D_171948.slots[index].difficulty = TN_savedDifficultyLevel[0];
	}
	return 0;
}

extern "C" GAME_SECTION(func_004CB348) int func_004CB348()
{
	savedLanguage = D_171DF5[0];
	MCSTATE_LoadGame(MenuLoad_PlayerData.slot);
	return 0;
}

extern "C" GAME_SECTION(FUN_004cb378) int FUN_004cb378()
{
	if (MCSTATE_GetState() != 22) {
		g_newlevel = 1;
		if (Level == 15 || Level == 35)
			Level = 1;
		if (MenuLoad_IsCoop())
			Level = Level % 20 + 20;
		else
			Level %= 20;
		g_newlevelnum = Level;
		if (savedLanguage != bootSettings.language) {
			SetLanguage(bootSettings.language);
			savedLanguage = bootSettings.language;
		}
	}
	return 0;
}

extern "C" GAME_SECTION(MenuLoad_CreateWidgets) void MenuLoad_CreateWidgets()
{
	Create___dupe3(&MenuLoad_Screen, 36, -1);
	SetCanvasLayer(15, MenuLoad_Screen);
	SetFrame(&MenuLoad_Screen, (float)GuiMain_GetBaseFrame(0), -1);
	sprintf(loadTitle, D_21FA78, msg_string(0x234f), msg_string(0x2350));
	SetText(Element(&MenuLoad_Screen, 37), loadTitle);
	if (MenuLoad_MenuType == 1)
		SetText(Element(&MenuLoad_Screen, 38), msg_string(0x2398));
	else
		SetText(Element(&MenuLoad_Screen, 38), msg_string(0x2399));
	for (int i = 0; i < 4; ++i) {
		SetTexture2(Element(&MenuLoad_Screen, D_3D2618[i].icon), 0x7547);
		SetColor(Element(&MenuLoad_Screen, D_3D2618[i].icon), GuiMain_GetTeamColor(4, 3));
		SetDropShadow(Element(&MenuLoad_Screen, D_3D2618[i].icon), true);
	}
}

extern "C" GAME_SECTION(MenuLoad_ClearWidgets) void MenuLoad_ClearWidgets()
{
	ClearCanvasLayer(15);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004CB618,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
