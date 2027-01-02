#include "common.h"
#include "types.h"
#include "game_section.h"
#include "projectgui/screenstate.h"
#include "ige/core/core.h"
#include "ige/facadeapi/facadeApi.h"
#include "guber/Hero.h"
extern Hero *heroes[10] __asm__("g_Hero");
extern int g_gameRules __asm__("g_gameRules");
extern u8 SettingsWide[] __asm__("D_171DEB");
extern const float singlePos[5][2] __asm__("D_3D14F0");
extern const float splitPos[4][3][2] __asm__("D_3D1518");
extern const float widePos[4][3][2] __asm__("D_3D1578");
extern char timerFormat[] __asm__("D_3D14A8");
extern const float tickerWidth[] __asm__("D_3D14C0");
extern const float tickerTextScale[] __asm__("D_3D14D8");
extern const float promptPos[][2] __asm__("D_3D15D8");
extern const float promptTextScale[] __asm__("D_3D1640");
extern const float pickupPos[][2] __asm__("D_3D1658");
extern const float timerPos[][2] __asm__("D_3D1680");
extern const float scorePos[][2] __asm__("D_3D16A8");
extern "C" int GUI_GetPlayerScreenMode(int);
extern "C" u32 GuiMain_GetPlayerColor(int, int);
extern const float promptWidth[] __asm__("D_3D1600");
extern const float promptDuration[][2] __asm__("D_3D1618");
extern "C" {
int sprintf(char *, const char *, ...);
u32 strlen(const char *);
int GuiMain_GetScreenMode(int);
void GuiMain_SetModeBits(int, int);
}

struct HudInfo_SpecialKillsData_s {
	/* 0x00 */ int iType;
	/* 0x04 */ float fTime;
};
void setVisible(int, u8) __asm__("SetVisibility");
extern HudInfo_SpecialKillsData_s singleKills[5] __asm__("HudInfo_SpecialKillsData");
extern HudInfo_SpecialKillsData_s multiKills[4][5] __asm__("D_00307A90");
int numLocalPlayers __asm__("numLocalPlayers") GAME_GP_DATA = 0;
float lerp(float, float, float) __asm__("Lerp___dupe2");
extern "C" {
float FastAddRots(float, float);
u32 FastTweenColor(u32, u32, float);
int HudAmmo_IsQuickSelectOpen(int);
}


struct HudInfo_MasterData_s {
	/* 0x00 */ int iShown;
	/* 0x04 */ u32 iWarnColor;
	/* 0x08 */ float fWarnLerp;
	/* 0x0c */ float fWarnSize;
	/* 0x10 */ float fPunchLerp;
	/* 0x14 */ float fPunchZoom;
	/* 0x18 */ u32 iPunchColor;
	/* 0x1c */ int iTickerTime;
	/* 0x20 */ int iTickerVis;
	/* 0x24 */ int iUpdate;
};

struct HudInfo_PlayerData_s {
	/* 0x00 */ int iUpdate;
	/* 0x04 */ int lastScore;
	/* 0x08 */ int timeSinceScoreChange;
	/* 0x0c */ int scoreChangeAmount;
	/* 0x10 */ char zPickupString[96];
	/* 0x70 */ char zTimerTime[32];
	/* 0x90 */ char zScorePoints[32];
	/* 0xb0 */ char zScoreMax[32];
	/* 0xd0 */ float fPromptLerp;
	/* 0xd4 */ float fPickupLerp;
	/* 0xd8 */ float fTimerLerp;
	/* 0xdc */ float fScoreLerp;
	/* 0xe0 */ float fScoreColorRot;
	/* 0xe4 */ int iTickerTime;
	/* 0xe8 */ int iTickerVis;
};

