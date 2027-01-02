#include "common.h"
#include "game_section.h"
#include "menucallbacks.h"

#include "projectgui/imagebuffer.h"
#include "gameglobals.h"

typedef struct audioVisualPlayer {
	/* 0x00 */ int state;
	/* 0x04 */ int cursor;
	/* 0x08 */ DataSourceImageBuffer *top;
	/* 0x0c */ DataSourceImageBuffer *bottom;
	/* 0x10 */ DataSourceImageBuffer *footer;
} audioVisualPlayer_t;

typedef struct audioVisualOption {
	/* 0x00 */ u8 enabled;
	/* 0x04 */ int frame;
	/* 0x08 */ int label;
	/* 0x0c */ int value;
	/* 0x10 */ void (*command)(void *);
} audioVisualOption_t;

extern audioVisualPlayer_t players[4] __asm__("D_0030A490");
extern audioVisualOption_t options[8] __asm__("D_3D9528");
extern char toggleText[2][48] __asm__("D_0030A4E0");
extern char scanMessage[] __asm__("D_0030A360");
extern char soundText[2][48] __asm__("D_0030A540");
extern int screen __asm__("MenuAudioVisual_Screen");
extern "C" int Element(int *, int);
bool changeOption(int &, int, bool, void (*)(), void (*)(), u8 (*)(int)) __asm__("GuiMain_ChangeSelection");

extern char confirmScanText[256] __asm__("D_0030A260");
extern wadinfo g_wad __asm__("D_001C2040");
bool cursorNext(int &, int, u8 (*)(int)) __asm__("GuiMain_CursorNext");
extern char controlHint[48] __asm__("D_0030A460");
extern const char hintFormat[] __asm__("D_21F8E0");
extern "C" {
	void Create___dupe3(int *, int, int);
	u32 GuiMain_GetTeamColor(int, int);
	char *strcpy(char *, const char *);
	DataSourceImageBuffer *PIB_GetImage(fileblock *, int);
	void MenuAudioVisual_CreateWidgets();
	void MenuAudioVisual_SelectOption();
	void MenuAudioVisual_DeselectOption();
	u8 MenuAudioVisual_ValidOption(int);
	void GuiSupport_SetFrameTarget___dupe2(int, int, int);
	void GuiSupport_ShowFrames(int, int);
	void GuiSupport_ShowCursors(int, int);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	int scanWait __asm__("D_21F8D0") GAME_GP_DATA = 0;
	int scanTimer __asm__("D_21F8D4") GAME_GP_DATA = 0;
	void FUN_004bacd8(void *);
	void GuiSupport_AbortDialog(int);
	void MenuAudioVisual_HandleInput();
	void ExitState(GuiState &);
	void MenuAudioVisual_SystemCancel();
	void MenuAudioVisual_ChangeValue(bool);
	void snd_SetPlaybackMode(int);
	void FUN_004bac90(void *);
	void FUN_0049e790(int, char *, void (*)(void *), int, int, bool, float, bool);
	int GuiMain_GetMenuCommand(int);
	int sprintf(char *, const char *, ...);
	char *msg_string(int);
	u8 scanPending __asm__("D_21F8D8") GAME_GP_DATA = 0;
	u8 scanAccepted __asm__("D_21F8D9") GAME_GP_DATA = 0;
	u8 scanActive __asm__("D_21F8DA") GAME_GP_DATA = 0;
	void FastMemSet(void *, int, int);
	void GuiSupport_DetachCursor(int, int, int, bool);
	void MenuAudioVisual_ClearWidgets();
	void PIB_DropImage(DataSourceImageBuffer *);
	void GuiMenu_StartNextScreen(int);
	void GuiMain_FillTarget(int, int, float, float, int);
	void GuiSupport_SetCursorTarget___dupe2(int, int, int, bool);
	short sound_CorePlay(u32, u32, void *);
	int sound_Update();
	void MenuAudioVisual_ActivateScanningMode(u32);
	void VU1_syncChain(int);
	void SetVideoMode();
	void SetPalMode(int);
	void Init___dupe16(GuiState &);
	void Deinit___dupe15(GuiState &);
	void FUN_004b9eb0(GuiState &);
	extern GuiState menuAudioVisualState0 __asm__("D_0030A200");
	int menuAudioVisualState0Ready __asm__("D_2217CC") GAME_GP_DATA = 0;
	extern GuiState menuAudioVisualState1 __asm__("D_0030A218");
	int menuAudioVisualState1Ready __asm__("D_2217D0") GAME_GP_DATA = 0;
	extern GuiState menuAudioVisualState2 __asm__("D_0030A230");
	int menuAudioVisualState2Ready __asm__("D_2217D4") GAME_GP_DATA = 0;
	extern GuiState menuAudioVisualState3 __asm__("D_0030A248");
	int menuAudioVisualState3Ready __asm__("D_2217D8") GAME_GP_DATA = 0;
	extern GuiState *menuAudioVisualStateTable[4] __asm__("D_21F8C0");
}

