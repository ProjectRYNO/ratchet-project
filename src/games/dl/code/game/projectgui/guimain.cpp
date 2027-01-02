#include "common.h"
#include "fastfunc.h"
#include "guimain.h"
#include "game_section.h"
#include "guber/HeroInitBodyState.h"
#include "projectgui/screenstate.h"
#include "ige/facadeapi/facadeApi.h"
extern volatile u8 playerTeam0 __asm__("D_21DE32");
extern volatile u8 playerTeam1 __asm__("D_21DE33");
extern "C" int GetJuggSafeTeam(struct Hero *);

#include "../guber/Hero.h"
#include "../stats.h"
#include "../pad.h"
#include "../guber/GadgetBox.h"

extern "C" {
	extern int pendingGameMode;
	bool GB_VehicleIsHeroInDeadVehicle(Hero *);
	extern int Level;
	void PIB_Init();
	void GuiMain_InitTeamColors();
	void GuiMain_InitMPData();
	void GuiMenu_Init();
	void GuiHud_Init();
	void GuiSupport_Init();
	void GuiSupport_Start();
	void ResetState(GuiState &);
	void StartThread___dupe3(GuiState &);
	extern char D_21F590[];
	extern char gadgetNames[4][64] __asm__("D_002F31B8");
	int sprintf(char *, const char *, ...);
	char *msg_string(int);
	int GetGadgetLevel(GadgetBox *, int);
	int GuiMain_GetCurrentGadget(int);
	int mode_requestChange(int, int, int, int, int);
	int GetCurrentFrameRate();
	void SetModeChangeRequestDelay(int);
}

extern "C" {
	extern int GuiMain_UpdateTime GAME_GP_DATA;
	extern int GuiMain_Bindings[];
	extern u32 GuiMain_TeamColors[][4];
	extern int g_gameType;
	int menuPlayer __asm__("D_21F598") GAME_GP_DATA = 0;
	void PIB_Update();
	void GuiMain_StartNextState(int);
	void GuiHud_Stop(int);
	void GuiMenu_Stop(int);
	void GuiCutScene_Stop();
	void HudComplete_Hide(int);
	void GuiSupport_ShowCursors(int, int);
	void GuiSupport_ShowFrames(int, int);
	void GuiHud_Start(int);
	void GuiMenu_Start(int);
	void GuiCutScene_Start();
	void FUN_004b21c0(int);
	extern int gameMode;
	void FUN_004995f0();
	int mode_pop(int, int);
	float FastCos(float);
	float SubLerp(float, float, float);
	bool FUN_00498158(int, int);
	bool GuiMain_TakesInput(int, int);
	int GuiMain_GetCommand(int);
	extern u8 InFrontEnd GAME_GP_DATA;
	extern int *gNumLocalHeroes GAME_GP_DATA;
	extern PAD *pPad0 GAME_GP_DATA;
	bool GuiMain_CursorPrev(int &, int, bool (*)(int));
	bool GuiMain_CursorNext(int &, int, bool (*)(int));
	int GuiMain_GetPlayerHudTeam(int);
	extern int g_gameRules;
	bool RequestGadgetEquip(Hero *, int);
	u8 GuiMain_GetGadgetLock(int);
	int FUN_00498368(int, int);
	void FastDecTimer(int *);
	float SlideDelt(float &, float, float, float);
	void GuiMain_GoToState(int, int);
	Hero *GB_GetLocalHeroFromSlot(int);
	bool GuiMain_TestCommand(int, int);
	float GuiMain_GetPulseLerp(float, float, float, float);
	ST_MissionRewardData *ST_GetMissionRewardData___dupe2(ST_RewardType, int);
}

extern "C" {
	u8 mainMenuSoundFlag __asm__("D_21F5EF") GAME_GP_DATA = false;
	extern mpData_t GuiMain_MPData;
	extern guiPlayerData_t GuiMain_PlayerData[4];
	extern int slotWeapons[] __asm__("D_3D11D0");
	u32 FastTweenColor(u32, u32, float);
	short sound_CorePlay(u32, u32, void *);
	int sound_Update();
	void FUN_004a7958(int);
	void MenuWeapon_SetGadgetLock(int, int);
	void FastMemSet(void *, int, int);
}

extern "C" {
	void Update___dupe55(GuiState &);
	extern GuiState guiMainState __asm__("D_002F31A0");
	int guiMainStateReady __asm__("D_221530") GAME_GP_DATA = 0;
}

