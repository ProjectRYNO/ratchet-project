#include "common.h"
#include "game_section.h"
#include "projectgui/screenstate.h"

#include "menucallbacks.h"
#include "../../wad.h"
#include "projectgui/imagebuffer.h"

typedef void (*difficultyCallback_t)(void *);

typedef struct difficultyPlayer {
	/* 0x00 */ int state;
	/* 0x04 */ int cursor;
	/* 0x08 */ int flags;
	/* 0x0c */ int unlocked;
	/* 0x10 */ difficultyCallback_t command;
	/* 0x14 */ DataSourceImageBuffer *image;
	/* 0x18 */ DataSourceImageBuffer *background;
} difficultyPlayer_t;

typedef struct difficultyEntry {
	/* 0x00 */ int target;
	/* 0x04 */ int label;
	/* 0x08 */ int unknown;
	/* 0x0c */ difficultyCallback_t command;
	/* 0x10 */ int description;
	/* 0x14 */ int name;
} difficultyEntry_t;

typedef struct loadSlot {
	/* 0x00 */ int level;
	/* 0x04 */ int bolts;
	/* 0x08 */ int rank;
	/* 0x0c */ int elapsed;
	/* 0x10 */ u8 time[8];
	/* 0x18 */ int difficulty;
	/* 0x1c */ int reserved;
} loadSlot_t;

typedef struct loadSave {
	/* 0x000 */ u8 reserved[0x34];
	/* 0x034 */ loadSlot_t slots[4];
	/* 0x0b4 */ u8 data[0x130];
	/* 0x1e4 */ int saved;
} loadSave_t;

extern wadinfo g_wad __asm__("D_001C2040");
// Name the sole Panel handle directly so SN reloads its address at each use.
extern HANDLE_ID DialogDifficulty_Screen __asm__("DialogDifficulty_Screen");
#define DIFFICULTY_PANEL ((Panel *)&DialogDifficulty_Screen)
extern difficultyPlayer_t DialogDifficulty_PlayerData[4] __asm__("DialogDifficulty_PlayerData");
extern difficultyEntry_t difficulties[5] __asm__("D_3D2A00");
extern int difficultyStars[5][5] __asm__("D_3D2A78");
int defaultDifficulty __asm__("D_21FB10") GAME_GP_DATA = 0;
HANDLE_ID Panel_Element(Panel *, int) __asm__("Element");
char *msg_string(int) __asm__("msg_string");

extern "C" {
	void SetFrame(HANDLE_ID *, float, int);
	int GuiMain_GetBaseFrame(int);
	extern loadSave_t D_171948;
	void FUN_004d2d30();
	void DialogDifficulty_Deselect(int);
	void DialogDifficulty_Select(int);
	void GuiSupport_AttachFrame(int, int, int);
	void GuiSupport_SetFrameTarget___dupe2(int, int, int);
	void GuiSupport_ShowFrame(int, int);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	void GuiSupport_ActivateCursor(int, int, bool);
	void GuiSupport_ShowCursor(int, int);
	DataSourceImageBuffer *PIB_GetImage(fileblock *, int);
	void FastMemSet(void *, int, int);
	void GuiSupport_DetachFrame(int, int, int);
	void GuiSupport_HideFrame(int, int);
	void GuiSupport_DetachCursor(int, int, int, bool);
	void GuiSupport_HideCursor(int, int);
	void GuiSupport_SetCursorTarget___dupe2(int, int, int, bool);
	void DialogDifficulty_ClearWidgets();
	void PIB_DropImage(DataSourceImageBuffer *);
	void FUN_004d2bc0();
	void FUN_004d27f8();
	void GuiMain_NoInput(int, int, int);
	int GuiMain_GetMenuCommand(int);
	bool GuiMain_CursorPrev(int &, int, bool (*)(int));
	bool GuiMain_CursorNext(int &, int, bool (*)(int));
	short sound_CorePlay(u32, u32, void *);
	int sound_Update();
}

