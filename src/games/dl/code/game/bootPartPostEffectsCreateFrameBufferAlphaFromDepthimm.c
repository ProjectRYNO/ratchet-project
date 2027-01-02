// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf0 -fno-rerun-loop-opt
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/screen_strip_shift_pass.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootScreenEffectsConfig {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ s32 screen_width;
	/* 0x1c */ s32 screen_height;
	/* 0x20 */ u8 pad20[8];
	/* 0x28 */ s32 buffer_width;
	/* 0x2c */ u8 pad2C[8];
	/* 0x34 */ s32 region_left;
	/* 0x38 */ s32 region_top;
	/* 0x3c */ s32 region_right;
	/* 0x40 */ s32 region_bottom;
} bootScreenEffectsConfig_t;

extern s32 GSmem[];
extern bootScreenEffectsConfig_t g_PeInfo;
extern u32 *vu1_bufPtr;

/* Appends a screen-wide effect pass to the packet list: sets its registers, then draws one sprite for every 16 pixels of
 * the screen's width. Each sprite reads the left 8 pixels of its 16 and writes them 8 pixels to the right. */
GAME_SECTION(PostEffects_CreateFrameBufferAlphaFromDepth_imm) void PostEffects_CreateFrameBufferAlphaFromDepth_imm(void)
{
	u64 *start = (u64 *)(vu1_bufPtr + 4);
	u64 *p = start;
	s32 x;
	s32 x1;
	s32 y0;
	s32 y1;
	s32 count;
	long step;
	s32 i;
	u32 qwc;

	*p++ = 0x1000000000000008UL;
	*p++ = 0xe;
	*p++ = (GSmem[1] >> 13) | 0x2080000 | 0x3FFF00000000UL;
	*p++ = 0x4d;
	*p++ = (GSmem[2] >> 13) | 0x31000000 | 0x100000000UL;
	*p++ = 0x4f;
	*p++ = 0x30000;
	*p++ = 0x48;
	*p++ = 0;
	*p++ = 0x19;
	*p++ = ((u64)(g_PeInfo.screen_width - 1) << 16) | ((u64)(g_PeInfo.screen_height * 2 - 1) << 48);
	*p++ = 0x41;
	*p++ = 0;
	*p++ = 0x3f;
	*p++ = 0;
	*p++ = 0x15;
	*p++ = ((s64)GSmem[2] >> 8) | ((s64)g_PeInfo.buffer_width << 14) | 0xEAB200000UL;
	*p++ = 7;
	*p++ = 0x2400000000000001UL;
	*p++ = 1;
	*p++ = 0x3F80000080808080UL;
	*p++ = 0x316;
	x = g_PeInfo.region_left & -0x40;
	x1 = (g_PeInfo.region_right + 0x3f) & -0x40;
	count = (x1 - x) >> 4;
	y0 = (g_PeInfo.region_top * 2) & -0x40;
	y1 = (g_PeInfo.region_bottom * 2 + 0x3f) & -0x40;
	*p++ = count | 0x8000 | 0x4400000000000000UL;
	*p++ = 0x5353;
	step = 0x10;
	for (i = 0; i < count; i++) {
		*p++ = ((x << 4) + 8) | ((s64)((y0 << 4) + 8) << 16);
		*p++ = ((x << 4) + 0x80) | ((s64)(y0 << 4) << 16);
		*p++ = (((x + 8) << 4) + 8) | ((s64)((y1 << 4) + 8) << 16);
		*p++ = ((x + 16) << 4) | ((s64)(y1 << 4) << 16);
		x += step;
	}
	qwc = (u32)((u8 *)p - (u8 *)start) >> 4;
	vu1_bufPtr[0] = qwc | 0x10000000;
	vu1_bufPtr[1] = 0;
	vu1_bufPtr[2] = 0;
	vu1_bufPtr[3] = qwc | 0x50000000;
	vu1_bufPtr = (u32 *)((u8 *)vu1_bufPtr + ((qwc << 4) + 0x10));
}
