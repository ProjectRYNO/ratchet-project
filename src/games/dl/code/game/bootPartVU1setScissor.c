// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf0
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/gs_add_scissor.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

extern void * vu1_bufPtr;

typedef struct bootType1 {
	/* 0x00 */ char pad[0x150];
	/* 0x150 */ s16 x;
	/* 0x152 */ s16 y;
} bootType1_t;
extern bootType1_t aaBuff;
/* Write the bounded rectangle into the command buffer. */
GAME_SECTION(VU1_setScissor) void VU1_setScissor(s32 left, s32 right, s32 top, s32 bottom)
{
 s32 max_x = aaBuff.x - 1;
 s32 max_y = aaBuff.y - 1;
 if (right > max_x) right = max_x;
 if (bottom > max_y) bottom = max_y;
 if (left < 0) left = 0;
 if (top < 0) top = 0;
 *(s32 *)((u8 *)vu1_bufPtr + 0) = 0x10000002;
 *(s32 *)((u8 *)vu1_bufPtr + 4) = 0;
 *(s32 *)((u8 *)vu1_bufPtr + 8) = 0;
 *(s32 *)((u8 *)vu1_bufPtr + 12) = 0x50000002;
 *(s32 *)((u8 *)vu1_bufPtr + 16) = 0x8001;
 *(s32 *)((u8 *)vu1_bufPtr + 20) = 0x10000000;
 *(s32 *)((u8 *)vu1_bufPtr + 24) = 14;
 *(s32 *)((u8 *)vu1_bufPtr + 28) = 0;
 *(s64 *)((u8 *)vu1_bufPtr + 32) = left | ((u64)(s64)right << 16) | ((u64)(s64)top << 32) | ((u64)(s64)bottom << 48);
 *(s32 *)((u8 *)vu1_bufPtr + 40) = 0x40;
 *(s32 *)((u8 *)vu1_bufPtr + 44) = 0;
 vu1_bufPtr = (u8 *)vu1_bufPtr + 48;
}
