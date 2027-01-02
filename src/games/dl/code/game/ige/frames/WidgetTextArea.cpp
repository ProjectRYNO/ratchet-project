#include "common.h"
#include "game_section.h"
#include "frames.h"

extern iFrameVtable __vt_14WidgetTextArea;
extern void *__nw(unsigned int size, void *p) __asm__("operator.new");
// Array views of the screen scale constants: indexing them keeps the compiler's
// load scheduling in the retail order.
extern float IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X_VIEW[1] __asm__("IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X");
extern float IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y_VIEW[1] __asm__("IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y");
extern unsigned char FontTable[] __asm__("FontTable");
extern unsigned char FPW_auto_accept __asm__("FPW_auto_accept");


GAME_SECTION(CopyFrom___dupe8) bool WidgetTextArea_CopyFrom(WidgetTextArea *widget, iObject *from)
{
	int result;

	result = from->__vtable->IsATypeOf(from, 1);
	if (result != 0) {
		iFrame_CopyFrom(widget, from);
		widget->mp_data = ((WidgetTextArea *)from)->mp_data;
		widget->m_bTextSizesDirty = ((WidgetTextArea *)from)->m_bTextSizesDirty;
		widget->m_fTextW = ((WidgetTextArea *)from)->m_fTextW;
		widget->m_fTextH = ((WidgetTextArea *)from)->m_fTextH;
		return 1;
	}
	return 0;
}

GAME_SECTION(WidgetTextArea) WidgetTextArea *WidgetTextArea_WidgetTextArea(WidgetTextArea *widget)
{
	iHeap *allocator;
	WidgetTextAreaData *settings;

	iFrame_iFrame(widget);
	settings = 0;
	widget->mp_data = settings;
	widget->__vtable = (iObjectVtable *)&__vt_14WidgetTextArea;
	allocator = GetHeap(Engine_GetInstance(), HEAP_WIDGET);
	widget->m_bTextSizesDirty = 1;
	if (allocator != 0) {
		settings = (WidgetTextAreaData *)__nw(0x54, allocator->__vtable->Allocate(allocator, 0x54));
		settings->colorSelected.m_argb = 0x80808080;
		settings->Rotation.m_x = 0;
		settings->Rotation.m_y = 0;
		settings->Scroll.m_x = 0;
		settings->Scroll.m_y = 0;
		settings->m_line_spacing.m_t = 0;
		widget->mp_data = settings;
		settings->mMinimumScale = 1.0f;
		settings->colorSelected.m_argb = 0x80808080;
		settings->mFontTable = 0;
		settings->pExternalStringMemory = 0;
		settings->pExternalStringListHandle = 0;
		settings->stringListCnt = 0;
		settings->font_FX = 0;
		settings->mAutoScale = 0;
		settings->mMaxWidth = 0;
		settings->mSelectedLineX = 0;
		settings->mSelectedLineY = 0;
		settings->mTextScale = 1.0f;
		settings->selectedIdx = -1;
		settings->pointSize = 0x10;
		widget->m_color.m_argb = 0x80808080;
		WidgetTextArea_SetTextScroll(widget, settings->m_line_spacing.m_t, settings->m_line_spacing.m_t, 1);
		WidgetTextArea_SetWidgetTextAreaAlignment(widget, 0, 0);
		WidgetTextArea_SetLineSpacing(widget, 0.03846f);
		WidgetTextArea_SetFont(widget, 2);
		WidgetTextArea_SetTextScrollSpeed(widget, 0.0005f);
		WidgetTextArea_SetTextScrollFirstDelay(widget, 0);
		WidgetTextArea_SetTextScrollRepeatDelay(widget, 0);
		widget->mp_data->scroll_delay_counter = 0;
		widget->mp_data->auto_scroll_state = 0;
		WidgetTextArea_SetWidgetTextAreaControlFlags(widget, 4, 0);
		WidgetTextArea_SetWidgetTextAreaControlFlags(widget, 8, 0);
		WidgetTextArea_SetWidgetTextAreaControlFlags(widget, 0x10, 0);
		WidgetTextArea_SetWidgetTextAreaControlFlags(widget, 0x40, 1);
		WidgetTextArea_SetWidgetTextAreaControlFlags(widget, 0x800, 1);
		WidgetTextArea_SetWidgetTextAreaControlFlags(widget, 0x400, 0);
		widget->mp_data->did_first_pass = 0;
	}
	return widget;
}

