#include "common.h"
#include "game_section.h"
#include "frames.h"

extern iFrameVtable __vt_10WidgetText;
unsigned char IGE_labelScaleRoundingEnabled __asm__("D_220B64") GAME_GP_DATA = 1;
extern unsigned char IGE_labelScaleRoundingFrontendOnly __asm__("D_220B65");
extern int Level;

struct FloatValue {
	float v;
};
extern FloatValue WidgetText_LineHeightRatio __asm__("D_220AFC");
extern FloatValue WidgetText_ScaleY __asm__("IGE_DRIVER_PS2_WIDGET_YSCALE_ADJUST");

static inline unsigned long WidgetText_TestFlagBit(unsigned long flags, int n)
{
	return (flags >> n) & 1;
}

GAME_SECTION(GetId___dupe6) unsigned int WidgetText_GetId(WidgetText *widget)
{
	return 2;
}

GAME_SECTION(CopyFrom___dupe7) bool WidgetText_CopyFrom(WidgetText *widget, iObject *from)
{
	WidgetText *src = (WidgetText *)from;

	if (from->__vtable->IsATypeOf(from, 1) != 0) {
		iFrame_CopyFrom(widget, from);
		widget->mFontTable = src->mFontTable;
		widget->pExternalStringMemory = src->pExternalStringMemory;
		widget->font_FX = src->font_FX;
		widget->m_widget_text_control = src->m_widget_text_control;
		widget->mMaxWidth = src->mMaxWidth;
		widget->mMinimumScale = src->mMinimumScale;
		widget->pointSize = src->pointSize;
		widget->font_text = src->font_text;
		widget->cached_scalex = src->cached_scalex;
		widget->cached_scaley = src->cached_scaley;
		return 1;
	}
	return 0;
}

GAME_SECTION(WidgetText) WidgetText *WidgetText_WidgetText(WidgetText *widget)
{
	iFrame_iFrame(widget);
	widget->__vtable = &__vt_10WidgetText;
	widget->m_color.m_argb = 0x80808080;
	widget->Rotation.m_x = 0;
	widget->Rotation.m_y = 0;
	widget->mFontTable = 0;
	widget->pExternalStringMemory = 0;
	widget->font_FX = 0;
	widget->m_widget_text_control = 0;
	widget->mMaxWidth = 0;
	widget->mMinimumScale = 1.0f;
	widget->cached_scalex = 1.0f;
	widget->pointSize = 0x10;
	widget->cached_scaley = 1.0f;
	widget->font_text = 2;
	SetWidgetTextControlFlags(widget, 2, 1);
	return widget;
}

GAME_SECTION(SetWidgetTextControlFlags) void SetWidgetTextControlFlags(WidgetText *widget, unsigned char flags, bool value)
{
	if (value != 0) {
		widget->m_widget_text_control |= flags;
	} else {
		widget->m_widget_text_control &= ~flags;
	}
}

GAME_SECTION(GetWidgetTextControlFlags) bool GetWidgetTextControlFlags(WidgetText *widget, unsigned char flags)
{
	return (widget->m_widget_text_control & flags) != 0;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_0050E438,
	"\tswc1 $f12, 0x58($4)\n"
	"\tnop\n");

GAME_SECTION(ManageActionEvents___dupe4) bool WidgetText_ManageActionEvents(WidgetText *widget, Event *r)
{
	bool taken = 1;
	unsigned short kind = Event_Kind(r);

	if (kind == 0x6E || kind == 0x3E9) {
		widget->m_color.m_argb = r->mData;
	} else {
		taken = 0;
	}
	return taken;
}

