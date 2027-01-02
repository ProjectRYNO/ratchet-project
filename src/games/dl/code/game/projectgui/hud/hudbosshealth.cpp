#include "common.h"
#include "game_section.h"
#include "types.h"
#include "../../ige/core/core.h"
#include "../../ige/facadeapi/facadeApi.h"

typedef struct hudBossCommonData {
	/* 0x00 */ u32 players;
	/* 0x04 */ int state;
	/* 0x08 */ float hp;
	/* 0x0c */ float displayedHp;
	/* 0x10 */ u32 color;
	/* 0x14 */ u32 deltaColor;
	/* 0x18 */ int icon;
	/* 0x1c */ float offset;
	/* 0x20 */ float open;
	/* 0x24 */ u8 initiallyOpen;
	/* 0x25 */ u8 animate;
	/* 0x28 */ int delay;
	/* 0x2c */ u8 dirty;
	/* 0x30 */ float pulse;
	/* 0x34 */ int style;
} hudBossCommonData_t;

extern hudBossCommonData_t HudBoss_CommonData __asm__("HudBoss_CommonData");
extern Panel HudBoss_Screen __asm__("HudBoss_Screen");
extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");

void FastMemSet(void *, int, int) __asm__("FastMemSet");
int FastDecTimer(int &) __asm__("FastDecTimer");
int FastTweenColor(int, int, float) __asm__("FastTweenColor");
float SubLerp(float, float, float) __asm__("SubLerp");
float Lerp(float, float, float) __asm__("Lerp___dupe2");
float SlideDelt(float &, float, float, float) __asm__("SlideDelt");
HANDLE_ID Panel_Element(Panel *, int) __asm__("Element");
GuiState &GetHudBossState() __asm__("GetHudMPScoreState3");
u32 GuiMain_GetTeamColor(int team, int variant) __asm__("GuiMain_GetTeamColor");
void GuiHud_PanelClosed(int player, int panel) __asm__("GuiHud_PanelClosed");
int GuiMain_GetScreenMode(int player) __asm__("GuiMain_GetScreenMode");
float GuiMain_GetPulseLerp(float, float, float, float) __asm__("GuiMain_GetPulseLerp");
void GuiMain_FillTarget(int, int, float, float, int) __asm__("GuiMain_FillTarget");

extern "C" void HudBoss_CreateWidgets();
extern "C" void HudBoss_ClearWidgets();
extern "C" void HudBoss_UpdateWidgets();
extern "C" void HudBoss_UpdateDeltas();
extern "C" void HudBoss_UpdatePulse();
extern "C" void HudBoss_UpdateFancy();
void hudBossInit(GuiState &) __asm__("Init___dupe12");
void hudBossDeinit(GuiState &) __asm__("Deinit___dupe11");
void hudBossUpdate(GuiState &) __asm__("Update___dupe73");

extern "C" GAME_SECTION(HudBossHealth_Init) void HudBossHealth_Init()
{
	FastMemSet(&HudBoss_CommonData, 0, sizeof(HudBoss_CommonData));
	HudBoss_CommonData.color = GuiMain_GetTeamColor(2, 0);
	HudBoss_CommonData.deltaColor = GuiMain_GetTeamColor(2, 1);
	HudBoss_CommonData.initiallyOpen = true;
	HudBoss_CommonData.icon = 0;
}

extern "C" GAME_SECTION(HudBossHealth_Show) void HudBossHealth_Show(int player)
{
	if (!HudBoss_CommonData.players) {
		int canvas = GetCurrentCanvas();
		SetCurrentCanvas(4);
		ResetState(&GetHudBossState());
		StartThread(GetHudBossState());
		SetCurrentCanvas(canvas);
	}
	HudBoss_CommonData.players |= 1 << player;
}

extern "C" GAME_SECTION(HudBossHealth_Hide) void HudBossHealth_Hide(int player)
{
	HudBoss_CommonData.players &= ~(1 << player);
	if (!HudBoss_CommonData.players) {
		if (HudBoss_CommonData.animate)
			HudBoss_CommonData.state = 4;
		else
			HudBoss_CommonData.state = 3;
	} else {
		GuiHud_PanelClosed(player, 0x400);
	}
}

GAME_SECTION(Init___dupe12) void hudBossInit(GuiState &)
{
	HudBoss_CreateWidgets();
	HudBoss_CommonData.pulse = 0.0f;
	HudBoss_CommonData.displayedHp = HudBoss_CommonData.hp;
	HudBoss_CommonData.open = HudBoss_CommonData.initiallyOpen;
	SetTexture(Panel_Element(&HudBoss_Screen, 6), HudBoss_CommonData.icon);
	HudBoss_UpdateWidgets();
	HudBoss_UpdatePulse();
	if (HudBoss_CommonData.animate)
		HudBoss_CommonData.state = 2;
	else
		HudBoss_CommonData.state = 1;
}