extern "C" {
	void FUN_004d2380(GuiState &);
	void Deinit___dupe27(GuiState &);
	void Update___dupe89(GuiState &);
	extern GuiState dialogDifficultyState0 __asm__("D_0031B650");
	int dialogDifficultyState0Ready __asm__("D_2219CC") GAME_GP_DATA = 0;
	extern GuiState dialogDifficultyState1 __asm__("D_0031B668");
	int dialogDifficultyState1Ready __asm__("D_2219D0") GAME_GP_DATA = 0;
	extern GuiState dialogDifficultyState2 __asm__("D_0031B680");
	int dialogDifficultyState2Ready __asm__("D_2219D4") GAME_GP_DATA = 0;
	extern GuiState dialogDifficultyState3 __asm__("D_0031B698");
	int dialogDifficultyState3Ready __asm__("D_2219D8") GAME_GP_DATA = 0;
	extern GuiState *dialogDifficultyStateTable[4] __asm__("D_21FB18");
}

extern "C" GAME_SECTION(GetDialogDifficultyState) GuiState &GetDialogDifficultyState(int index)
{
	if (!dialogDifficultyState0Ready) {
		initScreenState(&dialogDifficultyState0, FUN_004d2380, Deinit___dupe27, Update___dupe89, 0, 0);
		register int ready __asm__("$3") = 1;
		dialogDifficultyState0Ready = ready;
	}
	if (!dialogDifficultyState1Ready) {
		initScreenState(&dialogDifficultyState1, FUN_004d2380, Deinit___dupe27, Update___dupe89, 0, 0);
		register int ready __asm__("$3") = 1;
		dialogDifficultyState1Ready = ready;
	}
	if (!dialogDifficultyState2Ready) {
		initScreenState(&dialogDifficultyState2, FUN_004d2380, Deinit___dupe27, Update___dupe89, 0, 0);
		register int ready __asm__("$3") = 1;
		dialogDifficultyState2Ready = ready;
	}
	if (!dialogDifficultyState3Ready) {
		initScreenState(&dialogDifficultyState3, FUN_004d2380, Deinit___dupe27, Update___dupe89, 0, 0);
		register int ready __asm__("$3") = 1;
		dialogDifficultyState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, dialogDifficultyStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(DialogDifficulty_Init) void DialogDifficulty_Init()
{
	FastMemSet(DialogDifficulty_PlayerData, 0, sizeof(DialogDifficulty_PlayerData));
	// Retail repeatedly sets the first player slot only.
	for (int i = 0; i < 4; ++i)
		DialogDifficulty_PlayerData[0].state = 2;
}

extern "C" GAME_SECTION(DialogDifficulty_Show) void DialogDifficulty_Show(int player, difficultyCallback_t callback, int difficulty)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetDialogDifficultyState(player));
	StartThread___dupe3(GetDialogDifficultyState(player));
	SetCurrentCanvas(previous);
	DialogDifficulty_PlayerData[player].command = callback;
	defaultDifficulty = difficulty;
}

extern "C" GAME_SECTION(DialogDifficulty_Hide) void DialogDifficulty_Hide(int player)
{
	GuiSupport_DetachFrame(player, 1, DialogDifficulty_Screen);
	GuiSupport_HideFrame(player, 1);
	GuiSupport_DetachCursor(player, 3, DialogDifficulty_Screen, false);
	GuiSupport_HideCursor(player, 3);
	DialogDifficulty_PlayerData[player].state = 2;
}

extern "C" GAME_SECTION(DialogDifficulty_IsShown) bool DialogDifficulty_IsShown(int player)
{
	return (u32)DialogDifficulty_PlayerData[player].state < 2;
}

