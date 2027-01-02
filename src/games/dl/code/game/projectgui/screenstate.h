#ifndef PROJECTGUI_SCREENSTATE_H
#define PROJECTGUI_SCREENSTATE_H

struct GuiState;
typedef void (*screenCallback_t)(GuiState &);
void initScreenState(GuiState *, screenCallback_t, screenCallback_t, screenCallback_t,
	screenCallback_t, screenCallback_t) __asm__("GuiState");

#endif
