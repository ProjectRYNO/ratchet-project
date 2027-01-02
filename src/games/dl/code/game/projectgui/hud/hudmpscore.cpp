#include "common.h"
#include "types.h"
#include "game_section.h"
#include "projectgui/screenstate.h"

typedef struct hudScore {
	/* 0x00 */ int iShown;
	/* 0x04 */ int iTeamCount;
	/* 0x08 */ int iState;
	/* 0x0c */ void (*fcUpdateNumTeams)(void *);
	/* 0x10 */ int iBarFillMode;
	/* 0x14 */ char zTimer[12];
	/* 0x20 */ char vzScores[4][6];
	/* 0x38 */ u8 bUpdate;
} hudScore_t;

typedef struct scoreWidget {
	/* 0x00 */ int con;
	/* 0x04 */ int tgt;
	/* 0x08 */ int bar;
	/* 0x0c */ int bar2;
	/* 0x10 */ int score;
} scoreWidget_t;

typedef struct hudComplete {
	/* 0x000 */ int iState;
	/* 0x004 */ int iShown;
	/* 0x008 */ u8 missionAndStats[0x174];
} hudComplete_t;

typedef struct hudScoreTeam {
	/* 0x00 */ int team;
	/* 0x04 */ u8 local;
	/* 0x08 */ int points;
} hudScoreTeam_t;

extern "C" {
	int GuiMain_GetScreenMode(int);
	void Create___dupe3(int *, int, int);
	void HudMPScore_UpdateNumTeamsSplit(void *);
	bool SetCanvasLayer(int, int);
	bool SetTexture2(u32, int);
	bool SetDropShadow(u32, bool);
	bool SetAlignmentFlags(u32, u32, u32);
	extern float timerOffsets[] __asm__("D_3D1B98");
	extern char scoreFormat[] __asm__("D_21F788");
	hudScoreTeam_t *GuiMain_GetMPSortedTeam(int);
	u32 GuiMain_GetTeamColor(int, int);
	void GuiMain_FillTarget(int, int, float, float, int);
	bool SetVertexColors(u32, u32, u32, u32, u32);
	int GuiMain_GetMPMaxScore();
	int GuiMain_GetMPLocalTeamCount();
	bool SetScale(u32, float, float);
	bool SetColor(u32, u32);
	extern hudScore_t score __asm__("HudMPScore_CommonData");
	extern int HudMPScore_Panel;
	extern int *gNumLocalHeroes;
	extern scoreWidget_t PWidgetData[4];
	extern hudComplete_t HCD;
	extern char timerFormat[] __asm__("D_21F790");
	extern char zeroPrefix[] __asm__("D_21F7A0");
	extern char emptyPrefix[] __asm__("D_21F7A8");
	int sprintf(char *dst, const char *fmt, ...);
	int GuiMain_GetMPTime();
	int GuiMain_GetMPTeamCount();
	void FUN_004b1f38();
	void HudMPScore_ClearCommonWidgets();
	void HudMPScore_UpdateValues();
	void HudMPScore_UpdateDeltas();
	void HudMPScore_UpdateWidgets();
	void HudMPScore_UpdateTeamCount();
	void HudMPScore_UpdateTimer();
	void SetFrame(int *panel, float frame, int id);
	bool SetText(u32 id, char *text);
	void FastMemSet(void *dst, int value, int size);
	void ResetState(GuiState &state);
	void StartThread___dupe3(GuiState &state);
	void ExitState(GuiState &state);
	int GetCurrentCanvas();
	bool SetCurrentCanvas___dupe2(int player);
	bool ClearCanvasLayer(int layer);
	void GuiHud_PanelClosed(int player, int panel);
	bool GuiMain_IsMPDirty();
	u32 Element(int *panel, int element);
	bool SetVisibility(u32 id, bool value);
	bool GetScale(u32 id, float &x, float &y);
	bool GetPosition(u32 id, float &x, float &y);
	bool SetPosition(u32 id, float x, float y);
	bool GetBoundingRectangle(u32 id, float &left, float &top, float &right, float &bottom);
	bool SetRectLTRB(u32 id, float left, float top, float right, float bottom);

	void CommonInit___dupe3(GuiState &);
	void CommonDeinit___dupe3(GuiState &);
	void CommonUpdate___dupe3(GuiState &);
	extern GuiState hudMPScoreState __asm__("D_00309638");
	int hudMPScoreStateReady __asm__("D_221724") GAME_GP_DATA = 0;
	void Init___dupe11(GuiState &);
	void Deinit___dupe10(GuiState &);
	void Update___dupe72(GuiState &);
	extern GuiState menuSkinScreenState2 __asm__("D_00309690");
	int menuSkinScreenState2Ready __asm__("D_221734") GAME_GP_DATA = 0;
}

