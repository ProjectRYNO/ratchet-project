#include "common.h"
#include "game_section.h"
#include "ige/core/core.h"
#include "ige/facadeapi/facadeApi.h"
#include "guber/LocalHero.h"
#include "pad.h"
struct ContextCommand {
	/* 0x00 */ int type;
	/* 0x04 */ moby *target;
};
struct botCommPrefix {
	/* 0x00 */ char initialized;
	/* 0x01 */ char isLocked;
	/* 0x02 */ char ignoreVehicles;
	/* 0x03 */ u8 botActive;
};
extern u32 helpMessages[] __asm__("HelpDataMessages");
extern u32 TotalPlayTime __asm__("TotalPlayTime");
extern int Level __asm__("Level");
extern int scanTime __asm__("BotHud_CommonData");
extern void *registeredDraws __asm__("pRegistered_MobyDraws");
extern "C" {
void RegisterDrawFunction(void *&, void (*)(moby *), moby *);
void MB_DrawDestroyIcon(moby *);
bool MB_FindVisibleContextCommand(ContextCommand &, int, moby *);
botCommPrefix *Bot_GetGlobalComm(void);
bool FastDecTimer(int *);
void Help_QueueMessageDelay(int, int, int, int);
void Help_QueueMessageOnce(int, int, int);
void Help_QueueMessageRepeatDelay(int, int, int, int);
}


#include "hudbot.h"

struct botWidget {
	/* 0x00 */ int frame;
	/* 0x04 */ int glow;
	/* 0x08 */ int icon;
};
struct CommandData {
	/* 0x00 */ int icon;
	/* 0x04 */ u32 color;
	/* 0x08 */ u8 targetMobyRequired;
	/* 0x09 */ u8 isSingleton;
	/* 0x0a */ u8 canBeOnDPad;
	/* 0x0c */ int timeLimit;
	/* 0x10 */ int soundId;
	/* 0x14 */ int msgTag;
	/* 0x18 */ short position;
	/* 0x1a */ short priority;
	/* 0x1c */ float maxDist;
};

extern CommandData commandData[] __asm__("CMD_CommandData");
extern botWidget widgets[] __asm__("D_3D1A78");
extern int g_gameType __asm__("g_gameType");
extern int g_gameRules __asm__("g_gameRules");
extern Hero *heroes[] __asm__("g_Hero");
extern Hero *MyHero __asm__("MyHero");
int gadgets[4] __asm__("BotHud_CoopGadgets") GAME_GP_DATA = {13, 12, 11, 16};
float nameLerp __asm__("BotHud_CmdNameLerp") GAME_GP_DATA = 0;
int updates __asm__("BotHud_Updates") GAME_GP_DATA = 0;
HANDLE_ID element(int *, int) __asm__("Element");
void createScreen(int *, int, int) __asm__("Create___dupe3");
float lerp(float, float, float) __asm__("Lerp___dupe2");
void issueCommand(moby *, int) __asm__("MB_IssueCommand___dupe2");
void issueCommand(vec4, int, int) __asm__("MB_IssueCommand");
bool gadgetAvailable(int, int) __asm__("FUN_00498158");
extern "C" {
u32 GuiMain_UpdatePulse(float &, float, u32, u32);
LocalHero *GB_GetLocalHeroFromSlot(int);
u64 HasGadget(GadgetBox *, int);
void GuiMain_FillTarget(int, int, float, float, int);
u32 GuiMain_GetTeamColor(int, int);
u32 GuiMain_GetPlayerColor(int, int);
int GuiMain_GetCurrentGadget(int);
bool GuiMain_EquipGadget(int, int);
int GuiMain_GetScreenMode(int);
char *MB_GetCommandName(int);
void HudAmmo_UpdateAvailableGadgets(void);
}

static inline int dpadButtons(const PAD *pad)
{
	return pad->digitalBitsOn & 0xf000;
}

extern "C" GAME_SECTION(BotHud_IsSlotEmpty) u8 BotHud_IsSlotEmpty(int iSlot)
{
	if (!g_gameType && !g_gameRules)
		return commands[iSlot].type == 0;
	return HasGadget(GB_GetLocalHeroFromSlot(GetCurrentCanvas())->pGadgetBox, gadgets[iSlot]) ^ (u64)1;
}

extern "C" GAME_SECTION(BotHud_DPadPressed) char BotHud_DPadPressed(int mask)
{
	PAD *pad = GB_GetLocalHeroFromSlot(GetCurrentCanvas())->pPad;
	return (~pad->digitalBitsPrev & pad->digitalBits & mask) && !(dpadButtons(pad) & ~mask);
}