extern "C" GAME_SECTION(FUN_004d2380) void FUN_004d2380(GuiState &)
{
	int player = GetCurrentCanvas();
	difficultyPlayer_t &data = DialogDifficulty_PlayerData[player];
	if (defaultDifficulty >= 5)
		defaultDifficulty = 4;
	if (defaultDifficulty < 0)
		defaultDifficulty = 0;
	data.cursor = defaultDifficulty;
	data.state = 1;
	data.unlocked = 0;
	for (int i = 0; i < 4; ++i) {
		if (D_171948.slots[i].rank > 0) {
			data.unlocked = 1;
			break;
		}
	}
	if (data.cursor >= 4)
		data.unlocked = 1;
	FUN_004d2d30();
	GuiSupport_AttachFrame(player, 1, DialogDifficulty_Screen);
	GuiSupport_SetFrameTarget___dupe2(player, 1, Panel_Element(DIFFICULTY_PANEL, 4));
	GuiSupport_ShowFrame(player, 1);
	HANDLE_ID frame = DialogDifficulty_Screen;
	GuiSupport_AttachCursor(player, 3, frame, Panel_Element(DIFFICULTY_PANEL, 4), false);
	GuiSupport_ActivateCursor(player, 3, true);
	GuiSupport_ShowCursor(player, 3);
	for (int i = 0; i < 5; ++i)
		DialogDifficulty_Deselect(i);
	DialogDifficulty_Select(data.cursor);
	if (!data.unlocked) {
		SetColor(Panel_Element(DIFFICULTY_PANEL, difficulties[4].label), 0x80404040);
		for (int i = 0; i < 5; ++i)
			SetColor(Panel_Element(DIFFICULTY_PANEL, difficultyStars[4][i]), 0x80404040);
	}
	fileblock *plate = &g_wad.hud.gui_plates[5];
	data.image = PIB_GetImage(plate, -1);
	SetTexture(Panel_Element(DIFFICULTY_PANEL, 3), 1);
	SetRectangleDataSource(Panel_Element(DIFFICULTY_PANEL, 3), *data.image);
	data.background = PIB_GetImage(plate - 1, -1);
	SetTexture(Panel_Element(DIFFICULTY_PANEL, 2), 1);
	SetRectangleDataSource(Panel_Element(DIFFICULTY_PANEL, 14), *data.background);
	for (int i = 0; i < 5; ++i) {
		for (int j = 0; j < 5; ++j) {
			if (j <= i)
				SetTexture(Panel_Element(DIFFICULTY_PANEL, difficultyStars[i][j]), 0x7546);
			else
				SetVisibility(Panel_Element(DIFFICULTY_PANEL, difficultyStars[i][j]), false);
		}
	}
	data.flags = 1;
}

extern "C" GAME_SECTION(Deinit___dupe27) void Deinit___dupe27(GuiState &)
{
	difficultyPlayer_t &data = DialogDifficulty_PlayerData[GetCurrentCanvas()];
	data.flags = 0;
	DialogDifficulty_ClearWidgets();
	if (data.image) {
		PIB_DropImage(data.image);
		data.image = 0;
	}
	if (data.background) {
		PIB_DropImage(data.background);
		data.background = 0;
	}
}

extern "C" GAME_SECTION(Update___dupe89) void Update___dupe89(GuiState &state)
{
	difficultyPlayer_t &data = DialogDifficulty_PlayerData[GetCurrentCanvas()];
	switch (data.state) {
	case 1:
		data.state = 0;
		break;
	case 2:
		ExitState(&state);
		break;
	case 0:
		FUN_004d2bc0();
		break;
	}
	if (data.flags & 1)
		FUN_004d27f8();
}

extern "C" GAME_SECTION(FUN_004d27f8) void FUN_004d27f8()
{
	difficultyPlayer_t &data = DialogDifficulty_PlayerData[GetCurrentCanvas()];
	if (data.cursor >= 0) {
		SetText(Panel_Element(DIFFICULTY_PANEL, 5), msg_string(difficulties[data.cursor].description));
		data.flags &= ~1;
	}
}

extern "C" GAME_SECTION(FUN_004d2898) bool FUN_004d2898(int cursor)
{
	switch (cursor) {
	case 4: {
		difficultyPlayer_t &data = DialogDifficulty_PlayerData[GetCurrentCanvas()];
		return data.unlocked != 0;
	}
	default:
		return true;
	}
}

extern "C" GAME_SECTION(DialogDifficulty_Deselect) void DialogDifficulty_Deselect(int cursor)
{
	SetColor(Panel_Element(DIFFICULTY_PANEL, difficulties[cursor].label), 0x80969696);
	for (int j = 0; j < 5; ++j)
		SetColor(Panel_Element(DIFFICULTY_PANEL, difficultyStars[cursor][j]), 0x80969696);
}

extern "C" GAME_SECTION(DialogDifficulty_Select) void DialogDifficulty_Select(int cursor)
{
	SetColor(Panel_Element(DIFFICULTY_PANEL, difficulties[cursor].label), 0x80d0d0d0);
	for (int j = 0; j < 5; ++j)
		SetColor(Panel_Element(DIFFICULTY_PANEL, difficultyStars[cursor][j]), 0x8020f0f0);
	GuiSupport_SetCursorTarget___dupe2(GetCurrentCanvas(), 3, Panel_Element(DIFFICULTY_PANEL, difficulties[cursor].target), false);
}

extern "C" GAME_SECTION(DialogDifficulty_CMDDifficulty0) void DialogDifficulty_CMDDifficulty0(void *)
{
	DialogDifficulty_PlayerData[GetCurrentCanvas()].command((void *)0);
}

