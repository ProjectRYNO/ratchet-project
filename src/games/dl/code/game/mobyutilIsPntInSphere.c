// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4 -mno-split-addresses
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/collision/sphere_volume_contains_point.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct mobyIsPntInSphereVolume {
	/* 0x00 */ s128 pad0[3];
	/* 0x30 */ s128 center;
	/* 0x40 */ s128 rows[4];
} mobyIsPntInSphereVolume_t;

extern mobyIsPntInSphereVolume_t *Spheres[];

/* Returns the length of a vector. */
static inline f32 length_of(s128 v)
{
	s128 saved[2];
	s128 product = vu0_square(v);
	s128 weight = vu0_ones();

	return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(product, weight), saved));
}

/* Tells whether a point lies in volume index, a unit sphere in its own space; out receives the local point. */
GAME_SECTION(MB_IsPntInSphere) s32 MB_IsPntInSphere(s128 point, s32 index, s128 *out)
{
	mobyIsPntInSphereVolume_t *volume;
	s128 offset;
	s128 local;

	if (index >= 0) {
		volume = Spheres[0] + index;
		offset = point;
		offset = vu0_sub_xyz(offset, volume->center);
		offset = vu0_set_w(offset, vu0_w_bits(0));
		local = vu0_turn_self(offset, volume->rows);
		if (out) {
			vu0_store_quad(out, local);
		}
		if (length_of(local) < 1.0f) {
			return 1;
		}
	}
	return 0;
}