GAME_SECTION(_WidgetTextArea) void WidgetTextArea_Destroy(WidgetTextArea *widget, unsigned int flags)
{
	iHeap *pHeap;

	widget->__vtable = &__vt_14WidgetTextArea;
	pHeap = GetHeap(Engine_GetInstance(), HEAP_WIDGET);
	if (pHeap) {
		pHeap->__vtable->Free(pHeap, widget->mp_data);
		widget->mp_data = 0;
	}
	widget->__vtable = &__vt_7iObject;
	if (flags & 1) {
		__builtin_delete(widget);
	}
}

GAME_SECTION(ResetScrollState) void WidgetTextArea_ResetScrollState(WidgetTextArea *widget)
{
	unsigned short x = 0;

	widget->mp_data->auto_scroll_state = 0;
	if (widget->mp_data->m_widget_text_area_control & 8) {
		x = widget->mp_data->scroll_delay;
	}
	widget->mp_data->scroll_delay_counter = x;
	widget->mp_data->did_first_pass = 0;
	widget->mp_data->Scroll.m_y = 0;
	widget->mp_data->Scroll.m_x = 0;
}

GAME_SECTION(SetText___dupe2) void WidgetTextArea_SetText(WidgetTextArea *widget, char *p)
{
	WidgetTextAreaData *data;

	data = widget->mp_data;
	if (data->pExternalStringMemory != p) {
		widget->m_bTextSizesDirty = 1;
		if (data->m_widget_text_area_control & 0x20) {
			WidgetTextArea_ResetScrollState(widget);
		}
	}
	widget->mp_data->pExternalStringMemory = p;
}

GAME_SECTION(SetTextScale___dupe2) void WidgetTextArea_SetTextScale(WidgetTextArea *widget, float textScale)
{
	widget->mp_data->mTextScale = textScale;
	widget->m_bTextSizesDirty = 1;
}

GAME_SECTION(SetListText) void WidgetTextArea_SetListText(WidgetTextArea *widget, char **p, short cnt, short selectedIdx, unsigned int selectedClr)
{
	widget->mp_data->stringListCnt = cnt;
	widget->mp_data->pExternalStringListHandle = p;
	widget->mp_data->selectedIdx = selectedIdx;
	widget->mp_data->colorSelected.m_argb = selectedClr;
}

GAME_SECTION(SetLineSpacing) void WidgetTextArea_SetLineSpacing(WidgetTextArea *widget, float t)
{
	widget->mp_data->m_line_spacing.m_t = t;
	widget->m_bTextSizesDirty = 1;
}

GAME_SECTION(GetLineSpacing) bool WidgetTextArea_GetLineSpacing(WidgetTextArea *widget, float *t)
{
	*t = widget->mp_data->m_line_spacing.m_t;
	return 1;
}

GAME_SECTION(GetSelectedLinePosition) bool WidgetTextArea_GetSelectedLinePosition(WidgetTextArea *widget, float *x, float *y)
{
	*x = widget->mp_data->mSelectedLineX;
	*y = widget->mp_data->mSelectedLineY;
	return 1;
}

GAME_SECTION(SetTextScroll) void WidgetTextArea_SetTextScroll(WidgetTextArea *widget, float x, float y, bool wait_initially)
{
	WidgetTextAreaData *data;

	widget->mp_data->Scroll.m_x = x;
	widget->mp_data->Scroll.m_y = y;
	widget->mp_data->scroll_delay_counter = 0;

	data = widget->mp_data;
	if (wait_initially) {
		data->auto_scroll_state = 0;
	} else {
		data->auto_scroll_state = 1;
	}
	widget->m_bTextSizesDirty = 1;
}

GAME_SECTION(SetTextScrollSpeed) void WidgetTextArea_SetTextScrollSpeed(WidgetTextArea *widget, float x)
{
	widget->mp_data->scroll_speed = x;
}

