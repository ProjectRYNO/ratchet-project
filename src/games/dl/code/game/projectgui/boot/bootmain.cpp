#include "common.h"
#include "types.h"
#include "game_section.h"
#include "bootlanguages.h"

// Fields used by BootCampaign_Start in memcard_globals.
typedef struct bootCardState {
	/* 0x000 */ int port;
	/* 0x004 */ int slot;
	/* 0x008 */ int type;
	/* 0x00c */ int free;
	/* 0x010 */ int changed;
	/* 0x014 */ int format;
	/* 0x018 */ short saveslot;
	/* 0x01a */ short curslot;
	/* 0x01c */ u8 restOfCards[0x18c];
	/* 0x1a8 */ int cmd;
	/* 0x1ac */ int res;
	/* 0x1b0 */ int useslot;
	/* 0x1b4 */ int slotIndex;
	/* 0x1b8 */ int level;
	/* 0x1bc */ int sync;
	/* 0x1c0 */ int file;
	/* 0x1c4 */ int stage;
	/* 0x1c8 */ int substage;
	/* 0x1cc */ int nextstage;
	/* 0x1d0 */ int nextslot;
} bootCardState_t;

struct GuiState;
struct MobyInstance;

extern "C" {
	u8 BootMain_resetGame GAME_GP_DATA = 0;
	int firstTime GAME_GP_DATA = 0;
	extern int nwLobbyInitIntoScreen;
	int waitingForController __asm__("D_21F668") GAME_GP_DATA = 0;
	extern bootLanguageButton_t mainButtons[5] __asm__("D_3D90B8");
	extern bootLanguageButton_t campaignButtons[2] __asm__("D_3D90F8");
	extern bootCardState_t card __asm__("D_171948");
	void memcard_ResetGame();
	void memcard_Update();
	short sound_CorePlay(u32 sound, u32 flags, MobyInstance *pMoby);
	int sound_Update();
	int snd_FlushSoundCommands();
	char *msg_string(int id);
	void GuiSupport_SetMenuTarget(int player, float x, float y, float width, float height);
	void GuiSupport_SetMenuHeader(int player, bool show);
	void GuiSupport_SetMenuButtons(int player, int count, bootLanguageButton_t *buttons);
	void GuiSupport_ShowMenu(int player, bootLanguageCommand_t close);
	void GuiSupport_CloseMenu(int player);
	void GuiSupport_SetMenuCursor(int player, int cursor);
	void GuiSupport_ShowFrames(int player, int count);
	void GuiSupport_ShowCursors(int player, int count);
	void GuiMenu_StartNextScreen(int player);
	void GuiMenu_PushScreen(int player, int screen);
	GuiState &GetBootMainState();
	void ResetState(GuiState &state);
	void startMainThread(GuiState &state) __asm__("StartThread___dupe3");
	void ExitState(GuiState &state);
	void BootCampaign_SetMode(int mode);
	void BootCampaign_Exit(void *pArg);
	int coopAvailable() __asm__("FUN_004a1de0");
	void showDialog(int player, char *message, bootLanguageCommand_t command, int mode,
		int selected, bool alternateConfirm, float forcedHeight, bool reinit) __asm__("FUN_0049e790");
	void func_004A2148(void *pArg);
}

extern "C" GAME_SECTION(BootMain_Start) void BootMain_Start(int player)
{
	if (BootMain_resetGame) {
		memcard_ResetGame();
		BootMain_resetGame = 0;
	}
	if (firstTime) {
		sound_CorePlay(5, 0, 0);
		firstTime = 0;
	}

	mainButtons[0].zText = msg_string(0x23a2);
	mainButtons[1].zText = msg_string(0x23a3);
	mainButtons[2].zText = msg_string(0x23a4);
	mainButtons[3].zText = msg_string(0x2f25);
	mainButtons[4].zText = msg_string(0x14f);
	GuiSupport_SetMenuTarget(player, 0.685f, 0.28f, 0.37109375f, 0.048076924f);
	GuiSupport_SetMenuHeader(player, false);
	GuiSupport_SetMenuButtons(player, 5, mainButtons);
	GuiSupport_ShowMenu(player, 0);
	ResetState(GetBootMainState());
	startMainThread(GetBootMainState());
}

extern "C" GAME_SECTION(BootMain_Stop) void BootMain_Stop(int player)
{
	GuiSupport_CloseMenu(player);
	GuiMenu_StartNextScreen(player);
	ExitState(GetBootMainState());
}

extern "C" GAME_SECTION(BootMain_CMDSingleCB) void BootMain_CMDSingleCB(void *pArg)
{
	sound_CorePlay(11, 0, 0);
	sound_Update();
	while (snd_FlushSoundCommands()) {
	}
	BootCampaign_SetMode(0);
	GuiMenu_PushScreen(0, 33);
}

extern "C" GAME_SECTION(FUN_004a2020) void FUN_004a2020(void *pArg)
{
	if (!coopAvailable()) {
		waitingForController = 1;
		showDialog(0, msg_string(0x377f), func_004A2148, 0, 0, false, -1.0f, false);
		return;
	}
	sound_CorePlay(11, 0, 0);
	sound_Update();
	while (snd_FlushSoundCommands()) {
	}
	BootCampaign_SetMode(1);
	GuiMenu_PushScreen(0, 33);
}

extern "C" GAME_SECTION(BootMain_CMDMultiCB) void BootMain_CMDMultiCB(void *pArg)
{
	nwLobbyInitIntoScreen = 0;
	GuiMenu_PushScreen(0, 34);
	GuiSupport_ShowFrames(0, 0);
	GuiSupport_ShowCursors(0, 0);
}

extern "C" GAME_SECTION(BootMain_CMDSettingsCB) void BootMain_CMDSettingsCB(void *pArg)
{
	GuiMenu_PushScreen(0, 12);
}

extern "C" GAME_SECTION(BootMain_CMDLanguagesCB) void BootMain_CMDLanguagesCB(void *pArg)
{
	GuiMenu_PushScreen(0, 35);
}

extern "C" GAME_SECTION(func_004A2148) void func_004A2148(void *pArg)
{
	waitingForController = 0;
}

extern "C" GAME_SECTION(func_004A2150) void func_004A2150()
{
}

extern "C" GAME_SECTION(FUN_004a2158) void FUN_004a2158(int player)
{
	card.changed = 0;
	if (card.nextstage < 0) {
		card.nextslot = 0;
		card.nextstage = 7;
	}
	while (card.stage != 2 || card.nextstage >= 0) {
		memcard_Update();
	}
	if (card.saveslot >= -1)
		GuiSupport_SetMenuCursor(player, 1);
	else
		GuiSupport_SetMenuCursor(player, 0);
	campaignButtons[0].zText = msg_string(0x23b5);
	campaignButtons[1].zText = msg_string(0x144);
	GuiSupport_SetMenuTarget(player, 0.685f, 0.28f, 0.37109375f, 0.048076924f);
	GuiSupport_SetMenuHeader(player, false);
	GuiSupport_SetMenuButtons(player, 2, campaignButtons);
	GuiSupport_ShowMenu(player, BootCampaign_Exit);
	sound_CorePlay(7, 0, 0);
	sound_Update();
}
