#include "common.h"
#include "game_section.h"
#include "types.h"
#include "../../ige/core/core.h"
#include "../../ige/facadeapi/facadeApi.h"
#include "../../guber/Hero.h"
#include "../../guber/Vehicle.h"

typedef struct healthHudPlayer {
	/* 0x00 */ float vehicleHp;
	/* 0x04 */ float displayedVehicleHp;
	/* 0x08 */ float vehicleMaxHp;
	/* 0x0c */ float hp;
	/* 0x10 */ float displayedHp;
	/* 0x14 */ float maxHp;
	/* 0x18 */ int regenMode;
	/* 0x1c */ float regenPulse;
	/* 0x20 */ float progress;
	/* 0x24 */ float displayedProgress;
	/* 0x28 */ u8 inVehicle;
	/* 0x2c */ float vehicleLerp;
	/* 0x30 */ char text[8];
	/* 0x38 */ int delay;
	/* 0x3c */ int vehicleDelay;
	/* 0x40 */ int state;
	/* 0x44 */ int dirty;
	/* 0x48 */ float pulse;
	/* 0x4c */ float open;
} healthHudPlayer_t;

extern healthHudPlayer_t HealthHud_PlayerData[4] __asm__("D_00307F68");
extern Panel HealthHud_Screen __asm__("HealthHud_Screen");
extern Panel HealthHud_Vehicle __asm__("HealthHud_Vehicle");
extern int g_gameType __asm__("g_gameType");
extern s16 healthLimit[] __asm__("D_171B50");
// Retail consumes only the low byte of this return register.
int GuiHud_Lerp(float &, float) __asm__("GuiHud_Lerp");
Hero *GB_GetLocalHeroFromSlot(int) __asm__("GB_GetLocalHeroFromSlot");
float CalcProgressToNextHpLevel(Hero *) __asm__("CalcProgressToNextHpLevel");

void healthHudInit(GuiState &) __asm__("Init___dupe5");
void healthHudDeinit(GuiState &) __asm__("Deinit___dupe5");
void healthHudUpdate(GuiState &) __asm__("Update___dupe67");
extern "C" void HealthHud_UpdateOpen();
extern "C" void HealthHud_UpdateValues();
void FastMemSet(void *, int, int) __asm__("FastMemSet");
int FastDecTimer(int &) __asm__("FastDecTimer");
int FastTweenColor(int, int, float) __asm__("FastTweenColor");
float SubLerp(float, float, float) __asm__("SubLerp");
float Lerp(float, float, float) __asm__("Lerp___dupe2");
float SlideDelt(float &, float, float, float) __asm__("SlideDelt");
HANDLE_ID Panel_Element(Panel *, int) __asm__("Element");

u32 GuiMain_GetTeamColor(int team, int variant) __asm__("GuiMain_GetTeamColor");
void GuiHud_PanelClosed(int player, int panel) __asm__("GuiHud_PanelClosed");
int GuiMain_GetScreenMode(int player) __asm__("GuiMain_GetScreenMode");
float GuiMain_GetPulseLerp(float, float, float, float) __asm__("GuiMain_GetPulseLerp");
void GuiMain_FillTarget(int, int, float, float, int) __asm__("GuiMain_FillTarget");

extern "C" void HealthHud_CreateWidgets();
extern "C" void HealthHud_ClearWidgets();
extern "C" void HealthHud_UpdateWidgets();
extern "C" void HealthHud_UpdateDeltas();
extern "C" void HealthHud_UpdatePulse();

// Each player has an independent state and initialization guard.
extern GuiState healthState0 __asm__("D_00307F08");
int healthInitialized0 __asm__("D_221614") GAME_GP_DATA = 0;
extern GuiState healthState1 __asm__("D_00307F20");
int healthInitialized1 __asm__("D_221618") GAME_GP_DATA = 0;
extern GuiState healthState2 __asm__("D_00307F38");
int healthInitialized2 __asm__("D_22161C") GAME_GP_DATA = 0;
extern GuiState healthState3 __asm__("D_00307F50");
int healthInitialized3 __asm__("D_221620") GAME_GP_DATA = 0;
extern GuiState *healthStateTable[4] __asm__("D_21F6A8");