extern "C" GAME_SECTION(BotHud_UpdateCommands) void BotHud_UpdateCommands(void)
{
	botHudPlayer_t *pData = &players[GetCurrentCanvas()];
	if (!g_gameType && !g_gameRules) {
		if (FastDecTimer(&scanTime)) {
			scanTime = 20;
			for (int slot = 0; slot < 4; ++slot) {
				if (pData->iFlashTime[slot])
					continue;
				ContextCommand newCommand;
				if (MB_FindVisibleContextCommand(newCommand, slot, commands[slot].target)) {
					switch (newCommand.type) {
					case 2:
						Help_QueueMessageDelay(0x3460, 0x7f1, 1200, 2);
						break;
					case 10:
						if (helpMessages[0x4ed0 / 4] < TotalPlayTime)
							helpMessages[0x4ed0 / 4] = TotalPlayTime;
						break;
					case 11:
						if (TotalPlayTime - helpMessages[0x4ed0 / 4] < 6000)
							Help_QueueMessageOnce(0x333a, 0x785, 2);
						break;
					case 5:
						Help_QueueMessageDelay(0x292a, 0x2a1, 420, 2);
						break;
					case 6:
						Help_QueueMessageDelay(0x292e, 0x2a5, 600, 2);
						break;
					case 9:
						if (Level != 1)
							Help_QueueMessageOnce(0x2987, 0x2fe, 2);
						Help_QueueMessageRepeatDelay(0x3202, 0x709, 1800, 2);
						break;
					case 12:
						break;
					}
					if (commands[slot].type != newCommand.type || commands[slot].target != newCommand.target) {
						commands[slot].type = newCommand.type;
						commands[slot].target = newCommand.target;
						if (commands[slot].type != 1)
							pData->iAttnTime[slot] = 90;
					}
					if (commands[slot].type == 9 && !Bot_GetGlobalComm()->botActive)
						pData->iAttnTime[slot] = 90;
				} else {
					commands[slot].type = 0;
					commands[slot].target = 0;
					pData->iAttnTime[slot] = 0;
				}
			}
		}
		if (commands[3].type == 2)
			RegisterDrawFunction(registeredDraws, MB_DrawDestroyIcon, commands[3].target);
	}
	updates |= 2;
}

extern "C" GAME_SECTION(BotHud_UpdateIcons) void BotHud_UpdateIcons(void)
{
	botHudPlayer_t *pData = &players[GetCurrentCanvas()];
	if (!g_gameType && !g_gameRules) {
		for (int i = 0; i < 4; ++i) {
			if (BotHud_IsSlotEmpty(i)) {
				SetVisibility(element(&screen, widgets[i].icon), pData->iFlashTime[i] != 0);
			} else {
				CommandData *data = &commandData[commands[i].type];
				SetTexture(element(&screen, widgets[i].icon), data->icon);
				SetVisibility(element(&screen, widgets[i].icon), true);
			}
		}
	}
}

extern "C" GAME_SECTION(BotHud_GetIconColor) u32 BotHud_GetIconColor(int iSlot)
{
	int iPlayer = GetCurrentCanvas();
	u32 color;
	if (!g_gameType && g_gameRules == 1) {
		color = GuiMain_GetTeamColor(4, 3);
		if (GuiMain_GetCurrentGadget(!iPlayer) == gadgets[iSlot])
			color = ((int)((color >> 24) * 0.2f) << 24) | (color & 0xffffff);
	} else {
		switch (commands[iSlot].type) {
		case 9:
			color = GuiMain_GetTeamColor(4, 3);
			break;
		case 12:
			color = GuiMain_GetPlayerColor(0, 2);
			break;
		default:
			color = 0x80d0d0d0;
			break;
		}
	}
	return color;
}

extern "C" GAME_SECTION(BotHud_UpdateFlash) void BotHud_UpdateFlash(void)
{
	int iPlayer = GetCurrentCanvas();
	botHudPlayer_t *pData = &players[iPlayer];
	for (int i = 0; i < 4; ++i) {
		if (BotHud_IsSlotEmpty(i)) {
			SetColor(element(&screen, widgets[i].glow), 0x40000000);
			continue;
		}
		u32 color = BotHud_GetIconColor(i);
		register botHudPlayer_t *flash __asm__("$3") = pData;
		if (flash->iFlashTime[i]) {
			flash->iFlashTime[i]--;
			color = GuiMain_UpdatePulse(pData->fFlashPulse[i], 0.2f, color, GuiMain_GetPlayerColor(iPlayer, 1));
		}
		SetColor(element(&screen, widgets[i].icon), color);
		color = 0x40000000;
		register int type __asm__("$3") = commands[i].type;
		if (type == 1) {
			pData->iAttnTime[i] = 0;
		} else if (pData->iAttnTime[i]) {
			pData->iAttnTime[i]--;
			color = GuiMain_UpdatePulse(pData->fAttnPulse[i], 0.05f, color, 0x80ffffff);
		}
		SetColor(element(&screen, widgets[i].glow), color);
	}
	u32 color1 = GuiMain_GetPlayerColor(iPlayer, 1);
	u32 color2 = GuiMain_GetPlayerColor(iPlayer, 2);
	if (pData->fLimit >= 1.0f) {
		u32 bright = GuiMain_GetPlayerColor(iPlayer, 3);
		color1 = GuiMain_UpdatePulse(pData->fLimitPulse, 0.04f, color1, bright);
		if ((g_gameType || g_gameRules != 1) && commands[2].type == 12)
			SetColor(element(&screen, widgets[2].glow), color1);
	}
	if (pData->iFillMode == 0)
		SetVertexColors(element(&screen, 6), color2, color1, color2, color1);
	else
		SetVertexColors(element(&screen, 6), color1, color1, color2, color2);
}