extern "C" GAME_SECTION(GetGuiMainState) GuiState &GetGuiMainState()
{
	if (!guiMainStateReady) {
		initScreenState(&guiMainState, 0, 0, Update___dupe55, 0, 0);
		register int ready __asm__("$3") = 1;
		guiMainStateReady = ready;
	}
	return guiMainState;
}

extern "C" GAME_SECTION(Update___dupe55) void Update___dupe55(GuiState &)
{
	for (int i = 0; i < 4; ++i)
		FastDecTimer(&GuiMain_PlayerData[i].iNoInput);
	++GuiMain_UpdateTime;
	PIB_Update();
}

extern "C" GAME_SECTION(GuiMain_Startup) void GuiMain_Startup(bool first)
{
	FastMemSet(GuiMain_PlayerData, 0, sizeof(GuiMain_PlayerData));
	PIB_Init();
	GuiMain_InitTeamColors();
	GuiMain_InitMPData();
	for (int player = 0; player < 4; ++player) {
		guiPlayerData_t *data = &GuiMain_PlayerData[player];
		if (player >= *gNumLocalHeroes) {
			data->iScreenMode = -1;
			data->iBaseFrame = 0;
			data->fOffsX = 0.0f;
			data->fOffsY = 0.0f;
		} else {
			switch (g_gameType) {
			case 0:
				if (*gNumLocalHeroes == 1 || Level <= 0) {
					data->iScreenMode = 0;
					data->iBaseFrame = 0;
					data->fOffsX = 0.0f;
					data->fOffsY = 0.0f;
				} else {
					data->iScreenMode = 1;
					data->iBaseFrame = 0;
					data->fOffsX = 0.0f;
					data->fOffsY = player == 1 ? 0.5f : 0.0f;
				}
				break;
			case 1:
				switch (*gNumLocalHeroes) {
				case 1:
					data->iScreenMode = 2;
					data->iBaseFrame = 60;
					data->fOffsX = 0.0f;
					data->fOffsY = 0.0f;
					break;
				case 2:
					data->iScreenMode = 3;
					data->iBaseFrame = 90;
					data->fOffsX = 0.0f;
					data->fOffsY = player == 1 ? 0.5f : 0.0f;
					break;
				case 3:
				case 4:
					data->iScreenMode = 4;
					data->iBaseFrame = 120;
					data->fOffsX = player & 1 ? 0.5f : 0.0f;
					data->fOffsY = player & 2 ? 0.5f : 0.0f;
					break;
				}
				break;
			}
		}
	}
	GuiMenu_Init();
	if (!InFrontEnd)
		GuiHud_Init();
	GuiSupport_Init();
	if (first) {
		GuiSupport_Start();
		ResetState(GetGuiMainState());
		StartThread___dupe3(GetGuiMainState());
	}
	if (InFrontEnd) {
		GuiMain_GoToState(0, 2);
	} else if (!g_gameType) {
		for (int i = 0; i < *gNumLocalHeroes; ++i)
			GuiMain_GoToState(i, 0);
	} else if (!Level || pendingGameMode == 10) {
		for (int i = 0; i < *gNumLocalHeroes; ++i)
			GuiMain_GoToState(i, 0);
	} else {
		for (int i = 0; i < *gNumLocalHeroes; ++i)
			GuiMain_GoToState(i, 0);
	}
}

extern "C" GAME_SECTION(GuiMain_TransTo) float GuiMain_TransTo(float &value, bool state)
{
	return SlideDelt(value, (int)state, 0.2f, 0.01f);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00497420,
	"\tsw $5, 0x18($2)\n"
	"\tnop\n"
	"\tlw $2, 0x18($3)\n"
	"\tnop\n"
	"\tlw $2, 0x14($3)\n"
	"\tnop\n");

extern "C" GAME_SECTION(GuiMain_NoInput) void GuiMain_NoInput(int player, int time, int exception)
{
	guiPlayerData_t *data = &GuiMain_PlayerData[player];
	data->iNoInput = time;
	data->iNoInputException = exception;
}

