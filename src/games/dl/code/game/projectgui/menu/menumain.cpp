#include "common.h"
#include "game_section.h"

#include "types.h"
#include "gameglobals.h"
#include "guber/Hero.h"
#include "pad.h"

typedef struct statMission {
	/* 0x00 */ u8 data[9];
	/* 0x09 */ u8 completed;
	/* 0x0a */ u8 remaining[2];
} statMission_t;

typedef struct statLevel {
	/* 0x000 */ statMission_t missions[64];
	/* 0x300 */ u8 flags;
	/* 0x301 */ u8 remaining[3];
} statLevel_t;

// The main menu reads Level through $gp. The missions callback uses its absolute address.
int currentLevel __asm__("D_21DE10") GAME_GP_DATA = 0;
extern int savedHorizontal[12] __asm__("D_171D80");
extern int savedVertical[12] __asm__("D_171D50");
extern "C" void MenuMain_UpdateVibrationString(int);
extern u8 mediaUnlocked[] __asm__("D_171B66");
u8 mediaOverride __asm__("D_21F7E9") GAME_GP_DATA = 0;

typedef struct mainScreen {
	/* 0x00 */ float x;
	/* 0x04 */ float y;
	/* 0x08 */ float width;
	/* 0x0c */ float height;
} mainScreen_t;

mainScreen_t languageScreen2 __asm__("D_21F7F0") GAME_GP_DATA = {};
mainScreen_t languageScreen4 __asm__("D_21F800") GAME_GP_DATA = {};
extern u8 menuLanguage[] __asm__("D_171DF5");

struct CameraTrainingInterface {
	/* 0x00 */ void (*RestoreOriginalHeroPad)();
	/* 0x04 */ void (*AcquireTrainingHeroPad)();
	/* 0x08 */ bool (*IsHeroInTraining)(int);
};

typedef struct menuSettings {
	/* 0x00 */ int palMode;
	/* 0x04 */ union {
		u16 both;
		u8 flags[2];
	} help;
	/* 0x06 */ u8 reserved[0xae];
	/* 0xb4 */ u8 vibration[8]; // GameSettings::ControllerVibrationOn uses lbu here.
} menuSettings_t;

extern menuSettings_t settings[] __asm__("bootSettings");
extern u8 returnToLobby[] __asm__("D_172435");
int lobbyScreen __asm__("D_21DE80") GAME_GP_DATA = 0;
extern int camMode[] __asm__("D_1711D0");
extern int upDown[3][10] __asm__("D_171E00");
extern int leftRight[3][10] __asm__("D_171E78");
extern int rotation[3][10] __asm__("gCameraRotationSettings");
extern u16 helpMessages[] __asm__("D_171D3C");
extern char stringFormat[] __asm__("D_21F820");
extern char speedFormat[] __asm__("D_21F838");
int cameraNames[3] __asm__("D_21F810") GAME_GP_DATA = {};
int horizontalNames[2] __asm__("D_21F828") GAME_GP_DATA = {};
int verticalNames[2] __asm__("D_21F830") GAME_GP_DATA = {};
extern "C" Hero *GB_GetLocalHeroFromSlot(int);
extern "C" int sprintf(char *, const char *, ...);

typedef struct mainButton {
	/* 0x00 */ u8 enabled;
	/* 0x04 */ char *text;
	/* 0x08 */ void (*command)(void *);
} mainButton_t;

typedef struct mainPlayer {
	/* 0x00 */ int mainCursor;
	/* 0x04 */ int optionsCursor;
	/* 0x08 */ int extrasCursor;
	/* 0x0c */ int mediaCursor;
	/* 0x10 */ int helpCursor;
	/* 0x14 */ char labels[6][64];
	/* 0x194 */ mainButton_t buttons[8];
	/* 0x1f4 */ int buttonCount;
} mainPlayer_t;

