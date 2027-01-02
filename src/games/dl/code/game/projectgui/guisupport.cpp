#include "common.h"
#include "game_section.h"
#include "projectgui/screenstate.h"
#include "types.h"
#include "ige/core/core.h"
#include "ige/frames/frames.h"
#include "ige/facadeapi/facadeApi.h"

#include "imagebuffer.h"
#include "../wad.h"

extern wadinfo g_wad __asm__("D_001C2040");
extern "C" DataSourceImageBuffer *PIB_GetImage(fileblock *, int);
typedef void (*CommandCB_f)(void *);

struct MenuButton_s { // 0xc
	/* 0x0 */ u8 bEnabled;
	/* 0x4 */ char *zText;
	/* 0x8 */ CommandCB_f fcCommand;
};

struct GuiSupport_Box_s { // 0x24
	/* 0x00 */ float fLerp;
	/* 0x04 */ float fDX;
	/* 0x08 */ float fDY;
	/* 0x0c */ float fDW;
	/* 0x10 */ float fDH;
	/* 0x14 */ float fX;
	/* 0x18 */ float fY;
	/* 0x1c */ float fW;
	/* 0x20 */ float fH;
};

struct GuiSupport_Cursor_s : /* 0x00 */ GuiSupport_Box_s { // 0x34
	/* 0x24 */ u8 bShown;
	/* 0x28 */ float fShown;
	/* 0x2c */ u8 bActive;
	/* 0x30 */ float fActive;
};

struct GuiSupport_Frame_s : /* 0x00 */ GuiSupport_Box_s { // 0x3c
	/* 0x24 */ u8 bShowUL;
	/* 0x28 */ float fShowUL;
	/* 0x2c */ u8 bShowLR;
	/* 0x30 */ float fShowLR;
	/* 0x34 */ u8 bShown;
	/* 0x38 */ float fShown;
};

struct GuiSupport_DFrame_s : /* 0x00 */ GuiSupport_Box_s { // 0x30
	/* 0x24 */ u8 bShown;
	/* 0x28 */ float fShown;
	/* 0x2c */ int iFlash;
};

struct GuiSupport_Dialog_s { // 0x34
	/* 0x00 */ u8 bShown;
	/* 0x04 */ float fShown;
	/* 0x08 */ int iCursor;
	/* 0x0c */ int iFrame;
	/* 0x10 */ int iButtons;
	/* 0x14 */ int iSelection;
	/* 0x18 */ CommandCB_f fcCommand;
	/* 0x1c */ u8 bIgnoreInput;
	/* 0x20 */ char *zText;
	/* 0x24 */ char *zButtonText[3];
	/* 0x30 */ u8 bAlternateConfirm;
};

struct GuiSupport_Menu_s : /* 0x00 */ GuiSupport_Box_s { // 0x54
	/* 0x24 */ u8 bShown;
	/* 0x28 */ float fShown;
	/* 0x2c */ int iCursor;
	/* 0x30 */ int iButtons;
	/* 0x34 */ int iDisplayButtons;
	/* 0x38 */ float fButtonLerp;
	/* 0x3c */ MenuButton_s *vButtons;
	/* 0x40 */ CommandCB_f fcClose;
	/* 0x44 */ u8 bHeader;
	/* 0x48 */ float fHeader;
	/* 0x4c */ char *zTitle;
	/* 0x50 */ DataSourceImageBuffer *pDSImage;
};

struct GuiSupport_CommonData_s { // 0x1b0
	/* 0x000 */ u8 bUber;
	/* 0x004 */ GuiSupport_Cursor_s vCursors[4];
	/* 0x0d4 */ GuiSupport_Frame_s vFrames[2];
	/* 0x14c */ GuiSupport_Dialog_s sDialog;
	/* 0x180 */ GuiSupport_DFrame_s vDFrames[1];
};

struct GuiSupport_PlayerData_s { // 0x200
	/* 0x000 */ GuiSupport_Cursor_s vCursors[4];
	/* 0x0d0 */ GuiSupport_Frame_s vFrames[2];
	/* 0x148 */ GuiSupport_Dialog_s sDialog;
	/* 0x17c */ GuiSupport_Menu_s sMenu;
	/* 0x1d0 */ GuiSupport_DFrame_s vDFrames[1];
};

extern GuiSupport_CommonData_s common __asm__("GuiSupport_CommonData");
extern GuiSupport_PlayerData_s players[4] __asm__("D_003070D8");
extern "C" void *GetDigeRam(void);
bool CreateScreen(void *, int, int, bool, bool, HANDLE_ID) __asm__("CreateScreen");
extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");
extern "C" {
u32 GuiMain_GetTeamColor(int team, int variant);
float SlideDelt(float &, float, float, float);
float SubLerp(float, float, float);
void GuiMain_GetCanvasOffsets(int, float &, float &);
float GuiSupport_TransTo(float &fVal, int bState);
void SetTarget(GuiSupport_Box_s *box, float x, float y, float w, float h, bool bAnim);
void GetLoc(GuiSupport_Box_s *box, float &x, float &y, float &w, float &h);
bool Update___dupe58(GuiSupport_Box_s *box);
void GuiSupport_Init(void);
void GuiSupport_Start(void);
void GuiSupport_Stop(void);
void GuiSupport_UpdateCursors(void);
void GuiSupport_UpdateCursorWidgets(int iPlayer, int iCursor);
void GuiSupport_SetCursorTarget(int iPlayer, int iCursor, float fX, float fY, float fW, float fH, int bUber);
void GuiSupport_SetCursorTarget___dupe2(int iPlayer, int iCursor, int iTarget, bool bUber);
void GuiSupport_ShowCursor(int iPlayer, int iCursor);
void GuiSupport_HideCursor(int iPlayer, int iCursor);
void GuiSupport_ShowCursors(int iPlayer, int iNumber);
void GuiSupport_ActivateCursor(int iPlayer, int iCursor, bool bActive);
void GuiSupport_DeactivateCursor(int iPlayer, int iCursor);
void GuiSupport_UberifyCursors(void);
void GuiSupport_UnuberifyCursors(void);
void GuiSupport_AttachCursor(int iPlayer, int iCursor, int iContainer, int iAfter, bool bUber);
void GuiSupport_DetachCursor(int iPlayer, int iCursor, int iContainer, bool bUber);
void GuiSupport_CreatePlayerCursors(int iCon, int iPlayer);
void GuiSupport_UpdateFrames(void);
void GuiSupport_UpdateFrameWidgets(int iPlayer, int iFrame);
void GuiSupport_SetFrameTarget(int iPlayer, int iFrame, float fCenterX, float fCenterY, float fW, float fH);
void GuiSupport_SetFrameTarget___dupe2(int iPlayer, int iFrame, int iTarget);
void GuiSupport_ShowFrame(int iPlayer, int iFrame);
void GuiSupport_HideFrame(int iPlayer, int iFrame);
void GuiSupport_ShowFrames(int iPlayer, int iNumber);
void GuiSupport_ShowFrameCorners(int iPlayer, int iFrame, bool bUL, bool bLR);
void GuiSupport_HideFrameCorners(int iPlayer, int iFrame, bool bUL, bool bLR);
void GuiSupport_AttachFrame(int iPlayer, int iFrame, int iContainer);
void GuiSupport_DetachFrame(int iPlayer, int iFrame, int iContainer);
void GuiSupport_CreatePlayerFrames(int iCon, int iPlayer);
void GuiSupport_UpdateDFrames(void);
void GuiSupport_UpdateDFrameWidgets(int iPlayer, int iDFrame);
void GuiSupport_SetDFrameTarget(int iPlayer, int iDFrame, float fCenterX, float fCenterY, float fW, float fH);
void GuiSupport_SetDFrameTarget___dupe2(int iPlayer, int iDFrame, int iTarget);
void GuiSupport_ShowDFrame(int iPlayer, int iDFrame);
void GuiSupport_HideDFrame(int iPlayer, int iDFrame);
void GuiSupport_ShowDFrames(int iPlayer, int iNumber);
void GuiSupport_AttachDFrame(int iPlayer, int iDFrame, int iContainer);
void GuiSupport_DetachDFrame(int iPlayer, int iDFrame, int iContainer);
void GuiSupport_CreatePlayerDFrames(int iCon, int iPlayer);
void GuiSupport_UpdateDialogs(void);
void GuiSupport_HandleDialogInput(int iPlayer);
void GuiSupport_MakeSelection(int iPlayer);
void GuiSupport_UpdateDialogWidgets(int iPlayer);
void GuiSupport_DeselectButton(int iPlayer, int iButton);
void GuiSupport_SelectButton(int iPlayer, int iButton);
void GuiSupport_ClearButtons(int iPlayer);
void GuiSupport_AddButton(int iPlayer, char *zStr);
void FUN_0049e790(int iPlayer, char *zMsg, CommandCB_f fcCMD, int iMode, int iSelected, bool bAlternateConfirm, float fForcedHeight, bool bReinit);
void GuiSupport_AbortDialog(int iPlayer);
u8 GuiSupport_IsDialogShown(int iPlayer);
u8 GuiSupport_DialogIgnoringInput(int iPlayer);
void FUN_0049f040(int iCon, int iPlayer);
void GuiSupport_ShowMenu(int iPlayer, CommandCB_f fcClose);
void GuiSupport_CloseMenu(int iPlayer);
void GuiSupport_UpdateMenus(void);
void GuiSupport_SetMenuTarget(int iPlayer, float fX, float fY, float fButtonW, float fButtonH);
void GuiSupport_GetMenuRect(int iPlayer, float &fX, float &fY, float &fW, float &fH);
void GuiSupport_GetMenuButtonRect(int iPlayer, int iButton, float &fX, float &fY, float &fW, float &fH);
void GuiSupport_HandleMenuInput(int iPlayer);
u8 GuiSupport_ValidMenu(int iCursor);
void GuiSupport_SelectMenu(void);
void GuiSupport_DeselectMenu(void);
void GuiSupport_ChangeMenu(bool bPrev);
void GuiSupport_UpdateMenuWidgets(int iPlayer);
void GuiSupport_SetMenuButtons(int iPlayer, int iButtons, MenuButton_s *vButtons);
void GuiSupport_SetMenuTitle(int iPlayer, char *zTitle);
void GuiSupport_SetMenuHeader(int iPlayer, bool bShow);
void GuiSupport_SetMenuCursor(int iPlayer, int iCursor);
int GuiSupport_GetMenuCursor(int iPlayer);
void GuiSupport_CreatePlayerMenus(int iCon, int iPlayer);
void GuiSupport_CreateWidgets(void);
void GuiSupport_ClearWidgets(void);
}

