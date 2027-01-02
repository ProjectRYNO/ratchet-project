// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/audio/sound_compute_pan_angle.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "effectVu.h"

/* Account for the fixed unit vector during register allocation. */
register s128 vu0_vf0 __asm__("vf0");

typedef struct soundPanSound {
	/* 0x00 */ u8 pad0[0x4c];
	/* 0x4c */ f32 pan;
} soundPanSound_t;

extern s128 cameraAxes[] __asm__("GameCamera+912");
extern f32 FastArcTan(f32, f32);
extern f32 FastAddRots(f32, f32);
extern f32 FastSubRots(f32, f32);

/* The horizontal length of a vector. */
static inline f32 length_xy(s128 v, s128 *saved)
{
	return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The direction of a place round the camera in degrees, for the stereo sound. If away is short the direction moves by at
 * most 0.2 from the last one. D33 preserves a retail bug here. The lqc2 at 0x004e03b4
 * reads an unwritten stack slot at sp + 0x70. This is compiler-specific and the C
 * value is indeterminate. Initializing it would change how retail limits the pan. */
GAME_SECTION(sound_GetPan) s32 sound_GetPan(soundPanSound_t *sound, s128 *place)
{
	s128 view[4];
	s128 centre[1];
	s128 one;
	s128 saved[2];
	s128 away;
	s128 p, q;
	f32 angle;
	f32 delta;
	s32 acc;

	one = vu0_w_bits_q(0x3f800000);
	vu0_transpose_unit(view, cameraAxes);
	p = vu0_neg_xyz(cameraAxes[-0x39]);
	p = vu0_set_w(p, one);
	q = vu0_set_w(*place, one);
	p = vu0_turn4_row(p, view[0], view[1], view[2], view[3], acc);
	centre[0] = p;
	view[3] = p;
	q = vu0_turn4_row_self(q, view[0], view[1], view[2], view[3], acc);
	angle = -FastArcTan(vec_x(q), vec_y(q));
	if (angle < 0.0f) {
		angle += 6.2831855f;
	}
	if (length_xy(away, saved) < 2.0f) {
		if (sound->pan >= 0.0f) {
			delta = FastSubRots(angle, sound->pan);
			if (delta > 0.2f) {
				angle = FastAddRots(sound->pan, 0.2f);
			} else if (delta < -0.2f) {
				angle = FastSubRots(sound->pan, 0.2f);
			}
		}
		sound->pan = angle;
	} else {
		sound->pan = -1.0f;
	}
	return angle * 180.0f * 0.31830987f;
}
