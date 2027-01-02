#include "common.h"
#include "ige/core/core.h"
#include "ige/facadeapi/facadeApi.h"
#include "hudbot.h"
#include "guber/LocalHero.h"
#include "guber/GadgetBox.h"
#include "game_section.h"
#include "projectgui/screenstate.h"

typedef struct boltHudPlayerData {
	/* 0x00 */ int iState;
	/* 0x04 */ float fOpen;
	/* 0x08 */ char zCounter[16];
	/* 0x18 */ char zDelta[16];
	/* 0x28 */ int iBolts;
	/* 0x2c */ int iDisplayBolts;
	/* 0x30 */ int iDelta;
	/* 0x34 */ int iDeltaFadein;
	/* 0x38 */ int iDelay;
	/* 0x3c */ u8 bCounting;
	/* 0x3d */ u8 bShowMultiplier;
	/* 0x40 */ float fShowMultiplier;
	/* 0x44 */ float fPunchMultiplier;
	/* 0x48 */ char zMultiplier[4];
	/* 0x4c */ int iMultiplier;
} boltHudPlayerData_t;

float nameLerp __asm__("BotHud_CmdNameLerp") GAME_GP_DATA = 0;
int updates __asm__("BotHud_Updates") GAME_GP_DATA = 0;

struct botWidget {
	/* 0x00 */ int frame;
	/* 0x04 */ int glow;
	/* 0x08 */ int icon;
};
extern botWidget widgets[] __asm__("D_3D1A78");
int gadgets[4] __asm__("BotHud_CoopGadgets") GAME_GP_DATA = {13, 12, 11, 16};
extern int g_gameType __asm__("g_gameType");
// Retail rereads g_gameType via GP after the gadget-lock call.
int currentGameType __asm__("D_21EDD4") GAME_GP_DATA = 0;
extern int g_gameRules __asm__("g_gameRules");

extern int gameMode __asm__("gameMode");
int dpadMasks[4] __asm__("D_21F718") GAME_GP_DATA = {0x4000, 0x8000, 0x1000, 0x2000};
int botScreenId __asm__("D_2216B0") GAME_GP_DATA = 0;

extern "C" {
	void FUN_004ae708();
	bool GuiMain_TakesInput(int, int);
	bool HudAmmo_IsQuickSelectInUse(int);
	u8 HudAmmo_IsQuickSelectOpen(int);
	u8 BotHud_IsSlotEmpty(int);
	char BotHud_DPadPressed(int);
	void BotHud_ActivateCommand(int);
	void BotHud_UpdateCommands();
	void BotHud_UpdateIcons();
	void BotHud_UpdateFlash();
	void BotHud_UpdateName();
	void BotHud_UpdateLimit();
	u64 HasGadget(GadgetBox *, int);
	LocalHero *GB_GetLocalHeroFromSlot(int);
	void BotHud_CreateWidgets();
	void SetTexture2(int, int);
	int SlideDelt___dupe2(int &, int, float, int);
	float Lerp___dupe2(float, float, float);
	u32 FastTweenColor(u32, u32, float);
	void ExitState(GuiState &);
	void BoltHud_UpdateOpen();
	void BoltHud_UpdateMultiplier();
	void BoltHud_UpdateCounterString();
	void Create___dupe3(int *, int, int);
	int Element(int *, int);
	bool SetTexture(int, int);
	void FUN_004ae778();
	u8 GuiMain_GetGadgetLock(int);
	int GuiHud_Lerp(float &, float);
	extern boltHudPlayerData_t BoltHud_PlayerData[2];
	extern int savedBolts[] __asm__("HeroSave");
	extern int boltPanelIndex __asm__("HudBolt_Panel");
	extern char multiplierFormat[] __asm__("D_21F710");
	void FastMemSet(void *, int, int);
	void ResetState(GuiState &);
	void StartThread___dupe3(GuiState &);
	void GuiHud_PanelClosed(int, int);
	void BoltHud_CreateWidgets();
	void BoltHud_ClearWidgets();
	void BotHud_ClearWidgets();
	void GuiMain_PrintCommaNumber(char *, int, bool);
	int sprintf(char *, const char *, ...);
	void Init___dupe8(GuiState &);
	void Deinit___dupe7(GuiState &);
	void Update___dupe69(GuiState &);
	extern GuiState boltCounterState0 __asm__("D_00309140");
	int boltCounterState0Ready __asm__("D_22167C") GAME_GP_DATA = 0;
	extern GuiState boltCounterState1 __asm__("D_00309158");
	int boltCounterState1Ready __asm__("D_221680") GAME_GP_DATA = 0;
	extern GuiState boltCounterState2 __asm__("D_00309170");
	int boltCounterState2Ready __asm__("D_221684") GAME_GP_DATA = 0;
	extern GuiState boltCounterState3 __asm__("D_00309188");
	int boltCounterState3Ready __asm__("D_221688") GAME_GP_DATA = 0;
	extern GuiState *boltCounterStateTable[4] __asm__("D_21F700");
	void FUN_004ae2a0(GuiState &);
	void Deinit7(GuiState &);
	void FUN_004ae448(GuiState &);
	extern GuiState boltCounterState40 __asm__("D_00309240");
	int boltCounterState40Ready __asm__("D_22169C") GAME_GP_DATA = 0;
	extern GuiState boltCounterState41 __asm__("D_00309258");
	int boltCounterState41Ready __asm__("D_2216A0") GAME_GP_DATA = 0;
	extern GuiState boltCounterState42 __asm__("D_00309270");
	int boltCounterState42Ready __asm__("D_2216A4") GAME_GP_DATA = 0;
	extern GuiState boltCounterState43 __asm__("D_00309288");
	int boltCounterState43Ready __asm__("D_2216A8") GAME_GP_DATA = 0;
	extern GuiState *boltCounterState4Table[4] __asm__("D_21F740");
}

