// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/math/segment_intersect_2d.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

/* Returns whether segment arg0-arg1 crosses segment arg2-arg3 in the XY plane, writing the
   parameter along the first to t_out. */
GAME_SECTION(SegmentIntersect2D) s32 SegmentIntersect2D(s128 arg0, s128 arg1, s128 arg2, s128 arg3, u8 *t_out)
{
	u8 scratch[0x30] __attribute__((aligned(16)));
	s32 value1;
	s32 value2;
	s32 value3;
	s32 value4;
	s32 value5;
	f32 scalar6;
	f32 scalar7;
	f32 scalar8;
	f32 scalar9;
	f32 scalar10;
	f32 scalar11;
	f32 scalar12;
	f32 scalar13;
	f32 scalar14;
	f32 scalar15;

	*(s128 *)(scratch) = vu0_sub_xyz(arg1, arg0);
	*(s128 *)(scratch + 0x10) = vu0_sub_xyz(arg2, arg3);
	*(s128 *)(scratch + 0x20) = vu0_sub_xyz(arg0, arg2);
	scalar6 = *(f32 *)(scratch + 0x4);
	scalar7 = *(f32 *)(scratch + 0x10);
	scalar8 = *(f32 *)(scratch);
	scalar9 = *(f32 *)(scratch + 0x14);
	scalar10 = ((scalar6 * scalar7) - (scalar8 * scalar9));
	if ((__builtin_fabsf(scalar10) < 9.99999975e-05f) == 0) {
		scalar11 = *(f32 *)(scratch + 0x20);
		scalar12 = *(f32 *)(scratch + 0x24);
		scalar13 = (1.0f / scalar10);
		scalar14 = scalar9 * scalar11 - scalar7 * scalar12;
		scalar15 = scalar8 * scalar12 - scalar6 * scalar11;
		scalar14 *= scalar13;
		*(f32 *)(t_out) = scalar14;
		scalar15 *= scalar13;
		if ((scalar14 <= 0.0f) == 0) {
			if ((1.0f <= scalar14) == 0) {
				if ((scalar15 <= 0.0f) == 0) {
					if ((1.0f <= scalar15) == 0) {
						value1 = 1;
					} else {
						value1 = 0;
					}
					value2 = value1;
				} else {
					value2 = 0;
				}
				value3 = value2;
			} else {
				value3 = 0;
			}
			value4 = value3;
		} else {
			value4 = 0;
		}
		value5 = value4;
	} else {
		value5 = 0;
	}
	return value5;
}
