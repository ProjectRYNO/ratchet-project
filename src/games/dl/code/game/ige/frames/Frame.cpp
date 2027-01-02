#include "common.h"
#include "game_section.h"
#include "frames.h"


unsigned int iFrame_id GAME_GP_DATA = 0;

GAME_SECTION(iFrame) iFrame *iFrame_iFrame(iFrame *frame)
{
	unsigned int flags;

	iObject_iObject(frame);
	flags = frame->mControlFlags;
	flags |= 0x1;
	flags = (int)flags & -3;
	flags |= 0xC;
	flags = (int)flags & -0x21;
	flags = (int)flags & -0x11;
	flags = (int)flags & -0x41;
	flags = (int)flags & -0x81;
	frame->m_rotation.m_t = 0;
	frame->Position.m_x = 0;
	frame->Position.m_y = 0;
	frame->Scale.m_x = 0;
	frame->Scale.m_y = 0;
	frame->m_dropshadow_offset.m_x = 0;
	frame->m_dropshadow_offset.m_y = 0;
	frame->Alpha.m_t = 0;
	frame->__vtable = &__vt_6iFrame;
	frame->m_color.m_argb = 0x80808080;
	frame->m_dropshadow_color.m_argb = 0x80808080;
	flags = (int)flags & -0x101;
	frame->mControlFlags = flags;
	iFrame_SetAlignmentFlag(frame, 3, 3);
	frame->Alpha.m_t = 1.0f;
	frame->Position.m_x = 0.5f;
	frame->Position.m_y = 0.5f;
	frame->Scale.m_x = 1.0f;
	frame->Scale.m_y = 1.0f;
	frame->m_dropshadow_offset.m_x = 0.00390625f;
	frame->m_dropshadow_offset.m_y = 0.0048076925f;
	frame->m_dropshadow_color.m_argb = 0x40000000;
	frame->m_color.m_argb = 0xFFFFFFFF;
	frame->m_animation_id = -1;
	frame->m_event_listen_toc = 0;
	return frame;
}

GAME_SECTION(CopyFrom___dupe3) bool iFrame_CopyFrom(iFrame *frame, iObject *from)
{
	if (from->__vtable->IsATypeOf(from, 1)) {
		CopyFrom_iObject(frame, from);
		frame->mControlFlags = ((iFrame *)from)->mControlFlags;
		frame->m_rotation = ((iFrame *)from)->m_rotation;
		frame->Position = ((iFrame *)from)->Position;
		frame->Scale = ((iFrame *)from)->Scale;
		frame->m_dropshadow_offset = ((iFrame *)from)->m_dropshadow_offset;
		frame->m_color = ((iFrame *)from)->m_color;
		frame->m_dropshadow_color = ((iFrame *)from)->m_dropshadow_color;
		return 1;
	}
	return 0;
}

GAME_SECTION(SetAlignmentFlag) void iFrame_SetAlignmentFlag(iFrame *frame, unsigned int x_align, unsigned int y_align)
{
	frame->mControlFlags = (((frame->mControlFlags & 0xFFFFF9FF) | (x_align << 9)) & 0xFFFFE7FF) | (y_align << 0xB);
}

GAME_SECTION(ManageActionEvents) bool iFrame_ManageActionEvents(iFrame *frame, Event *r)
{
	bool result = 1;

	switch (Event_Kind(r)) {
	case 0x6B:
		if (r->mData != 0) {
			frame->mControlFlags |= 1;
		} else {
			frame->mControlFlags = (int)frame->mControlFlags & -2;
		}
		break;
	case 0x6C:
		if (r->mData != 0) {
			frame->mControlFlags |= 2;
		} else {
			frame->mControlFlags = (int)frame->mControlFlags & -3;
		}
		break;
	default:
		result = 0;
		break;
	}
	return result;
}

GAME_SECTION(ManageEvent) bool iFrame_ManageEvent(iFrame *frame, Event *r)
{
	bool result_managed_an_event = 0;
	unsigned int counter;
	int i;
	bool respond_with_this_list;
	EventArray *pEventArray;

	if (!(frame->mControlFlags & 2) && !r->mTargetWidget) {
		goto done;
	}
	result_managed_an_event = iFrame_ManageActionEvents(frame, r);
	if (frame->m_event_listen_toc) {
		for (counter = 0; frame->m_event_listen_toc->m_array[counter]; counter++) {
			pEventArray = frame->m_event_listen_toc->m_array[counter];
			respond_with_this_list = 0;
			if (Event_Kind(r) == 1) {
				if (Event_Kind(&pEventArray->m_events[0]) == 1 && (r->mData & pEventArray->m_events[0].mData)) {
					respond_with_this_list = 1;
				}
			} else if (Event_Kind(&pEventArray->m_events[0]) == Event_Kind(r)) {
				respond_with_this_list = 1;
			}
			if (respond_with_this_list) {
				result_managed_an_event = 1;
				for (i = 0; i < 15 && Event_Kind(&pEventArray->m_events[i + 1]); i++) {
					Enqueue(GetCurrentEventQueue(Engine_GetInstance()), &pEventArray->m_events[i + 1]);
				}
			}
		}
	}
	if (!result_managed_an_event) {
		iFrame_GetVtable(frame)->ManageActionEvents(frame, *r);
	}
done:
	return result_managed_an_event;
}