extern "C" GAME_SECTION(GetHudMPScoreState) GuiState &GetHudMPScoreState()
{
	if (!hudMPScoreStateReady) {
		initScreenState(&hudMPScoreState, CommonInit___dupe3, CommonDeinit___dupe3, CommonUpdate___dupe3, 0, 0);
		register int ready __asm__("$3") = 1;
		hudMPScoreStateReady = ready;
	}
	return hudMPScoreState;
}

extern "C" GAME_SECTION(HudMPScore_Init) void HudMPScore_Init()
{
	FastMemSet(&score, 0, sizeof(score));
	score.iTeamCount = -1;
}

extern "C" GAME_SECTION(HudMPScore_Show) void HudMPScore_Show(int player)
{
	if (!score.iShown) {
		int previous = GetCurrentCanvas();
		SetCurrentCanvas___dupe2(4);
		ResetState(GetHudMPScoreState());
		StartThread___dupe3(GetHudMPScoreState());
		SetCurrentCanvas___dupe2(previous);
	}
	score.iShown |= 1 << player;
}

extern "C" GAME_SECTION(HudMPScore_Hide) void HudMPScore_Hide(int player)
{
	score.iShown &= ~(1 << player);
	if (!score.iShown)
		score.iState = 2;
	else
		GuiHud_PanelClosed(player, 0x200);
}

extern "C" GAME_SECTION(CommonInit___dupe3) void CommonInit___dupe3(GuiState &state)
{
	FUN_004b1f38();
	score.iState = 1;
	score.bUpdate = true;
	if (score.iTeamCount > 0)
		HudMPScore_UpdateTeamCount();
}

extern "C" GAME_SECTION(CommonDeinit___dupe3) void CommonDeinit___dupe3(GuiState &state)
{
	HudMPScore_ClearCommonWidgets();
	for (int i = 0; i < *gNumLocalHeroes; ++i)
		GuiHud_PanelClosed(i, 0x200);
}

extern "C" GAME_SECTION(CommonUpdate___dupe3) void CommonUpdate___dupe3(GuiState &state)
{
	switch (score.iState) {
	case 0:
		break;
	case 1:
		score.iState = 0;
		break;
	case 2:
		ExitState(state);
		break;
	}
	HudMPScore_UpdateValues();
	if (score.bUpdate)
		HudMPScore_UpdateDeltas();
}

extern "C" GAME_SECTION(HudMPScore_UpdateValues) void HudMPScore_UpdateValues()
{
	if (GuiMain_IsMPDirty()) {
		score.bUpdate = true;
		int count = GuiMain_GetMPTeamCount() <? 4;
		if (count != score.iTeamCount) {
			SetFrame(&HudMPScore_Panel, 0.0f, -1);
			score.iTeamCount = count;
			HudMPScore_UpdateTeamCount();
		}
		HudMPScore_UpdateTimer();
	}
}

extern "C" GAME_SECTION(HudMPScore_UpdateDeltas) void HudMPScore_UpdateDeltas()
{
	HudMPScore_UpdateWidgets();
	score.bUpdate = false;
}

extern "C" GAME_SECTION(HudMPScore_UpdateWidgets) void HudMPScore_UpdateWidgets()
{
	for (int i = 0; i < score.iTeamCount; ++i) {
		hudScoreTeam_t *team = GuiMain_GetMPSortedTeam(i);
		u32 light = GuiMain_GetTeamColor(team->team, 1);
		u32 main = GuiMain_GetTeamColor(team->team, 0);
		GuiMain_GetTeamColor(team->team, 2);
		GuiMain_FillTarget(Element(&HudMPScore_Panel, PWidgetData[i].tgt), Element(&HudMPScore_Panel, PWidgetData[i].bar2), 1.0f, 0.0f, 0);
		SetVertexColors(Element(&HudMPScore_Panel, PWidgetData[i].bar), light, light, main, main);
		if (GuiMain_GetMPMaxScore()) {
			float ratio = (float)team->points / GuiMain_GetMPMaxScore();
			GuiMain_FillTarget(Element(&HudMPScore_Panel, PWidgetData[i].tgt), Element(&HudMPScore_Panel, PWidgetData[i].bar), ratio, 0.0f, score.iBarFillMode);
			SetColor(Element(&HudMPScore_Panel, PWidgetData[i].bar2), GuiMain_GetTeamColor(team->team, 2));
		} else {
			GuiMain_FillTarget(Element(&HudMPScore_Panel, PWidgetData[i].tgt), Element(&HudMPScore_Panel, PWidgetData[i].bar), 1.0f, 0.0f, 0);
		}
		sprintf(score.vzScores[i], scoreFormat, team->points);
		if (!score.iBarFillMode) {
			if (team->points >= 1000) {
				if (team->local)
					SetScale(Element(&HudMPScore_Panel, PWidgetData[i].score), 0.85f, 0.85f);
				else
					SetScale(Element(&HudMPScore_Panel, PWidgetData[i].score), 0.75f, 0.75f);
			}
		} else if (team->local && GuiMain_GetMPTeamCount() != GuiMain_GetMPLocalTeamCount()) {
			goto localColor;
		}
		SetColor(Element(&HudMPScore_Panel, PWidgetData[i].score), 0x80d0d0d0);
		continue;
	localColor:
		SetColor(Element(&HudMPScore_Panel, PWidgetData[i].score), 0x8020f0f0);
	}
}

