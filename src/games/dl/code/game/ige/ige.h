#ifndef IGE_H
#define IGE_H

#include "common.h"

typedef unsigned int HANDLE_ID;

// snlib placement new
void *operator_new(unsigned int size, void *p) __asm__("operator.new");

extern unsigned int iObject_id;
extern unsigned char bootSettingsWide[] __asm__("D_171DEB"); // gameglobals bootSettings.Wide

// Class ids (iFrame::id, FrameContainer::id, ...).
extern unsigned int iFrame_id;
extern unsigned int FrameContainer_id;
extern unsigned int WidgetHollowRectangle_id;
extern unsigned int WidgetRectangle_id;
extern unsigned int WidgetText_id;
extern unsigned int WidgetTextArea_id;
extern unsigned int Widget3d_id;
extern unsigned int Widget3d_2D_id;

struct iObject;
struct iFrame;
struct GuiState;
struct TimeLine;
struct IGE_MTX3;

// Virtual calls go through the table explicitly: vtable[0] and [1] are the offset and type
// slots, so entry n sits at byte 4 * n.
struct iObjectVtable { // vtable[0..5]
	/* 0x00 */ int offset;
	/* 0x04 */ void *type_info;
	/* 0x08 */ void (*Destroy)(iObject *object, int flags);
	/* 0x0c */ unsigned int (*GetId)(iObject *object);
	/* 0x10 */ bool (*CopyFrom)(iObject *object, iObject *other);
	/* 0x14 */ int (*IsATypeOf)(iObject *object, unsigned int id);
};

struct iObject { // 0xc
	/* 0x0 */ unsigned int refCount;
	/* 0x4 */ unsigned char m_control_flags;
	/* 0x8 */ iObjectVtable *__vtable;
};

template <class T>
struct IgeSmartPtr { // 0x4
	/* 0x0 */ T *m_p;
};

struct Lockable { // 0x4
	/* 0x0 */ int mLockerId;
};

template <class T>
struct arrayCell { // 0x8
	/* 0x0 */ HANDLE_ID m_key;
	/* 0x4 */ T *m_value;
};

template <class T, int N>
struct HashTable : Lockable { // 0x8 + 8 * N
	/* 0x4 */ int m_current_number_of_entries;
	/* 0x8 */ arrayCell<T> m_data[N];
};

struct BoundingRectangle { // 0x18
	/* 0x00 */ float m_left;
	/* 0x04 */ float m_top;
	/* 0x08 */ float m_right;
	/* 0x0c */ float m_bottom;
	/* 0x10 */ float m_translate_x;
	/* 0x14 */ float m_translate_y;
};

struct Event { // 0xc
	/* 0x0 */ HANDLE_ID mTargetWidget;
	/* 0x4 */ unsigned int mEventType;
	/* 0x8 */ unsigned int mData;
};

struct EventQue { // 0x310
	/* 0x000 */ int mHead;
	/* 0x004 */ int mTail;
	/* 0x008 */ int mNumEvents;
	/* 0x00c */ int mUnamangedCounter;
	/* 0x010 */ Event mEvents[64];
};

struct GarbageCollector { // 0x14
	/* 0x00 */ unsigned int m_current_position;
	/* 0x04 */ unsigned int m_max_position;
	/* 0x08 */ unsigned int m_min_position;
	/* 0x0c */ unsigned int m_extra_data;
	/* 0x10 */ int (*m_callback_destroy_object)(unsigned int extra_data, unsigned int position);
};

struct CanvasData { // 0x267c
	/* 0x0000 */ BoundingRectangle m_rect;
	/* 0x0018 */ unsigned int m_timeline_ids[16];
	/* 0x0058 */ IgeSmartPtr<iFrame> msp_m_top_layer_frames[35];
	/* 0x00e4 */ GuiState *pGuiStateCell[16];
	/* 0x0124 */ GuiState *pGuiStateSwapToCell[16];
	/* 0x0164 */ GuiState *mReturnState[16];
	/* 0x01a4 */ unsigned char mReturned[16];
	/* 0x01b4 */ unsigned char mRequestedKillThread[16];
	/* 0x01c4 */ int mCurrentThread;
	/* 0x01c8 */ int m_canvas_id;
	/* 0x01cc */ HashTable<iObject, 1024> mHashIndex;
	/* 0x21d4 */ HashTable<TimeLine, 48> mHashTimelineIndex;
	/* 0x235c */ EventQue mEventQue;
	/* 0x266c */ HANDLE_ID m_current_channel_id_counter;
	/* 0x2670 */ int m_norender_counter;
	/* 0x2674 */ void *mp_ige_data;
	/* 0x2678 */ unsigned int m_data_layer;
};

