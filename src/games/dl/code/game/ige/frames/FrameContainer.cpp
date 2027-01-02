#include "common.h"
#include "game_section.h"
#include "frames.h"
#include "../../gameglobals.h"

extern iFrameVtable __vt_14FrameContainer;
extern GSMEM GSmem __asm__("GSmem");
extern unsigned int aaClearRegs[] __asm__("aaClearRegs");
extern unsigned int *vu1_bufPtr __asm__("vu1_bufPtr");
extern unsigned char IGE_DRIVER_PS2_bMaskRenderClearZ;
void VU1_addGSregister(unsigned int reg, unsigned long rval, bool bFXRegTrackingAcknowledged) __asm__("VU1_addGSregister");
void SetZ(unsigned int z) __asm__("SetZ");
void ResetZ(void) __asm__("ResetZ");

GAME_SECTION(GetNumberChildren) int FrameContainer_GetNumberChildren(FrameContainer *container)
{
	return container->mp_data.m_current_cell;
}

GAME_SECTION(GetChild) iFrame *FrameContainer_GetChild(FrameContainer *container, int index)
{
	if (index < FrameContainer_GetNumberChildren(container)) {
		return *(iFrame **)((char *)container + index * 4 + 0x40);
	}
	return 0;
}

GAME_SECTION(CopyFrom___dupe4) bool FrameContainer_CopyFrom(FrameContainer *container, iObject *from)
{
	if (from->__vtable->IsATypeOf(from, 8) != 0) {
		iFrame_CopyFrom(container, from);
		CopyFrom_iObject(container, from);
		FastMemCopy___dupe2((char *)container + 0x40, (char *)from + 0x40, 0x1C8);
	}
	return 0;
}

GAME_SECTION(ManageActionEvents___dupe2) bool FrameContainer_ManageActionEvents(FrameContainer *container, Event *r)
{
	return 0;
}

GAME_SECTION(ManageEvent___dupe2) bool FrameContainer_ManageEvent(FrameContainer *container, Event *r)
{
	bool handled = iFrame_ManageEvent(container, r);
	u64 flags;
	int i;

	if (handled && !(r->mEventType & 0x10000)) {
		return handled;
	}
	flags = container->mControlFlags;
	if ((((flags >> 1) & 1) == 0) && r->mTargetWidget == 0) {
		return handled;
	}
	handled = (handled != 0) | (iFrame_GetVtable(container)->ManageActionEvents(container, *r) != 0);
	if ((r->mEventType & 0x10000) && r->mTargetWidget == 0) {
		for (i = 0; i < container->mp_data.m_current_cell; i++) {
			iFrame *child = container->mp_data.m_frame_list[i].m_p;
			handled = (handled != 0) | (iFrame_GetVtable(child)->ManageEvent(child, *r) != 0);
		}
	}
	return handled;
}

