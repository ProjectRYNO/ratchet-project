// GAME_EXTRA_FLAGS: -x c
/*
 * Compiled as C: the C front end lowers the 16-byte color block the same way
 * retail does, while the C++ front end emits aggregate copies that change the
 * register allocation. The declarations below mirror the IGE headers.
 */
#include "common.h"
#include "types.h"
#include "game_section.h"

typedef struct {
	u32 c0, c1, c2, c3;
} WidgetHollowRectangleColors;

typedef struct {
	float m_t;
} Channel1f;

typedef struct {
	float m_x, m_y;
} Channel2f;

typedef struct {
	unsigned int m_argb;
} ChannelARGB;

typedef struct {
	f32 m_left;
	f32 m_top;
	f32 m_right;
	f32 m_bottom;
	s32 m_translate_x;
	s32 m_translate_y;
} BoundingRectangle;

typedef struct iObject iObject;
typedef struct iObjectVtable {
	s32 offset;
	void *type_info;
	void (*Destroy)(iObject *, s32);
	unsigned int (*GetId)(iObject *);
	s32 (*CopyFrom)(iObject *, iObject *);
	s32 (*IsATypeOf)(iObject *, unsigned int);
} iObjectVtable;

struct iObject {
	u32 refCount;
	u8 m_control_flags;
	u8 pad5[3];
	iObjectVtable *__vtable;
};

typedef struct WidgetHollowRectangle WidgetHollowRectangle;
typedef struct WidgetHollowRectangleVtable {
	s32 offset;
	void *type_info;
	void *methods[8];
	void (*GetBoundingRectangle)(WidgetHollowRectangle *, BoundingRectangle *, BoundingRectangle *, s32);
} WidgetHollowRectangleVtable;

struct WidgetHollowRectangle {
	u32 refCount;
	u8 m_control_flags;
	u8 pad5[3];
	iObjectVtable *__vtable;
	u32 mControlFlags;
	Channel1f m_rotation;
	Channel2f Position;
	Channel2f Scale;
	Channel2f m_dropshadow_offset;
	Channel1f Alpha;
	ChannelARGB m_color;
	ChannelARGB m_dropshadow_color;
	s32 m_animation_id;
	void *m_event_listen_toc;
	Channel2f m_insetsxy;
};

extern unsigned int iFrame_id __asm__("iFrame_id");
extern iObjectVtable __vt_7iObject __asm__("__vt_7iObject");
extern WidgetHollowRectangleVtable WidgetHollowRectangle_vtable __asm__("D_3D3648");

void iFrame_iFrame(void *frame) __asm__("iFrame");
int iFrame_CopyFrom(void *frame, iObject *from) __asm__("CopyFrom___dupe3");
unsigned char IsATypeOf_iObject(iObject *object, unsigned int typeID) __asm__("IsATypeOf___dupe2");
void __builtin_delete(void *p, ...) __asm__("__builtin_delete");

void iFrame_RenderDebugRectangle(void *frame, BoundingRectangle *rect) __asm__("RenderDebugRectangle");
void ClampValue_float(float *result, float lower, float upper) __asm__("ClampValue_float_");
void DrawScreenGQuad2(int x0, int y0, int x1, int y1, int z, WidgetHollowRectangleColors colors) __asm__("DrawScreenGQuad___dupe2");
extern f32 IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
extern f32 IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;

WidgetHollowRectangle *WidgetHollowRectangle_WidgetHollowRectangle(WidgetHollowRectangle *widget) __asm__("WidgetHollowRectangle");
int WidgetHollowRectangle_CopyFrom(WidgetHollowRectangle *widget, iObject *from) __asm__("CopyFrom___dupe5");
int WidgetHollowRectangle_IsATypeOf(WidgetHollowRectangle *widget, unsigned int typeId) __asm__("IsATypeOf___dupe5");
unsigned int WidgetHollowRectangle_GetId(WidgetHollowRectangle *widget) __asm__("GetId___dupe4");
void WidgetHollowRectangle_Render(WidgetHollowRectangle *widget, BoundingRectangle *rGivenRectangle, void *matrix, float fAlpha) __asm__("Render___dupe3");
int WidgetHollowRectangle_Update(WidgetHollowRectangle *widget, BoundingRectangle *r) __asm__("Update___dupe103");
void WidgetHollowRectangle_Destroy(WidgetHollowRectangle *widget, int flags) __asm__("_WidgetHollowRectangle");

