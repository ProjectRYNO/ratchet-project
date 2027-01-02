#include "common.h"
#include "game_section.h"
#include "menucallbacks.h"

#include "types.h"
#include "../../wad.h"

#include "projectgui/imagebuffer.h"

typedef struct controlViewData {
	/* 0x00 */ int state;
	/* 0x04 */ int gameMode;
	/* 0x08 */ int cameraMode;
	/* 0x0c */ DataSourceImageBuffer *image;
} controlViewData_t;

extern HANDLE_ID controlPanel __asm__("MenuControlView_Screen");
extern controlViewData_t viewPlayers[1] __asm__("D_2217B8") GAME_GP_DATA;
int gameModeNames[3] __asm__("D_21F8A0") GAME_GP_DATA = {};
int cameraModeNames[2] __asm__("D_21F8B0") GAME_GP_DATA = {};
extern u32 controlLabels[3][13] __asm__("D_3D9488");
extern float labelPositions[13][2] __asm__("D_3D1E00");
extern wadinfo g_wad __asm__("D_001C2040");
// The EE Panel stores only its handle.
#define CONTROL_VIEW_PANEL ((Panel *)&controlPanel)
void Panel_SetID(Panel *) __asm__("SetID");
HANDLE_ID Panel_Element(Panel *, int) __asm__("Element");
char *msg_string(int) __asm__("msg_string");

extern "C" {
	void FastMemSet(void *, int, int);
	DataSourceImageBuffer *PIB_GetImage(fileblock *, int);
	void PIB_DropImage(DataSourceImageBuffer *);
	void GuiSupport_AttachFrame(int, int, int);
	void GuiSupport_DetachFrame(int, int, int);
	void GuiSupport_SetFrameTarget___dupe2(int, int, int);
	void GuiSupport_ShowFrames(int, int);
	void GuiSupport_ShowCursors(int, int);
	void GuiMenu_StartNextScreen(int);
	int GuiMain_GetMenuCommand(int);
	void MenuControlView_CreateWidgets();
	void MenuControlView_ClearWidgets();
	void MenuControlView_UpdateControlMap();
	void MenuControlView_HandleInput();
}

extern "C" {
	void Init___dupe15(GuiState &);
	void Deinit___dupe14(GuiState &);
	void Update___dupe76(GuiState &);
	extern GuiState menuControlViewState0 __asm__("D_0030A1A0");
	int menuControlViewState0Ready __asm__("D_22179C") GAME_GP_DATA = 0;
	extern GuiState menuControlViewState1 __asm__("D_0030A1B8");
	int menuControlViewState1Ready __asm__("D_2217A0") GAME_GP_DATA = 0;
	extern GuiState menuControlViewState2 __asm__("D_0030A1D0");
	int menuControlViewState2Ready __asm__("D_2217A4") GAME_GP_DATA = 0;
	extern GuiState menuControlViewState3 __asm__("D_0030A1E8");
	int menuControlViewState3Ready __asm__("D_2217A8") GAME_GP_DATA = 0;
	extern GuiState *menuControlViewStateTable[4] __asm__("D_21F890");
}

extern "C" GAME_SECTION(GetMenuControlViewState) GuiState &GetMenuControlViewState(int index)
{
	if (!menuControlViewState0Ready) {
		initScreenState(&menuControlViewState0, Init___dupe15, Deinit___dupe14, Update___dupe76, 0, 0);
		register int ready __asm__("$3") = 1;
		menuControlViewState0Ready = ready;
	}
	if (!menuControlViewState1Ready) {
		initScreenState(&menuControlViewState1, Init___dupe15, Deinit___dupe14, Update___dupe76, 0, 0);
		register int ready __asm__("$3") = 1;
		menuControlViewState1Ready = ready;
	}
	if (!menuControlViewState2Ready) {
		initScreenState(&menuControlViewState2, Init___dupe15, Deinit___dupe14, Update___dupe76, 0, 0);
		register int ready __asm__("$3") = 1;
		menuControlViewState2Ready = ready;
	}
	if (!menuControlViewState3Ready) {
		initScreenState(&menuControlViewState3, Init___dupe15, Deinit___dupe14, Update___dupe76, 0, 0);
		register int ready __asm__("$3") = 1;
		menuControlViewState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuControlViewStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(MenuControlView_Init) void MenuControlView_Init()
{
	FastMemSet(viewPlayers, 0, sizeof(viewPlayers[0]));
	for (int i = 0; i < 1; ++i) {
		viewPlayers[i].gameMode = 1;
		viewPlayers[i].cameraMode = 0;
	}
}

extern "C" GAME_SECTION(MenuControlView_Start) void MenuControlView_Start(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuControlViewState(player));
	StartThread___dupe3(GetMenuControlViewState(player));
	SetCurrentCanvas(previous);
	GuiMain_PlaySound(11);
}

extern "C" GAME_SECTION(MenuControlView_Stop) void MenuControlView_Stop(int player)
{
	viewPlayers[player].state = 2;
	GuiMain_PlaySound(12);
}

extern "C" GAME_SECTION(Init___dupe15) void Init___dupe15(GuiState &)
{
	int player = GetCurrentCanvas();
	controlViewData_t &data = viewPlayers[player];
	MenuControlView_CreateWidgets();
	MenuControlView_UpdateControlMap();
	data.state = 1;
	data.image = PIB_GetImage(&g_wad.hud.gui_plates[1], -1);
	SetTexture(Panel_Element(CONTROL_VIEW_PANEL, 1), 1);
	SetRectangleDataSource(Panel_Element(CONTROL_VIEW_PANEL, 1), *data.image);
	GuiSupport_AttachFrame(player, 0, controlPanel);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Panel_Element(CONTROL_VIEW_PANEL, 1));
	GuiSupport_ShowFrames(player, 1);
	GuiSupport_ShowCursors(player, 0);
}

