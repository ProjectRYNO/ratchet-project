// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf0
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/screen_copy_buffer_draw.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootView {
	/* 0x00 */ s32 width;
	/* 0x04 */ s32 height;
	/* 0x08 */ s32 x;
	/* 0x0c */ s32 y;
} bootView_t;

typedef struct bootScreen {
	/* 0x00 */ u8 pad0[0x150];
	/* 0x150 */ s16 x;
	/* 0x152 */ s16 y;
} bootScreen_t;

extern u32 *vu1_bufPtr;
extern bootView_t Scrn;
extern bootScreen_t aaBuff;
extern u32 aaClearRegs[];
extern u32 D_20C428[];
extern u32 D_20C540[];

/* Covers the screen with the current copy buffer in 32 pixel wide strips; when the view fills the
   whole screen, only chains in the prebuilt packet instead. */
GAME_SECTION(ClearDrawBufferLarge) void ClearDrawBufferLarge(s32 flag)
{
	u64 *q;
	s32 top;
	s32 bottom;
	s32 strips;
	s32 i;
	s32 x;
	s32 y;
	s32 half;
	s32 n;

	if (vu1_bufPtr == 0) {
		return;
	}
	if (Scrn.width == aaBuff.x && Scrn.height == aaBuff.y) {
		vu1_bufPtr[0] = 0x30000015;
		vu1_bufPtr[1] = flag ? (u32)D_20C540 : (u32)aaClearRegs;
		vu1_bufPtr[2] = 0;
		vu1_bufPtr[3] = 0x50000015;
		vu1_bufPtr += 4;
	} else {
		q = (u64 *)vu1_bufPtr + 2;
		*q++ = 0x1083400000000002ULL;
		*q++ = 0xe;
		*q++ = 0x30000;
		*q++ = 0x47;
		*q++ = flag == 0 ? D_20C428[0] : 0;
		*q++ = 1;
		strips = Scrn.width >> 5;
		*q++ = (u64)(strips | 0x8000) | 0x2400000000000000ULL;
		*q++ = 0x44;
		half = 0x8000;
		x = (Scrn.x << 4) + half - aaBuff.x * 8 - Scrn.width * 8;
		y = (Scrn.y << 4) + half - aaBuff.y * 8;
		top = y - Scrn.height * 8;
		bottom = y + Scrn.height * 8;
		for (i = 0; i < strips; i++) {
			*q++ = (x + i * 0x200) | ((u64)top << 16);
			*q++ = (x + (i + 1) * 0x200) | ((u64)bottom << 16);
		}
		n = (((s32)q - (s32)vu1_bufPtr) >> 4) - 1;
		vu1_bufPtr[0] = n | 0x10000000;
		vu1_bufPtr[2] = 0;
		vu1_bufPtr[3] = n | 0x50000000;
		vu1_bufPtr = (u32 *)q;
	}
}