static inline int cursorWidget(int player, int widget)
{
	return player * 64 + widget;
}

static inline int frameWidget(int player, int widget)
{
	return player * 4096 + widget;
}

#include "../guber/Hero.h"
extern "C" void PIB_DropImage(DataSourceImageBuffer *);
extern "C" void SetTexture2(int, int);
float menuTransTo(float &, u8) __asm__("GuiMain_TransTo");
extern "C" short sound_CorePlay(u32, u32, MobyInstance *);
bool changeMenuSelection(int &, int, bool, void (*)(), void (*)(), u8 (*)(int)) __asm__("GuiMain_ChangeSelection");

extern "C" {
	extern int g_gameType;
	extern int g_gameRules;
	Hero *GB_GetLocalHeroFromSlot(int);
	void GuiMain_NoInput(int, int, int);
	int GuiMain_GetMenuCommand(int);
	int sound_Update();
	bool GuiMain_CursorPrev(int &, int, bool (*)(int));
	bool GuiMain_CursorNext(int &, int, bool (*)(int));
	void GuiMain_PlaySound(int);
}

float dialogTransTo(float &, u8) __asm__("GuiSupport_TransTo");
bool setDialogVisibility(HANDLE_ID, u8) __asm__("SetVisibility");

static inline int dialogWidget(int player, int widget)
{
	return player * 64 + widget;
}

extern "C" {
	void CommonInit(GuiState &);
	void CommonDeinit(GuiState &);
	void CommonUpdate(GuiState &);
	extern GuiState guiSupportState __asm__("D_00306EB0");
	int guiSupportStateReady __asm__("D_2215A8") GAME_GP_DATA = 0;
	void Init___dupe3(GuiState &);
	void Deinit___dupe3(GuiState &);
	void Update___dupe59(GuiState &);
	extern GuiState guiSupportState___dupe20 __asm__("D_00306EC8");
	int guiSupportState___dupe20Ready __asm__("D_2215AC") GAME_GP_DATA = 0;
	extern GuiState guiSupportState___dupe21 __asm__("D_00306EE0");
	int guiSupportState___dupe21Ready __asm__("D_2215B0") GAME_GP_DATA = 0;
	extern GuiState guiSupportState___dupe22 __asm__("D_00306EF8");
	int guiSupportState___dupe22Ready __asm__("D_2215B4") GAME_GP_DATA = 0;
	extern GuiState guiSupportState___dupe23 __asm__("D_00306F10");
	int guiSupportState___dupe23Ready __asm__("D_2215B8") GAME_GP_DATA = 0;
	extern GuiState *guiSupportState___dupe2Table[4] __asm__("D_21F640");
}

extern "C" GAME_SECTION(GetGuiSupportState) GuiState &GetGuiSupportState()
{
	if (!guiSupportStateReady) {
		initScreenState(&guiSupportState, CommonInit, CommonDeinit, CommonUpdate, 0, 0);
		register int ready __asm__("$3") = 1;
		guiSupportStateReady = ready;
	}
	return guiSupportState;
}

extern "C" GAME_SECTION(GetGuiSupportState___dupe2) GuiState &GetGuiSupportState___dupe2(int index)
{
	if (!guiSupportState___dupe20Ready) {
		initScreenState(&guiSupportState___dupe20, Init___dupe3, Deinit___dupe3, Update___dupe59, 0, 0);
		register int ready __asm__("$3") = 1;
		guiSupportState___dupe20Ready = ready;
	}
	if (!guiSupportState___dupe21Ready) {
		initScreenState(&guiSupportState___dupe21, Init___dupe3, Deinit___dupe3, Update___dupe59, 0, 0);
		register int ready __asm__("$3") = 1;
		guiSupportState___dupe21Ready = ready;
	}
	if (!guiSupportState___dupe22Ready) {
		initScreenState(&guiSupportState___dupe22, Init___dupe3, Deinit___dupe3, Update___dupe59, 0, 0);
		register int ready __asm__("$3") = 1;
		guiSupportState___dupe22Ready = ready;
	}
	if (!guiSupportState___dupe23Ready) {
		initScreenState(&guiSupportState___dupe23, Init___dupe3, Deinit___dupe3, Update___dupe59, 0, 0);
		register int ready __asm__("$3") = 1;
		guiSupportState___dupe23Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, guiSupportState___dupe2Table, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(GuiSupport_TransTo) float GuiSupport_TransTo(float &fVal, int bState)
{
	return SlideDelt(fVal, bState, 0.3f, 0.03f);
}

extern "C" GAME_SECTION(SetTarget) void SetTarget(GuiSupport_Box_s *box, float x, float y, float w, float h, bool bAnim)
{
	if (bAnim) {
		box->fDX = x - box->fX;
		box->fDY = y - box->fY;
		box->fDW = w - box->fW;
		box->fDH = h - box->fH;
		box->fLerp = 1.0f;
	} else {
		box->fDX = 0.0f;
		box->fDY = 0.0f;
		box->fDW = 0.0f;
		box->fDH = 0.0f;
		box->fLerp = 0.0f;
	}
	box->fX = x;
	box->fY = y;
	box->fW = w;
	box->fH = h;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_0049B5D8,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

extern "C" GAME_SECTION(GetLoc) void GetLoc(GuiSupport_Box_s *box, float &x, float &y, float &w, float &h)
{
	x = box->fX - box->fDX * box->fLerp;
	y = box->fY - box->fDY * box->fLerp;
	w = box->fW - box->fDW * box->fLerp;
	h = box->fH - box->fDH * box->fLerp;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_0049B648,
	"\tswc1 $f1, 0x0($8)\n"
	"\tnop\n");

extern "C" GAME_SECTION(Update___dupe58) bool Update___dupe58(GuiSupport_Box_s *box)
{
	return GuiSupport_TransTo(box->fLerp, false) != 0.0f;
}

extern "C" GAME_SECTION(GuiSupport_Init) void GuiSupport_Init(void)
{
	FastMemSet(&common, 0, sizeof(common));
	FastMemSet(players, 0, sizeof(players));
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 2; ++j) {
			players[i].vFrames[j].bShowUL = true;
			players[i].vFrames[j].bShowLR = true;
		}
	}
	for (int j = 0; j < 2; ++j) {
		common.vFrames[j].bShowUL = true;
		common.vFrames[j].bShowLR = true;
	}
}

extern "C" GAME_SECTION(GuiSupport_Start) void GuiSupport_Start(void)
{
	int iTmp = GetCurrentCanvas();
	for (int i = 0; i < *gNumLocalHeroes; ++i) {
		SetCurrentCanvas(i);
		ResetState(&GetGuiSupportState___dupe2(i));
		StartThread(GetGuiSupportState___dupe2(i));
	}
	SetCurrentCanvas(4);
	ResetState(&GetGuiSupportState());
	StartThread(GetGuiSupportState());
	SetCurrentCanvas(iTmp);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_0049B800,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(CommonInit) void CommonInit(GuiState &rThis)
{
	CreateFrameContainer(0x100000);
	GuiSupport_CreatePlayerCursors(0x100000, 4);
	SetCanvasLayer(21, 0x100000);
	CreateFrameContainer(0x110000);
	GuiSupport_CreatePlayerFrames(0x110000, 4);
	SetCanvasLayer(14, 0x110000);
	CreateFrameContainer(0x130000);
	FUN_0049f040(0x130000, 4);
	SetCanvasLayer(20, 0x130000);
	CreateFrameContainer(0x120000);
	GuiSupport_CreatePlayerDFrames(0x120000, 4);
	SetCanvasLayer(19, 0x120000);
}

extern "C" GAME_SECTION(CommonDeinit) void CommonDeinit(GuiState &rThis)
{
}

extern "C" GAME_SECTION(CommonUpdate) void CommonUpdate(GuiState &rThis)
{
	GuiSupport_UpdateCursors();
	GuiSupport_UpdateFrames();
	GuiSupport_UpdateDialogs();
	GuiSupport_UpdateDFrames();
}

extern "C" GAME_SECTION(Init___dupe3) void Init___dupe3(GuiState &rThis)
{
	GuiSupport_CreateWidgets();
}

extern "C" GAME_SECTION(Deinit___dupe3) void Deinit___dupe3(GuiState &rThis)
{
	GuiSupport_ClearWidgets();
}

extern "C" GAME_SECTION(Update___dupe59) void Update___dupe59(GuiState &rThis)
{
	GuiSupport_UpdateFrames();
	GuiSupport_UpdateDFrames();
	GuiSupport_UpdateCursors();
	GuiSupport_UpdateDialogs();
	GuiSupport_UpdateMenus();
}

extern "C" GAME_SECTION(GuiSupport_UpdateCursors) void GuiSupport_UpdateCursors(void)
{
	int iPlayer = GetCurrentCanvas();
	for (int iCursor = 0; iCursor < 4; ++iCursor) {
		GuiSupport_Cursor_s *p = iPlayer == 4 ? &common.vCursors[iCursor] : &players[iPlayer].vCursors[iCursor];
		if (p->fShown != 0.0f || p->bShown) {
			u8 changed = GuiSupport_TransTo(p->fLerp, true) != 0.0f;
			{
				int next = changed | (GuiSupport_TransTo(p->fShown, p->bShown) != 0.0f);
				changed = next != 0;
			}
			int result = (GuiSupport_TransTo(p->fActive, p->bActive) != 0.0f) | changed;
			if (result)
				GuiSupport_UpdateCursorWidgets(iPlayer, iCursor);
		}
	}
}

// D29: 317/323 words match retail (98.14%). GCC schedules the fDH load
// before loading 0.1f and exchanges their independent multiplies.
/* Not byte-exact yet: 6 instruction words differ. */
extern "C" GAME_SECTION(GuiSupport_UpdateCursorWidgets) void GuiSupport_UpdateCursorWidgets(int iPlayer, int iCursor)
{
	GuiSupport_Cursor_s *p = iPlayer == 4 ? &common.vCursors[iCursor] : &players[iPlayer].vCursors[iCursor];
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(common.bUber ? 4 : iPlayer);
	SetVisibility(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 1, p->fShown > 0.0f);
	if (p->fShown > 0.0f) {
		float x, y, w, h;
		float dx = p->fDX * p->fLerp;
		float dy = p->fDY * p->fLerp;
		float dw = p->fDW * p->fLerp;
		float dh = p->fDH * p->fLerp;
		x = p->fX + dx;
		y = p->fY + dy;
		float tempw = p->fW + dw;
		float temph = p->fH + dh;
		float expand = (1.0f - p->fShown) * 0.1f;
		float extraH = expand * 1.33333f;
		h = temph + extraH;
		w = tempw + expand;
		if (p->fActive > 0.0f) {
			float pad = p->fActive * 0.0f;
			w += pad;
			h += pad * 1.33333f;
			u32 border = ((u32)(int)(p->fShown * p->fActive * 128.0f) << 24) | 0xd0d0d0;
			SetVisibility(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 3, true);
			SetPosition(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 3, x, y);
			SetScale(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 3, w + 0.008f, h + 0.008f);
			SetColor(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 3, border);
			float dx = 0.01f - (1.0f - p->fActive) * 0.1f;
			float dy = dx * 1.33333f;
			u32 col = ((u32)(int)(p->fShown * p->fActive * 128.0f) << 24) | 0xd0d0d0;
			SetVisibility(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 4, true);
			SetPosition(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 4, x - w * 0.5f + dx, y - h * 0.5f + dy);
			SetColor(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 4, col);
			SetVisibility(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 5, true);
			SetPosition(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 5, x + w * 0.5f - dx, y + h * 0.5f - dy);
			SetColor(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 5, col);
		} else {
			SetVisibility(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 3, false);
			SetVisibility(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 4, false);
			SetVisibility(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 5, false);
		}
		u32 c0 = GuiMain_GetTeamColor(1, 0);
		c0 = ((u32)(int)((c0 >> 24) * (p->fShown * 0.75f)) << 24) | (c0 & 0xffffff);
		u32 c1 = GuiMain_GetTeamColor(1, 1);
		c1 = ((u32)(int)((c1 >> 24) * (p->fShown * 0.75f)) << 24) | (c1 & 0xffffff);
		u32 c2 = GuiMain_GetTeamColor(1, 2);
		c2 = ((u32)(int)((c2 >> 24) * (p->fShown * 0.75f)) << 24) | (c2 & 0xffffff);
		SetPosition(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 2, x, y);
		SetScale(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 2, w, h);
		SetColor(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 2, c0);
		SetVertexColors(cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 2, c2, c0, c0, c1);
	}
	SetCurrentCanvas(iTmp);
}

extern "C" GAME_SECTION(GuiSupport_SetCursorTarget) void GuiSupport_SetCursorTarget(int iPlayer, int iCursor, float fX, float fY, float fW, float fH, int bUber)
{
	GuiSupport_Cursor_s *p = iPlayer == 4 ? &common.vCursors[iCursor] : &players[iPlayer].vCursors[iCursor];
	if (bUber != common.bUber) {
		float x, y;
		GuiMain_GetCanvasOffsets(iPlayer, x, y);
		if (bUber) {
			fX -= x;
			fY -= y;
		} else if (common.bUber) {
			fX += x;
			fY += y;
		}
	}
	if (p->fShown > 0.0f) {
		p->fX += p->fDX;
		p->fY += p->fDY;
		p->fW += p->fDW;
		p->fH += p->fDH;
		p->fDX = fX - p->fX;
		p->fDY = fY - p->fY;
		p->fDW = fW - p->fW;
		p->fDH = fH - p->fH;
		p->fLerp = 0.0f;
	} else {
		p->fX = fX;
		p->fY = fY;
		p->fW = fW;
		p->fH = fH;
		p->fDX = 0.0f;
		p->fDY = 0.0f;
		p->fDW = 0.0f;
		p->fDH = 0.0f;
		p->fLerp = 1.0f;
	}
}

extern "C" GAME_SECTION(GuiSupport_SetCursorTarget___dupe2) void GuiSupport_SetCursorTarget___dupe2(int iPlayer, int iCursor, int iTarget, bool bUber)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(bUber ? 4 : iPlayer);
	float x, y, w, h;
	GetPosition(iTarget, x, y);
	GetScale(iTarget, w, h);
	GuiSupport_SetCursorTarget(iPlayer, iCursor, x, y, w, h, bUber);
	SetCurrentCanvas(iTmp);
}

extern "C" GAME_SECTION(GuiSupport_ShowCursor) void GuiSupport_ShowCursor(int iPlayer, int iCursor)
{
	GuiSupport_Cursor_s *p = iPlayer == 4 ? &common.vCursors[iCursor] : &players[iPlayer].vCursors[iCursor];
	p->bShown = true;
}

extern "C" GAME_SECTION(GuiSupport_HideCursor) void GuiSupport_HideCursor(int iPlayer, int iCursor)
{
	GuiSupport_Cursor_s *p = iPlayer == 4 ? &common.vCursors[iCursor] : &players[iPlayer].vCursors[iCursor];
	p->bShown = false;
}

extern "C" GAME_SECTION(GuiSupport_ShowCursors) void GuiSupport_ShowCursors(int iPlayer, int iNumber)
{
	int i;
	for (i = 0; i < iNumber; ++i) {
		GuiSupport_ActivateCursor(iPlayer, i, true);
		GuiSupport_ShowCursor(iPlayer, i);
	}
	for (i = iNumber; i < 4; ++i)
		GuiSupport_HideCursor(iPlayer, i);
}

extern "C" GAME_SECTION(GuiSupport_ActivateCursor) void GuiSupport_ActivateCursor(int iPlayer, int iCursor, bool bActive)
{
	GuiSupport_Cursor_s *p = iPlayer == 4 ? &common.vCursors[iCursor] : &players[iPlayer].vCursors[iCursor];
	p->bActive = bActive;
	if (!p->bShown)
		p->fActive = p->bActive;
}

extern "C" GAME_SECTION(GuiSupport_DeactivateCursor) void GuiSupport_DeactivateCursor(int iPlayer, int iCursor)
{
	GuiSupport_Cursor_s *p = iPlayer == 4 ? &common.vCursors[iCursor] : &players[iPlayer].vCursors[iCursor];
	p->bActive = false;
	if (!p->bShown)
		p->fActive = p->bActive;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_0049C3F0,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

extern "C" GAME_SECTION(GuiSupport_AttachCursor) void GuiSupport_AttachCursor(int iPlayer, int iCursor, int iContainer, int iAfter, bool bUber)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(bUber ? 4 : iPlayer);
	int root = cursorWidget(iPlayer, 0x100001);
	int id = cursorWidget(iPlayer, 0x100001 + (iCursor << 3)) + 1;
	RemoveFrameFromContainer(root, id);
	AddFrameToContainerAfter(iContainer, id, iAfter);
	SetCurrentCanvas(iTmp);
}

extern "C" GAME_SECTION(GuiSupport_DetachCursor) void GuiSupport_DetachCursor(int iPlayer, int iCursor, int iContainer, bool bUber)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(bUber ? 4 : iPlayer);
	GuiSupport_Cursor_s *p = iPlayer == 4 ? &common.vCursors[iCursor] : &players[iPlayer].vCursors[iCursor];
	float x, y;
	GetPosition(iContainer, x, y);
	int off = iPlayer * 64;
	p->fX += x;
	int base = 0x100001;
	p->fY += y;
	GetPosition((off + base), x, y);
	p->fX -= x;
	p->fY -= y;
	RemoveFrameFromContainer(iContainer, (off + (base + (iCursor << 3))) + 1);
	AddFrameToContainer((off + base), (off + (base + (iCursor << 3))) + 1);
	SetCurrentCanvas(iTmp);
	GuiSupport_UpdateCursorWidgets(iPlayer, iCursor);
}