extern "C" {
	extern u8 InFrontEnd;
	extern PAD *pPad0 GAME_GP_DATA;
	extern mainPlayer_t MenuMain_PlayerData[4];
	extern int *gNumLocalHeroes;
	extern int Level;
	extern int nwLobbyInitIntoScreen;
	extern int gNumLocalHeroesInLastGame;
	void actuator_killWave(int, PAD *);
	void actuator_dbgstopwave(PAD *);
	void UpdatePad(PAD &);
	void ControllerSettingsToLobbyStorage();
	void SwitchToLevel(int, bool, int);
	extern statLevel_t mf_levelStats[];
	u8 GuiMain_CheckMainMenuSoundFlag();
	void GuiMain_ClearMainMenuSoundFlag();
	extern int g_gameRules;
	CameraTrainingInterface *MobyGetInterface___dupe2(int, int, int);
	extern int g_gameType;
	extern mainScreen_t MenuMain_vScreens[];
	int GuiMain_GetScreenMode(int);
	void GuiSupport_SetMenuTitle(int, char *);
	void GuiSupport_SetMenuTarget(int, float, float, float, float);
	void GuiSupport_SetMenuHeader(int, bool);
	void GuiSupport_SetMenuButtons(int, int, mainButton_t *);
	void GuiSupport_ShowMenu(int, void (*)(void *));
	void MenuMain_ExtrasCMDHelpLogCB(void *);
	void MenuMain_ExtrasCMDMovesCB(void *);
	void MenuMain_HelpCMDGoBackCB(void *);
	void MenuMain_ExtrasCMDCinematicsCB(void *);
	void MenuMain_MediaCMDRobotCutawaysCB(void *);
	void MenuMain_MediaCMDConceptArtCB(void *);
	void MenuMain_MediaCMDCharactersCB(void *);
	void MenuMain_MediaCMDCreditsCB(void *);
	void MenuMain_MediaCMDGoBackCB(void *);
	void MenuMain_OptionsCMDControlCB(void *);
	void MenuMain_OptionsCMDControl2CB(void *);
	void MenuMain_OptionsCMDSettingsCB(void *);
	void MenuMain_OptionsCMDSaveCB(void *);
	void MenuMain_OptionsCMDLoadCB(void *);
	void MenuMain_OptionsCMDQuitCB(void *);
	void MenuMain_OptionsCMDGoBackCB(void *);
	void MenuMain_MainCMDEquipmentCB(void *);
	void MenuMain_MainCMDExitCB(void *);
	void MenuMain_MainCMDExtrasCB(void *);
	void MenuMain_MainCMDHelpCB(void *);
	void MenuMain_MainCMDMissionsCB(void *);
	void MenuMain_MainCMDOptionsCB(void *);
	void MenuMain_MainCMDWeaponsCB(void *);
	void MenuMain_MainCMDWorldsCB(void *);
	void MenuMain_MultiCMDCameraCB(void *);
	void MenuMain_MultiCMDHelpMsgCB(void *);
	void MenuMain_MultiCMDLeftRightCB(void *);
	void MenuMain_MultiCMDQuitCB(void *);
	void MenuMain_MultiCMDSpeedCB(void *);
	void MenuMain_MultiCMDUpDownCB(void *);
	void MenuMain_MultiCMDVibrateCB(void *);
	void MenuMain_ExtrasCMDSkillsCB(void *);
	void MenuMain_ExtrasCMDLeaderboardCB(void *);
	void MenuMain_ExtrasCMDStatsCB(void *);
	void MenuMain_ExtrasCMDCheatsCB(void *);
	void MenuMain_ExtrasCMDSkinsCB(void *);
	void MenuMain_ExtrasCMDMediaCB(void *);
	void MenuMain_ExtrasCMDGoBackCB(void *);
	void FastMemSet(void *, int, int);
	void GuiSupport_SetMenuCursor(int, int);
	void MenuMain_ShowMenu(int, void (*)(void *), char *);
	u8 D_21F7E8 GAME_GP_DATA = 0;
	int GetCurrentCanvas();
	int GuiSupport_GetMenuCursor(int);
	void GuiMenu_PushScreen(int, int);
	void GuiMain_PlaySound(int);
	void GuiMain_GoToState(int, int);
	void RebootToFrontEnd();
	int GuiMain_GetMenuCommand(int);
	void GuiMain_SetMainMenuSoundFlag();
	void GuiSupport_CloseMenu(int);
	void GuiMenu_StartNextScreen(int);
	int mode_requestChange(int, int, int, int, char *);
	void FUN_0049e790(int, char *, void (*)(void *), int, int, bool, float, bool);
	void MenuMain_MultiCMDQuitConfirmCB(void *);
	char *msg_string(int);
	void GuiMenu_CloseMenu(int, int);
	void GuiMenu_PopScreen(int);
}

static inline int missionCompleted(int level, int mission)
{
	return (mf_levelStats[(level - 1) % 20].missions + mission)->completed;
}

extern "C" GAME_SECTION(MenuMain_UpdateCameraString) void MenuMain_UpdateCameraString(int player)
{
	mainPlayer_t &data = MenuMain_PlayerData[player];
	int index = GB_GetLocalHeroFromSlot(player)->mpIndex;
	int mode = camMode[index];
	char *buffer = data.labels[0];
	const char *format = stringFormat;
	char *title = msg_string(0x315f);
	sprintf(buffer, format, title, msg_string(cameraNames[mode]));
}