struct Canvas { // 0x4
	/* 0x0 */ CanvasData *mp_data;
};

typedef unsigned int tARGB;

struct Channel1f { // 0x4
	/* 0x0 */ float m_t;
};

struct Channel2f { // 0x8
	/* 0x0 */ float m_x;
	/* 0x4 */ float m_y;
};

struct ChannelARGB { // 0x4
	/* 0x0 */ tARGB m_argb;
};

struct EventResponseTOC;
struct DataSource;

struct iFrame : iObject { // 0x40
	/* 0x0c */ unsigned int mControlFlags;
	/* 0x10 */ Channel1f m_rotation;
	/* 0x14 */ Channel2f Position;
	/* 0x1c */ Channel2f Scale;
	/* 0x24 */ Channel2f m_dropshadow_offset;
	/* 0x2c */ Channel1f Alpha;
	/* 0x30 */ ChannelARGB m_color;
	/* 0x34 */ ChannelARGB m_dropshadow_color;
	/* 0x38 */ int m_animation_id;
	/* 0x3c */ EventResponseTOC *m_event_listen_toc;
};

struct iFrameVtable : iObjectVtable { // vtable[0..10]
	/* 0x18 */ bool (*Update)(iFrame *frame, BoundingRectangle &rcParent);
	/* 0x1c */ void (*Render)(iFrame *frame, BoundingRectangle &rcParent, IGE_MTX3 &mtx, float fAlpha);
	/* 0x20 */ bool (*ManageEvent)(iFrame *frame, Event &r);
	/* 0x24 */ bool (*ManageActionEvents)(iFrame *frame, Event &r);
	/* 0x28 */ void (*GetBoundingRectangle)(iFrame *frame, BoundingRectangle &rcParent, BoundingRectangle &rcOut, bool bAlign);
};

struct iHeap;

struct iHeapVtable { // vtable[0..3]
	/* 0x00 */ int offset;
	/* 0x04 */ void *type_info;
	/* 0x08 */ void *(*Allocate)(iHeap *heap, unsigned int size);
	/* 0x0c */ void (*Free)(iHeap *heap, void *p);
};

struct iHeap { // 0x4
	/* 0x0 */ iHeapVtable *__vtable;
};

struct iBehavior : iObject { // 0x14
	/* 0x0c */ Channel1f m_time_channel;
	/* 0x10 */ HANDLE_ID m_object_to_mod;
};

struct KeyFramerBehavior2f : iBehavior { // 0x6c
	/* 0x14 */ iFrame *m_frame_to_mod;
	/* 0x18 */ float *m_ptr_times[6];
	/* 0x30 */ void *m_ptr_data[6];
	/* 0x48 */ int m_number_keys[6];
	/* 0x60 */ float m_duration;
	/* 0x64 */ Channel1f mTimeChannel;
};

struct iFrameLayoutManager;

typedef IgeSmartPtr<iFrame> tFrameList[104];
typedef IgeSmartPtr<iFrameLayoutManager> FrameLayoutManagerSmartPtr;

struct tFrameContainerData { // 0x1c8
	/* 0x000 */ tFrameList m_frame_list;
	/* 0x1a0 */ int focus_frame;
	/* 0x1a4 */ FrameLayoutManagerSmartPtr m_layout_manager;
	/* 0x1a8 */ int m_current_cell;
	/* 0x1ac */ unsigned char m_frame_container_control;
	/* 0x1b0 */ BoundingRectangle boundingRect;
};

struct FrameContainer : iFrame { // 0x208
	/* 0x040 */ tFrameContainerData mp_data;
};

struct WidgetText : iFrame { // 0x70
	/* 0x40 */ Channel2f Rotation;
	/* 0x48 */ int mFontTable;
	/* 0x4c */ char *pExternalStringMemory;
	/* 0x50 */ unsigned int font_FX;
	/* 0x54 */ unsigned char m_widget_text_control;
	/* 0x58 */ float mMaxWidth;
	/* 0x5c */ float mMinimumScale;
	/* 0x60 */ unsigned char pointSize;
	/* 0x64 */ int font_text;
	/* 0x68 */ float cached_scalex;
	/* 0x6c */ float cached_scaley;
};

