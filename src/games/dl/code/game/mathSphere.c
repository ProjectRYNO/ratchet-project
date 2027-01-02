// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/math/vector_from_angles.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "effectVu.h"

/* The vector of a length in the direction of two angles. */
GAME_SECTION(GetVectorSphere) s128 GetVectorSphere(f32 length, f32 yaw, f32 pitch)
{
	f32 lanes[2];
	f32 rise, reach, y, x;
	s32 vf15;

	vu0_sin_cos(pitch, lanes, vf15);
	rise = lanes[0];
	reach = lanes[1];
	vu0_sin_cos(yaw, lanes, vf15);
	y = lanes[0];
	x = lanes[1];
	return vu0_join(vu0_quad_floats(x * length * reach, y * length * reach), vu0_z_and_zero(rise * length));
}