extern "C" GAME_SECTION(GetMenuAudioVisualState) GuiState &GetMenuAudioVisualState(int index)
{
	if (!menuAudioVisualState0Ready) {
		initScreenState(&menuAudioVisualState0, Init___dupe16, Deinit___dupe15, FUN_004b9eb0, 0, 0);
		register int ready __asm__("$3") = 1;
		menuAudioVisualState0Ready = ready;
	}
	if (!menuAudioVisualState1Ready) {
		initScreenState(&menuAudioVisualState1, Init___dupe16, Deinit___dupe15, FUN_004b9eb0, 0, 0);
		register int ready __asm__("$3") = 1;
		menuAudioVisualState1Ready = ready;
	}
	if (!menuAudioVisualState2Ready) {
		initScreenState(&menuAudioVisualState2, Init___dupe16, Deinit___dupe15, FUN_004b9eb0, 0, 0);
		register int ready __asm__("$3") = 1;
		menuAudioVisualState2Ready = ready;
	}
	if (!menuAudioVisualState3Ready) {
		initScreenState(&menuAudioVisualState3, Init___dupe16, Deinit___dupe15, FUN_004b9eb0, 0, 0);
		register int ready __asm__("$3") = 1;
		menuAudioVisualState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuAudioVisualStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(MenuAudioVisual_Init) void MenuAudioVisual_Init()
{
	FastMemSet(players, 0, sizeof(players));
}

extern "C" GAME_SECTION(MenuAudioVisual_Start) void MenuAudioVisual_Start(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuAudioVisualState(player));
	StartThread___dupe3(GetMenuAudioVisualState(player));
	SetCurrentCanvas(previous);
	GuiMain_PlaySound(11);
}

extern "C" GAME_SECTION(MenuAudioVisual_Stop) void MenuAudioVisual_Stop(int player)
{
	players[player].state = 2;
	GuiMain_PlaySound(12);
}

extern "C" GAME_SECTION(Init___dupe16) void Init___dupe16(GuiState &state)
{
	int player = GetCurrentCanvas();
	audioVisualPlayer_t &data = players[player];
	MenuAudioVisual_CreateWidgets();
	fileblock *plate = &g_wad.hud.gui_plates[6];
	data.top = PIB_GetImage(plate++, -1);
	SetTexture(Element(&screen, 7), 1);
	SetRectangleDataSource(Element(&screen, 7), *data.top);
	data.bottom = PIB_GetImage(plate, -1);
	SetTexture(Element(&screen, 4), 1);
	SetRectangleDataSource(Element(&screen, 4), *data.bottom);
	data.footer = PIB_GetImage(plate - 3, -1);
	SetTexture(Element(&screen, 1), 1);
	SetRectangleDataSource(Element(&screen, 1), *data.footer);
	data.state = 1;
	for (data.cursor = 0; data.cursor < 8; ++data.cursor) {
		MenuAudioVisual_DeselectOption();
		void (**command)(void *) = &options[data.cursor].command;
		(*command)(0);
	}
	cursorNext(data.cursor, 8, MenuAudioVisual_ValidOption);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&screen, 18));
	GuiSupport_ShowFrames(player, 1);
	int container = screen;
	GuiSupport_AttachCursor(player, 0, container, Element(&screen, 18), false);
	GuiSupport_ShowCursors(player, 1);
	MenuAudioVisual_SelectOption();
}