extern "C" GAME_SECTION(MenuMain_UpdateLeftRightString) void MenuMain_UpdateLeftRightString(int player)
{
	mainPlayer_t &data = MenuMain_PlayerData[player];
	int index = GB_GetLocalHeroFromSlot(player)->mpIndex;
	int mode = camMode[index];
	char *buffer = data.labels[1];
	const char *format = stringFormat;
	char *title = msg_string(0x3160);
	sprintf(buffer, format, title, msg_string(horizontalNames[leftRight[mode][index]]));
}

extern "C" GAME_SECTION(MenuMain_UpdateUpDownString) void MenuMain_UpdateUpDownString(int player)
{
	mainPlayer_t &data = MenuMain_PlayerData[player];
	int index = GB_GetLocalHeroFromSlot(player)->mpIndex;
	int mode = camMode[index];
	char *buffer = data.labels[2];
	const char *format = stringFormat;
	char *title = msg_string(0x3161);
	sprintf(buffer, format, title, msg_string(verticalNames[upDown[mode][index]]));
}

extern "C" GAME_SECTION(MenuMain_UpdateSpeedString) void MenuMain_UpdateSpeedString(int player)
{
	mainPlayer_t &data = MenuMain_PlayerData[player];
	int index = GB_GetLocalHeroFromSlot(player)->mpIndex;
	int mode = camMode[index];
	char *buffer = data.labels[3];
	const char *format = speedFormat;
	char *title = msg_string(0x3162);
	sprintf(buffer, format, title, rotation[mode][index] * 100 / 64);
}

extern "C" GAME_SECTION(MenuMain_UpdateVibrationString) void MenuMain_UpdateVibrationString(int player)
{
	mainPlayer_t &data = MenuMain_PlayerData[player];
	PAD *pad;
	if (InFrontEnd)
		pad = pPad0;
	else
		pad = GB_GetLocalHeroFromSlot(player)->pPad;
	int port = pad->port;
	int slot = pad->slot;
	int index = (port << 2) + slot;
	const char *format = stringFormat;
	char *buffer = data.labels[4];
	char *title = msg_string(0x3209);
	sprintf(buffer, format, title, msg_string(settings[0].vibration[index] ? 0x175 : 0x176));
}

extern "C" GAME_SECTION(MenuMain_UpdateHelpMsgString) void MenuMain_UpdateHelpMsgString(int player)
{
	mainPlayer_t &data = MenuMain_PlayerData[player];
	bool enabled = helpMessages[0] != 0;
	char *buffer = data.labels[5];
	const char *format = stringFormat;
	char *title = msg_string(0x234d);
	sprintf(buffer, format, title, msg_string(enabled ? 0x175 : 0x176));
}

extern "C" GAME_SECTION(MenuMain_InitButtons) void MenuMain_InitButtons(int player)
{
	mainPlayer_t *data = &MenuMain_PlayerData[player];
	data->buttonCount = 0;
}

extern "C" GAME_SECTION(MenuMain_AddButton) void MenuMain_AddButton(int player, char *text, void (*command)(void *), bool enabled)
{
	mainPlayer_t &data = MenuMain_PlayerData[player];
	data.buttons[data.buttonCount].enabled = enabled;
	data.buttons[data.buttonCount].command = command;
	data.buttons[data.buttonCount].text = text;
	++data.buttonCount;
}

extern "C" GAME_SECTION(MenuMain_ShowMenu) void MenuMain_ShowMenu(int player, void (*close)(void *), char *title)
{
	mainPlayer_t &data = MenuMain_PlayerData[player];
	mainScreen_t *screen = &MenuMain_vScreens[GuiMain_GetScreenMode(player)];
	if (menuLanguage[0] == 4) {
		if (GuiMain_GetScreenMode(player) == 2)
			screen = &languageScreen2;
		if (GuiMain_GetScreenMode(player) == 4)
			screen = &languageScreen4;
	}
	GuiSupport_SetMenuTitle(player, title);
	GuiSupport_SetMenuTarget(player, screen->x, screen->y, screen->width, screen->height);
	GuiSupport_SetMenuHeader(player, g_gameType != 1);
	GuiSupport_SetMenuButtons(player, data.buttonCount, data.buttons);
	GuiSupport_ShowMenu(player, close);
}

extern "C" GAME_SECTION(MenuMain_Init) void MenuMain_Init()
{
	FastMemSet(MenuMain_PlayerData, 0, sizeof(MenuMain_PlayerData));
	for (int i = 0; i < *gNumLocalHeroes; ++i) {
		MenuMain_PlayerData[i].mainCursor = 0;
		MenuMain_PlayerData[i].optionsCursor = 0;
		MenuMain_PlayerData[i].extrasCursor = 0;
		MenuMain_PlayerData[i].mediaCursor = 0;
	}
}