static inline WidgetHollowRectangleVtable *WidgetHollowRectangle_GetVtable(WidgetHollowRectangle *widget)
{
	return (WidgetHollowRectangleVtable *)widget->__vtable;
}

static inline unsigned char WidgetHollowRectangle_IsATypeOfInline(WidgetHollowRectangle *frame, unsigned int typeId)
{
	if (iFrame_id == typeId) {
		return 1;
	}
	return IsATypeOf_iObject((iObject *)frame, typeId);
}

static inline u64 WidgetHollowRectangle_TestFlagBit(u64 flags, s32 bit)
{
	return (flags >> bit) & 1;
}

static inline WidgetHollowRectangleColors WidgetHollowRectangle_SolidColors(u32 color)
{
	return (WidgetHollowRectangleColors){ color, color, color, color };
}

static inline void WidgetHollowRectangle_Fill(WidgetHollowRectangleColors colors, f32 x0, f32 y0, f32 x1, f32 y1)
{
	DrawScreenGQuad2((s32)(x0 * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X),
		(s32)(y0 * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y),
		(s32)(x1 * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X),
		(s32)(y1 * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y),
		0xFFFFF0, colors);
}

GAME_SECTION(WidgetHollowRectangle) WidgetHollowRectangle *WidgetHollowRectangle_WidgetHollowRectangle(WidgetHollowRectangle *widget)
{
	Channel2f *v;

	iFrame_iFrame(widget);
	widget->Scale.m_x = widget->Scale.m_y = 0.5f;
	v = &widget->Scale;
	v->m_x = 0.5f;
	v->m_y = 0.01f;
	widget->__vtable = (iObjectVtable *)&WidgetHollowRectangle_vtable;
	widget->m_color.m_argb = 0x80F00000;
	widget->Scale.m_y = 0.5f;
	widget->m_insetsxy.m_y = widget->m_insetsxy.m_x = 0.01f;
	return widget;
}

unsigned int WidgetHollowRectangle_id GAME_GP_DATA = 0;

GAME_SECTION(CopyFrom___dupe5) int WidgetHollowRectangle_CopyFrom(WidgetHollowRectangle *widget, iObject *from)
{
	if (from->__vtable->IsATypeOf(from, 1) != 0) {
		iFrame_CopyFrom(widget, from);
		widget->m_insetsxy = ((WidgetHollowRectangle *)from)->m_insetsxy;
		return 1;
	}
	return 0;
}

GAME_SECTION(IsATypeOf___dupe5) int WidgetHollowRectangle_IsATypeOf(WidgetHollowRectangle *widget, unsigned int typeId)
{
	int result;

	if (typeId != WidgetHollowRectangle_id) {
		result = WidgetHollowRectangle_IsATypeOfInline(widget, typeId);
		return result;
	}
	return 1;
}

GAME_SECTION(GetId___dupe4) unsigned int WidgetHollowRectangle_GetId(WidgetHollowRectangle *widget)
{
	return WidgetHollowRectangle_id;
}