u32 GuiMain_UpdatePulse(float &, float, u32, u32) __asm__("GuiMain_UpdatePulse");
u32 GuiMain_GetPlayerColor(int, int) __asm__("GuiMain_GetPlayerColor");

extern "C" int sprintf(char *, const char *, ...);
extern const char healthFormat[] __asm__("D_21F6B8");
extern const int vehicleTextures[] __asm__("D_3D16E8");

static inline HANDLE_ID panelId(const Panel &panel)
{
	return panel.m_iIndex;
}

extern "C" GAME_SECTION(GetHealthHudState) GuiState & GetHealthHudState(int player)
{
	if (!healthInitialized0) {
		GuiState_GuiState(&healthState0, healthHudInit, healthHudDeinit, healthHudUpdate, 0, 0);
		healthInitialized0 = 1;
	}
	if (!healthInitialized1) {
		GuiState_GuiState(&healthState1, healthHudInit, healthHudDeinit, healthHudUpdate, 0, 0);
		healthInitialized1 = 1;
	}
	if (!healthInitialized2) {
		GuiState_GuiState(&healthState2, healthHudInit, healthHudDeinit, healthHudUpdate, 0, 0);
		healthInitialized2 = 1;
	}
	if (!healthInitialized3) {
		GuiState_GuiState(&healthState3, healthHudInit, healthHudDeinit, healthHudUpdate, 0, 0);
		healthInitialized3 = 1;
	}
	GuiState *states[4];

	__builtin_memcpy(states, healthStateTable, sizeof(states));
	return *states[player];
}

extern "C" GAME_SECTION(HudHealth_Init) void HudHealth_Init()
{
	FastMemSet(HealthHud_PlayerData, 0, sizeof(HealthHud_PlayerData));
}

extern "C" GAME_SECTION(HudHealth_Show) void HudHealth_Show(int player)
{
	int canvas = GetCurrentCanvas();

	SetCurrentCanvas(player);
	ResetState(&GetHealthHudState(player));
	StartThread(GetHealthHudState(player));
	SetCurrentCanvas(canvas);
}

extern "C" GAME_SECTION(HudHealth_Hide) void HudHealth_Hide(int player)
{
	healthHudPlayer_t *p = (healthHudPlayer_t *)(player * sizeof(healthHudPlayer_t) + (u32)HealthHud_PlayerData);

	p->state = 2;
}

GAME_SECTION(Init___dupe5) void healthHudInit(GuiState &)
{
	healthHudPlayer_t &p = HealthHud_PlayerData[GetCurrentCanvas()];

	HealthHud_CreateWidgets();
	HealthHud_UpdateValues();
	p.displayedHp = p.hp;
	p.displayedVehicleHp = p.vehicleHp;
	p.vehicleLerp = p.inVehicle;
	p.displayedProgress = p.progress;
	HealthHud_UpdateWidgets();
	p.dirty = 0;
	p.state = 0;
}

GAME_SECTION(Deinit___dupe5) void healthHudDeinit(GuiState &)
{
	HealthHud_ClearWidgets();
	GuiHud_PanelClosed(GetCurrentCanvas(), 2);
}

GAME_SECTION(Update___dupe67) void healthHudUpdate(GuiState &state)
{
	healthHudPlayer_t &p = HealthHud_PlayerData[GetCurrentCanvas()];

	switch (p.state) {
	case 0:
		if (!(u8)GuiHud_Lerp(p.open, 1.0f))
			p.state = 1;
		HealthHud_UpdateOpen();
		break;
	case 1:
		break;
	case 2:
		if (!(u8)GuiHud_Lerp(p.open, 0.0f))
			ExitState(&state);
		HealthHud_UpdateOpen();
		break;
	}
	HealthHud_UpdateValues();
	if (p.dirty)
		HealthHud_UpdateDeltas();
	HealthHud_UpdatePulse();
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004A5680,
	"\tsw $0, 0x1c($2)\n"
	"\tnop\n");