extern HudInfo_MasterData_s master __asm__("HudInfo_MasterData");
extern HudInfo_PlayerData_s players[4] __asm__("D_00307B58");
extern int g_gameType __asm__("g_gameType");
void setTarget(int, int, int) __asm__("GuiSupport_SetDFrameTarget___dupe2");
extern "C" {
void FastMemSet(void *, int, int);
void GuiSupport_HideDFrame(int, int);
void GuiSupport_ShowDFrame(int, int);
void GuiHud_PanelClosed(int, int);
int GuiMain_UpdateInOut(int &, int &, int);
float SubLerp(float, float, float);
void GuiMain_ClearModeBits(int, int);
void HudInfo_UpdateTicker(void);
void HudInfo_UpdateWarning(void);
void HudInfo_UpdateSpecialKill(void);
void HudInfo_UpdatePrompt(void);
void HudInfo_UpdatePickup(void);
void HudInfo_UpdateTimer(void);
void HudInfo_UpdateScore(void);
void HudInfo_UpdatePlayerTicker(void);
}

extern "C" {
	void MasterInit(GuiState &);
	void MasterDeinit(GuiState &);
	void MasterUpdate(GuiState &);
	extern GuiState hudInfoState __asm__("D_003079F0");
	int hudInfoStateReady __asm__("D_2215F8") GAME_GP_DATA = 0;
	void PlayerInit(GuiState &);
	void PlayerDeinit(GuiState &);
	void PlayerUpdate(GuiState &);
	extern GuiState hudInfoState___dupe20 __asm__("D_00307A08");
	int hudInfoState___dupe20Ready __asm__("D_2215FC") GAME_GP_DATA = 0;
	extern GuiState hudInfoState___dupe21 __asm__("D_00307A20");
	int hudInfoState___dupe21Ready __asm__("D_221600") GAME_GP_DATA = 0;
	extern GuiState hudInfoState___dupe22 __asm__("D_00307A38");
	int hudInfoState___dupe22Ready __asm__("D_221604") GAME_GP_DATA = 0;
	extern GuiState hudInfoState___dupe23 __asm__("D_00307A50");
	int hudInfoState___dupe23Ready __asm__("D_221608") GAME_GP_DATA = 0;
	extern GuiState *hudInfoState___dupe2Table[4] __asm__("D_21F680");
}

extern "C" GAME_SECTION(GetHudInfoState) GuiState &GetHudInfoState()
{
	if (!hudInfoStateReady) {
		initScreenState(&hudInfoState, MasterInit, MasterDeinit, MasterUpdate, 0, 0);
		register int ready __asm__("$3") = 1;
		hudInfoStateReady = ready;
	}
	return hudInfoState;
}

extern "C" GAME_SECTION(MasterInit) void MasterInit(GuiState &rThis)
{
	master.fWarnLerp = 0.0f;
	master.iTickerTime = 0;
	master.iUpdate = 0;
	for (int i = 0; i < 10; ++i)
		if (heroes[i] && heroes[i]->isLocal)
			numLocalPlayers++;
	CreateFrameContainer(0xe0000);
	Create_WidgetTextArea(0xe0002);
	SetDropShadow(0xe0002, true);
	SetColor(0xe0002, 0x80d0d0d0);
	SetAlpha(0xe0002, 0.0f);
	SetWidgetTextAreaAlignment(0xe0002, (eX_WINDOWTEXT_ALIGNMENT)1, (eY_WINDOWTEXT_ALIGNMENT)1);
	SetWidgetTextAreaControlFlags(0xe0002, 0x1000, true);
	float y = 0.9f;
	if (!g_gameType && g_gameRules == 1)
		y -= 0.5f;
	SetPosition(0xe0002, 0.5f, y);
	SetScale(0xe0002, 0.40625f, 1.0f);
	AddFrameToContainer(0xe0000, 0xe0002);
	Create_WidgetText(0xe0001);
	SetPosition(0xe0001, 0.5f, 0.47f);
	SetControlFlags(0xe0001, 0x40, 1);
	SetVisibility(0xe0001, false);
	AddFrameToContainer(0xe0000, 0xe0001);
	if (numLocalPlayers >= 2) {
		if (numLocalPlayers == 2 && *SettingsWide) {
			for (int j = 0; j < 4; ++j) {
				for (int i = 0; i < 3; ++i) {
					int id = 0xe0003 + 3 * j + i;
					Create_WidgetRectangle(id);
					SetPosition(id, widePos[j][i][0], widePos[j][i][1]);
					SetColor(id, 0x80d0d0d0);
					SetVisibility(id, false);
					SetScale(id, 0.034375f, 0.05f);
					AddFrameToContainer(0xe0000, id);
				}
			}
		} else {
			for (int j = 0; j < 4; ++j) {
				for (int i = 0; i < 3; ++i) {
					int id = 0xe0003 + 3 * j + i;
					Create_WidgetRectangle(id);
					SetPosition(id, splitPos[j][i][0], splitPos[j][i][1]);
					SetColor(id, 0x80d0d0d0);
					SetVisibility(id, false);
					SetScale(id, 0.05f, 0.05f);
					AddFrameToContainer(0xe0000, id);
				}
			}
		}
	} else {
		for (int i = 0; i < 5; ++i) {
			int id = 0xe0003 + i;
			Create_WidgetRectangle(id);
			SetPosition(id, singlePos[i][0], singlePos[i][1]);
			SetColor(id, 0x80d0d0d0);
			SetVisibility(id, false);
			SetScale(id, 0.05f, 0.05f);
			AddFrameToContainer(0xe0000, id);
		}
	}
	SetCanvasLayer(22, 0xe0000);
}

