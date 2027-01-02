// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
#include "common.h"
#include "game_section.h"
#include "core.h"
#include "game_vu0.h"
#include "../ige.h"
#include "../Events/events.h"
#include "../behaviors/behaviors.h"
#include "../frames/frames.h"
#include "../driver/ps2driver/ps2driver.h"
#include "../deserializers/deserializers.h"
#include "../../draw.h"

extern CanvasData Canvas_myCanvasData[5];
extern GarbageCollector Canvas_g1;
extern GarbageCollector Canvas_g2;
extern GarbageCollector Canvas_g3;
extern GarbageCollector Canvas_g4;
extern GarbageCollector Canvas_g5;
extern GarbageCollector *Canvas_GarbagePtrs[5];

extern int *gNumLocalHeroes;
FrustumDef *GetFrustumDef(int index) __asm__("GetFrustumDef");
int GetScreenFrustumIndex(int index) __asm__("GetScreenFrustumIndex");
iObject *HashTable_iObject_FindExisting() __asm__("Find___dupe2");

static inline iObject *Canvas_LoadElementSentinel(void)
{
	iObject *marker;

	__asm__("lui %0,%%hi(HashTable_iObject_1024_vacated_sentinel)\n\taddiu %0,%0,%%lo(HashTable_iObject_1024_vacated_sentinel)" : "=r"(marker));
	return marker;
}

int GetCanvasData_tmp_1 GAME_GP_DATA = 0;
int GetGarbageCollector_tmp_2 GAME_GP_DATA = 0;
int GetGarbageCollector_tmp_3 GAME_GP_DATA = 0;
int GetGarbageCollector_tmp_4 GAME_GP_DATA = 0;
int GetGarbageCollector_tmp_5 GAME_GP_DATA = 0;
int GetGarbageCollector_tmp_6 GAME_GP_DATA = 0;
unsigned char HashTable_iObject_1024_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_TimeLine_48_vacated_sentinel GAME_GP_DATA = 0;

static inline iFrame *Canvas_SafeDownCastFrame(iObject *object)
{
	if (object != 0 && object->__vtable->IsATypeOf(object, iFrame_id) != 0) {
		return (iFrame *)object;
	}
	return 0;
}

static inline void Canvas_ReleaseFrame(IgeSmartPtr<iFrame> *ptr)
{
	if (ptr->m_p) {
		DecreaseAsReferenced((iObject *)ptr->m_p);
	}
	ptr->m_p = 0;
}

static inline void Canvas_AssignFrame(IgeSmartPtr<iFrame> *ptr, iFrame *p)
{
	if (ptr->m_p != 0) {
		DecreaseAsReferenced((iObject *)ptr->m_p);
	}
	ptr->m_p = p;
	CountAsReferenced((iObject *)p);
}

GAME_SECTION(SetIgeData) void SetIgeData(Canvas *canvas, void *p)
{
	canvas->mp_data->mp_ige_data = p;
}

GAME_SECTION(GetIgeData) void *GetIgeData(Canvas *canvas)
{
	return canvas->mp_data->mp_ige_data;
}

GAME_SECTION(SetIgeDataLayer) void SetIgeDataLayer(Canvas *canvas, unsigned int data_layer)
{
	canvas->mp_data->m_data_layer = data_layer;
}

GAME_SECTION(GetIgeDataLayer) unsigned int GetIgeDataLayer(Canvas *canvas)
{
	return canvas->mp_data->m_data_layer;
}

GAME_SECTION(IsObjectIdInUse) bool IsObjectIdInUse(Canvas *canvas, HANDLE_ID handleId)
{
	return GetObject(canvas, handleId) != 0;
}

GAME_SECTION(Canvas) Canvas *Canvas_Canvas(Canvas *canvas)
{
	canvas->mp_data = 0;
	return canvas;
}