void MenuMain_StartMain(int player) __asm__("FUN_004b5ff0");
GAME_SECTION(FUN_004b5ff0) void MenuMain_StartMain(int player)
{
	mainPlayer_t &data = MenuMain_PlayerData[player];
	GuiSupport_SetMenuCursor(player, data.mainCursor);
	MenuMain_InitButtons(player);
	if (g_gameType == 1) {
		MenuMain_AddButton(player, data.labels[0], MenuMain_MultiCMDCameraCB, true);
		MenuMain_AddButton(player, data.labels[1], MenuMain_MultiCMDLeftRightCB, true);
		MenuMain_AddButton(player, data.labels[2], MenuMain_MultiCMDUpDownCB, true);
		MenuMain_AddButton(player, data.labels[3], MenuMain_MultiCMDSpeedCB, true);
		MenuMain_AddButton(player, data.labels[4], MenuMain_MultiCMDVibrateCB, true);
		if (*gNumLocalHeroes == 1) {
			MenuMain_AddButton(player, data.labels[5], MenuMain_MultiCMDHelpMsgCB, true);
			MenuMain_UpdateHelpMsgString(player);
		}
		MenuMain_UpdateCameraString(player);
		MenuMain_UpdateLeftRightString(player);
		MenuMain_UpdateUpDownString(player);
		MenuMain_UpdateSpeedString(player);
		MenuMain_UpdateVibrationString(player);
		MenuMain_AddButton(player, msg_string(0x239b), MenuMain_MultiCMDQuitCB, true);
	} else {
		int level = currentLevel;
		bool missions = (level != 1 && level != 21) || missionCompleted(level, 37) > 0;
		bool restricted = level == 15 || level == 35;
		CameraTrainingInterface *controls = MobyGetInterface___dupe2(0x2120, 0, 12);
		MenuMain_AddButton(player, msg_string(0x102), MenuMain_MainCMDWeaponsCB, !controls || !controls->IsHeroInTraining || !controls->IsHeroInTraining(0));
		MenuMain_AddButton(player, msg_string(0x174), MenuMain_MainCMDMissionsCB, missions);
		MenuMain_AddButton(player, msg_string(0x2f21), MenuMain_MainCMDWorldsCB, missions && !restricted);
		MenuMain_AddButton(player, msg_string(0x237a), MenuMain_MainCMDEquipmentCB, true);
		MenuMain_AddButton(player, msg_string(0x106), MenuMain_MainCMDHelpCB, true);
		MenuMain_AddButton(player, msg_string(0x107), MenuMain_MainCMDOptionsCB, true);
		MenuMain_AddButton(player, msg_string(0x237c), MenuMain_MainCMDExtrasCB, true);
	}
	MenuMain_AddButton(player, msg_string(0x362d), MenuMain_MainCMDExitCB, true);
	MenuMain_ShowMenu(player, MenuMain_MainCMDExitCB, 0);
	if (GuiMain_CheckMainMenuSoundFlag()) {
		GuiMain_PlaySound(1);
		GuiMain_ClearMainMenuSoundFlag();
	} else if (D_21F7E8) {
		GuiMain_PlaySound(1);
	}
	D_21F7E8 = 1;
}

extern "C" GAME_SECTION(MenuMain_StartOptions) void MenuMain_StartOptions(int player)
{
	GuiSupport_SetMenuCursor(player, MenuMain_PlayerData[player].optionsCursor);
	MenuMain_InitButtons(player);
	if (!g_gameType && g_gameRules == 1) {
		CameraTrainingInterface *controls = MobyGetInterface___dupe2(0x2120, 0, 12);
		MenuMain_AddButton(player, msg_string(0x30f9), MenuMain_OptionsCMDControlCB, !controls || !controls->IsHeroInTraining || !controls->IsHeroInTraining(0));
		MenuMain_AddButton(player, msg_string(0x30fa), MenuMain_OptionsCMDControl2CB, !controls || !controls->IsHeroInTraining || !controls->IsHeroInTraining(1));
	} else {
		CameraTrainingInterface *controls = MobyGetInterface___dupe2(0x2120, 0, 12);
		MenuMain_AddButton(player, msg_string(0x2f24), MenuMain_OptionsCMDControlCB, !controls || !controls->IsHeroInTraining || !controls->IsHeroInTraining(0));
	}
	MenuMain_AddButton(player, msg_string(0x2f25), MenuMain_OptionsCMDSettingsCB, true);
	MenuMain_AddButton(player, msg_string(0x143), MenuMain_OptionsCMDSaveCB, true);
	MenuMain_AddButton(player, msg_string(0x144), MenuMain_OptionsCMDLoadCB, true);
	MenuMain_AddButton(player, msg_string(0x239b), MenuMain_OptionsCMDQuitCB, true);
	MenuMain_AddButton(player, msg_string(0x362d), MenuMain_OptionsCMDGoBackCB, true);
	MenuMain_ShowMenu(player, MenuMain_OptionsCMDGoBackCB, msg_string(0x107));
}