extern "C" GAME_SECTION(Deinit___dupe14) void Deinit___dupe14(GuiState &)
{
	int player = GetCurrentCanvas();
	controlViewData_t &data = viewPlayers[player];
	GuiSupport_DetachFrame(player, 0, controlPanel);
	MenuControlView_ClearWidgets();
	if (data.image) {
		PIB_DropImage(data.image);
		data.image = 0;
	}
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(Update___dupe76) void Update___dupe76(GuiState &state)
{
	int player = GetCurrentCanvas();
	controlViewData_t &data = viewPlayers[player];
	switch (data.state) {
	case 1:
		data.state = 0;
		break;
	case 2:
		ExitState(&state);
		break;
	case 0:
		MenuControlView_HandleInput();
		break;
	}
}

extern "C" GAME_SECTION(MenuControlView_UpdateControlMap) void MenuControlView_UpdateControlMap()
{
	int player = GetCurrentCanvas();
	controlViewData_t &data = viewPlayers[player];
	SetText(Panel_Element(CONTROL_VIEW_PANEL, 100), msg_string(gameModeNames[data.gameMode]));
	for (int i = 0; i < 13; ++i)
		SetText(Panel_Element(CONTROL_VIEW_PANEL, 180 + i), msg_string(controlLabels[data.gameMode][i]));
	SetText(Panel_Element(CONTROL_VIEW_PANEL, 182), msg_string(cameraModeNames[data.cameraMode]));
}

extern "C" GAME_SECTION(MenuControlView_HandleInput) void MenuControlView_HandleInput()
{
	switch (GuiMain_GetMenuCommand(6)) {
	case 1:
	case 13:
		GuiMenu_PopScreen(GetCurrentCanvas());
		break;
	}
}

extern "C" GAME_SECTION(MenuControlView_CreateLabels) void MenuControlView_CreateLabels()
{
	for (int i = 0; i < 13; ++i) {
		HANDLE_ID id = Panel_Element(CONTROL_VIEW_PANEL, 180 + i);
		Create_WidgetText(id);
		SetPosition(id, labelPositions[i][0], labelPositions[i][1]);
		SetScale(id, 0.8f, 0.8f);
		SetDropShadow(id, true);
		SetVisibility(id, true);
		SetAlignmentFlags(id, i < 5 ? 2 : 1, 3);
		SetColor(id, 0x80d0d0d0);
		AddFrameToContainer(controlPanel, id);
	}
}

extern "C" GAME_SECTION(MenuControlView_CreateWidgets) void MenuControlView_CreateWidgets()
{
	Panel_SetID(CONTROL_VIEW_PANEL);
	CreateFrameContainer(controlPanel);
	Create_WidgetRectangle(Panel_Element(CONTROL_VIEW_PANEL, 1));
	SetPosition(Panel_Element(CONTROL_VIEW_PANEL, 1), 0.5f, 0.39f);
	SetScale(Panel_Element(CONTROL_VIEW_PANEL, 1), 0.9f, 0.48f);
	HANDLE_ID parent = controlPanel;
	AddFrameToContainer(parent, Panel_Element(CONTROL_VIEW_PANEL, 1));
	Create_WidgetText(Panel_Element(CONTROL_VIEW_PANEL, 100));
	SetPosition(Panel_Element(CONTROL_VIEW_PANEL, 100), 0.5f, 0.18f);
	SetScale(Panel_Element(CONTROL_VIEW_PANEL, 100), 1.2f, 1.2f);
	SetDropShadow(Panel_Element(CONTROL_VIEW_PANEL, 100), true);
	SetColor(Panel_Element(CONTROL_VIEW_PANEL, 100), 0x80d0d0d0);
	SetAlignmentFlags(Panel_Element(CONTROL_VIEW_PANEL, 100), 3, 3);
	SetText(Panel_Element(CONTROL_VIEW_PANEL, 100), 0);
	parent = controlPanel;
	AddFrameToContainer(parent, Panel_Element(CONTROL_VIEW_PANEL, 100));
	Create_WidgetText(Panel_Element(CONTROL_VIEW_PANEL, 19));
	SetPosition(Panel_Element(CONTROL_VIEW_PANEL, 19), 0.5f, 0.6f);
	SetScale(Panel_Element(CONTROL_VIEW_PANEL, 19), 1.0f, 1.0f);
	SetDropShadow(Panel_Element(CONTROL_VIEW_PANEL, 19), true);
	SetColor(Panel_Element(CONTROL_VIEW_PANEL, 19), 0x80d0d0d0);
	SetAlignmentFlags(Panel_Element(CONTROL_VIEW_PANEL, 19), 3, 3);
	SetText(Panel_Element(CONTROL_VIEW_PANEL, 19), msg_string(0x2f12));
	parent = controlPanel;
	AddFrameToContainer(parent, Panel_Element(CONTROL_VIEW_PANEL, 19));
	MenuControlView_CreateLabels();
	SetCanvasLayer(15, controlPanel);
}

extern "C" GAME_SECTION(MenuControlView_ClearWidgets) void MenuControlView_ClearWidgets()
{
	ClearCanvasLayer(15);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004B99C8,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
