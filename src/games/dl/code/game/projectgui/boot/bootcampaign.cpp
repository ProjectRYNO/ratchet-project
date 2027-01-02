#include "common.h"
#include "types.h"
#include "game_section.h"

#include "bootlanguages.h"
#include "../../memcard.h"

extern memcard_globals g_memcard __asm__("D_171948");
extern int *g_PatchData __asm__("g_PatchData");
extern int g_newlevelnum __asm__("g_newlevelnum");
extern int g_newlevel __asm__("g_newlevel");
int memcard_LoadPatch(u8 *, u32) __asm__("memcard_LoadPatch");
int memcard_PatchLoaded(int *) __asm__("memcard_PatchLoaded");
int DNAS_ExtractPatch(u8 *, u32, u32 *) __asm__("DNAS_ExtractPatch");
char *msg_string_mtap(int) __asm__("msg_string_mtap");
void GuiSupport_AbortDialog(int) __asm__("GuiSupport_AbortDialog");
void GuiSupport_ShowDialog(int, char *, void (*)(void *), int, int, bool, float, bool) __asm__("FUN_0049e790");
extern "C" void func_004A2688(void *);

struct GuiState;
struct MobyInstance;

extern "C" {
	extern int BootCampaign_mode;
	extern int patchSettings[] __asm__("D_171948");
	int patchInitialized __asm__("D_2215C4") GAME_GP_DATA = 0; // GuiMenu_CommonData + 0x24
	extern u8 GuiSupport_CommonData[];
	void resetPatchState(GuiState *state) __asm__("ResetState");
	void startPatchThread(GuiState *state) __asm__("StartThread___dupe3");
	typedef void (*patchCallback_t)(GuiState &);
	void initPatchState(GuiState *state, patchCallback_t init, patchCallback_t deinit,
		patchCallback_t update, patchCallback_t enter, patchCallback_t exit) __asm__("GuiState");
	void func_004A2440(GuiState &state);
	void func_004A2680(GuiState &state);
	void FUN_004a2448(GuiState &state);
	int D_21F670 GAME_GP_DATA = 0;
	int D_21F674 GAME_GP_DATA = 0;
	extern bootLanguageButton_t languageButtons[3] __asm__("D_3D9110");
	void GuiSupport_CloseMenu(int player);
	void GuiMenu_StartNextScreen(int player);
	void GuiMenu_PushScreen(int player, int screen);
	void GuiMenu_PopScreen(int player);
	short sound_CorePlay(u32 sound, u32 flags, MobyInstance *pMoby);
	void SetLanguage(u16 language);
	char *msg_string(int id);
	void GuiSupport_SetMenuButtons(int player, int count, bootLanguageButton_t *buttons);
}

extern "C" GAME_SECTION(BootCampaign_Stop) void BootCampaign_Stop(int player)
{
	GuiSupport_CloseMenu(player);
	GuiMenu_StartNextScreen(0);
}

extern "C" GAME_SECTION(BootCampaign_SetMode) void BootCampaign_SetMode(int mode)
{
	BootCampaign_mode = mode;
}

extern "C" GAME_SECTION(BootCampaign_GetMode) int BootCampaign_GetMode()
{
	return BootCampaign_mode;
}

extern "C" GAME_SECTION(BootCampaign_CMDNewGameCB) void BootCampaign_CMDNewGameCB(void *pArg)
{
	GuiMenu_PushScreen(0, 8);
}

extern "C" GAME_SECTION(BootCampaign_CMDLoadCB) void BootCampaign_CMDLoadCB(void *pArg)
{
	GuiMenu_PushScreen(0, 7);
}

extern "C" GAME_SECTION(BootCampaign_Exit) void BootCampaign_Exit(void *pArg)
{
	sound_CorePlay(8, 0, 0);
	GuiMenu_PopScreen(0);
}

