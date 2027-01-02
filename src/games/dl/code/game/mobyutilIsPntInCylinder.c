// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/collision/cylinder_contains_point.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct mobyIsPntInCylinderCylinder {
	/* 0x00 */ u8 pad0[0x30];
	/* 0x30 */ s128 position;
	/* 0x40 */ s128 inverse_rotation[4];
} mobyIsPntInCylinderCylinder_t;

extern mobyIsPntInCylinderCylinder_t *Cylinders;

static inline f32 flat_length(s128 v)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Tells whether a point of the cylinder's axes, z given apart, lies in the unit cylinder. */
static inline s32 is_inside(s128 v, f32 z)
{
	return flat_length(v) < 1.0f && z >= -1.0f && z <= 1.0f;
}

/* Tells whether a place lies inside a cylinder and gives its place in the cylinder's own axes. */
GAME_SECTION(MB_IsPntInCylinder) s32 MB_IsPntInCylinder(s128 point, s32 cylinder_index, s128 *local_out)
{
	mobyIsPntInCylinderCylinder_t *cylinder;
	s128 local;

	if (cylinder_index < 0) {
		return 0;
	}
	cylinder = &Cylinders[cylinder_index];
	local = vu0_turn(vu0_set_w(vu0_sub_xyz(point, cylinder->position), vu0_w_bits(0)), cylinder->inverse_rotation);
	if (local_out != NULL) {
		vu0_store_quad(local_out, local);
	}
	return is_inside(local, vec_z(local));
}
