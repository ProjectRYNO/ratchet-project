// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/points_scale_about_center.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootVec2 {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
} bootVec2_t;

/* Scales a list of 2D points about a centre. */
GAME_SECTION(STScale) void STScale(void *unused, f32 scale_x, f32 scale_y, bootVec2_t centre, s32 count, bootVec2_t *points)
{
	f32 y = centre.y;
	u64 last = vu0_pair_const(0, 0x3f800000);
	u64 zero = vu0_pair_const(0, 0);
	s128 scale = vu0_join(vu0_quad_floats(scale_x, scale_y), zero);
	s128 origin = vu0_join(vu0_pair_mixed(centre.x, y), last);
	s128 point = vu0_join(zero, last);
	s128 out;

	if (count > 0) {
		s128 middle = vu0_from_quad(origin);
		s32 left = count;

		do {
			point = vu0_set_xy(point, vu0_join(vu0_load_pair(points->x, points->y), vu0_pair_const_q(0, 0)));
			out = vu0_sub_xyz(point, middle);
			out = vu0_mul_xyz(out, vu0_from_quad(scale));
			out = vu0_add_xyz(out, middle);
			*points++ = *(bootVec2_t *)&out;
		} while (--left);
	}
}