extern "C" GAME_SECTION(GetMenuSkinScreenState) GuiState &GetMenuSkinScreenState()
{
	if (!patchInitialized) {
		initPatchState((GuiState *)&GuiSupport_CommonData[0x9e0],
			func_004A2440, func_004A2680, FUN_004a2448, 0, 0);
		register int ready __asm__("$3") = 1;
		patchInitialized = ready;
	}
	return *(GuiState *)&GuiSupport_CommonData[0x9e0];
}

extern "C" GAME_SECTION(func_004A23B8) void func_004A23B8()
{
}

extern "C" GAME_SECTION(FUN_004a23c0) void FUN_004a23c0(int player)
{
	resetPatchState(&GetMenuSkinScreenState());
	startPatchThread(&GetMenuSkinScreenState());
	D_21F670 = 0;
	D_21F674 = 0;
	register int *settings __asm__("$3") = patchSettings;
	settings[4] = 0;
	if (settings[115] < 0) {
		settings[116] = 0;
		settings[115] = 7;
	}
}

extern "C" GAME_SECTION(FUN_004a2420) void FUN_004a2420(int player)
{
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(func_004A2440) void func_004A2440(GuiState &state)
{
}

extern "C" GAME_SECTION(FUN_004a2448) void FUN_004a2448(GuiState &state)
{
	if (D_21F670 < 4 && !g_PatchData)
		D_21F670 = 4;
	++D_21F674;
	int *patch = g_PatchData;
	switch (D_21F670) {
	case 0:
		if (D_21F674 > 20)
			D_21F670 = 1;
		break;
	case 1:
		if (g_memcard.stage < 3 && g_memcard.nextstage < 0) {
			g_memcard.useslot = 0;
			if (g_memcard.memcards[0].saveslot >= -1 && memcard_LoadPatch((u8 *)patch, 0x10000)) {
				GuiSupport_ShowDialog(0, msg_string_mtap(0x3777), 0, 1, 0, false, -1.0f, false);
				D_21F670 = 2;
			} else {
				*patch = 0;
				D_21F670 = 4;
			}
		}
		break;
	case 2: {
		int loaded = memcard_PatchLoaded(patch);
		if (loaded < 0)
			break;
		GuiSupport_AbortDialog(0);
		if (g_memcard.err) {
			*patch = 0;
			g_memcard.err = 0;
			GuiSupport_ShowDialog(0, msg_string_mtap(0x38ac), func_004A2688, 2, 0, false, -1.0f, false);
			D_21F670 = 3;
		} else if (loaded > 0) {
			u32 result;
			if (!DNAS_ExtractPatch((u8 *)patch, 0x10000, &result)) {
				GuiSupport_ShowDialog(0, msg_string_mtap(0x3774), func_004A2688, 2, 0, false, -1.0f, false);
			} else {
				*patch = 0;
				GuiSupport_ShowDialog(0, msg_string_mtap(0x38ac), func_004A2688, 2, 0, false, -1.0f, false);
			}
			D_21F670 = 3;
		} else {
			*patch = 0;
			D_21F670 = 4;
		}
		break;
	}
	case 3:
		D_21F674 = 0;
		break;
	case 4:
		if (D_21F674 > 20) {
			g_newlevelnum = 0;
			g_newlevel = 1;
		}
		break;
	case 5:
		break;
	}
}

extern "C" GAME_SECTION(func_004A2680) void func_004A2680(GuiState &state)
{
}

extern "C" GAME_SECTION(func_004A2688) void func_004A2688(void *pArg)
{
	D_21F674 = 0;
	D_21F670 = 4;
}

extern "C" GAME_SECTION(FUN_004a2698) void FUN_004a2698(int language)
{
	SetLanguage((u16)language);
	languageButtons[0].zText = msg_string(0x150);
	languageButtons[1].zText = msg_string(0x151);
	languageButtons[2].zText = msg_string(0x152);
	GuiSupport_SetMenuButtons(0, 3, languageButtons);
}
