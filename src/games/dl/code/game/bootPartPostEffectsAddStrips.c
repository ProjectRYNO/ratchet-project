// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf0
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/gif_add_textured_rect_strips.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

GAME_SAVE_GPR128_PRIMER(bootPartPostEffects_AddStripsPrimer);

void PostEffects_AddStrips(long **packet, s32 x0, s32 y0, s32 u0, s32 v0, s32 x1, s32 y1, s32 u1, s32 v1, s32 z) GAME_SAVE_GPR128;

/* Appends a textured rectangle from (x0, y0) to (x1, y1) with texture coordinates (u0, v0) to
   (u1, v1), cut into strips about 32 pixels wide, at depth z. */
GAME_SECTION(PostEffects_AddStrips) void PostEffects_AddStrips(long **cursor, s32 x0, s32 y0, s32 u0, s32 v0, s32 x1, s32 y1, s32 u1, s32 v1, s32 z)
{
	s32 strips, strip_width, strip_u_width, i;
	u64 *p, *q;
	s32 x, u, nu, nx;
	strip_width = x1 - x0;
	strip_u_width = u1 - u0;
	x = x0;
	u = u0;
	strips = strip_width >> 9;
	strip_width = strip_width / strips;
	strip_u_width = strip_u_width / strips;
	p = (u64 *)*cursor;
	*p = (u64)(strips | 0x8000) | 0x4400000000000000UL;
	p += 1;
	*cursor = (long *)p;
	*p = 0x5353;
	*cursor = (long *)(p + 1);
	for (i = 0; i < strips; i++) {
		q = (u64 *)*cursor;
		*q = (u64)u | ((long)v0 << 16);
		q += 1;
		*cursor = (long *)q;
		*q = (u64)x | ((long)y0 << 16) | ((long)z << 32);
		*cursor = (long *)(q + 1);
		nu = u + strip_u_width;
		*(q + 1) = (u64)nu | ((long)v1 << 16);
		*cursor = (long *)(q + 2);
		nx = x + strip_width;
		*(q + 2) = (u64)nx | ((long)y1 << 16) | ((long)z << 32);
		*cursor = (long *)(q + 3);
		u = nu;
		x = nx;
	}
}
