// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf0 -fno-sched-spec -fno-strength-reduce
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/gfx_build_frame_blit.c
 * Based on the PAL implementation in src/pal/game/render/gfx_build_frame_blit.c.
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootDisplaySettings {
	/* 0x00 */ u8 pad0[0x150];
	/* 0x150 */ s16 frame_width;
	/* 0x152 */ u8 pad152[0x154 - 0x152];
	/* 0x154 */ s16 frame_format;
	/* 0x156 */ s16 frame_page;
	/* 0x158 */ u8 pad158[0x15a - 0x158];
	/* 0x15a */ s16 x15A;
} bootDisplaySettings_t;

extern u64 aaMovieDisplayRegs[];
extern bootDisplaySettings_t *pAAbuff;
extern s32 progressiveScan;
extern u8 D_171DEB[];

/* Builds a GIF packet that draws the frame buffer as a texture in 16 vertical strips. The height
   used depends on the argument or, when the first argument is zero, on a byte in the options. */
GAME_SECTION(SetMovieDrawSmallVIFChain) void SetMovieDrawSmallVIFChain(s32 use_flag_argument, s32 full_height)
{
	u64 *p;
	u64 *b;
	s32 flag;
	s32 w;
	s32 x;
	u64 lo;
	u64 hi;
	s32 i;

	b = aaMovieDisplayRegs;
	b[0] = 0x308B400000000001ULL;
	b[1] = 0xeee;
	b[2] = 0x30000;
	b[3] = 0x47;
	b[4] = 0x100000261ULL;
	b[5] = 0x14;
	b[6] = ((u64)pAAbuff->frame_page << 5) | ((u64)(((u16)pAAbuff->frame_width >> 6) & 0x3f) << 14) |
		   ((u64)pAAbuff->frame_format << 20) | 0xEA8000000ULL;
	b[7] = 6;
	b[8] = 0x4400000000008010ULL;
	b[9] = 0x5353;
	flag = full_height;
	if (use_flag_argument == 0) {
		flag = D_171DEB[0] != 0;
	}
	if (flag) {
		x = pAAbuff->x15A;
	} else {
		x = pAAbuff->x15A * 0x73 / 0xa0;
	}
	w = x << 3;
	p = b + 10;
	lo = (u64)(0x7ff8 - w) << 16;
	hi = (u64)(w + 0x7ff8) << 16;
	for (i = 0; i < 16;) {
		if (progressiveScan != 0) {
			s32 next = i + 1;
			*p++ = i * pAAbuff->frame_width;
			*p++ = (i * 0x280 + 0x6bf8) | lo;
			*p++ = (next * pAAbuff->frame_width) | 0x1a000000;
			*p++ = (next * 0x280 + 0x6bf8) | hi;
			i = next;
		} else {
			s32 next = i + 1;
			*p++ = i * pAAbuff->frame_width;
			*p++ = ((i << 9) + 0x6ff8) | lo;
			*p++ = (next * pAAbuff->frame_width) | 0x1a000000;
			*p++ = ((next << 9) + 0x6ff8) | hi;
			i = next;
		}
	}
}