struct WidgetTextAreaData { // 0x54
	/* 0x00 */ Channel2f Rotation;
	/* 0x08 */ int mFontTable;
	/* 0x0c */ char *pExternalStringMemory;
	/* 0x10 */ char **pExternalStringListHandle;
	/* 0x14 */ short stringListCnt;
	/* 0x16 */ short selectedIdx;
	/* 0x18 */ unsigned int font_FX;
	/* 0x1c */ unsigned char mAutoScale;
	/* 0x1e */ unsigned short mMaxWidth;
	/* 0x20 */ float mMinimumScale;
	/* 0x24 */ float mTextScale;
	/* 0x28 */ float mSelectedLineX;
	/* 0x2c */ float mSelectedLineY;
	/* 0x30 */ ChannelARGB colorSelected;
	/* 0x34 */ Channel2f Scroll;
	/* 0x3c */ Channel1f m_line_spacing;
	/* 0x40 */ unsigned short m_widget_text_area_control;
	/* 0x42 */ unsigned char pointSize;
	/* 0x44 */ short scroll_delay;
	/* 0x48 */ float scroll_speed;
	/* 0x4c */ short scroll_repeat;
	/* 0x4e */ short scroll_delay_counter;
	/* 0x50 */ char font_text;
	/* 0x51 */ char auto_scroll_state;
	/* 0x52 */ char did_first_pass;
};

struct WidgetTextArea : iFrame { // 0x50
	/* 0x40 */ WidgetTextAreaData *mp_data;
	/* 0x44 */ unsigned char m_bTextSizesDirty;
	/* 0x48 */ float m_fTextW;
	/* 0x4c */ float m_fTextH;
};

struct WidgetRectangle : iFrame { // 0x5c
	/* 0x40 */ Channel1f Rotation;
	/* 0x44 */ ChannelARGB color1;
	/* 0x48 */ ChannelARGB color2;
	/* 0x4c */ ChannelARGB color3;
	/* 0x50 */ unsigned short mTextureId;
	/* 0x52 */ unsigned short m_frame;
	/* 0x54 */ char m_total_fade_frames;
	/* 0x55 */ char m_fade_frame;
	/* 0x56 */ char m_renderstate;
	/* 0x58 */ DataSource *mp_datasource;
};

struct WidgetHollowRectangle : iFrame { // 0x48
	/* 0x40 */ Channel2f m_insetsxy;
};

struct Widget3d : iFrame { // 0x54
	/* 0x40 */ Channel2f Rotation;
	/* 0x48 */ float m_widget_frame;
	/* 0x4c */ unsigned int m_widget_id;
	/* 0x50 */ void *m_widget_data_source;
};

struct Widget3d_2D : iFrame { // 0x50
	/* 0x40 */ Channel1f Rotation;
	/* 0x44 */ float m_widget_frame;
	/* 0x48 */ unsigned int m_widget_id;
	/* 0x4c */ void *m_widget_data_source;
};

struct EngineData { // 0x88
	/* 0x00 */ Canvas *mp_Canvases[5];
	/* 0x14 */ int m_current_canvas;
	/* 0x18 */ iHeap *mp_heaps[5];
	/* 0x2c */ DataSource *mp_data_source[12];
	/* 0x5c */ void (*mp_postdraws[4])(void);
	/* 0x6c */ int m_postdraw_counter;
	/* 0x70 */ void (*mp_predraws[4])(void);
	/* 0x80 */ int m_predraw_counter;
	/* 0x84 */ char m_fps;
};

struct Engine : Lockable { // 0x8
	/* 0x4 */ EngineData *mp_data;
};

// core/Engine.cpp
// Retail code addresses Engine::m_instance absolutely rather than through $gp.
extern Engine Engine_m_instance __attribute__((section(".bss")));
Engine *Engine_InitInstance(void) __asm__("InitInstance");

// mixins/Lockable.cpp
Lockable *Lockable_Lockable(Lockable *lockable) __asm__("Lockable");

// core/iObject.cpp
unsigned int CountAsReferenced(iObject *object) __asm__("CountAsReferenced");
unsigned int DecreaseAsReferenced(iObject *object) __asm__("DecreaseAsReferenced");