extern "C" GAME_SECTION(GuiSupport_CreatePlayerCursors) void GuiSupport_CreatePlayerCursors(int iCon, int iPlayer)
{
	CreateFrameContainer(cursorWidget(iPlayer, 0x100001));
	for (int iCursor = 0; iCursor < 4; ++iCursor) {
		CreateFrameContainer(cursorWidget(iPlayer, 0x100002 + (iCursor << 3)));
		SetVisibility(cursorWidget(iPlayer, 0x100002 + (iCursor << 3)), false);
		Create_WidgetRectangle(cursorWidget(iPlayer, 0x100003 + (iCursor << 3)));
		AddFrameToContainer(cursorWidget(iPlayer, 0x100002 + (iCursor << 3)), cursorWidget(iPlayer, 0x100003 + (iCursor << 3)));
		Create_WidgetHollowRectangle(cursorWidget(iPlayer, 0x100004 + (iCursor << 3)));
		SetInsets(cursorWidget(iPlayer, 0x100004 + (iCursor << 3)), 0.004f, 0.00533332024f);
		AddFrameToContainer(cursorWidget(iPlayer, 0x100002 + (iCursor << 3)), cursorWidget(iPlayer, 0x100004 + (iCursor << 3)));
		Create_WidgetRectangle(cursorWidget(iPlayer, 0x100005 + (iCursor << 3)));
		SetTexture(cursorWidget(iPlayer, 0x100005 + (iCursor << 3)), 0x7536);
		SetScale(cursorWidget(iPlayer, 0x100005 + (iCursor << 3)), 0.01f, 0.0133333f);
		AddFrameToContainer(cursorWidget(iPlayer, 0x100002 + (iCursor << 3)), cursorWidget(iPlayer, 0x100005 + (iCursor << 3)));
		Create_WidgetRectangle(cursorWidget(iPlayer, 0x100006 + (iCursor << 3)));
		SetTexture(cursorWidget(iPlayer, 0x100006 + (iCursor << 3)), 0x7537);
		SetScale(cursorWidget(iPlayer, 0x100006 + (iCursor << 3)), 0.01f, 0.0133333f);
		AddFrameToContainer(cursorWidget(iPlayer, 0x100002 + (iCursor << 3)), cursorWidget(iPlayer, 0x100006 + (iCursor << 3)));
		AddFrameToContainer(cursorWidget(iPlayer, 0x100001), cursorWidget(iPlayer, 0x100002 + (iCursor << 3)));
	}
	AddFrameToContainer(iCon, cursorWidget(iPlayer, 0x100001));
}

extern "C" GAME_SECTION(GuiSupport_UpdateFrames) void GuiSupport_UpdateFrames(void)
{
	int iPlayer = GetCurrentCanvas();
	for (int iFrame = 0; iFrame < 2; ++iFrame) {
		GuiSupport_Frame_s *p = iPlayer == 4 ? &common.vFrames[iFrame] : &players[iPlayer].vFrames[iFrame];
		if (p->fShown != 0.0f || p->bShown) {
			u8 changed = GuiSupport_TransTo(p->fLerp, true) != 0.0f;
			{
				int next = changed | (GuiSupport_TransTo(p->fShown, p->bShown) != 0.0f);
				changed = next != 0;
			}
			{
				int next = changed | (GuiSupport_TransTo(p->fShowUL, p->bShowUL) != 0.0f);
				changed = next != 0;
			}
			int result = (GuiSupport_TransTo(p->fShowLR, p->bShowLR) != 0.0f) | changed;
			if (result)
				GuiSupport_UpdateFrameWidgets(iPlayer, iFrame);
		}
	}
}