extern "C" GAME_SECTION(MasterDeinit) void MasterDeinit(GuiState &rThis)
{
	if (master.iTickerTime || master.iTickerVis) {
		master.iTickerTime = 0;
		master.iTickerVis = 0;
		GuiSupport_HideDFrame(4, 0);
	}
	ClearCanvasLayer(22);
}

extern "C" GAME_SECTION(MasterUpdate) void MasterUpdate(GuiState &rThis)
{
	if (master.iUpdate & 2)
		HudInfo_UpdateTicker();
	if (master.iUpdate & 1)
		HudInfo_UpdateWarning();
	if (master.iUpdate & 4)
		HudInfo_UpdateSpecialKill();
}

extern "C" GAME_SECTION(HudInfo_UpdateTicker) void HudInfo_UpdateTicker(void)
{
	int result = GuiMain_UpdateInOut(master.iTickerTime, master.iTickerVis, 25);
	if (result == 1)
		setTarget(4, 0, 0xe0002);
	float alpha = master.iTickerVis / 25.0f;
	SetAlpha(0xe0002, SubLerp(alpha, 0.8f, 1.0f));
	if (alpha > 0.0f)
		GuiSupport_ShowDFrame(4, 0);
	else
		GuiSupport_HideDFrame(4, 0);
	if (result == 2)
		master.iUpdate &= ~2;
}

extern "C" GAME_SECTION(HudInfo_UpdateWarning) void HudInfo_UpdateWarning(void)
{
	master.fWarnLerp -= 0.05f;
	if (master.fWarnLerp <= 0.0f) {
		master.fPunchLerp = 0.0f;
		SetVisibility(0xe0001, false);
		master.iUpdate &= ~1;
		return;
	}
	u32 iColor = master.iWarnColor;
	float fSize = master.fWarnSize;
	if (master.fPunchLerp > 0.0f) {
		iColor = FastTweenColor(iColor, master.iPunchColor, master.fPunchLerp);
		fSize *= lerp(1.0f, master.fPunchZoom, master.fPunchLerp);
		master.fPunchLerp = (master.fPunchLerp - 0.1f) >? 0.0f;
	}
	if (master.fWarnLerp < 1.0f) {
		iColor = ((int)((iColor >> 24) * master.fWarnLerp) << 24) | (iColor & 0xffffff);
		fSize *= lerp(2.0f, 1.0f, master.fWarnLerp);
		SetDropShadowColor(0xe0001, (int)(master.fWarnLerp * 64.0f) << 24);
	}
	if (master.fWarnLerp < 1.0f || master.fPunchLerp > 0.0f) {
		SetColor(0xe0001, iColor);
		SetScale(0xe0001, fSize, fSize);
	}
}