GAME_SECTION(AddFrame) bool FrameContainer_AddFrame(FrameContainer *container, HANDLE_ID handleId)
{
	return FrameContainer_InsertFrameAt(container, handleId, container->mp_data.m_current_cell);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_0050C760,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(RemoveAllFrames) void FrameContainer_RemoveAllFrames(FrameContainer *container)
{
	int i;

	for (i = 0; i < container->mp_data.m_current_cell; i++) {
		iFrame_ReleasePtr(&container->mp_data.m_frame_list[i]);
	}
}

GAME_SECTION(AddFrameToContainerAfter___dupe2) bool FrameContainer_AddFrameToContainerAfter(FrameContainer *container, HANDLE_ID frame_to_add, HANDLE_ID id_after)
{
	bool result = 0;
	iFrame *p_frame_after = iFrame_FromHandle(id_after);
	int i;

	if (p_frame_after) {
		for (i = 0; i < container->mp_data.m_current_cell - 1; i++) {
			if (p_frame_after == (container->mp_data.m_frame_list + i)->m_p) {
				result = FrameContainer_InsertFrameAt(container, frame_to_add, i);
				break;
			}
		}
	}
	return result;
}

GAME_SECTION(RemoveFrameFromContainer___dupe2) bool FrameContainer_RemoveFrameFromContainer(FrameContainer *container, HANDLE_ID frame_to_remove)
{
	bool result = 0;
	iFrame *p_frame = iFrame_FromHandle(frame_to_remove);
	int i = 0;

	if (p_frame) {
		while (i < container->mp_data.m_current_cell) {
			if (p_frame == (container->mp_data.m_frame_list + i)->m_p) {
				result = FrameContainer_RemoveFrameAt(container, i);
				break;
			}
			i++;
		}
	}
	return result;
}

GAME_SECTION(RemoveFrameAt) bool FrameContainer_RemoveFrameAt(FrameContainer *container, int pos)
{
	bool result = 0;
	IgeSmartPtr<iFrame> *next;
	int i;

	if (pos >= 0 && pos < container->mp_data.m_current_cell) {
		iFrame_ReleasePtr(&container->mp_data.m_frame_list[pos]);
		if (pos < 0x67) {
			i = pos;
			if (i < container->mp_data.m_current_cell - 1) {
				do {
					next = &container->mp_data.m_frame_list[i + 1];
					iFrame_AssignPtr(next - 1, next->m_p);
					i++;
				} while (i < container->mp_data.m_current_cell - 1);
			}
			iFrame_ReleasePtr(&container->mp_data.m_frame_list[container->mp_data.m_current_cell - 1]);
		}
		result = 1;
		container->mp_data.m_current_cell--;
	}
	return result;
}

GAME_SECTION(InsertFrameAt) bool FrameContainer_InsertFrameAt(FrameContainer *container, HANDLE_ID handle_id, int pos)
{
	bool result = 0;
	iFrame *child;
	int found;
	int i;
	int j;
	iFrame *prev;
	IgeSmartPtr<iFrame> *p;

	if (container->mp_data.m_current_cell < 104) {
		child = iFrame_FromHandle(handle_id);
		if (child) {
			found = 0;
			for (j = 0; j < container->mp_data.m_current_cell; j++) {
				if (container->mp_data.m_frame_list[j].m_p == child) {
					found++;
				}
			}
			if (!found && container->mp_data.m_current_cell >= pos && pos < 104) {
				i = container->mp_data.m_current_cell - 1;
				if (pos == container->mp_data.m_current_cell) {
					p = (IgeSmartPtr<iFrame> *)(((unsigned int)pos << 2) + (unsigned int)container);
				} else {
					for (; i >= pos; i--) {
						IgeSmartPtr<iFrame> *q = &container->mp_data.m_frame_list[i];
						prev = q[0].m_p;
						if (q[1].m_p) {
							DecreaseAsReferenced(q[1].m_p);
						}
						q[1].m_p = prev;
						if (prev) {
							CountAsReferenced(prev);
						}
					}
					p = (IgeSmartPtr<iFrame> *)(((unsigned int)pos << 2) + (unsigned int)container);
				}
				p = (IgeSmartPtr<iFrame> *)((unsigned char *)p + 0x40);
				if (p->m_p) {
					DecreaseAsReferenced(p->m_p);
				}
				p->m_p = child;
				if (child) {
					CountAsReferenced(child);
				}
				result = 1;
				container->mp_data.m_current_cell++;
			}
		}
	}
	return result;
}

GAME_SECTION(FrameContainer) FrameContainer *FrameContainer_FrameContainer(FrameContainer *container)
{
	tFrameContainerData *data;
	BoundingRectangle *rect;
	IgeSmartPtr<iFrame> *frame;
	int i;

	iFrame_iFrame(container);
	data = &container->mp_data;
	container->__vtable = &__vt_14FrameContainer;
	frame = data->m_frame_list;
	i = 0x67;
	do {
		frame->m_p = 0;
		--i;
		++frame;
	} while (i != -1);
	rect = &data->boundingRect;
	data->m_layout_manager.m_p = 0;
	i = 0x67;
	data->boundingRect.m_left = 0;
	frame = &container->mp_data.m_frame_list[103];
	rect->m_top = 0;
	rect->m_right = 1.0f;
	rect->m_translate_x = 0;
	rect->m_bottom = 1.0f;
	rect->m_translate_y = 0;
	do {
		frame->m_p = 0;
		--i;
		--frame;
	} while (i >= 0);
	iFrameLayoutManager *manager = container->mp_data.m_layout_manager.m_p;
	container->mp_data.focus_frame = 0;
	container->mp_data.boundingRect.m_top = 0;
	container->mp_data.boundingRect.m_bottom = 1.0f;
	container->mp_data.boundingRect.m_right = 1.0f;
	container->mp_data.boundingRect.m_left = 0;
	if (manager) {
		DecreaseAsReferenced(manager);
	}
	container->mp_data.m_layout_manager.m_p = 0;
	container->mp_data.m_current_cell = 0;
	FrameContainer_SetFrameContainerControlFlags(container, 1, 0);
	FrameContainer_SetFrameContainerControlFlags(container, 2, 0);
	FrameContainer_SetFrameContainerControlFlags(container, 4, 0);
	FrameContainer_SetFrameContainerControlFlags(container, 8, 0);
	return container;
}

GAME_SECTION(_FrameContainer) void FrameContainer_Destroy(FrameContainer *container, int flags)
{
	iFrameLayoutManager *manager;

	container->__vtable = &__vt_14FrameContainer;
	FrameContainer_RemoveAllFrames(container);
	manager = container->mp_data.m_layout_manager.m_p;
	if (manager != 0) {
		DecreaseAsReferenced(manager);
	}
	container->mp_data.m_layout_manager.m_p = 0;
	container->__vtable = &__vt_7iObject;
	if (flags & 1) {
		__builtin_delete(container);
	}
}

GAME_SECTION(SetFrameContainerControlFlags___dupe2) void FrameContainer_SetFrameContainerControlFlags(FrameContainer *container, unsigned int flags, bool value)
{
	unsigned char *control = &container->mp_data.m_frame_container_control;

	if (value) {
		*control |= flags;
	} else {
		*control &= ~flags;
	}
}

GAME_SECTION(GetFrameContainerControlFlag) bool FrameContainer_GetFrameContainerControlFlag(FrameContainer *container, unsigned int flags)
{
	return (container->mp_data.m_frame_container_control & flags) != 0;
}

GAME_SECTION(SetBoundingRectangle) void FrameContainer_SetBoundingRectangle(FrameContainer *container, float left, float right, float top, float bottom)
{
	container->mp_data.boundingRect.m_left = left;
	container->mp_data.boundingRect.m_right = right;
	container->mp_data.boundingRect.m_top = top;
	container->mp_data.boundingRect.m_bottom = bottom;
}

GAME_SECTION(Render___dupe2) void FrameContainer_Render(FrameContainer *container, BoundingRectangle *rGivenRectangle, IGE_MTX3 *matrix, float fAlpha)
{
	BoundingRectangle rect;
	int childIndex;
	IgeSmartPtr<iFrame> *frameSlot;

	rect.m_left = 0.0f;
	rect.m_top = 0.0f;
	rect.m_right = 1.0f;
	rect.m_bottom = 1.0f;
	rect.m_translate_x = 0.0f;
	rect.m_translate_y = 0.0f;
	iFrame_GetVtable(container)->GetBoundingRectangle(container, *rGivenRectangle, rect, 1);
	if (FrameContainer_GetFrameContainerControlFlag(container, 2) != 0) {
		VU1_addGSregister(0x4E, 0x31000000 | (GSmem.zbuf >> 13), 0);
		VU1_addGSregister(0x4C, ((GSmem.draw >> 13) | 0x80000) | ((long)-1 << 32), 0);
		if (IGE_DRIVER_PS2_bMaskRenderClearZ != 0) {
			vu1_bufPtr[0] = 0x30000015;
			vu1_bufPtr[1] = (unsigned int)aaClearRegs;
			vu1_bufPtr[2] = 0;
			vu1_bufPtr[3] = 0x50000015;
			vu1_bufPtr += 4;
		}
		VU1_addGSregister(0x47, 0x3000D, 0);
		SetZ(0xFFFFFF);
	}
	if (FrameContainer_GetFrameContainerControlFlag(container, 1) != 0) {
		PushScissoring(rect.m_left, rect.m_top, rect.m_right, rect.m_bottom);
		childIndex = 0;
		if (container->mp_data.m_current_cell > 0) {
			frameSlot = container->mp_data.m_frame_list;
			do {
				iFrame_RenderFrame(frameSlot->m_p, &rect, matrix, fAlpha);
				childIndex += 1;
				frameSlot += 1;
			} while (childIndex < container->mp_data.m_current_cell);
		}
		PopScissoring();
	} else {
		childIndex = 0;
		if (container->mp_data.m_current_cell > 0) {
			frameSlot = container->mp_data.m_frame_list;
			do {
				iFrame_RenderFrame(frameSlot->m_p, &rect, matrix, fAlpha);
				childIndex += 1;
				frameSlot += 1;
			} while (childIndex < container->mp_data.m_current_cell);
		}
	}
	if (FrameContainer_GetFrameContainerControlFlag(container, 2) != 0) {
		FrameContainer_GetFrameContainerControlFlag(container, 4);
		VU1_addGSregister(0x4C, 0x80000 | (GSmem.draw >> 13), 0);
		VU1_addGSregister(0x4E, ((GSmem.zbuf >> 13) | 0x31000000) | ((long)0x8000 << 17), 0);
		VU1_addGSregister(0x47, 0x7000D, 0);
		SetZ(0xFFFFF0);
	}
	if (FrameContainer_GetFrameContainerControlFlag(container, 8) != 0) {
		VU1_addGSregister(0x47, 0x3000D, 0);
		ResetZ();
	}
}

GAME_SECTION(Update___dupe102) bool FrameContainer_Update(FrameContainer *container, BoundingRectangle *rGivenRectangle)
{
	BoundingRectangle rect;
	float w;
	float h;
	int frame;
	iFrame *item;

	w = rGivenRectangle->m_right - rGivenRectangle->m_left;
	h = rGivenRectangle->m_bottom - rGivenRectangle->m_top;
	rect = *rGivenRectangle;
	rect.m_left = w * container->mp_data.boundingRect.m_left + rGivenRectangle->m_left;
	rect.m_top = h * container->mp_data.boundingRect.m_top + rGivenRectangle->m_top;
	rect.m_right = w * container->mp_data.boundingRect.m_right + rGivenRectangle->m_left;
	rect.m_bottom = h * container->mp_data.boundingRect.m_bottom + rGivenRectangle->m_top;

	if (container->mp_data.m_layout_manager.m_p != 0) {
		iFrameLayoutManager *manager = container->mp_data.m_layout_manager.m_p;
		((iFrameLayoutManagerVtable *)manager->__vtable)->Update(manager, rect, container->mp_data.m_frame_list);
	} else {
		for (frame = 0; frame < container->mp_data.m_current_cell; frame++) {
			item = container->mp_data.m_frame_list[frame].m_p;
			if (item->mControlFlags & 1) {
				if (!(item->mControlFlags & 0x10000)) {
					iFrame_GetVtable(item)->Update(item, *rGivenRectangle);
				}
			}
		}
	}

	return 1;
}

GAME_SECTION(GetId___dupe3) unsigned int FrameContainer_GetId(FrameContainer *container)
{
	return 8;
}

GAME_SECTION(IsATypeOf___dupe4) int FrameContainer_IsATypeOf(FrameContainer *container, unsigned int typeId)
{
	int result;

	if (typeId == 8) {
		return 1;
	}
	if (iFrame_id == typeId) {
		result = 1;
	} else {
		result = IsATypeOf_iObject(container, typeId);
	}
	return result & 0xFF;
}

GAME_SECTION(FastMemCopy___dupe2) void FastMemCopy___dupe2(void *destination, void *source, int size)
{
	FastMemCopy___dupe2(destination, source, size);
}
