#include "stack_args_front.h"
// GAME_EXTRA_FLAGS: @stackargs
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/gfx_draw_sprite.c.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

#include "stack_args.h"

extern s32 Scrn[];
extern s32 vu1_bufPtr;
extern u128 GIFtag_PrimSprite;
extern s32 FXReg;
extern s32 ZUpdateRegisterValue(s32, u32, s64);

void DrawSprite(s32 x, s32 y, s32 width, s32 height, s32 u, s32 v, s32 uWidth, s32 vHeight, u64 color, u64 texture) STACK_ARGS;

/* Queues a textured, alpha-blended screen rectangle of width by height pixels at (x, y), which shows the uWidth by vHeight texels at
 * (u, v), with the given color and texture register value. */
GAME_SECTION(DrawSprite) void DrawSprite(s32 x, s32 y, s32 width, s32 height, s32 u, s32 v, s32 uWidth, s32 vHeight, u64 color, u64 texture)
{
	s32 origin_x = Scrn[4];
	s32 origin_y = Scrn[5];
	s32 x0, x1, y0, y1, u0, u1, v0, v1;
	u64 *q;
	u64 z;

	*(u32 *)(vu1_bufPtr + 0) = 0x10000007;
	*(u32 *)(vu1_bufPtr + 4) = 0;
	*(u32 *)(vu1_bufPtr + 8) = 0;
	*(u32 *)(vu1_bufPtr + 12) = 0x50000007;
	x0 = (x << 4) + origin_x - 8;
	y0 = (y << 4) + origin_y - 8;
	x1 = ((x + width) << 4) + origin_x - 8;
	y1 = ((y + height) << 4) + origin_y - 8;
	u0 = u << 4;
	u1 = (u + uWidth) << 4;
	v1 = (v + vHeight) << 20;
	v0 = v << 20;
	vu1_bufPtr += 0x10;
	*(u128 *)vu1_bufPtr = GIFtag_PrimSprite;
	vu1_bufPtr += 0x10;
	q = (u64 *)vu1_bufPtr;
	z = 0xfffff000ULL << 24;
	q[0] = texture;
	q[1] = 0x154;
	q[2] = color;
	q[3] = v0 + u0;
	q[4] = (u64)x0 | ((u64)y0 << 16) | z;
	q[5] = v0 + u1;
	q[6] = (u64)x1 | ((u64)y0 << 16) | z;
	q[7] = v1 + u0;
	q[8] = (u64)x0 | ((u64)y1 << 16) | z;
	q[9] = v1 + u1;
	q[10] = (u64)x1 | ((u64)y1 << 16) | z;
	q[11] = 0;
	vu1_bufPtr += 0x60;
	ZUpdateRegisterValue((s32)&FXReg, 6, texture);
}