extern "C" GAME_SECTION(GuiMain_TakesInput) bool GuiMain_TakesInput(int player, int exception)
{
	guiPlayerData_t *data = &GuiMain_PlayerData[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	if (pendingGameMode != -2)
		return false;
	if (exception && exception == data->iNoInputException)
		return true;
	if (data->iNoInput)
		return false;
	if (g_gameType != 1 && data->iState == 1 && hero) {
		if (hero->hitPoints <= 0.0f)
			return false;
		int state = hero->state;
		if (state == HERO_STATE_DEATH || state == HERO_STATE_QUICKSAND_SINK || state == HERO_STATE_DROWN ||
			state == HERO_STATE_DEATH_FALL ||
			state == HERO_STATE_DEATHSAND_SINK || state == HERO_STATE_LAVA_DEATH || state == HERO_STATE_ICEWATER_FREEZE || state == HERO_STATE_ELECTRIC_DEATH ||
			state == HERO_STATE_DEATH_NO_FALL || state == HERO_STATE_WAIT_FOR_RESURRECT || GB_VehicleIsHeroInDeadVehicle(hero))
			return false;
	}
	return true;
}

extern "C" GAME_SECTION(GuiMain_CursorPrev) bool GuiMain_CursorPrev(int &current, int count, bool (*validate)(int))
{
	int next = current;
	next += count;
	--next;
	next %= count;
	if (validate) {
		while (next != current && !validate(next)) {
			next += count;
			--next;
			next %= count;
		}
	}
	if (next != current) {
		current = next;
		return true;
	}
	return false;
}

extern "C" GAME_SECTION(GuiMain_CursorNext) bool GuiMain_CursorNext(int &current, int count, bool (*validate)(int))
{
	int next = current;
	++next;
	next %= count;
	if (validate) {
		while (next != current && !validate(next)) {
			++next;
			next %= count;
		}
	}
	if (next != current) {
		current = next;
		return true;
	}
	return false;
}

extern "C" GAME_SECTION(GuiMain_ChangeSelection) bool GuiMain_ChangeSelection(int &current, int count, bool prev, void (*deselect)(), void (*select)(), bool (*validate)(int))
{
	int next = current;
	if (prev)
		GuiMain_CursorPrev(next, count, validate);
	else
		GuiMain_CursorNext(next, count, validate);
	if (current == next)
		return false;
	if (deselect)
		deselect();
	current = next;
	if (select)
		select();
	return true;
}

extern "C" GAME_SECTION(GuiMain_UpdateInOut) int GuiMain_UpdateInOut(int &time, int &vis, int maxVis)
{
	int old = vis;
	if (time) {
		FastDecTimer(&time);
		if (vis < maxVis)
			++vis;
		if (!time)
			return 4;
	} else {
		FastDecTimer(&vis);
	}
	if (old == vis)
		return 0;
	if (!old)
		return 1;
	if (!vis)
		return 2;
	return 3;
}

extern "C" GAME_SECTION(GuiMain_GetScreenMode) int GuiMain_GetScreenMode(int player)
{
	if ((u32)player >= 4)
		return player == 4 ? 0 : -1;
	return GuiMain_PlayerData[player].iScreenMode;
}

extern "C" GAME_SECTION(GuiMain_GetBaseFrame) int GuiMain_GetBaseFrame(int player)
{
	if ((u32)player < 4)
		return GuiMain_PlayerData[player].iBaseFrame;
	return -1;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00497878,
	"\tlw $2, 0x8($3)\n"
	"\tnop\n");

extern "C" GAME_SECTION(GuiMain_GetCanvasOffsets) void GuiMain_GetCanvasOffsets(int player, float &x, float &y)
{
	if ((u32)player < 4) {
		x = GuiMain_PlayerData[player].fOffsX;
		y = GuiMain_PlayerData[player].fOffsY;
	} else {
		x = 0.0f;
		y = 0.0f;
	}
}

extern "C" GAME_SECTION(GuiMain_GetSlotWeapon) int GuiMain_GetSlotWeapon(int slot)
{
	return slotWeapons[slot];
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004978D8,
	"\tlw $2, 0x0($4)\n"
	"\tnop\n");

extern "C" GAME_SECTION(GuiMain_SetModeBits) void GuiMain_SetModeBits(int player, int bits)
{
	GuiMain_PlayerData[player].iModeBits |= bits;
}

extern "C" GAME_SECTION(GuiMain_ClearModeBits) void GuiMain_ClearModeBits(int player, int bits)
{
	GuiMain_PlayerData[player].iModeBits &= ~bits;
}

extern "C" GAME_SECTION(GuiMain_SetNextState) void GuiMain_SetNextState(int player, int state)
{
	GuiMain_PlayerData[player].iNextState = state;
}

extern "C" GAME_SECTION(GuiMain_GetState) int GuiMain_GetState(int player)
{
	return GuiMain_PlayerData[player].iState;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00497978,
	"\tlw $2, 0x4($3)\n"
	"\tnop\n");

extern "C" GAME_SECTION(GuiMain_PlaySound) void GuiMain_PlaySound(int sound)
{
	sound_CorePlay(sound, 0, 0);
	sound_Update();
}

extern char numberSmall[] __asm__("D_21F568");
extern char numberThousands[] __asm__("D_21F570");
extern char numberMillions[] __asm__("D_21F580");
extern char numberBillions[] __asm__("D_3D1240");

extern "C" GAME_SECTION(GuiMain_PrintCommaNumber) void GuiMain_PrintCommaNumber(char *out, int value, bool showPlus)
{
	int sign;
	if (value >= 0)
		sign = showPlus ? '+' : ' ';
	else
		sign = '-';
	value = shieldAbsRow(value);
	if (value < 1000)
		sprintf(out, numberSmall, sign, value);
	else if (value < 1000000)
		sprintf(out, numberThousands, sign, value / 1000, value % 1000);
	else if (value < 1000000000)
		sprintf(out, numberMillions, sign, value / 1000000, value % 1000000 / 1000, value % 1000);
	else
		sprintf(out, numberBillions, sign, value / 1000000000, value % 1000000000 / 1000000,
			value % 1000000 / 1000, value % 1000);
}

extern "C" GAME_SECTION(GuiMain_FillTarget) void GuiMain_FillTarget(int source, int target, float fill, float padding, int direction)
{
	float left, top, right, bottom;
	GetBoundingRectangle(source, left, top, right, bottom);
	fill = (fill <? 1.0f) >? 0.0f;
	left += padding;
	right -= padding;
	top += padding * 1.33333f;
	bottom -= padding * 1.33333f;
	switch (direction) {
	case 0:
		right = left + (right - left) * fill;
		break;
	case 1:
		left = right - (right - left) * fill;
		break;
	case 2:
		top = bottom - (bottom - top) * fill;
		break;
	case 3:
		bottom = top + (bottom - top) * fill;
		break;
	case 4:
		fill = (right - left) * (1.0f - fill) * 0.5f;
		left += fill;
		right -= fill;
		break;
	case 5:
		fill = (bottom - top) * (1.0f - fill) * 0.5f;
		top += fill;
		bottom -= fill;
		break;
	}
	SetRectLTRB(target, left, top, right, bottom);
}

extern "C" GAME_SECTION(GuiMain_StopCurrentState) void GuiMain_StopCurrentState(int player)
{
	switch (GuiMain_PlayerData[player].iState) {
	case 0:
		GuiMain_StartNextState(player);
		break;
	case 1:
		GuiHud_Stop(player);
		break;
	case 2:
		GuiMenu_Stop(player);
		break;
	case 3:
		GuiCutScene_Stop();
		GuiMain_StartNextState(0);
		break;
	case 4:
		HudComplete_Hide(player);
		break;
	}
}

extern "C" GAME_SECTION(GuiMain_StartCurrentState) void GuiMain_StartCurrentState(int player)
{
	switch (GuiMain_PlayerData[player].iState) {
	case 0:
		GuiSupport_ShowCursors(player, 0);
		GuiSupport_ShowFrames(player, 0);
		break;
	case 1:
		GuiHud_Start(player);
		break;
	case 2:
		GuiMenu_Start(player);
		break;
	case 3:
		GuiCutScene_Start();
		break;
	case 4:
		FUN_004b21c0(player);
		break;
	}
}

extern "C" GAME_SECTION(GuiMain_StartNextState) void GuiMain_StartNextState(int player)
{
	if (g_gameType != 1 && GuiMain_PlayerData[player].iState == 2 && gameMode == 3) {
		FUN_004995f0();
		mode_pop(0, 0);
	}
	GuiMain_PlayerData[player].iState = GuiMain_PlayerData[player].iNextState;
	GuiMain_StartCurrentState(player);
}

extern "C" GAME_SECTION(GuiMain_GoToState) void GuiMain_GoToState(int player, int state)
{
	if (g_gameType != 1)
		player = 0;
	if (GuiMain_PlayerData[player].iState == state && GuiMain_PlayerData[player].iNextState == state)
		return;
	if (!g_gameType && g_gameRules == 1) {
		if (state == 1) {
			GuiMain_SetNextState(1, 1);
			GuiMain_StopCurrentState(1);
		} else if (GuiMain_GetState(1)) {
			GuiMain_SetNextState(1, 0);
			GuiMain_StopCurrentState(1);
		}
	}
	if (!InFrontEnd && g_gameType != 1 && state == 2) {
		mode_requestChange(3, 1, 1, 0, 0);
		SetModeChangeRequestDelay(GetCurrentFrameRate() != 0);
	}
	GuiMain_SetNextState(player, state);
	GuiMain_StopCurrentState(player);
}

extern "C" GAME_SECTION(GuiMain_PushState) void GuiMain_PushState(int player, int state)
{
	if (GuiMain_PlayerData[player].iState != state) {
		GuiMain_PlayerData[player].vPushedStates[GuiMain_PlayerData[player].iPushedCount] = GuiMain_PlayerData[player].iState;
		++GuiMain_PlayerData[player].iPushedCount;
		GuiMain_GoToState(player, state);
	}
}

extern "C" GAME_SECTION(GuiMain_PopState) void GuiMain_PopState(int player)
{
	if (GuiMain_PlayerData[player].iPushedCount > 0)
		GuiMain_GoToState(player, GuiMain_PlayerData[player].vPushedStates[--GuiMain_PlayerData[player].iPushedCount]);
}

extern "C" GAME_SECTION(GuiMain_SetGadgetLock) void GuiMain_SetGadgetLock(int player, int lock)
{
	if (GuiMain_PlayerData[player].bGadgetLock != lock) {
		GuiMain_PlayerData[player].bGadgetLock = lock;
		FUN_004a7958(player);
		MenuWeapon_SetGadgetLock(player, lock);
	}
}

extern "C" GAME_SECTION(GuiMain_GetGadgetLock) u8 GuiMain_GetGadgetLock(int player)
{
	return GuiMain_PlayerData[player].bGadgetLock;
}

extern "C" GAME_SECTION(GuiMain_GetCurrentGadget) int GuiMain_GetCurrentGadget(int player)
{
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	return hero->hudGadgets[0] ? hero->hudGadgets[0] : hero->desiredGadgets[0];
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00498150,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(FUN_00498158) bool FUN_00498158(int player, int gadget)
{
	if (g_gameType || g_gameRules != 1 || gadget == 14)
		return true;
	int other = !player;
	bool available = false;
	if (GuiMain_GetCurrentGadget(other) != gadget || (gadget == 2 && GuiMain_GetGadgetLock(other)))
		available = true;
	return available;
}

extern "C" GAME_SECTION(GuiMain_EquipGadget) bool GuiMain_EquipGadget(int player, int gadget)
{
	if (GuiMain_GetGadgetLock(player))
		return false;
	if (gadget != GuiMain_GetCurrentGadget(player) && FUN_00498158(player, gadget)) {
		RequestGadgetEquip(GB_GetLocalHeroFromSlot(player), gadget);
		return true;
	}
	return false;
}

extern "C" GAME_SECTION(GuiMain_GetGadgetVersionName) char * GuiMain_GetGadgetVersionName(int player, int gadget, bool showVersion, bool uppercase, int minLevel)
{
	char *buffer = gadgetNames[player];
	char *name;
	if (uppercase)
		name = msg_string(GadgetBox::GetGadgetDef(gadget, 0).uppercaseTag);
	else
		name = msg_string(GadgetBox::GetGadgetDef(gadget, 0).quickSelectTag);
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	int level = 0;
	if (hero && hero->pGadgetBox)
		level = GetGadgetLevel(hero->pGadgetBox, gadget);
	if (level >= minLevel && showVersion)
		sprintf(buffer, D_21F590, name, level + 1);
	else
		buffer = name;
	return buffer;
}

extern "C" GAME_SECTION(FUN_00498368) int FUN_00498368(int player, int exception)
{
	PAD *pad = 0;
	if (GuiMain_TakesInput(player, exception)) {
		if (InFrontEnd)
			pad = pPad0;
		else if (player < *gNumLocalHeroes)
			pad = GB_GetLocalHeroFromSlot(player)->pPad;
	}
	if (!pad)
		return 0;
	int command = GuiMain_GetCommand(pad->hudBitsOn);
	pad->hudBitsOn = 0;
	return command;
}

extern "C" GAME_SECTION(FUN_004983e0) int FUN_004983e0()
{
	return menuPlayer;
}

extern "C" GAME_SECTION(GuiMain_GetMenuCommand) int GuiMain_GetMenuCommand(int exception)
{
	int first;
	if (g_gameType != 1) {
		menuPlayer = 0;
		first = FUN_00498368(0, exception);
		if (!g_gameType && g_gameRules == 1) {
			int second = FUN_00498368(1, exception);
			if ((second && second < first) || !first) {
				first = second;
				menuPlayer = 1;
			}
		}
	} else {
		menuPlayer = GetCurrentCanvas();
		first = FUN_00498368(GetCurrentCanvas(), exception);
	}
	return first;
}

extern "C" GAME_SECTION(GuiMain_GetCommand) int GuiMain_GetCommand(int bits)
{
	for (int i = 0; i < 15; ++i) {
		if (GuiMain_TestCommand(bits, i)) {
			if (GuiMain_Bindings[i] == 0x100)
				return 13;
			return i;
		}
	}
	return 0;
}

extern "C" GAME_SECTION(GuiMain_TestCommand) bool GuiMain_TestCommand(int bits, int command)
{
	if ((u32)command >= 15)
		return false;
	if (!command)
		return !bits;
	return (bits & GuiMain_Bindings[command]) != 0;
}

extern "C" GAME_SECTION(GuiMain_GetPulseLerp) float GuiMain_GetPulseLerp(float time, float down, float up, float transition)
{
	float period = down + up + transition + transition;
	time -= (int)(time / period) * period;
	if (time < down)
		return 0.0f;
	float t;
	if (time < down + transition)
		return (FastCos((1.0f - SubLerp(time, down, down + transition)) * 3.14159265f) + 1.0f) * 0.5f;
	else if (time < down + transition + up)
		return 1.0f;
	else
		t = 1.0f - SubLerp(time, down + transition + up, period);
	return (FastCos((1.0f - t) * 3.14159265f) + 1.0f) * 0.5f;
}

extern "C" GAME_SECTION(GuiMain_UpdatePulse) u32 GuiMain_UpdatePulse(float &time, float rate, u32 colorA, u32 colorB)
{
	time += rate;
	return FastTweenColor(colorA, colorB, GuiMain_GetPulseLerp(time, 0.5f, 0.2f, 0.3f));
}

extern "C" GAME_SECTION(GuiMain_GetLightVariant) u32 GuiMain_GetLightVariant(u32 color)
{
	return FastTweenColor(color, 0x80ffffff, 0.5f);
}

extern "C" GAME_SECTION(GuiMain_GetDarkVariant) u32 GuiMain_GetDarkVariant(u32 color)
{
	register u32 black __asm__("$5") = 0x80000000;
	return FastTweenColor(color, black, 0.5f);
}

extern "C" GAME_SECTION(GuiMain_GetVividVariant) u32 GuiMain_GetVividVariant(u32 color)
{
	u32 alpha = color & 0xff000000;
	u32 red = color & 0xff;
	u32 green = (color & 0xff00) >> 8;
	u32 blue = (color >> 16) & 0xff;
	red = (u32)(red * 1.5f);
	if (red > 255)
		red = 255;
	green = (u32)(green * 1.5f);
	if (green > 255)
		green = 255;
	blue = (u32)(blue * 1.5f);
	if (blue > 255)
		blue = 255;
	return alpha | (blue << 16) | (green << 8) | red;
}

extern "C" GAME_SECTION(GuiMain_InitTeamColors) void GuiMain_InitTeamColors()
{
	for (int i = 0; i < 11; ++i) {
		if (!GuiMain_TeamColors[i][1])
			GuiMain_TeamColors[i][1] = GuiMain_GetVividVariant(GuiMain_TeamColors[i][0]);
		if (!GuiMain_TeamColors[i][2])
			GuiMain_TeamColors[i][2] = GuiMain_GetDarkVariant(GuiMain_TeamColors[i][0]);
		if (!GuiMain_TeamColors[i][3])
			GuiMain_TeamColors[i][3] = GuiMain_GetLightVariant(GuiMain_TeamColors[i][0]);
	}
}

extern "C" GAME_SECTION(GuiMain_GetTeamColor) u32 GuiMain_GetTeamColor(int team, int variant)
{
	if (team < 0 || variant < 0)
		return 0x80000000;
	return GuiMain_TeamColors[team][variant];
}

extern "C" GAME_SECTION(GuiMain_GetPlayerHudTeam) int GuiMain_GetPlayerHudTeam(int player)
{
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	register int team __asm__("$4") = GetJuggSafeTeam(hero);
	if (g_gameType != 1) {
		register int color __asm__("$2") = !player ? playerTeam0 : playerTeam1;
		if (color)
			team = color - 1;
	}
	return team;
}

extern "C" GAME_SECTION(GuiMain_GetPlayerColor) u32 GuiMain_GetPlayerColor(int player, int variant)
{
	return GuiMain_GetTeamColor(GuiMain_GetPlayerHudTeam(player), variant);
}

extern "C" GAME_SECTION(GuiMain_GetOmegaColor) u32 GuiMain_GetOmegaColor(int type)
{
	switch (type) {
	case 4: return GuiMain_GetTeamColor(10, 2);
	case 2: return GuiMain_GetTeamColor(0, 0);
	case 3: return GuiMain_GetTeamColor(0, 3);
	case 6: return GuiMain_GetTeamColor(4, 0);
	case 5: return GuiMain_GetTeamColor(5, 0);
	case 1: return GuiMain_GetTeamColor(3, 1);
	case 7: return GuiMain_GetTeamColor(2, 1);
	case 8: return GuiMain_GetTeamColor(6, 0);
	default: return GuiMain_GetTeamColor(4, 3);
	}
}

extern "C" GAME_SECTION(GuiMain_GetGadgetColor) u32 GuiMain_GetGadgetColor(int player, int gadget)
{
	Hero *hero = GB_GetLocalHeroFromSlot(g_gameType == 1 ? player : 0);
	u32 color;
	if (GadgetBox::GetGadgetDef(gadget, 0).isWeapon) {
		int level = GetGadgetLevel(hero->pGadgetBox, gadget);
		if (g_gameType == 1 ? level > 0 : level >= 10) {
			color = GuiMain_GetTeamColor(0, 0);
			if (g_gameType != 1) {
				u32 end = GuiMain_GetTeamColor(5, 0);
				color = FastTweenColor(color, end, SubLerp((float)level, 10.0f, 98.0f));
			}
		} else {
			color = 0x80d0d0d0;
		}
	} else {
		color = GuiMain_GetTeamColor(4, 3);
	}
	return color;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00498BB8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(GuiMain_GetBadgeColor) u32 GuiMain_GetBadgeColor(int type)
{
	switch (type) {
	case 1: return 0x80ab7d00;
	case 2: return 0x807b00c9;
	case 3: return 0x80518012;
	case 4: return 0x80144090;
	case 5: return 0x80444444;
	default: return 0;
	}
}

extern "C" GAME_SECTION(GuiMain_GetArmorColor) u32 GuiMain_GetArmorColor(int type)
{
	switch (type) {
	case 0: return 0x80780a00;
	case 1: return 0x80518012;
	case 2: return 0x80ab7d00;
	case 3: return 0x80144090;
	case 4: return 0x80444444;
	default: return 0;
	}
}

extern "C" GAME_SECTION(GuiMain_SetupReward) void GuiMain_SetupReward(ST_MissionRewardData *data)
{
	*data = *ST_GetMissionRewardData___dupe2(data->iType, data->iSubType);
}

extern "C" GAME_SECTION(GuiMain_SetMainMenuSoundFlag) void GuiMain_SetMainMenuSoundFlag()
{
	mainMenuSoundFlag = true;
}

extern "C" GAME_SECTION(GuiMain_ClearMainMenuSoundFlag) void GuiMain_ClearMainMenuSoundFlag()
{
	mainMenuSoundFlag = false;
}

extern "C" GAME_SECTION(GuiMain_CheckMainMenuSoundFlag) u8 GuiMain_CheckMainMenuSoundFlag()
{
	return mainMenuSoundFlag;
}

extern "C" GAME_SECTION(GuiMain_InitMPData) void GuiMain_InitMPData()
{
	FastMemSet(&GuiMain_MPData, 0, sizeof(GuiMain_MPData));
	for (int i = 9; i >= 0; --i)
		GuiMain_MPData.vTeams[i].iTeam = -1;
}

extern "C" GAME_SECTION(GuiMain_GetMPTeamCount) int GuiMain_GetMPTeamCount()
{
	return GuiMain_MPData.iTeams;
}

extern "C" GAME_SECTION(GuiMain_GetMPLocalTeamCount) int GuiMain_GetMPLocalTeamCount()
{
	return GuiMain_MPData.iLocalTeams;
}

extern "C" GAME_SECTION(GuiMain_IsMPDirty) bool GuiMain_IsMPDirty()
{
	if (GuiMain_MPData.bDirty) {
		GuiMain_MPData.bDirty = false;
		return true;
	}
	return false;
}

extern "C" GAME_SECTION(GuiMain_GetMPSortedTeam) MPTeamData_s *GuiMain_GetMPSortedTeam(int i)
{
	return GuiMain_MPData.vSortedTeams[i];
}

extern "C" GAME_SECTION(GuiMain_GetMPTime) int GuiMain_GetMPTime()
{
	return GuiMain_MPData.iTime;
}

extern "C" GAME_SECTION(GuiMain_GetMPMaxScore) int GuiMain_GetMPMaxScore()
{
	return GuiMain_MPData.iMaxScore;
}

static inline MPTeamData_s *teamAt(int i)
{
	return GuiMain_MPData.vSortedTeams[i];
}

extern "C" GAME_SECTION(GuiMain_AddMPTeam) void GuiMain_AddMPTeam(int id, bool local)
{
	MPTeamData_s *team = &GuiMain_MPData.vTeams[id];
	if (team->iTeam < 0) {
		team->iTeam = id;
		int i;
		for (i = 0; i < GuiMain_MPData.iTeams; ++i) {
			MPTeamData_s *other = teamAt(i);
			if (other->bLocal && local) {
				if (team->iScore > other->iScore || (team->iScore == other->iScore && team->iTeam < other->iTeam))
					break;
			}
			if (!other->bLocal && !local) {
				if (team->iScore > other->iScore || (team->iScore == other->iScore && team->iTeam < other->iTeam))
					break;
			}
			if (!other->bLocal && local)
				break;
		}
		for (int j = GuiMain_MPData.iTeams; j > i; --j)
			GuiMain_MPData.vSortedTeams[j] = GuiMain_MPData.vSortedTeams[j - 1];
		GuiMain_MPData.vSortedTeams[i] = team;
		GuiMain_MPData.bDirty = 1;
		++GuiMain_MPData.iTeams;
	}
	if (local && !team->bLocal) {
		team->bLocal = 1;
		GuiMain_MPData.iLocalTeams = 0;
		for (int i = 0; i < 10; ++i) {
			MPTeamData_s *other = &GuiMain_MPData.vTeams[i];
			if (other->iTeam >= 0 && other->bLocal)
				GuiMain_MPData.vLocalTeams[GuiMain_MPData.iLocalTeams++] = other;
		}
		GuiMain_MPData.bDirty = 1;
	}
}

extern "C" GAME_SECTION(GuiMain_SetMPScoreMax) void GuiMain_SetMPScoreMax(int iMax)
{
	if (GuiMain_MPData.iMaxScore != iMax) {
		GuiMain_MPData.iMaxScore = iMax;
		GuiMain_MPData.bDirty = true;
	}
}

extern "C" GAME_SECTION(GuiMain_SetMPTeamScore) void GuiMain_SetMPTeamScore(int id, int score)
{
	MPTeamData_s *team = &GuiMain_MPData.vTeams[id];
	int old = team->iScore;
	u8 local = team->bLocal;
	if (score == old)
		return;
	team->iScore = score;
	bool decreased = score < old;
	GuiMain_MPData.bDirty = 1;
	int i;
	for (i = 0; i < GuiMain_MPData.iTeams; ++i) {
		if (GuiMain_MPData.vSortedTeams[i] == team)
			break;
	}
	if (decreased) {
		for (; i < GuiMain_MPData.iTeams - 1; ++i) {
			MPTeamData_s *other = teamAt(i + 1);
			if (other->bLocal && local) {
				if (score > other->iScore || (score == other->iScore && id < other->iTeam))
					break;
			}
			if (!other->bLocal && !local) {
				if (score > other->iScore || (score == other->iScore && id < other->iTeam))
					break;
			}
			if ((other->bLocal && team->bLocal) || (!other->bLocal && !team->bLocal)) {
				GuiMain_MPData.vSortedTeams[i] = other;
				GuiMain_MPData.vSortedTeams[i + 1] = team;
			}
		}
	} else {
		if (i > 0) do {
			MPTeamData_s *other = teamAt(i - 1);
			if (other->bLocal && local) {
				if (score < other->iScore || (score == other->iScore && id > other->iTeam))
					break;
			}
			if (!other->bLocal && !local) {
				if (score < other->iScore || (score == other->iScore && id > other->iTeam))
					break;
			}
			if ((other->bLocal && team->bLocal) || (!other->bLocal && !team->bLocal)) {
				GuiMain_MPData.vSortedTeams[i] = other;
				GuiMain_MPData.vSortedTeams[i - 1] = team;
			}
		} while (--i > 0);
	}
}

extern "C" GAME_SECTION(GuiMain_SetMPGameTimer) void GuiMain_SetMPGameTimer(int iTime)
{
	if (GuiMain_MPData.iTime != iTime) {
		GuiMain_MPData.iTime = iTime;
		GuiMain_MPData.bDirty = true;
	}
}