GAME_SECTION(GetCanvasData) CanvasData *GetCanvasData(int which)
{
	if (GetCanvasData_tmp_1 == 0) {
		CanvasData *data = &Canvas_myCanvasData[0];
		int i;

		for (i = 4; i != -1; i--) {
			data->m_rect.m_left = 0;
			data->m_rect.m_top = 0;
			data->m_rect.m_right = 1.0f;
			data->m_rect.m_bottom = 1.0f;
			data->m_rect.m_translate_x = 0;
			data->m_rect.m_translate_y = 0;
			{
				IgeSmartPtr<iFrame> *frame = &data->msp_m_top_layer_frames[0];
				int j = 34;

				do {
					frame->m_p = 0;
					frame++;
					j--;
				} while (j != -1);
			}
			HashTable_iObject_HashTable(&data->mHashIndex);
			HashTable_TimeLine_HashTable(&data->mHashTimelineIndex);
			EventQue_EventQue(&data->mEventQue);
			data++;
		}
		GetCanvasData_tmp_1 = 1;
	}
	return &Canvas_myCanvasData[which];
}

GAME_SECTION(InitCanvas) bool InitCanvas(Canvas *canvas, unsigned int canvasId)
{
	int i;

	if (canvasId < 5) {
		canvas->mp_data = GetCanvasData(canvasId);
		for (i = 0; i < 16; i++) {
			canvas->mp_data->m_timeline_ids[i] = 0;
		}
		for (i = 0; i < 16; i++) {
			(canvas->mp_data->msp_m_top_layer_frames + i)->m_p = 0;
		}
		for (i = 0; i < 16; i++) {
			canvas->mp_data->pGuiStateCell[i] = 0;
			canvas->mp_data->pGuiStateSwapToCell[i] = 0;
			canvas->mp_data->mReturnState[i] = 0;
			canvas->mp_data->mReturned[i] = 0;
			canvas->mp_data->mRequestedKillThread[i] = 0;
		}
		canvas->mp_data->mCurrentThread = 0;
		canvas->mp_data->m_canvas_id = 0;
		canvas->mp_data->m_current_channel_id_counter = 0;
		canvas->mp_data->m_canvas_id = canvasId;
		canvas->mp_data->m_norender_counter = 0;
		SetIgeDataLayer(canvas, 0);
		SetIgeData(canvas, 0);
		Canvas_Reset(canvas);
		return 1;
	}
	return 0;
}