extern "C" GAME_SECTION(HudMPInfo_PrintSpecialKill) void HudMPInfo_PrintSpecialKill(int iPlayer, int iType, int iCount)
{
	master.iUpdate |= 4;
	if (numLocalPlayers >= 2) {
		if (numLocalPlayers == 2 && iPlayer == 1)
			iPlayer = 2;
		if (numLocalPlayers == 3) {
			if (iPlayer == 1)
				iPlayer = 2;
			else if (iPlayer == 2)
				iPlayer = 3;
		}
		for (int i = 2; i > 0; --i) {
			multiKills[iPlayer][i].iType = multiKills[iPlayer][i - 1].iType;
			multiKills[iPlayer][i].fTime = multiKills[iPlayer][i - 1].fTime;
			SetTexture(0xe0003 + iPlayer * 3 + i, multiKills[iPlayer][i].iType);
		}
		SetTexture(0xe0003 + iPlayer * 3, iType);
		multiKills[iPlayer][0].iType = iType;
		multiKills[iPlayer][0].fTime = 6.0f;
	} else {
		for (int i = 4; i > 0; --i) {
			singleKills[i].iType = singleKills[i - 1].iType;
			singleKills[i].fTime = singleKills[i - 1].fTime;
			SetTexture(0xe0003 + i, singleKills[i].iType);
		}
		SetTexture(0xe0003, iType);
		singleKills[0].iType = iType;
		singleKills[0].fTime = 6.0f;
	}
}

extern "C" GAME_SECTION(HudInfo_UpdateSpecialKill) void HudInfo_UpdateSpecialKill(void)
{
	bool bUpdate = false;
	if (numLocalPlayers >= 2) {
		for (int j = 0; j < 4; ++j) {
			for (int i = 0; i < 3; ++i) {
				if (multiKills[j][i].fTime > 0.0f) {
					bUpdate = true;
					setVisible(0xe0003 + j * 3 + i, (u8)(HudAmmo_IsQuickSelectOpen(j) ^ 1));
					multiKills[j][i].fTime -= 1.0f / 60.0f;
				} else {
					SetVisibility(0xe0003 + j * 3 + i, false);
				}
			}
		}
	} else {
		for (int i = 0; i < 5; ++i) {
			if (singleKills[i].fTime > 0.0f) {
				bUpdate = true;
				setVisible(0xe0003 + i, (u8)(HudAmmo_IsQuickSelectOpen(i) ^ 1));
				singleKills[i].fTime -= 1.0f / 60.0f;
			} else {
				SetVisibility(0xe0003 + i, false);
			}
		}
	}
	if (!bUpdate)
		master.iUpdate &= ~4;
}