extern "C" GAME_SECTION(GuiSupport_UpdateFrameWidgets) void GuiSupport_UpdateFrameWidgets(int iPlayer, int iFrame)
{
	GuiSupport_Frame_s *p = iPlayer == 4 ? &common.vFrames[iFrame] : &players[iPlayer].vFrames[iFrame];
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(iPlayer);
	SetVisibility(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1, p->fShown > 0.0f);
	if (p->fShown > 0.0f) {
		float x = p->fX + p->fDX * p->fLerp;
		float y = p->fY + p->fDY * p->fLerp;
		float w = p->fW + p->fDW * p->fLerp + 0.015f;
		float h = p->fH + p->fDH * p->fLerp + 0.015f * 1.33333f;
		float l = x - w * 0.5f;
		float t = y - h * 0.5f;
		float r = x + w * 0.5f;
		float b = y + h * 0.5f;
		u32 alpha = (u32)(int)(p->fShown * 112.0f) << 24;
		SetVertexColors(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 8, alpha | 0x606060, alpha | 0x505050, alpha | 0x404040, alpha | 0x303030);
		SetPosition(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 2, x, y);
		SetScale(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 2, w, h);
		SetRectLTRB(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 8, 0.0f, 0.0f, w, h);
		SetScale(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 11, 0.005f, h - 0.03f * 1.33333f);
		SetPosition(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 11, l, y + (1.0f - p->fShown));
		SetScale(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 12, 0.005f, h - 0.03f * 1.33333f);
		SetPosition(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 12, r, y - (1.0f - p->fShown));
		SetScale(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 9, w - 0.03f, 0.005f * 1.33333f);
		SetPosition(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 9, x + (1.0f - p->fShown), t);
		SetScale(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 10, w - 0.03f, 0.005f * 1.33333f);
		SetPosition(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 10, x - (1.0f - p->fShown), b);
		SetPosition(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 4, 0.0f, 0.0f);
		SetPosition(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 5, w, 0.0f);
		SetPosition(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 6, 0.0f, h);
		SetPosition(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 7, w, h);
		if (p->fShowUL != 0.0f) {
			float d = (1.0f - p->fShown * p->fShowUL) * 0.5f;
			float left = l - d;
			float top = t - d * 1.33333f;
			SetVisibility(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 17, true);
			SetPosition(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 17, left, top);
			SetVisibility(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 13, true);
			SetRectLTRB(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 13, left + 0.16f, top - 0.015f, left + w - 0.075f, top - 0.015f + 0.002f * 1.33333f);
			SetVisibility(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 15, true);
			SetRectLTRB(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 15, left - 0.012f, top + 0.195f, left - 0.012f + 0.002f, top + h - 0.075f);
		} else {
			SetVisibility(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 17, false);
			SetVisibility(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 13, false);
			SetVisibility(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 15, false);
		}
		if (p->fShowLR != 0.0f) {
			float d = (1.0f - p->fShown * p->fShowLR) * 0.5f;
			float right = r + d;
			float bottom = b + d * 1.33333f;
			SetVisibility(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 50, true);
			SetPosition(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 50, right, bottom);
			SetVisibility(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 14, true);
			SetRectLTRB(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 14, right - w + 0.075f, bottom + 0.015f - 0.002f * 1.33333f, right - 0.16f, bottom + 0.015f);
			SetVisibility(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 16, true);
			SetRectLTRB(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 16, right + 0.012f - 0.002f, bottom - h + 0.075f, right + 0.012f, bottom - 0.195f);
		} else {
			SetVisibility(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 50, false);
			SetVisibility(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 14, false);
			SetVisibility(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 16, false);
		}
	}
	SetCurrentCanvas(iTmp);
}

extern "C" GAME_SECTION(GuiSupport_SetFrameTarget) void GuiSupport_SetFrameTarget(int iPlayer, int iFrame, float fCenterX, float fCenterY, float fW, float fH)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(iPlayer);
	GuiSupport_Frame_s *p = iPlayer == 4 ? &common.vFrames[iFrame] : &players[iPlayer].vFrames[iFrame];
	if (p->bShown || p->fShown != 0.0f) {
		p->fX += p->fDX * p->fLerp;
		p->fY += p->fDY * p->fLerp;
		p->fW += p->fDW * p->fLerp;
		p->fH += p->fDH * p->fLerp;
		p->fDX = fCenterX - p->fX;
		p->fDY = fCenterY - p->fY;
		p->fDW = fW - p->fW;
		p->fDH = fH - p->fH;
		p->fLerp = 0.0f;
	} else {
		p->fX = fCenterX;
		p->fY = fCenterY;
		p->fW = fW;
		p->fH = fH;
		p->fDX = 0.0f;
		p->fDY = 0.0f;
		p->fDW = 0.0f;
		p->fDH = 0.0f;
		p->fLerp = 1.0f;
	}
	SetCurrentCanvas(iTmp);
}

extern "C" GAME_SECTION(GuiSupport_SetFrameTarget___dupe2) void GuiSupport_SetFrameTarget___dupe2(int iPlayer, int iFrame, int iTarget)
{
	float x, y, w, h;
	GetPosition(iTarget, x, y);
	GetScale(iTarget, w, h);
	GuiSupport_SetFrameTarget(iPlayer, iFrame, x, y, w, h);
}

extern "C" GAME_SECTION(GuiSupport_ShowFrame) void GuiSupport_ShowFrame(int iPlayer, int iFrame)
{
	GuiSupport_Frame_s *p = iPlayer == 4 ? &common.vFrames[iFrame] : &players[iPlayer].vFrames[iFrame];
	p->bShown = true;
}

extern "C" GAME_SECTION(GuiSupport_HideFrame) void GuiSupport_HideFrame(int iPlayer, int iFrame)
{
	GuiSupport_Frame_s *p = iPlayer == 4 ? &common.vFrames[iFrame] : &players[iPlayer].vFrames[iFrame];
	p->bShown = false;
}

extern "C" GAME_SECTION(GuiSupport_ShowFrames) void GuiSupport_ShowFrames(int iPlayer, int iNumber)
{
	int i;
	for (i = 0; i < iNumber; ++i) {
		GuiSupport_ShowFrame(iPlayer, i);
	}
	for (; i < 2; ++i)
		GuiSupport_HideFrame(iPlayer, i);
}

extern "C" GAME_SECTION(GuiSupport_AttachFrame) void GuiSupport_AttachFrame(int iPlayer, int iFrame, int iContainer)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(iPlayer);
	int root = frameWidget(iPlayer, 0x110001);
	int id = frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1;
	RemoveFrameFromContainer(root, id);
	InsertFrameInContainerAt(iContainer, id, 0);
	SetCurrentCanvas(iTmp);
}

extern "C" GAME_SECTION(GuiSupport_DetachFrame) void GuiSupport_DetachFrame(int iPlayer, int iFrame, int iContainer)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(iPlayer);
	RemoveFrameFromContainer(iContainer, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1);
	AddFrameToContainer(frameWidget(iPlayer, 0x110001), frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1);
	SetCurrentCanvas(iTmp);
}

// D29: 355/361 words match retail (98.34%). GCC exchanges the two temporary
// spill slots at 0x04(sp) and 0x08(sp) for the player offset and widget base.
// All six loads and stores use their corresponding slots consistently.
/* Not byte-exact yet: 6 instruction words differ. */
extern "C" GAME_SECTION(GuiSupport_CreatePlayerFrames) void GuiSupport_CreatePlayerFrames(int iCon, int iPlayer)
{
	CreateFrameContainer(frameWidget(iPlayer, 0x110001));
	for (int iFrame = 0; iFrame < 2; ++iFrame) {
		CreateFrameContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1);
		SetVisibility(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1, false);
		CreateFrameContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 2);
		SetFrameContainerClipping(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 2, true);
		SetFrameContainerControlFlags(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 2, 8, true);
		CreateFrameContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 3);
		SetFrameContainerControlFlags(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 3, 2, true);
		Create_WidgetRectangle(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 4);
		SetScale(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 4, 0.02f, 0.099999994f);
		SetRotation(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 4, -0.785398f);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 3, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 4);
		Create_WidgetRectangle(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 5);
		SetScale(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 5, 0.02f, 0.099999994f);
		SetRotation(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 5, 0.785398f);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 3, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 5);
		Create_WidgetRectangle(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 6);
		SetScale(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 6, 0.02f, 0.099999994f);
		SetRotation(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 6, 0.785398f);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 3, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 6);
		Create_WidgetRectangle(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 7);
		SetScale(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 7, 0.02f, 0.099999994f);
		SetRotation(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 7, -0.785398f);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 3, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 7);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 2, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 3);
		Create_WidgetRectangle(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 8);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 2, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 8);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 2);
		Create_WidgetRectangle(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 11);
		SetDropShadow(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 11, true);
		SetColor(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 11, 0x80808080);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 11);
		Create_WidgetRectangle(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 12);
		SetDropShadow(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 12, true);
		SetColor(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 12, 0x80808080);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 12);
		Create_WidgetRectangle(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 9);
		SetDropShadow(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 9, true);
		SetColor(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 9, 0x80808080);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 9);
		Create_WidgetRectangle(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 10);
		SetDropShadow(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 10, true);
		SetColor(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 10, 0x80808080);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 10);
		Create_WidgetRectangle(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 15);
		SetColor(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 15, 0x8009098e);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 15);
		Create_WidgetRectangle(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 16);
		SetColor(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 16, 0x8009098e);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 16);
		Create_WidgetRectangle(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 13);
		SetColor(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 13, 0x8009098e);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 13);
		Create_WidgetRectangle(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 14);
		SetColor(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 14, 0x8009098e);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 14);
		CreateScreen(GetDigeRam(), 0, 0, true, false, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 17);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 17);
		CreateScreen(GetDigeRam(), 0, 1, true, false, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 50);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1, frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 50);
		AddFrameToContainer(frameWidget(iPlayer, 0x110001), frameWidget(iPlayer, 0x110001 + (iFrame << 8)) + 1);
	}
	AddFrameToContainer(iCon, frameWidget(iPlayer, 0x110001));
}

extern "C" GAME_SECTION(GuiSupport_UpdateDFrames) void GuiSupport_UpdateDFrames(void)
{
	int iPlayer = GetCurrentCanvas();
	for (int iDFrame = 0; iDFrame < 1; ++iDFrame) {
		GuiSupport_DFrame_s *p = iPlayer == 4 ? &common.vDFrames[iDFrame] : &players[iPlayer].vDFrames[iDFrame];
		if (p->fShown != 0.0f || p->bShown) {
			u8 changed = Update___dupe58(p);
			int result = changed | (SlideDelt(p->fShown, p->bShown, 0.0f, 0.04f) != 0.0f);
			if (result)
				GuiSupport_UpdateDFrameWidgets(iPlayer, iDFrame);
		}
	}
}