// Draws the four edges of the frame round the object's rectangle, each with an optional shadow pass.
GAME_SECTION(Render___dupe3) void WidgetHollowRectangle_Render(WidgetHollowRectangle *element, BoundingRectangle *rGivenRectangle, void *matrix, float alpha)
{
	BoundingRectangle rect;
	u32 color;
	u32 shadow;

	rect.m_left = 0.0f;
	rect.m_top = 0.0f;
	rect.m_right = 1.0f;
	rect.m_bottom = 1.0f;
	rect.m_translate_x = 0;
	rect.m_translate_y = 0;
	WidgetHollowRectangle_GetVtable(element)->GetBoundingRectangle(element, rGivenRectangle, &rect, 1);
	iFrame_RenderDebugRectangle(element, &rect);
	color = element->m_color.m_argb;
	shadow = element->m_dropshadow_color.m_argb;
	if (alpha < 0.999f) {
		shadow = (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * alpha) << 24);
		color = (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * alpha) << 24);
	}
	{
		f32 x0 = rect.m_left;
		f32 y0 = rect.m_top + element->m_insetsxy.m_y;
		f32 x1 = rect.m_left + element->m_insetsxy.m_x;
		f32 y1 = rect.m_bottom - element->m_insetsxy.m_y;
		ClampValue_float(&y0, rect.m_top, rect.m_bottom);
		ClampValue_float(&x1, rect.m_left, rect.m_right);
		ClampValue_float(&y1, rect.m_top, rect.m_bottom);
		if (WidgetHollowRectangle_TestFlagBit(element->mControlFlags, 6)) {
			f32 dx = element->m_dropshadow_offset.m_x;
			f32 dy = element->m_dropshadow_offset.m_y;
			WidgetHollowRectangle_Fill(WidgetHollowRectangle_SolidColors(shadow), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
		}
		WidgetHollowRectangle_Fill(WidgetHollowRectangle_SolidColors(color), x0, y0, x1, y1);
	}
	{
		f32 x0 = rect.m_right - element->m_insetsxy.m_x;
		f32 y0 = rect.m_top + element->m_insetsxy.m_y;
		f32 x1 = rect.m_right;
		f32 y1 = rect.m_bottom - element->m_insetsxy.m_y;
		ClampValue_float(&y0, rect.m_top, rect.m_bottom);
		ClampValue_float(&x0, rect.m_left, rect.m_right);
		ClampValue_float(&y1, rect.m_top, rect.m_bottom);
		if (WidgetHollowRectangle_TestFlagBit(element->mControlFlags, 6)) {
			f32 dx = element->m_dropshadow_offset.m_x;
			f32 dy = element->m_dropshadow_offset.m_y;
			WidgetHollowRectangle_Fill(WidgetHollowRectangle_SolidColors(shadow), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
		}
		WidgetHollowRectangle_Fill(WidgetHollowRectangle_SolidColors(color), x0, y0, x1, y1);
	}
	{
		f32 x0 = rect.m_left;
		f32 y0 = rect.m_top;
		f32 x1 = rect.m_right;
		f32 y1 = rect.m_top + element->m_insetsxy.m_y;
		ClampValue_float(&y1, rect.m_top, rect.m_bottom);
		if (WidgetHollowRectangle_TestFlagBit(element->mControlFlags, 6)) {
			f32 dx = element->m_dropshadow_offset.m_x;
			f32 dy = element->m_dropshadow_offset.m_y;
			WidgetHollowRectangle_Fill(WidgetHollowRectangle_SolidColors(shadow), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
		}
		WidgetHollowRectangle_Fill(WidgetHollowRectangle_SolidColors(color), x0, y0, x1, y1);
	}
	{
		f32 x0 = rect.m_left;
		f32 y0 = rect.m_bottom - element->m_insetsxy.m_y;
		f32 x1 = rect.m_right;
		f32 y1 = rect.m_bottom;
		ClampValue_float(&y0, rect.m_top, rect.m_bottom);
		if (WidgetHollowRectangle_TestFlagBit(element->mControlFlags, 6)) {
			f32 dx = element->m_dropshadow_offset.m_x;
			f32 dy = element->m_dropshadow_offset.m_y;
			WidgetHollowRectangle_Fill(WidgetHollowRectangle_SolidColors(shadow), x0 + dx, y0 + dy, x1 + dx, y1 + dy);
		}
		WidgetHollowRectangle_Fill(WidgetHollowRectangle_SolidColors(color), x0, y0, x1, y1);
	}
}

GAME_SECTION(Update___dupe103) int WidgetHollowRectangle_Update(WidgetHollowRectangle *widget, BoundingRectangle *r)
{
	widget->mControlFlags = widget->mControlFlags | 0x10000;
	return 0;
}

GAME_SECTION(ClampValue_float_) void ClampValue_float(float *result, float lower, float upper)
{
	*result = (*result < lower) ? lower : *result;
	*result = (upper < *result) ? upper : *result;
}

GAME_SECTION(_WidgetHollowRectangle) void WidgetHollowRectangle_Destroy(WidgetHollowRectangle *widget, int flags)
{
	int shouldDelete;

	widget->__vtable = &__vt_7iObject;
	shouldDelete = flags & 1;
	if (shouldDelete != 0) {
		__builtin_delete(widget, shouldDelete);
	}
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_0050DAD8,
	"\tswc1 $f12, 0x40($4)\n"
	"\tnop\n");
