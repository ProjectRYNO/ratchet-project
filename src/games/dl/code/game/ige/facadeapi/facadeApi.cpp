#include "common.h"
#include "game_section.h"
#include "facadeApi.h"
#include "../core/core.h"
#include "../behaviors/behaviors.h"
#include "../frames/frames.h"

// behaviors/KeyFramerBehavior2f.cpp
void SetCurrentFrame(KeyFramerBehavior2f *behavior, float fFrame) __asm__("SetCurrentFrame");
int StartThread(Canvas *canvas, GuiState *state) __asm__("StartThread___dupe2");


unsigned int facade_last_type_size GAME_GP_DATA = 0;
unsigned char gui_element_handlers_registered __asm__("D_220B4C") GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_2FLOAT_8_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_2RFLOAT_8_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_2FLOAT_3_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_1UINT_8_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_1FLOAT_3_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_1FLOAT_8_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_1RFLOAT_8_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_2UINT_8_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_1UINTBOOL_8_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_2RUINT_8_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_4RFLOAT_8_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_1PCHAR_8_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_1PP2S1UINT_8_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_1UINT_3_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_4ARGB_8_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_PVOID1UINT_8_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_4FLOAT_8_vacated_sentinel GAME_GP_DATA = 0;
unsigned char HashTable_FUNC_VOID_8_vacated_sentinel GAME_GP_DATA = 0;

static inline Engine *Facade_GetEngine(void)
{
	Engine *engine = &Engine_m_instance;
	if (engine->mp_data)
		return engine;
	return Engine_InitInstance();
}

static inline Canvas *Facade_GetCanvas(void)
{
	EngineData *data = Facade_GetEngine()->mp_data;
	Canvas *canvas = 0;
	if (data)
		canvas = data->mp_Canvases[data->m_current_canvas];
	return canvas;
}

static inline iObject *Facade_As_iObject(iObject *object)
{
	if (object && object->__vtable->IsATypeOf(object, iObject_id))
		return (iObject *)object;
	return 0;
}

// The iObject with this handle in the current canvas.
static inline iObject *Facade_Get_iObject(HANDLE_ID handle)
{
	return Facade_As_iObject(GetObject(Facade_GetCanvas(), handle));
}

static inline iFrame *Facade_As_iFrame(iObject *object)
{
	if (object && object->__vtable->IsATypeOf(object, iFrame_id))
		return (iFrame *)object;
	return 0;
}

// The iFrame with this handle in the current canvas.
static inline iFrame *Facade_Get_iFrame(HANDLE_ID handle)
{
	return Facade_As_iFrame(GetObject(Facade_GetCanvas(), handle));
}

static inline FrameContainer *Facade_As_FrameContainer(iObject *object)
{
	if (object && object->__vtable->IsATypeOf(object, FrameContainer_id))
		return (FrameContainer *)object;
	return 0;
}

// The FrameContainer with this handle in the current canvas.
static inline FrameContainer *Facade_Get_FrameContainer(HANDLE_ID handle)
{
	return Facade_As_FrameContainer(GetObject(Facade_GetCanvas(), handle));
}

static inline WidgetRectangle *Facade_As_WidgetRectangle(iObject *object)
{
	if (object && object->__vtable->IsATypeOf(object, WidgetRectangle_id))
		return (WidgetRectangle *)object;
	return 0;
}

// The WidgetRectangle with this handle in the current canvas.
static inline WidgetRectangle *Facade_Get_WidgetRectangle(HANDLE_ID handle)
{
	return Facade_As_WidgetRectangle(GetObject(Facade_GetCanvas(), handle));
}

static inline WidgetTextArea *Facade_As_WidgetTextArea(iObject *object)
{
	if (object && object->__vtable->IsATypeOf(object, WidgetTextArea_id))
		return (WidgetTextArea *)object;
	return 0;
}

// The WidgetTextArea with this handle in the current canvas.
static inline WidgetTextArea *Facade_Get_WidgetTextArea(HANDLE_ID handle)
{
	return Facade_As_WidgetTextArea(GetObject(Facade_GetCanvas(), handle));
}

static inline iObject *Facade_Resolve_iObject(HANDLE_ID handle)
{
	Engine *engine;
	iObject *object;
	Canvas *canvas;
	if (Engine_m_instance.mp_data)
		engine = &Engine_m_instance;
	else
		engine = Engine_InitInstance();
	canvas = 0;
	if (engine->mp_data)
		canvas = engine->mp_data->mp_Canvases[engine->mp_data->m_current_canvas];
	object = GetObject(canvas, handle);
	if (object && object->__vtable->IsATypeOf(object, iObject_id))
		return (iObject *)object;
	return 0;
}

static inline iFrame *Facade_Resolve_iFrame(HANDLE_ID handle)
{
	Engine *engine;
	iObject *object;
	Canvas *canvas;
	if (Engine_m_instance.mp_data)
		engine = &Engine_m_instance;
	else
		engine = Engine_InitInstance();
	canvas = 0;
	if (engine->mp_data)
		canvas = engine->mp_data->mp_Canvases[engine->mp_data->m_current_canvas];
	object = GetObject(canvas, handle);
	if (object && object->__vtable->IsATypeOf(object, iFrame_id))
		return (iFrame *)object;
	return 0;
}

static inline unsigned int Facade_GetClass(iObject *object)
{
	return object->__vtable->GetId(object);
}

static inline int Facade_And(int a, int b)
{
	return a & b;
}

static inline void Facade_InitRect(BoundingRectangle *rect)
{
	rect->m_left = 0;
	rect->m_top = 0;
	rect->m_right = 1;
	rect->m_bottom = 1;
	rect->m_translate_x = 0;
	rect->m_translate_y = 0;
}


GAME_SECTION(SetWidgetAnimationFrame) bool SetWidgetAnimationFrame(void *dige_ram, HANDLE_ID widget_id, float fFrame)
{
	bool result = 0;
	iFrame *frame = Facade_Get_iFrame(widget_id);
	if (frame)
		result = SetWidgetAnimationFrame(dige_ram, frame, fFrame);
	return result;
}

GAME_SECTION(SetWidgetAnimationFrame___dupe2) bool SetWidgetAnimationFrame(void *dige_ram, iFrame *pFrame, float fFrame)
{
	bool result = 0;
	KeyFramerBehavior2f behavior;
	if (pFrame != 0) {
		if (pFrame->__vtable->IsATypeOf(pFrame, FrameContainer_id)) {
			FrameContainer *container = SafeDownCast(pFrame);
			int count = FrameContainer_GetNumberChildren(container);
			int i;
			for (i = 0; i < count; i++)
				SetWidgetAnimationFrame(dige_ram, FrameContainer_GetChild(container, i), fFrame);
			if (container->m_animation_id != -1) {
				KeyFramerBehavior2f_KeyFramerBehavior2f(&behavior, dige_ram, container);
				SetCurrentFrame(&behavior, fFrame);
				behavior.__vtable = &__vt_7iObject;
			}
		} else {
			KeyFramerBehavior2f_KeyFramerBehavior2f(&behavior, dige_ram, pFrame);
			SetCurrentFrame(&behavior, fFrame);
			behavior.__vtable = &__vt_7iObject;
		}
		result = 1;
	}
	return result;
}

GAME_SECTION(Create_FrameContainer_) bool Create_FrameContainer(HANDLE_ID handleId)
{
	bool result = 0;
	Engine *engine;
	iHeap *heap;
	EngineData *data;
	Canvas *canvas;
	unsigned int size;
	void *block;
	FrameContainer *object;

	engine = Facade_GetEngine();
	data = engine->mp_data;
	canvas = data != 0 ? data->mp_Canvases[data->m_current_canvas] : 0;
	SetFacadeSize(0x208);
	size = GetFacadeSize();
	if (canvas != 0 && !IsObjectIdInUse(canvas, handleId)) {
		heap = GetHeap(Facade_GetEngine(), HEAP_FRAME_CONTAINER);
		block = heap->__vtable->Allocate(heap, size);
		if (block != 0) {
			object = FrameContainer_FrameContainer((FrameContainer *)operator_new(0x208, block));
			result = AddObject(canvas, object, handleId) != 0;
			if (!result) {
				object->__vtable->Destroy(object, 2);
				heap = GetHeap(Facade_GetEngine(), HEAP_FRAME_CONTAINER);
				heap->__vtable->Free(heap, block);
			}
		}
	}
	return result;
}

GAME_SECTION(SetFacadeSize) void SetFacadeSize(unsigned int size)
{
	facade_last_type_size = size;
}

GAME_SECTION(GetFacadeSize) unsigned int GetFacadeSize(void)
{
	return facade_last_type_size;
}

GAME_SECTION(SetPosition) bool SetPosition(HANDLE_ID id, float x, float y)
{
	bool result = 0;
	iObject *object = Facade_Resolve_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_2FLOAT *command = HashTable_Find(&SetPositionCommand.commandHash, type);
		if (command)
			result = command(object, x, y);
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00504330,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(SetPosX) bool SetPosX(HANDLE_ID id, float x)
{
	bool result = 0;
	iFrame *frame = Facade_Get_iFrame(id);
	if (frame) {
		frame->Position.m_x = x;
		result = 1;
	}
	return result;
}

GAME_SECTION(SetPosY) bool SetPosY(HANDLE_ID id, float y)
{
	bool result = 0;
	iFrame *frame = Facade_Get_iFrame(id);
	if (frame) {
		frame->Position.m_y = y;
		result = 1;
	}
	return result;
}

GAME_SECTION(GetPosX) float GetPosX(HANDLE_ID id)
{
	float result = 255.0f;
	iFrame *frame = Facade_Resolve_iFrame(id);
	if (frame)
		result = frame->Position.m_x;
	return result;
}

GAME_SECTION(GetPosition) bool GetPosition(HANDLE_ID id, float &x, float &y)
{
	bool result = 0;
	iObject *object = Facade_Resolve_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_2RFLOAT *command = HashTable_Find(&GetPositionCommand.commandHash, type);
		if (command)
			result = command(object, x, y);
	}
	return result;
}

GAME_SECTION(GetScale) bool GetScale(HANDLE_ID id, float &x, float &y)
{
	bool result = 0;
	iObject *object = Facade_Resolve_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_2RFLOAT *command = HashTable_Find(&GetScaleCommand.commandHash, type);
		if (command)
			result = command(object, x, y);
	}
	return result;
}

