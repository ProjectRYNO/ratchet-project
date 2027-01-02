// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/vector_random_in_box.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

extern f32 MB_randRange(f32, f32);

/* A vector of three random numbers between low and range. */
GAME_SECTION(MB_RandomizeVector) s128 MB_RandomizeVector(f32 range)
{
	f32 low = -range;
	f32 x = MB_randRange(low, range);
	f32 y = MB_randRange(low, range);
	f32 z = MB_randRange(low, range);

	return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}