GAME_SECTION(SetTextScrollFirstDelay) void WidgetTextArea_SetTextScrollFirstDelay(WidgetTextArea *widget, int frames)
{
	widget->mp_data->scroll_delay = frames;
}

GAME_SECTION(SetTextScrollRepeatDelay) void WidgetTextArea_SetTextScrollRepeatDelay(WidgetTextArea *widget, int frames)
{
	widget->mp_data->scroll_repeat = frames;
}

GAME_SECTION(SetWidgetTextAreaControlFlags___dupe2) void WidgetTextArea_SetWidgetTextAreaControlFlags(WidgetTextArea *widget, unsigned int iFlags, bool bState)
{
	if (bState != 0) {
		widget->mp_data->m_widget_text_area_control = widget->mp_data->m_widget_text_area_control | (unsigned short)iFlags;
	} else {
		widget->mp_data->m_widget_text_area_control = widget->mp_data->m_widget_text_area_control & ~(unsigned short)iFlags;
	}
	widget->m_bTextSizesDirty = 1;
}

GAME_SECTION(GetWidgetTextAreaControlFlag) bool WidgetTextArea_GetWidgetTextAreaControlFlag(WidgetTextArea *widget, unsigned int flags)
{
	return (widget->mp_data->m_widget_text_area_control & flags) != 0;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_0050EF80,
	"\tsw $2, 0x0($6)\n"
	"\tnop\n");

GAME_SECTION(SetWidgetTextAreaAlignment___dupe2) bool WidgetTextArea_SetWidgetTextAreaAlignment(WidgetTextArea *widget, int x_align, int y_align)
{
	bool x_align_value = 0;
	bool result = 1;
	bool y_align_value = 0;

	if (x_align == 0) {
	} else if (x_align == 1) {
		x_align_value = 1;
	} else {
		result = 0;
	}
	if (y_align == 0) {
		y_align_value = 1;
	} else if (y_align != 1) {
		result = 0;
	}
	WidgetTextArea_SetWidgetTextAreaControlFlags(widget, 1, x_align_value);
	WidgetTextArea_SetWidgetTextAreaControlFlags(widget, 2, y_align_value);
	widget->m_bTextSizesDirty = 1;
	return result;
}

GAME_SECTION(SetFont) void WidgetTextArea_SetFont(WidgetTextArea *widget, int font)
{
	widget->mp_data->font_text = font;
	widget->m_bTextSizesDirty = 1;
}

GAME_SECTION(GetTextSizes___dupe2) void WidgetTextArea_GetTextSizes(WidgetTextArea *widget, float *fW, float *fH)
{
	WidgetTextArea_UpdateTextSizes(widget);
	*fW = widget->m_fTextW;
	*fH = widget->m_fTextH;
}

static inline void UpdateTextSizes_MeasureText(WidgetTextArea *widget, char **text, int len, int extra, float px, float py, float w, float h, float line, float scale)
{
	FontWindow box;
	int first;
	int second;
	float top;
	float left;

	first = 0;
	second = 0;
	top = py * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y_VIEW[0];
	left = px * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X_VIEW[0];
	box.win_top = top;
	box.win_right = w * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X_VIEW[0];
	box.win_bot = h * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y_VIEW[0];
	box.win_left = left;
	box.text_y = (int)top * 2;
	box.text_x = left;
	box.max_height = 0;
	box.max_width = 0;
	box.flags = 4;
	box.sub_pixel_y = (top - (int)top) * 16.0f;
	box.sub_pixel_x = (int)left << 4;
	box.line_spacing = line * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y_VIEW[0];
	FontPrintWindowScaledGenericList(&box, 0xFF000000UL, text, len, 1, FontTable, extra, 0xFF000000UL, first, second, scale);
	widget->m_fTextW = box.max_width;
	widget->m_fTextH = box.max_height;
	TurnZBufferOff();
}

