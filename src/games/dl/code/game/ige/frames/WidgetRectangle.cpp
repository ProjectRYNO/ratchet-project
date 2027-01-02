// GAME_EXTRA_FLAGS: -ffast-math
#include "common.h"
#include "game_section.h"
#include "frames.h"

extern iFrameVtable WidgetRectangle_vtable __asm__("D_3D3698");

GAME_SECTION(WidgetRectangle) WidgetRectangle *WidgetRectangle_WidgetRectangle(WidgetRectangle *widget)
{
	iFrame_iFrame(widget);
	widget->__vtable = &WidgetRectangle_vtable;
	widget->Rotation.m_t = 0;
	widget->mp_datasource = 0;
	widget->color1.m_argb = 0x80808080;
	widget->color2.m_argb = 0x80808080;
	widget->Scale.m_x = 0.5f;
	widget->color3.m_argb = 0x80808080;
	widget->Scale.m_y = 0.5f;
	WidgetRectangle_SetTexture(widget, 0);
	widget->m_frame = 0;
	widget->m_renderstate = 0;
	widget->m_fade_frame = 0;
	widget->m_total_fade_frames = 10;
	WidgetRectangle_SetVertexColors(widget, 0x80808080, 0, 0, 0);
	return widget;
}

unsigned int WidgetRectangle_id GAME_GP_DATA = 0;

GAME_SECTION(CopyFrom___dupe6) bool WidgetRectangle_CopyFrom(WidgetRectangle *widget, iObject *from)
{
	WidgetRectangle *src = (WidgetRectangle *)from;

	if (from->__vtable->IsATypeOf(from, 1)) {
		iFrame_CopyFrom(widget, from);
		widget->mControlFlags = src->mControlFlags;
		widget->m_rotation = src->m_rotation;
		widget->Position = src->Position;
		widget->Scale = src->Scale;
		widget->m_dropshadow_offset = src->m_dropshadow_offset;
		widget->m_color = src->m_color;
		widget->m_dropshadow_color = src->m_dropshadow_color;
		widget->Rotation = src->Rotation;
		widget->color1 = src->color1;
		widget->color2 = src->color2;
		widget->color3 = src->color3;
		widget->mTextureId = src->mTextureId;
		widget->m_frame = src->m_frame;
		widget->m_total_fade_frames = src->m_total_fade_frames;
		widget->m_fade_frame = src->m_fade_frame;
		widget->m_renderstate = src->m_renderstate;
		widget->mp_datasource = src->mp_datasource;
		return 1;
	}
	return 0;
}

GAME_SECTION(SetTexture___dupe2) void WidgetRectangle_SetTexture(WidgetRectangle *widget, int value)
{
	DataSource *source;

	if ((widget->mTextureId != value) && ((widget->mTextureId = value) != 0) && (source = widget->mp_datasource, source != 0)) {
		if ((source->m_state ^ 4) == 0) {
			source->__vtable->AbortLastRequest(source);
		}
		if (widget->mControlFlags & 0x8000) {
			widget->m_renderstate = 4;
			return;
		}
		widget->mp_datasource->__vtable->RequestData(widget->mp_datasource, value - 1);
	}
}

GAME_SECTION(ManageActionEvents___dupe3) bool WidgetRectangle_ManageActionEvents(WidgetRectangle *widget, Event *r)
{
	bool result = 1;
	unsigned short code = Event_Kind(r);

	if (code == 0x6E) {
		int v = r->mData;
		WidgetRectangle_SetVertexColors(widget, v, v, v, v);
	} else if (code == 0x44D) {
		int v = r->mData;
		WidgetRectangle_SetVertexColors(widget, v, v, v, v);
	} else {
		result = 0;
	}
	return result;
}

GAME_SECTION(IsATypeOf___dupe6) int WidgetRectangle_IsATypeOf(WidgetRectangle *widget, unsigned int typeId)
{
	int result;

	if (typeId != WidgetRectangle_id) {
		result = iFrame_IsATypeOfInline(widget, typeId);
		return result;
	}
	return 1;
}

