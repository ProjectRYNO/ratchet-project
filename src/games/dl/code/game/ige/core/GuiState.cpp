// GAME_EXTRA_FLAGS: -G0
#include "common.h"
#include "game_section.h"
#include "core.h"

GAME_SECTION(GuiState) GuiState *GuiState_GuiState(GuiState *state, GUI_CALLBACK *init, GUI_CALLBACK *deinit,
	GUI_CALLBACK *update, GUI_CALLBACK *pre_render, GUI_CALLBACK *post_render)
{
	state->m_finit = init;
	state->m_fdeinit = deinit;
	state->m_fupdate = update;
	state->m_fpre_render = pre_render;
	state->m_fpost_render = post_render;
	ResetState(state);
	return state;
}

GAME_SECTION(ResetState) void ResetState(GuiState *state)
{
	state->mCurrentState = kIDLE;
}

GAME_SECTION(GetEngineState) eEngineState GetEngineState(GuiState *state)
{
	return state->mCurrentState;
}

GAME_SECTION(SetEngineState) void SetEngineState(GuiState *state, eEngineState x)
{
	state->mCurrentState = x;
}

GAME_SECTION(ExitState) void ExitState(GuiState *state)
{
	SetEngineState(state, kIDLE);
}

GAME_SECTION(Init___dupe37) void GuiState_Init(GuiState *state)
{
	GUI_CALLBACK *fp = state->m_finit;

	if (fp != 0) {
		fp(*state);
	}
}

GAME_SECTION(DeInit___dupe2) void GuiState_DeInit(GuiState *state)
{
	GUI_CALLBACK *fp = state->m_fdeinit;

	if (fp != 0) {
		fp(*state);
	}
}

GAME_SECTION(Update___dupe101) void GuiState_Update(GuiState *state)
{
	GUI_CALLBACK *handler = state->m_fupdate;

	if (handler != 0) {
		handler(*state);
	}
}

GAME_SECTION(PreRender___dupe2) void GuiState_PreRender(GuiState *state)
{
	GUI_CALLBACK *fp = state->m_fpre_render;

	if (fp != 0) {
		fp(*state);
	}
}

GAME_SECTION(PostRender) void GuiState_PostRender(GuiState *state)
{
	GUI_CALLBACK *fp = state->m_fpost_render;

	if (fp) {
		fp(*state);
	}
}
