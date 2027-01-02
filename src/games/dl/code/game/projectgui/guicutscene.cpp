#include "common.h"
#include "game_section.h"
#include "ige/facadeapi/facadeApi.h"

extern "C" void HudFlyby_Show(void);
extern "C" void HudFlyby_Hide(void);

extern "C" GAME_SECTION(GuiCutScene_Start) void GuiCutScene_Start(void)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(0);
	SetCurrentCanvas(iTmp);
	HudFlyby_Show();
}

extern "C" GAME_SECTION(GuiCutScene_Stop) void GuiCutScene_Stop(void)
{
	HudFlyby_Hide();
}
