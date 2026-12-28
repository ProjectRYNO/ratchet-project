#include "common.h"
#include "game_section.h"
#include "behaviors.h"
#include "../deserializers/deserializers.h"

unsigned char IGE_anim_value_sizes[8] __asm__("D_220AA0") GAME_GP_DATA = { 2, 3, 2, 1, 1, 1, 0, 0 };

GAME_SECTION(GetId) unsigned int KeyFramerBehavior2f_GetId(KeyFramerBehavior2f *behavior)
{
	return 0x10;
}

GAME_SECTION(DeserializeDataPtrs) char *KeyFramerBehavior2f_DeserializeDataPtrs(KeyFramerBehavior2f *behavior, char *where)
{
	unsigned int idx;
	unsigned int count;
	char *result;

	idx = 0xFFFF;
	count = 0;
	result = 0;
	FetchControlBlock(where, idx, count);
	where += 4;
	idx--;
	if (idx < 6 && count != 0) {
		behavior->m_duration = *(float *)where;
		behavior->m_ptr_times[idx] = (float *)(where + 4);
		behavior->m_ptr_data[idx] = where + count * 4 + 4;
		behavior->m_number_keys[idx] = count;
		if (idx == 3) {
			result = (char *)behavior->m_ptr_data[3] + IGE_anim_value_sizes[3] * 4;
		} else if (idx == 4) {
			result = (char *)behavior->m_ptr_times[4] + count * IGE_anim_value_sizes[4] * 4;
		} else {
			result = (char *)behavior->m_ptr_data[idx] + count * IGE_anim_value_sizes[idx] * 4;
		}
	}
	return result;
}

GAME_SECTION(KeyFramerBehavior2f) KeyFramerBehavior2f *KeyFramerBehavior2f_KeyFramerBehavior2f(KeyFramerBehavior2f *behavior,
	void *dige_ram, iFrame *pframe_to_mod)
{
	int id;
	char *data;
	char *p;
	int num;
	int i;

	iObject_iObject(behavior);
	behavior->m_time_channel.m_t = 0;
	behavior->m_object_to_mod = 0;
	behavior->mTimeChannel.m_t = 0;
	behavior->m_frame_to_mod = pframe_to_mod;
	behavior->__vtable = &__vt_19KeyFramerBehavior2f;
	FastMemSet(behavior->m_ptr_times, 0, sizeof(behavior->m_ptr_times));
	FastMemSet(behavior->m_ptr_data, 0xFF, sizeof(behavior->m_ptr_data));
	FastMemSet(behavior->m_number_keys, 0, sizeof(behavior->m_number_keys));
	id = pframe_to_mod->m_animation_id;
	if (pframe_to_mod != 0 && id >= 0 && (data = FindAnimationGroup(dige_ram, id)) != 0) {
		i = 0;
		p = data;
		num = IGE_GetInt(p);
		p += 4;
		for (; p != 0 && i < num; i++) {
			p = KeyFramerBehavior2f_DeserializeDataPtrs(behavior, p);
		}
		behavior->refCount = 1;
	} else {
		behavior->m_frame_to_mod = 0;
		behavior->refCount = 0;
	}
	return behavior;
}

GAME_SECTION(SetCurrentFrame) void KeyFramerBehavior2f_SetCurrentFrame(KeyFramerBehavior2f *behavior, float frame)
{
	int frame_count = (int)(behavior->m_duration * (float)GetCurrentFps(Engine_GetInstance()));
	float ratio;

	if (frame_count <= 0) {
		ratio = 0.0f;
	} else {
		float t = frame_count;

		ratio = 1.0f;
		if (!(t <= frame)) {
			ratio = frame;
			ratio = ratio / t;
		}
	}
	((iBehaviorVtable *)behavior->__vtable)->SetCurrentTime((iBehavior *)behavior, ratio);
}

typedef union Key {
	Channel2f point;
	tARGB color;
} __attribute__((aligned(16))) Key;

static inline void Key_SetPoint(Key *key, float x, float y)
{
	key->point.m_x = x;
	key->point.m_y = y;
}