GAME_SECTION(GetId___dupe5) unsigned int WidgetRectangle_GetId(WidgetRectangle *widget)
{
	return WidgetRectangle_id;
}

GAME_SECTION(SetDataSource___dupe2) void WidgetRectangle_SetDataSource(WidgetRectangle *widget, DataSource &r)
{
	WidgetRectangle_SetVertexColors(widget, 0x80808080, 0x80808080, 0x80808080, 0x80808080);
	widget->mp_datasource = &r;
}

GAME_SECTION(SetVertexColors___dupe2) void WidgetRectangle_SetVertexColors(WidgetRectangle *widget, unsigned int topleft, unsigned int topright, unsigned int botleft, unsigned int botright)
{
	widget->m_color.m_argb = topleft;
	widget->color1.m_argb = topright;
	widget->color2.m_argb = botleft;
	widget->color3.m_argb = botright;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_0050DE30,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

static inline float WidgetRectangle_Clamp(float x, float low, float high)
{
	x = x > high ? high : x;
	return x < low ? low : x;
}

static inline unsigned long WidgetRectangle_TestFlagBit(unsigned long flags, int n)
{
	return (flags >> n) & 1;
}

static inline int WidgetRectangle_Playing(DataSource *anim, int state)
{
	return anim->m_state == state;
}

static inline void WidgetRectangle_SetQuad(vec2 *points, float x0, float y0, float x1, float y1)
{
	PackQuadLTRB(points, x0, y0, x1, y1);
}

static inline void WidgetRectangle_MoveQuad(vec2 *points, float x, float y)
{
	TranslatePoints(points, 4, x, y);
}

static inline void WidgetRectangle_ScaleQuad(vec2 *points, float x, float y)
{
	ScalePoints(points, 4, x, y);
}

static inline void WidgetRectangle_TurnQuad(vec2 *points, float angle)
{
	RotatePoints(points, 4, angle);
}

static inline void WidgetRectangle_DrawQuad(vec2 *points, DrawParams *sprite)
{
	DrawQuad(points, sprite);
}

GAME_SECTION(Render___dupe4) void WidgetRectangle_Render(WidgetRectangle *widget, BoundingRectangle *rcParent, IGE_MTX3 *matrix, float fAlpha)
{
	BoundingRectangle rect;
	vec2 quad[4];
	DrawParams sprite;
	WidgetRectangleFadeView *fade = (WidgetRectangleFadeView *)widget;

	if (widget->mp_datasource != 0) {
		switch (fade->m_renderstate) {
		case 0:
			fade->m_fade_frame = 0;
			break;
		case 4:
			fade->m_fade_frame++;
			if (fade->m_total_fade_frames < fade->m_fade_frame) {
				fade->m_fade_frame = fade->m_total_fade_frames;
				fade->m_renderstate = 2;
			}
			fAlpha *= fade->m_total_fade_frames - fade->m_fade_frame;
			fAlpha /= fade->m_total_fade_frames;
			break;
		case 2:
			widget->mp_datasource->__vtable->RequestData(widget->mp_datasource, widget->mTextureId - 1);
			fade->m_renderstate = 3;
		case 3:
			fade->m_fade_frame = fade->m_total_fade_frames;
			if (WidgetRectangle_Playing(widget->mp_datasource, 2)) {
				fade->m_renderstate = 1;
			}
			fAlpha = 0.0f;
			break;
		case 1:
			fade->m_fade_frame--;
			if (fade->m_fade_frame == 0) {
				fade->m_renderstate = 0;
				fade->m_fade_frame = 0;
			}
			fAlpha *= fade->m_total_fade_frames - fade->m_fade_frame;
			fAlpha /= fade->m_total_fade_frames;
			break;
		}
		if (fAlpha < 0.001f) {
			return;
		}
	}
	rect.m_left = 0.0f;
	rect.m_top = 0.0f;
	rect.m_right = 1.0f;
	rect.m_bottom = 1.0f;
	rect.m_translate_x = 0.0f;
	rect.m_translate_y = 0.0f;
	iFrame_GetVtable(widget)->GetBoundingRectangle(widget, *rcParent, rect, 1);
	iFrame_RenderDebugRectangle(widget, &rect);
	sprite.iUsing = 0;
	if (fAlpha < 0.999f) {
		sprite.iUsing = 2;
		sprite.fFade = WidgetRectangle_Clamp(fAlpha, 0.0f, 1.0f);
	}
	WidgetRectangle_SetQuad(quad, rect.m_left, rect.m_top, rect.m_right, rect.m_bottom);
	if (widget->m_rotation.m_t != 0.0f) {
		float x = rect.m_left;
		float y = rect.m_top;

		x += (rect.m_right - x) * 0.5f;
		y += (rect.m_bottom - y) * 0.5f;
		WidgetRectangle_MoveQuad(quad, -x, -y);
		WidgetRectangle_ScaleQuad(quad, 1.0f, 0.75000185f);
		WidgetRectangle_TurnQuad(quad, widget->m_rotation.m_t);
		WidgetRectangle_ScaleQuad(quad, 1.0f, 1.33333f);
		WidgetRectangle_MoveQuad(quad, x, y);
	}
	if (widget->mTextureId != 0) {
		if (widget->mp_datasource != 0) {
			if (!WidgetRectangle_Playing(widget->mp_datasource, 2) || !((DataSourceVtableView *)widget->mp_datasource->__vtable)->GetFrame(widget->mp_datasource)) {
				return;
			}
			sprite.pImage = (void *)((DataSourceVtableView *)widget->mp_datasource->__vtable)->GetFrame(widget->mp_datasource);
			sprite.iIcon = 0;
			sprite.iUsing |= 1;
		} else {
			sprite.iIcon = GetIconFrame(widget->mTextureId, widget->m_frame);
			sprite.pImage = 0;
			sprite.iUsing |= 1;
		}
	}
	if (WidgetRectangle_TestFlagBit(widget->mControlFlags, 6)) {
		float x = widget->m_dropshadow_offset.m_x;
		float y = widget->m_dropshadow_offset.m_y;

		sprite.fShadowX = x;
		sprite.iShadowColor = widget->m_dropshadow_color.m_argb;
		sprite.fShadowY = y;
		sprite.iUsing |= 4;
	}
	if (widget->color1.m_argb != 0) {
		sprite.vColors[0] = widget->m_color.m_argb;
		sprite.vColors[1] = widget->color1.m_argb;
		sprite.vColors[2] = widget->color2.m_argb;
		sprite.vColors[3] = widget->color3.m_argb;
		sprite.iUsing |= 8;
	} else {
		unsigned int color = widget->m_color.m_argb;

		sprite.vColors[0] = sprite.vColors[1] = sprite.vColors[2] = sprite.vColors[3] = color;
		sprite.iUsing |= 8;
	}
	WidgetRectangle_DrawQuad(quad, &sprite);
}

GAME_SECTION(Update___dupe104) bool WidgetRectangle_Update(WidgetRectangle *widget, BoundingRectangle *r)
{
	int kind;
	DataSource *source;

	if (widget->mTextureId != 0) {
		source = widget->mp_datasource;
		if ((source != 0) && ((kind = source->m_state, ((kind ^ 1) == 0)) || ((kind ^ 8) == 0))) {
			source->__vtable->RequestData(source, widget->mTextureId - 1);
		}
	}
	return 0;
}

GAME_SECTION(_WidgetRectangle) void WidgetRectangle_Destroy(WidgetRectangle *widget, int flags)
{
	int shouldDelete;

	widget->__vtable = &__vt_7iObject;
	shouldDelete = flags & 1;
	if (shouldDelete != 0) {
		__builtin_delete(widget, shouldDelete);
	}
}