static inline void UpdateTextSizes_DrawText(WidgetTextArea *widget, float px, float py, float w, float h, float line, char *text, float sx, float sy)
{
	FontWindow box;
	float top;
	float left;

	top = py * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y_VIEW[0];
	left = px * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X_VIEW[0];
	box.win_top = top;
	box.win_right = w * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X_VIEW[0];
	box.win_bot = h * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y_VIEW[0];
	box.win_left = left;
	box.text_x = left;
	box.drop_shadow_offset_x = left;
	box.drop_shadow_offset_y = top;
	box.text_y = (int)top * 2;
	box.max_height = 0;
	box.max_width = 0;
	box.flags = 0x14;
	box.sub_pixel_y = (top - (int)top) * 16.0f;
	box.sub_pixel_x = (int)left << 4;
	box.line_spacing = line * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y_VIEW[0];
	FontPrintWindow(&box, 0xFF000000UL, text, -1, sx, sy, 0xFF000000UL);
	float wide = box.max_width;
	widget->m_fTextW = wide / IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X_VIEW[0];
	float high = box.max_height;
	widget->m_fTextH = high / IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y_VIEW[0];
	TurnZBufferOff();
}

GAME_SECTION(FUN_0050f080) void WidgetTextArea_UpdateTextSizes(WidgetTextArea *widget)
{
	if (widget->m_bTextSizesDirty) {
		switch ((unsigned char)widget->mp_data->font_text) {
		case 1:
			FontSet(1);
			break;
		case 2:
			FontSet(0);
			break;
		case 0:
		default:
			FontSet(0);
			break;
		}
		if (widget->mp_data->stringListCnt > 0) {
			UpdateTextSizes_MeasureText(widget, widget->mp_data->pExternalStringListHandle, widget->mp_data->stringListCnt, widget->mp_data->selectedIdx, 0.0f, 0.0f, widget->Scale.m_x, widget->Scale.m_y, widget->mp_data->m_line_spacing.m_t, widget->mp_data->mTextScale * IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST);
		} else if (widget->mp_data->m_widget_text_area_control & 0x400) {
			char *text = widget->mp_data->pExternalStringMemory;
			float scale = widget->mp_data->mTextScale;
			float width;

			if (text != 0 && scale != 0.0f) {
				width = (float)FontLenScaled(text, -1, scale * IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST) / IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X_VIEW[0];
			} else {
				width = 0.0f;
			}
			widget->m_fTextW = width;
			widget->m_fTextH = widget->mp_data->m_line_spacing.m_t;
		} else {
			if (WidgetTextArea_GetWidgetTextAreaControlFlag(widget, 0x1000)) {
				FPW_auto_accept = 0;
			}
			UpdateTextSizes_DrawText(widget, 0.0f, 0.0f, widget->Scale.m_x, widget->Scale.m_y, widget->mp_data->m_line_spacing.m_t, widget->mp_data->pExternalStringMemory, widget->mp_data->mTextScale * IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST, widget->mp_data->mTextScale * IGE_DRIVER_PS2_WIDGET_YSCALE_ADJUST);
			FPW_auto_accept = 1;
		}
		widget->m_bTextSizesDirty = 0;
	}
}

GAME_SECTION(UpdateScrolling) void WidgetTextArea_UpdateScrolling(WidgetTextArea *widget, float *fLoc, float fWindowSize, float fItemSize)
{
	if (fItemSize <= fWindowSize && !(widget->mp_data->m_widget_text_area_control & 0x100)) {
		return;
	}
	switch (((WidgetTextAreaDataScrollModeView *)widget->mp_data)->auto_scroll_state) {
	case 0:
		if (widget->mp_data->m_widget_text_area_control & 0x40) {
			*fLoc = fWindowSize + 0.005f;
		}
		if (--widget->mp_data->scroll_delay_counter <= 0) {
			widget->mp_data->scroll_delay_counter = 0;
			widget->mp_data->auto_scroll_state = 1;
		}
		break;
	case 1:
		if (fItemSize <= -*fLoc) {
			if (widget->mp_data->m_widget_text_area_control & 0x200) {
				*fLoc -= fItemSize;
				widget->mp_data->auto_scroll_state = 3;
			} else {
				widget->mp_data->scroll_delay_counter = widget->mp_data->scroll_repeat;
				widget->mp_data->auto_scroll_state = 2;
			}
		}
		*fLoc -= widget->mp_data->scroll_speed;
		break;
	case 2:
		if (--widget->mp_data->scroll_delay_counter <= 0) {
			widget->mp_data->auto_scroll_state = 1;
			widget->mp_data->scroll_delay_counter = 0;
			*fLoc = fWindowSize + 0.005f;
		}
		break;
	}
}