GAME_SECTION(SetCurrentTime) void KeyFramerBehavior2f_SetCurrentTime(KeyFramerBehavior2f *behavior, float t)
{
	int i;

	if (behavior->m_frame_to_mod != 0) {
		if (t < 0.0f || 1.0f < t) {
			return;
		}
		for (i = 0; i < 6; i++) {
			if (behavior->m_ptr_times[i] != 0) {
				int prev = 0;
				int next;
				int key;
				int stride;
				float *times;
				float *values;
				float frac;
				Key from;
				Key position;
				Key size;
				Key color;
				float scale;
				Widget3d_2D *object;

				behavior->mTimeChannel.m_t = t;
				next = 0;
				for (key = 0; behavior->m_ptr_times[i][key] >= 0.0f; key++) {
					if (next < behavior->m_number_keys[i] && behavior->m_ptr_times[i][key] <= behavior->mTimeChannel.m_t) {
						prev = next;
						next = prev + 1;
					} else {
						break;
					}
				}
				stride = IGE_anim_value_sizes[i];
				times = behavior->m_ptr_times[i];
				values = (float *)behavior->m_ptr_data[i];
				frac = (behavior->mTimeChannel.m_t - times[prev]) / (times[next] - times[prev]);
				scale = 0.0f;
				object = SafeDownCast_Widget3d_2D((iObject *)behavior->m_frame_to_mod);
				switch (i) {
				case 0:
					Key_SetPoint(&from, values[prev * stride], values[prev * stride + 1]);
					Key_SetPoint(&position, values[next * stride], values[next * stride + 1]);
					Channel2f_Interpolate(frac, &behavior->m_frame_to_mod->Position, &from.point, &position.point);
					break;
				case 2:
					Key_SetPoint(&from, values[prev * stride], values[prev * stride + 1]);
					Key_SetPoint(&size, values[next * stride], values[next * stride + 1]);
					Channel2f_Interpolate(frac, &behavior->m_frame_to_mod->Scale, &from.point, &size.point);
					break;
				case 5:
					from.color = ((tARGB *)values)[prev * stride];
					color.color = ((tARGB *)values)[next * stride];
					ChannelARGB_Interpolate(frac, &behavior->m_frame_to_mod->m_color, (ChannelARGB *)&from.color, (ChannelARGB *)&color.color);
					break;
				case 3: {
	int visible = IGE_GetVisibility((unsigned int *)values, prev);
					iFrame *target = behavior->m_frame_to_mod;

					if (visible) {
						*(unsigned int *)&target->mControlFlags |= 1;
					} else {
						*(int *)&target->mControlFlags &= ~1;
					}
					break;
				}
				case 4:
					if (object != 0) {
						float low, high;

						low = times[prev * stride];
						high = times[prev * stride + 1];
						Channel1f_Interpolate(frac, (Channel1f *)&scale, (Channel1f *)&low, (Channel1f *)&high);
						object->m_widget_frame = scale;
					}
					break;
				}
			}
		}
	} else {
		behavior->refCount = 0;
	}
}

GAME_SECTION(IsATypeOf) bool KeyFramerBehavior2f_IsATypeOf(KeyFramerBehavior2f *behavior, unsigned int typeID)
{
	if (typeID == 0x10) {
		return 1;
	}
	return IsATypeOf_iObject(behavior, typeID);
}

GAME_SECTION(SafeDownCast_Widget3d_2D_) Widget3d_2D *SafeDownCast_Widget3d_2D(iObject *p)
{
	if (p && p->__vtable->IsATypeOf(p, Widget3d_2D_id)) {
		return (Widget3d_2D *)p;
	}
	return 0;
}

GAME_SECTION(_KeyFramerBehavior2f) void KeyFramerBehavior2f_Destroy(KeyFramerBehavior2f *behavior, int flags)
{
	behavior->__vtable = &__vt_7iObject;
	if (flags & 1) {
		__builtin_delete(behavior, flags & 1);
	}
}

GAME_SECTION(CopyFrom) bool KeyFramerBehavior2f_CopyFrom(KeyFramerBehavior2f *behavior, iObject *p)
{
	return 0;
}
