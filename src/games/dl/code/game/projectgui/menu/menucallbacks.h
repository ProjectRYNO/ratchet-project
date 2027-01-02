#ifndef PROJECTGUI_MENU_CALLBACKS_H
#define PROJECTGUI_MENU_CALLBACKS_H

#include "ige/core/core.h"
#include "ige/facadeapi/facadeApi.h"
#include "projectgui/screenstate.h"

extern "C" {
	void GuiMain_SetMainMenuSoundFlag();
	void GuiMenu_CloseMenu(int player, int sound);
	void GuiMenu_PopScreen(int player);
	void GuiMain_PlaySound(int sound);
	void ResetState(GuiState &);
	void StartThread___dupe3(GuiState &);
}

#endif