extern "C" GAME_SECTION(HudMPScore_UpdateTeamCount) void HudMPScore_UpdateTeamCount()
{
	for (int i = 0; i < 4; ++i)
		SetVisibility(Element(&HudMPScore_Panel, PWidgetData[i].con), i < score.iTeamCount);
	score.fcUpdateNumTeams(0);
}

extern "C" GAME_SECTION(HudMPScore_UpdateTimer) void HudMPScore_UpdateTimer()
{
	int time = GuiMain_GetMPTime();
	int minutes = time / 60000;
	int seconds = (time % 60000) / 1000;
	sprintf(score.zTimer, timerFormat, minutes < 10 ? zeroPrefix : emptyPrefix, minutes,
		seconds < 10 ? zeroPrefix : emptyPrefix, seconds);
	SetText(Element(&HudMPScore_Panel, 25), score.zTimer);
	SetVisibility(Element(&HudMPScore_Panel, 25), time != -1);
}

extern "C" GAME_SECTION(HudMPScore_UpdateNumTeamsFull) void HudMPScore_UpdateNumTeamsFull(void *pArg)
{
	float sx, sy, x, y;
	float left, top, right, bottom;

	GetScale(Element(&HudMPScore_Panel, 3), sx, sy);
	float height = sy * (score.iTeamCount - 1);
	GetPosition(Element(&HudMPScore_Panel, 28), x, y);
	SetPosition(Element(&HudMPScore_Panel, 28), x, y + height);
	GetBoundingRectangle(Element(&HudMPScore_Panel, 1), left, top, right, bottom);
	SetRectLTRB(Element(&HudMPScore_Panel, 1), left, top, right, bottom + height);
}

extern "C" GAME_SECTION(HudMPScore_UpdateNumTeamsSplit) void HudMPScore_UpdateNumTeamsSplit(void *)
{
	float width, unused, gap, height;
	float left, top, right, bottom;
	float x, y;
	GetScale(Element(&HudMPScore_Panel, 3), width, unused);
	GetScale(Element(&HudMPScore_Panel, 31), gap, unused);
	float offset = width * 2.0f + gap;
	GetScale(Element(&HudMPScore_Panel, PWidgetData[0].tgt), unused, height);
	GetBoundingRectangle(Element(&HudMPScore_Panel, 1), left, top, right, bottom);
	if (score.iTeamCount > 0) {
		left -= offset;
		GetPosition(Element(&HudMPScore_Panel, 26), x, y);
		SetPosition(Element(&HudMPScore_Panel, 26), x - offset, y);
	}
	if (score.iTeamCount > 1) {
		right += offset;
		GetPosition(Element(&HudMPScore_Panel, 27), x, y);
		SetPosition(Element(&HudMPScore_Panel, 27), x + offset, y);
	}
	SetRectLTRB(Element(&HudMPScore_Panel, 1), left, top, right, bottom);
	SetVisibility(Element(&HudMPScore_Panel, 29), score.iTeamCount >= 3);
	SetVisibility(Element(&HudMPScore_Panel, 28), score.iTeamCount >= 4);
	switch (score.iTeamCount) {
	case 1:
		GetBoundingRectangle(Element(&HudMPScore_Panel, 3), left, top, unused, bottom);
		GetBoundingRectangle(Element(&HudMPScore_Panel, 33), unused, unused, right, unused);
		SetRectLTRB(Element(&HudMPScore_Panel, PWidgetData[0].tgt), left, top, right, bottom);
		GetPosition(Element(&HudMPScore_Panel, PWidgetData[0].score), unused, y);
		GetPosition(Element(&HudMPScore_Panel, 31), x, unused);
		SetPosition(Element(&HudMPScore_Panel, PWidgetData[0].score), x, y);
		break;
	case 2:
		GetBoundingRectangle(Element(&HudMPScore_Panel, 3), left, top, unused, bottom);
		GetBoundingRectangle(Element(&HudMPScore_Panel, 33), unused, unused, right, unused);
		SetRectLTRB(Element(&HudMPScore_Panel, PWidgetData[0].tgt), left, top, right, bottom);
		GetPosition(Element(&HudMPScore_Panel, PWidgetData[0].score), unused, y);
		GetPosition(Element(&HudMPScore_Panel, 31), x, unused);
		SetPosition(Element(&HudMPScore_Panel, PWidgetData[0].score), x, y);
		GetBoundingRectangle(Element(&HudMPScore_Panel, 34), left, top, unused, bottom);
		GetBoundingRectangle(Element(&HudMPScore_Panel, 35), unused, unused, right, unused);
		SetRectLTRB(Element(&HudMPScore_Panel, PWidgetData[1].tgt), left, top, right, bottom);
		GetPosition(Element(&HudMPScore_Panel, PWidgetData[1].score), unused, y);
		GetPosition(Element(&HudMPScore_Panel, 32), x, unused);
		SetPosition(Element(&HudMPScore_Panel, PWidgetData[1].score), x, y);
		break;
	case 3:
		GetBoundingRectangle(Element(&HudMPScore_Panel, 3), left, top, unused, bottom);
		GetBoundingRectangle(Element(&HudMPScore_Panel, 33), unused, unused, right, unused);
		SetRectLTRB(Element(&HudMPScore_Panel, PWidgetData[0].tgt), left, top, right, bottom);
		GetPosition(Element(&HudMPScore_Panel, PWidgetData[0].score), unused, y);
		GetPosition(Element(&HudMPScore_Panel, 31), x, unused);
		SetPosition(Element(&HudMPScore_Panel, PWidgetData[0].score), x, y);
		GuiMain_FillTarget(Element(&HudMPScore_Panel, 34), Element(&HudMPScore_Panel, PWidgetData[1].tgt), 1.0f, 0.0f, 0);
		GetPosition(Element(&HudMPScore_Panel, PWidgetData[2].score), x, y);
		SetPosition(Element(&HudMPScore_Panel, PWidgetData[1].score), x, y);
		GuiMain_FillTarget(Element(&HudMPScore_Panel, 35), Element(&HudMPScore_Panel, PWidgetData[2].tgt), 1.0f, 0.0f, 0);
		GetPosition(Element(&HudMPScore_Panel, PWidgetData[3].score), x, y);
		SetPosition(Element(&HudMPScore_Panel, PWidgetData[2].score), x, y);
		break;
	}
}

