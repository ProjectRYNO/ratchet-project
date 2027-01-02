// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3 -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/collision/collision_ground_height.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

extern s32 CollLine_Fix(s128 *, s128 *, s32, void *, s32);
extern s128 CollOutputIP;

/* Returns the height of the ground between two distances above and below a point, 0 if there is none. */
GAME_SECTION(GetGroundZ) f32 GetGroundZ(s128 point, s32 mask, void *skip, f32 above, f32 below)
{
	s128 low[1], high[1];
	f32 z;

	low[0] = point;
	z = vec_z(low[0]) - below;
	z = z < 0.01f ? 0.01f : z;
	low[0] = vu0_set_z(low[0], vu0_float_x(z));
	high[0] = point;
	high[0] = vu0_add_z(high[0], vu0_float_x(above));

	if (CollLine_Fix(high, low, mask | 2, skip, 0)) {
		return vu0_lane_z(CollOutputIP);
	}
	return 0.0f;
}