extern "C" GAME_SECTION(FUN_004d2ac0) void FUN_004d2ac0(void *)
{
	DialogDifficulty_PlayerData[GetCurrentCanvas()].command((void *)1);
}

extern "C" GAME_SECTION(FUN_004d2b00) void FUN_004d2b00(void *)
{
	DialogDifficulty_PlayerData[GetCurrentCanvas()].command((void *)2);
}

extern "C" GAME_SECTION(FUN_004d2b40) void FUN_004d2b40(void *)
{
	DialogDifficulty_PlayerData[GetCurrentCanvas()].command((void *)3);
}

extern "C" GAME_SECTION(FUN_004d2b80) void FUN_004d2b80(void *)
{
	DialogDifficulty_PlayerData[GetCurrentCanvas()].command((void *)4);
}

extern "C" GAME_SECTION(FUN_004d2bc0) void FUN_004d2bc0()
{
	int player = GetCurrentCanvas();
	difficultyPlayer_t &data = DialogDifficulty_PlayerData[player];
	bool changed = false;
	GuiMain_NoInput(player, 3, 4);
	switch (GuiMain_GetMenuCommand(4)) {
	case 1:
		if (data.cursor >= 0)
			difficulties[data.cursor].command((void *)-1);
		break;
	case 2:
		data.command((void *)-1);
		break;
	case 5:
		if (data.cursor >= 0) {
			DialogDifficulty_Deselect(data.cursor);
			changed = GuiMain_CursorPrev(data.cursor, 5, FUN_004d2898);
		}
		break;
	case 6:
		if (data.cursor >= 0) {
			DialogDifficulty_Deselect(data.cursor);
			changed = GuiMain_CursorNext(data.cursor, 5, FUN_004d2898);
		}
		break;
	}
	if (changed) {
		DialogDifficulty_Select(data.cursor);
		data.flags |= 1;
		sound_CorePlay(18, 0, 0);
		sound_Update();
	}
}

extern "C" GAME_SECTION(FUN_004d2d30) void FUN_004d2d30()
{
	int player = GetCurrentCanvas();
	difficultyPlayer_t &data = DialogDifficulty_PlayerData[player];
	Panel_Create(DIFFICULTY_PANEL, 56, -1);
	SetCanvasLayer(17, DialogDifficulty_Screen);
	SetFrame(&DialogDifficulty_Screen, GuiMain_GetBaseFrame(player), -1);
	SetText(Panel_Element(DIFFICULTY_PANEL, 6), 0);
	SetText(Panel_Element(DIFFICULTY_PANEL, 7), msg_string(0x177));
	SetText(Panel_Element(DIFFICULTY_PANEL, 8), msg_string(0x3782));
	// Keep the name field base separate for the strided message lookup.
	difficultyEntry_t *entries = difficulties;
	const char *names = (const char *)&difficulties + 0x14;
	for (int i = 0; i < 5; ++i) {
		SetText(Panel_Element(DIFFICULTY_PANEL, difficulties[i].label),
			msg_string(*(const int *)(names + i * sizeof(difficultyEntry_t))));
		for (int j = 0; j < 5; ++j)
			SetDropShadow(Panel_Element(DIFFICULTY_PANEL, difficultyStars[i][j]), true);
		if (i == 4) {
			if (data.unlocked)
				SetText(Panel_Element(DIFFICULTY_PANEL, entries[4].label), msg_string(entries[4].name));
			else
				SetText(Panel_Element(DIFFICULTY_PANEL, entries[4].label), msg_string(0x16f));
		}
	}
	SetTextAreaAutoScrollControl(Panel_Element(DIFFICULTY_PANEL, 5), true, true, true, false, false, false, false, 0);
	SetDropShadow(Panel_Element(DIFFICULTY_PANEL, 5), true);
	SetTextAreaScrollSpeeds(Panel_Element(DIFFICULTY_PANEL, 5), 0.00031f, 180, 10);
}

extern "C" GAME_SECTION(DialogDifficulty_ClearWidgets) void DialogDifficulty_ClearWidgets()
{
	ClearCanvasLayer(17);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D3018,
	"\taddu $2, $2, $5\n"
	"\tnop\n"
	"\tsb $2, -0x4000($28)\n"
	"\tnop\n"
	"\tsb $2, -0x4000($28)\n"
	"\tnop\n");

#undef DIFFICULTY_PANEL