extern "C" GAME_SECTION(GuiSupport_UpdateDFrameWidgets) void GuiSupport_UpdateDFrameWidgets(int iPlayer, int iDFrame)
{
	GuiSupport_DFrame_s *p = iPlayer == 4 ? &common.vDFrames[iDFrame] : &players[iPlayer].vDFrames[iDFrame];
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(iPlayer);
	SetVisibility(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 1, p->fShown > 0.0f);
	if (p->fShown > 0.0f) {
		float scaleH = SubLerp(p->fShown, 0.0f, 0.25f);
		float scaleW = SubLerp(p->fShown, 0.5f, 1.0f);
		float x, y, w, h;
		GetLoc(p, x, y, w, h);
		h = ((h + 6.0f / 416.0f) * scaleH) >? (20.0f / 416.0f);
		w = ((w + 6.0f / 512.0f) * scaleW) >? (20.0f / 512.0f);
		float halfH = h * 0.5f;
		float halfW = w * 0.5f;
		if (h > 20.0f / 416.0f) {
			SetVisibility(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 7, true);
			SetVisibility(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 16, true);
			SetPosition(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 7, x - halfW + 3.0f / 512.0f, y);
			SetScale(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 8, 3.0f / 512.0f, h - 16.0f / 416.0f);
			SetPosition(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 16, x + halfW + 1.5f / 512.0f, y);
			SetScale(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 17, 4.0f / 512.0f, h - 16.0f / 416.0f);
		} else {
			SetVisibility(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 7, false);
			SetVisibility(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 16, false);
		}
		SetPosition(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 19, x + halfW, y - halfH);
		SetPosition(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 13, x + halfW, y + halfH);
		SetPosition(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 10, x - halfW, y - halfH);
		SetPosition(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 4, x - halfW, y + halfH);
		SetPosition(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 2, x, y);
		SetScale(cursorWidget(iPlayer, 0x120001 + (iDFrame << 5)) + 2, w, h);
	}
	SetCurrentCanvas(iTmp);
}

extern "C" GAME_SECTION(GuiSupport_SetDFrameTarget) void GuiSupport_SetDFrameTarget(int iPlayer, int iDFrame, float fCenterX, float fCenterY, float fW, float fH)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(iPlayer);
	GuiSupport_DFrame_s *p = iPlayer == 4 ? &common.vDFrames[iDFrame] : &players[iPlayer].vDFrames[iDFrame];
	SetTarget(p, fCenterX, fCenterY, fW, fH, p->bShown || p->fShown != 0.0f);
	SetCurrentCanvas(iTmp);
}

extern "C" GAME_SECTION(GuiSupport_SetDFrameTarget___dupe2) void GuiSupport_SetDFrameTarget___dupe2(int iPlayer, int iDFrame, int iTarget)
{
	float x, y, w, h;
	GetPosition(iTarget, x, y);
	GetScale(iTarget, w, h);
	GuiSupport_SetDFrameTarget(iPlayer, iDFrame, x, y, w, h);
}

extern "C" GAME_SECTION(GuiSupport_ShowDFrame) void GuiSupport_ShowDFrame(int iPlayer, int iDFrame)
{
	GuiSupport_DFrame_s *p = iPlayer == 4 ? &common.vDFrames[iDFrame] : &players[iPlayer].vDFrames[iDFrame];
	p->bShown = true;
}

