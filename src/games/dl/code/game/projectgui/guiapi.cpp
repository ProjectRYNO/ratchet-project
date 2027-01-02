#include "common.h"
#include "game_section.h"
#include "types.h"

struct MobyInstance;
typedef void (*radarResponse_t)(int, MobyInstance *, void *);
typedef bool (*radarValidate_t)(int, MobyInstance *, void *);

extern "C" {
	char *msg_string(int);
	void HudBot_UpdateAvailableGadgets();
	void GuiMain_Startup(bool first);
	int GuiMain_GetScreenMode(int player);
	void GuiMain_NoInput(int player, int time, int exception);
	void GuiMain_SetGadgetLock(int player, int lock);
	u8 GuiMain_GetGadgetLock(int player);
	int GuiMain_GetState(int player);
	void GuiMain_GoToState(int player, int next);
	void HudInfo_PrintPrompt(int player, char *message, int frames);
	void HudInfo_PrintTimer(int player, char *message, int ticks, int frames);
	bool HudAmmo_AddGadget(int player, int gadget, int slot);
	bool FUN_004a7dd0(int player, int gadget);
	bool HudAmmo_SwapMainGadget(int player, int gadget);
	void HudAmmo_UnequipGadget(int player);
	void HudRadar_StartSelect(int player, int type, radarResponse_t select, radarValidate_t validate, int flags, void *args);
	void HudRadar_SetSelectInstructions(int player, char *text);
	void HudRadar_SetSelectPrompt(int player, char *text);
	void HudRadar_StopSelect(int player);
	bool HudRadar_IsActive(int player);
	bool HudRadar_IsNodeSelected(int player);
	void GuiHud_SetPanelVisibility(int player, int panels, bool visible);
	void HudRadar_SetMap(int level, int chunk);
	void HudAmmo_UpdateAvailableGadgets();
	void HudBolt_SetBoltMultiplier(int player, int multiplier);
	void HudMPInfo_PrintSpecialKill(int player, int type, int count);
	void GuiMain_AddMPTeam(int team, bool local);
	void GuiMain_SetMPScoreMax(int maxScore);
	void GuiMain_SetMPTeamScore(int team, int score);
	void GuiMain_SetMPGameTimer(int time);
	void HudMPNode_SetNodeCount(int count);
}

extern "C" GAME_SECTION(GUI_Startup) void GUI_Startup(bool first)
{
	GuiMain_Startup(first);
}

