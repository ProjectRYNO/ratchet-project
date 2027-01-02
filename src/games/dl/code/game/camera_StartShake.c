// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/camera/camera_shake_in_range.c and include/vu0.h.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
static inline f32 vu0_read_x(s128 v)
{
	f32 x;
	s128 bits;
	__asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
}
static inline s128 vu0_ones(void)
{
	s128 v;
	__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(v));
	return v;
}
static inline s128 vu0_square(s128 v)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %1" : "=j"(product) : "j"(v));
	return product;
}
static inline s128 vu0_reduce_xyz(s128 product, s128 weight)
{
	__asm__("vadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(product) : "j"(weight));
	return product;
}
static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	__asm__("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

typedef struct entry {
	/* 0x00 */ f32 strength;
	/* 0x04 */ s32 pad;
	/* 0x08 */ s32 ticks;
} entry_t;
typedef struct target {
	/* 0x00 */ s128 pos;
	/* 0x10 */ u8 pad10[0x10];
	/* 0x20 */ entry_t e20;
	/* 0x2c */ u8 pad2C[4];
	/* 0x30 */ entry_t e30;
	/* 0x3c */ u8 pad3C[4];
	/* 0x40 */ entry_t e40;
} target_t;
typedef struct player {
	/* 0x00 */ u8 pad[0x2efc];
	/* 0x2efc */ target_t *target;
} player_t;
extern s32 *gNumLocalHeroes;
extern player_t *GB_GetLocalHeroFromSlot(s32);

/* Gives every local player within range a shake from the given point, weaker towards the edge, for the given ticks. */
GAME_SECTION(Camera_StartShake) void Camera_StartShake(s32 ticks, s128 origin, s32 type, f32 strength, f32 full_radius, f32 max_radius)
{
	s32 i;
	for (i = 0; i < *gNumLocalHeroes; i++) {
		target_t *camera = GB_GetLocalHeroFromSlot(i)->target;
		if (camera != 0) {
			f32 outerSq = max_radius * max_radius;
			f32 s = strength;
			s128 d[1];
			f32 distSq;
			d[0] = vu0_reduce_xyz(vu0_square(vu0_sub_xyz(camera->pos, origin)), vu0_ones());
			distSq = vu0_read_x(d[0]);
			if (!(outerSq < distSq)) {
				f32 innerSq = full_radius * full_radius;
				entry_t *e;
				if (innerSq < distSq) {
					s *= (outerSq - distSq) / (outerSq - innerSq);
				}
				switch (type) {
				case 0: e = &camera->e20; break;
				case 1: e = &camera->e30; break;
				case 2: e = &camera->e40; break;
				default: e = &camera->e20; break;
				}
				e->strength = s;
				e->ticks = ticks;
			}
		}
	}
}
