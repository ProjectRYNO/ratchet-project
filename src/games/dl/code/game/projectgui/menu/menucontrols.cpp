#include "common.h"
#include "game_section.h"
#include "menucallbacks.h"
#include "menucontrols.h"

#include "projectgui/imagebuffer.h"
#include "gameglobals.h"

typedef struct controlsPlayer {
	/* 0x00 */ int state;
	/* 0x04 */ int cursor;
	/* 0x08 */ DataSourceImageBuffer *top;
	/* 0x0c */ DataSourceImageBuffer *bottom;
} controlsPlayer_t;

extern controlsPlayer_t players[4] __asm__("D_0030A160");
extern controlsOption_t options[6] __asm__("D_3D9370");
extern int screen __asm__("MenuControls_Screen");
HANDLE_ID element(int *, int) __asm__("Element");
bool changeOption(int &, int, bool, void (*)(), void (*)(), u8 (*)(int)) __asm__("GuiMain_ChangeSelection");

extern wadinfo g_wad __asm__("D_001C2040");
bool cursorNext(int &, int, u8 (*)(int)) __asm__("GuiMain_CursorNext");
extern "C" {
	DataSourceImageBuffer *PIB_GetImage(fileblock *, int);
	void MenuControls_CreateWidgets();
	void MenuControls_SelectOption();
	void MenuControls_DeselectOption();
	u8 MenuControls_ValidOption(int);
	void GuiSupport_SetFrameTarget___dupe2(int, int, int);
	void GuiSupport_ShowFrames(int, int);
	void GuiSupport_ShowCursors(int, int);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	int giMenuControls_Type GAME_GP_DATA = 0;
	extern int g_gameType;
	extern int g_gameRules;
	void MenuControls_HandleInput();
	void MenuControls_ClearWidgets();
	void MenuControls_SystemCancel();
	int GuiMain_GetMenuCommand(int);
	void GuiSupport_DetachCursor(int, int, int, bool);
	void PIB_DropImage(DataSourceImageBuffer *);
	void GuiMenu_StartNextScreen(int);
	void GuiSupport_SetCursorTarget___dupe2(int, int, int, bool);
	short sound_CorePlay(u32, u32, void *);
	int sound_Update();
}

#include "guber/Hero.h"
#include "pad.h"
extern int camMode[] __asm__("D_1711D0");
extern int upDown[3][10] __asm__("D_171E00");
extern int leftRight[3][10] __asm__("D_171E78");
extern int rotation[3][10] __asm__("gCameraRotationSettings");
extern u8 InFrontEnd __asm__("InFrontEnd");
extern "C" Hero *GB_GetLocalHeroFromSlot(int);
extern "C" void GuiMain_FillTarget(int, int, float, float, int);
extern "C" char *msg_string(int);
PAD *pad0 __asm__("pPad0") GAME_GP_DATA = 0;
int upDownMsg[2] __asm__("D_21F868") GAME_GP_DATA = {};
int leftRightMsg[2] __asm__("D_21F870") GAME_GP_DATA = {};
int vibrationMsg[2] __asm__("D_21F878") GAME_GP_DATA = {};
int pauseMsg[2] __asm__("D_21F880") GAME_GP_DATA = {};

static inline int controlsSlot(int player)
{
	if (g_gameType == 0 && g_gameRules == 1)
		return giMenuControls_Type != 1;
	return player;
}

extern int controlsMsg[3][13] __asm__("D_3D93E8");
int camModeMsg[3] __asm__("D_21F858") GAME_GP_DATA = {};
bool cursorPrev(int &, int, u8 (*)(int)) __asm__("GuiMain_CursorPrev");
extern "C" {
	void MenuControls_CMDLeftRight(void *);
	void MenuControls_CMDUpDown(void *);
	void MenuControls_CMDRotation(void *);
}

