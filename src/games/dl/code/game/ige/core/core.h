#ifndef IGE_CORE_H
#define IGE_CORE_H

#include "../ige.h"
#include "../memory/memory.h"

struct PAD;
struct GuiState;
typedef void GUI_CALLBACK(GuiState &rThis);

typedef enum {
	kIDLE = 0,
	kREADY = 1,
	kPAUSED = 2
} eEngineState;

struct GuiState { // 0x18
	/* 0x00 */ eEngineState mCurrentState;
	/* 0x04 */ GUI_CALLBACK *m_finit;
	/* 0x08 */ GUI_CALLBACK *m_fdeinit;
	/* 0x0c */ GUI_CALLBACK *m_fupdate;
	/* 0x10 */ GUI_CALLBACK *m_fpre_render;
	/* 0x14 */ GUI_CALLBACK *m_fpost_render;
};

typedef enum {
	HEAP_CHANNEL = 0,
	HEAP_WIDGET = 1,
	HEAP_EVENT_LIST = 2,
	HEAP_TIMELINE = 3,
	HEAP_FRAME_CONTAINER = 4,
	HEAP_TYPES_MAX = 5
} eHeapType;

struct DataSourceVtable { // vtable[0..5]
	/* 0x00 */ int offset;
	/* 0x04 */ void *type_info;
	/* 0x08 */ bool (*RequestData)(DataSource *source, int which_data);
	/* 0x0c */ bool (*AbortLastRequest)(DataSource *source);
	/* 0x10 */ bool (*Update)(DataSource *source);
	/* 0x14 */ int (*GetType)(DataSource *source);
};

struct DataSource { // 0x8
	/* 0x0 */ int m_state;
	/* 0x4 */ DataSourceVtable *__vtable;
};

struct Panel { // 0x4
	/* 0x0 */ HANDLE_ID m_iIndex;
};

extern iObjectVtable __vt_7iObject;

void __builtin_delete(void *p, ...) __asm__("__builtin_delete");

static inline Engine *Engine_GetInstance(void)
{
	if (Engine_m_instance.mp_data != 0) {
		return &Engine_m_instance;
	}
	return Engine_InitInstance();
}

static inline Canvas *Engine_GetCurrentCanvas(Engine *engine)
{
	EngineData *data = engine->mp_data;

	if (data) {
		return data->mp_Canvases[data->m_current_canvas];
	}
	return 0;
}

// mixins/Lockable.cpp
bool IsLocked(Lockable *lockable) __asm__("IsLocked");

// core/iObject.cpp
iObject *iObject_iObject(iObject *object) __asm__("iObject");
bool IsATypeOf_iObject(iObject *object, unsigned int typeID) __asm__("IsATypeOf___dupe2");
bool CopyFrom_iObject(iObject *object, iObject *p) __asm__("CopyFrom___dupe2");

// core/GarbageCollector.cpp
int GarbageCollect(GarbageCollector *collector, int howManySteps) __asm__("GarbageCollect");

// core/Channels.cpp
void Channel2f_Interpolate(float t, Channel2f *result, Channel2f *key0, Channel2f *key1) __asm__("Interpolate");
void Channel1f_Interpolate(float t, Channel1f *result, Channel1f *key0, Channel1f *key1) __asm__("Interpolate___dupe2");
void ChannelARGB_Interpolate(float t, ChannelARGB *result, ChannelARGB *key0, ChannelARGB *key1) __asm__("Interpolate___dupe3");
tARGB FastTweenColor(tARGB a, tARGB b) __asm__("FastTweenColor");

// core/GuiState.cpp
GuiState *GuiState_GuiState(GuiState *state, GUI_CALLBACK *init, GUI_CALLBACK *deinit, GUI_CALLBACK *update,
	GUI_CALLBACK *pre_render, GUI_CALLBACK *post_render) __asm__("GuiState");
eEngineState GetEngineState(GuiState *state) __asm__("GetEngineState");
void SetEngineState(GuiState *state, eEngineState x) __asm__("SetEngineState");
void ExitState(GuiState *state) __asm__("ExitState");
void GuiState_Init(GuiState *state) __asm__("Init___dupe37");
void GuiState_DeInit(GuiState *state) __asm__("DeInit___dupe2");
void GuiState_Update(GuiState *state) __asm__("Update___dupe101");
void GuiState_PreRender(GuiState *state) __asm__("PreRender___dupe2");
void GuiState_PostRender(GuiState *state) __asm__("PostRender");

// core/Engine.cpp
ConstantBlockSizeMemoryManager *GetEngineHeap(int which) __asm__("GetEngineHeap");
bool RegisterDataSource(Engine *engine, unsigned int which_data_source, DataSource *pDataSource) __asm__("RegisterDataSource");
int GetCurrentFps(Engine *engine) __asm__("GetCurrentFps");
bool SetFps(Engine *engine, int fps) __asm__("SetFps");
void Engine_Update(Engine *engine) __asm__("Update___dupe100");
EventQue *GetCurrentEventQueue(Engine *engine) __asm__("GetCurrentEventQueue");
void UpdateCurrentCanvas(Engine *engine) __asm__("UpdateCurrentCanvas");
void RenderPreDraws(Engine *engine) __asm__("RenderPreDraws");
void RenderPostDraws(Engine *engine) __asm__("RenderPostDraws");
void RenderCurrentCanvas(Engine *engine) __asm__("RenderCurrentCanvas");
iHeap *GetHeap(Engine *engine, eHeapType type) __asm__("GetHeap");
bool RegisterCanvas(Engine *engine, unsigned int whichCanvas, Canvas *aCanvas) __asm__("RegisterCanvas");
bool InitHeap(Engine *engine, eHeapType whichHeap, int heapsize, void *pHeapRam, int blocksize) __asm__("InitHeap");
bool Engine_SetCurrentCanvas(Engine *engine, unsigned int CanvasNumber) __asm__("SetCurrentCanvas");
void Canvas_Update(Canvas *canvas) __asm__("Update___dupe99");
void Canvas_Render(Canvas *canvas) __asm__("Render");
int Canvas_StartThread(Canvas *canvas, GuiState *state) __asm__("StartThread___dupe2");

// core/Panel.cpp
HANDLE_ID Panel_AllocID(void) __asm__("AllocID");
void Panel_Create(Panel *panel, int screen_index, int context) __asm__("Create___dupe3");
void Panel_SetID(Panel *panel) __asm__("SetID");
void Panel_SetFrame(Panel *panel, float fFrame, int iCanvas) __asm__("SetFrame");

#endif