GAME_SECTION(Render___dupe5) void WidgetText_Render(WidgetText *widget, BoundingRectangle *rcParent, IGE_MTX3 *matrix, float fAlpha)
{
	BoundingRectangle rcRender;
	float fX;
	float fY;
	float xpos;
	float ypos;
	unsigned int iColor;
	bool bFontClamp;

	if (widget->pExternalStringMemory != 0) {
		rcRender.m_left = 0.0f;
		rcRender.m_top = 0.0f;
		rcRender.m_right = 1.0f;
		rcRender.m_bottom = 1.0f;
		rcRender.m_translate_x = 0;
		rcRender.m_translate_y = 0;
		iFrame_GetVtable(widget)->GetBoundingRectangle(widget, *rcParent, rcRender, 1);
		iFrame_RenderDebugRectangle(widget, &rcRender);
		fX = rcRender.m_left + (rcRender.m_right - rcRender.m_left) * 0.5f;
		fY = rcRender.m_top + (rcRender.m_bottom - rcRender.m_top) * 0.5f;
		if (WidgetText_TestFlagBit(widget->mControlFlags, 6)) {
			xpos = widget->m_dropshadow_offset.m_x;
			ypos = widget->m_dropshadow_offset.m_y;
			DisableFontColors();
			iColor = widget->m_dropshadow_color.m_argb;
			if (fAlpha < 0.999f) {
				iColor = (iColor & 0xFFFFFF) | ((int)((float)(iColor >> 24) * fAlpha) << 24);
			}
			bFontClamp = FontGetClampScale();
			FontClampScale(GetWidgetTextControlFlags(widget, 2));
			FontPrint((int)((fX + xpos) * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X),
				(int)((fY + ypos - IGE_DRIVER_PS2_FONT_NORMAL_PARAMETRIC_FONTPRINT_OFFSET * widget->Scale.m_x) * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y),
				widget->Scale.m_x * IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST, widget->Scale.m_x * IGE_DRIVER_PS2_WIDGET_YSCALE_ADJUST, iColor, widget->pExternalStringMemory, -1, 1, 0, 0, 0.0f, 0.0f);
			FontClampScale(bFontClamp);
			EnableFontColors();
		}
		iColor = widget->m_color.m_argb;
		if (fAlpha < 0.999f) {
			iColor = (iColor & 0xFFFFFF) | ((int)((float)(iColor >> 24) * fAlpha) << 24);
		}
		bFontClamp = FontGetClampScale();
		FontClampScale(GetWidgetTextControlFlags(widget, 2));
		FontPrint((int)(fX * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X),
			(int)((fY - IGE_DRIVER_PS2_FONT_NORMAL_PARAMETRIC_FONTPRINT_OFFSET * widget->Scale.m_x) * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y),
			widget->Scale.m_x * IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST, widget->Scale.m_x * IGE_DRIVER_PS2_WIDGET_YSCALE_ADJUST, iColor, widget->pExternalStringMemory, -1, 1, 0, 0, 0.0f, 0.0f);
		FontClampScale(bFontClamp);
		EnableFontColors();
	}
}

static inline float WidgetText_FitScaled(char *text, float scale)
{
	if (text != 0 && scale != 0.0f) {
		return FontLenScaled(text, -1, scale * IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST) / IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
	}
	return 0.0f;
}

static inline float WidgetText_LineHeight(float height)
{
	return WidgetText_LineHeightRatio.v * WidgetText_ScaleY.v * height;
}

static inline float WidgetText_Fit(char *text)
{
	return text != 0 ? FontLenScaled(text, -1, IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST) / IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X : 0.0f;
}

GAME_SECTION(FUN_0050e7e0) void WidgetText_GetBoundingRectangle(WidgetText *widget, BoundingRectangle *rcParent, BoundingRectangle *rcOut, bool bAlign)
{
	float scale = widget->Scale.m_x;
	float height = widget->Scale.m_y;
	int old_rounding;

	if (widget->pExternalStringMemory == 0) {
		widget->Scale.m_x = 0.0f;
		widget->Scale.m_y = 0.0f;
	} else {
		switch (widget->font_text) {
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
		if (IGE_labelScaleRoundingEnabled != 0 && (IGE_labelScaleRoundingFrontendOnly == 0 || Level == 0)) {
			old_rounding = FontGetClampScale();
			FontClampScale(GetWidgetTextControlFlags(widget, 2));
			widget->Scale.m_x = WidgetText_FitScaled(widget->pExternalStringMemory, scale);
			widget->Scale.m_y = WidgetText_LineHeight(height);
			FontClampScale(old_rounding);
		} else {
			widget->Scale.m_x = WidgetText_Fit(widget->pExternalStringMemory) * scale;
			widget->Scale.m_y = WidgetText_LineHeight(scale);
		}
	}
	iFrame_GetBoundingRectangle(widget, rcParent, rcOut, bAlign);
	widget->Scale.m_x = scale;
	widget->Scale.m_y = height;
}

GAME_SECTION(func_0050E9E8) bool WidgetText_Update(WidgetText *widget, BoundingRectangle *r)
{
	widget->mControlFlags = widget->mControlFlags | 0x10000;
	return 0;
}

GAME_SECTION(IsATypeOf6) int WidgetText_IsATypeOf(WidgetText *widget, unsigned int typeId)
{
	int result;

	if (typeId != 2) {
		if (iFrame_id == typeId) {
			result = 1;
		} else {
			result = IsATypeOf_iObject(widget, typeId);
		}
		return result & 0xFF;
	}
	return 1;
}

GAME_SECTION(FUN_0050ea48) void WidgetText_Destroy(WidgetText *widget, int flags)
{
	int shouldDelete;

	shouldDelete = flags & 1;
	widget->__vtable = &__vt_7iObject;
	if (shouldDelete != 0) {
		__builtin_delete(widget, shouldDelete);
	}
}

GAME_SECTION(func_0050EA78) unsigned int WidgetTextArea_GetId(WidgetTextArea *widget)
{
	return 3;
}
