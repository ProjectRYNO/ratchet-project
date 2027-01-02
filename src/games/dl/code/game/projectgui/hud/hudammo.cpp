#include "common.h"
#include "types.h"
#include "gameglobals.h"
#include "guber/LocalHero.h"
#include "guber/GadgetBox.h"
#include "game_section.h"
#include "guber/HeroInitBodyState.h"
#include "projectgui/screenstate.h"

typedef struct hudAmmoPlayer {
	/* 0x00 */ int state;
	/* 0x04 */ int counter;
	/* 0x08 */ u8 trigger;
	/* 0x0c */ int iRegen;
	/* 0x10 */ float fRegenPulse;
	/* 0x14 */ float fAmmoPulse;
	/* 0x18 */ u8 bFlashDaBuddin;
	/* 0x1c */ float fPagePulse;
	/* 0x20 */ u8 bNoSwitch;
	/* 0x24 */ int iLockedMain;
	/* 0x28 */ int iSwappedMain;
	/* 0x2c */ char zPageTxt[2];
	/* 0x30 */ float fOpen;
	/* 0x34 */ float fInUse;
	/* 0x38 */ float vAlphas[9];
	/* 0x5c */ char zAmmo[6];
	/* 0x62 */ char zAmmoMax[6];
	/* 0x68 */ float fFadeTime;
	/* 0x6c */ float fFadeAlpha;
	/* 0x70 */ int iDisplayMaxAmmo;
	/* 0x74 */ int iAmmo;
	/* 0x78 */ int iDisplayAmmo;
	/* 0x7c */ float fLastXP;
	/* 0x80 */ int iCursor;
	/* 0x84 */ float cursorColorFactor;
	/* 0x88 */ float fAnimFrame;
	/* 0x8c */ int iQSPage;
	/* 0x90 */ float fAmmoLabelLength;
	/* 0x94 */ int iAmmoDigits;
	/* 0x98 */ int iUpdates;
	/* 0x9c */ float fGadgetLock;
	/* 0xa0 */ int iRecenterTime;
	/* 0xa4 */ int geLastSelectedMod;
	/* 0xa8 */ int iWeaponUpdateValue[3];
	/* 0xb4 */ u8 bQSOpen;
} hudAmmoPlayer_t;

typedef u8 ammoMath_t;

extern "C" {
	void ExitState(GuiState &);
	void HudState_SetState(hudAmmoPlayer_t &, int);
	bool HudState_CheckStateTrigger(hudAmmoPlayer_t &);
	bool HudAmmo_CanUseQuickselect(LocalHero *);
	bool HudAmmo_WantsToUseQuickselect(LocalHero *, bool);
	int HudAmmo_GetSwitchSize();
	void HudAmmo_RotateGadgets(int, int);
	int HudAmmo_GetQSCurrentGadget();
	void EndFiringAnim(Hero *);
	int mode_requestChange(int, int, int, int, char *);
	int mode_pop(int, int);
	extern u8 refreshSwitch __asm__("D_221654");
	void HudAmmo_UpdateQSAnim();
	void HudAmmo_UpdateQSCursor();
	void HudAmmo_UpdateInfo();
	void HudAmmo_UpdateInfoFade();
	void HudAmmo_UpdateAmmo();
	void HudAmmo_UpdateXP();
	void HudAmmo_UpdateQSIcons();
	void HudAmmo_UpdateSWIcons();
	void HudAmmo_UpdateGadgetLock();
	void HudAmmo_UpdateSWVisibility();
	void HudAmmo_UpdateInUse();
	void HudAmmo_UpdatePulse();
	void HudAmmo_CreateWidgets();
	void HudAmmo_RotateGadgets___dupe2(int player, int count, int offset);
	int HudAmmo_GetSwitchSize___dupe2(int player);
	bool GuiMain_TakesInput(int, int);
	bool GB_VehicleIsHeroInDeadVehicle(LocalHero *);
	int GUI_GetGadgetLock(int);
	int GUI_GetPlayerScreenMode(int);
	int GuiMain_GetScreenMode(int);
	u32 GuiMain_UpdatePulse(float &, float, u32, u32);
	u32 GuiMain_GetTeamColor(int, int);
	u32 GuiMain_GetPlayerColor(int, int);
	bool SetText(u32, char *);
	bool Create___dupe3(u32 *, int, int);
	bool SetCanvasLayer(int, int);
	bool SetVertexColors(u32, u32, u32, u32, u32);
	bool SetDropShadow(u32, bool);
	extern char ammoSlash[] __asm__("D_21F6E8");
	extern char noAmmo[] __asm__("D_21F6D0");
	extern char maxFormat[] __asm__("D_21F6D8");
	extern float IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST;
	extern float IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
	void HudAmmo_SetAmmoString(int, int);
	u32 strlen(const char *);
	void FontSet(int);
	int FontLenScaled(const char *, int, float);
	bool GetScale(u32, float &, float &);
	bool GetPosition(u32, float &, float &);
	extern int pageButtons[] __asm__("D_1711D0");
	float FastWrapRot(float);
	float FastCos(float);
	float Lerp___dupe2(float, float, float);
	int FastDecTimer(int &);
	bool FUN_00498158(int, int);
	void GuiMain_PlaySound(int);

	extern int gameMode;
	extern int quickIcons[8] __asm__("D_3D1760");
	bool IsGadgetCoopOnly(int gadget);
	int GetActivePostFXMod(GadgetBox *box, int gadget);
	u32 GuiMain_GetOmegaColor(int mod);
	u32 GuiMain_GetGadgetColor(int player, int gadget);
	char *GuiMain_GetGadgetVersionName(int player, int gadget, bool version, bool uppercase, int minDisplayLevel);
	extern int tri_mode[][7];
	extern s8 *g_NW_GameOptions;
	int Pad_MappedPad(int bits, int index);
	float FastArcTan(float x, float y);
	LocalHero *GB_GetLocalHeroFromSlot(int player);
	bool GadgetHasInfiniteAmmo(int gadget);
	int GetGadgetAmmo(GadgetBox *box, int gadget);
	short GetGadgetMaxAmmo(GadgetBox *box, int gadget);
	int GetGadgetLevel(GadgetBox *box, int gadget);
	int GetGadgetXP(GadgetBox *box, int gadget);
	const int *GetGadgetLevelDef(int gadget, int level);
	float GetGadgetLevelProgress(GadgetBox *box, int gadget);
	int HasGadget(GadgetBox *box, int gadget);
	void GuiMain_FillTarget(int target, int fill, float amount, float border, int style);
	void HudAmmo_SetAmmoMaxString(int player, int maximum);
	extern ammoMath_t mathUtils __asm__("D_222010");
	void FastMemCopy(void *dst, const void *src, int bytes);
	int WrapValue(ammoMath_t *math, int value, int low, int high);
	float SlideDelt(float &value, float target, float rate, float minDelta);
	extern hudAmmoPlayer_t ammoPlayers[4] __asm__("D_00308108");
	extern int switchGadgets[][3] __asm__("D_20C690");
	extern u8 angleSlots[32] __asm__("D_3D17E0");
	extern int cursorSlots[9] __asm__("D_3D1738");
	extern int quickPages[][8] __asm__("D_3D17A0");
	extern char ammoFormat[] __asm__("D_21F6E0");
	extern u32 HudAmmo_Panel;
	u32 Element(u32 *panel, int id);
	bool SetVisibility(u32 id, bool visible);
	bool SetColor(u32 id, u32 color);
	bool SetTexture2(u32 id, int texture);
	u32 FUN_004a89e8(int gadget);
	extern int g_gameType;
	extern int g_gameRules;
	void FastMemSet(void *dst, int value, int size);
	void ResetState(GuiState &state);
	void StartThread___dupe3(GuiState &state);
	int GetCurrentCanvas();
	bool SetCurrentCanvas___dupe2(int player);
	bool ClearCanvasLayer(int layer);
	void GuiHud_PanelClosed(int player, int panel);
	bool GuiHud_Lerp(float &value, float target);
	bool GuiMain_GetGadgetLock(int player);
	int GuiMain_GetCurrentGadget(int player);
	bool GuiMain_EquipGadget(int player, int gadget);
	bool IsGadgetQuickSelectable(int gadget);
	bool SetAlpha(u32 id, float alpha);
	bool SetPosition(u32 id, float x, float y);
	int sprintf(char *dst, const char *fmt, ...);
	void HudAmmo_ClearWidgets();
	void HudAmmo_UpdateOpen();
	void HudAmmo_UpdateAvailableGadgets();
	void HudBot_UpdateAvailableGadgets();
	void HudAmmo_PleaseDeprecateMe(int player, int gadget);
	int *HudAmmo_GetMainSlot(int player);
	int HudAmmo_GetAngleSegment(float angle, int segments);
	void Init___dupe6(GuiState &);
	void Deinit4(GuiState &);
	void FUN_004a6ad8(GuiState &);
	extern GuiState hudAmmoState0 __asm__("D_003080A8");
	int hudAmmoState0Ready __asm__("D_22163C") GAME_GP_DATA = 0;
	extern GuiState hudAmmoState1 __asm__("D_003080C0");
	int hudAmmoState1Ready __asm__("D_221640") GAME_GP_DATA = 0;
	extern GuiState hudAmmoState2 __asm__("D_003080D8");
	int hudAmmoState2Ready __asm__("D_221644") GAME_GP_DATA = 0;
	extern GuiState hudAmmoState3 __asm__("D_003080F0");
	int hudAmmoState3Ready __asm__("D_221648") GAME_GP_DATA = 0;
	extern GuiState *hudAmmoStateTable[4] __asm__("D_21F6C0");
}

