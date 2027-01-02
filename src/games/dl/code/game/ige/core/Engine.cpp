#include "common.h"
#include "game_section.h"
#include "core.h"
#include "../../pad.h"
#include "../driver/ps2driver/ps2driver.h"
#include "../Events/events.h"

int GetEngineHeap_tmp_1 GAME_GP_DATA = 0;
extern ConstantBlockSizeMemoryManager Engine_engineHeaps[5];
extern EngineData engine_data;
extern PAD *pPad0;

GAME_SECTION(GetEngineHeap) ConstantBlockSizeMemoryManager *GetEngineHeap(int which)
{
	ConstantBlockSizeMemoryManager *heap;
	int i;

	if (GetEngineHeap_tmp_1 == 0) {
		heap = &Engine_engineHeaps[0];
		i = 4;
		do {
			i -= 1;
			ConstantBlockSizeMemoryManager_ConstantBlockSizeMemoryManager(heap);
			heap++;
		} while (i != -1);
		GetEngineHeap_tmp_1 = 1;
	}

	return &Engine_engineHeaps[which];
}

GAME_SECTION(GetCurrentFps) int GetCurrentFps(Engine *engine)
{
	return (unsigned char)engine->mp_data->m_fps;
}

GAME_SECTION(SetFps) bool SetFps(Engine *engine, int fps)
{
	bool result;

	result = 0;
	if ((unsigned int)fps < 0x3D) {
		result = 1;
		engine->mp_data->m_fps = fps;
	}
	return result;
}

GAME_SECTION(RegisterDataSource) bool RegisterDataSource(Engine *engine, unsigned int which_data_source, DataSource *pDataSource)
{
	DataSource **slots;
	DataSource **slot;

	if (which_data_source < 12) {
		slots = engine->mp_data->mp_data_source;
		slot = &slots[which_data_source];
		if (*slot == 0 || (*(int *)*slot ^ 4) != 0) {
			*slot = pDataSource;
			return 1;
		}
	}
	return 0;
}

GAME_SECTION(Update___dupe100) void Engine_Update(Engine *engine)
{
	int i;
	DataSource *source;

	for (i = 0; i < 12; i++) {
		source = engine->mp_data->mp_data_source[i];
		if (source != 0) {
			source->__vtable->Update(source);
		}
	}
}

GAME_SECTION(GetCurrentEventQueue) EventQue *GetCurrentEventQueue(Engine *engine)
{
	EngineData *data = engine->mp_data;
	return GetEventQue(data->mp_Canvases[data->m_current_canvas]);
}

GAME_SECTION(UpdateCurrentCanvas) void UpdateCurrentCanvas(Engine *engine)
{
	EngineData *data = engine->mp_data;
	Canvas *pCanvas = data->mp_Canvases[data->m_current_canvas];

	if (pCanvas) {
		int value = pPad0->hudBitsOn;
		if (value) {
			Event anEvent;
			Event_SetEventData(&anEvent, 0, 1, 0x10000, value);
			Enqueue(GetEventQue(pCanvas), &anEvent);
		}
		Canvas_Update(pCanvas);
	}
}

GAME_SECTION(RenderPreDraws) void RenderPreDraws(Engine *engine)
{
	int i;

	for (i = 0; i < engine->mp_data->m_predraw_counter; i++) {
		if (engine->mp_data->mp_predraws[i]) {
			engine->mp_data->mp_predraws[i]();
			engine->mp_data->mp_predraws[i] = 0;
		}
	}
	engine->mp_data->m_predraw_counter = 0;
}

GAME_SECTION(RenderPostDraws) void RenderPostDraws(Engine *engine)
{
	int i;

	for (i = 0; i < engine->mp_data->m_postdraw_counter; i++) {
		if (engine->mp_data->mp_postdraws[i]) {
			engine->mp_data->mp_postdraws[i]();
			engine->mp_data->mp_postdraws[i] = 0;
		}
	}
	engine->mp_data->m_postdraw_counter = 0;
}

GAME_SECTION(RenderCurrentCanvas) void RenderCurrentCanvas(Engine *engine)
{
	Canvas *canvas;

	GetEngineReadyToRender();
	canvas = engine->mp_data->mp_Canvases[engine->mp_data->m_current_canvas];
	if (canvas) {
		Canvas_Render(canvas);
	}
	PostEngineRender();
}

GAME_SECTION(InitInstance) Engine *Engine_InitInstance(void)
{
	Engine *engine = &Engine_m_instance;

	engine->mp_data = &engine_data;
	FastMemSet(engine_data.mp_heaps, 0, sizeof(engine_data.mp_heaps));
	FastMemSet(engine->mp_data->mp_Canvases, 0, sizeof(engine_data.mp_Canvases));
	FastMemSet(engine->mp_data->mp_data_source, 0, sizeof(engine_data.mp_data_source));
	FastMemSet(engine->mp_data->mp_postdraws, 0, sizeof(engine_data.mp_postdraws));
	FastMemSet(engine->mp_data->mp_predraws, 0, sizeof(engine_data.mp_predraws));
	engine->mp_data->m_postdraw_counter = 0;
	engine->mp_data->m_predraw_counter = 0;
	engine->mp_data->m_current_canvas = 0;
	engine->mp_data->m_fps = 0x3C;
	return engine;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00501198,
	"\tdaddu $2, $0, $0\n"
	"\tnop\n"
	"\tdaddu $2, $0, $0\n"
	"\tnop\n");

GAME_SECTION(GetHeap) iHeap *GetHeap(Engine *engine, eHeapType type)
{
	return engine->mp_data->mp_heaps[type];
}

GAME_SECTION(RegisterCanvas) bool RegisterCanvas(Engine *engine, unsigned int whichCanvas, Canvas *aCanvas)
{
	Canvas **slot;

	if (whichCanvas < 8U) {
		slot = engine->mp_data->mp_Canvases + whichCanvas;
		if (*slot == 0) {
			*slot = aCanvas;
			return 1;
		}
	}
	return 0;
}

GAME_SECTION(InitHeap) bool InitHeap(Engine *engine, eHeapType whichHeap, int heapsize, void *pHeapRam, int blocksize)
{
	if ((pHeapRam != 0) && (blocksize < 0x258)) {
		if (heapsize <= 0x31FFF) {
			if (engine->mp_data->mp_heaps[whichHeap] == 0) {
				engine->mp_data->mp_heaps[whichHeap] = GetEngineHeap(whichHeap);
				ConstantBlockSizeMemoryManager_Construct(GetEngineHeap(whichHeap), blocksize, pHeapRam, heapsize);
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(SetCurrentCanvas) bool Engine_SetCurrentCanvas(Engine *engine, unsigned int CanvasNumber)
{
	EngineData *data;

	if (IsLocked(engine) != 0) {
		return 0;
	}
	data = engine->mp_data;
	if (data != 0 && CanvasNumber < 8 && data->mp_Canvases[CanvasNumber] != 0) {
		data->m_current_canvas = CanvasNumber;
		return 1;
	}
	return 0;
}