extern "C" {
	void Init___dupe14(GuiState &);
	void Deinit___dupe13(GuiState &);
	void Update___dupe75(GuiState &);
	extern GuiState menuControlsState0 __asm__("D_0030A0D0");
	int menuControlsState0Ready __asm__("D_22177C") GAME_GP_DATA = 0;
	extern GuiState menuControlsState1 __asm__("D_0030A0E8");
	int menuControlsState1Ready __asm__("D_221780") GAME_GP_DATA = 0;
	extern GuiState menuControlsState2 __asm__("D_0030A100");
	int menuControlsState2Ready __asm__("D_221784") GAME_GP_DATA = 0;
	extern GuiState menuControlsState3 __asm__("D_0030A118");
	int menuControlsState3Ready __asm__("D_221788") GAME_GP_DATA = 0;
	extern GuiState *menuControlsStateTable[4] __asm__("D_21F848");
}

extern "C" GAME_SECTION(GetMenuControlsState) GuiState &GetMenuControlsState(int index)
{
	if (!menuControlsState0Ready) {
		initScreenState(&menuControlsState0, Init___dupe14, Deinit___dupe13, Update___dupe75, 0, 0);
		register int ready __asm__("$3") = 1;
		menuControlsState0Ready = ready;
	}
	if (!menuControlsState1Ready) {
		initScreenState(&menuControlsState1, Init___dupe14, Deinit___dupe13, Update___dupe75, 0, 0);
		register int ready __asm__("$3") = 1;
		menuControlsState1Ready = ready;
	}
	if (!menuControlsState2Ready) {
		initScreenState(&menuControlsState2, Init___dupe14, Deinit___dupe13, Update___dupe75, 0, 0);
		register int ready __asm__("$3") = 1;
		menuControlsState2Ready = ready;
	}
	if (!menuControlsState3Ready) {
		initScreenState(&menuControlsState3, Init___dupe14, Deinit___dupe13, Update___dupe75, 0, 0);
		register int ready __asm__("$3") = 1;
		menuControlsState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuControlsStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(MenuControls_Init) void MenuControls_Init()
{
	FastMemSet(players, 0, sizeof(players));
	if (g_gameType || g_gameRules)
		options[5].enabled = false;
}

extern "C" GAME_SECTION(MenuControls_StartPlayer1) void MenuControls_StartPlayer1(int player)
{
	int old = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuControlsState(player));
	StartThread___dupe3(GetMenuControlsState(player));
	SetCurrentCanvas(old);
	giMenuControls_Type = 1;
	GuiMain_PlaySound(11);
}

extern "C" GAME_SECTION(MenuControls_StartPlayer2) void MenuControls_StartPlayer2(int player)
{
	int old = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuControlsState(player));
	StartThread___dupe3(GetMenuControlsState(player));
	SetCurrentCanvas(old);
	giMenuControls_Type = 2;
	GuiMain_PlaySound(11);
}

extern "C" GAME_SECTION(MenuControls_Stop) void MenuControls_Stop(int player)
{
	giMenuControls_Type = 0;
	players[player].state = 2;
	GuiMain_PlaySound(12);
}

extern "C" GAME_SECTION(Init___dupe14) void Init___dupe14(GuiState &state)
{
	int player = GetCurrentCanvas();
	controlsPlayer_t &data = players[player];
	MenuControls_CreateWidgets();
	data.top = PIB_GetImage(&g_wad.hud.gui_plates[1], -1);
	SetTexture(element(&screen, 1), 1);
	SetRectangleDataSource(element(&screen, 1), *data.top);
	data.bottom = PIB_GetImage(&g_wad.hud.gui_plates[4], -1);
	SetTexture(element(&screen, 2), 1);
	SetRectangleDataSource(element(&screen, 2), *data.bottom);
	data.state = 1;
	for (data.cursor = 0; data.cursor < 6; ++data.cursor) {
		MenuControls_DeselectOption();
		(*(void (**)(void *))((u8 *)&options[0].command + data.cursor * sizeof(controlsOption_t)))(0);
	}
	cursorNext(data.cursor, 6, MenuControls_ValidOption);
	GuiSupport_SetFrameTarget___dupe2(player, 0, element(&screen, 16));
	GuiSupport_ShowFrames(player, 1);
	int container = screen;
	GuiSupport_AttachCursor(player, 0, container, element(&screen, 16), false);
	GuiSupport_ShowCursors(player, 1);
	MenuControls_SelectOption();
}