extern "C" GAME_SECTION(GetHudInfoState___dupe2) GuiState &GetHudInfoState___dupe2(int index)
{
	if (!hudInfoState___dupe20Ready) {
		initScreenState(&hudInfoState___dupe20, PlayerInit, PlayerDeinit, PlayerUpdate, 0, 0);
		register int ready __asm__("$3") = 1;
		hudInfoState___dupe20Ready = ready;
	}
	if (!hudInfoState___dupe21Ready) {
		initScreenState(&hudInfoState___dupe21, PlayerInit, PlayerDeinit, PlayerUpdate, 0, 0);
		register int ready __asm__("$3") = 1;
		hudInfoState___dupe21Ready = ready;
	}
	if (!hudInfoState___dupe22Ready) {
		initScreenState(&hudInfoState___dupe22, PlayerInit, PlayerDeinit, PlayerUpdate, 0, 0);
		register int ready __asm__("$3") = 1;
		hudInfoState___dupe22Ready = ready;
	}
	if (!hudInfoState___dupe23Ready) {
		initScreenState(&hudInfoState___dupe23, PlayerInit, PlayerDeinit, PlayerUpdate, 0, 0);
		register int ready __asm__("$3") = 1;
		hudInfoState___dupe23Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, hudInfoState___dupe2Table, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(PlayerInit) void PlayerInit(GuiState &rThis)
{
	int iPlayer = GetCurrentCanvas();
	int iMode = GUI_GetPlayerScreenMode(iPlayer);
	HudInfo_PlayerData_s *pData = &players[iPlayer];
	u32 iColorA = ((int)((GuiMain_GetPlayerColor(iPlayer, 3) >> 24) * 0.5f) << 24)
		| (GuiMain_GetPlayerColor(iPlayer, 3) & 0xffffff);
	u32 iColorB = ((int)((GuiMain_GetPlayerColor(iPlayer, 0) >> 24) * 0.5f) << 24)
		| (GuiMain_GetPlayerColor(iPlayer, 0) & 0xffffff);
	u32 iColorC = ((int)((GuiMain_GetPlayerColor(iPlayer, 2) >> 24) * 0.5f) << 24)
		| (GuiMain_GetPlayerColor(iPlayer, 2) & 0xffffff);
	pData->fPromptLerp = 0.0f;
	pData->fPickupLerp = 0.0f;
	pData->fTimerLerp = 0.0f;
	pData->fScoreLerp = 0.0f;
	CreateFrameContainer(0xe0000);

	Create_WidgetText(0xe0007);
	SetPosition(0xe0007, timerPos[iMode][0], timerPos[iMode][1]);
	SetScale(0xe0007, 0.8f, 0.8f);
	SetDropShadow(0xe0007, true);
	SetAlignmentFlags(0xe0007, 3, 3);
	SetVisibility(0xe0007, false);
	AddFrameToContainer(0xe0000, 0xe0007);

	Create_WidgetText(0xe0008);
	SetPosition(0xe0008, timerPos[iMode][0], timerPos[iMode][1] + 0.04f);
	SetScale(0xe0008, 1.2f, 1.2f);
	SetDropShadow(0xe0008, true);
	SetAlignmentFlags(0xe0008, 3, 3);
	SetVisibility(0xe0008, false);
	SetText(0xe0008, players[iPlayer].zTimerTime);
	AddFrameToContainer(0xe0000, 0xe0008);

	Create_WidgetText(0xe0009);
	SetPosition(0xe0009, scorePos[iMode][0], scorePos[iMode][1]);
	SetScale(0xe0009, 0.8f, 0.8f);
	SetDropShadow(0xe0009, true);
	SetAlignmentFlags(0xe0009, 2, 3);
	SetVisibility(0xe0009, false);
	AddFrameToContainer(0xe0000, 0xe0009);

	Create_WidgetText(0xe000b);
	SetPosition(0xe000b, scorePos[iMode][0] + 0.1f, scorePos[iMode][1] + 0.04f);
	SetScale(0xe000b, 1.2f, 1.2f);
	SetDropShadow(0xe000b, true);
	SetAlignmentFlags(0xe000b, 2, 3);
	SetVisibility(0xe000b, false);
	SetText(0xe000b, players[iPlayer].zScoreMax);
	AddFrameToContainer(0xe0000, 0xe000b);

	Create_WidgetText(0xe000a);
	SetPosition(0xe000a, scorePos[iMode][0], scorePos[iMode][1] + 0.04f);
	SetScale(0xe000a, 1.2f, 1.2f);
	SetDropShadow(0xe000a, true);
	SetAlignmentFlags(0xe000a, 3, 3);
	SetVisibility(0xe000a, false);
	SetText(0xe000a, players[iPlayer].zScorePoints);
	AddFrameToContainer(0xe0000, 0xe000a);

	Create_WidgetRectangle(0xe0002);
	SetPosition(0xe0002, promptPos[iMode][0], promptPos[iMode][1] + 0.0f);
	SetVertexColors(0xe0002, iColorA, iColorB, iColorB, iColorC);
	SetAlpha(0xe0002, 0.0f);
	AddFrameToContainer(0xe0000, 0xe0002);

	Create_WidgetHollowRectangle(0xe0003);
	SetPosition(0xe0003, promptPos[iMode][0], promptPos[iMode][1] + 0.0f);
	SetColor(0xe0003, 0x80969696);
	SetInsets(0xe0003, 0.00390625f, 0.00520832045f);
	SetAlpha(0xe0003, 0.0f);
	AddFrameToContainer(0xe0000, 0xe0003);

	Create_WidgetTextArea(0xe0001);
	SetPosition(0xe0001, promptPos[iMode][0], promptPos[iMode][1]);
	SetTextScale(0xe0001, promptTextScale[iMode]);
	SetScale(0xe0001, promptWidth[iMode], 1.0f);
	SetColor(0xe0001, 0x80d0d0d0);
	SetDropShadow(0xe0001, true);
	SetWidgetTextAreaAlignment(0xe0001, (eX_WINDOWTEXT_ALIGNMENT)1, (eY_WINDOWTEXT_ALIGNMENT)1);
	SetAlpha(0xe0001, 0.0f);
	SetWidgetTextAreaControlFlags(0xe0001, 0x1000, true);
	AddFrameToContainer(0xe0000, 0xe0001);

	Create_WidgetRectangle(0xe0005);
	SetPosition(0xe0005, pickupPos[iMode][0], pickupPos[iMode][1] + 0.0f);
	SetVertexColors(0xe0005, iColorA, iColorB, iColorB, iColorC);
	SetAlpha(0xe0005, 0.0f);
	AddFrameToContainer(0xe0000, 0xe0005);

	Create_WidgetHollowRectangle(0xe0006);
	SetPosition(0xe0006, pickupPos[iMode][0], pickupPos[iMode][1] + 0.0f);
	SetColor(0xe0006, 0x80969696);
	SetInsets(0xe0006, 0.00390625f, 0.00520832045f);
	SetAlpha(0xe0006, 0.0f);
	AddFrameToContainer(0xe0000, 0xe0006);

	Create_WidgetTextArea(0xe0004);
	SetPosition(0xe0004, pickupPos[iMode][0], pickupPos[iMode][1]);
	SetTextScale(0xe0004, promptTextScale[iMode]);
	SetScale(0xe0004, promptWidth[iMode], 1.0f);
	SetColor(0xe0004, 0x80d0d0d0);
	SetText(0xe0004, players[iPlayer].zPickupString);
	SetDropShadow(0xe0004, true);
	SetWidgetTextAreaAlignment(0xe0004, (eX_WINDOWTEXT_ALIGNMENT)1, (eY_WINDOWTEXT_ALIGNMENT)1);
	SetAlpha(0xe0004, 0.0f);
	SetWidgetTextAreaControlFlags(0xe0004, 0x1000, true);
	AddFrameToContainer(0xe0000, 0xe0004);

	if (g_gameType == 1) {
		Create_WidgetTextArea(0xe000c);
		SetDropShadow(0xe000c, true);
		SetColor(0xe000c, 0x80d0d0d0);
		SetAlpha(0xe000c, 0.0f);
		SetWidgetTextAreaAlignment(0xe000c, (eX_WINDOWTEXT_ALIGNMENT)1, (eY_WINDOWTEXT_ALIGNMENT)1);
		SetWidgetTextAreaControlFlags(0xe000c, 0x1000, true);
		float fY = 0.9f;
		if (!g_gameType && g_gameRules == 1)
			fY -= 0.5f;
		SetPosition(0xe000c, 0.5f, fY);
		SetTextScale(0xe000c, tickerTextScale[iMode]);
		SetScale(0xe000c, tickerWidth[iMode], 1.0f);
		AddFrameToContainer(0xe0000, 0xe000c);
	}
	SetCanvasLayer(22, 0xe0000);
}

extern "C" GAME_SECTION(PlayerDeinit) void PlayerDeinit(GuiState &rThis)
{
	int iPlayer = GetCurrentCanvas();
	if (players[iPlayer].iTickerTime || players[iPlayer].iTickerVis) {
		players[iPlayer].iTickerTime = 0;
		players[iPlayer].iTickerVis = 0;
		GuiSupport_HideDFrame(iPlayer, 0);
	}
	ClearCanvasLayer(22);
	GuiHud_PanelClosed(GetCurrentCanvas(), 0x20);
}

extern "C" GAME_SECTION(PlayerUpdate) void PlayerUpdate(GuiState &rThis)
{
	HudInfo_PlayerData_s *pData = &players[GetCurrentCanvas()];
	if (pData->iUpdate & 1)
		HudInfo_UpdatePrompt();
	if (pData->iUpdate & 2)
		HudInfo_UpdatePickup();
	if (pData->iUpdate & 4)
		HudInfo_UpdateTimer();
	if (pData->iUpdate & 8)
		HudInfo_UpdateScore();
	if (pData->iUpdate & 16)
		HudInfo_UpdatePlayerTicker();
}

extern "C" GAME_SECTION(HudInfo_UpdatePrompt) void HudInfo_UpdatePrompt(void)
{
	int iPlayer = GetCurrentCanvas();
	players[iPlayer].fPromptLerp -= 0.04f;
	float alpha = (players[iPlayer].fPromptLerp <? 1.0f) >? 0.0f;
	SetAlpha(0xe0001, alpha);
	SetAlpha(0xe0002, alpha);
	SetAlpha(0xe0003, alpha);
	if (players[iPlayer].fPromptLerp <= 0.0f) {
		players[iPlayer].iUpdate &= ~1;
		GuiMain_ClearModeBits(iPlayer, 0x40);
	}
}

extern "C" GAME_SECTION(HudInfo_UpdatePickup) void HudInfo_UpdatePickup(void)
{
	int iPlayer = GetCurrentCanvas();
	players[iPlayer].fPickupLerp -= 0.04f;
	float alpha = (players[iPlayer].fPickupLerp <? 1.0f) >? 0.0f;
	SetAlpha(0xe0004, alpha);
	SetAlpha(0xe0005, alpha);
	SetAlpha(0xe0006, alpha);
	if (players[iPlayer].fPickupLerp <= 0.0f)
		players[iPlayer].iUpdate &= ~2;
}

extern "C" GAME_SECTION(HudInfo_UpdateTimer) void HudInfo_UpdateTimer(void)
{
	int iPlayer = GetCurrentCanvas();
	players[iPlayer].fTimerLerp -= 0.05f;
	if (players[iPlayer].fTimerLerp <= 0.0f) {
		SetVisibility(0xe0007, false);
		SetVisibility(0xe0008, false);
		players[iPlayer].iUpdate &= ~4;
	} else if (players[iPlayer].fTimerLerp < 1.0f) {
		u32 shadow = (int)(players[iPlayer].fTimerLerp * 64.0f) << 24;
		SetColor(0xe0007, ((int)(players[iPlayer].fTimerLerp * 128.0f) << 24) | 0xd0d0d0);
		SetDropShadowColor(0xe0007, shadow);
		SetColor(0xe0008, ((int)(players[iPlayer].fTimerLerp * 128.0f) << 24) | 0x20f0f0);
		SetDropShadowColor(0xe0008, shadow);
	}
}

extern "C" GAME_SECTION(HudInfo_UpdateScore) void HudInfo_UpdateScore(void)
{
	int iPlayer = GetCurrentCanvas();
	players[iPlayer].fScoreLerp -= 0.05f;
	players[iPlayer].timeSinceScoreChange++;
	players[iPlayer].fScoreColorRot = FastAddRots(players[iPlayer].fScoreColorRot, 0.1f);
	if (players[iPlayer].fScoreLerp <= 0.0f) {
		SetVisibility(0xe0009, false);
		SetVisibility(0xe000a, false);
		SetVisibility(0xe000b, false);
		players[iPlayer].iUpdate &= ~8;
	} else if (players[iPlayer].fScoreLerp < 1.0f) {
		u32 shadow = (int)(players[iPlayer].fScoreLerp * 64.0f) << 24;
		SetColor(0xe0009, ((int)(players[iPlayer].fScoreLerp * 128.0f) << 24) | 0xd0d0d0);
		SetDropShadowColor(0xe0009, shadow);
		SetColor(0xe000a, ((int)(players[iPlayer].fScoreLerp * 128.0f) << 24) | 0x20f0f0);
		SetDropShadowColor(0xe000a, shadow);
		SetColor(0xe000b, ((int)(players[iPlayer].fScoreLerp * 128.0f) << 24) | 0x20f0f0);
		SetDropShadowColor(0xe000b, shadow);
	}
}

extern "C" GAME_SECTION(HudInfo_UpdatePlayerTicker) void HudInfo_UpdatePlayerTicker(void)
{
	if (g_gameType != 1)
		return;
	int iPlayer = GetCurrentCanvas();
	int result = GuiMain_UpdateInOut(players[iPlayer].iTickerTime, players[iPlayer].iTickerVis, 25);
	if (result == 1)
		setTarget(iPlayer, 0, 0xe000c);
	float alpha = players[iPlayer].iTickerVis / 25.0f;
	SetAlpha(0xe000c, SubLerp(alpha, 0.8f, 1.0f));
	if (alpha > 0.0f)
		GuiSupport_ShowDFrame(iPlayer, 0);
	else
		GuiSupport_HideDFrame(iPlayer, 0);
	if (result == 2)
		players[iPlayer].iUpdate &= ~16;
}

extern "C" GAME_SECTION(HudInfo_Init) void HudInfo_Init(void)
{
	FastMemSet(players, 0, sizeof(players));
	FastMemSet(&master, 0, sizeof(master));
}

extern "C" GAME_SECTION(HudInfo_Show) void HudInfo_Show(void)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(4);
	ResetState(&GetHudInfoState());
	StartThread(GetHudInfoState());
	SetCurrentCanvas(iTmp);
}

extern "C" GAME_SECTION(HudInfo_Hide) void HudInfo_Hide(void)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(4);
	ExitState(&GetHudInfoState());
	SetCurrentCanvas(iTmp);
}