extern "C" GAME_SECTION(HudBot_UpdateAvailableGadgets) void HudBot_UpdateAvailableGadgets(void)
{
	players[0].iUpdate |= 1;
	players[1].iUpdate |= 1;
}

extern "C" GAME_SECTION(BotHud_UpdateName) void BotHud_UpdateName(void)
{
	nameLerp -= 0.05f;
	SetAlpha(element(&screen, 100), nameLerp);
	if (nameLerp <= 0.0f)
		updates &= ~8;
	else if (nameLerp < 1.0f)
		SetPosition(element(&screen, 100), 0.128f, lerp(0.74f, 0.7f, nameLerp));
}

extern "C" GAME_SECTION(BotHud_UpdateLimit) void BotHud_UpdateLimit(void)
{
	int iPlayer = GetCurrentCanvas();
	botHudPlayer_t *pData = &players[iPlayer];
	LocalHero *local = GB_GetLocalHeroFromSlot(iPlayer);
	Hero *hero = heroes[local->slot];
	if (hero->limitBreakPercentage != pData->fLimit) {
		pData->fLimit = hero->limitBreakPercentage;
		GuiMain_FillTarget(element(&screen, 5), element(&screen, 6), pData->fLimit, 0.0f, pData->iFillMode);
	}
}

extern "C" GAME_SECTION(BotHud_ActivateCommand) void BotHud_ActivateCommand(int iSlot)
{
	int iPlayer = GetCurrentCanvas();
	botHudPlayer_t *pData = &players[iPlayer];
	if (!g_gameType && !g_gameRules) {
		if (commands[iSlot].target)
			issueCommand(commands[iSlot].target, 0);
		else
			issueCommand(MyHero->pos, commands[iSlot].type, 0);
		pData->iFlashTime[iSlot] = 15;
		pData->iAttnTime[iSlot] = 0;
		nameLerp = 4.0f;
		updates |= 8;
		SetAlpha(element(&screen, 100), 1.0f);
		SetText(element(&screen, 100), MB_GetCommandName(commands[iSlot].type));
		SetPosition(element(&screen, 100), 0.128f, 0.7f);
	} else if (gadgetAvailable(iPlayer, gadgets[iSlot])) {
		HudBot_UpdateAvailableGadgets();
		HudAmmo_UpdateAvailableGadgets();
		pData->iFlashTime[iSlot] = 15;
		pData->iAttnTime[iSlot] = 0;
		GuiMain_EquipGadget(iPlayer, gadgets[iSlot]);
	}
}

extern "C" GAME_SECTION(BotHud_CreateWidgets) void BotHud_CreateWidgets(void)
{
	int iPlayer = GetCurrentCanvas();
	switch (GuiMain_GetScreenMode(GetCurrentCanvas())) {
	case 0:
	case 2:
		createScreen(&screen, 13, -1);
		players[iPlayer].iFillMode = 2;
		break;
	case 1:
	case 3:
	case 4:
		createScreen(&screen, 14, -1);
		players[iPlayer].iFillMode = 0;
		break;
	}
	SetCanvasLayer(6, screen);
	SetColor(element(&screen, 6), GuiMain_GetPlayerColor(iPlayer, 1));
	Create_WidgetText(element(&screen, 100));
	SetPosition(element(&screen, 100), 0.128f, 0.74f);
	SetScale(element(&screen, 100), 1.0f, 1.0f);
	SetColor(element(&screen, 100), 0x80d0d0d0);
	SetDropShadow(element(&screen, 100), true);
	SetAlignmentFlags(element(&screen, 100), 3, 2);
	SetAlpha(element(&screen, 100), 0.0f);
	int frame = screen;
	AddFrameToContainer(frame, element(&screen, 100));
}

extern "C" GAME_SECTION(BotHud_ClearWidgets) void BotHud_ClearWidgets(void)
{
	ClearCanvasLayer(6);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004AF730,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddu $2, $2, $5\n"
	"\tnop\n");
