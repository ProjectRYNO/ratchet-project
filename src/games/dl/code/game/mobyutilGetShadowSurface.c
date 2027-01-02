// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/collision/moby_get_surface_area.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct mobyGetShadowSurfaceMoby {
	/* 0x00 */ u8 pad00[0xc];
	/* 0x0c */ f32 radius;
} mobyGetShadowSurfaceMoby_t;

typedef struct mobyGetShadowSurfaceCapsule {
	/* 0x00 */ s128 end[2];
} mobyGetShadowSurfaceCapsule_t;

extern s32 GetMobyShadowVolumes(void *, void *);

/* The distance of two points. */
static inline f32 distance(s128 a, s128 b)
{
	s128 saved[2];
	s128 weight, d;

	d = vu0_sub_xyz(a, b);
	weight = vu0_ones();
	return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(d), weight), saved));
}

/* The surface of an object: of its collision capsules, or of one ball if it has none or too many. */
GAME_SECTION(MB_GetShadowSurface) f32 MB_GetShadowSurface(mobyGetShadowSurfaceMoby_t *moby)
{
	mobyGetShadowSurfaceCapsule_t *capsules = (mobyGetShadowSurfaceCapsule_t *)0x70000000;
	f32 area;
	s32 i, count;

	if (!moby) {
		return 0.0f;
	}
	count = GetMobyShadowVolumes(moby, capsules);
	if (count < 1 || count > 64) {
		f32 r = moby->radius * 0.0009765625f;

		return r * 12.566371f * r;
	}
	area = 0.0f;
	for (i = 0; i < count; i++) {
		s128 a = capsules[i].end[0];
		s128 b = capsules[i].end[1];
		f32 radius_b = vec_w(b);
		f32 radius_a = vec_w(a);

		if (radius_b == 0.0f) {
			area += radius_a * 12.566371f * radius_a;
		} else {
			f32 mean_radius = (radius_a + radius_b) * 0.5f;

			area += radius_a * 6.2831855f * radius_a;
			area += radius_b * 6.2831855f * radius_b;
			area += distance(a, b) * 3.14159274f * 2.0f * mean_radius;
		}
	}
	return area;
}
