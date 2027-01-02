// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/point_light_add.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootPointLightSlot {
	/* 0x00 */ char pad0[0xc];
	/* 0x0c */ void *indices;
	/* 0x10 */ s32 active;
	/* 0x14 */ char pad14[0x30 - 0x14];
} bootPointLightSlot_t;
typedef struct bootPointLight {
	/* 0x00 */ s128 color;
	/* 0x10 */ s128 sphere;
} bootPointLight_t;
extern s32 *gNumLocalHeroes;
extern bootPointLightSlot_t PointLightData[];
extern bootPointLight_t PointLights[];
extern char PointLightLists[][0x400];
extern void FastMemZero16(void *, s32);
/* Adds a point light at pos with the given radius and colour; returns its index or -1. */
GAME_SECTION(CreatePointLight) s32 CreatePointLight(s128 *pos, f32 radius, f32 intensity, f32 r, f32 g, f32 b)
{
	s32 i;
	bootPointLightSlot_t *slot;
	bootPointLight_t *light;

	if (*gNumLocalHeroes >= 2)
		return -1;
	for (i = 0; i < 8; i++) {
		if (PointLightData[i].active == 0)
			break;
	}
	if (i == 8)
		return -1;
	light = &PointLights[i];
	slot = &PointLightData[i];
	{
		s128 sphere, hi, lo;

		sphere = vu0_set_w(*pos, vu0_w_float(radius));
		lo = vu0_quad_floats(r, g);
		hi = vu0_quad_floats(b, intensity);
		light->color = vu0_join(lo, hi);
		light->sphere = sphere;
	}
	FastMemZero16(slot, 0x30);
	slot->active = 1;
	slot->indices = PointLightLists[i];
	return i;
}
