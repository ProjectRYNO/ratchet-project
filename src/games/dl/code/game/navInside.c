// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/collision/shape_contains_point.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "navVu.h"

typedef struct navNavShape {
	/* 0x00 */ u16 kind;
	/* 0x02 */ u8 pad2[0xa];
	/* 0x0c */ s32 index;
} navNavShape_t;

extern s32 Cuboids;
extern s32 Spheres;
extern s32 Cylinders;
extern s32 FastPointInCuboid(s32, s128 *, s128 *);
extern s32 MB_IsPntInPath(s128, s32, s32);

static inline f32 square(s128 v)
{
	s128 saved[1];
	s32 acc;

	saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
	return vu0_read_x(saved[0]);
}

static inline f32 flat_square(s128 v)
{
	s128 saved[1];

	saved[0] = vu0_sum_xy(vu0_mul(v, v));
	return vu0_read_x(saved[0]);
}

/* Whether a point lies in a shape: a box, a ball or a tube, of size 1 in its own axes, or an area with a border. */
GAME_SECTION(navg_TestInside) s32 navg_TestInside(navNavShape_t *shape, s128 *point, s128 *local)
{
	s32 shape_tables[4] = { 0, Cuboids, Spheres, Cylinders };

	if (shape->kind < 4) {
		s32 inside = FastPointInCuboid(shape_tables[shape->kind] + (shape->index << 7), point, local);
		s128 place;

		if (shape->kind == 1) {
			return inside;
		}
		if (shape->kind == 2) {
			inside = 1;
			if (!(square(*local) < 1.0f)) {
				inside = 0;
			}
			return inside;
		}
		inside = 0;
		place = *local;
		if (fabs_asm(vec_z(place)) < 1.0f && flat_square(place) < 1.0f) {
			inside = 1;
		}
		return inside;
	}
	return MB_IsPntInPath(*point, shape->index, 0);
}