// core/GarbageCollector.cpp
GarbageCollector *GarbageCollector_GarbageCollector(GarbageCollector *collector, unsigned int min_position,
	unsigned int max_position, unsigned int extra_data,
	int (*callback_destroy_object)(unsigned int extra_data, unsigned int position)) __asm__("GarbageCollector");
int GarbageCollector_ForceFullGarbageCollect(GarbageCollector *collector) __asm__("ForceFullGarbageCollect");

// core/GuiState.cpp
void ResetState(GuiState *state) __asm__("ResetState");

// Events/EventQue.cpp
EventQue *EventQue_EventQue(EventQue *que) __asm__("EventQue");

// core/Canvas.cpp
void SetIgeData(Canvas *canvas, void *p) __asm__("SetIgeData");
void *GetIgeData(Canvas *canvas) __asm__("GetIgeData");
void SetIgeDataLayer(Canvas *canvas, unsigned int data_layer) __asm__("SetIgeDataLayer");
unsigned int GetIgeDataLayer(Canvas *canvas) __asm__("GetIgeDataLayer");
bool IsObjectIdInUse(Canvas *canvas, HANDLE_ID handleId) __asm__("IsObjectIdInUse");
Canvas *Canvas_Canvas(Canvas *canvas) __asm__("Canvas");
CanvasData *GetCanvasData(int which) __asm__("GetCanvasData");
bool InitCanvas(Canvas *canvas, unsigned int canvasId) __asm__("InitCanvas");
unsigned int GetCanvasId(Canvas *canvas) __asm__("GetCanvasId");
void ResetTimeLineMemory(Canvas *canvas) __asm__("ResetTimeLineMemory");
void ResetStatesAndTheirMemory(Canvas *canvas) __asm__("ResetStatesAndTheirMemory");
int GetCurrentThread(Canvas *canvas) __asm__("GetCurrentThread");
bool SetLayer(Canvas *canvas, int whichLayer, HANDLE_ID frameId) __asm__("SetLayer");
bool ClearLayer(Canvas *canvas, int whichLayer) __asm__("ClearLayer");
void ResetFrameLayerMemory(Canvas *canvas) __asm__("ResetFrameLayerMemory");
void ResetCanvasRect(Canvas *canvas) __asm__("ResetCanvasRect");
void Canvas_Reset(Canvas *canvas) __asm__("Reset___dupe4");
bool SwapTo(Canvas *canvas, GuiState *state) __asm__("SwapTo");
bool AddObject(Canvas *canvas, iObject *object, HANDLE_ID handleId) __asm__("AddObject");
EventQue *GetEventQue(Canvas *canvas) __asm__("GetEventQue");
iObject *GetObject(Canvas *canvas, HANDLE_ID handleId) __asm__("GetObject");
TimeLine *GetTimeline(Canvas *canvas, HANDLE_ID timeline_id) __asm__("GetTimeline");
int DestroyCB(unsigned int extra_data, unsigned int position) __asm__("DestroyCB");
GarbageCollector *GetGarbageCollector(int canvas_id) __asm__("GetGarbageCollector");
void HashTable_iObject_Init(HashTable<iObject, 1024> *table) __asm__("Init___dupe35");
HashTable<iObject, 1024> *HashTable_iObject_HashTable(HashTable<iObject, 1024> *table) __asm__("HashTable");
void HashTable_TimeLine_Init(HashTable<TimeLine, 48> *table) __asm__("Init___dupe36");
HashTable<TimeLine, 48> *HashTable_TimeLine_HashTable(HashTable<TimeLine, 48> *table) __asm__("HashTable___dupe2");
TimeLine *HashTable_TimeLine_Find(HashTable<TimeLine, 48> *table, HANDLE_ID key) __asm__("Find");
iFrame *SafeDownCast_iFrame(iObject *object) __asm__("SafeDownCast_iFrame_");
iObject *HashTable_iObject_Find(HashTable<iObject, 1024> *table, HANDLE_ID key) __asm__("Find___dupe2");
bool HashTable_iObject_Insert(HashTable<iObject, 1024> *table, HANDLE_ID key, iObject *value) __asm__("Insert___dupe2");
iObject *HashTable_iObject_Remove(HashTable<iObject, 1024> *table, HANDLE_ID key) __asm__("Remove");

#endif
