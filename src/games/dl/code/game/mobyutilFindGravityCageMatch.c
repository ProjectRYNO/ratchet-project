// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5 -mno-split-addresses
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/math/gravity_center_direction.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

extern s128 SphericalCenter[];

/* A vector scaled to length 1; a zero vector stays zero. */
static inline s128 unit_of(s128 v)
{
	s128 r = v;

	vu0_normalize(&r);
	return r;
}

/* The horizontal direction from a point to the centre, or away from it. */
GAME_SECTION(MB_FindGravity_CageMatch) s128 MB_FindGravity_CageMatch(s128 position, s32 toward)
{
	s128 direction = vu0_set_z(vu0_sub_xyz(SphericalCenter[1], position), vu0_const_x(0));

	direction = unit_of(direction);
	if (toward == 0) {
		direction = vu0_scale_xyz(direction, vu0_const_x(0xbf800000));
	}
	return direction;
}