static inline u64 test_bit(u64 x, s32 n)
{
	return (x >> n) & 1;
}

static inline u32 fade(u32 color, f32 alpha)
{
	return (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * alpha) << 24);
}

static inline void set_rect(BoundingRectangle *r)
{
	r->m_left = 0.0f;
	r->m_top = 0.0f;
	r->m_right = 1.0f;
	r->m_bottom = 1.0f;
	r->m_translate_x = 0.0f;
	r->m_translate_y = 0.0f;
}

static inline f32 half_width(BoundingRectangle *r)
{
	return (r->m_right - r->m_left) * 0.5f;
}

static inline f32 half_height(BoundingRectangle *r)
{
	return (r->m_bottom - r->m_top) * 0.5f;
}

static inline void draw_part(FontWindow *box, f32 line, f32 y, f32 *width, f32 *endX, u64 color, s32 length, s32 extra, f32 left, f32 x, char **text, f32 top, u64 shadow, f32 right, f32 scrollX, f32 *height, f32 scrollY, f32 *endY, f32 bottom, f32 scale, s32 flags)
{
	s32 lastX;
	s32 lastY;
	f32 scroll;
	s32 whole;
	s32 rest;

	lastX = 0;
	lastY = 0;
	box->win_left = left * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
	box->win_right = right * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
	box->win_top = top * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	box->win_bot = bottom * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	box->text_x = x * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
	if (flags & 2) {
		box->text_y = (top + (bottom - top) * 0.5f) * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	} else {
		box->text_y = y * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	}
	scroll = scrollY * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	whole = scroll;
	box->text_y += whole;
	box->max_height = 0;
	box->max_width = 0;
	box->flags = flags;
	rest = (scroll - whole) * 16.0f;
	if (scrollX != 0.0f || scrollY != 0.0f) {
		box->flags = flags | 8;
	}
	box->sub_pixel_y = rest;
	box->sub_pixel_x = (s32)(scrollX * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X) << 4;
	box->line_spacing = line * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	FontPrintWindowScaledGenericList(box, color, text, length, 1, FontTable, extra, shadow, lastX, lastY, scale * IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST);
	*width = box->max_width;
	*height = box->max_height;
	*endX = (f32)lastX / IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X + IGE_DRIVER_PS2_WIDGET_XPOS_ADJUST;
	*endY = (f32)lastY / IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y + IGE_DRIVER_PS2_WIDGET_YPOS_ADJUST;
	TurnZBufferOff();
}

static inline void draw_text(FontWindow *box, f32 x, f32 *width, f32 left, s32 flags, f32 shadowX, f32 line, char *text, f32 top, f32 right, f32 *height, f32 y, u64 color, f32 bottom, f32 scrollX, f32 shadowY, f32 scrollY, u64 shadow, f32 scale)
{
	f32 scroll;
	s32 whole;
	s32 rest;

	box->win_left = left * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
	box->win_right = right * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
	box->win_top = top * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	box->win_bot = bottom * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	box->text_x = x * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
	box->drop_shadow_offset_x = shadowX * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
	box->drop_shadow_offset_y = shadowY * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	if (flags & 2) {
		box->text_y = (top + (bottom - top) * 0.5f) * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	} else {
		box->text_y = y * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	}
	scroll = scrollY * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	whole = scroll;
	box->text_y += whole;
	box->max_height = 0;
	box->max_width = 0;
	box->flags = flags;
	rest = (scroll - whole) * 16.0f;
	if (scrollX != 0.0f || scrollY != 0.0f) {
		box->flags = flags | 8;
	}
	box->sub_pixel_y = rest;
	box->sub_pixel_x = (s32)(scrollX * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X) << 4;
	box->line_spacing = line * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	box->flags |= 0x10;
	FontPrintWindow(box, color, text, -1, scale * IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST, scale * IGE_DRIVER_PS2_WIDGET_YSCALE_ADJUST, shadow);
	*width = box->max_width / IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
	*height = box->max_height / IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	TurnZBufferOff();
}