GAME_SECTION(GetCanvasId) unsigned int GetCanvasId(Canvas *canvas)
{
	return canvas->mp_data->m_canvas_id;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004FFB80,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(ResetTimeLineMemory) void ResetTimeLineMemory(Canvas *canvas)
{
	int i;

	for (i = 0; i < 16; i++) {
		canvas->mp_data->m_timeline_ids[i] = 0;
	}
}

GAME_SECTION(ResetStatesAndTheirMemory) void ResetStatesAndTheirMemory(Canvas *canvas)
{
	int i = 0;

	do {
		GuiState *state = canvas->mp_data->pGuiStateCell[i];
		if (state) {
			ResetState(state);
		}
		canvas->mp_data->pGuiStateCell[i] = 0;
		canvas->mp_data->pGuiStateSwapToCell[i] = 0;
		canvas->mp_data->mReturnState[i] = 0;
		canvas->mp_data->mRequestedKillThread[i] = 0;
		canvas->mp_data->mReturned[i] = 0;
		i++;
	} while (i < 16);
}

GAME_SECTION(GetCurrentThread) int GetCurrentThread(Canvas *canvas)
{
	return canvas->mp_data->mCurrentThread;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004FFC78,
	"\tlw $2, 0xe4($3)\n"
	"\tnop\n");

GAME_SECTION(SetLayer) bool SetLayer(Canvas *canvas, int whichLayer, HANDLE_ID frameId)
{
	iFrame *pFrame;

	if ((unsigned int)whichLayer < 35) {
		if ((canvas->mp_data->msp_m_top_layer_frames + whichLayer)->m_p != 0) {
			return 0;
		}
		pFrame = Canvas_SafeDownCastFrame(GetObject(canvas, frameId));
		if (pFrame == 0) {
			return 0;
		}
		Canvas_AssignFrame(canvas->mp_data->msp_m_top_layer_frames + whichLayer, pFrame);
		return 1;
	}
	return 0;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004FFD58,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(ClearLayer) bool ClearLayer(Canvas *canvas, int whichLayer)
{
	int i;

	if ((unsigned int)whichLayer < 35) {
		Canvas_ReleaseFrame(canvas->mp_data->msp_m_top_layer_frames + whichLayer);
		for (i = 15; i >= 0; i--) {
	GarbageCollector_ForceFullGarbageCollect(GetGarbageCollector(GetCanvasId(canvas)));
		}
		return 1;
	}
	return 0;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004FFDF0,
	"\tdaddu $2, $0, $0\n"
	"\tnop\n");

GAME_SECTION(ResetFrameLayerMemory) void ResetFrameLayerMemory(Canvas *canvas)
{
	int i;

	for (i = 0; i < 35; i++) {
		(canvas->mp_data->msp_m_top_layer_frames + i)->m_p = 0;
	}
}

GAME_SECTION(ResetCanvasRect) void ResetCanvasRect(Canvas *canvas)
{
	BoundingRectangle rect;

	rect.m_left = 0.0f;
	rect.m_top = 0.0f;
	rect.m_right = 1.0f;
	rect.m_bottom = 1.0f;
	rect.m_translate_x = 0.0f;
	rect.m_translate_y = 0.0f;
	canvas->mp_data->m_rect = rect;
}

GAME_SECTION(Reset___dupe4) void Canvas_Reset(Canvas *canvas)
{
	HashTable_iObject_Init(&canvas->mp_data->mHashIndex);
	ResetStatesAndTheirMemory(canvas);
	ResetFrameLayerMemory(canvas);
	ResetTimeLineMemory(canvas);
	ResetCanvasRect(canvas);
	canvas->mp_data->mCurrentThread = -1;
}

static inline unsigned int Canvas_EventHas(Event *event, unsigned int kind)
{
	return (event->mEventType & kind) & 0xFFFF0000;
}

static inline s64 Canvas_EventListens(iFrame *frame)
{
	u64 flags = frame->mControlFlags;

	return (flags >> 1) & 1;
}

static inline iFrame **Canvas_TopLayerSlot(Canvas *canvas, unsigned int index)
{
	int *q = (int *)((unsigned char *)(index * 4) + (int)canvas->mp_data);

	q += 0x16;
	return (iFrame **)q;
}

static inline void Canvas_SendEvent(iFrame *frame, Event *event)
{
	((iFrameVtable *)frame->__vtable)->ManageEvent(frame, *event);
}

static inline void Canvas_RefreshFrame(iFrame *frame, CanvasData *data)
{
	unsigned int on = frame->mControlFlags & 1;
	unsigned int frozen = frame->mControlFlags & 0x10000;

	if (on && !frozen) {
		((iFrameVtable *)frame->__vtable)->Update(frame, data->m_rect);
	}
}

GAME_SECTION(Update___dupe99) void Canvas_Update(Canvas *canvas)
{
	int i;
	int k;

	for (i = 0; i < 16; i++) {
		canvas->mp_data->mCurrentThread = i;
		if (canvas->mp_data->pGuiStateCell[i] != 0 && GetEngineState(canvas->mp_data->pGuiStateCell[i]) == 0) {
			GuiState_DeInit(canvas->mp_data->pGuiStateCell[i]);
			canvas->mp_data->pGuiStateCell[i] = 0;
		}
		if (canvas->mp_data->pGuiStateSwapToCell[i] != 0 || canvas->mp_data->mRequestedKillThread[i] != 0) {
			if (canvas->mp_data->pGuiStateCell[i] == 0) {
				if (canvas->mp_data->mRequestedKillThread[i] != 0) {
					canvas->mp_data->pGuiStateSwapToCell[i] = 0;
					canvas->mp_data->mRequestedKillThread[i] = 0;
				} else {
					canvas->mp_data->pGuiStateCell[i] = canvas->mp_data->pGuiStateSwapToCell[i];
					GuiState_Init(canvas->mp_data->pGuiStateCell[i]);
					SetEngineState(canvas->mp_data->pGuiStateCell[i], kREADY);
					canvas->mp_data->pGuiStateSwapToCell[i] = 0;
				}
			}
		}
		if (canvas->mp_data->pGuiStateCell[i] != 0 && GetEngineState(canvas->mp_data->pGuiStateCell[i]) == 1) {
			GuiState_Update(canvas->mp_data->pGuiStateCell[i]);
		}
	}
	canvas->mp_data->mCurrentThread = -1;
	for (i = 0; i < 16; i++) {
		HANDLE_ID id = canvas->mp_data->m_timeline_ids[i];

		if (id != 0) {
			TimeLine *timer = GetTimeline(Engine_GetCurrentCanvas(Engine_GetInstance()), id);

			if (timer != 0) {
				TimeLine_Update(timer, 1);
			}
		}
	}
	{
		EventQue *queue = &canvas->mp_data->mEventQue;

		queue->mUnamangedCounter = queue->mNumEvents;
		while (queue->mUnamangedCounter != 0) {
			Event event;

			Event_Event(&event);
			Dequeue_Event(queue, &event);
			if (Canvas_EventHas(&event, 0x20000)) {
				if ((event.mEventType & 0xFFFF) == 0x6F) {
					ClearLayer(canvas, GetIgeDataLayer(canvas));
					CreateScreen(GetIgeData(canvas), GetIgeDataLayer(canvas), event.mData, 1, 1, 0xFF000000);
				}
			} else if (Canvas_EventHas(&event, 0x10000)) {
				int j;

				for (j = 0; j < 0x23; j++) {
					if (*Canvas_TopLayerSlot(canvas, j) != 0 && Canvas_EventListens(*Canvas_TopLayerSlot(canvas, j))) {
						Canvas_SendEvent(*Canvas_TopLayerSlot(canvas, j), &event);
					}
				}
			} else {
				iObject *element = GetObject(canvas, event.mTargetWidget);

				if (element != 0) {
					iFrame *frame = SafeDownCast_iFrame(element);

					if (frame != 0) {
						Canvas_SendEvent(frame, &event);
					}
				}
			}
		}
	}
	for (k = 0; k < 0x23; k++) {
		if (*Canvas_TopLayerSlot(canvas, k) != 0) {
			Canvas_RefreshFrame(*Canvas_TopLayerSlot(canvas, k), canvas->mp_data);
		}
	}
}

static inline s128 Canvas_Vu0RotatedAxis(void)
{
	s128 v;

	VU0_OP("vmr32.xyzw %0, $vf0" : "=j"(v));
	return v;
}

static inline s128 Canvas_Vu0RotateLanes(s128 v)
{
	s128 rotated;

	VU0_OP("vmr32.xyzw %0, %1" : "=j"(rotated) : "j"(v));
	return rotated;
}

GAME_SECTION(Render) void Canvas_Render(Canvas *canvas)
{
	FrustumDef *view = GetFrustumDef(GetScreenFrustumIndex(canvas->mp_data->m_canvas_id));
	int i;
	int j;

	if (bootSettingsWide[0] != 0 && *gNumLocalHeroes == 2) {
		SetWidgetScaleAdjusts(view->size_x, 1.0f);
	}
	SetCanvasSizes(view->size_x, view->size_y);
	ResetScissoring();
	for (i = 0; i < 16; i++) {
		canvas->mp_data->mCurrentThread = i;
		if (canvas->mp_data->pGuiStateCell[i] != 0) {
			if (GetEngineState(canvas->mp_data->pGuiStateCell[i]) == 1) {
				GuiState_PreRender(canvas->mp_data->pGuiStateCell[i]);
			}
		}
	}
	if (canvas->mp_data->m_norender_counter <= 0) {
		s128 m[3];
		s128 c = Canvas_Vu0RotatedAxis();
		s128 b = Canvas_Vu0RotateLanes(c);
		s128 a = Canvas_Vu0RotateLanes(b);

		canvas->mp_data->mCurrentThread = -1;
		m[0] = a;
		m[2] = c;
		m[1] = b;
		for (j = 0; j < 0x23; j++) {
			int off = j << 2;
			int base = (int)canvas->mp_data;

			if (*(int *)(off + base + 0x58) != 0) {
				off += 0x58;
				iFrame_RenderFrame(*(iFrame **)(off + base), (BoundingRectangle *)base, (IGE_MTX3 *)m, 1.0f);
			}
		}
	} else {
		canvas->mp_data->m_norender_counter = canvas->mp_data->m_norender_counter - 1;
	}
	for (i = 0; i < 16; i++) {
		canvas->mp_data->mCurrentThread = i;
		if (canvas->mp_data->pGuiStateCell[i] != 0) {
			if (GetEngineState(canvas->mp_data->pGuiStateCell[i]) == 1) {
				GuiState_PostRender(canvas->mp_data->pGuiStateCell[i]);
			}
		}
	}
	canvas->mp_data->mCurrentThread = -1;
}

int Canvas_StartThread(Canvas *canvas, GuiState *state) __asm__("StartThread___dupe2");

GAME_SECTION(StartThread___dupe2) int Canvas_StartThread(Canvas *canvas, GuiState *state)
{
	int place = -1;
	int i;

	if (GetEngineState(state) == 0) {
		for (i = 0; i < 16; i++) {
			if (!canvas->mp_data->pGuiStateCell[i] && !canvas->mp_data->pGuiStateSwapToCell[i]) {
				canvas->mp_data->pGuiStateSwapToCell[i] = state;
				place = i;
				break;
			}
		}
	}
	return place;
}

GAME_SECTION(SwapTo) bool SwapTo(Canvas *canvas, GuiState *state)
{
	int thread = GetCurrentThread(canvas);

	if (thread < 0) {
		return 0;
	}
	if (canvas->mp_data->pGuiStateSwapToCell[thread] == 0 && canvas->mp_data->mRequestedKillThread[thread] == 0) {
		canvas->mp_data->pGuiStateSwapToCell[thread] = state;
		return 1;
	}
	return 0;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_005005A0,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(AddObject) bool AddObject(Canvas *canvas, iObject *object, HANDLE_ID handleId)
{
	return HashTable_iObject_Insert(&canvas->mp_data->mHashIndex, handleId, object);
}

GAME_SECTION(GetEventQue) EventQue *GetEventQue(Canvas *canvas)
{
	return &canvas->mp_data->mEventQue;
}

GAME_SECTION(GetObject) iObject *GetObject(Canvas *canvas, HANDLE_ID handleId)
{
	return HashTable_iObject_Find(&canvas->mp_data->mHashIndex, handleId);
}

GAME_SECTION(GetTimeline) TimeLine *GetTimeline(Canvas *canvas, HANDLE_ID timeline_id)
{
	return HashTable_TimeLine_Find(&canvas->mp_data->mHashTimelineIndex, timeline_id);
}

static inline unsigned char Canvas_ElementSlotIsFree(HashTable<iObject, 1024> *table, int index)
{
	iObject *value = table->m_data[index].m_value;
	int is_tombstone = value == Canvas_LoadElementSentinel();

	if (value == 0) {
		return 1;
	}
	return is_tombstone;
}

static inline iObject *Canvas_ElementValueAt(HashTable<iObject, 1024> *table, int index)
{
	if (Canvas_ElementSlotIsFree(table, index) || index >= 0x400) {
		return 0;
	}
	return table->m_data[index].m_value;
}

static inline HANDLE_ID Canvas_ElementKeyAt(HashTable<iObject, 1024> *table, int index)
{
	if (Canvas_ElementSlotIsFree(table, index) || index >= 0x400) {
		return 0;
	}
	return table->m_data[index].m_key;
}

GAME_SECTION(DestroyCB) int DestroyCB(unsigned int page_index, unsigned int slot)
{
	CanvasData *page = GetCanvasData(page_index);
	iObject *element;
	iFrame *owner;
	EventResponseTOC *blocks;
	int kept;
	unsigned int key;

	element = Canvas_ElementValueAt(&page->mHashIndex, slot);
	if (element && !element->refCount) {
		key = Canvas_ElementKeyAt(&page->mHashIndex, slot);
		HashTable_iObject_Remove(&page->mHashIndex, key);
		owner = SafeDownCast_iFrame(element);
		if (owner != 0) {
			blocks = owner->m_event_listen_toc;
			if (blocks != 0) {
				EventResponseTOC__EventResponseTOC(blocks, 2);
				iHeap *allocator = GetHeap(Engine_GetInstance(), HEAP_EVENT_LIST);
				allocator->__vtable->Free(allocator, blocks);
			}
		}
		kept = element->__vtable->IsATypeOf(element, FrameContainer_id);
		element->__vtable->Destroy(element, 2);
		if (kept) {
			iHeap *allocator = GetHeap(Engine_GetInstance(), HEAP_FRAME_CONTAINER);
			allocator->__vtable->Free(allocator, element);
		} else {
			iHeap *allocator = GetHeap(Engine_GetInstance(), HEAP_WIDGET);
			allocator->__vtable->Free(allocator, element);
		}
		return 1;
	}
	return 0;
}

GAME_SECTION(GetGarbageCollector) GarbageCollector *GetGarbageCollector(int canvas_id)
{
	if (GetGarbageCollector_tmp_2 == 0) {
		GarbageCollector_GarbageCollector(&Canvas_g1, 0, 0x3FF, 0, DestroyCB);
		GetGarbageCollector_tmp_2 = 1;
	}
	if (GetGarbageCollector_tmp_3 == 0) {
		GarbageCollector_GarbageCollector(&Canvas_g2, 0, 0x3FF, 1, DestroyCB);
		GetGarbageCollector_tmp_3 = 1;
	}
	if (GetGarbageCollector_tmp_4 == 0) {
		GarbageCollector_GarbageCollector(&Canvas_g3, 0, 0x3FF, 2, DestroyCB);
		GetGarbageCollector_tmp_4 = 1;
	}
	if (GetGarbageCollector_tmp_5 == 0) {
		GarbageCollector_GarbageCollector(&Canvas_g4, 0, 0x3FF, 3, DestroyCB);
		GetGarbageCollector_tmp_5 = 1;
	}
	if (GetGarbageCollector_tmp_6 == 0) {
		GarbageCollector_GarbageCollector(&Canvas_g5, 0, 0x3FF, 4, DestroyCB);
		GetGarbageCollector_tmp_6 = 1;
	}
	return Canvas_GarbagePtrs[canvas_id];
}

GAME_SECTION(Init___dupe35) void HashTable_iObject_Init(HashTable<iObject, 1024> *table)
{
	FastMemSet(table->m_data, 0, sizeof(table->m_data));
	table->m_current_number_of_entries = 0;
}

GAME_SECTION(HashTable) HashTable<iObject, 1024> *HashTable_iObject_HashTable(HashTable<iObject, 1024> *table)
{
	Lockable_Lockable(table);
	HashTable_iObject_Init(table);
	return table;
}

GAME_SECTION(Init___dupe36) void HashTable_TimeLine_Init(HashTable<TimeLine, 48> *table)
{
	FastMemSet(table->m_data, 0, sizeof(table->m_data));
	table->m_current_number_of_entries = 0;
}

GAME_SECTION(HashTable___dupe2) HashTable<TimeLine, 48> *HashTable_TimeLine_HashTable(HashTable<TimeLine, 48> *table)
{
	Lockable_Lockable(table);
	HashTable_TimeLine_Init(table);
	return table;
}

GAME_SECTION(Find) TimeLine *HashTable_TimeLine_Find(HashTable<TimeLine, 48> *table, HANDLE_ID key)
{
	int i;
	unsigned int step;
	unsigned int size;
	TimeLine *vacated;

	i = 0;
	size = 48;
	vacated = (TimeLine *)&HashTable_TimeLine_48_vacated_sentinel;
	step = 0;
	for (; i < 48; i++) {
		unsigned int index = (step + key % size) % size;
		TimeLine *value = table->m_data[index].m_value;
		if (value == 0) {
			return 0;
		}
		if (table->m_data[index].m_key == key && value != vacated) {
			return value;
		}
		step += 0x13D573;
	}
	return 0;
}

GAME_SECTION(SafeDownCast_iFrame_) iFrame *SafeDownCast_iFrame(iObject *object)
{
	if (object != 0) {
		if (object->__vtable->IsATypeOf(object, iFrame_id) != 0) {
			return (iFrame *)object;
		}
	}
	return 0;
}

GAME_SECTION(Find___dupe2) iObject *HashTable_iObject_Find(HashTable<iObject, 1024> *table, HANDLE_ID key)
{
	unsigned char *keys = (unsigned char *)table + 8;
	int i;
	unsigned int slot;
	register iObject *removed_marker __asm__("$11");

	table = (HashTable<iObject, 1024> *)((unsigned char *)table + 12);
	i = 0;
	__asm__("lui %0,%%hi(HashTable_iObject_1024_vacated_sentinel)\n\taddiu %0,%0,%%lo(HashTable_iObject_1024_vacated_sentinel)" : "=r"(removed_marker));
	slot = key & 0x3FF;
	for (; i < 1024; i++) {
		unsigned int offset = (slot & 0x3FF) << 3;
		iObject *value = *(iObject **)((unsigned char *)table + offset);

		if (value == 0) {
			return 0;
		}
		if (*(HANDLE_ID *)(keys + offset) == key && value != removed_marker) {
			return value;
		}
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Insert___dupe2) bool HashTable_iObject_Insert(HashTable<iObject, 1024> *table, HANDLE_ID key, iObject *value)
{
	int i;
	unsigned int index;
	iObject *current;
	unsigned char *values;
	unsigned char *keys;
	register iObject *removed_marker __asm__("$10");

	if (table->m_current_number_of_entries >= 0x400) {
		return 0;
	}
	if (HashTable_iObject_FindExisting() != 0) {
		return 0;
	}
	i = 0;
	values = (unsigned char *)&table->m_data[0].m_value;
	__asm__("lui %0,%%hi(HashTable_iObject_1024_vacated_sentinel)\n\taddiu %0,%0,%%lo(HashTable_iObject_1024_vacated_sentinel)" : "=r"(removed_marker));
	keys = (unsigned char *)&table->m_data[0].m_key;
	for (; i < 0x400; i++) {
		index = ((key & 0x3FF) + i * 0x13D573) & 0x3FF;
		current = *(iObject **)(values + (index << 3));
		if (current == 0 || current == removed_marker) {
			*(iObject **)(values + (index << 3)) = value;
			*(HANDLE_ID *)(keys + (index << 3)) = key;
			table->m_current_number_of_entries++;
			return 1;
		}
	}
	return 0;
}

GAME_SECTION(Remove) iObject *HashTable_iObject_Remove(HashTable<iObject, 1024> *table, HANDLE_ID key)
{
	int attempts = 0;
	unsigned int probe = key & 0x3FF;

	do {
		unsigned int index = probe & 0x3FF;
		iObject *current = table->m_data[index].m_value;
		if (!current) {
			return 0;
		}
		if (current != (iObject *)&HashTable_iObject_1024_vacated_sentinel) {
			if (table->m_data[index].m_key == key) {
				table->m_data[index].m_value = (iObject *)&HashTable_iObject_1024_vacated_sentinel;
				table->m_current_number_of_entries--;
				return current;
			}
		}
		attempts++;
		probe += 0x13D573;
	} while (attempts < 0x400);
	return 0;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00500CA0,
	"\tsltiu $2, $2, 0x1\n"
	"\tnop\n");