extern "C" GAME_SECTION(Deinit___dupe13) void Deinit___dupe13(GuiState &state)
{
	int player = GetCurrentCanvas();
	controlsPlayer_t &data = players[player];
	GuiSupport_DetachCursor(player, 0, screen, false);
	MenuControls_ClearWidgets();
	if (data.top) {
		PIB_DropImage(data.top);
		data.top = 0;
	}
	if (data.bottom) {
		PIB_DropImage(data.bottom);
		data.bottom = 0;
	}
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(Update___dupe75) void Update___dupe75(GuiState &state)
{
	controlsPlayer_t &data = players[GetCurrentCanvas()];
	switch (data.state) {
	case 1:
		data.state = 0;
		break;
	case 2:
		ExitState(&state);
		break;
	case 0:
		MenuControls_HandleInput();
		break;
	}
}

extern "C" GAME_SECTION(MenuControls_CMDCamMode) void MenuControls_CMDCamMode(void *arg)
{
	int player = GetCurrentCanvas();
	Hero *hero = GB_GetLocalHeroFromSlot(controlsSlot(player));
	int index = hero->mpIndex;
	if ((int)arg > 0) {
		cursorNext(camMode[index], 3, 0);
		GuiMain_PlaySound(16);
	} else if ((int)arg < 0) {
		cursorPrev(camMode[index], 3, 0);
		GuiMain_PlaySound(16);
	}
	SetText(element(&screen, options[0].value), msg_string(camModeMsg[camMode[index]]));
	int *labels = controlsMsg[camMode[index]];
	for (int i = 0; i < 13; ++i)
		SetText(element(&screen, 180 + i), msg_string(labels[i]));
	if (!g_gameType && !g_gameRules)
		SetText(element(&screen, 182), msg_string(0x3163));
	else if (!g_gameType && g_gameRules == 1)
		SetText(element(&screen, 182), msg_string(0x3164));
	else
		SetText(element(&screen, 182), msg_string(0x3165));
	MenuControls_CMDLeftRight(0);
	MenuControls_CMDUpDown(0);
	MenuControls_CMDRotation(0);
	if (!InFrontEnd && hero->state != 49 && hero->state != 152) {
		typedef int (*setState_t)(Hero *, int, int, bool, bool);
		((setState_t *)hero->__vtable)[15](hero, 0, 1, false, true);
	}
}

extern "C" GAME_SECTION(MenuControls_CMDUpDown) void MenuControls_CMDUpDown(void *arg)
{
	int player = GetCurrentCanvas();
	int index = GB_GetLocalHeroFromSlot(controlsSlot(player))->mpIndex;
	int mode = camMode[index];
	int &dir = upDown[mode][index];
	int &saved = bootSettings.CameraElevationDir[mode][index];
	if (arg) {
		dir = saved = (dir & 1) ^ 1;
		GuiMain_PlaySound(16);
	}
	SetText(element(&screen, options[1].value), msg_string(upDownMsg[dir]));
}

extern "C" GAME_SECTION(MenuControls_CMDLeftRight) void MenuControls_CMDLeftRight(void *arg)
{
	int player = GetCurrentCanvas();
	int index = GB_GetLocalHeroFromSlot(controlsSlot(player))->mpIndex;
	int mode = camMode[index];
	int &dir = leftRight[mode][index];
	int &saved = bootSettings.CameraAzimuthDir[mode][index];
	if (arg) {
		dir = saved = (dir & 1) ^ 1;
		GuiMain_PlaySound(16);
	}
	SetText(element(&screen, options[2].value), msg_string(leftRightMsg[dir]));
}

extern "C" GAME_SECTION(MenuControls_CMDRotation) void MenuControls_CMDRotation(void *arg)
{
	int player = GetCurrentCanvas();
	int index = GB_GetLocalHeroFromSlot(controlsSlot(player))->mpIndex;
	if (arg) {
		rotation[camMode[index]][index] += (int)arg * 4;
		if ((u32)rotation[camMode[index]][index] > 64)
			GuiMain_PlaySound(4);
		else
			GuiMain_PlaySound(17);
		int value = (rotation[camMode[index]][index] <? 64) >? 0;
		rotation[camMode[index]][index] = value;
		bootSettings.CameraRotateSpeed[camMode[index]][index] = value;
	}
	int left = element(&screen, 18);
	int right = element(&screen, 23);
	GuiMain_FillTarget(left, right, rotation[camMode[index]][index] * (1.0f / 64.0f), 0.0f, 0);
}

extern "C" GAME_SECTION(MenuControls_CMDVibration) void MenuControls_CMDVibration(void *arg)
{
	int player = GetCurrentCanvas();
	PAD *pad = InFrontEnd ? pad0 : GB_GetLocalHeroFromSlot(controlsSlot(player))->pPad;
	int index = pad->port * 4 + pad->slot;
	if (arg) {
		bootSettings.ControllerVibrationOn[index] = !*(u8 *)&bootSettings.ControllerVibrationOn[index];
		GuiMain_PlaySound(16);
	}
	SetText(element(&screen, options[4].value), msg_string(vibrationMsg[(u8)bootSettings.ControllerVibrationOn[index]]));
}

extern "C" GAME_SECTION(MenuControls_CMDQSPause) void MenuControls_CMDQSPause(void *arg)
{
	if (arg) {
		bootSettings.QuickSelectPauseOn = !*(u8 *)&bootSettings.QuickSelectPauseOn;
		GuiMain_PlaySound(16);
	}
	SetText(element(&screen, options[5].value), msg_string(pauseMsg[(u8)bootSettings.QuickSelectPauseOn]));
}

extern "C" GAME_SECTION(MenuControls_ValidOption) u8 MenuControls_ValidOption(int cursor)
{
	return options[cursor].enabled;
}

extern "C" GAME_SECTION(MenuControls_DeselectOption) void MenuControls_DeselectOption()
{
	int cursor = players[GetCurrentCanvas()].cursor;
	u32 color = options[cursor].enabled ? 0x80808080 : 0x80404040;
	SetColor(element(&screen, options[cursor].label), color);
	SetColor(element(&screen, options[cursor].value), color);
}

extern "C" GAME_SECTION(MenuControls_SelectOption) void MenuControls_SelectOption()
{
	int player = GetCurrentCanvas();
	int cursor = players[player].cursor;
	GuiSupport_SetCursorTarget___dupe2(player, 0, element(&screen, options[cursor].frame), false);
	SetColor(element(&screen, options[cursor].label), 0x80d0d0d0);
	SetColor(element(&screen, options[cursor].value), 0x80d0d0d0);
}

extern "C" GAME_SECTION(MenuControls_ChangeOption) void MenuControls_ChangeOption(bool prev)
{
	controlsPlayer_t &data = players[GetCurrentCanvas()];
	if (changeOption(data.cursor, 6, prev, MenuControls_DeselectOption, MenuControls_SelectOption, MenuControls_ValidOption)) {
		sound_CorePlay(0, 0, 0);
		sound_Update();
	}
}

extern "C" GAME_SECTION(MenuControls_ChangeValue) void MenuControls_ChangeValue(bool prev)
{
	int player = GetCurrentCanvas();
	controlsPlayer_t &data = players[player];
	void *arg = (void *)(prev ? 0xffffffff : 1);
	void (*command)(void *) = options[data.cursor].command;
	command(arg);
}

extern "C" GAME_SECTION(MenuControls_HandleInput) void MenuControls_HandleInput()
{
	bool prev = false;
	switch (GuiMain_GetMenuCommand(6)) {
	case 2:
		GuiMenu_PopScreen(GetCurrentCanvas());
		break;
	case 7:
		prev = true;
		// Fall through.
	case 1:
	case 8:
		MenuControls_ChangeValue(prev);
		break;
	case 5:
		prev = true;
		// Fall through.
	case 6:
		MenuControls_ChangeOption(prev);
		break;
	case 13:
		MenuControls_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuControls_SystemCancel) void MenuControls_SystemCancel()
{
	GuiMain_SetMainMenuSoundFlag();
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

// MenuControls_CreateWidgets is compiled from menucontrolsWidgets.c.

extern "C" GAME_SECTION(MenuControls_ClearWidgets) void MenuControls_ClearWidgets()
{
	ClearCanvasLayer(15);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004B8FE8,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