extern "C" GAME_SECTION(Deinit___dupe15) void Deinit___dupe15(GuiState &state)
{
	int player = GetCurrentCanvas();
	audioVisualPlayer_t &data = players[player];
	GuiSupport_DetachCursor(player, 0, screen, false);
	MenuAudioVisual_ClearWidgets();
	if (data.bottom) {
		PIB_DropImage(data.bottom);
		data.bottom = 0;
	}
	if (data.top) {
		PIB_DropImage(data.top);
		data.top = 0;
	}
	if (data.footer) {
		PIB_DropImage(data.footer);
		data.footer = 0;
	}
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(FUN_004b9eb0) void FUN_004b9eb0(GuiState &state)
{
	int player = GetCurrentCanvas();
	audioVisualPlayer_t &data = players[player];
	switch (data.state) {
	case 1:
		data.state = 0;
		break;
	case 2:
		ExitState(state);
		break;
	case 0:
		MenuAudioVisual_HandleInput();
		break;
	}
	if (scanAccepted && ++scanWait >= 15) {
		MenuAudioVisual_ActivateScanningMode(1);
		scanPending = 1;
		scanWait = 0;
		scanTimer = 0;
		sprintf(confirmScanText, msg_string(0x3263), 15);
		FUN_0049e790(GetCurrentCanvas(), confirmScanText, FUN_004bacd8, 3, 0, true, -1.0f, false);
		scanAccepted = 0;
	}
	if (scanPending) {
		if (++scanTimer >= 900) {
			GuiMain_PlaySound(4);
			GuiSupport_AbortDialog(player);
			scanPending = 0;
			MenuAudioVisual_ActivateScanningMode(0);
			scanActive = 0;
		} else {
			int seconds = (900 - scanTimer) / 60 + 1;
			sprintf(confirmScanText, msg_string(0x3263), seconds);
		}
	}
}

extern "C" GAME_SECTION(MenuAudioVisual_CMDSound) void MenuAudioVisual_CMDSound(void *arg)
{
	if (arg) {
		bootSettings.Stereo = !bootSettings.Stereo;
		snd_SetPlaybackMode(!bootSettings.Stereo);
		GuiMain_PlaySound(16);
	}
	int id = Element(&screen, options[0].value);
	SetText(id, soundText[bootSettings.Stereo]);
}

extern "C" GAME_SECTION(MenuAudioVisual_CMDSubtitles) void MenuAudioVisual_CMDSubtitles(void *arg)
{
	if (arg) {
		bootSettings.SubtitlesActive = !*(u8 *)&bootSettings.SubtitlesActive;
		GuiMain_PlaySound(16);
	}
	int id = Element(&screen, options[1].value);
	SetText(id, toggleText[(u8)bootSettings.SubtitlesActive]);
}

extern "C" GAME_SECTION(MenuAudioVisual_CMDMusicVolume) void MenuAudioVisual_CMDMusicVolume(void *arg)
{
	if (arg) {
		bootSettings.MusicVolume += (int)((int)arg * 102.4f);
		if (bootSettings.MusicVolume < 0 || bootSettings.MusicVolume > 1024)
			GuiMain_PlaySound(4);
		else
			GuiMain_PlaySound(17);
		bootSettings.MusicVolume = (bootSettings.MusicVolume <? 1024) >? 0;
	}
	int left = Element(&screen, 31);
	int right = Element(&screen, 32);
	GuiMain_FillTarget(left, right, bootSettings.MusicVolume * (1.0f / 1024.0f), 0.0f, 0);
}

extern "C" GAME_SECTION(MenuAudioVisual_CMDEffectsVolume) void MenuAudioVisual_CMDEffectsVolume(void *arg)
{
	if (arg) {
		bootSettings.EffectsVolume += (int)((int)arg * 102.4f);
		if (bootSettings.EffectsVolume < 0 || bootSettings.EffectsVolume > 1024)
			GuiMain_PlaySound(4);
		else
			GuiMain_PlaySound(17);
		bootSettings.EffectsVolume = (bootSettings.EffectsVolume <? 1024) >? 0;
	}
	int left = Element(&screen, 28);
	int right = Element(&screen, 29);
	GuiMain_FillTarget(left, right, bootSettings.EffectsVolume * (1.0f / 1024.0f), 0.0f, 0);
}

extern "C" GAME_SECTION(MenuAudioVisual_CMDWideScreen) void MenuAudioVisual_CMDWideScreen(void *arg)
{
	if (arg) {
		bootSettings.Wide = !*(u8 *)&bootSettings.Wide;
		GuiMain_PlaySound(16);
	}
	int id = Element(&screen, options[5].value);
	SetText(id, toggleText[(u8)bootSettings.Wide]);
}

extern "C" GAME_SECTION(MenuAudioVisual_CMDProgressiveScan) void MenuAudioVisual_CMDProgressiveScan(void *arg)
{
	if (arg) {
		if (!progressiveScan) {
			GuiMain_PlaySound(7);
			sprintf(scanMessage, msg_string(0x50a), 15);
			FUN_0049e790(GetCurrentCanvas(), scanMessage, FUN_004bac90, 3, 0, false, -1.0f, false);
		} else {
			MenuAudioVisual_ActivateScanningMode(0);
			GuiMain_PlaySound(16);
		}
	}
	int id = Element(&screen, options[6].value);
	SetText(id, toggleText[progressiveScan]);
}

extern "C" GAME_SECTION(MenuAudioVisual_CMDHelpText) void MenuAudioVisual_CMDHelpText(void *arg)
{
	if (arg) {
		bootSettings.HelpTextOn = !*(u8 *)&bootSettings.HelpTextOn;
		GuiMain_PlaySound(16);
	}
	int id = Element(&screen, options[7].value);
	SetText(id, toggleText[(u8)bootSettings.HelpTextOn]);
}

extern "C" GAME_SECTION(MenuAudioVisual_CMDVOVolume) void MenuAudioVisual_CMDVOVolume(void *arg)
{
	if (arg) {
		bootSettings.VoVolume += (int)((int)arg * 102.4f);
		if (bootSettings.VoVolume < 0 || bootSettings.VoVolume > 1024)
			GuiMain_PlaySound(4);
		else
			GuiMain_PlaySound(17);
		bootSettings.VoVolume = (bootSettings.VoVolume <? 1024) >? 0;
	}
	int left = Element(&screen, 25);
	int right = Element(&screen, 26);
	GuiMain_FillTarget(left, right, bootSettings.VoVolume * (1.0f / 1024.0f), 0.0f, 0);
}

extern "C" GAME_SECTION(MenuAudioVisual_ValidOption) u8 MenuAudioVisual_ValidOption(int cursor)
{
	return options[cursor].enabled;
}

extern "C" GAME_SECTION(MenuAudioVisual_DeselectOption) void MenuAudioVisual_DeselectOption()
{
	int cursor = players[GetCurrentCanvas()].cursor;
	u32 color = options[cursor].enabled ? 0x80808080 : 0x80404040;
	SetColor(Element(&screen, options[cursor].label), color);
	SetColor(Element(&screen, options[cursor].value), color);
}

extern "C" GAME_SECTION(MenuAudioVisual_SelectOption) void MenuAudioVisual_SelectOption()
{
	int player = GetCurrentCanvas();
	int cursor = players[player].cursor;
	GuiSupport_SetCursorTarget___dupe2(player, 0, Element(&screen, options[cursor].frame), false);
	SetColor(Element(&screen, options[cursor].label), 0x80d0d0d0);
	SetColor(Element(&screen, options[cursor].value), 0x80d0d0d0);
}

extern "C" GAME_SECTION(MenuAudioVisual_ChangeOption) void MenuAudioVisual_ChangeOption(bool prev)
{
	audioVisualPlayer_t &data = players[GetCurrentCanvas()];
	if (changeOption(data.cursor, 8, prev, MenuAudioVisual_DeselectOption, MenuAudioVisual_SelectOption, MenuAudioVisual_ValidOption)) {
		sound_CorePlay(0, 0, 0);
		sound_Update();
	}
}

extern "C" GAME_SECTION(MenuAudioVisual_ChangeValue) void MenuAudioVisual_ChangeValue(bool prev)
{
	int player = GetCurrentCanvas();
	audioVisualPlayer_t &data = players[player];
	void *arg = (void *)(prev ? 0xffffffff : 1);
	void (*command)(void *) = options[data.cursor].command;
	command(arg);
}

extern "C" GAME_SECTION(MenuAudioVisual_HandleInput) void MenuAudioVisual_HandleInput()
{
	if (scanActive)
		return;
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
		MenuAudioVisual_ChangeValue(prev);
		break;
	case 5:
		prev = true;
		// Fall through.
	case 6:
		MenuAudioVisual_ChangeOption(prev);
		break;
	case 13:
		MenuAudioVisual_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuAudioVisual_SystemCancel) void MenuAudioVisual_SystemCancel()
{
	GuiMain_SetMainMenuSoundFlag();
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuAudioVisual_CreateWidgets) void MenuAudioVisual_CreateWidgets()
{
	Create___dupe3(&screen, 37, -1);
	SetCanvasLayer(15, screen);
	register int id __asm__("$16");
	id = Element(&screen, options[0].label);
	SetText(id, msg_string(0x2347));
	id = Element(&screen, options[1].label);
	SetText(id, msg_string(0x2348));
	id = Element(&screen, options[2].label);
	SetText(id, msg_string(0x2349));
	id = Element(&screen, options[3].label);
	SetText(id, msg_string(0x234a));
	id = Element(&screen, options[4].label);
	SetText(id, msg_string(0x3503));
	id = Element(&screen, options[5].label);
	SetText(id, msg_string(0x234b));
	id = Element(&screen, options[6].label);
	SetText(id, msg_string(0x234c));
	id = Element(&screen, options[7].label);
	SetText(id, msg_string(0x234d));
	u32 dark = GuiMain_GetTeamColor(1, 0);
	u32 light = GuiMain_GetTeamColor(1, 2);
	SetVertexColors(Element(&screen, 32), light, dark, light, dark);
	SetVertexColors(Element(&screen, 29), light, dark, light, dark);
	SetVertexColors(Element(&screen, 26), light, dark, light, dark);
	{
		char *hint = controlHint;
		const char *format = hintFormat;
		char *first = msg_string(0x234f);
		char *second = msg_string(0x2350);
		sprintf(hint, format, first, second);
		SetText(Element(&screen, 19), hint);
	}
	int caption = Element(&screen, 20);
	SetText(caption, msg_string(0x2f25));
	strcpy(toggleText[0], msg_string(0x176));
	strcpy(toggleText[1], msg_string(0x175));
	strcpy(soundText[0], msg_string(0x236));
	strcpy(soundText[1], msg_string(0x237));
}

extern "C" GAME_SECTION(MenuAudioVisual_ClearWidgets) void MenuAudioVisual_ClearWidgets()
{
	ClearCanvasLayer(15);
}

extern "C" GAME_SECTION(FUN_004bac90) void FUN_004bac90(void *arg)
{
	if (arg) {
		scanAccepted = 1;
		GuiMain_PlaySound(14);
		scanActive = 1;
	} else {
		GuiMain_PlaySound(12);
		scanActive = 0;
	}
}

extern "C" GAME_SECTION(FUN_004bacd8) void FUN_004bacd8(void *arg)
{
	if (!arg) {
		GuiMain_PlaySound(4);
		MenuAudioVisual_ActivateScanningMode(0);
	} else {
		GuiMain_PlaySound(11);
	}
	scanActive = 0;
	scanPending = 0;
	int id = Element(&screen, options[6].value);
	SetText(id, toggleText[progressiveScan]);
}

extern "C" GAME_SECTION(MenuAudioVisual_ActivateScanningMode) void MenuAudioVisual_ActivateScanningMode(u32 mode)
{
	progressiveScan = mode;
	VU1_syncChain(1);
	SetVideoMode();
	SetPalMode(0);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004BAD88,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
