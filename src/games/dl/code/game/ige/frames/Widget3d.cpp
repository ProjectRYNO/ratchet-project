#include "common.h"
#include "game_section.h"
#include "frames.h"
#include "../../gameglobals.h"

extern iFrameVtable Widget3d_2D_vtable __asm__("D_3D3768");

GAME_SECTION(Widget3d_2D) Widget3d_2D *Widget3d_2D_Widget3d_2D(Widget3d_2D *widget)
{
	iFrame_iFrame(widget);
	widget->Rotation.m_t = 0;
	widget->Position.m_x = 0.5f;
	widget->Scale.m_x = 1.0f;
	widget->m_widget_data_source = 0;
	widget->m_widget_id = 0;
	widget->__vtable = &Widget3d_2D_vtable;
	widget->Position.m_y = 0.5f;
	widget->m_color.m_argb = 0x60F00000;
	widget->Scale.m_y = 1.0f;
	widget->mControlFlags |= 0x100;
	return widget;
}

unsigned int Widget3d_2D_id GAME_GP_DATA = 0;
extern int *gNumLocalHeroes;

GAME_SECTION(IsATypeOf___dupe8) int Widget3d_2D_IsATypeOf(Widget3d_2D *widget, unsigned int typeId)
{
	int result;

	if (typeId != Widget3d_2D_id) {
		result = iFrame_IsATypeOfInline(widget, typeId);
		return result;
	}
	return 1;
}

GAME_SECTION(GetId___dupe7) unsigned int Widget3d_2D_GetId(Widget3d_2D *widget)
{
	return Widget3d_2D_id;
}

GAME_SECTION(Render___dupe7) void Widget3d_2D_Render(Widget3d_2D *widget, BoundingRectangle *rGivenRectangle, IGE_MTX3 *matrix, float fAlpha)
{
	float fX;
	float cx;
	float cy;
	Widget2D *pwidget;
	unsigned int iColor;
	float t_frame;
	int frame_id;
	float scale_x;
	float scale_y;
	float theta_radians;
	float frame_intp;

	if (widget->m_widget_data_source == 0) {
		return;
	}
	fX = widget->Position.m_x;
	if ((unsigned char)bootSettings.Wide != 0 && fX == 6.5f && *gNumLocalHeroes == 2) {
		fX = 10.136f;
	}
	cx = (rGivenRectangle->m_right - rGivenRectangle->m_left) * fX + rGivenRectangle->m_left;
	cy = (rGivenRectangle->m_bottom - rGivenRectangle->m_top) * widget->Position.m_y + rGivenRectangle->m_top;
	iColor = widget->m_color.m_argb;
	if (fAlpha < 0.999f) {
		iColor = (iColor & 0xFFFFFF) | ((int)((float)(iColor >> 24) * fAlpha) << 24);
	}
	pwidget = (Widget2D *)widget->m_widget_data_source;
	scale_x = widget->Scale.m_x;
	scale_y = widget->Scale.m_y;
	theta_radians = widget->Rotation.m_t;
	t_frame = widget->m_widget_frame;
	if (pwidget != 0) {
		frame_id = (int)t_frame;
		frame_intp = t_frame - (float)frame_id;
		if (frame_id < pwidget->frame_cnt) {
			if (frame_intp >= 0.001f && frame_id + 1 >= pwidget->frame_cnt) {
				return;
			}
			DrawWidget2D(pwidget, (int)((cx + IGE_DRIVER_PS2_WIDGET_XPOS_ADJUST) * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X), (int)((cy + IGE_DRIVER_PS2_WIDGET_YPOS_ADJUST) * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y),
				scale_x * IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST, scale_y * IGE_DRIVER_PS2_WIDGET_YSCALE_ADJUST,
				FastWrapRot(pwidget->frame_cnt, theta_radians), iColor, t_frame);
		}
	}
}

GAME_SECTION(GetBoundingRectangle___dupe3) void Widget3d_2D_GetBoundingRectangle(Widget3d_2D *widget, BoundingRectangle *rcParent, BoundingRectangle *rcOut)
{
	float size[2];
	float cx = (rcParent->m_right - rcParent->m_left) * widget->Position.m_x + rcParent->m_left;
	float cy = (rcParent->m_bottom - rcParent->m_top) * widget->Position.m_y + rcParent->m_top;
	float w;
	float h;

	size[0] = 1.0f;
	size[1] = 1.0f;
	GetWidget2DScreenSize((Widget2D *)widget->m_widget_data_source, widget->Scale.m_x, widget->Scale.m_y, widget->Rotation.m_t, size[0], size[1], widget->m_widget_frame);
	w = size[0];
	w = w / IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
	h = size[1];
	h = h / IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
	size[0] = w;
	size[1] = h;
	rcOut->m_left = cx - w * 0.5f;
	rcOut->m_right = cx + w * 0.5f;
	rcOut->m_top = cy - h * 0.5f;
	rcOut->m_bottom = cy + h * 0.5f;
}

GAME_SECTION(Update___dupe106) bool Widget3d_2D_Update(Widget3d_2D *widget, BoundingRectangle *r)
{
	widget->mControlFlags = widget->mControlFlags | 0x10000;
	return 0;
}

GAME_SECTION(CopyFrom___dupe9) bool Widget3d_2D_CopyFrom(Widget3d_2D *widget, iObject *from)
{
	if (from->__vtable->IsATypeOf(from, 1) != 0) {
		iFrame_CopyFrom(widget, from);
		widget->m_widget_frame = ((Widget3d_2D *)from)->m_widget_frame;
		widget->m_widget_id = ((Widget3d_2D *)from)->m_widget_id;
		widget->m_widget_data_source = ((Widget3d_2D *)from)->m_widget_data_source;
		return 1;
	}
	return 0;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00510A20,
	"\tswc1 $f12, 0x14($4)\n"
	"\tnop\n"
	"\tswc1 $f12, 0x1c($4)\n"
	"\tnop\n"
	"\tsw $5, 0x50($4)\n"
	"\tnop\n");

GAME_SECTION(_Widget3d_2D) void Widget3d_2D_Destroy(Widget3d_2D *widget, int flags)
{
	widget->__vtable = &__vt_7iObject;
	if ((flags & 1) != 0) {
		__builtin_delete(widget, flags & 1);
	}
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00510A68,
	"\tsw $5, 0x4c($4)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");
