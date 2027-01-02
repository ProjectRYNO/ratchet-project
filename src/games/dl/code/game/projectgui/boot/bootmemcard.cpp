#include "common.h"
#include "game_section.h"
#include "../../ige/core/core.h"
#include "../../ige/facadeapi/facadeApi.h"
#include "../../memcard.h"
#include "../../pad.h"

extern memcard_globals g_memcard __asm__("D_171948");
extern PAD *pPad0 __asm__("pPad0");
extern PAD Pad[] __asm__("Pad");

int BootMemcard_state __asm__("BootMemcard_state") GAME_GP_DATA = 1;
int BootMemcard_counter __asm__("D_21F65C") GAME_GP_DATA = 0;
int BootMain_InControllerDialog __asm__("D_21F668") GAME_GP_DATA = 0;
u8 BootMain_resetGame __asm__("BootMain_resetGame") GAME_GP_DATA = 0;

typedef struct bootStateStorage {
	/* 0x000 */ u8 prefix[0x9b0];
	/* 0x9b0 */ GuiState memcard;
	/* 0x9c8 */ GuiState main;
} bootStateStorage_t;

extern bootStateStorage_t bootStates __asm__("GuiSupport_CommonData");

// Static initialization guards at GuiMenu_CommonData + 0x1c and + 0x20.
int bootMemcardInitialized __asm__("D_2215BC") GAME_GP_DATA = 0;
int bootMainInitialized __asm__("D_2215C0") GAME_GP_DATA = 0;

char *msg_string_mtap(int id) __asm__("msg_string_mtap");
void GuiMenu_StartNextScreen(int player) __asm__("GuiMenu_StartNextScreen");
void GuiMenu_GoToScreen(int player, int screen) __asm__("GuiMenu_GoToScreen");
void GuiSupport_AbortDialog(int player) __asm__("GuiSupport_AbortDialog");
void GuiSupport_ShowDialog(int, char *, void (*)(void *), int, int, bool, float, bool) __asm__("FUN_0049e790");

void bootMemcardInit(GuiState &) __asm__("Init___dupe4");
void bootMemcardDeinit(GuiState &) __asm__("Deinit___dupe4");
void bootMemcardUpdate(GuiState &) __asm__("Update___dupe62");
void bootMainUpdate(GuiState &) __asm__("FUN_004a1e28");
bool bootMainControllersConnected() __asm__("FUN_004a1de0");
void bootMainRequestReset() __asm__("func_004A1E60");
extern "C" void BootMemcard_DCB_ExitScreen(void *arg);

extern "C" GAME_SECTION(GetBootMemcardState) GuiState &GetBootMemcardState()
{
	if (!bootMemcardInitialized) {
		GuiState_GuiState(&bootStates.memcard, bootMemcardInit, bootMemcardDeinit, bootMemcardUpdate, 0, 0);
		bootMemcardInitialized = 1;
	}
	return bootStates.memcard;
}

extern "C" GAME_SECTION(BootMemcard_Init) void BootMemcard_Init()
{
}

extern "C" GAME_SECTION(BootMemcard_Start) void BootMemcard_Start(int player)
{
	ResetState(&GetBootMemcardState());
	StartThread(GetBootMemcardState());
	BootMemcard_counter = 0;
	BootMemcard_state = 1;
}

extern "C" GAME_SECTION(BootMemcard_Stop) void BootMemcard_Stop(int player)
{
	GuiMenu_StartNextScreen(player);
}

GAME_SECTION(Init___dupe4) void bootMemcardInit(GuiState &)
{
}

GAME_SECTION(Update___dupe62) void bootMemcardUpdate(GuiState &state)
{
	switch (BootMemcard_state) {
	case 1:
		if (g_memcard.stage == 2 && g_memcard.nextstage < 0) {
			if (g_memcard.memcards[0].type != 2) {
				GuiSupport_ShowDialog(0, msg_string_mtap(0x19b), BootMemcard_DCB_ExitScreen, 3, 0, false, -1.0f, false);
				BootMemcard_state = 2;
			} else if (g_memcard.memcards[0].format && g_memcard.memcards[0].saveslot < -1 && g_memcard.memcards[0].free < 400) {
				GuiSupport_ShowDialog(0, msg_string_mtap(0x198), BootMemcard_DCB_ExitScreen, 3, 0, false, -1.0f, false);
				BootMemcard_state = 3;
			} else {
				BootMemcard_state = 4;
			}
		}
		break;
	case 2:
		if (g_memcard.stage == 2 && g_memcard.nextstage < 0 && g_memcard.memcards[0].type == 2) {
			GuiSupport_AbortDialog(0);
			BootMemcard_state = 1;
		}
		break;
	case 3:
		if (g_memcard.stage == 2 && g_memcard.nextstage < 0 && g_memcard.memcards[0].type != 2) {
			GuiSupport_AbortDialog(0);
			GuiSupport_ShowDialog(0, msg_string_mtap(0x19b), BootMemcard_DCB_ExitScreen, 3, 0, false, -1.0f, false);
			BootMemcard_state = 1;
		}
		break;
	case 4:
		GuiMenu_GoToScreen(0, 0x20);
		ExitState(&state);
		break;
	}
}

GAME_SECTION(Deinit___dupe4) void bootMemcardDeinit(GuiState &)
{
}

extern "C" GAME_SECTION(BootMemcard_DCB_ExitScreen) void BootMemcard_DCB_ExitScreen(void *arg)
{
	if (arg) {
		BootMemcard_state = 4;
	} else {
		GuiSupport_AbortDialog(0);
		BootMemcard_state = 1;
	}
}

extern "C" GAME_SECTION(GetBootMainState) GuiState &GetBootMainState()
{
	if (!bootMainInitialized) {
		GuiState_GuiState(&bootStates.main, 0, 0, bootMainUpdate, 0, 0);
		bootMainInitialized = 1;
	}
	return bootStates.main;
}

GAME_SECTION(FUN_004a1de0) bool bootMainControllersConnected()
{
	if (!pPad0->disconnected) {
		if (pPad0->multi_tap_connected)
			return !Pad[1].disconnected;
		else
			return !Pad[4].disconnected;
	}
	return false;
}

GAME_SECTION(FUN_004a1e28) void bootMainUpdate(GuiState &)
{
	if (BootMain_InControllerDialog && bootMainControllersConnected())
		GuiSupport_AbortDialog(0);
}

GAME_SECTION(func_004A1E60) void bootMainRequestReset()
{
	BootMain_resetGame = true;
}
