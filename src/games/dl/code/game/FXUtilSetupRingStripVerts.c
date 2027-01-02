// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/ring_strip_fill_points.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "effectsCommonVector.h"

typedef struct fxSetupRingStripVertsSpot {
	/* 0x00 */ f32 u;
	/* 0x04 */ f32 v;
} fxSetupRingStripVertsSpot_t;

extern s128 *FXReg;
extern s32 *D_221274;
extern fxSetupRingStripVertsSpot_t *D_221278;
extern f32 D_3D0340[];
extern f32 D_3D0370[];

/* Turns v by the matrix m into a vector of the caller's and stores it. */
static inline void store_turned(s128 *out, s128 *point, s128 v, const s128 *m)
{
	*point = vu0_turn4(v, m);
	*out = *point;
}

/* Fills every second point of a strip, from the given one to the end, with the next corner of a ring, turned by a
   matrix, and gives it the color and the height, which is lowered by one first. */
GAME_SECTION(FXU_SetupRingStripVerts) void FXU_SetupRingStripVerts(s32 first, f32 size, f32 z, const s128 *m, s32 end, f32 *height, s32 color)
{
	s128 point[1];
	s128 v;
	s32 i, corner;

	*height -= 1.0f;
	v = vu0_join(vu0_pair_const_q(0, 0), vu0_pair_mixed(z, 1.0f));
	for (i = first, corner = 0; i < end; i += 2, corner++) {
		v = vu0_set_xy(v, vu0_join(vu0_quad_floats(size * D_3D0340[corner], size * D_3D0370[corner]),
								   vu0_pair_const_q(0, 0)));
		store_turned(&FXReg[i], &point[0], v, m);
		D_221274[i] = color;
		D_221278[i].v = *height;
	}
}