extern "C" GAME_SECTION(GetBoltCounterState) GuiState &GetBoltCounterState(int index)
{
	if (!boltCounterState0Ready) {
		initScreenState(&boltCounterState0, Init___dupe8, Deinit___dupe7, Update___dupe69, 0, 0);
		register int ready __asm__("$3") = 1;
		boltCounterState0Ready = ready;
	}
	if (!boltCounterState1Ready) {
		initScreenState(&boltCounterState1, Init___dupe8, Deinit___dupe7, Update___dupe69, 0, 0);
		register int ready __asm__("$3") = 1;
		boltCounterState1Ready = ready;
	}
	if (!boltCounterState2Ready) {
		initScreenState(&boltCounterState2, Init___dupe8, Deinit___dupe7, Update___dupe69, 0, 0);
		register int ready __asm__("$3") = 1;
		boltCounterState2Ready = ready;
	}
	if (!boltCounterState3Ready) {
		initScreenState(&boltCounterState3, Init___dupe8, Deinit___dupe7, Update___dupe69, 0, 0);
		register int ready __asm__("$3") = 1;
		boltCounterState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, boltCounterStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(HudBolt_Init) void HudBolt_Init()
{
	FastMemSet(BoltHud_PlayerData, 0, sizeof(BoltHud_PlayerData));
}

extern "C" GAME_SECTION(HudBolt_Show) void HudBolt_Show(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetBoltCounterState(player));
	StartThread___dupe3(GetBoltCounterState(player));
	SetCurrentCanvas(previous);
}

extern "C" GAME_SECTION(HudBolt_Hide) void HudBolt_Hide(int player)
{
	BoltHud_PlayerData[player].iState = 2;
}

extern "C" GAME_SECTION(Init___dupe8) void Init___dupe8(GuiState &state)
{
	boltHudPlayerData_t *data = &BoltHud_PlayerData[GetCurrentCanvas()];
	BoltHud_CreateWidgets();
	char *counter = data->zCounter;
	int bolts = savedBolts[0];
	data->iBolts = bolts;
	data->iDisplayBolts = bolts;
	GuiMain_PrintCommaNumber(counter, bolts, false);
	data->iState = 0;
}

extern "C" GAME_SECTION(Deinit___dupe7) void Deinit___dupe7(GuiState &state)
{
	BoltHud_ClearWidgets();
	GuiHud_PanelClosed(GetCurrentCanvas(), 4);
}

extern "C" GAME_SECTION(Update___dupe69) void Update___dupe69(GuiState &state)
{
	boltHudPlayerData_t &data = BoltHud_PlayerData[GetCurrentCanvas()];
	switch (data.iState) {
	case 0:
		if (!(u8)GuiHud_Lerp(data.fOpen, 1.0f))
			data.iState = 1;
		BoltHud_UpdateOpen();
		break;
	case 1:
		break;
	case 2:
		if (!(u8)GuiHud_Lerp(data.fOpen, 0.0f))
			ExitState(state);
		BoltHud_UpdateOpen();
		break;
	}
	BoltHud_UpdateMultiplier();
	BoltHud_UpdateCounterString();
}

extern "C" GAME_SECTION(BoltHud_UpdateOpen) void BoltHud_UpdateOpen()
{
	boltHudPlayerData_t *data = &BoltHud_PlayerData[GetCurrentCanvas()];
	SetAlpha(boltPanelIndex, data->fOpen);
	SetPosition(boltPanelIndex, (1.0f - data->fOpen) * 0.3f + 0.5f, 0.5f);
}

extern "C" GAME_SECTION(BoltHud_UpdateMultiplier) void BoltHud_UpdateMultiplier()
{
	boltHudPlayerData_t &data = BoltHud_PlayerData[GetCurrentCanvas()];
	if ((float)data.bShowMultiplier != data.fShowMultiplier) {
		data.fShowMultiplier += data.bShowMultiplier ? 0.2f : -0.2f;
		data.fShowMultiplier = (data.fShowMultiplier <? 1.0f) >? 0.0f;
		SetAlpha(Element(&boltPanelIndex, 5), data.fShowMultiplier);
	}
	if (data.fPunchMultiplier > 0.0f) {
		data.fPunchMultiplier -= 0.1f;
		data.fShowMultiplier = (data.fShowMultiplier <? 1.0f) >? 0.0f;
		float scale = Lerp___dupe2(0.9f, 2.0f, data.fPunchMultiplier);
		u32 color = FastTweenColor(0x8020f0f0, 0x80ffffff, data.fPunchMultiplier);
		SetScale(Element(&boltPanelIndex, 5), scale, scale * 1.33333f);
		SetColor(Element(&boltPanelIndex, 5), color);
	}
}

extern "C" GAME_SECTION(BoltHud_UpdateCounterString) void BoltHud_UpdateCounterString()
{
	boltHudPlayerData_t &data = BoltHud_PlayerData[GetCurrentCanvas()];
	data.iBolts = savedBolts[0];
	int delta = data.iBolts - data.iDisplayBolts;
	if (delta) {
		data.iDeltaFadein = (data.iDeltaFadein + 1) <? 5;
		SetAlpha(Element(&boltPanelIndex, 4), data.iDeltaFadein / 5.0f);
		if (delta != data.iDelta && !data.bCounting) {
			data.iDelay = 60;
			data.iDelta = delta;
			GuiMain_PrintCommaNumber(data.zDelta, data.iDelta, true);
			int text = Element(&boltPanelIndex, 4);
			SetColor(text, data.iDelta > 0 ? 0x8020f0f0 : 0x803050ff);
		} else if (data.iDelay) {
			--data.iDelay;
		} else {
			data.iDelta = delta;
			data.bCounting = 1;
			delta = SlideDelt___dupe2(data.iDelta, 0, 0.1f, 1);
			if (delta) {
				data.iDisplayBolts -= delta;
				GuiMain_PrintCommaNumber(data.zDelta, data.iDelta, true);
				GuiMain_PrintCommaNumber(data.zCounter, data.iDisplayBolts, false);
			}
		}
	} else if (data.iDeltaFadein > 0) {
		--data.iDeltaFadein;
		SetAlpha(Element(&boltPanelIndex, 4), data.iDeltaFadein / 5.0f);
		data.bCounting = data.iDeltaFadein > 0;
	}
}

extern "C" GAME_SECTION(HudBolt_SetBoltMultiplier) void HudBolt_SetBoltMultiplier(int player, int multiplier)
{
	boltHudPlayerData_t *data = &BoltHud_PlayerData[player];
	if (multiplier != data->iMultiplier) {
		data->iMultiplier = multiplier;
		data->bShowMultiplier = multiplier > 1;
		if (data->bShowMultiplier) {
			sprintf(data->zMultiplier, multiplierFormat, multiplier);
			data->fPunchMultiplier = 1.0f;
		}
	}
}

extern "C" GAME_SECTION(BoltHud_CreateWidgets) void BoltHud_CreateWidgets()
{
	boltHudPlayerData_t &data = BoltHud_PlayerData[GetCurrentCanvas()];
	Create___dupe3(&boltPanelIndex, 6, -1);
	SetCanvasLayer(5, boltPanelIndex);
	int text5 = Element(&boltPanelIndex, 5);
	SetText(text5, data.zMultiplier);
	SetAlpha(Element(&boltPanelIndex, 5), data.fShowMultiplier);
	SetColor(Element(&boltPanelIndex, 5), 0x8020f0f0);
	SetScale(Element(&boltPanelIndex, 5), 0.9f, 0.9f * 1.33333f);
	int text3 = Element(&boltPanelIndex, 3);
	SetText(text3, data.zCounter);
	GuiMain_PrintCommaNumber(data.zCounter, data.iDisplayBolts, false);
	int text4 = Element(&boltPanelIndex, 4);
	SetText(text4, data.zDelta);
	SetAlpha(Element(&boltPanelIndex, 4), data.iDeltaFadein / 5.0f);
	GuiMain_PrintCommaNumber(data.zDelta, data.iDelta, true);
	SetTexture2(Element(&boltPanelIndex, 2), 0x7534);
	SetDropShadow(Element(&boltPanelIndex, 2), true);
}

extern "C" GAME_SECTION(BoltHud_ClearWidgets) void BoltHud_ClearWidgets()
{
	ClearCanvasLayer(5);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004AE038,
	"\taddu $2, $2, $5\n"
	"\tnop\n");

extern "C" GAME_SECTION(GetBoltCounterState4) GuiState &GetBoltCounterState4(int index)
{
	if (!boltCounterState40Ready) {
		initScreenState(&boltCounterState40, FUN_004ae2a0, Deinit7, FUN_004ae448, 0, 0);
		register int ready __asm__("$3") = 1;
		boltCounterState40Ready = ready;
	}
	if (!boltCounterState41Ready) {
		initScreenState(&boltCounterState41, FUN_004ae2a0, Deinit7, FUN_004ae448, 0, 0);
		register int ready __asm__("$3") = 1;
		boltCounterState41Ready = ready;
	}
	if (!boltCounterState42Ready) {
		initScreenState(&boltCounterState42, FUN_004ae2a0, Deinit7, FUN_004ae448, 0, 0);
		register int ready __asm__("$3") = 1;
		boltCounterState42Ready = ready;
	}
	if (!boltCounterState43Ready) {
		initScreenState(&boltCounterState43, FUN_004ae2a0, Deinit7, FUN_004ae448, 0, 0);
		register int ready __asm__("$3") = 1;
		boltCounterState43Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, boltCounterState4Table, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(func_004AE190) void func_004AE190()
{
	for (int i = 0; i < 4; ++i) {
		commands[i].type = 0;
		commands[i].target = 0;
		commands[i].unknown = 0;
	}
	for (int i = 0; i < 2; ++i) {
		for (int j = 0; j < 4; ++j) {
			players[i].fFlashPulse[j] = 0.0f;
			players[i].iFlashTime[j] = 0;
			players[i].fAttnPulse[j] = 0.0f;
			players[i].iAttnTime[j] = 0;
		}
	}
	nameLerp = 0.0f;
	updates = 2;
}

extern "C" GAME_SECTION(HudHealth_Show3) void HudHealth_Show3(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetBoltCounterState4(player));
	StartThread___dupe3(GetBoltCounterState4(player));
	SetCurrentCanvas(previous);
}

extern "C" GAME_SECTION(func_004AE280) void func_004AE280(int player)
{
	players[player].iState = 2;
}

extern "C" GAME_SECTION(FUN_004ae2a0) void FUN_004ae2a0(GuiState &state)
{
	int player = GetCurrentCanvas();
	botHudPlayer_t &data = players[player];
	BotHud_CreateWidgets();
	data.fLimit = 2.0f;
	data.fAlpha = 1.0f;
	data.iState = 0;
	float name;
	int gameType;
	if (!g_gameType && g_gameRules == 1) {
		name = (float)(u8)(GuiMain_GetGadgetLock(player) ^ 1);
		gameType = currentGameType;
	} else {
		name = 1.0f;
		gameType = g_gameType;
	}
	data.fNameLerp = name;
	updates = 31;
	if (!gameType && g_gameRules == 1) {
		LocalHero *hero = GB_GetLocalHeroFromSlot(GetCurrentCanvas());
		for (int i = 0; i < 4; ++i) {
			if (HasGadget(hero->pGadgetBox, gadgets[i])) {
				int icon = Element(&screen, widgets[i].icon);
				SetTexture2(icon, GadgetBox::GetGadgetDef(gadgets[i], 0).icon);
				SetVisibility(Element(&screen, widgets[i].icon), true);
			} else {
				SetVisibility(Element(&screen, widgets[i].icon), false);
			}
		}
	}
}

extern "C" GAME_SECTION(FUN_004ae448) void FUN_004ae448(GuiState &state)
{
	int player = GetCurrentCanvas();
	botHudPlayer_t &data = players[player];
	switch (data.iState) {
	case 0:
		if (!(u8)GuiHud_Lerp(data.fOpen, 1.0f))
			data.iState = 1;
		FUN_004ae778();
		break;
	case 2:
		if (!(u8)GuiHud_Lerp(data.fOpen, 0.0f))
			ExitState(state);
		FUN_004ae778();
		break;
	case 1:
		if ((!gameMode || gameMode == 4) && GuiMain_TakesInput(player, 5)) {
			if (currentGameType || g_gameRules != 1 || !HudAmmo_IsQuickSelectInUse(player)) {
				for (int i = 0; i < 4; ++i) {
					if (!BotHud_IsSlotEmpty(i) && BotHud_DPadPressed(dpadMasks[i]))
						BotHud_ActivateCommand(i);
				}
			}
		}
		if (!g_gameType && g_gameRules == 1) {
			if (HudAmmo_IsQuickSelectOpen(player))
				GuiHud_Lerp(data.fAlpha, 0.0f);
			else
				GuiHud_Lerp(data.fAlpha, 1.0f);
			SetAlpha(botScreenId, data.fAlpha);
		}
		break;
	}
	updates |= 0x15;
	if (!g_gameType && g_gameRules == 1)
		FUN_004ae708();
	if (updates & 1)
		BotHud_UpdateCommands();
	if (updates & 2)
		BotHud_UpdateIcons();
	if (updates & 4)
		BotHud_UpdateFlash();
	if (updates & 8)
		BotHud_UpdateName();
	if (updates & 0x10)
		BotHud_UpdateLimit();
}

extern "C" GAME_SECTION(Deinit7) void Deinit7(GuiState &state)
{
	BotHud_ClearWidgets();
	GuiHud_PanelClosed(GetCurrentCanvas(), 8);
}

extern "C" GAME_SECTION(FUN_004ae708) void FUN_004ae708()
{
	int player = GetCurrentCanvas();
	botHudPlayer_t *data = &players[player];
	if (GuiHud_Lerp(data->fNameLerp, (float)(u8)(GuiMain_GetGadgetLock(player) ^ 1)))
		FUN_004ae778();
}

extern "C" GAME_SECTION(FUN_004ae778) void FUN_004ae778()
{
	botHudPlayer_t *data = &players[GetCurrentCanvas()];
	float alpha = data->fOpen * data->fNameLerp;
	SetAlpha(screen, alpha);
	float x, y;
	GetPosition(screen, x, y);
	SetPosition(screen, x, (1.0f - alpha) * 0.2f + 0.5f);
}
