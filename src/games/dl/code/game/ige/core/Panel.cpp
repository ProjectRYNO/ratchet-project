#include "common.h"
#include "game_section.h"
#include "core.h"
#include "../facadeapi/facadeApi.h"
#include "../deserializers/deserializers.h"

GAME_SECTION(SetID) void Panel_SetID(Panel *panel)
{
	if (panel->m_iIndex == 0) {
		panel->m_iIndex = Panel_AllocID();
	}
}

GAME_SECTION(Create___dupe3) void Panel_Create(Panel *panel, int screen_index, int context)
{
	int previous_context;
	int idx;
	Engine *engine;
	EngineData *data;
	Canvas *canvas;

	if (panel->m_iIndex == 0) {
		panel->m_iIndex = Panel_AllocID();
	}
	if (context < 0) {
		context = GetCurrentCanvas();
	}
	previous_context = GetCurrentCanvas();
	SetCurrentCanvas(context);
	engine = Engine_GetInstance();
	idx = GetCurrentCanvas();
	data = engine->mp_data;
	if (data != 0 && (unsigned int)idx < 8) {
		canvas = data->mp_Canvases[idx];
	} else {
		canvas = 0;
	}
	CreateScreen(GetIgeData(canvas), 0, screen_index, 0, 0, panel->m_iIndex);
	SetCurrentCanvas(previous_context);
}

GAME_SECTION(SetFrame) void Panel_SetFrame(Panel *panel, float fFrame, int iCanvas)
{
	int iTmp;
	Engine *engine;
	int idx;
	EngineData *data;
	Canvas *canvas;

	if (panel->m_iIndex != 0) {
		if (iCanvas < 0) {
			iCanvas = GetCurrentCanvas();
		}
		iTmp = GetCurrentCanvas();
		SetCurrentCanvas(iCanvas);
		engine = Engine_GetInstance();
		idx = GetCurrentCanvas();
		data = engine->mp_data;
		if (data != 0 && (unsigned int)idx < 8) {
			canvas = data->mp_Canvases[idx];
		} else {
			canvas = 0;
		}
		SetWidgetAnimationFrame(GetIgeData(canvas), panel->m_iIndex, fFrame);
		SetCurrentCanvas(iTmp);
	}
}

HANDLE_ID Panel_next_id_base __asm__("D_220ABC") GAME_GP_DATA = 0;

GAME_SECTION(AllocID) HANDLE_ID Panel_AllocID(void)
{
	HANDLE_ID nextId = Panel_next_id_base + 0x100;

	Panel_next_id_base = nextId;
	return nextId;
}