extern "C" GAME_SECTION(FUN_004b1f38) void FUN_004b1f38()
{
	int mode = GuiMain_GetScreenMode(0);
	switch (mode) {
	case 0:
	case 2:
		Create___dupe3(&HudMPScore_Panel, 21, -1);
		score.fcUpdateNumTeams = HudMPScore_UpdateNumTeamsFull;
		score.iBarFillMode = 0;
		break;
	case 1:
	case 3:
	case 4:
		Create___dupe3(&HudMPScore_Panel, 22, -1);
		score.fcUpdateNumTeams = HudMPScore_UpdateNumTeamsSplit;
		score.iBarFillMode = 4;
		break;
	}
	SetCanvasLayer(5, HudMPScore_Panel);
	SetTexture2(Element(&HudMPScore_Panel, 24), 0x7586);
	SetVisibility(Element(&HudMPScore_Panel, 24), false);
	SetDropShadow(Element(&HudMPScore_Panel, 24), true);
	SetAlignmentFlags(Element(&HudMPScore_Panel, 25), 1, 2);
	float x, y;
	GetPosition(Element(&HudMPScore_Panel, 25), x, y);
	SetPosition(Element(&HudMPScore_Panel, 25), x + timerOffsets[mode], y);
	SetVisibility(Element(&HudMPScore_Panel, 25), false);
	for (int i = 0; i < 4; ++i)
		SetText(Element(&HudMPScore_Panel, PWidgetData[i].score), score.vzScores[i]);
}

extern "C" GAME_SECTION(HudMPScore_ClearCommonWidgets) void HudMPScore_ClearCommonWidgets()
{
	ClearCanvasLayer(5);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004B2158,
	"\taddu $2, $2, $5\n"
	"\tnop\n");

extern "C" GAME_SECTION(GetMenuSkinScreenState2) GuiState &GetMenuSkinScreenState2()
{
	if (!menuSkinScreenState2Ready) {
		initScreenState(&menuSkinScreenState2, Init___dupe11, Deinit___dupe10, Update___dupe72, 0, 0);
		register int ready __asm__("$3") = 1;
		menuSkinScreenState2Ready = ready;
	}
	return menuSkinScreenState2;
}

extern "C" GAME_SECTION(FUN_004b21c0) void FUN_004b21c0(int player)
{
	if (!HCD.iShown) {
		FastMemSet(&HCD, 0, sizeof(HCD));
		int previous = GetCurrentCanvas();
		SetCurrentCanvas___dupe2(4);
		ResetState(GetMenuSkinScreenState2());
		StartThread___dupe3(GetMenuSkinScreenState2());
		SetCurrentCanvas___dupe2(previous);
	}
	HCD.iShown |= 1 << player;
}
