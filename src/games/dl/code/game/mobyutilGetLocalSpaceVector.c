// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/math/moby_inverse_rotate_vector.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct mobyGetLocalSpaceVectorMoby {
	/* 0x00 */ u8 pad00[0xc0];
	/* 0xc0 */ s128 basis[4];
} mobyGetLocalSpaceVectorMoby_t;

static inline void copy_rows(s128 *out, const s128 *in)
{
	out[0] = in[0];
	out[1] = in[1];
	out[2] = in[2];
	out[3] = vu0_axis_w();
}

/* Turns a vector back by a matrix, or by the object's own rows when none is given. */
GAME_SECTION(MB_GetLocalSpaceVector) s128 MB_GetLocalSpaceVector(mobyGetLocalSpaceVectorMoby_t *moby, s128 vector, const s128 *matrix)
{
	s128 r;

	if (matrix == 0) {
		s128 inverse[4];

		copy_rows(inverse, moby->basis);
		vu0_transpose(inverse, inverse);
		r = vu0_turn(vector, inverse);
	} else {
		r = vu0_turn(vector, matrix);
	}
	return r;
}