extern "C" GAME_SECTION(MenuMain_StartExtras) void MenuMain_StartExtras(int player)
{
	GuiSupport_SetMenuCursor(player, MenuMain_PlayerData[player].extrasCursor);
	MenuMain_InitButtons(player);
	char *title = msg_string(0x2383);
	void (*command)(void *) = MenuMain_ExtrasCMDSkillsCB;
	register u8 enabled __asm__("$2") = Level != 15 && Level != 35;
	MenuMain_AddButton(player, title, command, enabled);
	MenuMain_AddButton(player, msg_string(0x3469), MenuMain_ExtrasCMDLeaderboardCB, true);
	MenuMain_AddButton(player, msg_string(0x31ce), MenuMain_ExtrasCMDStatsCB, true);
	MenuMain_AddButton(player, msg_string(0x1c1), MenuMain_ExtrasCMDCheatsCB, true);
	MenuMain_AddButton(player, msg_string(0x139e), MenuMain_ExtrasCMDSkinsCB, true);
	MenuMain_AddButton(player, msg_string(0x31cf), MenuMain_ExtrasCMDMediaCB, true);
	MenuMain_AddButton(player, msg_string(0x362d), MenuMain_ExtrasCMDGoBackCB, true);
	MenuMain_ShowMenu(player, MenuMain_ExtrasCMDGoBackCB, msg_string(0x237c));
}

extern "C" GAME_SECTION(MenuMain_StartMedia) void MenuMain_StartMedia(int player)
{
	GuiSupport_SetMenuCursor(player, MenuMain_PlayerData[player].mediaCursor);
	MenuMain_InitButtons(player);
	MenuMain_AddButton(player, msg_string(0x235f), MenuMain_ExtrasCMDCinematicsCB, true);
	MenuMain_AddButton(player, msg_string(0x31d5), MenuMain_MediaCMDRobotCutawaysCB, true);
	MenuMain_AddButton(player, msg_string(0x31d4), MenuMain_MediaCMDConceptArtCB, true);
	bool unlocked = mediaUnlocked[0] || mediaOverride;
	MenuMain_AddButton(player, msg_string(0x3264), MenuMain_MediaCMDCharactersCB, unlocked);
	MenuMain_AddButton(player, msg_string(0x31d3), MenuMain_MediaCMDCreditsCB, unlocked);
	MenuMain_AddButton(player, msg_string(0x362d), MenuMain_MediaCMDGoBackCB, true);
	MenuMain_ShowMenu(player, MenuMain_MediaCMDGoBackCB, msg_string(0x31cf));
}

extern "C" GAME_SECTION(MenuMain_StartHelp) void MenuMain_StartHelp(int player)
{
	GuiSupport_SetMenuCursor(player, MenuMain_PlayerData[player].helpCursor);
	MenuMain_InitButtons(player);
	MenuMain_AddButton(player, msg_string(0x1cf), MenuMain_ExtrasCMDHelpLogCB, true);
	MenuMain_AddButton(player, msg_string(0x2387), MenuMain_ExtrasCMDMovesCB, true);
	MenuMain_AddButton(player, msg_string(0x362d), MenuMain_HelpCMDGoBackCB, true);
	MenuMain_ShowMenu(player, MenuMain_HelpCMDGoBackCB, msg_string(0x106));
}

extern "C" GAME_SECTION(MenuMain_ResetMain) void MenuMain_ResetMain(int player)
{
	MenuMain_PlayerData[player].mainCursor = 0;
}

extern "C" GAME_SECTION(MenuMain_ResetOptions) void MenuMain_ResetOptions(int player)
{
	MenuMain_PlayerData[player].optionsCursor = 0;
}

extern "C" GAME_SECTION(MenuMain_ResetExtras) void MenuMain_ResetExtras(int player)
{
	MenuMain_PlayerData[player].extrasCursor = 0;
}

extern "C" GAME_SECTION(MenuMain_ResetMedia) void MenuMain_ResetMedia(int player)
{
	MenuMain_PlayerData[player].mediaCursor = 0;
}

extern "C" GAME_SECTION(MenuMain_ResetHelp) void MenuMain_ResetHelp(int player)
{
	MenuMain_PlayerData[player].helpCursor = 0;
}