extern "C" GAME_SECTION(HudInfo_Show___dupe2) void HudInfo_Show___dupe2(int iPlayer)
{
	if (!master.iShown)
		HudInfo_Show();
	master.iShown |= 1 << iPlayer;
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(iPlayer);
	ResetState(&GetHudInfoState___dupe2(iPlayer));
	StartThread(GetHudInfoState___dupe2(iPlayer));
	SetCurrentCanvas(iTmp);
}

extern "C" GAME_SECTION(HudInfo_Hide___dupe2) void HudInfo_Hide___dupe2(int iPlayer)
{
	master.iShown &= ~(1 << iPlayer);
	if (!master.iShown)
		HudInfo_Hide();
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(iPlayer);
	ExitState(&GetHudInfoState___dupe2(iPlayer));
	SetCurrentCanvas(iTmp);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004A4EF0,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

extern "C" GAME_SECTION(HudInfo_PrintPrompt) void HudInfo_PrintPrompt(int iPlayer, char *zText, int iFrames)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(iPlayer);
	if (zText) {
		bool foundTri = false;
		int len = strlen(zText);
		for (int i = 0; i < len; ++i) {
			if ((u8)zText[i] == 0x12 || (u8)zText[i] == 0x10) {
				foundTri = true;
				break;
			}
		}
		if (foundTri) {
			players[iPlayer].fPromptLerp = promptDuration[GuiMain_GetScreenMode(iPlayer)][0];
			GuiMain_SetModeBits(iPlayer, 0x40);
		} else {
			players[iPlayer].fPromptLerp = promptDuration[GuiMain_GetScreenMode(iPlayer)][1];
			GuiMain_ClearModeBits(iPlayer, 0x40);
		}
		players[iPlayer].iUpdate |= 1;
		float fW = 0.0f;
		float fH = 0.0f;
		SetText(0xe0001, 0);
		SetText(0xe0001, zText);
		GetTextSizes(0xe0001, fW, fH);
		SetScale(0xe0001, promptWidth[GuiMain_GetScreenMode(iPlayer)], fH);
		SetScale(0xe0002, fW + 0.045f, fH + 0.03f);
		SetScale(0xe0003, fW + 0.045f, fH + 0.03f);
		SetAlpha(0xe0002, 1.0f);
		SetAlpha(0xe0001, 1.0f);
		SetAlpha(0xe0003, 1.0f);
	}
	SetCurrentCanvas(iTmp);
}

extern "C" GAME_SECTION(HudInfo_PrintTimer) void HudInfo_PrintTimer(int iPlayer, char *zText, int iTicks, int iFrames)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(iPlayer);
	players[iPlayer].iUpdate |= 4;
	players[iPlayer].fTimerLerp = 2.0f;
	int seconds = iTicks / 60;
	sprintf(players[iPlayer].zTimerTime, timerFormat, seconds / 60, (seconds - seconds / 60 * 60), (iTicks - seconds * 60) * 100 / 60);
	SetText(0xe0007, zText);
	SetVisibility(0xe0007, true);
	SetColor(0xe0007, 0x80d0d0d0);
	SetDropShadowColor(0xe0007, 0x40000000);
	SetVisibility(0xe0008, true);
	SetColor(0xe0008, 0x8020f0f0);
	SetDropShadowColor(0xe0008, 0x40000000);
	SetCurrentCanvas(iTmp);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004A52B8,
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n");

extern "C" GAME_SECTION(HudInfo_SetPromptLerp) void HudInfo_SetPromptLerp(int iPlayer, float fPromptLerp)
{
	players[iPlayer].fPromptLerp = fPromptLerp;
}