GAME_SECTION(Render___dupe6) void WidgetTextArea_Render(WidgetTextArea *widget, BoundingRectangle *rcParent, IGE_MTX3 *matrix, float fAlpha)
{
	BoundingRectangle rect;
	FontWindow box;
	f32 width;
	f32 height;
	f32 x;
	f32 y;
	f32 dx;
	f32 dy;
	u32 color;
	u32 shadow;
	s32 flags;
	u8 old;

	if (widget->mp_data->pExternalStringMemory == 0 && widget->mp_data->pExternalStringListHandle == 0) {
		return;
	}
	switch ((unsigned char)widget->mp_data->font_text) {
	case 1:
		FontSet(1);
		break;
	case 2:
		FontSet(0);
		break;
	case 0:
	default:
		FontSet(0);
		break;
	}
	set_rect(&rect);
	iFrame_GetVtable(widget)->GetBoundingRectangle(widget, *rcParent, rect, 1);
	iFrame_RenderDebugRectangle(widget, &rect);
	flags = 0;
	x = rect.m_left;
	y = rect.m_top;
	if (widget->mp_data->m_widget_text_area_control & 1) {
		flags = 1;
		x += half_width(&rect);
	}
	if (!(widget->mp_data->m_widget_text_area_control & 2)) {
		flags |= 2;
		y += half_height(&rect);
	}
	shadow = widget->m_dropshadow_color.m_argb;
	dx = widget->m_dropshadow_offset.m_x;
	dy = widget->m_dropshadow_offset.m_y;
	color = widget->m_color.m_argb;
	if (fAlpha < 0.999f) {
		color = fade(color, fAlpha);
		shadow = fade(shadow, fAlpha);
	}
	if (widget->mp_data->stringListCnt > 0) {
		if (test_bit(widget->mControlFlags, 6)) {
			WidgetTextAreaData *info;

			DisableFontColors();
			old = FontGetClampScale();
			FontClampScale(WidgetTextArea_GetWidgetTextAreaControlFlag(widget, 0x800));
			info = widget->mp_data;
			draw_part(&box, info->m_line_spacing.m_t, y + dy, &width, &info->mSelectedLineX, shadow, info->stringListCnt, info->selectedIdx, rect.m_left + dx, x + dx, info->pExternalStringListHandle, rect.m_top + dy, shadow, rect.m_right + dx, info->Scroll.m_x, &height, info->Scroll.m_y, &info->mSelectedLineY, rect.m_bottom + dy, info->mTextScale, flags);
			FontClampScale(old);
			EnableFontColors();
		}
		{
			WidgetTextAreaData *info;

			old = FontGetClampScale();
			FontClampScale(WidgetTextArea_GetWidgetTextAreaControlFlag(widget, 0x800));
			info = widget->mp_data;
			draw_part(&box, info->m_line_spacing.m_t, y, &width, &info->mSelectedLineX, color, info->stringListCnt, info->selectedIdx, rect.m_left, x, info->pExternalStringListHandle, rect.m_top, info->colorSelected.m_argb, rect.m_right, info->Scroll.m_x, &height, info->Scroll.m_y, &info->mSelectedLineY, rect.m_bottom, info->mTextScale, flags);
			FontClampScale(old);
		}
	} else if (widget->mp_data->m_widget_text_area_control & 0x400) {
		PushScissoring(rect.m_left, rect.m_top, rect.m_right, rect.m_bottom);
		x += widget->mp_data->Scroll.m_x + widget->m_fTextW * 0.5f;
		y += widget->mp_data->Scroll.m_y;
		if (test_bit(widget->mControlFlags, 6)) {
			DisableFontColors();
			old = FontGetClampScale();
			FontClampScale(WidgetTextArea_GetWidgetTextAreaControlFlag(widget, 0x800));
			FontPrint((s32)((x + dx) * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X), (s32)((y + dy - IGE_DRIVER_PS2_FONT_NORMAL_PARAMETRIC_FONTPRINT_OFFSET * widget->mp_data->mTextScale) * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y), widget->mp_data->mTextScale * IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST, widget->mp_data->mTextScale * IGE_DRIVER_PS2_WIDGET_YSCALE_ADJUST, shadow, widget->mp_data->pExternalStringMemory, -1, 1, 0, 0, 0.0f, 0.0f);
			FontClampScale(old);
			EnableFontColors();
		}
		old = FontGetClampScale();
		FontClampScale(WidgetTextArea_GetWidgetTextAreaControlFlag(widget, 0x800));
		FontPrint((s32)(x * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X), (s32)((y - IGE_DRIVER_PS2_FONT_NORMAL_PARAMETRIC_FONTPRINT_OFFSET * widget->mp_data->mTextScale) * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y), widget->mp_data->mTextScale * IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST, widget->mp_data->mTextScale * IGE_DRIVER_PS2_WIDGET_YSCALE_ADJUST, color, widget->mp_data->pExternalStringMemory, -1, 1, 0, 0, 0.0f, 0.0f);
		FontClampScale(old);
		PopScissoring();
	} else {
		if (WidgetTextArea_GetWidgetTextAreaControlFlag(widget, 0x1000)) {
			FPW_auto_accept = 0;
		}
		PushScissoring(rect.m_left, rect.m_top, rect.m_right, rect.m_bottom);
		if (test_bit(widget->mControlFlags, 6)) {
			DisableFontColors();
			old = FontGetClampScale();
			FontClampScale(WidgetTextArea_GetWidgetTextAreaControlFlag(widget, 0x800));
			draw_text(&box, x + dx, &width, rect.m_left + dx, flags, 0.0f, widget->mp_data->m_line_spacing.m_t, widget->mp_data->pExternalStringMemory, rect.m_top + dy, rect.m_right + dx, &height, y + dy, shadow, rect.m_bottom + dy, widget->mp_data->Scroll.m_x, 0.0f, widget->mp_data->Scroll.m_y, 0, widget->mp_data->mTextScale);
			FontClampScale(old);
			EnableFontColors();
		}
		old = FontGetClampScale();
		FontClampScale(WidgetTextArea_GetWidgetTextAreaControlFlag(widget, 0x800));
		draw_text(&box, x, &width, rect.m_left, flags, dx, widget->mp_data->m_line_spacing.m_t, widget->mp_data->pExternalStringMemory, rect.m_top, rect.m_right, &height, y, color, rect.m_bottom, widget->mp_data->Scroll.m_x, dy, widget->mp_data->Scroll.m_y, shadow, widget->mp_data->mTextScale);
		FontClampScale(old);
		PopScissoring();
		FPW_auto_accept = 1;
	}
}