extern "C" GAME_SECTION(MenuMain_Stop) void MenuMain_Stop(int player)
{
	if (GuiMain_GetMenuCommand(6) == 13) {
		GuiMain_SetMainMenuSoundFlag();
		GuiMain_PlaySound(5);
	}
	GuiSupport_CloseMenu(player);
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(MenuMain_StopExtrasOptions) void MenuMain_StopExtrasOptions(int player)
{
	if (GuiMain_GetMenuCommand(6) == 13) {
		GuiMain_SetMainMenuSoundFlag();
		GuiMain_PlaySound(5);
	}
	GuiSupport_CloseMenu(player);
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(MenuMain_StopMedia) void MenuMain_StopMedia(int player)
{
	if (GuiMain_GetMenuCommand(6) == 13) {
		GuiMain_SetMainMenuSoundFlag();
		GuiMain_PlaySound(6);
	}
	GuiSupport_CloseMenu(player);
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(MenuMain_StopHelp) void MenuMain_StopHelp(int player)
{
	if (GuiMain_GetMenuCommand(6) == 13) {
		GuiMain_SetMainMenuSoundFlag();
		GuiMain_PlaySound(6);
	}
	GuiSupport_CloseMenu(player);
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(MenuMain_MainCMDExitCB) void MenuMain_MainCMDExitCB(void *pArg)
{
	if (pArg) {
		GuiMenu_CloseMenu(GetCurrentCanvas(), 5);
	} else {
		GuiMain_PlaySound(5);
		GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
	}
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004B6BA0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(MenuMain_OptionsCMDGoBackCB) void MenuMain_OptionsCMDGoBackCB(void *pArg)
{
	if (pArg) {
		GuiMenu_CloseMenu(GetCurrentCanvas(), 5);
	} else {
		GuiMain_PlaySound(8);
		GuiMenu_PopScreen(GetCurrentCanvas());
		D_21F7E8 = 1;
	}
}

extern "C" GAME_SECTION(MenuMain_ExtrasCMDGoBackCB) void MenuMain_ExtrasCMDGoBackCB(void *pArg)
{
	if (pArg) {
		GuiMenu_CloseMenu(GetCurrentCanvas(), 5);
	} else {
		GuiMain_PlaySound(8);
		GuiMenu_PopScreen(GetCurrentCanvas());
		D_21F7E8 = 1;
	}
}

extern "C" GAME_SECTION(MenuMain_MediaCMDGoBackCB) void MenuMain_MediaCMDGoBackCB(void *pArg)
{
	if (pArg) {
		GuiMenu_CloseMenu(GetCurrentCanvas(), 5);
	} else {
		GuiMain_PlaySound(8);
		GuiMenu_PopScreen(GetCurrentCanvas());
	}
}

extern "C" GAME_SECTION(MenuMain_HelpCMDGoBackCB) void MenuMain_HelpCMDGoBackCB(void *pArg)
{
	if (pArg) {
		GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
	} else {
		GuiMain_PlaySound(8);
		GuiMenu_PopScreen(GetCurrentCanvas());
		D_21F7E8 = 1;
	}
}

extern "C" GAME_SECTION(MenuMain_MainCMDWeaponsCB) void MenuMain_MainCMDWeaponsCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].mainCursor = GuiSupport_GetMenuCursor(player);
	D_21F7E8 = 0;
	GuiMenu_PushScreen(player, 4);
}

extern "C" GAME_SECTION(MenuMain_MainCMDMissionsCB) void MenuMain_MainCMDMissionsCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].mainCursor = GuiSupport_GetMenuCursor(player);
	D_21F7E8 = 0;
	bool unlocked = missionCompleted(1, 8) > 0 && missionCompleted(1, 37) > 0;
	if ((Level == 1 || Level == 21) && unlocked)
		GuiMenu_PushScreen(player, 14);
	else
		GuiMenu_PushScreen(player, 2);
}

extern "C" GAME_SECTION(MenuMain_MainCMDWorldsCB) void MenuMain_MainCMDWorldsCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].mainCursor = GuiSupport_GetMenuCursor(player);
	D_21F7E8 = 0;
	GuiMenu_PushScreen(player, 3);
}

extern "C" GAME_SECTION(MenuMain_MainCMDEquipmentCB) void MenuMain_MainCMDEquipmentCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].mainCursor = GuiSupport_GetMenuCursor(player);
	D_21F7E8 = 0;
	GuiMenu_PushScreen(player, 5);
}

extern "C" GAME_SECTION(MenuMain_MainCMDOptionsCB) void MenuMain_MainCMDOptionsCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].mainCursor = GuiSupport_GetMenuCursor(player);
	D_21F7E8 = 0;
	GuiMenu_PushScreen(player, 6);
	GuiMain_PlaySound(7);
}

extern "C" GAME_SECTION(MenuMain_MainCMDExtrasCB) void MenuMain_MainCMDExtrasCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].mainCursor = GuiSupport_GetMenuCursor(player);
	D_21F7E8 = 0;
	GuiMenu_PushScreen(player, 13);
	GuiMain_PlaySound(7);
}

extern "C" GAME_SECTION(MenuMain_MainCMDHelpCB) void MenuMain_MainCMDHelpCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].mainCursor = GuiSupport_GetMenuCursor(player);
	D_21F7E8 = 0;
	GuiMenu_PushScreen(player, 30);
	GuiMain_PlaySound(7);
}

