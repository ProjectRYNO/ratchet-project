#include "common.h"
#include "types.h"
#include "game_section.h"

#include "bootlanguages.h"

extern "C" {
	extern bootLanguageButton_t languageButtons[3] __asm__("D_3D9110");
	extern u8 settings[] __asm__("bootSettings");
	char *msg_string(int id);
	void GuiSupport_SetMenuCursor(int player, int cursor);
	void GuiSupport_SetMenuTarget(int player, float x, float y, float width, float height);
	void GuiSupport_SetMenuHeader(int player, bool show);
	void GuiSupport_SetMenuButtons(int player, int count, bootLanguageButton_t *buttons);
	void GuiSupport_ShowMenu(int player, bootLanguageCommand_t close);
	void GuiSupport_CloseMenu(int player);
	void GuiMenu_StartNextScreen(int player);
	void GuiMenu_PopScreen(int player);
	void GuiMain_PlaySound(int sound);
	void setBootLanguage(int language) __asm__("FUN_004a2698");
	void BootLanguages_Exit(void *pArg);
}

extern "C" GAME_SECTION(BootLanguages_Start) void BootLanguages_Start(int player)
{
	languageButtons[0].zText = msg_string(0x150);
	languageButtons[1].zText = msg_string(0x151);
	languageButtons[2].zText = msg_string(0x152);

	switch (settings[0xbd]) {
	case 4:
		GuiSupport_SetMenuCursor(player, 2);
		break;
	case 2:
		GuiSupport_SetMenuCursor(player, 1);
		break;
	default:
		GuiSupport_SetMenuCursor(player, 0);
		break;
	}

	GuiSupport_SetMenuTarget(player, 0.685f, 0.28f, 0.37109375f, 0.048076924f);
	GuiSupport_SetMenuHeader(player, false);
	GuiSupport_SetMenuButtons(player, 3, languageButtons);
	GuiSupport_ShowMenu(player, BootLanguages_Exit);
	GuiMain_PlaySound(11);
}

extern "C" GAME_SECTION(BootLanguages_Stop) void BootLanguages_Stop(int player)
{
	GuiSupport_CloseMenu(player);
	GuiMenu_StartNextScreen(player);
	GuiMain_PlaySound(12);
}

extern "C" GAME_SECTION(BootLanguages_CMDEnglishCB) void BootLanguages_CMDEnglishCB(void *pArg)
{
	GuiMain_PlaySound(16);
	setBootLanguage(0);
}

extern "C" GAME_SECTION(BootLanguages_CMDFrenchCB) void BootLanguages_CMDFrenchCB(void *pArg)
{
	GuiMain_PlaySound(16);
	setBootLanguage(2);
}

// D21: Stranded delay slots between the French and Spanish callbacks.
JUNK_ASM(func_004A2898,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(BootLanguages_CMDSpanishCB) void BootLanguages_CMDSpanishCB(void *pArg)
{
	GuiMain_PlaySound(16);
	setBootLanguage(4);
}

extern "C" GAME_SECTION(BootLanguages_Exit) void BootLanguages_Exit(void *pArg)
{
	GuiMenu_PopScreen(0);
}