GAME_SECTION(Update___dupe105) bool WidgetTextArea_Update(WidgetTextArea *widget, BoundingRectangle *r)
{
	WidgetTextAreaData *data;
	int mode = (unsigned char)widget->mp_data->font_text;

	switch (mode) {
	case 1:
		FontSet(1);
		break;
	case 2:
		FontSet(0);
		break;
	case 0:
	default:
		FontSet(0);
		break;
	}
	if (widget->mp_data->m_widget_text_area_control & 4) {
		WidgetTextArea_UpdateTextSizes(widget);
		data = widget->mp_data;
		if (data->m_widget_text_area_control & 0x80) {
			WidgetTextArea_UpdateScrolling(widget, &data->Scroll.m_x, widget->Scale.m_x, widget->m_fTextW);
		} else {
			WidgetTextArea_UpdateScrolling(widget, &data->Scroll.m_y, widget->Scale.m_y, widget->m_fTextH);
		}
	}
	return 0;
}

GAME_SECTION(IsATypeOf___dupe7) int WidgetTextArea_IsATypeOf(WidgetTextArea *widget, unsigned int typeId)
{
	int result;

	if (typeId != 3) {
		if (iFrame_id == typeId) {
			result = 1;
		} else {
			result = IsATypeOf_iObject(widget, typeId);
		}
		return result & 0xFF;
	}
	return 1;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00510570,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tswc1 $f0, 0xc($6)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tswc1 $f12, 0x14($4)\n"
	"\tnop\n"
	"\tswc1 $f12, 0x1c($4)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");