extern "C" GAME_SECTION(MenuMain_OptionsCMDControlCB) void MenuMain_OptionsCMDControlCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].optionsCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0x9);
}

extern "C" GAME_SECTION(MenuMain_OptionsCMDControl2CB) void MenuMain_OptionsCMDControl2CB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].optionsCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0xa);
}

extern "C" GAME_SECTION(MenuMain_OptionsCMDSettingsCB) void MenuMain_OptionsCMDSettingsCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].optionsCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0xc);
}

extern "C" GAME_SECTION(MenuMain_OptionsCMDSaveCB) void MenuMain_OptionsCMDSaveCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].optionsCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0x8);
}

extern "C" GAME_SECTION(MenuMain_OptionsCMDLoadCB) void MenuMain_OptionsCMDLoadCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].optionsCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0x7);
}

extern "C" GAME_SECTION(MenuMain_OptionsCMDQuitConfirmCB) void MenuMain_OptionsCMDQuitConfirmCB(void *pArg)
{
	if (pArg) {
		GuiMain_GoToState(GetCurrentCanvas(), 0);
		RebootToFrontEnd();
	} else {
		GuiMain_PlaySound(12);
	}
}

extern "C" GAME_SECTION(MenuMain_OptionsCMDQuitCB) void MenuMain_OptionsCMDQuitCB(void *pArg)
{
	GuiMain_PlaySound(11);
	int player = GetCurrentCanvas();
	FUN_0049e790(player, msg_string(0x2f27), MenuMain_OptionsCMDQuitConfirmCB, 3, 0, false, -1.0f, false);
}

extern "C" GAME_SECTION(MenuMain_ExtrasCMDHelpLogCB) void MenuMain_ExtrasCMDHelpLogCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].helpCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0x12);
}

extern "C" GAME_SECTION(MenuMain_ExtrasCMDLeaderboardCB) void MenuMain_ExtrasCMDLeaderboardCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].extrasCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0x18);
}

extern "C" GAME_SECTION(MenuMain_ExtrasCMDCinematicsCB) void MenuMain_ExtrasCMDCinematicsCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].mediaCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0x11);
}

extern "C" GAME_SECTION(MenuMain_ExtrasCMDMovesCB) void MenuMain_ExtrasCMDMovesCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].helpCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0x13);
}

extern "C" GAME_SECTION(MenuMain_ExtrasCMDCheatsCB) void MenuMain_ExtrasCMDCheatsCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].extrasCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0x14);
}

extern "C" GAME_SECTION(MenuMain_ExtrasCMDSkillsCB) void MenuMain_ExtrasCMDSkillsCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].extrasCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0x15);
}

extern "C" GAME_SECTION(MenuMain_ExtrasCMDSkinsCB) void MenuMain_ExtrasCMDSkinsCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].extrasCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0x1c);
}

extern "C" GAME_SECTION(MenuMain_ExtrasCMDStatsCB) void MenuMain_ExtrasCMDStatsCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].extrasCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0x17);
}

extern "C" GAME_SECTION(MenuMain_ExtrasCMDMediaCB) void MenuMain_ExtrasCMDMediaCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].extrasCursor = GuiSupport_GetMenuCursor(player);
	D_21F7E8 = 0;
	GuiMenu_PushScreen(player, 22);
	GuiMain_PlaySound(6);
}

extern "C" GAME_SECTION(MenuMain_MediaCMDCreditsCB) void MenuMain_MediaCMDCreditsCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].mediaCursor = GuiSupport_GetMenuCursor(player);
	mode_requestChange(9, 1, 0, 0, 0);
}

extern "C" GAME_SECTION(MenuMain_MediaCMDConceptArtCB) void MenuMain_MediaCMDConceptArtCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].mediaCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0x19);
}

extern "C" GAME_SECTION(MenuMain_MediaCMDCharactersCB) void MenuMain_MediaCMDCharactersCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].mediaCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0x1a);
}

extern "C" GAME_SECTION(MenuMain_MediaCMDRobotCutawaysCB) void MenuMain_MediaCMDRobotCutawaysCB(void *pArg)
{
	int player = GetCurrentCanvas();
	MenuMain_PlayerData[player].mediaCursor = GuiSupport_GetMenuCursor(player);
	GuiMenu_PushScreen(player, 0x1b);
}

extern "C" GAME_SECTION(MenuMain_MultiCMDCameraCB) void MenuMain_MultiCMDCameraCB(void *pArg)
{
	int player = GetCurrentCanvas();
	int index = GB_GetLocalHeroFromSlot(player)->mpIndex;
	camMode[index] = (camMode[index] + 1) % 3;
	GuiMain_PlaySound(16);
	MenuMain_UpdateCameraString(player);
	MenuMain_UpdateLeftRightString(player);
	MenuMain_UpdateUpDownString(player);
	MenuMain_UpdateSpeedString(player);
	MenuMain_UpdateVibrationString(player);
}

