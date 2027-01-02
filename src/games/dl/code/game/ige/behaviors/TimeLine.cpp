#include "common.h"
#include "game_section.h"
#include "behaviors.h"

extern unsigned int IGE_anim_type_id __asm__("D_220A90");

static inline iObject *TimeLine_LookupAnimation(int id)
{
	iObject *object = GetObject(Engine_GetCurrentCanvas(Engine_GetInstance()), id);

	if (object != 0 && object->__vtable->IsATypeOf(object, IGE_anim_type_id) != 0) {
		return object;
	}
	return 0;
}

GAME_SECTION(Update___dupe98) void TimeLine_Update(TimeLine *timeline, unsigned int dt)
{
	float ratio;
	int i;
	int count;
	iObject *object;

	if (timeline->m_done) {
		return;
	}
	if (timeline->m_direction > 0) {
		timeline->m_time += dt;
		if (timeline->m_mode != 0) {
			if (timeline->m_mode == 2 && timeline->m_time >= timeline->m_duration) {
				timeline->m_time -= dt;
				timeline->m_direction = (timeline->m_direction == 1) ? -1 : 1;
			} else {
				timeline->m_time = (timeline->m_time < timeline->m_duration) ? timeline->m_time
					: timeline->m_time % timeline->m_duration;
			}
		} else {
			timeline->m_time = (timeline->m_time < timeline->m_duration) ? timeline->m_time : timeline->m_duration;
		}
	} else if (timeline->m_direction < 0) {
		if (timeline->m_time < dt) {
			if (timeline->m_mode != 0) {
				if (timeline->m_mode == 2) {
					timeline->m_time += dt;
					timeline->m_direction = (timeline->m_direction == 1) ? -1 : 1;
				}
				timeline->m_time = timeline->m_duration - dt % timeline->m_time;
			} else {
				timeline->m_time = 0;
			}
		} else {
			timeline->m_time -= dt;
		}
	}
	ratio = (float)timeline->m_time / (float)timeline->m_duration;
	count = timeline->m_ids.m_size;
	for (i = 0; i < count; i++) {
		object = TimeLine_LookupAnimation(*(int *)GetCell(&timeline->m_ids, i));
		if (object != 0) {
			((iBehaviorVtable *)object->__vtable)->SetCurrentTime((iBehavior *)object, ratio);
		}
	}
	if (timeline->m_mode == 1) {
		return;
	}
	if ((timeline->m_time == 0 && timeline->m_direction < 0)
		|| (timeline->m_time >= timeline->m_duration && timeline->m_direction > 0)) {
		if (timeline->m_mode == 0) {
			if (timeline->m_on_end != 0) {
				timeline->m_on_end(0, timeline->m_direction);
			}
			timeline->m_done = 1;
		} else {
			timeline->m_direction = (timeline->m_direction == 1) ? -1 : 1;
		}
	}
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004FF870,
	"\tsw $3, 0x0($4)\n"
	"\tnop\n"
	"\tsltiu $2, $2, 0x1\n"
	"\tnop\n");

GAME_SECTION(GetCell) int *GetCell(ArrayList<int> *list, int cell)
{
	if (cell < list->m_size) {
		return &list->m_data[cell];
	}
	return 0;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004FF8A8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tswc1 $f1, 0x8($4)\n"
	"\tnop\n"
	"\tswc1 $f4, 0xc($4)\n"
	"\tnop\n"
	"\tswc1 $f0, 0xc($4)\n"
	"\tnop\n");