GAME_SECTION(GetTextSizes) bool GetTextSizes(HANDLE_ID id, float &w, float &h)
{
	bool result = 0;
	iObject *object = Facade_Resolve_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_2RFLOAT *command = HashTable_Find(&GetTextSizesCommand.commandHash, type);
		if (command)
			result = command(object, w, h);
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00504838,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(SetRectLTRB) bool SetRectLTRB(HANDLE_ID id, float fLeft, float fTop, float fRight, float fBottom)
{
	float w = fRight - fLeft;
	float h = fBottom - fTop;
	if (SetPosition(id, fLeft + (w * 0.5f), fTop + (h * 0.5f)) != 0)
		SetScale(id, w, h);
	return 0;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_005048B0,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(SetInsets) bool SetInsets(HANDLE_ID id, float x, float y)
{
	bool result = 0;
	iObject *object = Facade_Resolve_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_2FLOAT *command = HashTable_Find(&SetInsetsCommand.commandHash, type);
		if (command)
			result = command(object, x, y);
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_005049B0,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(SetDropShadowColor) bool SetDropShadowColor(HANDLE_ID id, tARGB iColor)
{
	bool result = 0;
	iObject *object = Facade_Resolve_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_1UINT *command = HashTable_Find(&SetDropShadowColorCommand.commandHash, type);
		if (command)
			result = command(object, iColor);
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00504AA0,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(SetTextScale) bool SetTextScale(HANDLE_ID id, float textScale)
{
	bool result = 0;
	iObject *object = Facade_Get_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_1FLOAT *command = HashTable_Find(&SetTextScaleCommand.commandHash, type);
		if (command)
			result = command(object, textScale);
	}
	return result;
}

GAME_SECTION(SetRotation) bool SetRotation(HANDLE_ID id, float theta_radians)
{
	bool result = 0;
	iObject *object = Facade_Get_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_1FLOAT *command = HashTable_Find(&SetRotationCommand.commandHash, type);
		if (command)
			result = command(object, theta_radians);
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00504C78,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(SetArtAnimationFrame) bool SetArtAnimationFrame(HANDLE_ID id, float parametricFrameValue)
{
	bool result = 0;
	iObject *object = Facade_Get_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_1FLOAT *command = HashTable_Find(&SetArtAnimationFrameCommand.commandHash, type);
		if (command)
			result = command(object, parametricFrameValue);
	}
	return result;
}

GAME_SECTION(SetControlFlags) bool SetControlFlags(HANDLE_ID id, unsigned int whichFlags, unsigned int value)
{
	bool result = 0;
	iObject *object = Facade_Resolve_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_2UINT *command = HashTable_Find(&SetControlFlagsCommand.commandHash, type);
		if (command)
			result = command(object, whichFlags, value);
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00504E60,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(SetAlignmentFlags) bool SetAlignmentFlags(HANDLE_ID id, unsigned int xAlign, unsigned int yAlign)
{
	bool result = 0;
	iObject *object = Facade_Resolve_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_2UINT *command = HashTable_Find(&SetAlignmentFlagsCommand.commandHash, type);
		if (command)
			result = command(object, xAlign, yAlign);
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00504F60,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(SetVisibility) bool SetVisibility(HANDLE_ID id, bool value)
{
	bool result = 0;
	iFrame *frame = Facade_Get_iFrame(id);
	if (frame) {
		result = 1;
		if (value)
			frame->mControlFlags |= 1;
		else
			frame->mControlFlags = (int)frame->mControlFlags & ~1;
	}
	return result;
}

GAME_SECTION(SetDropShadow) bool SetDropShadow(HANDLE_ID id, bool value)
{
	bool result = 0;
	iFrame *frame = Facade_Get_iFrame(id);
	if (frame) {
		result = 1;
		if (value)
			frame->mControlFlags |= 64;
		else
			frame->mControlFlags = (int)frame->mControlFlags & ~64;
	}
	return result;
}

GAME_SECTION(GetBoundingRectangle) bool GetBoundingRectangle(HANDLE_ID id, float &left, float &top, float &right, float &bottom)
{
	bool result = 0;
	iObject *object = Facade_Get_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_4RFLOAT *command = HashTable_Find(&GetBoundingRectangleCommand.commandHash, type);
		if (command)
			result = command(object, left, top, right, bottom);
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00505230,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(SetText) bool SetText(HANDLE_ID id, char *pChar)
{
	bool result = 0;
	iObject *object = Facade_Resolve_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_1PCHAR *command = HashTable_Find(&SetTextCommand.commandHash, type);
		if (command)
			result = command(object, pChar);
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00505320,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

GAME_SECTION(SetColor) bool SetColor(HANDLE_ID id, tARGB color)
{
	bool result = 0;
	iObject *object = Facade_Resolve_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_1UINT *command = HashTable_Find(&SetColorCommand.commandHash, type);
		if (command)
			result = command(object, color);
	}
	return result;
}

GAME_SECTION(SetAlpha) bool SetAlpha(HANDLE_ID id, float alpha)
{
	bool result = 0;
	iObject *object = Facade_Get_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_1FLOAT *command = HashTable_Find(&SetAlphaCommand.commandHash, type);
		if (command)
			result = command(object, alpha);
	}
	return result;
}

GAME_SECTION(SetTexture2) bool SetTexture(HANDLE_ID id, int textureId)
{
	bool result = 0;
	iObject *object = Facade_Get_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_1UINT *command = HashTable_Find(&SetTextureCommand.commandHash, type);
		if (command)
			result = command(object, textureId);
	}
	return result;
}

GAME_SECTION(SetFontText) bool SetFontText(HANDLE_ID id, unsigned int font_id)
{
	bool result = 0;
	iObject *object = Facade_Resolve_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_1UINT *command = HashTable_Find(&SetFontCommand.commandHash, type);
		if (command)
			result = command(object, font_id);
	}
	return result;
}

GAME_SECTION(SetVertexColors) bool SetVertexColors(HANDLE_ID id, tARGB topleft, tARGB topright, tARGB botleft, tARGB botright)
{
	bool result = 0;
	iObject *object = Facade_Resolve_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_4ARGB *command = HashTable_Find(&SetVertexColorsCommand.commandHash, type);
		if (command)
			result = command(object, topleft, topright, botleft, botright);
	}
	return result;
}

GAME_SECTION(SetDataSource) bool SetDataSource(HANDLE_ID id, void *pData, unsigned int dataId)
{
	bool result = 0;
	iObject *object = Facade_Resolve_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_PVOID1UINT *command = HashTable_Find(&SetDataSourceCommand.commandHash, type);
		if (command)
			result = command(object, pData, dataId);
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_005058D8,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

GAME_SECTION(SetScale) bool SetScale(HANDLE_ID id, float x, float y)
{
	bool result = 0;
	iObject *object = Facade_Get_iObject(id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_2FLOAT *command = HashTable_Find(&SetScaleCommand.commandHash, type);
		if (command)
			result = command(object, x, y);
	}
	return result;
}

GAME_SECTION(SetTextScale2) bool SetLineSpacing(HANDLE_ID widget_text_area_id, float spacing)
{
	bool result = 0;
	iObject *object = Facade_Get_iObject(widget_text_area_id);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_1FLOAT *command = HashTable_Find(&SetLineSpacingCommand.commandHash, type);
		if (command)
			result = command(object, spacing);
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00505AC0,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(SetCurrentCanvas___dupe2) bool SetCurrentCanvas(int canvas_id)
{
	Engine *engine = Facade_GetEngine();
	return Engine_SetCurrentCanvas(engine, canvas_id);
}

GAME_SECTION(GetCurrentCanvas) int GetCurrentCanvas(void)
{
	EngineData *data = Facade_GetEngine()->mp_data;
	int canvas = -1;
	if (data != 0)
		canvas = data->m_current_canvas;
	return canvas;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00505B68,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(SetCanvasLayer) bool SetCanvasLayer(int whichLayer, int frameId)
{
	bool result = 0;
	Canvas *canvas = Facade_GetCanvas();
	if (canvas)
		result = SetLayer(canvas, whichLayer, frameId);
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00505C00,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(SwapTo___dupe2) bool SwapTo(GuiState &rToState)
{
	bool result = 0;
	Canvas *canvas = Facade_GetCanvas();
	if (canvas != 0)
		result = SwapTo(canvas, &rToState);
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00505C88,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(StartThread___dupe3) int StartThread(GuiState &rState)
{
	int result = -1;
	Canvas *canvas = Facade_GetCanvas();
	if (canvas != 0)
		result = StartThread(canvas, &rState);
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00505D10,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(ClearCanvasLayer) bool ClearCanvasLayer(int whichLayer)
{
	bool result = 0;
	Canvas *canvas = Facade_GetCanvas();
	if (canvas != 0) {
		result = 1;
		ClearLayer(canvas, whichLayer);
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00505DB0,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(AddFrameToContainer) bool AddFrameToContainer(HANDLE_ID containerId, HANDLE_ID widget_id)
{
	bool result = 0;
	iObject *object = Facade_Get_iObject(containerId);
	if (object) {
		unsigned int type = Facade_GetClass(object);
		FUNC_1UINT *command = HashTable_Find(&AddContainerFrameCommand.commandHash, type);
		if (command)
			result = command(object, widget_id);
		else
			result = 0;
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00505EC0,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(InsertFrameInContainerAt) bool InsertFrameInContainerAt(HANDLE_ID containerId, HANDLE_ID handleId, int pos)
{
	bool result = 0;
	FrameContainer *p = Facade_Get_FrameContainer(containerId);
	if (p)
		result = FrameContainer_InsertFrameAt(p, handleId, pos);
	return result;
}

GAME_SECTION(AddFrameToContainerAfter) bool AddFrameToContainerAfter(HANDLE_ID containerId, HANDLE_ID frame_to_add, HANDLE_ID id_after)
{
	bool result = 0;
	FrameContainer *p = Facade_Get_FrameContainer(containerId);
	if (p)
		result = FrameContainer_AddFrameToContainerAfter(p, frame_to_add, id_after);
	return result;
}

GAME_SECTION(RemoveFrameFromContainer) bool RemoveFrameFromContainer(HANDLE_ID containerId, HANDLE_ID frame_to_remove)
{
	bool result = 0;
	FrameContainer *p = Facade_Get_FrameContainer(containerId);
	if (p)
		result = FrameContainer_RemoveFrameFromContainer(p, frame_to_remove);
	return result;
}

GAME_SECTION(SetRectangleDataSource) bool SetRectangleDataSource(HANDLE_ID id, DataSource &r)
{
	bool result = 0;
	WidgetRectangle *p = Facade_Get_WidgetRectangle(id);
	if (p) {
		result = 1;
		WidgetRectangle_SetDataSource(p, r);
	}
	return result;
}

bool SetTextAreaAutoScrollControl(HANDLE_ID id, bool value, bool reset_on_new_text, bool init_delay, bool repeat_snap, bool start_from_bottom, bool scroll_h, bool always_scroll, unsigned char scroll_once) __asm__("SetTextAreaAutoScrollControl") GAME_SAVE_GPR128;
void Facade_SetWidgetTextAreaControlFlags(WidgetTextArea *widget, unsigned int flags, unsigned int state) __asm__("SetWidgetTextAreaControlFlags___dupe2");
GAME_SAVE_GPR128_PRIMER(facade_SaveGpr128Primer);
GAME_SECTION(SetTextAreaAutoScrollControl) bool SetTextAreaAutoScrollControl(HANDLE_ID id, bool value, bool reset_on_new_text, bool init_delay, bool repeat_snap, bool start_from_bottom, bool scroll_h, bool always_scroll, unsigned char scroll_once)
{
	bool result = 0;
	WidgetTextArea *p = Facade_Get_WidgetTextArea(id);
	if (p) {
		result = 1;
		Facade_SetWidgetTextAreaControlFlags(p, 0x4, value);
		Facade_SetWidgetTextAreaControlFlags(p, 0x8, init_delay);
		Facade_SetWidgetTextAreaControlFlags(p, 0x10, repeat_snap);
		Facade_SetWidgetTextAreaControlFlags(p, 0x20, reset_on_new_text);
		Facade_SetWidgetTextAreaControlFlags(p, 0x40, start_from_bottom);
		Facade_SetWidgetTextAreaControlFlags(p, 0x80, scroll_h);
		Facade_SetWidgetTextAreaControlFlags(p, 0x100, always_scroll);
		Facade_SetWidgetTextAreaControlFlags(p, 0x200, scroll_once);
	}
	return result;
}

GAME_SECTION(ResetTextAreaScroll) bool ResetTextAreaScroll(HANDLE_ID id)
{
	bool result = 0;
	WidgetTextArea *p = Facade_Get_WidgetTextArea(id);
	if (p) {
		WidgetTextArea_ResetScrollState(p);
		result = 1;
	}
	return result;
}

GAME_SECTION(SetTextAreaScrollSpeeds) bool SetTextAreaScrollSpeeds(HANDLE_ID id, float speed, int init_delay_frames, int repeat_delay_frames)
{
	bool result = 0;
	WidgetTextArea *p = Facade_Get_WidgetTextArea(id);
	if (p) {
		WidgetTextArea_SetTextScrollSpeed(p, speed);
		WidgetTextArea_SetTextScrollFirstDelay(p, init_delay_frames);
		WidgetTextArea_SetTextScrollRepeatDelay(p, repeat_delay_frames);
		result = 1;
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_005064F8,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(SetFrameContainerControlFlags) bool SetFrameContainerControlFlags(HANDLE_ID container_id, unsigned int flag, bool value)
{
	bool result = 0;
	FrameContainer *p = Facade_Get_FrameContainer(container_id);
	if (p) {
		FrameContainer_SetFrameContainerControlFlags(p, flag, value);
		result = 1;
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_005065D0,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(SetFrameContainerClipping) bool SetFrameContainerClipping(HANDLE_ID containerId, bool value)
{
	SetFrameContainerControlFlags(containerId, 1, value);
}

GAME_SECTION(SetWidgetTextAreaAlignment) bool SetWidgetTextAreaAlignment(HANDLE_ID widget_area_id, eX_WINDOWTEXT_ALIGNMENT x_align, eY_WINDOWTEXT_ALIGNMENT y_align)
{
	bool result = 0;
	WidgetTextArea *p = Facade_Get_WidgetTextArea(widget_area_id);
	if (p) {
		WidgetTextArea_SetWidgetTextAreaAlignment(p, x_align, y_align);
		result = 1;
	}
	return result;
}

GAME_SECTION(SetWidgetTextAreaControlFlags) bool SetWidgetTextAreaControlFlags(HANDLE_ID widget_area_id, unsigned int flag, bool value)
{
	bool result = 0;
	WidgetTextArea *p = Facade_Get_WidgetTextArea(widget_area_id);
	if (p) {
		WidgetTextArea_SetWidgetTextAreaControlFlags(p, flag, value);
		result = 1;
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00506788,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

GAME_SECTION(CreateWidget3d_2D) bool CreateWidget3d_2D(HANDLE_ID widget_id, int art_data_id, int color, float pos_x, float pos_y, float scale_x, float scale_y, float art_animation_frame)
{
	int created = Create_Widget3d_2D(widget_id);
	int result = SetColor(widget_id, color) != 0;
	if (!created)
		result = 0;
	result = Facade_And(result, SetScale(widget_id, scale_x, scale_y) != 0);
	result = Facade_And(result, SetPosition(widget_id, pos_x, pos_y) != 0);
	result = Facade_And(result, SetArtAnimationFrame(widget_id, art_animation_frame) != 0);
	return result;
}

GAME_SECTION(CreateWidgetText) bool CreateWidgetText(HANDLE_ID widget_id, char *pchar, int color, float pos_x, float pos_y, float scale_x, float scale_y)
{
	bool created = Create_WidgetText(widget_id);
	bool result = SetText(widget_id, pchar) != 0;
	bool ok;
	if (!created)
		result = 0;
	ok = SetColor(widget_id, color) != 0;
	result = result & ok;
	ok = SetScale(widget_id, scale_x, scale_y) != 0;
	result = result & ok;
	ok = SetPosition(widget_id, pos_x, pos_y) != 0;
	return result & ok;
}

GAME_SECTION(CreateWidgetRectangle) bool CreateWidgetRectangle(HANDLE_ID widget_id, int color, float pos_x, float pos_y, float scale_x, float scale_y, int textureId)
{
	bool result = Create_WidgetRectangle(widget_id);
	bool ok = SetPosition(widget_id, pos_x, pos_y) != 0;
	WidgetRectangle *rectangle;
	if (!result)
		ok = 0;
	result = ok;
	ok = SetColor(widget_id, color) != 0;
	result = result & ok;
	ok = SetScale(widget_id, scale_x, scale_y) != 0;
	result = result & ok;
	ok = SetTexture(widget_id, textureId) != 0;
	result = result & ok;
	rectangle = Facade_Get_WidgetRectangle(widget_id);
	rectangle->m_frame = 0;
	return result;
}

GAME_SECTION(CreateWidgetTextArea) bool CreateWidgetTextArea(HANDLE_ID widget_id, char *pChar, int color, float pos_x, float pos_y, float scale_x, float scale_y, float text_scale)
{
	bool created = Create_WidgetTextArea(widget_id);
	bool result = SetPosition(widget_id, pos_x, pos_y) != 0;
	bool ok;
	if (!created)
		result = 0;
	ok = SetColor(widget_id, color) != 0;
	result = result & ok;
	ok = SetScale(widget_id, scale_x, scale_y) != 0;
	result = result & ok;
	ok = SetText(widget_id, pChar) != 0;
	result = result & ok;
	ok = SetTextScale(widget_id, text_scale) != 0;
	return result & ok;
}

GAME_SECTION(CreateFrameContainer) bool CreateFrameContainer(HANDLE_ID container_id)
{
	return Create_FrameContainer(container_id);
}

GAME_SECTION(AlignNextLoc) char *AlignNextLoc(char *p, unsigned int alignment)
{
	unsigned int mask = alignment - 1;
	return (char *)(((unsigned int)p + mask) & ~mask);
}

GAME_SECTION(IsCreated) bool IsCreated(HANDLE_ID id)
{
	return Facade_Get_iObject(id) != 0;
}

GAME_SECTION(InitGuiFacade) bool InitGuiFacade(void)
{
	if (!gui_element_handlers_registered) {
		gui_element_handlers_registered = 1;
		HashTable_Insert(&SetPositionCommand.commandHash, iFrame_id, Exec_SetPositionCommand_iFrame);
		HashTable_Insert(&GetPositionCommand.commandHash, iFrame_id, Exec_GetPositionCommand_iFrame);
		HashTable_Insert(&SetScaleCommand.commandHash, iFrame_id, Exec_SetScaleCommand_iFrame);
		HashTable_Insert(&GetScaleCommand.commandHash, iFrame_id, Exec_GetScaleCommand_iFrame);
		HashTable_Insert(&SetRotationCommand.commandHash, iFrame_id, Exec_SetRotationCommand_iFrame);
		HashTable_Insert(&GetRotationCommand.commandHash, iFrame_id, Exec_GetRotationCommand_iFrame);
		HashTable_Insert(&SetColorCommand.commandHash, iFrame_id, Exec_SetColorCommand_iFrame);
		HashTable_Insert(&SetAlphaCommand.commandHash, iFrame_id, Exec_SetAlphaCommand_iFrame);
		HashTable_Insert(&SetPositionCommand.commandHash, WidgetText_id, Exec_SetPositionCommand_WidgetText);
		HashTable_Insert(&GetPositionCommand.commandHash, WidgetText_id, Exec_GetPositionCommand_WidgetText);
		HashTable_Insert(&SetColorCommand.commandHash, WidgetText_id, Exec_SetColorCommand_iFrame);
		HashTable_Insert(&SetAlphaCommand.commandHash, WidgetText_id, Exec_SetAlphaCommand_iFrame);
		HashTable_Insert(&SetTextCommand.commandHash, WidgetText_id, Exec_SetTextCommand_WidgetText);
		HashTable_Insert(&SetScaleCommand.commandHash, WidgetText_id, Exec_SetScaleCommand_WidgetText);
		HashTable_Insert(&GetScaleCommand.commandHash, WidgetText_id, Exec_GetScaleCommand_WidgetText);
		HashTable_Insert(&SetControlFlagsCommand.commandHash, WidgetText_id, Exec_SetControlFlagsCommand_WidgetText);
		HashTable_Insert(&GetControlFlagsCommand.commandHash, WidgetText_id, Exec_GetControlFlagsCommand_WidgetText);
		HashTable_Insert(&SetAlignmentFlagsCommand.commandHash, WidgetText_id, Exec_SetAlignmentFlagsCommand_WidgetText);
		HashTable_Insert(&GetAlignmentFlagsCommand.commandHash, WidgetText_id, Exec_GetAlignmentFlagsCommand_WidgetText);
		HashTable_Insert(&SetDropShadowOffsetsCommand.commandHash, WidgetText_id, Exec_SetDropShadowOffsetsCommand_WidgetText);
		HashTable_Insert(&SetDropShadowColorCommand.commandHash, WidgetText_id, Exec_SetDropShadowColorCommand_WidgetText);
		HashTable_Insert(&GetBoundingRectangleCommand.commandHash, WidgetText_id, Exec_GetBoundingRectangleCommand_WidgetText);
		HashTable_Insert(&SetFontCommand.commandHash, WidgetText_id, Exec_SetFontCommand_WidgetText);
		HashTable_Insert(&SetPositionCommand.commandHash, WidgetTextArea_id, Exec_SetPositionCommand_WidgetTextArea);
		HashTable_Insert(&GetPositionCommand.commandHash, WidgetTextArea_id, Exec_GetPositionCommand_WidgetTextArea);
		HashTable_Insert(&SetColorCommand.commandHash, WidgetTextArea_id, Exec_SetColorCommand_iFrame);
		HashTable_Insert(&SetAlphaCommand.commandHash, WidgetTextArea_id, Exec_SetAlphaCommand_iFrame);
		HashTable_Insert(&SetTextCommand.commandHash, WidgetTextArea_id, Exec_SetTextCommand_WidgetTextArea);
		HashTable_Insert(&SetListTextCommand.commandHash, WidgetTextArea_id, Exec_SetListTextCommand_WidgetTextArea);
		HashTable_Insert(&SetScaleCommand.commandHash, WidgetTextArea_id, Exec_SetScaleCommand_WidgetTextArea);
		HashTable_Insert(&GetScaleCommand.commandHash, WidgetTextArea_id, Exec_GetScaleCommand_WidgetTextArea);
		HashTable_Insert(&GetTextSizesCommand.commandHash, WidgetTextArea_id, Exec_GetTextSizesCommand_WidgetTextArea);
		HashTable_Insert(&SetControlFlagsCommand.commandHash, WidgetTextArea_id, Exec_SetControlFlagsCommand_WidgetTextArea);
		HashTable_Insert(&GetControlFlagsCommand.commandHash, WidgetTextArea_id, Exec_GetControlFlagsCommand_WidgetTextArea);
		HashTable_Insert(&SetAlignmentFlagsCommand.commandHash, WidgetTextArea_id, Exec_SetAlignmentFlagsCommand_WidgetTextArea);
		HashTable_Insert(&GetAlignmentFlagsCommand.commandHash, WidgetTextArea_id, Exec_GetAlignmentFlagsCommand_WidgetTextArea);
		HashTable_Insert(&SetDropShadowOffsetsCommand.commandHash, WidgetTextArea_id, Exec_SetDropShadowOffsetsCommand_WidgetTextArea);
		HashTable_Insert(&SetDropShadowColorCommand.commandHash, WidgetTextArea_id, Exec_SetDropShadowColorCommand_WidgetTextArea);
		HashTable_Insert(&GetBoundingRectangleCommand.commandHash, WidgetTextArea_id, Exec_GetBoundingRectangleCommand_WidgetTextArea);
		HashTable_Insert(&SetTextScrollCommand.commandHash, WidgetTextArea_id, Exec_SetTextScrollCommand_WidgetTextArea);
		HashTable_Insert(&SetTextScaleCommand.commandHash, WidgetTextArea_id, Exec_SetTextScaleCommand_WidgetTextArea);
		HashTable_Insert(&SetLineSpacingCommand.commandHash, WidgetTextArea_id, Exec_SetLineSpacingCommand_WidgetTextArea);
		HashTable_Insert(&SetTextScrollXYCommand.commandHash, WidgetTextArea_id, Exec_SetTextScrollXYCommand_WidgetTextArea);
		HashTable_Insert(&GetLineSpacingCommand.commandHash, WidgetTextArea_id, Exec_GetLineSpacingCommand_WidgetTextArea);
		HashTable_Insert(&GetSelectedLinePositionCommand.commandHash, WidgetTextArea_id, Exec_GetSelectedLinePositionCommand_WidgetTextArea);
		HashTable_Insert(&SetFontCommand.commandHash, WidgetTextArea_id, Exec_SetFontCommand_WidgetTextArea);
		HashTable_Insert(&SetPositionCommand.commandHash, WidgetRectangle_id, Exec_SetPositionCommand_WidgetRectangle);
		HashTable_Insert(&GetPositionCommand.commandHash, WidgetRectangle_id, Exec_GetPositionCommand_WidgetRectangle);
		HashTable_Insert(&SetColorCommand.commandHash, WidgetRectangle_id, Exec_SetColorCommand_iFrame);
		HashTable_Insert(&SetAlphaCommand.commandHash, WidgetRectangle_id, Exec_SetAlphaCommand_iFrame);
		HashTable_Insert(&SetScaleCommand.commandHash, WidgetRectangle_id, Exec_SetScaleCommand_WidgetRectangle);
		HashTable_Insert(&GetScaleCommand.commandHash, WidgetRectangle_id, Exec_GetScaleCommand_WidgetRectangle);
		HashTable_Insert(&SetTextureCommand.commandHash, WidgetRectangle_id, Exec_SetTextureCommand_WidgetRectangle);
		HashTable_Insert(&SetControlFlagsCommand.commandHash, WidgetRectangle_id, Exec_SetControlFlagsCommand_WidgetRectangle);
		HashTable_Insert(&GetControlFlagsCommand.commandHash, WidgetRectangle_id, Exec_GetControlFlagsCommand_WidgetRectangle);
		HashTable_Insert(&SetAlignmentFlagsCommand.commandHash, WidgetRectangle_id, Exec_SetAlignmentFlagsCommand_WidgetRectangle);
		HashTable_Insert(&GetAlignmentFlagsCommand.commandHash, WidgetRectangle_id, Exec_GetAlignmentFlagsCommand_WidgetRectangle);
		HashTable_Insert(&SetDropShadowOffsetsCommand.commandHash, WidgetRectangle_id, Exec_SetDropShadowOffsetsCommand_WidgetRectangle);
		HashTable_Insert(&SetDropShadowColorCommand.commandHash, WidgetRectangle_id, Exec_SetDropShadowColorCommand_WidgetRectangle);
		HashTable_Insert(&GetBoundingRectangleCommand.commandHash, WidgetRectangle_id, Exec_GetBoundingRectangleCommand_WidgetRectangle);
		HashTable_Insert(&SetVertexColorsCommand.commandHash, WidgetRectangle_id, Exec_SetVertexColorsCommand_WidgetRectangle);
		HashTable_Insert(&SetRotationCommand.commandHash, WidgetRectangle_id, Exec_SetRotationCommand_WidgetRectangle);
		HashTable_Insert(&GetRotationCommand.commandHash, WidgetRectangle_id, Exec_GetRotationCommand_WidgetRectangle);
		HashTable_Insert(&SetPositionCommand.commandHash, WidgetHollowRectangle_id, Exec_SetPositionCommand_WidgetHollowRectangle);
		HashTable_Insert(&GetPositionCommand.commandHash, WidgetHollowRectangle_id, Exec_GetPositionCommand_WidgetHollowRectangle);
		HashTable_Insert(&SetColorCommand.commandHash, WidgetHollowRectangle_id, Exec_SetColorCommand_iFrame);
		HashTable_Insert(&SetAlphaCommand.commandHash, WidgetHollowRectangle_id, Exec_SetAlphaCommand_iFrame);
		HashTable_Insert(&SetScaleCommand.commandHash, WidgetHollowRectangle_id, Exec_SetScaleCommand_WidgetHollowRectangle);
		HashTable_Insert(&GetScaleCommand.commandHash, WidgetHollowRectangle_id, Exec_GetScaleCommand_WidgetHollowRectangle);
		HashTable_Insert(&SetControlFlagsCommand.commandHash, WidgetHollowRectangle_id, Exec_SetControlFlagsCommand_WidgetHollowRectangle);
		HashTable_Insert(&GetControlFlagsCommand.commandHash, WidgetHollowRectangle_id, Exec_GetControlFlagsCommand_WidgetHollowRectangle);
		HashTable_Insert(&SetAlignmentFlagsCommand.commandHash, WidgetHollowRectangle_id, Exec_SetAlignmentFlagsCommand_WidgetHollowRectangle);
		HashTable_Insert(&GetAlignmentFlagsCommand.commandHash, WidgetHollowRectangle_id, Exec_GetAlignmentFlagsCommand_WidgetHollowRectangle);
		HashTable_Insert(&SetDropShadowOffsetsCommand.commandHash, WidgetHollowRectangle_id, Exec_SetDropShadowOffsetsCommand_WidgetHollowRectangle);
		HashTable_Insert(&SetDropShadowColorCommand.commandHash, WidgetHollowRectangle_id, Exec_SetDropShadowColorCommand_WidgetHollowRectangle);
		HashTable_Insert(&GetBoundingRectangleCommand.commandHash, WidgetHollowRectangle_id, Exec_GetBoundingRectangleCommand_WidgetHollowRectangle);
		HashTable_Insert(&SetInsetsCommand.commandHash, WidgetHollowRectangle_id, Exec_SetInsetsCommand_WidgetHollowRectangle);
		HashTable_Insert(&SetPositionCommand.commandHash, Widget3d_id, Exec_SetPositionCommand_Widget3d);
		HashTable_Insert(&GetPositionCommand.commandHash, Widget3d_id, Exec_GetPositionCommand_Widget3d);
		HashTable_Insert(&SetColorCommand.commandHash, Widget3d_id, Exec_SetColorCommand_iFrame);
		HashTable_Insert(&SetAlphaCommand.commandHash, Widget3d_id, Exec_SetAlphaCommand_iFrame);
		HashTable_Insert(&SetScaleCommand.commandHash, Widget3d_id, Exec_SetScaleCommand_Widget3d);
		HashTable_Insert(&GetScaleCommand.commandHash, Widget3d_id, Exec_GetScaleCommand_Widget3d);
		HashTable_Insert(&SetDataSourceCommand.commandHash, Widget3d_id, Exec_SetDataSourceCommand_Widget3d);
		HashTable_Insert(&SetControlFlagsCommand.commandHash, Widget3d_id, Exec_SetControlFlagsCommand_Widget3d);
		HashTable_Insert(&GetControlFlagsCommand.commandHash, Widget3d_id, Exec_GetControlFlagsCommand_Widget3d);
		HashTable_Insert(&SetAlignmentFlagsCommand.commandHash, Widget3d_id, Exec_SetAlignmentFlagsCommand_Widget3d);
		HashTable_Insert(&GetAlignmentFlagsCommand.commandHash, Widget3d_id, Exec_GetAlignmentFlagsCommand_Widget3d);
		HashTable_Insert(&SetDropShadowOffsetsCommand.commandHash, Widget3d_id, Exec_SetDropShadowOffsetsCommand_Widget3d);
		HashTable_Insert(&SetDropShadowColorCommand.commandHash, Widget3d_id, Exec_SetDropShadowColorCommand_Widget3d);
		HashTable_Insert(&SetArtAnimationFrameCommand.commandHash, Widget3d_id, Exec_SetArtAnimationFrameCommand_Widget3d);
		HashTable_Insert(&GetBoundingRectangleCommand.commandHash, Widget3d_id, Exec_GetBoundingRectangleCommand_Widget3d);
		HashTable_Insert(&SetPositionCommand.commandHash, Widget3d_2D_id, Exec_SetPositionCommand_Widget3d_2D);
		HashTable_Insert(&GetPositionCommand.commandHash, Widget3d_2D_id, Exec_GetPositionCommand_Widget3d_2D);
		HashTable_Insert(&SetColorCommand.commandHash, Widget3d_2D_id, Exec_SetColorCommand_iFrame);
		HashTable_Insert(&SetAlphaCommand.commandHash, Widget3d_2D_id, Exec_SetAlphaCommand_iFrame);
		HashTable_Insert(&SetScaleCommand.commandHash, Widget3d_2D_id, Exec_SetScaleCommand_Widget3d_2D);
		HashTable_Insert(&GetScaleCommand.commandHash, Widget3d_2D_id, Exec_GetScaleCommand_Widget3d_2D);
		HashTable_Insert(&SetDataSourceCommand.commandHash, Widget3d_2D_id, Exec_SetDataSourceCommand_Widget3d_2D);
		HashTable_Insert(&SetControlFlagsCommand.commandHash, Widget3d_2D_id, Exec_SetControlFlagsCommand_Widget3d_2D);
		HashTable_Insert(&GetControlFlagsCommand.commandHash, Widget3d_2D_id, Exec_GetControlFlagsCommand_Widget3d_2D);
		HashTable_Insert(&SetAlignmentFlagsCommand.commandHash, Widget3d_2D_id, Exec_SetAlignmentFlagsCommand_Widget3d_2D);
		HashTable_Insert(&GetAlignmentFlagsCommand.commandHash, Widget3d_2D_id, Exec_GetAlignmentFlagsCommand_Widget3d_2D);
		HashTable_Insert(&SetDropShadowOffsetsCommand.commandHash, Widget3d_2D_id, Exec_SetDropShadowOffsetsCommand_Widget3d_2D);
		HashTable_Insert(&GetBoundingRectangleCommand.commandHash, Widget3d_2D_id, Exec_GetBoundingRectangleCommand_Widget3d_2D);
		HashTable_Insert(&SetArtAnimationFrameCommand.commandHash, Widget3d_2D_id, Exec_SetArtAnimationFrameCommand_Widget3d_2D);
		HashTable_Insert(&SetRotationCommand.commandHash, Widget3d_2D_id, Exec_SetRotationCommand_Widget3d_2D);
		HashTable_Insert(&SetBoundingRectangleCommand.commandHash, FrameContainer_id, Exec_SetBoundingRectangleCommand_FrameContainer);
		HashTable_Insert(&AddContainerFrameCommand.commandHash, FrameContainer_id, Exec_AddContainerFrameCommand_FrameContainer);
		HashTable_Insert(&SetPositionCommand.commandHash, FrameContainer_id, Exec_SetPositionCommand_iFrame);
		HashTable_Insert(&GetPositionCommand.commandHash, FrameContainer_id, Exec_GetPositionCommand_iFrame);
		HashTable_Insert(&SetColorCommand.commandHash, FrameContainer_id, Exec_SetColorCommand_iFrame);
		HashTable_Insert(&SetAlphaCommand.commandHash, FrameContainer_id, Exec_SetAlphaCommand_iFrame);
		HashTable_Insert(&RemoveAllContainerFramesCommand.commandHash, FrameContainer_id, Exec_RemoveAllContainerFramesCommand_FrameContainer);
		HashTable_Insert(&SetControlFlagsCommand.commandHash, FrameContainer_id, Exec_SetControlFlagsCommand_FrameContainer);
		HashTable_Insert(&GetControlFlagsCommand.commandHash, FrameContainer_id, Exec_GetControlFlagsCommand_FrameContainer);
		HashTable_Insert(&SetAlignmentFlagsCommand.commandHash, FrameContainer_id, Exec_SetAlignmentFlagsCommand_FrameContainer);
		HashTable_Insert(&GetAlignmentFlagsCommand.commandHash, FrameContainer_id, Exec_GetAlignmentFlagsCommand_FrameContainer);
		HashTable_Insert(&SetDropShadowOffsetsCommand.commandHash, FrameContainer_id, Exec_SetDropShadowOffsetsCommand_FrameContainer);
		HashTable_Insert(&SetScaleCommand.commandHash, FrameContainer_id, Exec_SetScaleCommand_FrameContainer);
		HashTable_Insert(&GetScaleCommand.commandHash, FrameContainer_id, Exec_GetScaleCommand_FrameContainer);
	}
	return 1;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00507948,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(SafeDownCast_FrameContainer_) FrameContainer *SafeDownCast(iObject *p)
{
	if (p != 0 && p->__vtable->IsATypeOf(p, FrameContainer_id))
		return (FrameContainer *)p;
	return 0;
}

GAME_SECTION(Find___dupe3) FUNC_2FLOAT *HashTable_Find(HashTable<FUNC_2FLOAT, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_2FLOAT *vacated;

	i = 0;
	vacated = (FUNC_2FLOAT *)&HashTable_FUNC_2FLOAT_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_2FLOAT *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe4) FUNC_2RFLOAT *HashTable_Find(HashTable<FUNC_2RFLOAT, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_2RFLOAT *vacated;

	i = 0;
	vacated = (FUNC_2RFLOAT *)&HashTable_FUNC_2RFLOAT_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_2RFLOAT *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe5) FUNC_2FLOAT *HashTable_Find(HashTable<FUNC_2FLOAT, 3> *table, HANDLE_ID key)
{
	int i;
	unsigned int step;
	unsigned int size;
	FUNC_2FLOAT *vacated;

	i = 0;
	size = 3;
	vacated = (FUNC_2FLOAT *)&HashTable_FUNC_2FLOAT_3_vacated_sentinel;
	step = 0;
	for (; i < 3; i++) {
		unsigned int index = (step + key % size) % size;
		FUNC_2FLOAT *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		step += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe6) FUNC_1UINT *HashTable_Find(HashTable<FUNC_1UINT, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_1UINT *vacated;

	i = 0;
	vacated = (FUNC_1UINT *)&HashTable_FUNC_1UINT_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_1UINT *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe7) FUNC_1FLOAT *HashTable_Find(HashTable<FUNC_1FLOAT, 3> *table, HANDLE_ID key)
{
	int i;
	unsigned int step;
	unsigned int size;
	FUNC_1FLOAT *vacated;

	i = 0;
	size = 3;
	vacated = (FUNC_1FLOAT *)&HashTable_FUNC_1FLOAT_3_vacated_sentinel;
	step = 0;
	for (; i < 3; i++) {
		unsigned int index = (step + key % size) % size;
		FUNC_1FLOAT *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		step += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe8) FUNC_1FLOAT *HashTable_Find(HashTable<FUNC_1FLOAT, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_1FLOAT *vacated;

	i = 0;
	vacated = (FUNC_1FLOAT *)&HashTable_FUNC_1FLOAT_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_1FLOAT *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe9) FUNC_1RFLOAT *HashTable_Find(HashTable<FUNC_1RFLOAT, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_1RFLOAT *vacated;

	i = 0;
	vacated = (FUNC_1RFLOAT *)&HashTable_FUNC_1RFLOAT_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_1RFLOAT *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe10) FUNC_2UINT *HashTable_Find(HashTable<FUNC_2UINT, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_2UINT *vacated;

	i = 0;
	vacated = (FUNC_2UINT *)&HashTable_FUNC_2UINT_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_2UINT *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe11) FUNC_1UINTBOOL *HashTable_Find(HashTable<FUNC_1UINTBOOL, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_1UINTBOOL *vacated;

	i = 0;
	vacated = (FUNC_1UINTBOOL *)&HashTable_FUNC_1UINTBOOL_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_1UINTBOOL *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe12) FUNC_2RUINT *HashTable_Find(HashTable<FUNC_2RUINT, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_2RUINT *vacated;

	i = 0;
	vacated = (FUNC_2RUINT *)&HashTable_FUNC_2RUINT_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_2RUINT *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe13) FUNC_4RFLOAT *HashTable_Find(HashTable<FUNC_4RFLOAT, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_4RFLOAT *vacated;

	i = 0;
	vacated = (FUNC_4RFLOAT *)&HashTable_FUNC_4RFLOAT_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_4RFLOAT *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe14) FUNC_1PCHAR *HashTable_Find(HashTable<FUNC_1PCHAR, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_1PCHAR *vacated;

	i = 0;
	vacated = (FUNC_1PCHAR *)&HashTable_FUNC_1PCHAR_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_1PCHAR *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe15) FUNC_1PP2S1UINT *HashTable_Find(HashTable<FUNC_1PP2S1UINT, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_1PP2S1UINT *vacated;

	i = 0;
	vacated = (FUNC_1PP2S1UINT *)&HashTable_FUNC_1PP2S1UINT_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_1PP2S1UINT *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe16) FUNC_1UINT *HashTable_Find(HashTable<FUNC_1UINT, 3> *table, HANDLE_ID key)
{
	int i;
	unsigned int step;
	unsigned int size;
	FUNC_1UINT *vacated;

	i = 0;
	size = 3;
	vacated = (FUNC_1UINT *)&HashTable_FUNC_1UINT_3_vacated_sentinel;
	step = 0;
	for (; i < 3; i++) {
		unsigned int index = (step + key % size) % size;
		FUNC_1UINT *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		step += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe17) FUNC_4ARGB *HashTable_Find(HashTable<FUNC_4ARGB, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_4ARGB *vacated;

	i = 0;
	vacated = (FUNC_4ARGB *)&HashTable_FUNC_4ARGB_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_4ARGB *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe18) FUNC_PVOID1UINT *HashTable_Find(HashTable<FUNC_PVOID1UINT, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_PVOID1UINT *vacated;

	i = 0;
	vacated = (FUNC_PVOID1UINT *)&HashTable_FUNC_PVOID1UINT_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_PVOID1UINT *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe19) FUNC_4FLOAT *HashTable_Find(HashTable<FUNC_4FLOAT, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_4FLOAT *vacated;

	i = 0;
	vacated = (FUNC_4FLOAT *)&HashTable_FUNC_4FLOAT_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_4FLOAT *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Find___dupe20) FUNC_VOID *HashTable_Find(HashTable<FUNC_VOID, 8> *table, HANDLE_ID key)
{
	int i;
	unsigned int slot;
	FUNC_VOID *vacated;

	i = 0;
	vacated = (FUNC_VOID *)&HashTable_FUNC_VOID_8_vacated_sentinel;
	slot = key & 7;
	for (; i < 8; i++) {
		unsigned int index = slot & 7;
		FUNC_VOID *value = table->m_data[index].m_value;
		if (value == 0)
			return 0;
		if (table->m_data[index].m_key == key && value != vacated)
			return value;
		slot += 0x13D573;
	}
	return 0;
}

GAME_SECTION(Create_Widget3d_2D_) bool Create_Widget3d_2D(HANDLE_ID handleId)
{
	bool result = 0;
	Engine *engine;
	iHeap *heap;
	EngineData *data;
	Canvas *canvas;
	unsigned int size;
	void *block;
	Widget3d_2D *object;

	engine = Facade_GetEngine();
	data = engine->mp_data;
	canvas = data != 0 ? data->mp_Canvases[data->m_current_canvas] : 0;
	SetFacadeSize(0x50);
	size = GetFacadeSize();
	if (canvas != 0 && !IsObjectIdInUse(canvas, handleId)) {
		heap = GetHeap(Facade_GetEngine(), HEAP_WIDGET);
		block = heap->__vtable->Allocate(heap, size);
		if (block != 0) {
			object = Widget3d_2D_Widget3d_2D((Widget3d_2D *)operator_new(0x50, block));
			result = AddObject(canvas, object, handleId) != 0;
			if (!result) {
				object->__vtable->Destroy(object, 2);
				heap = GetHeap(Facade_GetEngine(), HEAP_WIDGET);
				heap->__vtable->Free(heap, block);
			}
		}
	}
	return result;
}

GAME_SECTION(Exec_SetPositionCommand_iFrame_) bool Exec_SetPositionCommand_iFrame(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, iFrame_id)) {
		((iFrame *)object)->Position.m_x = x;
		((iFrame *)object)->Position.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe3) bool HashTable_Insert(HashTable<FUNC_2FLOAT, 8> *table, HANDLE_ID key, FUNC_2FLOAT *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_2FLOAT **values = &table->m_data[0].m_value;
		FUNC_2FLOAT *deleted = (FUNC_2FLOAT *)&HashTable_FUNC_2FLOAT_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_2FLOAT **cell = (FUNC_2FLOAT **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_GetPositionCommand_iFrame_) bool Exec_GetPositionCommand_iFrame(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, iFrame_id)) {
		x = ((iFrame *)object)->Position.m_x;
		y = ((iFrame *)object)->Position.m_y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe4) bool HashTable_Insert(HashTable<FUNC_2RFLOAT, 8> *table, HANDLE_ID key, FUNC_2RFLOAT *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_2RFLOAT **values = &table->m_data[0].m_value;
		FUNC_2RFLOAT *deleted = (FUNC_2RFLOAT *)&HashTable_FUNC_2RFLOAT_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_2RFLOAT **cell = (FUNC_2RFLOAT **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_SetScaleCommand_iFrame_) bool Exec_SetScaleCommand_iFrame(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, iFrame_id)) {
		((iFrame *)object)->Scale.m_x = x;
		((iFrame *)object)->Scale.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetScaleCommand_iFrame_) bool Exec_GetScaleCommand_iFrame(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, iFrame_id)) {
		x = ((iFrame *)object)->Scale.m_x;
		y = ((iFrame *)object)->Scale.m_y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetRotationCommand_iFrame_) bool Exec_SetRotationCommand_iFrame(iObject *object, float theta_radians)
{
	if (object->__vtable->IsATypeOf(object, iFrame_id)) {
		((iFrame *)object)->m_rotation.m_t = theta_radians;
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe5) bool HashTable_Insert(HashTable<FUNC_1FLOAT, 8> *table, HANDLE_ID key, FUNC_1FLOAT *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_1FLOAT **values = &table->m_data[0].m_value;
		FUNC_1FLOAT *deleted = (FUNC_1FLOAT *)&HashTable_FUNC_1FLOAT_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_1FLOAT **cell = (FUNC_1FLOAT **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_GetRotationCommand_iFrame_) bool Exec_GetRotationCommand_iFrame(iObject *object, float &theta_radians)
{
	if (object->__vtable->IsATypeOf(object, iFrame_id)) {
		theta_radians = ((iFrame *)object)->m_rotation.m_t;
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe6) bool HashTable_Insert(HashTable<FUNC_1RFLOAT, 8> *table, HANDLE_ID key, FUNC_1RFLOAT *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_1RFLOAT **values = &table->m_data[0].m_value;
		FUNC_1RFLOAT *deleted = (FUNC_1RFLOAT *)&HashTable_FUNC_1RFLOAT_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_1RFLOAT **cell = (FUNC_1RFLOAT **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_SetColorCommand_iFrame_) bool Exec_SetColorCommand_iFrame(iObject *object, unsigned int color)
{
	if (object->__vtable->IsATypeOf(object, iFrame_id)) {
		((iFrame *)object)->m_color.m_argb = color;
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe7) bool HashTable_Insert(HashTable<FUNC_1UINT, 8> *table, HANDLE_ID key, FUNC_1UINT *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_1UINT **values = &table->m_data[0].m_value;
		FUNC_1UINT *deleted = (FUNC_1UINT *)&HashTable_FUNC_1UINT_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_1UINT **cell = (FUNC_1UINT **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_SetAlphaCommand_iFrame_) bool Exec_SetAlphaCommand_iFrame(iObject *object, float alpha)
{
	if (object->__vtable->IsATypeOf(object, iFrame_id)) {
		((iFrame *)object)->Alpha.m_t = alpha;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetPositionCommand_WidgetText_) bool Exec_SetPositionCommand_WidgetText(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, WidgetText_id)) {
		((WidgetText *)object)->Position.m_x = x;
		((WidgetText *)object)->Position.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetPositionCommand_WidgetText_) bool Exec_GetPositionCommand_WidgetText(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, WidgetText_id)) {
		x = ((WidgetText *)object)->Position.m_x;
		y = ((WidgetText *)object)->Position.m_y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetTextCommand_WidgetText_) bool Exec_SetTextCommand_WidgetText(iObject *object, char * pChar)
{
	if (object->__vtable->IsATypeOf(object, WidgetText_id)) {
		((WidgetText *)object)->pExternalStringMemory = pChar;
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe8) bool HashTable_Insert(HashTable<FUNC_1PCHAR, 8> *table, HANDLE_ID key, FUNC_1PCHAR *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_1PCHAR **values = &table->m_data[0].m_value;
		FUNC_1PCHAR *deleted = (FUNC_1PCHAR *)&HashTable_FUNC_1PCHAR_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_1PCHAR **cell = (FUNC_1PCHAR **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_SetScaleCommand_WidgetText_) bool Exec_SetScaleCommand_WidgetText(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, WidgetText_id)) {
		((WidgetText *)object)->Scale.m_x = x;
		((WidgetText *)object)->Scale.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetScaleCommand_WidgetText_) bool Exec_GetScaleCommand_WidgetText(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, WidgetText_id)) {
		x = ((WidgetText *)object)->Scale.m_x;
		y = ((WidgetText *)object)->Scale.m_y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetControlFlagsCommand_WidgetText_) bool Exec_SetControlFlagsCommand_WidgetText(iObject *object, unsigned int whichFlags, unsigned int value)
{
	if (object->__vtable->IsATypeOf(object, WidgetText_id)) {
		if (value != 0)
			((iFrame *)object)->mControlFlags |= whichFlags;
		else
			((iFrame *)object)->mControlFlags &= ~whichFlags;
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe9) bool HashTable_Insert(HashTable<FUNC_2UINT, 8> *table, HANDLE_ID key, FUNC_2UINT *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_2UINT **values = &table->m_data[0].m_value;
		FUNC_2UINT *deleted = (FUNC_2UINT *)&HashTable_FUNC_2UINT_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_2UINT **cell = (FUNC_2UINT **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_GetControlFlagsCommand_WidgetText_) bool Exec_GetControlFlagsCommand_WidgetText(iObject *object, unsigned int valueToQuery, unsigned char &clientResult)
{
	if (object->__vtable->IsATypeOf(object, WidgetText_id)) {
		clientResult = (((iFrame *)object)->mControlFlags & valueToQuery) != 0;
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe10) bool HashTable_Insert(HashTable<FUNC_1UINTBOOL, 8> *table, HANDLE_ID key, FUNC_1UINTBOOL *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_1UINTBOOL **values = &table->m_data[0].m_value;
		FUNC_1UINTBOOL *deleted = (FUNC_1UINTBOOL *)&HashTable_FUNC_1UINTBOOL_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_1UINTBOOL **cell = (FUNC_1UINTBOOL **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_SetAlignmentFlagsCommand_WidgetText_) bool Exec_SetAlignmentFlagsCommand_WidgetText(iObject *object, unsigned int xAlign, unsigned int yAlign)
{
	if (object->__vtable->IsATypeOf(object, WidgetText_id)) {
		iFrame_SetAlignmentFlag((iFrame *)object, xAlign, yAlign);
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetAlignmentFlagsCommand_WidgetText_) bool Exec_GetAlignmentFlagsCommand_WidgetText(iObject *object, unsigned int &x_align, unsigned int &y_align)
{
	if (object->__vtable->IsATypeOf(object, WidgetText_id)) {
		x_align = (((iFrame *)object)->mControlFlags >> 9) & 3;
		y_align = (((iFrame *)object)->mControlFlags >> 11) & 3;
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe11) bool HashTable_Insert(HashTable<FUNC_2RUINT, 8> *table, HANDLE_ID key, FUNC_2RUINT *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_2RUINT **values = &table->m_data[0].m_value;
		FUNC_2RUINT *deleted = (FUNC_2RUINT *)&HashTable_FUNC_2RUINT_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_2RUINT **cell = (FUNC_2RUINT **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_SetDropShadowOffsetsCommand_WidgetText_) bool Exec_SetDropShadowOffsetsCommand_WidgetText(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, WidgetText_id)) {
		((WidgetText *)object)->m_dropshadow_offset.m_x = x;
		((WidgetText *)object)->m_dropshadow_offset.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetDropShadowColorCommand_WidgetText_) bool Exec_SetDropShadowColorCommand_WidgetText(iObject *object, unsigned int iColor)
{
	if (object->__vtable->IsATypeOf(object, WidgetText_id)) {
		((iFrame *)object)->m_dropshadow_color.m_argb = iColor;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetBoundingRectangleCommand__H1Z10WidgetText_P7iObjectRfN31_b) bool Exec_GetBoundingRectangleCommand_WidgetText(iObject *object, float &left, float &top, float &right, float &bottom)
{
	BoundingRectangle parent, out;
	if (object->__vtable->IsATypeOf(object, WidgetText_id)) {
		Facade_InitRect(&parent);
		Facade_InitRect(&out);
		((iFrameVtable *)object->__vtable)->GetBoundingRectangle((iFrame *)object, parent, out, 1);
		left = out.m_left;
		top = out.m_top;
		right = out.m_right;
		bottom = out.m_bottom;
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe12) bool HashTable_Insert(HashTable<FUNC_4RFLOAT, 8> *table, HANDLE_ID key, FUNC_4RFLOAT *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_4RFLOAT **values = &table->m_data[0].m_value;
		FUNC_4RFLOAT *deleted = (FUNC_4RFLOAT *)&HashTable_FUNC_4RFLOAT_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_4RFLOAT **cell = (FUNC_4RFLOAT **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_SetFontCommand_WidgetText_) bool Exec_SetFontCommand_WidgetText(iObject *object, unsigned int arg1)
{
	if (object->__vtable->IsATypeOf(object, WidgetText_id)) {
		((WidgetText *)object)->font_text = arg1;
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe13) bool HashTable_Insert(HashTable<FUNC_1UINT, 3> *table, HANDLE_ID key, FUNC_1UINT *p)
{
	if (table->m_current_number_of_entries < 3 && !HashTable_Find(table, key)) {
		int i = 0;
		unsigned int size = 3;
		FUNC_1UINT **values = &table->m_data[0].m_value;
		FUNC_1UINT *deleted = (FUNC_1UINT *)&HashTable_FUNC_1UINT_3_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int step = 0;
		for (; i < 3; i++, step += 0x13D573) {
			unsigned int offset = ((step + key % size) % size) << 3;
			FUNC_1UINT **cell = (FUNC_1UINT **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_SetPositionCommand_WidgetTextArea_) bool Exec_SetPositionCommand_WidgetTextArea(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		((WidgetTextArea *)object)->Position.m_x = x;
		((WidgetTextArea *)object)->Position.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetPositionCommand_WidgetTextArea_) bool Exec_GetPositionCommand_WidgetTextArea(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		x = ((WidgetTextArea *)object)->Position.m_x;
		y = ((WidgetTextArea *)object)->Position.m_y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetTextCommand_WidgetTextArea_) bool Exec_SetTextCommand_WidgetTextArea(iObject *object, char * pChar)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		WidgetTextArea_SetText((WidgetTextArea *)object, pChar);
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetListTextCommand_WidgetTextArea_) bool Exec_SetListTextCommand_WidgetTextArea(iObject *object, char **pChar, short int cnt, short int selectedIdx, unsigned int selectedClr)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		WidgetTextArea_SetListText((WidgetTextArea *)object, pChar, cnt, selectedIdx, selectedClr);
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe14) bool HashTable_Insert(HashTable<FUNC_1PP2S1UINT, 8> *table, HANDLE_ID key, FUNC_1PP2S1UINT *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_1PP2S1UINT **values = &table->m_data[0].m_value;
		FUNC_1PP2S1UINT *deleted = (FUNC_1PP2S1UINT *)&HashTable_FUNC_1PP2S1UINT_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_1PP2S1UINT **cell = (FUNC_1PP2S1UINT **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_SetScaleCommand_WidgetTextArea_) bool Exec_SetScaleCommand_WidgetTextArea(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		((WidgetTextArea *)object)->Scale.m_x = x;
		((WidgetTextArea *)object)->Scale.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetScaleCommand_WidgetTextArea_) bool Exec_GetScaleCommand_WidgetTextArea(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		x = ((WidgetTextArea *)object)->Scale.m_x;
		y = ((WidgetTextArea *)object)->Scale.m_y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetTextSizesCommand_WidgetTextArea_) bool Exec_GetTextSizesCommand_WidgetTextArea(iObject *object, float &w, float &h)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		WidgetTextArea_GetTextSizes((WidgetTextArea *)object, &w, &h);
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetControlFlagsCommand_WidgetTextArea_) bool Exec_SetControlFlagsCommand_WidgetTextArea(iObject *object, unsigned int whichFlags, unsigned int value)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		if (value != 0)
			((iFrame *)object)->mControlFlags |= whichFlags;
		else
			((iFrame *)object)->mControlFlags &= ~whichFlags;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetControlFlagsCommand_WidgetTextArea_) bool Exec_GetControlFlagsCommand_WidgetTextArea(iObject *object, unsigned int valueToQuery, unsigned char &clientResult)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		clientResult = (((iFrame *)object)->mControlFlags & valueToQuery) != 0;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetAlignmentFlagsCommand_WidgetTextArea_) bool Exec_SetAlignmentFlagsCommand_WidgetTextArea(iObject *object, unsigned int xAlign, unsigned int yAlign)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		iFrame_SetAlignmentFlag((iFrame *)object, xAlign, yAlign);
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetAlignmentFlagsCommand_WidgetTextArea_) bool Exec_GetAlignmentFlagsCommand_WidgetTextArea(iObject *object, unsigned int &x_align, unsigned int &y_align)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		x_align = (((iFrame *)object)->mControlFlags >> 9) & 3;
		y_align = (((iFrame *)object)->mControlFlags >> 11) & 3;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetDropShadowOffsetsCommand_WidgetTextArea_) bool Exec_SetDropShadowOffsetsCommand_WidgetTextArea(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		((WidgetTextArea *)object)->m_dropshadow_offset.m_x = x;
		((WidgetTextArea *)object)->m_dropshadow_offset.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetDropShadowColorCommand_WidgetTextArea_) bool Exec_SetDropShadowColorCommand_WidgetTextArea(iObject *object, unsigned int iColor)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		((iFrame *)object)->m_dropshadow_color.m_argb = iColor;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetBoundingRectangleCommand__H1Z14WidgetTextArea_P7iObjectRfN31_b) bool Exec_GetBoundingRectangleCommand_WidgetTextArea(iObject *object, float &left, float &top, float &right, float &bottom)
{
	BoundingRectangle parent, out;
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		Facade_InitRect(&parent);
		Facade_InitRect(&out);
		((iFrameVtable *)object->__vtable)->GetBoundingRectangle((iFrame *)object, parent, out, 1);
		left = out.m_left;
		top = out.m_top;
		right = out.m_right;
		bottom = out.m_bottom;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetTextScrollCommand_WidgetTextArea_) bool Exec_SetTextScrollCommand_WidgetTextArea(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		WidgetTextArea_SetTextScroll((WidgetTextArea *)object, x, y, 1);
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe15) bool HashTable_Insert(HashTable<FUNC_2FLOAT, 3> *table, HANDLE_ID key, FUNC_2FLOAT *p)
{
	if (table->m_current_number_of_entries < 3 && !HashTable_Find(table, key)) {
		int i = 0;
		unsigned int size = 3;
		FUNC_2FLOAT **values = &table->m_data[0].m_value;
		FUNC_2FLOAT *deleted = (FUNC_2FLOAT *)&HashTable_FUNC_2FLOAT_3_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int step = 0;
		for (; i < 3; i++, step += 0x13D573) {
			unsigned int offset = ((step + key % size) % size) << 3;
			FUNC_2FLOAT **cell = (FUNC_2FLOAT **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_SetTextScaleCommand_WidgetTextArea_) bool Exec_SetTextScaleCommand_WidgetTextArea(iObject *object, float textScale)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		WidgetTextArea_SetTextScale((WidgetTextArea *)object, textScale);
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe16) bool HashTable_Insert(HashTable<FUNC_1FLOAT, 3> *table, HANDLE_ID key, FUNC_1FLOAT *p)
{
	if (table->m_current_number_of_entries < 3 && !HashTable_Find(table, key)) {
		int i = 0;
		unsigned int size = 3;
		FUNC_1FLOAT **values = &table->m_data[0].m_value;
		FUNC_1FLOAT *deleted = (FUNC_1FLOAT *)&HashTable_FUNC_1FLOAT_3_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int step = 0;
		for (; i < 3; i++, step += 0x13D573) {
			unsigned int offset = ((step + key % size) % size) << 3;
			FUNC_1FLOAT **cell = (FUNC_1FLOAT **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_SetLineSpacingCommand_WidgetTextArea_) bool Exec_SetLineSpacingCommand_WidgetTextArea(iObject *object, float spacing)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		WidgetTextArea_SetLineSpacing((WidgetTextArea *)object, spacing);
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetTextScrollXYCommand_WidgetTextArea_) bool Exec_SetTextScrollXYCommand_WidgetTextArea(iObject *object, float arg1, float arg2)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		WidgetTextArea_SetTextScroll((WidgetTextArea *)object, arg1, arg2, 1);
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetLineSpacingCommand_WidgetTextArea_) bool Exec_GetLineSpacingCommand_WidgetTextArea(iObject *object, float &arg1)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		WidgetTextArea_GetLineSpacing((WidgetTextArea *)object, &arg1);
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetSelectedLinePositionCommand_WidgetTextArea_) bool Exec_GetSelectedLinePositionCommand_WidgetTextArea(iObject *object, float &arg1, float &arg2)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		WidgetTextArea_GetSelectedLinePosition((WidgetTextArea *)object, &arg1, &arg2);
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetFontCommand_WidgetTextArea_) bool Exec_SetFontCommand_WidgetTextArea(iObject *object, unsigned int arg1)
{
	if (object->__vtable->IsATypeOf(object, WidgetTextArea_id)) {
		WidgetTextArea_SetFont((WidgetTextArea *)object, arg1);
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetPositionCommand_WidgetRectangle_) bool Exec_SetPositionCommand_WidgetRectangle(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		((WidgetRectangle *)object)->Position.m_x = x;
		((WidgetRectangle *)object)->Position.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetPositionCommand_WidgetRectangle_) bool Exec_GetPositionCommand_WidgetRectangle(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		x = ((WidgetRectangle *)object)->Position.m_x;
		y = ((WidgetRectangle *)object)->Position.m_y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetScaleCommand_WidgetRectangle_) bool Exec_SetScaleCommand_WidgetRectangle(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		((WidgetRectangle *)object)->Scale.m_x = x;
		((WidgetRectangle *)object)->Scale.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetScaleCommand_WidgetRectangle_) bool Exec_GetScaleCommand_WidgetRectangle(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		x = ((WidgetRectangle *)object)->Scale.m_x;
		y = ((WidgetRectangle *)object)->Scale.m_y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetTextureCommand_WidgetRectangle_) bool Exec_SetTextureCommand_WidgetRectangle(iObject *object, unsigned int arg1)
{
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		WidgetRectangle_SetTexture((WidgetRectangle *)object, arg1);
		((WidgetRectangle *)object)->m_frame = 0;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetControlFlagsCommand_WidgetRectangle_) bool Exec_SetControlFlagsCommand_WidgetRectangle(iObject *object, unsigned int whichFlags, unsigned int value)
{
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		if (value != 0)
			((iFrame *)object)->mControlFlags |= whichFlags;
		else
			((iFrame *)object)->mControlFlags &= ~whichFlags;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetControlFlagsCommand_WidgetRectangle_) bool Exec_GetControlFlagsCommand_WidgetRectangle(iObject *object, unsigned int valueToQuery, unsigned char &clientResult)
{
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		clientResult = (((iFrame *)object)->mControlFlags & valueToQuery) != 0;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetAlignmentFlagsCommand_WidgetRectangle_) bool Exec_SetAlignmentFlagsCommand_WidgetRectangle(iObject *object, unsigned int xAlign, unsigned int yAlign)
{
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		iFrame_SetAlignmentFlag((iFrame *)object, xAlign, yAlign);
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetAlignmentFlagsCommand_WidgetRectangle_) bool Exec_GetAlignmentFlagsCommand_WidgetRectangle(iObject *object, unsigned int &x_align, unsigned int &y_align)
{
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		x_align = (((iFrame *)object)->mControlFlags >> 9) & 3;
		y_align = (((iFrame *)object)->mControlFlags >> 11) & 3;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetDropShadowOffsetsCommand_WidgetRectangle_) bool Exec_SetDropShadowOffsetsCommand_WidgetRectangle(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		((WidgetRectangle *)object)->m_dropshadow_offset.m_x = x;
		((WidgetRectangle *)object)->m_dropshadow_offset.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetDropShadowColorCommand_WidgetRectangle_) bool Exec_SetDropShadowColorCommand_WidgetRectangle(iObject *object, unsigned int iColor)
{
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		((iFrame *)object)->m_dropshadow_color.m_argb = iColor;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetBoundingRectangleCommand__H1Z15WidgetRectangle_P7iObjectRfN31_b) bool Exec_GetBoundingRectangleCommand_WidgetRectangle(iObject *object, float &left, float &top, float &right, float &bottom)
{
	BoundingRectangle parent, out;
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		Facade_InitRect(&parent);
		Facade_InitRect(&out);
		((iFrameVtable *)object->__vtable)->GetBoundingRectangle((iFrame *)object, parent, out, 1);
		left = out.m_left;
		top = out.m_top;
		right = out.m_right;
		bottom = out.m_bottom;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetVertexColorsCommand_WidgetRectangle_) bool Exec_SetVertexColorsCommand_WidgetRectangle(iObject *object, unsigned int topleft, unsigned int topright, unsigned int botleft, unsigned int botright)
{
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		WidgetRectangle_SetVertexColors((WidgetRectangle *)object, topleft, topright, botleft, botright);
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe17) bool HashTable_Insert(HashTable<FUNC_4ARGB, 8> *table, HANDLE_ID key, FUNC_4ARGB *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_4ARGB **values = &table->m_data[0].m_value;
		FUNC_4ARGB *deleted = (FUNC_4ARGB *)&HashTable_FUNC_4ARGB_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_4ARGB **cell = (FUNC_4ARGB **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_SetRotationCommand_WidgetRectangle_) bool Exec_SetRotationCommand_WidgetRectangle(iObject *object, float theta_radians)
{
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		((iFrame *)object)->m_rotation.m_t = theta_radians;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetRotationCommand_WidgetRectangle_) bool Exec_GetRotationCommand_WidgetRectangle(iObject *object, float &theta_radians)
{
	if (object->__vtable->IsATypeOf(object, WidgetRectangle_id)) {
		theta_radians = ((iFrame *)object)->m_rotation.m_t;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetPositionCommand_WidgetHollowRectangle_) bool Exec_SetPositionCommand_WidgetHollowRectangle(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, WidgetHollowRectangle_id)) {
		((WidgetHollowRectangle *)object)->Position.m_x = x;
		((WidgetHollowRectangle *)object)->Position.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetPositionCommand_WidgetHollowRectangle_) bool Exec_GetPositionCommand_WidgetHollowRectangle(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, WidgetHollowRectangle_id)) {
		x = ((WidgetHollowRectangle *)object)->Position.m_x;
		y = ((WidgetHollowRectangle *)object)->Position.m_y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetScaleCommand_WidgetHollowRectangle_) bool Exec_SetScaleCommand_WidgetHollowRectangle(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, WidgetHollowRectangle_id)) {
		((WidgetHollowRectangle *)object)->Scale.m_x = x;
		((WidgetHollowRectangle *)object)->Scale.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetScaleCommand_WidgetHollowRectangle_) bool Exec_GetScaleCommand_WidgetHollowRectangle(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, WidgetHollowRectangle_id)) {
		x = ((WidgetHollowRectangle *)object)->Scale.m_x;
		y = ((WidgetHollowRectangle *)object)->Scale.m_y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetControlFlagsCommand_WidgetHollowRectangle_) bool Exec_SetControlFlagsCommand_WidgetHollowRectangle(iObject *object, unsigned int whichFlags, unsigned int value)
{
	if (object->__vtable->IsATypeOf(object, WidgetHollowRectangle_id)) {
		if (value != 0)
			((iFrame *)object)->mControlFlags |= whichFlags;
		else
			((iFrame *)object)->mControlFlags &= ~whichFlags;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetControlFlagsCommand_WidgetHollowRectangle_) bool Exec_GetControlFlagsCommand_WidgetHollowRectangle(iObject *object, unsigned int valueToQuery, unsigned char &clientResult)
{
	if (object->__vtable->IsATypeOf(object, WidgetHollowRectangle_id)) {
		clientResult = (((iFrame *)object)->mControlFlags & valueToQuery) != 0;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetAlignmentFlagsCommand_WidgetHollowRectangle_) bool Exec_SetAlignmentFlagsCommand_WidgetHollowRectangle(iObject *object, unsigned int xAlign, unsigned int yAlign)
{
	if (object->__vtable->IsATypeOf(object, WidgetHollowRectangle_id)) {
		iFrame_SetAlignmentFlag((iFrame *)object, xAlign, yAlign);
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetAlignmentFlagsCommand_WidgetHollowRectangle_) bool Exec_GetAlignmentFlagsCommand_WidgetHollowRectangle(iObject *object, unsigned int &x_align, unsigned int &y_align)
{
	if (object->__vtable->IsATypeOf(object, WidgetHollowRectangle_id)) {
		x_align = (((iFrame *)object)->mControlFlags >> 9) & 3;
		y_align = (((iFrame *)object)->mControlFlags >> 11) & 3;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetDropShadowOffsetsCommand_WidgetHollowRectangle_) bool Exec_SetDropShadowOffsetsCommand_WidgetHollowRectangle(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, WidgetHollowRectangle_id)) {
		((WidgetHollowRectangle *)object)->m_dropshadow_offset.m_x = x;
		((WidgetHollowRectangle *)object)->m_dropshadow_offset.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetDropShadowColorCommand_WidgetHollowRectangle_) bool Exec_SetDropShadowColorCommand_WidgetHollowRectangle(iObject *object, unsigned int iColor)
{
	if (object->__vtable->IsATypeOf(object, WidgetHollowRectangle_id)) {
		((iFrame *)object)->m_dropshadow_color.m_argb = iColor;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetBoundingRectangleCommand__H1Z21WidgetHollowRectangle_P7iObjectRfN31_b) bool Exec_GetBoundingRectangleCommand_WidgetHollowRectangle(iObject *object, float &left, float &top, float &right, float &bottom)
{
	BoundingRectangle parent, out;
	if (object->__vtable->IsATypeOf(object, WidgetHollowRectangle_id)) {
		Facade_InitRect(&parent);
		Facade_InitRect(&out);
		((iFrameVtable *)object->__vtable)->GetBoundingRectangle((iFrame *)object, parent, out, 1);
		left = out.m_left;
		top = out.m_top;
		right = out.m_right;
		bottom = out.m_bottom;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetInsetsCommand_WidgetHollowRectangle_) bool Exec_SetInsetsCommand_WidgetHollowRectangle(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, WidgetHollowRectangle_id)) {
		((WidgetHollowRectangle *)object)->m_insetsxy.m_x = x;
		((WidgetHollowRectangle *)object)->m_insetsxy.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetPositionCommand_Widget3d_) bool Exec_SetPositionCommand_Widget3d(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_id)) {
		((Widget3d *)object)->Position.m_x = x;
		((Widget3d *)object)->Position.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetPositionCommand_Widget3d_) bool Exec_GetPositionCommand_Widget3d(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_id)) {
		x = ((Widget3d *)object)->Position.m_x;
		y = ((Widget3d *)object)->Position.m_y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetScaleCommand_Widget3d_) bool Exec_SetScaleCommand_Widget3d(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_id)) {
		((Widget3d *)object)->Scale.m_x = x;
		((Widget3d *)object)->Scale.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetScaleCommand_Widget3d_) bool Exec_GetScaleCommand_Widget3d(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_id)) {
		x = ((Widget3d *)object)->Scale.m_x;
		y = ((Widget3d *)object)->Scale.m_y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetDataSourceCommand_Widget3d_) bool Exec_SetDataSourceCommand_Widget3d(iObject *object, void *pData, unsigned int dataId)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_id)) {
		((Widget3d *)object)->m_widget_data_source = pData;
		((Widget3d *)object)->m_widget_id = dataId;
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe18) bool HashTable_Insert(HashTable<FUNC_PVOID1UINT, 8> *table, HANDLE_ID key, FUNC_PVOID1UINT *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_PVOID1UINT **values = &table->m_data[0].m_value;
		FUNC_PVOID1UINT *deleted = (FUNC_PVOID1UINT *)&HashTable_FUNC_PVOID1UINT_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_PVOID1UINT **cell = (FUNC_PVOID1UINT **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_SetControlFlagsCommand_Widget3d_) bool Exec_SetControlFlagsCommand_Widget3d(iObject *object, unsigned int whichFlags, unsigned int value)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_id)) {
		if (value != 0)
			((iFrame *)object)->mControlFlags |= whichFlags;
		else
			((iFrame *)object)->mControlFlags &= ~whichFlags;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetControlFlagsCommand_Widget3d_) bool Exec_GetControlFlagsCommand_Widget3d(iObject *object, unsigned int valueToQuery, unsigned char &clientResult)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_id)) {
		clientResult = (((iFrame *)object)->mControlFlags & valueToQuery) != 0;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetAlignmentFlagsCommand_Widget3d_) bool Exec_SetAlignmentFlagsCommand_Widget3d(iObject *object, unsigned int xAlign, unsigned int yAlign)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_id)) {
		iFrame_SetAlignmentFlag((iFrame *)object, xAlign, yAlign);
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetAlignmentFlagsCommand_Widget3d_) bool Exec_GetAlignmentFlagsCommand_Widget3d(iObject *object, unsigned int &x_align, unsigned int &y_align)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_id)) {
		x_align = (((iFrame *)object)->mControlFlags >> 9) & 3;
		y_align = (((iFrame *)object)->mControlFlags >> 11) & 3;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetDropShadowOffsetsCommand_Widget3d_) bool Exec_SetDropShadowOffsetsCommand_Widget3d(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_id)) {
		((Widget3d *)object)->m_dropshadow_offset.m_x = x;
		((Widget3d *)object)->m_dropshadow_offset.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetDropShadowColorCommand_Widget3d_) bool Exec_SetDropShadowColorCommand_Widget3d(iObject *object, unsigned int iColor)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_id)) {
		((iFrame *)object)->m_dropshadow_color.m_argb = iColor;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetArtAnimationFrameCommand_Widget3d_) bool Exec_SetArtAnimationFrameCommand_Widget3d(iObject *object, float parametricFrameValue)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_id)) {
		((Widget3d *)object)->m_widget_frame = parametricFrameValue;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetBoundingRectangleCommand__H1Z8Widget3d_P7iObjectRfN31_b) bool Exec_GetBoundingRectangleCommand_Widget3d(iObject *object, float &left, float &top, float &right, float &bottom)
{
	BoundingRectangle parent, out;
	if (object->__vtable->IsATypeOf(object, Widget3d_id)) {
		Facade_InitRect(&parent);
		Facade_InitRect(&out);
		((iFrameVtable *)object->__vtable)->GetBoundingRectangle((iFrame *)object, parent, out, 1);
		left = out.m_left;
		top = out.m_top;
		right = out.m_right;
		bottom = out.m_bottom;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetPositionCommand_Widget3d_2D_) bool Exec_SetPositionCommand_Widget3d_2D(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_2D_id)) {
		((Widget3d_2D *)object)->Position.m_x = x;
		((Widget3d_2D *)object)->Position.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetPositionCommand_Widget3d_2D_) bool Exec_GetPositionCommand_Widget3d_2D(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_2D_id)) {
		x = ((Widget3d_2D *)object)->Position.m_x;
		y = ((Widget3d_2D *)object)->Position.m_y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetScaleCommand_Widget3d_2D_) bool Exec_SetScaleCommand_Widget3d_2D(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_2D_id)) {
		((Widget3d_2D *)object)->Scale.m_x = x;
		((Widget3d_2D *)object)->Scale.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetScaleCommand_Widget3d_2D_) bool Exec_GetScaleCommand_Widget3d_2D(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_2D_id)) {
		x = ((Widget3d_2D *)object)->Scale.m_x;
		y = ((Widget3d_2D *)object)->Scale.m_y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetDataSourceCommand_Widget3d_2D_) bool Exec_SetDataSourceCommand_Widget3d_2D(iObject *object, void *pData, unsigned int dataId)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_2D_id)) {
		((Widget3d_2D *)object)->m_widget_data_source = pData;
		((Widget3d_2D *)object)->m_widget_id = dataId;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetControlFlagsCommand_Widget3d_2D_) bool Exec_SetControlFlagsCommand_Widget3d_2D(iObject *object, unsigned int whichFlags, unsigned int value)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_2D_id)) {
		if (value != 0)
			((iFrame *)object)->mControlFlags |= whichFlags;
		else
			((iFrame *)object)->mControlFlags &= ~whichFlags;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetControlFlagsCommand_Widget3d_2D_) bool Exec_GetControlFlagsCommand_Widget3d_2D(iObject *object, unsigned int valueToQuery, unsigned char &clientResult)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_2D_id)) {
		clientResult = (((iFrame *)object)->mControlFlags & valueToQuery) != 0;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetAlignmentFlagsCommand_Widget3d_2D_) bool Exec_SetAlignmentFlagsCommand_Widget3d_2D(iObject *object, unsigned int xAlign, unsigned int yAlign)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_2D_id)) {
		iFrame_SetAlignmentFlag((iFrame *)object, xAlign, yAlign);
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetAlignmentFlagsCommand_Widget3d_2D_) bool Exec_GetAlignmentFlagsCommand_Widget3d_2D(iObject *object, unsigned int &x_align, unsigned int &y_align)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_2D_id)) {
		x_align = (((iFrame *)object)->mControlFlags >> 9) & 3;
		y_align = (((iFrame *)object)->mControlFlags >> 11) & 3;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetDropShadowOffsetsCommand_Widget3d_2D_) bool Exec_SetDropShadowOffsetsCommand_Widget3d_2D(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_2D_id)) {
		((Widget3d_2D *)object)->m_dropshadow_offset.m_x = x;
		((Widget3d_2D *)object)->m_dropshadow_offset.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetBoundingRectangleCommand__H1Z11Widget3d_2D_P7iObjectRfN31_b) bool Exec_GetBoundingRectangleCommand_Widget3d_2D(iObject *object, float &left, float &top, float &right, float &bottom)
{
	BoundingRectangle parent, out;
	if (object->__vtable->IsATypeOf(object, Widget3d_2D_id)) {
		Facade_InitRect(&parent);
		Facade_InitRect(&out);
		((iFrameVtable *)object->__vtable)->GetBoundingRectangle((iFrame *)object, parent, out, 1);
		left = out.m_left;
		top = out.m_top;
		right = out.m_right;
		bottom = out.m_bottom;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetArtAnimationFrameCommand_Widget3d_2D_) bool Exec_SetArtAnimationFrameCommand_Widget3d_2D(iObject *object, float parametricFrameValue)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_2D_id)) {
		((Widget3d_2D *)object)->m_widget_frame = parametricFrameValue;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetRotationCommand_Widget3d_2D_) bool Exec_SetRotationCommand_Widget3d_2D(iObject *object, float theta_radians)
{
	if (object->__vtable->IsATypeOf(object, Widget3d_2D_id)) {
		((iFrame *)object)->m_rotation.m_t = theta_radians;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetBoundingRectangleCommand_FrameContainer_) bool Exec_SetBoundingRectangleCommand_FrameContainer(iObject *object, float left, float right, float top, float bottom)
{
	if (object->__vtable->IsATypeOf(object, FrameContainer_id)) {
		FrameContainer_SetBoundingRectangle((FrameContainer *)object, left, right, top, bottom);
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe19) bool HashTable_Insert(HashTable<FUNC_4FLOAT, 8> *table, HANDLE_ID key, FUNC_4FLOAT *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_4FLOAT **values = &table->m_data[0].m_value;
		FUNC_4FLOAT *deleted = (FUNC_4FLOAT *)&HashTable_FUNC_4FLOAT_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_4FLOAT **cell = (FUNC_4FLOAT **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_AddContainerFrameCommand_FrameContainer_) bool Exec_AddContainerFrameCommand_FrameContainer(iObject *object, unsigned int arg1)
{
	if (object->__vtable->IsATypeOf(object, FrameContainer_id))
		return FrameContainer_AddFrame((FrameContainer *)object, arg1);
	return 0;
}

GAME_SECTION(Exec_RemoveAllContainerFramesCommand_FrameContainer_) bool Exec_RemoveAllContainerFramesCommand_FrameContainer(iObject *object)
{
	if (object->__vtable->IsATypeOf(object, FrameContainer_id)) {
		FrameContainer_RemoveAllFrames((FrameContainer *)object);
		return 1;
	}
	return 0;
}

GAME_SECTION(Insert___dupe20) bool HashTable_Insert(HashTable<FUNC_VOID, 8> *table, HANDLE_ID key, FUNC_VOID *p)
{
	if (table->m_current_number_of_entries < 8 && !HashTable_Find(table, key)) {
		int i = 0;
		FUNC_VOID **values = &table->m_data[0].m_value;
		FUNC_VOID *deleted = (FUNC_VOID *)&HashTable_FUNC_VOID_8_vacated_sentinel;
		HANDLE_ID *keys = &table->m_data[0].m_key;
		unsigned int slot = key & 7;
		for (; i < 8; i++, slot += 0x13D573) {
			unsigned int offset = (slot & 7) << 3;
			FUNC_VOID **cell = (FUNC_VOID **)((char *)values + offset);
			if (!*cell || *cell == deleted) {
				*cell = p;
				*(HANDLE_ID *)((char *)keys + offset) = key;
				table->m_current_number_of_entries++;
				return 1;
			}
		}
	}
	return 0;
}

GAME_SECTION(Exec_SetControlFlagsCommand_FrameContainer_) bool Exec_SetControlFlagsCommand_FrameContainer(iObject *object, unsigned int whichFlags, unsigned int value)
{
	if (object->__vtable->IsATypeOf(object, FrameContainer_id)) {
		if (value != 0)
			((iFrame *)object)->mControlFlags |= whichFlags;
		else
			((iFrame *)object)->mControlFlags &= ~whichFlags;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetControlFlagsCommand_FrameContainer_) bool Exec_GetControlFlagsCommand_FrameContainer(iObject *object, unsigned int valueToQuery, unsigned char &clientResult)
{
	if (object->__vtable->IsATypeOf(object, FrameContainer_id)) {
		clientResult = (((iFrame *)object)->mControlFlags & valueToQuery) != 0;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetAlignmentFlagsCommand_FrameContainer_) bool Exec_SetAlignmentFlagsCommand_FrameContainer(iObject *object, unsigned int xAlign, unsigned int yAlign)
{
	if (object->__vtable->IsATypeOf(object, FrameContainer_id)) {
		iFrame_SetAlignmentFlag((iFrame *)object, xAlign, yAlign);
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetAlignmentFlagsCommand_FrameContainer_) bool Exec_GetAlignmentFlagsCommand_FrameContainer(iObject *object, unsigned int &x_align, unsigned int &y_align)
{
	if (object->__vtable->IsATypeOf(object, FrameContainer_id)) {
		x_align = (((iFrame *)object)->mControlFlags >> 9) & 3;
		y_align = (((iFrame *)object)->mControlFlags >> 11) & 3;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetDropShadowOffsetsCommand_FrameContainer_) bool Exec_SetDropShadowOffsetsCommand_FrameContainer(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, FrameContainer_id)) {
		((FrameContainer *)object)->m_dropshadow_offset.m_x = x;
		((FrameContainer *)object)->m_dropshadow_offset.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_SetScaleCommand_FrameContainer_) bool Exec_SetScaleCommand_FrameContainer(iObject *object, float x, float y)
{
	if (object->__vtable->IsATypeOf(object, FrameContainer_id)) {
		((FrameContainer *)object)->Scale.m_x = x;
		((FrameContainer *)object)->Scale.m_y = y;
		return 1;
	}
	return 0;
}

GAME_SECTION(Exec_GetScaleCommand_FrameContainer_) bool Exec_GetScaleCommand_FrameContainer(iObject *object, float &x, float &y)
{
	if (object->__vtable->IsATypeOf(object, FrameContainer_id)) {
		x = ((FrameContainer *)object)->Scale.m_x;
		y = ((FrameContainer *)object)->Scale.m_y;
		return 1;
	}
	return 0;
}