GAME_SECTION(Deinit___dupe11) void hudBossDeinit(GuiState &)
{
	HudBoss_ClearWidgets();
	for (int i = 0; i < *gNumLocalHeroes; ++i)
		GuiHud_PanelClosed(i, 0x400);
}

GAME_SECTION(Update___dupe73) void hudBossUpdate(GuiState &state)
{
	switch (HudBoss_CommonData.state) {
	case 2:
		if (SlideDelt(HudBoss_CommonData.open, 1.0f, 0.0f, 0.05f) != 0.0f)
			HudBoss_UpdateFancy();
		else
			HudBoss_CommonData.state = 0;
		break;
	case 1:
		HudBoss_CommonData.state = 0;
		HudBoss_CommonData.open = 1.0f;
		break;
	case 4:
		if (SlideDelt(HudBoss_CommonData.open, 0.0f, 0.0f, 0.05f) != 0.0f)
			HudBoss_UpdateFancy();
		else
			HudBoss_CommonData.state = 3;
		break;
	case 3:
		HudBoss_CommonData.open = 0.0f;
		ExitState(&state);
		break;
	case 0:
		HudBoss_CommonData.animate = false;
		if (HudBoss_CommonData.dirty)
			HudBoss_UpdateDeltas();
		HudBoss_UpdatePulse();
		break;
	}
}

extern "C" GAME_SECTION(HudBoss_UpdateDeltas) void HudBoss_UpdateDeltas()
{
	bool dirty = false;
	bool update = false;

	if (HudBoss_CommonData.displayedHp != HudBoss_CommonData.hp) {
		if (HudBoss_CommonData.delay)
			FastDecTimer(HudBoss_CommonData.delay);
		else
			SlideDelt(HudBoss_CommonData.displayedHp, HudBoss_CommonData.hp, 0.1f, 0.005f);
		update = true;
		dirty = true;
	} else {
		HudBoss_CommonData.delay = 30;
	}
	if (update)
		HudBoss_UpdateWidgets();
	HudBoss_CommonData.dirty = dirty;
}

extern "C" GAME_SECTION(HudBoss_UpdateWidgets) void HudBoss_UpdateWidgets()
{
	float t = SubLerp(HudBoss_CommonData.delay, 15.0f, 30.0f);
	u32 color = FastTweenColor(HudBoss_CommonData.deltaColor, 0x80ffffff, t);
	SetColor(Panel_Element(&HudBoss_Screen, 4), color);
	GuiMain_FillTarget(Panel_Element(&HudBoss_Screen, 3), Panel_Element(&HudBoss_Screen, 5),
		HudBoss_CommonData.hp <? HudBoss_CommonData.displayedHp, 0.0f, HudBoss_CommonData.style);
	GuiMain_FillTarget(Panel_Element(&HudBoss_Screen, 3), Panel_Element(&HudBoss_Screen, 4),
		HudBoss_CommonData.hp >? HudBoss_CommonData.displayedHp, 0.0f, HudBoss_CommonData.style);
}

extern "C" GAME_SECTION(HudBoss_UpdatePulse) void HudBoss_UpdatePulse()
{
	u32 color = HudBoss_CommonData.color;

	if (HudBoss_CommonData.hp < 0.6f) {
		HudBoss_CommonData.pulse += Lerp(0.01f, 0.2f, 1.0f - SubLerp(HudBoss_CommonData.hp, 0.0f, 0.6f));
		float pulse = GuiMain_GetPulseLerp(HudBoss_CommonData.pulse, 0.5f, 0.2f, 0.3f);
		u32 flash = FastTweenColor(color, 0x80ffffff, SubLerp(HudBoss_CommonData.hp, 0.6f, 0.0f));
		color = FastTweenColor(color, flash, pulse);
	} else {
		HudBoss_CommonData.pulse = 0.0f;
	}
	SetColor(Panel_Element(&HudBoss_Screen, 5), color);
}

extern "C" GAME_SECTION(HudBoss_UpdateFancy) void HudBoss_UpdateFancy()
{
}

extern "C" GAME_SECTION(HudBoss_CreateWidgets) void HudBoss_CreateWidgets()
{
	switch (GuiMain_GetScreenMode(0)) {
	case 0:
	case 2:
		Panel_Create(&HudBoss_Screen, 0x11, -1);
		HudBoss_CommonData.style = 2;
		HudBoss_CommonData.offset = 0.1f;
		break;
	case 1:
	case 3:
	case 4:
		Panel_Create(&HudBoss_Screen, 0x12, -1);
		HudBoss_CommonData.offset = -0.4f;
		HudBoss_CommonData.style = 0;
		break;
	}
	SetCanvasLayer(10, HudBoss_Screen.m_iIndex);
}

extern "C" GAME_SECTION(HudBoss_ClearWidgets) void HudBoss_ClearWidgets()
{
	ClearCanvasLayer(10);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004B5470,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
