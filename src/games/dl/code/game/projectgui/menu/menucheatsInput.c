// The C frontend keeps the separate callback address calculation in both directions.
#include "common.h"
#include "game_section.h"
#include "menucheats.h"

extern cheatPlayer_t cheatPlayers[] __asm__("D_0031A960");
extern Cheat_s cheats[] __asm__("D_3D95C8");
int GetCurrentCanvas(void);
int GuiMain_GetMenuCommand(int);
void GuiMain_PlaySound(int);
void GuiMenu_PopScreen(int);
void MenuCheats_ChangeCheat(bool);
void MenuCheats_SystemCancel(void);

GAME_SECTION(MenuCheats_HandleInput) void MenuCheats_HandleInput(void)
{
	int previous = 0;
	int player = GetCurrentCanvas();
	cheatPlayer_t *data = &cheatPlayers[player];
	switch (GuiMain_GetMenuCommand(6)) {
	case 7: {
		Cheat_s *entry = &cheats[data->list.focus];
		if (entry->locked)
			goto locked;
		cheats[data->list.focus].update(entry, true);
		GuiMain_PlaySound(16);
		break;
	}
	case 1:
	case 8: {
		Cheat_s *entry = &cheats[data->list.focus];
		if (entry->locked)
			goto locked;
		cheats[data->list.focus].update(entry, false);
		GuiMain_PlaySound(16);
		break;
	}
	locked:
		GuiMain_PlaySound(4);
		break;
	case 2:
		GuiMenu_PopScreen(player);
		break;
	case 5:
		previous = true;
		// Fall through.
	case 6:
		MenuCheats_ChangeCheat(previous);
		break;
	case 13:
		MenuCheats_SystemCancel();
		break;
	}
}
