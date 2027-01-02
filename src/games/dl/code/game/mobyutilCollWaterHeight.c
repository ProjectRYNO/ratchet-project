// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2 -mno-split-addresses
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/collision/water_surface_height.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef union mobyCollWaterHeightCenter {
	/* 0x00 */ s128 q;
	/* 0x00 */ f32 f[4];
} mobyCollWaterHeightCenter_t;

extern s32 WaterTileCnt[];
extern s32 WaterPlaneActive[];
extern mobyCollWaterHeightCenter_t WaterPlaneBounds;
extern s32 WaterTile_GetHeight(f32, f32, f32, f32 *);


static inline s32 inRange(s128 pos)
{
	s128 saved[2];
	s128 d;

	d = vu0_sub_xyz(pos, WaterPlaneBounds.q);
	d = vu0_sum_xy(vu0_square(d));
	d = vu0_sqrt(d, saved);
	return vu0_read_x(d) < vu0_lane_w(WaterPlaneBounds.q);
}

static inline void setUp(s128 *normal)
{
	typedef union waterHeightBits {
		/* 0x00 */ s128 q;
		/* 0x00 */ f32 x;
	} waterHeightBits_t;
	waterHeightBits_t t;
	s128 up = vu0_rotated_axis();

	*normal = up;
	t.q = up;
}

/* Returns the surface height at pos, setting the normal straight up when it is the flat surface or pos itself. */
GAME_SECTION(CollWaterHeight) f32 CollWaterHeight(s128 pos, s128 *normal)
{
	f32 height;

	if (WaterTileCnt[0] != 0) {
		height = vec_z(pos);
		if (WaterTile_GetHeight(vec_x(pos), vec_y(pos), vec_z(pos), &height) != 0) {
			return height;
		}
	}
	if (WaterPlaneActive[0] != 0) {
		if (fastAbs(vec_z(pos) - vec_z(WaterPlaneBounds.q)) < 0.5f) {
			if ((u8)inRange(pos)) {
				if (normal != 0) {
					setUp(normal);
				}
				return vu0_lane_z(WaterPlaneBounds.q);
			}
		}
	}
	if (normal != 0) {
		setUp(normal);
	}
	return vec_z(pos);
}
