// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/sky_generate_stars.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootStar {
	/* 0x00 */ u8 texture;
	/* 0x01 */ u8 pad1;
	/* 0x02 */ u8 flags;
	/* 0x03 */ u8 type;
	/* 0x04 */ u8 pad4[4];
	/* 0x08 */ f32 angle;
	/* 0x0c */ u32 color;
	/* 0x10 */ s128 pos;
} bootStar_t;
typedef struct bootSkyInfo {
	/* 0x00 */ u8 pad0[8];
	/* 0x08 */ s16 count;
	/* 0x0a */ u8 padA[0x1c - 0xa];
	/* 0x1c */ bootStar_t *stars;
} bootSkyInfo_t;
typedef struct bootSkyState {
	/* 0x00 */ bootSkyInfo_t *p;
} bootSkyState_t;
extern bootSkyState_t Sky;
extern s32 MB_rand(s32);
extern s32 rand(void);
extern f32 MB_randRot(void);
extern f32 MB_randRange2(f32, f32);

/* Puts the alpha byte on a colour. */
static inline s32 add_alpha(s32 alpha, s32 color) { return alpha + color; }

/* Creates the given number of sky stars with random position on the dome, size, tint and alpha;
   a nonzero second argument mirrors them to one side. */
GAME_SECTION(SkyInitNightSprites) void SkyInitNightSprites(s32 count, s32 moving)
{
	s32 i;

	Sky.p->count = count;
	for (i = 0; i < Sky.p->count; i++) {
		bootStar_t *star = &Sky.p->stars[i];
		f32 size, yaw, pitch;
		f32 a[2];
		s32 tint, alpha, vf15;

		*(u16 *)&star->color = MB_rand(0x100);
		star->texture = MB_rand(2);
		star->flags = (rand() >> 16) & 1;
		star->type = 0x48;
		star->angle = MB_randRot();
		size = (MB_rand(0x58) + 0x38) * 0.00390625f;
		if (0.4f < size) {
			star->flags = 1;
		}
		star->pos = vu0_set_w(star->pos, vu0_w_float(size));
		yaw = MB_randRot();
		pitch = MB_randRange2(-1.0f, 1.0f);
		pitch *= -fastAbs(pitch);
		pitch *= 3.1415927f;
		vu0_sin_cos(yaw, a, vf15);
		{
			f32 x0 = a[0], y0 = a[1], x1, y1;

			vu0_sin_cos(pitch, a, vf15);
			x1 = a[0];
			y1 = a[1];
			if (moving) {
				x1 = fastAbs(x1);
			}
			star->pos = vu0_set_xyz(star->pos, vu0_join(vu0_quad_floats(y0 * y1 * 50.0f, x0 * y1 * 50.0f), vu0_z_and_zero(x1 * 50.0f)));
		}
		tint = MB_rand(0x20);
		alpha = MB_rand(0x38) << 24;
		if ((rand() >> 16) & 1) {
			star->color = add_alpha(alpha, (tint << 16) + 0x38505050);
		} else {
			star->color = add_alpha(alpha, (tint << 8) + 0x38505050) | tint;
		}
	}
}