extern "C" GAME_SECTION(MenuMain_MultiCMDLeftRightCB) void MenuMain_MultiCMDLeftRightCB(void *pArg)
{
	int player = GetCurrentCanvas();
	int index = GB_GetLocalHeroFromSlot(player)->mpIndex;
	int mode = camMode[index];
	int &dir = leftRight[mode][index];
	int *saved = &savedHorizontal[player];
	saved[mode * 4] = dir = (dir & 1) ^ 1;
	GuiMain_PlaySound(16);
	MenuMain_UpdateLeftRightString(player);
}

extern "C" GAME_SECTION(MenuMain_MultiCMDUpDownCB) void MenuMain_MultiCMDUpDownCB(void *pArg)
{
	int player = GetCurrentCanvas();
	int index = GB_GetLocalHeroFromSlot(player)->mpIndex;
	int mode = camMode[index];
	int &dir = upDown[mode][index];
	int *saved = &savedVertical[player];
	saved[mode * 4] = dir = (dir & 1) ^ 1;
	GuiMain_PlaySound(16);
	MenuMain_UpdateUpDownString(player);
}

extern "C" GAME_SECTION(MenuMain_MultiCMDSpeedCB) void MenuMain_MultiCMDSpeedCB(void *pArg)
{
	int player = GetCurrentCanvas();
	int index = GB_GetLocalHeroFromSlot(player)->mpIndex;
	int mode = camMode[index];
	u32 offset = mode * sizeof(rotation[0]) + index * sizeof(rotation[0][0]);
	int &speed = *(int *)((u8 *)&rotation + offset);
	if (speed == 64)
		speed = 0;
	else {
		speed += 8;
		if (speed > 64)
			speed = 64;
	}
	bootSettings.CameraRotateSpeed[mode][player] = rotation[mode][index];
	GuiMain_PlaySound(16);
	MenuMain_UpdateSpeedString(player);
}

extern "C" GAME_SECTION(MenuMain_MultiCMDVibrateCB) void MenuMain_MultiCMDVibrateCB(void *pArg)
{
	int player = GetCurrentCanvas();
	PAD *pad;
	if (InFrontEnd)
		pad = pPad0;
	else
		pad = GB_GetLocalHeroFromSlot(player)->pPad;
	int port = pad->port;
	int slot = pad->slot;
	int index = (port << 2) + slot;
	menuSettings_t *prefs = settings;
	u8 *vibration = prefs->vibration;
	u8 &enabled = vibration[index];
	if (enabled)
		enabled = 0;
	else
		enabled = 1;
	GuiMain_PlaySound(16);
	MenuMain_UpdateVibrationString(player);
}

extern "C" GAME_SECTION(MenuMain_MultiCMDHelpMsgCB) void MenuMain_MultiCMDHelpMsgCB(void *pArg)
{
	bool enabled = !settings[0].help.both;
	settings[0].help.flags[1] = enabled;
	settings[0].help.flags[0] = enabled;
	for (int i = 0; i < *gNumLocalHeroes; ++i)
		MenuMain_UpdateHelpMsgString(i);
}

extern "C" GAME_SECTION(MenuMain_MultiCMDQuitConfirmCB) void MenuMain_MultiCMDQuitConfirmCB(void *pArg)
{
	if (!pArg)
		return;
	if (returnToLobby[0])
		lobbyScreen = 1;
	else
		nwLobbyInitIntoScreen = 0;
	for (int i = 0; i < *gNumLocalHeroes; ++i) {
		Hero *hero = GB_GetLocalHeroFromSlot(i);
		if (hero) {
			if (hero->pPad) {
				actuator_killWave(0, hero->pPad);
				hero->pPad->act_direct[0] = 0;
				hero->pPad->act_direct[1] = 0;
				UpdatePad(*hero->pPad);
			}
			actuator_dbgstopwave(hero->pPad);
		}
	}
	gNumLocalHeroesInLastGame = *gNumLocalHeroes;
	*gNumLocalHeroes = 1;
	ControllerSettingsToLobbyStorage();
	SwitchToLevel(0, true, -1);
}

extern "C" GAME_SECTION(MenuMain_MultiCMDQuitCB) void MenuMain_MultiCMDQuitCB(void *pArg)
{
	GuiMain_PlaySound(11);
	int player = GetCurrentCanvas();
	FUN_0049e790(player, msg_string(0x2f28), MenuMain_MultiCMDQuitConfirmCB, 3, 0, false, -1.0f, false);
}
