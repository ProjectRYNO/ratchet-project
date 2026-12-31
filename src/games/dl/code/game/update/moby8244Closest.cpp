// GAME_EXTRA_FLAGS: -G16 -fno-gcse
#include "common.h"
#include "update/stickVars.h"
#include "game_section.h"
#include "../mobyutil.h"
#include "../mathfunc_inline.h"

void Sticky_SetClosestPrim(vec4, stickVars_t &) __asm__("Sticky_SetClosestPrim");
void *GetMobyShadowVolumesAndJoints(moby *) __asm__("GetMobyShadowVolumesAndJoints");

static inline float stickyLengthSquared(s128 delta)
{
	s128 saved[1];
	saved[0] = vecSum3SelfFree(vecSquareFree(delta), vecOneFree());
	return vecXFloatVu(saved[0]);
}

GAME_SECTION(Sticky_SetClosestPrim)
void Sticky_SetClosestPrim(vec4 pos, stickVars_t &stickVars)
{
	if (!stickVars.pTarget)
		return;
	int *svJoints = (int *)GetMobyShadowVolumesAndJoints(stickVars.pTarget);
	if (!svJoints)
		return;
	u8 *list = (u8 *)svJoints + 0x30;
	float best = 10000.0f;
	for (int i = 0; i < *svJoints; ++i) {
		vec4f *v = (vec4f *)list;
		if (*(short *)list == 0) {
			float distance;
			if (!list)
				distance = -1.0f;
			else {
				s128 point = wordsJoinXyZw(FLOATS_LOAD_PAIR(v[1].x, v[1].y), FLOATS_LOAD_PAIR(v[1].z, v[1].w));
				distance = stickyLengthSquared(vecSub3Free(point, vecFromBitsFree(pos.v)));
			}
			if (distance < best) {
				stickVars.volumeIdx = i;
				best = distance;
				stickVars.jointIdx = *(u16 *)(list + 8);
			}
			list += 0x20;
		} else if (*(short *)list == 1) {
			float distance;
			if (!list)
				distance = -1.0f;
			else {
				s128 from = wordsJoinXyZw(FLOATS_LOAD_PAIR(v[1].x, v[1].y), FLOATS_LOAD_PAIR(v[1].z, 0.0f));
				s128 to = wordsJoinXyZw(FLOATS_LOAD_PAIR(v[2].x, v[2].y), FLOATS_LOAD_PAIR(v[2].z, 0.0f));
				to = vecScale3Free(vecSub3Free(to, from), WORDS_CONST_FLOAT_X(0.5f));
				distance = stickyLengthSquared(vecSub3Free(vecAdd3Free(to, from), vecFromBitsFree(pos.v)));
			}
			if (distance < best) {
				stickVars.volumeIdx = i;
				best = distance;
				stickVars.jointIdx = *(u16 *)(list + 12);
			}
			list += 0x30;
		}
	}
	if (stickVars.volumeIdx < 0)
		stickVars.volumeIdx = 0;
}