extern "C" GAME_SECTION(GetHudAmmoState) GuiState &GetHudAmmoState(int index)
{
	if (!hudAmmoState0Ready) {
		initScreenState(&hudAmmoState0, Init___dupe6, Deinit4, FUN_004a6ad8, 0, 0);
		register int ready __asm__("$3") = 1;
		hudAmmoState0Ready = ready;
	}
	if (!hudAmmoState1Ready) {
		initScreenState(&hudAmmoState1, Init___dupe6, Deinit4, FUN_004a6ad8, 0, 0);
		register int ready __asm__("$3") = 1;
		hudAmmoState1Ready = ready;
	}
	if (!hudAmmoState2Ready) {
		initScreenState(&hudAmmoState2, Init___dupe6, Deinit4, FUN_004a6ad8, 0, 0);
		register int ready __asm__("$3") = 1;
		hudAmmoState2Ready = ready;
	}
	if (!hudAmmoState3Ready) {
		initScreenState(&hudAmmoState3, Init___dupe6, Deinit4, FUN_004a6ad8, 0, 0);
		register int ready __asm__("$3") = 1;
		hudAmmoState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, hudAmmoStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(HudAmmo_Init) void HudAmmo_Init()
{
	FastMemSet(ammoPlayers, 0, sizeof(ammoPlayers));
}

extern "C" GAME_SECTION(HudAmmo_Show) void HudAmmo_Show(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas___dupe2(player);
	ResetState(GetHudAmmoState(player));
	StartThread___dupe3(GetHudAmmoState(player));
	SetCurrentCanvas___dupe2(previous);
}

extern "C" GAME_SECTION(HudAmmo_Hide) void HudAmmo_Hide(int player)
{
	ammoPlayers[player].state = 1;
}

extern "C" GAME_SECTION(Init___dupe6) void Init___dupe6(GuiState &)
{
	int player = GetCurrentCanvas();
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	LocalHero *hero = GB_GetLocalHeroFromSlot(player);
	register int cursor __asm__("$2") = 4;
	data->fLastXP = 905.3902f;
	data->iCursor = cursor;
	data->iDisplayMaxAmmo = -1;
	data->iDisplayAmmo = -1;
	data->iAmmoDigits = -1;
	data->fAnimFrame = 0;
	data->fOpen = 0;
	data->fGadgetLock = GUI_GetGadgetLock(player);
	data->fPagePulse = 0;
	data->bQSOpen = false;
	data->bNoSwitch = false;
	int inUse = 0;
	if (!data->fGadgetLock || GuiMain_GetCurrentGadget(player) != 1)
		inUse = 1;
	data->fInUse = inUse;
	data->state = 0;
	data->bFlashDaBuddin = g_gameType != 1 && (HasGadget(hero->pGadgetBox, 10) || HasGadget(hero->pGadgetBox, 9));
	HudAmmo_CreateWidgets();
	SetTexture2(Element(&HudAmmo_Panel, 52), 0x7581);
	for (int i = 0; i < 2; ++i)
		SetTexture2(Element(&HudAmmo_Panel, 40 + i), 0x7581);
	for (int i = 0; i < 9; ++i)
		SetTexture2(Element(&HudAmmo_Panel, 24 + i), 0x7581);
	ammoPlayers[player].iUpdates = 0x3ff;
}

extern "C" GAME_SECTION(Deinit4) void Deinit4(GuiState &state)
{
	HudAmmo_ClearWidgets();
	GuiHud_PanelClosed(GetCurrentCanvas(), 1);
}

static inline void ammoCheckTriangle(LocalHero *hero)
{
	if (hero->pPad->bits & 0x10) {
		if (tri_mode[hero->mpIndex][0] == 18 || !tri_mode[hero->mpIndex][0]) {
			tri_mode[hero->mpIndex][0] = 18;
			tri_mode[hero->mpIndex][2] = 2;
		}
	}
}

static inline void ammoStopFiring(LocalHero *hero)
{
	if (hero->pPad->bits & 0x10) {
		hero->timers.noInput = 3;
		EndFiringAnim(hero);
	}
}

static inline void ammoCloseQuickSelect(int player, hudAmmoPlayer_t *data)
{
	GuiMain_PlaySound(25);
	data->iCursor = 4;
	data->iRecenterTime = 0;
	ammoPlayers[player].iUpdates |= 8;
	HudState_SetState(*data, 8);
}

static inline void ammoEquipSelected(int player, LocalHero *hero)
{
	int gadget = HudAmmo_GetQSCurrentGadget();
	if (hero->gadgets[0].id != gadget) {
		GuiMain_EquipGadget(player, gadget);
		ammoPlayers[player].iUpdates |= 1;
	}
}

extern "C" GAME_SECTION(FUN_004a6ad8) void FUN_004a6ad8(GuiState &state)
{
	int player = GetCurrentCanvas();
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	LocalHero *hero = GB_GetLocalHeroFromSlot(player);
	switch (data->state) {
	case 0:
		if (!(GuiHud_Lerp(data->fOpen, 1.0f) & 0xff))
			HudState_SetState(*data, 2);
		HudAmmo_UpdateOpen();
		break;
	case 1:
		if (!(GuiHud_Lerp(data->fOpen, 0.0f) & 0xff))
			ExitState(state);
		HudAmmo_UpdateOpen();
		break;
	case 2:
		if (HudState_CheckStateTrigger(*data)) {
			data->iCursor = 4;
			data->iRecenterTime = 0;
			data->bNoSwitch = false;
			ammoPlayers[player].iUpdates |= 9;
		}
		if (HudAmmo_CanUseQuickselect(hero)) {
			bool open = false;
			if (HudAmmo_WantsToUseQuickselect(hero, true)) {
				open = true;
			} else if (HudAmmo_WantsToUseQuickselect(hero, false)) {
				open = true;
				data->bNoSwitch = true;
			}
			if (open) {
				if (data->iSwappedMain) {
					data->iSwappedMain = 0;
					GuiMain_EquipGadget(player, *HudAmmo_GetMainSlot(player));
					data->bNoSwitch = false;
				} else {
					ammoCheckTriangle(hero);
					ammoPlayers[player].iUpdates |= 0x20;
					HudState_SetState(*data, 3);
				}
			}
		}
		break;
	case 3:
		ammoCheckTriangle(hero);
		if (HudState_CheckStateTrigger(*data))
			data->counter = 10;
		if (!HudAmmo_CanUseQuickselect(hero)) {
			HudState_SetState(*data, 2);
		} else if (!HudAmmo_WantsToUseQuickselect(hero, false)) {
			if (!data->bNoSwitch) {
				if (hero->gadgets[0].id != 1) {
					HudAmmo_RotateGadgets(HudAmmo_GetSwitchSize(), 1);
					if (!g_gameType && g_gameRules == 1 && !FUN_00498158(player, switchGadgets[player][0]))
						HudAmmo_RotateGadgets(HudAmmo_GetSwitchSize(), 1);
				}
				if (g_gameType || g_gameRules != 1 || FUN_00498158(player, switchGadgets[player][0])) {
					if (GuiMain_EquipGadget(player, switchGadgets[player][0]))
						GuiMain_PlaySound(14);
				}
			}
			HudState_SetState(*data, 2);
		} else if (FastDecTimer(data->counter)) {
			GuiMain_PlaySound(23);
			if (!g_gameType && !g_gameRules && *(const u8 *)&bootSettings.QuickSelectPauseOn)
				mode_requestChange(4, 1, 13, 0, 0);
			ammoPlayers[player].iUpdates |= 0x24;
			data->iQSPage = 0;
			HudState_SetState(*data, 4);
		}
		break;
	case 4:
		ammoCheckTriangle(hero);
		data->bQSOpen = true;
		hero->timers.noCamInputTimer = 2;
		if (!HudAmmo_CanUseQuickselect(hero)) {
			ammoCloseQuickSelect(player, data);
		} else if (!HudAmmo_WantsToUseQuickselect(hero, false)) {
			ammoEquipSelected(player, hero);
			ammoCloseQuickSelect(player, data);
		} else {
			if (data->fAnimFrame == 0.0f)
				ammoPlayers[player].iUpdates |= 4;
			data->fAnimFrame += 0.2f;
			if (data->fAnimFrame >= 1.0f) {
				data->fAnimFrame = 1.0f;
				ammoPlayers[player].iUpdates |= 8;
				HudState_SetState(*data, 5);
			}
		}
		ammoPlayers[player].iUpdates |= 0x30;
		break;
	case 5:
		ammoCheckTriangle(hero);
		hero->timers.noCamInputTimer = 2;
		if (!HudAmmo_CanUseQuickselect(hero)) {
			ammoCloseQuickSelect(player, data);
		} else if (!HudAmmo_WantsToUseQuickselect(hero, false)) {
			ammoEquipSelected(player, hero);
			ammoCloseQuickSelect(player, data);
		} else if (!pageButtons[hero->mpIndex] ? (hero->pPad->bitsOn & 8) : (hero->pPad->bitsOn & 0x80)) {
			GuiMain_PlaySound(21);
			data->iCursor = 4;
			data->iRecenterTime = 0;
			data->iQSPage = (data->iQSPage + 1) % 2;
			HudState_SetState(*data, 6);
		} else {
			ammoStopFiring(hero);
			if (GUI_GetPlayerScreenMode(player) == 4 && HudAmmo_GetQSCurrentGadget()) {
				hudAmmoPlayer_t *current = &ammoPlayers[player];
				current->fFadeTime = 5.0f;
				SetVisibility(Element(&HudAmmo_Panel, 47), true);
				SetAlpha(Element(&HudAmmo_Panel, 47), 1.0f);
			}
			ammoPlayers[player].iUpdates |= 0x20;
		}
		break;
	case 6:
		ammoCheckTriangle(hero);
		ammoStopFiring(hero);
		if (HudState_CheckStateTrigger(*data))
			data->counter = 2;
		FastDecTimer(data->counter);
		if (data->counter <= 0) {
			ammoPlayers[player].iUpdates |= 0x24;
			HudState_SetState(*data, 7);
		}
		break;
	case 7:
		ammoCheckTriangle(hero);
		ammoStopFiring(hero);
		if (HudState_CheckStateTrigger(*data))
			data->counter = 2;
		FastDecTimer(data->counter);
		if (data->counter <= 0) {
			ammoPlayers[player].iUpdates |= 9;
			HudState_SetState(*data, 5);
		}
		break;
	case 8:
		ammoCheckTriangle(hero);
		data->bQSOpen = false;
		if (HudAmmo_CanUseQuickselect(hero) && HudAmmo_WantsToUseQuickselect(hero, false)) {
			GuiMain_PlaySound(23);
			HudState_SetState(*data, 4);
		} else {
			if (data->fAnimFrame == 1.0f)
				ammoPlayers[player].iUpdates |= 8;
			data->fAnimFrame -= 0.2f;
			if (data->fAnimFrame <= 0.0f) {
				bool done = true;
				if (!g_gameType && !g_gameRules && *(const u8 *)&bootSettings.QuickSelectPauseOn && mode_pop(0, 0))
					done = false;
				ammoPlayers[player].iUpdates |= 4;
				data->fAnimFrame = 0.0f;
				if (done)
					HudState_SetState(*data, 2);
			}
		}
		ammoPlayers[player].iUpdates |= 0x10;
		break;
	}
	ammoPlayers[player].iUpdates |= 0x240;
	if (GUI_GetPlayerScreenMode(player) == 4 && data->fFadeTime > 0.0f)
		ammoPlayers[player].iUpdates |= 2;
	if (data->fGadgetLock != GUI_GetGadgetLock(player))
		ammoPlayers[player].iUpdates |= 0x80;
	for (int i = 0; i < 3; ++i) {
		int gadget = switchGadgets[player][i];
		if (!i)
			gadget = HudAmmo_GetQSCurrentGadget();
		int level = GetGadgetLevel(hero->pGadgetBox, gadget);
		if (data->iWeaponUpdateValue[i] != level) {
			data->iWeaponUpdateValue[i] = level;
			ammoPlayers[player].iUpdates |= 9;
		}
	}
	if (g_gameType == 1) {
		int mod = GetActivePostFXMod(hero->pGadgetBox, hero->gadgets[0].id);
		if (data->geLastSelectedMod != mod) {
			data->geLastSelectedMod = mod;
			ammoPlayers[player].iUpdates |= 8;
		}
		if (refreshSwitch) {
			refreshSwitch = false;
			ammoPlayers[player].iUpdates |= 8;
		}
	}
	if (ammoPlayers[player].iUpdates & 0x10)
		HudAmmo_UpdateQSAnim();
	if (ammoPlayers[player].iUpdates & 0x20)
		HudAmmo_UpdateQSCursor();
	if (ammoPlayers[player].iUpdates & 0x1)
		HudAmmo_UpdateInfo();
	if (ammoPlayers[player].iUpdates & 0x2)
		HudAmmo_UpdateInfoFade();
	if (ammoPlayers[player].iUpdates & 0x40)
		HudAmmo_UpdateAmmo();
	if (ammoPlayers[player].iUpdates & 0x200)
		HudAmmo_UpdateXP();
	if (ammoPlayers[player].iUpdates & 0x4)
		HudAmmo_UpdateQSIcons();
	if (ammoPlayers[player].iUpdates & 0x8)
		HudAmmo_UpdateSWIcons();
	if (ammoPlayers[player].iUpdates & 0x80)
		HudAmmo_UpdateGadgetLock();
	if (ammoPlayers[player].iUpdates & 0x100)
		HudAmmo_UpdateSWVisibility();
	HudAmmo_UpdateInUse();
	HudAmmo_UpdatePulse();
	ammoPlayers[player].iUpdates = 0;
}

extern "C" GAME_SECTION(FUN_004a7958) void FUN_004a7958(int player, bool locked)
{
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	if (locked) {
		data->iLockedMain = *HudAmmo_GetMainSlot(player);
	} else {
		data->iLockedMain = 0;
		GuiMain_EquipGadget(player, *HudAmmo_GetMainSlot(player));
	}
	HudAmmo_UpdateAvailableGadgets();
	HudBot_UpdateAvailableGadgets();
}

extern "C" GAME_SECTION(HudAmmo_UpdateInUse) void HudAmmo_UpdateInUse()
{
	int player = GetCurrentCanvas();
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	int target = 0;
	if (!GuiMain_GetGadgetLock(player) || GuiMain_GetCurrentGadget(player) != 1)
		target = 1;
	if (GuiHud_Lerp(data->fInUse, target))
		HudAmmo_UpdateOpen();
}

extern "C" GAME_SECTION(HudAmmo_CanUseQuickselect) bool HudAmmo_CanUseQuickselect(LocalHero *hero)
{
	if (hero->tauntOverrideTimer)
		return false;
	register u8 result __asm__("$2") = GuiMain_TakesInput(hero->slot, 1) && !GuiMain_GetGadgetLock(hero->slot) &&
		!(hero->hitPoints <= 0.0f) && hero->state != HERO_STATE_DEATH &&
		hero->state != HERO_STATE_QUICKSAND_SINK &&
		hero->state != HERO_STATE_DROWN && hero->state != HERO_STATE_DEATH_FALL && hero->state != HERO_STATE_DEATHSAND_SINK &&
		hero->state != HERO_STATE_LAVA_DEATH && hero->state != HERO_STATE_ICEWATER_FREEZE && hero->state != HERO_STATE_ELECTRIC_DEATH &&
		hero->state != HERO_STATE_DEATH_NO_FALL && hero->state != HERO_STATE_WAIT_FOR_RESURRECT &&
		!GB_VehicleIsHeroInDeadVehicle(hero) && !hero->pVehicle;
	return result;
}

extern "C" GAME_SECTION(HudAmmo_WantsToUseQuickselect) bool HudAmmo_WantsToUseQuickselect(LocalHero *hero, bool start)
{
	if (hero->tauntOverrideTimer)
		return false;
	int bits = Pad_MappedPad(0x10, hero->mpIndex);
	if (bits & 0x10) {
		int mode = tri_mode[hero->mpIndex][0];
		if (mode && mode != 18)
			bits &= ~0x10;
	}
	bool result;
	register PAD *pad __asm__("$3") = hero->pPad;
	if (start)
		result = (pad->bitsOn & bits) != 0;
	else
		result = (pad->bits & bits) != 0;
	return result;
}

extern "C" GAME_SECTION(HudAmmo_IsQuickSelectInUse) bool HudAmmo_IsQuickSelectInUse(int player)
{
	return ammoPlayers[player].state != 2;
}

extern "C" GAME_SECTION(HudAmmo_IsQuickSelectOpen) u8 HudAmmo_IsQuickSelectOpen(int player)
{
	return ammoPlayers[player].bQSOpen;
}

extern "C" GAME_SECTION(HudAmmo_ClearGadgets) void HudAmmo_ClearGadgets(int player)
{
	for (int i = 2; i >= 0; --i)
		switchGadgets[player][i] = 0;
	ammoPlayers[player].iUpdates |= 0xd;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004A7CB0,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

extern "C" GAME_SECTION(HudAmmo_AddGadget) bool HudAmmo_AddGadget(int player, int gadget, int slot)
{
	if (IsGadgetQuickSelectable(gadget) && GadgetBox::GetGadgetDef(gadget, 0).isWeapon) {
		HudAmmo_PleaseDeprecateMe(player, gadget);
		ammoPlayers[player].iUpdates |= 4;
		return true;
	}
	return false;
}

extern "C" GAME_SECTION(HudAmmo_SwapMainGadget) bool HudAmmo_SwapMainGadget(int player, int gadget)
{
	return true;
}

extern "C" GAME_SECTION(HudAmmo_UnequipGadget) void HudAmmo_UnequipGadget(int player)
{
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	int swapped = data->iSwappedMain;
	data->iSwappedMain = 0;
	if (GuiMain_GetCurrentGadget(player) == swapped)
		GuiMain_EquipGadget(player, *HudAmmo_GetMainSlot(player));
}

extern "C" GAME_SECTION(HudAmmo_GetMainGadget) int HudAmmo_GetMainGadget(int player)
{
	return *HudAmmo_GetMainSlot(player);
}

extern "C" GAME_SECTION(FUN_004a7dd0) bool FUN_004a7dd0(int player, int gadget, bool skipEquip)
{
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	int *slot = HudAmmo_GetMainSlot(player);
	if (!IsGadgetQuickSelectable(gadget))
		return false;
	if (*slot != gadget && !GuiMain_GetGadgetLock(player)) {
		if (!GadgetBox::GetGadgetDef(gadget, 0).isWeapon) {
			if (GadgetBox::GetGadgetDef(*slot, 0).isWeapon) {
				data->iSwappedMain = *slot;
				slot = &data->iSwappedMain;
			}
		} else if (GadgetBox::GetGadgetDef(*slot, 0).isWeapon) {
			int end = 2;
			for (int i = 0; i < 3; ++i) {
				if (switchGadgets[player][i] == gadget || !switchGadgets[player][i]) {
					end = i;
					break;
				}
			}
			for (; end > 0; --end)
				switchGadgets[player][end] = switchGadgets[player][end - 1];
		}
	}
	*slot = gadget;
	ammoPlayers[player].iUpdates |= 9;
	if (!g_gameType && g_gameRules == 1) {
		hudAmmoPlayer_t *other = &ammoPlayers[!player];
		if (switchGadgets[player][0] == switchGadgets[!player][0]) {
			HudAmmo_RotateGadgets___dupe2(!player, HudAmmo_GetSwitchSize___dupe2(!player), 1);
			if (GuiMain_GetCurrentGadget(!player) != 1 && !other->iSwappedMain && !other->iLockedMain && !skipEquip)
				GuiMain_EquipGadget(!player, *HudAmmo_GetMainSlot(!player));
		} else if (data->iSwappedMain == other->iSwappedMain && data->iSwappedMain) {
			HudAmmo_UnequipGadget(!player);
		}
		HudAmmo_UpdateAvailableGadgets();
		HudBot_UpdateAvailableGadgets();
	}
	return true;
}

extern "C" GAME_SECTION(HudAmmo_PleaseDeprecateMe) void HudAmmo_PleaseDeprecateMe(int player, int gadget)
{
	int empty = -1;
	for (int i = 0; i < 3; ++i) {
		int id = switchGadgets[player][i];
		if (id == gadget)
			return;
		if (empty == -1 && !id)
			empty = i;
	}
	if (empty != -1) {
		switchGadgets[player][empty] = gadget;
		ammoPlayers[player].iUpdates |= 8;
	}
}

extern "C" GAME_SECTION(HudAmmo_RotateGadgets) void HudAmmo_RotateGadgets(int count, int offset)
{
	int player = GetCurrentCanvas();
	int oldGadgets[3];
	FastMemCopy(oldGadgets, switchGadgets[player], count * sizeof(int));
	for (int i = 0; i < count; ++i)
		switchGadgets[player][i] = oldGadgets[WrapValue(&mathUtils, i + offset, 0, count - 1)];
	ammoPlayers[!player].iUpdates |= 1;
}

extern "C" GAME_SECTION(HudAmmo_RotateGadgets___dupe2) void HudAmmo_RotateGadgets___dupe2(int player, int count, int offset)
{
	int oldGadgets[3];
	FastMemCopy(oldGadgets, switchGadgets[player], count * sizeof(int));
	for (int i = 0; i < count; ++i)
		switchGadgets[player][i] = oldGadgets[WrapValue(&mathUtils, i + offset, 0, count - 1)];
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004A8278,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(HudAmmo_UpdatePulse) void HudAmmo_UpdatePulse()
{
	int player = GetCurrentCanvas();
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	u32 color = 0x40000000;
	if (data->iRegen) {
		u32 team;
		if (data->iRegen > 0)
			team = GuiMain_GetTeamColor(0, 1);
		else
			team = GuiMain_GetTeamColor(1, 1);
		color = GuiMain_UpdatePulse(data->fRegenPulse, 0.01f, 0x40000000, (team & 0xffffff) | 0x40000000);
	}
	SetColor(Element(&HudAmmo_Panel, 44), color);
	color = 0x80d0d0d0;
	if (data->iAmmo <= 0 && data->iAmmoDigits > 0)
		color = GuiMain_UpdatePulse(data->fAmmoPulse, 0.05f, GuiMain_GetPlayerColor(player, 0), 0x80d0d0d0);
	SetColor(Element(&HudAmmo_Panel, 48), color);
}

extern "C" GAME_SECTION(HudAmmo_UpdateOpen) void HudAmmo_UpdateOpen()
{
	hudAmmoPlayer_t *data = &ammoPlayers[GetCurrentCanvas()];
	float alpha = data->fOpen * data->fInUse;
	SetAlpha(HudAmmo_Panel, alpha);
	SetPosition(HudAmmo_Panel, (1.0f - alpha) * -0.3f + 0.5f, 0.5f);
}

extern "C" GAME_SECTION(HudAmmo_GetQSAngle) float HudAmmo_GetQSAngle(LocalHero *hero)
{
	float angle = 360.0f;
	float length = hero->pPad->hudAnalog[0] * hero->pPad->hudAnalog[0] + hero->pPad->hudAnalog[1] * hero->pPad->hudAnalog[1];
	if (gameMode == 4 || (hero->pPad->bits & 0x10))
		length += hero->pPad->hudAnalog[2] * hero->pPad->hudAnalog[2] + hero->pPad->hudAnalog[3] * hero->pPad->hudAnalog[3];
	if (length > 0.95f) {
		float x = hero->pPad->hudAnalog[0];
		float y = hero->pPad->hudAnalog[1];
		if (gameMode == 4 || (hero->pPad->bits & 0x10)) {
			x += hero->pPad->hudAnalog[2];
			y += hero->pPad->hudAnalog[3];
		}
		angle = FastArcTan(x, y) * 180.0f / 3.14159265f;
	}
	return angle;
}

extern "C" GAME_SECTION(HudAmmo_GetAngleSegment) int HudAmmo_GetAngleSegment(float angle, int segments)
{
	if (angle < 0.001f && angle > -0.001f)
		angle = 0.0f;
	if (angle < 0.0f)
		angle += 360.0f;
	else if (angle >= 360.0f)
		angle -= 360.0f;
	angle /= 360.0f / segments;
	return (int)angle;
}

extern "C" GAME_SECTION(HudAmmo_GetAngleSlot) int HudAmmo_GetAngleSlot(float angle)
{
	int segment = HudAmmo_GetAngleSegment(angle, 32);
	return angleSlots[segment];
}

extern "C" GAME_SECTION(HudAmmo_GetQSCurrentSlot) int HudAmmo_GetQSCurrentSlot()
{
	int player = GetCurrentCanvas();
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	LocalHero *hero = GB_GetLocalHeroFromSlot(player);
	float angle = HudAmmo_GetQSAngle(hero);
	int slot;
	if (angle == 360.0f) {
		slot = 4;
	} else {
		slot = HudAmmo_GetAngleSlot(angle);
		int *page = quickPages[data->iQSPage];
		int gadget = page[cursorSlots[slot]];
		if (!gadget || !(u8)HasGadget(hero->pGadgetBox, gadget))
			slot = 4;
	}
	return slot;
}

extern "C" GAME_SECTION(HudAmmo_GetQSCurrentGadget) int HudAmmo_GetQSCurrentGadget()
{
	int player = GetCurrentCanvas();
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	if (data->iCursor == 4 || data->state == 2)
		return *HudAmmo_GetMainSlot(player);
	return quickPages[data->iQSPage][cursorSlots[data->iCursor]];
}

static inline float ammoWidth(const char *text, float scale)
{
	if (text && scale != 0.0f)
		return FontLenScaled(text, -1, scale * IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST) / IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
	return 0.0f;
}

extern "C" GAME_SECTION(HudAmmo_SetAmmoMaxString) void HudAmmo_SetAmmoMaxString(int player, int maximum)
{
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	int digits = data->iAmmoDigits;
	if (!maximum) {
		sprintf(data->zAmmoMax, noAmmo);
		sprintf(data->zAmmo, noAmmo);
		data->iAmmoDigits = 0;
	} else {
		sprintf(data->zAmmoMax, maxFormat, maximum);
		data->iAmmoDigits = strlen(data->zAmmoMax);
	}
	if (data->iAmmoDigits != digits) {
		HudAmmo_SetAmmoString(player, 0);
		FontSet(0);
		float x, y, temp;
		GetScale(Element(&HudAmmo_Panel, 48), x, y);
		data->fAmmoLabelLength = ammoWidth(data->zAmmo, x);
		if (data->fAmmoLabelLength > 1.0f)
			data->fAmmoLabelLength /= 512.0f;
		GetPosition(Element(&HudAmmo_Panel, 48), x, temp);
		GetPosition(Element(&HudAmmo_Panel, 49), temp, y);
		SetPosition(Element(&HudAmmo_Panel, 49), x + data->fAmmoLabelLength, y);
		GetPosition(Element(&HudAmmo_Panel, 50), temp, y);
		SetPosition(Element(&HudAmmo_Panel, 50), x + data->fAmmoLabelLength + 0.025f, y);
	}
}

extern "C" GAME_SECTION(HudAmmo_SetAmmoString) void HudAmmo_SetAmmoString(int player, int current)
{
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	if (data->iAmmoDigits)
		sprintf(data->zAmmo, ammoFormat, data->iAmmoDigits, current);
}

extern "C" GAME_SECTION(FUN_004a89e8) u32 FUN_004a89e8(int gadget)
{
	int player = GetCurrentCanvas();
	u32 color = GuiMain_GetGadgetColor(player, gadget);
	if (!g_gameType && g_gameRules == 1) {
		hudAmmoPlayer_t *data = &ammoPlayers[player];
		hudAmmoPlayer_t *other = &ammoPlayers[!player];
		if (!data->iLockedMain && (!other->iLockedMain || gadget != 2) &&
			gadget != 14 && gadget == GuiMain_GetCurrentGadget(!player)) {
			int alpha = (int)((color >> 24) * 0.2f);
			color = ((u32)alpha << 24) | (color & 0xffffff);
		}
	}
	return color;
}

extern "C" GAME_SECTION(HudAmmo_SetIcon) void HudAmmo_SetIcon(u32 id, int gadget)
{
	int player = GetCurrentCanvas();
	if (!gadget) {
		SetVisibility(id, false);
		return;
	}
	bool visible = false;
	if (!GuiMain_GetGadgetLock(player) || id == Element(&HudAmmo_Panel, 51))
		visible = true;
	SetVisibility(id, visible);
	SetColor(id, FUN_004a89e8(gadget));
	SetTexture2(id, GadgetBox::GetGadgetDef(gadget, 0).icon);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004A8BC8,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

extern "C" GAME_SECTION(HudAmmo_GetSwitchSize) int HudAmmo_GetSwitchSize()
{
	int player = GetCurrentCanvas();
	for (int i = 0; i < 3; ++i) {
		if (!switchGadgets[player][i])
			return i;
	}
	return 3;
}

extern "C" GAME_SECTION(HudAmmo_GetSwitchSize___dupe2) int HudAmmo_GetSwitchSize___dupe2(int player)
{
	for (int i = 0; i < 3; ++i) {
		if (!switchGadgets[player][i])
			return i;
	}
	return 3;
}

extern "C" GAME_SECTION(HudAmmo_GetMainSlot) int *HudAmmo_GetMainSlot(int player)
{
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	if (data->iLockedMain)
		return &data->iLockedMain;
	if (data->iSwappedMain)
		return &data->iSwappedMain;
	return switchGadgets[player];
}

extern "C" GAME_SECTION(HudAmmo_UpdateInfo) void HudAmmo_UpdateInfo()
{
	int player = GetCurrentCanvas();
	int gadget = HudAmmo_GetQSCurrentGadget();
	if (gadget) {
		SetVisibility(Element(&HudAmmo_Panel, 47), true);
		u32 label = Element(&HudAmmo_Panel, 47);
		register u8 coop __asm__("$2") = !g_gameType && (u32)g_gameRules < 2;
		SetText(label, GuiMain_GetGadgetVersionName(player, gadget, coop, false, 1));
		if (GUI_GetPlayerScreenMode(player) == 4) {
			hudAmmoPlayer_t *data = &ammoPlayers[player];
			data->fFadeTime = 5.0f;
		}
	} else {
		SetVisibility(Element(&HudAmmo_Panel, 47), false);
	}
}

extern "C" GAME_SECTION(HudAmmo_UpdateInfoFade) void HudAmmo_UpdateInfoFade()
{
	hudAmmoPlayer_t *data = &ammoPlayers[GetCurrentCanvas()];
	if (data->fFadeTime > 0.0f && data->state == 2) {
		data->fFadeTime = (data->fFadeTime - 0.033f) >? 0.0f;
		float alpha = (data->fFadeTime / 5.0f) <? 1.0f;
		SetAlpha(Element(&HudAmmo_Panel, 47), alpha);
	}
}

extern "C" GAME_SECTION(HudAmmo_UpdateAmmo) void HudAmmo_UpdateAmmo()
{
	int player = GetCurrentCanvas();
	int gadget = HudAmmo_GetQSCurrentGadget();
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	LocalHero *hero = GB_GetLocalHeroFromSlot(player);
	int maximum = GadgetHasInfiniteAmmo(gadget) ? 0 : GetGadgetMaxAmmo(hero->pGadgetBox, gadget);
	if (g_gameType == 1 && g_NW_GameOptions[0x20])
		maximum = 0;
	if (data->iDisplayMaxAmmo != maximum) {
		data->iDisplayMaxAmmo = maximum;
		HudAmmo_SetAmmoMaxString(player, maximum);
	}
	data->iAmmo = GetGadgetAmmo(hero->pGadgetBox, gadget);
	if (data->iDisplayAmmo != data->iAmmo) {
		data->iDisplayAmmo = data->iAmmo;
		HudAmmo_SetAmmoString(player, data->iAmmo);
	}
}

extern "C" GAME_SECTION(HudAmmo_UpdateXP) void HudAmmo_UpdateXP()
{
	int player = GetCurrentCanvas();
	LocalHero *hero = GB_GetLocalHeroFromSlot(player);
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	int gadget = HudAmmo_GetQSCurrentGadget();
	float xp;
	if (g_gameType == 1) {
		int level = GetGadgetLevel(hero->pGadgetBox, gadget);
		int points = GetGadgetXP(hero->pGadgetBox, gadget);
		xp = (float)points / GetGadgetLevelDef(gadget, level)[2];
	} else {
		xp = GetGadgetLevelProgress(hero->pGadgetBox, gadget);
	}
	if (!gadget)
		xp = 0.0f;
	if (xp != data->fLastXP) {
		data->fLastXP = xp;
		GuiMain_FillTarget(Element(&HudAmmo_Panel, 45), Element(&HudAmmo_Panel, 46), xp, 0.0f, 0);
	}
}

extern "C" GAME_SECTION(HudAmmo_UpdateAvailableGadgets) void HudAmmo_UpdateAvailableGadgets()
{
	if (!g_gameType && g_gameRules == 1) {
		for (int i = 0; i < 2; ++i)
			ammoPlayers[i].iUpdates |= 0xc;
	}
}

extern "C" GAME_SECTION(HudAmmo_UpdateQSIcons) void HudAmmo_UpdateQSIcons()
{
	int player = GetCurrentCanvas();
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	LocalHero *hero = GB_GetLocalHeroFromSlot(player);
	int *page = quickPages[data->iQSPage];
	for (int i = 0; i < 8; ++i) {
		if (page[i] && (u8)HasGadget(hero->pGadgetBox, page[i]) &&
			(g_gameType || g_gameRules || !IsGadgetCoopOnly(i))) {
			int mod = GetActivePostFXMod(hero->pGadgetBox, page[i]);
			SetVisibility(Element(&HudAmmo_Panel, quickIcons[i] + 24), mod > 0);
			SetColor(Element(&HudAmmo_Panel, quickIcons[i] + 24), GuiMain_GetOmegaColor(mod));
			HudAmmo_SetIcon(Element(&HudAmmo_Panel, quickIcons[i] + 15), page[i]);
		} else {
			SetVisibility(Element(&HudAmmo_Panel, quickIcons[i] + 24), false);
			HudAmmo_SetIcon(Element(&HudAmmo_Panel, quickIcons[i] + 15), 0);
		}
	}
}

extern "C" GAME_SECTION(HudAmmo_UpdateSWIcons) void HudAmmo_UpdateSWIcons()
{
	int player = GetCurrentCanvas();
	LocalHero *hero = GB_GetLocalHeroFromSlot(player);
	int gadget = HudAmmo_GetQSCurrentGadget();
	int mod = GetActivePostFXMod(hero->pGadgetBox, gadget);
	HudAmmo_SetIcon(Element(&HudAmmo_Panel, 51), gadget);
	SetVisibility(Element(&HudAmmo_Panel, 52), mod > 0);
	SetColor(Element(&HudAmmo_Panel, 52), GuiMain_GetOmegaColor(mod));

	for (int i = 1; i < 3; ++i) {
		HudAmmo_SetIcon(Element(&HudAmmo_Panel, i + 37), switchGadgets[player][i]);
		mod = GetActivePostFXMod(hero->pGadgetBox, switchGadgets[player][i]);
		SetVisibility(Element(&HudAmmo_Panel, i + 39), mod > 0);
		SetColor(Element(&HudAmmo_Panel, i + 39), GuiMain_GetOmegaColor(mod));
	}
}

extern "C" GAME_SECTION(HudAmmo_UpdateGadgetLock) void HudAmmo_UpdateGadgetLock()
{
	int player = GetCurrentCanvas();
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	if (SlideDelt(data->fGadgetLock, (int)GuiMain_GetGadgetLock(player), 0.0f, 0.2f) != 0.0f)
		ammoPlayers[player].iUpdates |= 0x100;
}

extern "C" GAME_SECTION(HudAmmo_UpdateSWVisibility) void HudAmmo_UpdateSWVisibility()
{
	hudAmmoPlayer_t *data = &ammoPlayers[GetCurrentCanvas()];
	float offset = 1.0f - (1.0f - data->fGadgetLock) * (1.0f - data->fAnimFrame);
	SetPosition(Element(&HudAmmo_Panel, 36), offset * 0.0f + 0.5f, offset * -0.1f + 0.5f);
	SetAlpha(Element(&HudAmmo_Panel, 36), 1.0f - offset);
}

extern "C" GAME_SECTION(HudAmmo_UpdateQSCursor) void HudAmmo_UpdateQSCursor()
{
	int player = GetCurrentCanvas();
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	int slot = HudAmmo_GetQSCurrentSlot();
	LocalHero *hero = GB_GetLocalHeroFromSlot(player);
	if (pageButtons[hero->mpIndex])
		data->zPageTxt[0] = 0x13;
	else
		data->zPageTxt[0] = 0x15;
	if (data->bFlashDaBuddin) {
		data->fPagePulse = (data->fPagePulse + 0.02f) >? 0.0f;
		float pulse = FastCos(FastWrapRot(data->fPagePulse * 6.282185f));
		float alpha = Lerp___dupe2(0.0f, 1.0f, (pulse + 1.0f) * 0.5f);
		SetAlpha(Element(&HudAmmo_Panel, 35), alpha);
	}
	if (slot != 4)
		data->iRecenterTime = 100000000;
	else if (!FastDecTimer(data->iRecenterTime))
		slot = data->iCursor;
	if (slot != data->iCursor && FUN_00498158(player, quickPages[data->iQSPage][cursorSlots[slot]])) {
		data->iCursor = slot;
		GuiMain_PlaySound(24);
		ammoPlayers[player].iUpdates |= 9;
	}
	data->vAlphas[data->iCursor] = 1.0f;
	for (int i = 0; i < 9; ++i) {
		if ((g_gameType == 1 && data->iQSPage == 1 && i != 1 && i != 4) ||
			(i != 4 && !quickPages[data->iQSPage][cursorSlots[i]])) {
			SetColor(Element(&HudAmmo_Panel, i + 6), 0x80404040);
			SetAlpha(Element(&HudAmmo_Panel, i + 6), 1.0f);
		} else {
			if (data->iCursor != i)
				SlideDelt(data->vAlphas[i], 0.0f, 0.1f, 0.05f);
			SetColor(Element(&HudAmmo_Panel, i + 6), GuiMain_GetPlayerColor(player, 0));
			SetAlpha(Element(&HudAmmo_Panel, i + 6), data->vAlphas[i]);
		}
	}
}

extern "C" GAME_SECTION(HudAmmo_UpdateQSAnim) void HudAmmo_UpdateQSAnim()
{
	int player = GetCurrentCanvas();
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	float alpha = data->fAnimFrame;
	float offset = 1.0f - alpha;
	SetPosition(Element(&HudAmmo_Panel, 1), offset * -0.1f + 0.5f, offset * 0.0f + 0.5f);
	SetAlpha(Element(&HudAmmo_Panel, 1), alpha);
	ammoPlayers[player].iUpdates |= 0x100;
}

extern "C" GAME_SECTION(HudAmmo_CreateWidgets) void HudAmmo_CreateWidgets()
{
	int player = GetCurrentCanvas();
	hudAmmoPlayer_t *data = &ammoPlayers[player];
	switch (GuiMain_GetScreenMode(player)) {
	case 0:
	case 1:
	case 2:
	case 3:
		Create___dupe3(&HudAmmo_Panel, 15, -1);
		break;
	case 4:
		Create___dupe3(&HudAmmo_Panel, 16, -1);
		break;
	}
	SetCanvasLayer(11, HudAmmo_Panel);
	SetText(Element(&HudAmmo_Panel, 35), data->zPageTxt);
	SetText(Element(&HudAmmo_Panel, 48), data->zAmmo);
	SetText(Element(&HudAmmo_Panel, 50), data->zAmmoMax);
	SetText(Element(&HudAmmo_Panel, 49), ammoSlash);
	u32 color = GuiMain_GetPlayerColor(player, 0);
	u32 dark = GuiMain_GetPlayerColor(player, 2);
	SetVertexColors(Element(&HudAmmo_Panel, 46), dark, color, dark, color);
	SetDropShadow(Element(&HudAmmo_Panel, 51), true);
	for (int i = 0; i < 9; ++i) {
		SetDropShadow(Element(&HudAmmo_Panel, i + 15), true);
		SetAlpha(Element(&HudAmmo_Panel, i + 6), 0.0f);
		SetColor(Element(&HudAmmo_Panel, i + 6), color);
	}
	for (int i = 0; i < 2; ++i)
		SetDropShadow(Element(&HudAmmo_Panel, i + 38), true);
	SetAlpha(Element(&HudAmmo_Panel, 1), 0.0f);
	SetAlpha(Element(&HudAmmo_Panel, 36), 1.0f);
}

extern "C" GAME_SECTION(HudAmmo_ClearWidgets) void HudAmmo_ClearWidgets()
{
	ClearCanvasLayer(11);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004A9C20,
	"\tsw $0, 0x10($2)\n"
	"\tnop\n"
	"\taddu $2, $2, $5\n"
	"\tnop\n");