extern "C" GAME_SECTION(HealthHud_UpdateOpen) void HealthHud_UpdateOpen()
{
	healthHudPlayer_t &p = HealthHud_PlayerData[GetCurrentCanvas()];

	SetAlpha(Panel_Element(&HealthHud_Screen, -1), p.open);
	SetPosition(Panel_Element(&HealthHud_Screen, -1), 0.5f, (1.0f - p.open) * (-60.0f / 416.0f) + 0.5f);
}

extern "C" GAME_SECTION(HealthHud_UpdateValues) void HealthHud_UpdateValues()
{
	int player = GetCurrentCanvas();
	healthHudPlayer_t &p = HealthHud_PlayerData[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	bool inVehicle = hero->pVehicle != 0;

	if (p.inVehicle != inVehicle) {
		p.inVehicle = inVehicle;
		p.dirty = 1;
		p.pulse = 0.0f;
	}
	float hp, maxHp;
	if (p.inVehicle) {
		hp = hero->pVehicle->hitPoints;
		maxHp = hero->pVehicle->maxHP;
	} else {
		hp = 0.0f;
		maxHp = 1.0f;
	}
	if (p.displayedVehicleHp != p.vehicleHp || p.vehicleHp != hp || p.vehicleMaxHp != maxHp) {
		p.vehicleHp = hp;
		p.vehicleMaxHp = maxHp;
		p.dirty = 1;
	}
	if (g_gameType == 1) {
		hp = hero->hitPoints;
		maxHp = hero->maxHP;
	} else {
		hp = hero->hitPoints;
		maxHp = healthLimit[0];
	}
	if (p.displayedHp != p.hp || p.hp != hp || p.maxHp != maxHp) {
		if (g_gameType != 1 && p.maxHp < 100.0f && maxHp >= 100.0f) {
			float l, t, r, b;

			GetBoundingRectangle(Panel_Element(&HealthHud_Screen, 6), l, t, r, b);
			SetRectLTRB(Panel_Element(&HealthHud_Screen, 6), l, t, r - 0.03f, b);
		}
		p.hp = hp;
		p.maxHp = maxHp;
		p.dirty = 1;
	}
	if (g_gameType != 1) {
		hp = CalcProgressToNextHpLevel(hero);
		if (hp != p.progress) {
			p.progress = hp;
			p.dirty = 1;
		}
	}
}

extern "C" GAME_SECTION(HealthHud_UpdateDeltas) void HealthHud_UpdateDeltas()
{
	healthHudPlayer_t &p = HealthHud_PlayerData[GetCurrentCanvas()];

	int dirty = 0;

	if (SlideDelt(p.vehicleLerp, p.inVehicle, 0.0f, 0.05f) != 0.0f)
		dirty = 1;
	if (p.displayedHp != p.hp) {
		if (p.inVehicle)
			p.displayedHp = p.hp;
		else if (p.delay)
			FastDecTimer(p.delay);
		else
			SlideDelt(p.displayedHp, p.hp, 0.1f, 0.3f);
		dirty = 1;
	} else {
		p.delay = 30;
	}
	if (p.displayedVehicleHp != p.vehicleHp) {
		if (!p.inVehicle)
			p.displayedVehicleHp = p.vehicleHp;
		else if (p.vehicleDelay)
			FastDecTimer(p.vehicleDelay);
		else
			SlideDelt(p.displayedVehicleHp, p.vehicleHp, 0.1f, 0.3f);
		dirty = 1;
	} else {
		p.vehicleDelay = 30;
	}
	if (g_gameType != 1 && p.displayedProgress != p.progress)
		p.displayedProgress = p.progress;
	HealthHud_UpdateWidgets();
	p.dirty = dirty;
}

extern "C" GAME_SECTION(HealthHud_UpdateWidgets) void HealthHud_UpdateWidgets()
{
	int player = GetCurrentCanvas();
	healthHudPlayer_t &p = HealthHud_PlayerData[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);

	SetPosition(panelId(HealthHud_Screen), 0.5f, SubLerp(p.vehicleLerp, 0.0f, 0.6f) * (-60.0f / 416.0f) + 0.5f);
	SetPosition(panelId(HealthHud_Vehicle), 0.5f, (1.0f - SubLerp(p.vehicleLerp, 0.4f, 1.0f)) * (-60.0f / 416.0f) + 0.5f);
	if (p.inVehicle)
		SetTexture(Panel_Element(&HealthHud_Vehicle, 9), vehicleTextures[hero->pVehicle->pInterface->iVehicleType]);
	if (g_gameType != 1) {
		GuiMain_FillTarget(Panel_Element(&HealthHud_Screen, 9), Panel_Element(&HealthHud_Screen, 10), p.progress, 0.0f, 0);
		sprintf(p.text, healthFormat, p.maxHp >= 100.0f ? 3 : 2, (int)p.hp, (int)p.maxHp);
	}
	float hp;
	float displayed;
	if (p.inVehicle) {
		hp = p.vehicleHp / p.vehicleMaxHp;
		displayed = p.displayedVehicleHp / p.vehicleMaxHp;
		u32 color = GuiMain_GetTeamColor(4, 1);

		color = FastTweenColor(color, 0x80ffffff, SubLerp(p.vehicleDelay, 15.0f, 30.0f));
		SetColor(Panel_Element(&HealthHud_Vehicle, 7), color);
		GuiMain_FillTarget(Panel_Element(&HealthHud_Vehicle, 6), Panel_Element(&HealthHud_Vehicle, 8), hp <? displayed, 0.0f, 0);
		GuiMain_FillTarget(Panel_Element(&HealthHud_Vehicle, 6), Panel_Element(&HealthHud_Vehicle, 7), hp >? displayed, 0.0f, 0);
	} else {
		hp = p.hp / p.maxHp;
		displayed = p.displayedHp / p.maxHp;
		u32 color = GuiMain_GetPlayerColor(player, 1);

		color = FastTweenColor(color, 0x80ffffff, SubLerp(p.delay, 15.0f, 30.0f));
		SetColor(Panel_Element(&HealthHud_Screen, 7), color);
		GuiMain_FillTarget(Panel_Element(&HealthHud_Screen, 6), Panel_Element(&HealthHud_Screen, 8), hp <? displayed, 0.0f, 0);
		GuiMain_FillTarget(Panel_Element(&HealthHud_Screen, 6), Panel_Element(&HealthHud_Screen, 7), hp >? displayed, 0.0f, 0);
	}
}

extern "C" GAME_SECTION(HealthHud_UpdatePulse) void HealthHud_UpdatePulse()
{
	int player = GetCurrentCanvas();
	healthHudPlayer_t &p = HealthHud_PlayerData[player];

	u32 right, left;
	float pulse;
	if (!p.inVehicle) {
		left = 0x40000000;

		if (p.regenMode) {
			if (p.regenMode > 0)
				right = GuiMain_GetTeamColor(0, 1);
			else
				right = GuiMain_GetTeamColor(1, 1);
			left = GuiMain_UpdatePulse(p.regenPulse, 0.01f, 0x40000000, (right & 0xffffff) | 0x40000000);
		}
		SetColor(Panel_Element(&HealthHud_Screen, 1), left);
		float hp = p.hp / p.maxHp;
		left = GuiMain_GetPlayerColor(player, 1);
		right = FastTweenColor(GuiMain_GetPlayerColor(player, 0), 0x80000000, 0.25f);
		if (hp < 0.6f) {
			p.pulse += Lerp(0.01f, 0.2f, 1.0f - SubLerp(hp, 0.0f, 0.6f));
			pulse = GuiMain_GetPulseLerp(p.pulse, 0.5f, 0.2f, 0.3f);
			float intensity = SubLerp(hp, 0.6f, 0.0f);
			right = FastTweenColor(right, FastTweenColor(right, left, intensity), pulse);
			left = FastTweenColor(left, FastTweenColor(left, 0x80ffffff, intensity), pulse);
		}
		SetVertexColors(Panel_Element(&HealthHud_Screen, 8), left, right, left, right);
	} else {
		float hp = p.vehicleHp / p.vehicleMaxHp;
		left = GuiMain_GetTeamColor(4, 0);
		right = GuiMain_GetTeamColor(4, 2);
		if (hp < 0.6f) {
			p.pulse += Lerp(0.01f, 0.2f, 1.0f - SubLerp(hp, 0.0f, 0.6f));
			pulse = GuiMain_GetPulseLerp(p.pulse, 0.5f, 0.2f, 0.3f);
			float intensity = SubLerp(hp, 0.6f, 0.0f);
			left = FastTweenColor(left, FastTweenColor(left, 0x80ffffff, intensity), pulse);
		}
		SetVertexColors(Panel_Element(&HealthHud_Vehicle, 8), left, right, left, right);
	}
}

extern "C" GAME_SECTION(HealthHud_CreateWidgets) void HealthHud_CreateWidgets()
{
	int player = GetCurrentCanvas();
	healthHudPlayer_t &p = HealthHud_PlayerData[player];

	switch (GuiMain_GetScreenMode(player)) {
	case 0:
		Panel_Create(&HealthHud_Screen, 7, -1);
		Panel_Create(&HealthHud_Vehicle, 10, -1);
		SetText(Panel_Element(&HealthHud_Screen, 14), p.text);
		break;
	case 1:
		Panel_Create(&HealthHud_Screen, 7, -1);
		Panel_Create(&HealthHud_Vehicle, 11, -1);
		SetText(Panel_Element(&HealthHud_Screen, 14), p.text);
		break;
	case 2:
		Panel_Create(&HealthHud_Screen, 8, -1);
		Panel_Create(&HealthHud_Vehicle, 10, -1);
		break;
	case 3:
		Panel_Create(&HealthHud_Screen, 8, -1);
		Panel_Create(&HealthHud_Vehicle, 11, -1);
		break;
	case 4:
		Panel_Create(&HealthHud_Screen, 9, -1);
		Panel_Create(&HealthHud_Vehicle, 12, -1);
		break;
	}
	SetFrameContainerControlFlags(Panel_Element(&HealthHud_Screen, 2), 8, true);
	SetFrameContainerControlFlags(Panel_Element(&HealthHud_Screen, 3), 2, true);
	SetFrameContainerControlFlags(Panel_Element(&HealthHud_Vehicle, 2), 8, true);
	SetFrameContainerControlFlags(Panel_Element(&HealthHud_Vehicle, 3), 2, true);

	if (g_gameType != 1) {
		u32 right = GuiMain_GetPlayerColor(player, 0);
		u32 left = GuiMain_GetPlayerColor(player, 2);
		SetVertexColors(Panel_Element(&HealthHud_Screen, 10), left, right, left, right);
		if (p.maxHp >= 100.0f) {
			float l, t, r, b;

			GetBoundingRectangle(Panel_Element(&HealthHud_Screen, 6), l, t, r, b);
			SetRectLTRB(Panel_Element(&HealthHud_Screen, 6), l, t, r - 0.03f, b);
		}
	}
	GuiMain_FillTarget(Panel_Element(&HealthHud_Screen, 6), Panel_Element(&HealthHud_Screen, 8), 1.0f, 0.0f, 0);
	GuiMain_FillTarget(Panel_Element(&HealthHud_Screen, 6), Panel_Element(&HealthHud_Screen, 7), 1.0f, 0.0f, 0);
	GuiMain_FillTarget(Panel_Element(&HealthHud_Vehicle, 6), Panel_Element(&HealthHud_Vehicle, 8), 1.0f, 0.0f, 0);
	GuiMain_FillTarget(Panel_Element(&HealthHud_Vehicle, 6), Panel_Element(&HealthHud_Vehicle, 7), 1.0f, 0.0f, 0);
	CreateFrameContainer(Panel_Element(&HealthHud_Screen, -1));
	AddFrameToContainer(Panel_Element(&HealthHud_Screen, -1), panelId(HealthHud_Screen));
	AddFrameToContainer(Panel_Element(&HealthHud_Screen, -1), panelId(HealthHud_Vehicle));
	SetCanvasLayer(8, Panel_Element(&HealthHud_Screen, -1));
}

extern "C" GAME_SECTION(HealthHud_ClearWidgets) void HealthHud_ClearWidgets()
{
	ClearCanvasLayer(8);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004A66D0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddu $2, $2, $5\n"
	"\tnop\n");