GAME_SECTION(RenderFrame) void iFrame_RenderFrame(iFrame *frame, BoundingRectangle *rGivenArea, IGE_MTX3 *matrix, float fAlpha)
{
	float alpha;

	if ((frame->mControlFlags & 1) && (fAlpha > 0.001f)) {
		alpha = frame->Alpha.m_t;
		if (alpha > 0.001f) {
			if (alpha < 0.999f) {
				fAlpha *= alpha;
			}
			iFrame_GetVtable(frame)->Render(frame, *rGivenArea, *matrix, fAlpha);
		}
	}
	if (frame->mControlFlags & 0x4000) {
		DoTextureUploads();
		SetupTextureUploadTag();
	}
}

GAME_SECTION(RenderDebugRectangle) void iFrame_RenderDebugRectangle(iFrame *frame, BoundingRectangle *rGivenArea)
{
}

GAME_SECTION(GetBoundingRectangle___dupe2) void iFrame_GetBoundingRectangle(iFrame *frame, BoundingRectangle *rcParent, BoundingRectangle *rcOut, bool bAlign)
{
	float fHalf;
	float x;
	float x2;
	unsigned int h;
	unsigned int v;

	x = rcParent->m_left + frame->Position.m_x;
	rcOut->m_left = x;
	rcOut->m_top = rcParent->m_top + frame->Position.m_y;
	x2 = x + frame->Scale.m_x;
	rcOut->m_right = x2;
	rcOut->m_bottom = rcOut->m_top + frame->Scale.m_y;
	rcOut->m_translate_x = 0.0f;
	rcOut->m_translate_y = 0.0f;
	if (bAlign) {
		h = (frame->mControlFlags >> 9) & 3;
		v = (frame->mControlFlags >> 11) & 3;
		if (h != 2) {
			if (h == 3) {
				fHalf = frame->Scale.m_x * 0.5f;
				rcOut->m_left = x - fHalf;
				rcOut->m_right = x2 - fHalf;
				rcOut->m_translate_x = -fHalf;
			}
		} else {
			rcOut->m_left = x - frame->Scale.m_x;
			rcOut->m_right = x2 - frame->Scale.m_x;
			rcOut->m_translate_x = -frame->Scale.m_x;
		}
		if (v != 2) {
			if (v == 3) {
				fHalf = frame->Scale.m_y * 0.5f;
				rcOut->m_top = rcOut->m_top - fHalf;
				rcOut->m_bottom = rcOut->m_bottom - fHalf;
				rcOut->m_translate_y = -fHalf;
			}
		} else {
			rcOut->m_top = rcOut->m_top - frame->Scale.m_y;
			rcOut->m_bottom = rcOut->m_bottom - frame->Scale.m_y;
			rcOut->m_translate_y = -frame->Scale.m_y;
		}
	}
}

GAME_SECTION(_iFrame) void iFrame_Destroy(iFrame *frame, int flags)
{
	int shouldDelete;

	shouldDelete = flags & 1;
	frame->__vtable = &__vt_7iObject;
	if (shouldDelete != 0) {
		__builtin_delete(frame, shouldDelete);
	}
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_0050C4E0,
	"\tswc1 $f12, 0x24($4)\n"
	"\tnop\n"
	"\tswc1 $f1, 0x0($6)\n"
	"\tnop\n"
	"\tsw $5, 0xc($4)\n"
	"\tnop\n"
	"\tsw $2, 0xc($4)\n"
	"\tnop\n"
	"\tsw $3, 0x0($6)\n"
	"\tnop\n"
	"\tswc1 $f12, 0x14($4)\n"
	"\tnop\n"
	"\tswc1 $f1, 0x0($6)\n"
	"\tnop\n"
	"\tswc1 $f12, 0x1c($4)\n"
	"\tnop\n"
	"\tswc1 $f1, 0x0($6)\n"
	"\tnop\n");

GAME_SECTION(GetId___dupe2) unsigned int iFrame_GetId(iFrame *frame)
{
	return iFrame_id;
}

GAME_SECTION(IsATypeOf___dupe3) bool iFrame_IsATypeOf(iFrame *frame, unsigned int typeId)
{
	bool result;

	if (iFrame_id != typeId) {
		result = IsATypeOf_iObject(frame, typeId);
	} else {
		result = 1;
	}
	return result;
}