extern "C" GAME_SECTION(GuiSupport_HideDFrame) void GuiSupport_HideDFrame(int iPlayer, int iDFrame)
{
	GuiSupport_DFrame_s *p = iPlayer == 4 ? &common.vDFrames[iDFrame] : &players[iPlayer].vDFrames[iDFrame];
	p->bShown = false;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_0049E040,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

extern "C" GAME_SECTION(GuiSupport_CreatePlayerDFrames) void GuiSupport_CreatePlayerDFrames(int iCon, int iPlayer)
{
	CreateFrameContainer(cursorWidget(iPlayer, 0x120001));
	for (int iDFrame = 0; iDFrame < 1; ++iDFrame) {
		CreateScreen(GetDigeRam(), 0, 2, true, false, cursorWidget(iPlayer, 0x120002 + (iDFrame << 5)));
		AddFrameToContainer(cursorWidget(iPlayer, 0x120001), cursorWidget(iPlayer, 0x120002 + (iDFrame << 5)));
		SetVisibility(cursorWidget(iPlayer, 0x120002 + (iDFrame << 5)), false);
		SetVisibility(cursorWidget(iPlayer, 0x120004 + (iDFrame << 5)), false);
	}
	AddFrameToContainer(iCon, cursorWidget(iPlayer, 0x120001));
}

extern "C" GAME_SECTION(GuiSupport_UpdateDialogs) void GuiSupport_UpdateDialogs()
{
	int player = GetCurrentCanvas();
	GuiSupport_Dialog_s *dialog;
	if (player == 4)
		dialog = &common.sDialog;
	else
		dialog = &players[player].sDialog;
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	if (dialogTransTo(dialog->fShown, dialog->bShown) == 0.0f) {
		if (dialog->bShown && !dialog->bIgnoreInput)
			GuiSupport_HandleDialogInput(player);
	} else {
		GuiSupport_UpdateDialogWidgets(player);
	}
	if (dialog->fShown != 0.0f) {
		if (player == 4) {
			for (int i = 0; i < *gNumLocalHeroes; ++i)
				GuiMain_NoInput(i, 3, 4);
		} else {
			hero->timers.noInput = 3;
			GuiMain_NoInput(player, 3, 4);
			if (g_gameType == 0 && g_gameRules == 1)
				GuiMain_NoInput(!player, 3, 4);
		}
	}
}

extern "C" GAME_SECTION(GuiSupport_HandleDialogInput) void GuiSupport_HandleDialogInput(int player)
{
	GuiSupport_Dialog_s *dialog;
	if (player == 4)
		dialog = &common.sDialog;
	else
		dialog = &players[player].sDialog;
	switch (GuiMain_GetMenuCommand(4)) {
	case 6:
	case 8:
		sound_Update();
		sound_Update();
		GuiSupport_DeselectButton(player, dialog->iSelection);
		GuiMain_CursorPrev(dialog->iSelection, dialog->iButtons, 0);
		GuiMain_PlaySound(0);
		GuiSupport_SelectButton(player, dialog->iSelection);
		break;
	case 5:
	case 7:
		sound_Update();
		sound_Update();
		GuiSupport_DeselectButton(player, dialog->iSelection);
		GuiMain_CursorNext(dialog->iSelection, dialog->iButtons, 0);
		GuiMain_PlaySound(0);
		GuiSupport_SelectButton(player, dialog->iSelection);
		break;
	case 2:
		dialog->iSelection = 0;
		GuiSupport_MakeSelection(player);
		break;
	case 1:
		if (!dialog->bAlternateConfirm)
			GuiSupport_MakeSelection(player);
		break;
	case 3:
		if (dialog->bAlternateConfirm)
			GuiSupport_MakeSelection(player);
		break;
	}
}

extern "C" GAME_SECTION(GuiSupport_MakeSelection) void GuiSupport_MakeSelection(int player)
{
	GuiSupport_Dialog_s *dialog;
	if (player == 4)
		dialog = &common.sDialog;
	else
		dialog = &players[player].sDialog;
	GuiSupport_AbortDialog(player);
	if (dialog->iSelection == 0) {
		sound_Update();
		sound_Update();
	} else {
		sound_Update();
		sound_Update();
	}
	if (dialog->fcCommand)
		dialog->fcCommand((void *)dialog->iSelection);
}

extern "C" GAME_SECTION(GuiSupport_UpdateDialogWidgets) void GuiSupport_UpdateDialogWidgets(int player)
{
	GuiSupport_Dialog_s *dialog;
	if (player == 4)
		dialog = &common.sDialog;
	else
		dialog = &players[player].sDialog;
	setDialogVisibility(player * 64 + 0x130002, dialog->bShown);
	if (dialog->fShown != 0.0f) {
		SetAlpha(player * 64 + 0x130004, dialog->fShown);
		for (int i = 0; i < dialog->iButtons; ++i) {
			SetAlpha((0x130006 + 2 * i) + 64 * player, dialog->fShown);
			SetAlpha((0x130005 + 2 * i) + 64 * player, dialog->fShown);
		}
	}
}

extern "C" GAME_SECTION(GuiSupport_DeselectButton) void GuiSupport_DeselectButton(int player, int button)
{
	SetColor(dialogWidget(player, 0x130006 + 2 * button), 0x80808080);
}

extern "C" GAME_SECTION(GuiSupport_SelectButton) void GuiSupport_SelectButton(int player, int button)
{
	GuiSupport_SetCursorTarget___dupe2(player, 3, dialogWidget(player, 0x130005 + 2 * button), false);
	SetColor(dialogWidget(player, 0x130006 + 2 * button), 0x80d0d0d0);
}

extern "C" GAME_SECTION(GuiSupport_ClearButtons) void GuiSupport_ClearButtons(int player)
{
	GuiSupport_Dialog_s *dialog;
	if (player == 4)
		dialog = &common.sDialog;
	else
		dialog = &players[player].sDialog;
	dialog->iButtons = 0;
	for (int i = 0; i < 3; ++i) {
		SetVisibility((0x130006 + 2 * i) + 64 * player, false);
		SetVisibility((0x130005 + 2 * i) + 64 * player, false);
	}
}

extern "C" GAME_SECTION(GuiSupport_AddButton) void GuiSupport_AddButton(int player, char *text)
{
	GuiSupport_Dialog_s *dialog;
	if (player == 4)
		dialog = &common.sDialog;
	else
		dialog = &players[player].sDialog;
	if (text) {
		SetText(dialogWidget(player, 0x130006 + 2 * dialog->iButtons), text);
		SetVisibility(dialogWidget(player, 0x130006 + 2 * dialog->iButtons), true);
		SetVisibility(dialogWidget(player, 0x130005 + 2 * dialog->iButtons), true);
		SetColor(dialogWidget(player, 0x130006 + 2 * dialog->iButtons), 0x80808080);
		++dialog->iButtons;
	}
}

extern "C" int GuiMain_GetScreenMode(int player);
extern const float dialogPosition[][2] __asm__("D_3D13B8");
extern const float dialogWidth[] __asm__("D_3D13E0");


int dialogSpacing __asm__("D_21F650") GAME_GP_DATA = 0;
extern "C" char *msg_string(int);

// D29: 484/488 words match retail (99.18%). GCC exchanges the independent
// left and bottom calculations and their SetRectLTRB argument moves.
/* Not byte-exact yet: 4 instruction words differ. */
extern "C" GAME_SECTION(FUN_0049e790) void FUN_0049e790(int iPlayer, char *zMsg, CommandCB_f fcCMD, int iMode, int iSelected, bool bAlternateConfirm, float fForcedHeight, bool bReinit)
{
	GuiSupport_Dialog_s *p;
	if (iPlayer == 4) {
		p = &common.sDialog;
		for (int i = 0; i < *gNumLocalHeroes; ++i)
			GuiMain_NoInput(i, 3, 4);
	} else {
		p = &players[iPlayer].sDialog;
		GuiMain_NoInput(iPlayer, 3, 4);
		if (!g_gameType && g_gameRules == 1)
			GuiMain_NoInput(!iPlayer, 3, 4);
	}
	if (!p->bShown || bReinit) {
		sound_CorePlay(11, 0, 0);
		sound_Update();
		sound_Update();
		int save = GetCurrentCanvas();
		SetCurrentCanvas(iPlayer);
		p->fcCommand = fcCMD;
		p->bIgnoreInput = false;
		p->bShown = true;
		SetText(dialogWidget(iPlayer, 0x130004), zMsg);
		GuiSupport_ClearButtons(iPlayer);
		switch (iMode) {
		case 0:
		case 4:
			break;
		case 1:
			p->bIgnoreInput = true;
			break;
		case 2:
		case 6:
			GuiSupport_AddButton(iPlayer, msg_string(0x102d));
			break;
		case 3:
			GuiSupport_AddButton(iPlayer, msg_string(0x14f1));
			GuiSupport_AddButton(iPlayer, msg_string(0x14f0));
			break;
		case 5:
			GuiSupport_AddButton(iPlayer, msg_string(0x1398));
			GuiSupport_AddButton(iPlayer, msg_string(0x3466));
			GuiSupport_AddButton(iPlayer, msg_string(0x3641));
			break;
		case 7:
			GuiSupport_AddButton(iPlayer, msg_string(0x14f0));
			GuiSupport_AddButton(iPlayer, msg_string(0x14f1));
			break;
		}
		int mode = GuiMain_GetScreenMode(iPlayer);
		SetScale(dialogWidget(iPlayer, 0x130004), dialogWidth[mode], 1.0f);
		switch (dialogSpacing) {
		case 1:
			SetLineSpacing(dialogWidget(iPlayer, 0x130004), 20.0f / 416.0f);
			break;
		case 0:
		default:
			SetLineSpacing(dialogWidget(iPlayer, 0x130004), 15.0f / 416.0f);
			break;
		}
		dialogSpacing = 0;
		float w, h;
		GetTextSizes(dialogWidget(iPlayer, 0x130004), w, h);
		w = w < 0.3f ? 0.3f : w;
		w += 0.01f;
		if (fForcedHeight > 0.0f) {
			h = fForcedHeight;
			if (iMode == 6)
				SetWidgetTextAreaAlignment(dialogWidget(iPlayer, 0x130004), (eX_WINDOWTEXT_ALIGNMENT)0, (eY_WINDOWTEXT_ALIGNMENT)0);
			else
				SetWidgetTextAreaAlignment(dialogWidget(iPlayer, 0x130004), (eX_WINDOWTEXT_ALIGNMENT)1, (eY_WINDOWTEXT_ALIGNMENT)0);
		} else {
			h = 0.15f < h ? h : 0.15f;
			if (iMode == 6)
				SetWidgetTextAreaAlignment(dialogWidget(iPlayer, 0x130004), (eX_WINDOWTEXT_ALIGNMENT)0, (eY_WINDOWTEXT_ALIGNMENT)1);
			else
				SetWidgetTextAreaAlignment(dialogWidget(iPlayer, 0x130004), (eX_WINDOWTEXT_ALIGNMENT)1, (eY_WINDOWTEXT_ALIGNMENT)1);
		}
		const float *pos = dialogPosition[GuiMain_GetScreenMode(iPlayer)];
		float l = pos[0] - w * 0.5f;
		float r = pos[0] + w * 0.5f;
		float t = (pos[1] - h * 0.5f) >? 0.1f;
		float b = t + h;
		SetRectLTRB(dialogWidget(iPlayer, 0x130004), l, t, r, b);
		float gap = 0.01f * 1.33333f;
		if (p->iButtons) {
			if (iMode == 5) {
				p->iSelection = 2;
				float width = (r - l - 0.01f) <? dialogWidth[mode];
				float left = l;
				float top = b + gap;

				float bottom = top + 0.05f;
				if (width + 0.01f < r - l)
					left += (r - l - (width + 0.01f)) * 0.5f;
				float right = left + width;
				for (int i = p->iButtons - 1; i >= 0; --i) {
					SetRectLTRB(dialogWidget(iPlayer, 0x130005) + i * 2, left, top, right, bottom);
					SetPosition(dialogWidget(iPlayer, 0x130006) + i * 2, (right + left) * 0.5f, (bottom + top) * 0.5f);
					top += gap + 0.05f;
					bottom += gap + 0.05f;
				}
				b = top - gap;
			} else {
				p->iSelection = 0;
				float space = (p->iButtons - 1) * 0.01f;
				float width = ((r - l - space) / p->iButtons) <? 0.2f;
				float left = l;
				float top = b + gap + 0.03f;
				b = top + 0.05f;
				float total = width * p->iButtons + space;
				if (total < r - l)
					left += (r - l - total) * 0.5f;
				float right = left + width;
				for (int i = 0; i < p->iButtons; ++i) {
					SetRectLTRB(dialogWidget(iPlayer, 0x130005) + i * 2, left, top, right, b);
					SetPosition(dialogWidget(iPlayer, 0x130006) + i * 2, (right + left) * 0.5f, (b + top) * 0.5f);
					left += width + 0.01f;
					right += width + 0.01f;
				}
			}
		}
		SetRectLTRB(dialogWidget(iPlayer, 0x130003), l - 0.01f, t - gap, r + 0.01f, b + gap);
		GuiSupport_AttachFrame(iPlayer, 1, dialogWidget(iPlayer, 0x130002));
		GuiSupport_SetFrameTarget___dupe2(iPlayer, 1, dialogWidget(iPlayer, 0x130003));
		GuiSupport_ShowFrame(iPlayer, 1);
		if (p->iButtons > 0) {
			GuiSupport_AttachCursor(iPlayer, 3, dialogWidget(iPlayer, 0x130002), dialogWidget(iPlayer, 0x130003), false);
			GuiSupport_SelectButton(iPlayer, p->iSelection);
			GuiSupport_ActivateCursor(iPlayer, 3, true);
			GuiSupport_ShowCursor(iPlayer, 3);
		}
		GuiSupport_UpdateDialogWidgets(iPlayer);
		SetCurrentCanvas(save);
	}
	p->bAlternateConfirm = bAlternateConfirm;
}

extern "C" GAME_SECTION(GuiSupport_AbortDialog) void GuiSupport_AbortDialog(int player)
{
	GuiSupport_Dialog_s *dialog;
	if (player == 4)
		dialog = &common.sDialog;
	else
		dialog = &players[player].sDialog;
	if (dialog->bShown) {
		dialog->bShown = false;
		if (dialog->iButtons > 0) {
			GuiSupport_DetachCursor(player, 3, player * 64 + 0x130002, false);
			GuiSupport_HideCursor(player, 3);
		}
		GuiSupport_DetachFrame(player, 1, player * 64 + 0x130002);
		GuiSupport_HideFrame(player, 1);
	}
}

extern "C" GAME_SECTION(GuiSupport_IsDialogShown) u8 GuiSupport_IsDialogShown(int player)
{
	GuiSupport_Dialog_s *dialog;
	if (player == 4)
		dialog = &common.sDialog;
	else
		dialog = &players[player].sDialog;
	return dialog->bShown;
}

extern "C" GAME_SECTION(GuiSupport_DialogIgnoringInput) u8 GuiSupport_DialogIgnoringInput(int player)
{
	GuiSupport_Dialog_s *dialog;
	if (player == 4)
		dialog = &common.sDialog;
	else
		dialog = &players[player].sDialog;
	return dialog->bIgnoreInput;
}

extern "C" GAME_SECTION(FUN_0049f040) void FUN_0049f040(int iCon, int iPlayer)
{
	const float *pos = dialogPosition[GuiMain_GetScreenMode(iPlayer)];
	int mode = GuiMain_GetScreenMode(iPlayer);
	CreateFrameContainer(dialogWidget(iPlayer, 0x130002));
	SetVisibility(dialogWidget(iPlayer, 0x130002), false);
	for (int i = 0; i < 3; ++i) {
		int background = dialogWidget(iPlayer, 0x130005) + i * 2;
		Create_WidgetRectangle(background);
		SetColor(background, 0x40202020);
		SetDropShadow(background, true);
		AddFrameToContainer(dialogWidget(iPlayer, 0x130002), background);
	}
	Create_WidgetRectangle(dialogWidget(iPlayer, 0x130003));
	SetPosition(dialogWidget(iPlayer, 0x130003), pos[0], pos[1]);
	float width = dialogWidth[mode];
	SetScale(dialogWidget(iPlayer, 0x130003), width + 10.0f / 512.0f, 0.16442308f);
	SetVisibility(dialogWidget(iPlayer, 0x130003), false);
	AddFrameToContainer(dialogWidget(iPlayer, 0x130002), dialogWidget(iPlayer, 0x130003));
	Create_WidgetTextArea(dialogWidget(iPlayer, 0x130004));
	float left = -(width * 0.5f);
	SetRectLTRB(dialogWidget(iPlayer, 0x130004), pos[0] + left, pos[1] + -0.075f, pos[0] + width * 0.5f, pos[1] + 0.075f);
	SetColor(dialogWidget(iPlayer, 0x130004), 0x80d0d0d0);
	SetTextScale(dialogWidget(iPlayer, 0x130004), 1.0f);
	SetWidgetTextAreaAlignment(dialogWidget(iPlayer, 0x130004), (eX_WINDOWTEXT_ALIGNMENT)1, (eY_WINDOWTEXT_ALIGNMENT)1);
	SetWidgetTextAreaControlFlags(dialogWidget(iPlayer, 0x130004), 0x1000, true);
	SetDropShadow(dialogWidget(iPlayer, 0x130004), true);
	AddFrameToContainer(dialogWidget(iPlayer, 0x130002), dialogWidget(iPlayer, 0x130004));
	for (int i = 0; i < 3; ++i) {
		int text = dialogWidget(iPlayer, 0x130006) + i * 2;
		Create_WidgetText(text);
		SetDropShadow(text, true);
		SetColor(text, 0x80d0d0d0);
		AddFrameToContainer(dialogWidget(iPlayer, 0x130002), text);
	}
	AddFrameToContainer(iCon, dialogWidget(iPlayer, 0x130002));
}

extern "C" GAME_SECTION(GuiSupport_ShowMenu) void GuiSupport_ShowMenu(int iPlayer, CommandCB_f fcClose)
{
	GuiSupport_Menu_s &menu = players[iPlayer].sMenu;
	if (menu.bShown)
		return;
	menu.bShown = 1;
	menu.fcClose = fcClose;
	if (!menu.vButtons[menu.iCursor].bEnabled) {
		for (int i = 0; i < menu.iButtons; ++i) {
			if (menu.vButtons[i].bEnabled) {
				menu.iCursor = i;
				break;
			}
		}
	}
	GuiSupport_UpdateMenuWidgets(iPlayer);
	int container = iPlayer * 64 + 0x140002;
	GuiSupport_AttachFrame(iPlayer, 0, container);
	GuiSupport_AttachCursor(iPlayer, 0, container, iPlayer * 64 + 0x140003, false);
	GuiSupport_SelectMenu();
	float x, y, width, height;
	GuiSupport_GetMenuRect(iPlayer, x, y, width, height);
	GuiSupport_SetFrameTarget(iPlayer, 0, x, y, width, height);
	GuiSupport_ShowFrames(iPlayer, 1);
	GuiSupport_ShowCursors(iPlayer, 1);
}

extern "C" GAME_SECTION(GuiSupport_CloseMenu) void GuiSupport_CloseMenu(int iPlayer)
{
	GuiSupport_Menu_s &menu = players[iPlayer].sMenu;
	if (menu.bShown) {
		menu.bShown = 0;
		menu.iCursor = -1;
		int container = 0x140002 + iPlayer * 64;
		GuiSupport_DetachFrame(iPlayer, 0, container);
		GuiSupport_DetachCursor(iPlayer, 0, container, false);
	}
}

extern "C" GAME_SECTION(GuiSupport_UpdateMenus) void GuiSupport_UpdateMenus(void)
{
	int player = GetCurrentCanvas();
	GuiSupport_Menu_s &menu = players[player].sMenu;
	if (menu.bShown && menu.fShown == 1.0f && menu.iButtons == menu.iDisplayButtons) {
		if (!GuiSupport_ValidMenu(GuiSupport_GetMenuCursor(player)))
			GuiSupport_ChangeMenu(true);
		GuiSupport_HandleMenuInput(player);
	} else if (menu.fShown != 0.0f || menu.bShown) {
		int changed = menuTransTo(menu.fShown, menu.bShown) != 0.0f;
		int buttons = menuTransTo(menu.fButtonLerp, 0) != 0.0f;
		if (buttons | changed)
			GuiSupport_UpdateMenuWidgets(player);
	} else if (menu.pDSImage) {
		PIB_DropImage(menu.pDSImage);
		menu.pDSImage = 0;
		SetTexture2(0x140004 + player * 64, 0);
	}
}

extern "C" GAME_SECTION(GuiSupport_SetMenuTarget) void GuiSupport_SetMenuTarget(int iPlayer, float fX, float fY, float fButtonW, float fButtonH)
{
	GuiSupport_Menu_s &menu = players[iPlayer].sMenu;
	menu.fX = fX;
	menu.fY = fY;
	menu.fW = fButtonW;
	menu.fH = fButtonH;
	if (menu.bShown) {
		float width, height;
		GuiSupport_UpdateMenuWidgets(iPlayer);
		GuiSupport_GetMenuRect(iPlayer, fX, fY, width, height);
		GuiSupport_SetFrameTarget(iPlayer, 0, fX, fY, width, height);
		GuiSupport_GetMenuButtonRect(iPlayer, menu.iCursor, fX, fY, width, height);
		GuiSupport_SetCursorTarget(iPlayer, 0, fX, fY, width, height, false);
	}
}

extern "C" GAME_SECTION(GuiSupport_GetMenuRect) void GuiSupport_GetMenuRect(int iPlayer, float &fX, float &fY, float &fW, float &fH)
{
	GuiSupport_Menu_s &menu = players[iPlayer].sMenu;
	float header = menu.bHeader ? menu.fW * 0.48582998f : 10.0f / 416.0f;
	fH = menu.fH * menu.iButtons;
	fH += (menu.iButtons + 1) * (3.0f / 416.0f);
	fH += header + 10.0f / 416.0f;
	fH += 4.0f / 416.0f;
	fX = menu.fX;
	fY = menu.fY;
	fW = menu.fW + 4.0f / 512.0f;
}

extern "C" GAME_SECTION(GuiSupport_GetMenuButtonRect) void GuiSupport_GetMenuButtonRect(int iPlayer, int iButton, float &fX, float &fY, float &fW, float &fH)
{
	GuiSupport_Menu_s &menu = players[iPlayer].sMenu;
	float header = menu.bHeader ? menu.fW * 0.48582998f : 10.0f / 416.0f;
	float height = menu.fH * menu.iButtons;
	height += (menu.iButtons + 1) * (3.0f / 416.0f);
	height += header + 10.0f / 416.0f;
	fW = menu.fW;
	fH = menu.fH;
	fX = menu.fX;
	fY = menu.fY - height * 0.5f + (header + 3.0f / 416.0f);
	fY += fH * 0.5f;
	fY += (fH + 3.0f / 416.0f) * iButton;
}

extern "C" GAME_SECTION(GuiSupport_HandleMenuInput) void GuiSupport_HandleMenuInput(int iPlayer)
{
	GuiSupport_Menu_s &menu = players[iPlayer].sMenu;
	bool previous = false;
	switch (GuiMain_GetMenuCommand(6)) {
	case 1: {
		CommandCB_f command = menu.vButtons[menu.iCursor].fcCommand;
		if (command)
			command(0);
		break;
	}
	case 13:
		if (menu.fcClose)
			menu.fcClose((void *)1);
		break;
	case 2:
		if (menu.fcClose)
			menu.fcClose(0);
		break;
	case 5:
		previous = true;
		// Fall through.
	case 6:
		GuiSupport_ChangeMenu(previous);
		break;
	}
}

extern "C" GAME_SECTION(GuiSupport_ValidMenu) u8 GuiSupport_ValidMenu(int iCursor)
{
	GuiSupport_Menu_s &menu = players[GetCurrentCanvas()].sMenu;
	return menu.vButtons[iCursor].bEnabled;
}

extern "C" GAME_SECTION(GuiSupport_SelectMenu) void GuiSupport_SelectMenu(void)
{
	register int player __asm__("$17") = GetCurrentCanvas();
	GuiSupport_Menu_s &menu = players[player].sMenu;
	float x, y, w, h;
	GuiSupport_GetMenuButtonRect(player, menu.iCursor, x, y, w, h);
	GuiSupport_SetCursorTarget(player, 0, x, y, w, h, false);
	int button = menu.iCursor * 2 + 0x14000e;
	SetColor(player * 64 + button, 0x80d0d0d0);
}

extern "C" GAME_SECTION(GuiSupport_DeselectMenu) void GuiSupport_DeselectMenu(void)
{
	int player = GetCurrentCanvas();
	GuiSupport_Menu_s &menu = players[player].sMenu;
	int cursor = menu.iCursor;
	if (menu.vButtons[cursor].bEnabled) {
		int button = 0x14000e + cursor * 2;
		SetColor(player * 64 + button, 0x80808080);
	} else {
		int button = 0x14000e + cursor * 2;
		SetColor(player * 64 + button, 0x80404040);
	}
}

extern "C" GAME_SECTION(GuiSupport_ChangeMenu) void GuiSupport_ChangeMenu(bool bPrev)
{
	GuiSupport_Menu_s &menu = players[GetCurrentCanvas()].sMenu;
	if (changeMenuSelection(menu.iCursor, menu.iButtons, bPrev, GuiSupport_DeselectMenu, GuiSupport_SelectMenu, GuiSupport_ValidMenu)) {
		sound_CorePlay(0, 0, 0);
		sound_Update();
	}
}

extern "C" GAME_SECTION(GuiSupport_UpdateMenuWidgets) void GuiSupport_UpdateMenuWidgets(int iPlayer)
{
	GuiSupport_Menu_s &menu = players[iPlayer].sMenu;
	setDialogVisibility(dialogWidget(iPlayer, 0x140002), menu.bShown);
	float header;
	if (menu.bHeader) {
		header = menu.fW * 0.48582998f;
		SetColor(dialogWidget(iPlayer, 0x140004), 0x80808080);
		if (!menu.pDSImage) {
			menu.pDSImage = PIB_GetImage(&g_wad.hud.gui_plates[0], -1);
			SetTexture2(dialogWidget(iPlayer, 0x140004), 1);
			SetRectangleDataSource(dialogWidget(iPlayer, 0x140004), *menu.pDSImage);
		}
	} else {
		header = 10.0f / 416.0f;
		if (menu.pDSImage) {
			PIB_DropImage(menu.pDSImage);
			menu.pDSImage = 0;
			SetTexture2(dialogWidget(iPlayer, 0x140004), 0);
		}
		SetColor(dialogWidget(iPlayer, 0x140004), GuiMain_GetTeamColor(1, 0));
	}
	int image = dialogWidget(iPlayer, 0x140004);
	SetScale(image, menu.fW, header);
	float height = menu.fH * menu.iButtons;
	height += (menu.iButtons + 1) * (3.0f / 416.0f);
	height += header + 10.0f / 416.0f;
	float y = menu.fY - height * 0.5f;
	y += header * 0.5f;
	SetPosition(image, menu.fX, y);
	u32 color;
	if (menu.bHeader)
		color = 0x80808080;
	else
		color = GuiMain_GetTeamColor(1, 0);
	SetColor(image, color);
	y += header * 0.5f;
	if (menu.zTitle && menu.bHeader) {
		SetVisibility(dialogWidget(iPlayer, 0x14000c), true);
		SetPosition(dialogWidget(iPlayer, 0x14000c), menu.fX, y + (-0.03f));
	} else {
		SetVisibility(dialogWidget(iPlayer, 0x14000c), false);
	}
	y += 3.0f / 416.0f;
	y += menu.fH * 0.5f;
	for (int i = 0; i < menu.iButtons; ++i) {
		int text = dialogWidget(iPlayer, 0x14000e + i * 2);
		int background = dialogWidget(iPlayer, 0x14000d + i * 2);
		SetPosition(text, menu.fX, y);
		float scale = menu.fH * 20.800001f;
		SetScale(text, scale, scale);
		SetPosition(background, menu.fX, y);
		SetScale(background, menu.fW, menu.fH);
		y += menu.fH + 3.0f / 416.0f;
	}
	y -= menu.fH * 0.5f;
	SetPosition(dialogWidget(iPlayer, 0x140005), menu.fX, y + 5.0f / 416.0f);
	SetScale(dialogWidget(iPlayer, 0x140005), menu.fW, 10.0f / 416.0f);
	SetPosition(dialogWidget(iPlayer, 0x140008), menu.fX - menu.fW * 0.5f, menu.fY - height * 0.5f);
	SetPosition(dialogWidget(iPlayer, 0x140009), menu.fX + menu.fW * 0.5f, menu.fY - height * 0.5f);
	SetPosition(dialogWidget(iPlayer, 0x14000a), menu.fX - menu.fW * 0.5f, menu.fY + height * 0.5f);
	SetPosition(dialogWidget(iPlayer, 0x14000b), menu.fX + menu.fW * 0.5f, menu.fY + height * 0.5f);
}

extern "C" GAME_SECTION(GuiSupport_SetMenuButtons) void GuiSupport_SetMenuButtons(int iPlayer, int iButtons, MenuButton_s *vButtons)
{
	GuiSupport_Menu_s &menu = players[iPlayer].sMenu;
	menu.vButtons = vButtons;
	menu.iDisplayButtons = iButtons;
	menu.iButtons = iButtons;
	for (int i = 0; i < iButtons; ++i) {
		SetVisibility(0x14000d + i * 2 + iPlayer * 64, true);
		int text = 0x14000e + i * 2 + iPlayer * 64;
		SetVisibility(text, true);
		SetText(text, vButtons[i].zText);
		if (vButtons[i].bEnabled)
			SetColor(text, 0x80808080);
		else
			SetColor(text, 0x80404040);
	}
	for (int i = iButtons; i < 8; ++i) {
		SetVisibility(0x14000d + i * 2 + iPlayer * 64, false);
		SetVisibility(0x14000e + i * 2 + iPlayer * 64, false);
	}
}

extern "C" GAME_SECTION(GuiSupport_SetMenuTitle) void GuiSupport_SetMenuTitle(int iPlayer, char *zTitle)
{
	GuiSupport_Menu_s &menu = players[iPlayer].sMenu;
	menu.zTitle = zTitle;
	SetText(0x14000c + iPlayer * 64, zTitle);
}

extern "C" GAME_SECTION(GuiSupport_SetMenuHeader) void GuiSupport_SetMenuHeader(int iPlayer, bool bShow)
{
	GuiSupport_Menu_s &menu = players[iPlayer].sMenu;
	menu.bHeader = bShow;
}

extern "C" GAME_SECTION(GuiSupport_SetMenuCursor) void GuiSupport_SetMenuCursor(int iPlayer, int iCursor)
{
	GuiSupport_Menu_s &menu = players[iPlayer].sMenu;
	menu.iCursor = iCursor;
}

extern "C" GAME_SECTION(GuiSupport_GetMenuCursor) int GuiSupport_GetMenuCursor(int iPlayer)
{
	GuiSupport_Menu_s &menu = players[iPlayer].sMenu;
	return menu.iCursor;
}

extern "C" GAME_SECTION(GuiSupport_CreatePlayerMenus) void GuiSupport_CreatePlayerMenus(int iCon, int iPlayer)
{
	CreateFrameContainer(dialogWidget(iPlayer, 0x140002));
	SetVisibility(dialogWidget(iPlayer, 0x140002), false);
	CreateFrameContainer(dialogWidget(iPlayer, 0x140006));
	SetFrameContainerControlFlags(dialogWidget(iPlayer, 0x140006), 8, true);
	CreateFrameContainer(dialogWidget(iPlayer, 0x140007));
	SetFrameContainerControlFlags(dialogWidget(iPlayer, 0x140007), 2, true);
	Create_WidgetRectangle(dialogWidget(iPlayer, 0x140008));
	SetScale(dialogWidget(iPlayer, 0x140008), 0.015f, 0.074999996f);
	SetRotation(dialogWidget(iPlayer, 0x140008), -0.785398f);
	AddFrameToContainer(dialogWidget(iPlayer, 0x140007), dialogWidget(iPlayer, 0x140008));
	Create_WidgetRectangle(dialogWidget(iPlayer, 0x140009));
	SetScale(dialogWidget(iPlayer, 0x140009), 0.015f, 0.074999996f);
	SetRotation(dialogWidget(iPlayer, 0x140009), 0.785398f);
	AddFrameToContainer(dialogWidget(iPlayer, 0x140007), dialogWidget(iPlayer, 0x140009));
	Create_WidgetRectangle(dialogWidget(iPlayer, 0x14000a));
	SetScale(dialogWidget(iPlayer, 0x14000a), 0.015f, 0.074999996f);
	SetRotation(dialogWidget(iPlayer, 0x14000a), 0.785398f);
	AddFrameToContainer(dialogWidget(iPlayer, 0x140007), dialogWidget(iPlayer, 0x14000a));
	Create_WidgetRectangle(dialogWidget(iPlayer, 0x14000b));
	SetScale(dialogWidget(iPlayer, 0x14000b), 0.015f, 0.074999996f);
	SetRotation(dialogWidget(iPlayer, 0x14000b), -0.785398f);
	AddFrameToContainer(dialogWidget(iPlayer, 0x140007), dialogWidget(iPlayer, 0x14000b));
	AddFrameToContainer(dialogWidget(iPlayer, 0x140006), dialogWidget(iPlayer, 0x140007));
	Create_WidgetRectangle(dialogWidget(iPlayer, 0x140004));
	AddFrameToContainer(dialogWidget(iPlayer, 0x140006), dialogWidget(iPlayer, 0x140004));
	Create_WidgetRectangle(dialogWidget(iPlayer, 0x140005));
	SetColor(dialogWidget(iPlayer, 0x140005), GuiMain_GetTeamColor(1, 0));
	AddFrameToContainer(dialogWidget(iPlayer, 0x140006), dialogWidget(iPlayer, 0x140005));
	AddFrameToContainer(dialogWidget(iPlayer, 0x140002), dialogWidget(iPlayer, 0x140006));
	for (int i = 0; i < 8; ++i) {
		int background = dialogWidget(iPlayer, 0x14000d) + i * 2;
		Create_WidgetRectangle(background);
		SetDropShadow(background, true);
		SetColor(background, 0x40202020);
		AddFrameToContainer(dialogWidget(iPlayer, 0x140002), background);
	}
	Create_WidgetRectangle(dialogWidget(iPlayer, 0x140003));
	SetVisibility(dialogWidget(iPlayer, 0x140003), false);
	AddFrameToContainer(dialogWidget(iPlayer, 0x140002), dialogWidget(iPlayer, 0x140003));
	for (int i = 0; i < 8; ++i) {
		int text = dialogWidget(iPlayer, 0x14000e) + i * 2;
		Create_WidgetText(text);
		SetDropShadow(text, true);
		SetAlignmentFlags(text, 3, 3);
		AddFrameToContainer(dialogWidget(iPlayer, 0x140002), text);
	}
	Create_WidgetText(dialogWidget(iPlayer, 0x14000c));
	SetDropShadow(dialogWidget(iPlayer, 0x14000c), true);
	SetAlignmentFlags(dialogWidget(iPlayer, 0x14000c), 3, 3);
	SetColor(dialogWidget(iPlayer, 0x14000c), 0x80d0d0d0);
	AddFrameToContainer(dialogWidget(iPlayer, 0x140002), dialogWidget(iPlayer, 0x14000c));
	AddFrameToContainer(iCon, dialogWidget(iPlayer, 0x140002));
}

extern "C" GAME_SECTION(GuiSupport_CreateWidgets) void GuiSupport_CreateWidgets(void)
{
	int iPlayer = GetCurrentCanvas();
	CreateFrameContainer(0x100000);
	GuiSupport_CreatePlayerCursors(0x100000, iPlayer);
	SetCanvasLayer(21, 0x100000);
	CreateFrameContainer(0x110000);
	GuiSupport_CreatePlayerFrames(0x110000, iPlayer);
	SetCanvasLayer(14, 0x110000);
	CreateFrameContainer(0x120000);
	GuiSupport_CreatePlayerDFrames(0x120000, iPlayer);
	SetCanvasLayer(19, 0x120000);
	CreateFrameContainer(0x130000);
	FUN_0049f040(0x130000, iPlayer);
	SetCanvasLayer(20, 0x130000);
	CreateFrameContainer(0x140000);
	GuiSupport_CreatePlayerMenus(0x140000, iPlayer);
	SetCanvasLayer(18, 0x140000);
}

extern "C" GAME_SECTION(GuiSupport_ClearWidgets) void GuiSupport_ClearWidgets(void)
{
	ClearCanvasLayer(21);
	ClearCanvasLayer(14);
	ClearCanvasLayer(19);
	ClearCanvasLayer(20);
	ClearCanvasLayer(18);
}

template<class T, T *(*construct)(T *)>
static inline bool createMenuWidget(HANDLE_ID id)
{
	bool result = false;
	EngineData *data = Engine_GetInstance()->mp_data;
	Canvas *canvas = data ? data->mp_Canvases[data->m_current_canvas] : 0;
	SetFacadeSize(sizeof(T));
	u32 size = GetFacadeSize();
	if (canvas && !IsObjectIdInUse(canvas, id)) {
		iHeap *heap = GetHeap(Engine_GetInstance(), HEAP_WIDGET);
		void *block = heap->__vtable->Allocate(heap, size);
		if (block) {
			T *object = construct((T *)operator_new(sizeof(T), block));
			result = AddObject(canvas, object, id) != 0;
			if (!result) {
				object->__vtable->Destroy(object, 2);
				heap = GetHeap(Engine_GetInstance(), HEAP_WIDGET);
				heap->__vtable->Free(heap, block);
			}
		}
	}
	return result;
}

GAME_SECTION(Create_WidgetHollowRectangle_) bool Create_WidgetHollowRectangle(HANDLE_ID id)
{
	return createMenuWidget<WidgetHollowRectangle, WidgetHollowRectangle_WidgetHollowRectangle>(id);
}

GAME_SECTION(Create_WidgetTextArea_) bool Create_WidgetTextArea(HANDLE_ID id)
{
	return createMenuWidget<WidgetTextArea, WidgetTextArea_WidgetTextArea>(id);
}

GAME_SECTION(Create_WidgetText_) bool Create_WidgetText(HANDLE_ID id)
{
	return createMenuWidget<WidgetText, WidgetText_WidgetText>(id);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004A0B60,
	"\tsw $3, 0x30($2)\n"
	"\tnop\n");