extern "C" GAME_SECTION(GUI_GetPlayerScreenMode) int GUI_GetPlayerScreenMode(int player)
{
	return GuiMain_GetScreenMode(player);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00496BA8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(GUI_NoInput) void GUI_NoInput(int player, int time)
{
	GuiMain_NoInput(player, time, 0);
}

extern "C" GAME_SECTION(GUI_SetGadgetLock) void GUI_SetGadgetLock(int player, bool lock)
{
	GuiMain_SetGadgetLock(player, lock);
}

extern "C" GAME_SECTION(GUI_GetGadgetLock) u8 GUI_GetGadgetLock(int player)
{
	return GuiMain_GetGadgetLock(player);
}

extern "C" GAME_SECTION(GUI_GetState) int GUI_GetState(int player)
{
	return GuiMain_GetState(player);
}

extern "C" GAME_SECTION(GUI_GoToState) void GUI_GoToState(int player, int next)
{
	GuiMain_GoToState(player, next);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00496C50,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(GUI_PrintPrompt) void GUI_PrintPrompt(int player, char *message)
{
	HudInfo_PrintPrompt(player, message, -1);
}

extern "C" GAME_SECTION(GUI_PrintPrompt___dupe2) void GUI_PrintPrompt___dupe2(int player, int tag)
{
	GUI_PrintPrompt(player, msg_string(tag));
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00496CE8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(GUI_PrintTimer) void GUI_PrintTimer(int player, char *message, int ticks)
{
	HudInfo_PrintTimer(player, message, ticks, -1);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00496D10,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(GUI_AddQuickselectGadget) bool GUI_AddQuickselectGadget(int player, int gadget, int slot)
{
	return HudAmmo_AddGadget(player, gadget, slot);
}

extern "C" GAME_SECTION(GUI_SetMainGadget) bool GUI_SetMainGadget(int player, int gadget)
{
	return FUN_004a7dd0(player, gadget);
}

extern "C" GAME_SECTION(GUI_SwapMainGadget) bool GUI_SwapMainGadget(int player, int gadget)
{
	return HudAmmo_SwapMainGadget(player, gadget);
}

extern "C" GAME_SECTION(GUI_UnequipGadget) void GUI_UnequipGadget(int player)
{
	HudAmmo_UnequipGadget(player);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00496DA0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(GUI_RadarSelect) void GUI_RadarSelect(int player, int type, radarResponse_t select, radarValidate_t validate, int flags, void *args)
{
	HudRadar_StartSelect(player, type, select, validate, flags, args);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00496DD0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(GUI_RadarSetSelectInstructions) void GUI_RadarSetSelectInstructions(int player, char *text)
{
	HudRadar_SetSelectInstructions(player, text);
}

extern "C" GAME_SECTION(GUI_RadarSetSelectPrompt) void GUI_RadarSetSelectPrompt(int player, char *text)
{
	HudRadar_SetSelectPrompt(player, text);
}

extern "C" GAME_SECTION(GUI_CancelRadarSelect) void GUI_CancelRadarSelect(int player)
{
	HudRadar_StopSelect(player);
}

extern "C" GAME_SECTION(GUI_IsRadarSelectActive) bool GUI_IsRadarSelectActive(int player)
{
	return HudRadar_IsActive(player);
}

extern "C" GAME_SECTION(GUI_IsRadarNodeSelected) bool GUI_IsRadarNodeSelected(int player)
{
	return HudRadar_IsNodeSelected(player);
}

extern "C" GAME_SECTION(GUI_SetHudPanelVisibility) void GUI_SetHudPanelVisibility(int player, int panels, bool visible)
{
	GuiHud_SetPanelVisibility(player, panels, visible);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00496E98,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(GUI_SetMap) void GUI_SetMap(int level, int chunk)
{
	HudRadar_SetMap(level, chunk);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00496EC8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(GUI_UpdateAvailableGadgets) void GUI_UpdateAvailableGadgets()
{
	HudAmmo_UpdateAvailableGadgets();
	HudBot_UpdateAvailableGadgets();
}

extern "C" GAME_SECTION(GUI_SetBoltMultiplier) void GUI_SetBoltMultiplier(int player, int multiplier)
{
	HudBolt_SetBoltMultiplier(player, multiplier);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00496F30,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(GUI_PrintMPSpecialKill) void GUI_PrintMPSpecialKill(int player, int type, int count)
{
	HudMPInfo_PrintSpecialKill(player, type, count);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00496F70,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(GUI_AddMPTeam) void GUI_AddMPTeam(int team, bool local)
{
	GuiMain_AddMPTeam(team, local);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00496F98,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(GUI_SetMPScoreMax) void GUI_SetMPScoreMax(int maxScore)
{
	GuiMain_SetMPScoreMax(maxScore);
}

extern "C" GAME_SECTION(GUI_SetMPTeamScore) void GUI_SetMPTeamScore(int team, int score)
{
	GuiMain_SetMPTeamScore(team, score);
}

extern "C" GAME_SECTION(GUI_SetMPGameTimer) void GUI_SetMPGameTimer(int time)
{
	GuiMain_SetMPGameTimer(time);
}

extern "C" GAME_SECTION(GUI_SetMPNodeCount) void GUI_SetMPNodeCount(int count)
{
	HudMPNode_SetNodeCount(count);
}
