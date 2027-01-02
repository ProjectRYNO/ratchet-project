// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf15
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/gfx_draw_rotated_sprite.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "effectVu.h"

extern u8 *vu1_bufPtr;
extern s32 Scrn[];
extern s32 Hud[];
extern f32 FastCos(f32);
extern f32 FastSin(f32);

/* v with x and y set. */
static inline s128 flat(s128 v, f32 x, f32 y)
{
	return vu0_set_xy(v, vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0)));
}

/* The packet word of a corner: x, y and the depth. */
static inline u64 vertex(s128 corner)
{
	return (u64)(((s32)vec_x(corner) + Scrn[4] - 8) | ((s64)((s32)vec_y(corner) + Scrn[5] - 8) << 16))
		   | ((s64)Hud[0] << 32);
}

/* Draws the texture given by tex0, texels 0 to (tw, th), as a blended quad centred on (x, y) and rotated
   by angle; h is the half size along the angle and w the half size across it. D33 preserves the retail partial vector
   writes. The first, second and third inputs have indeterminate bits. Only their unused
   z and w lanes survive the XY writes. This relies on SN GCC behavior. */
GAME_SECTION(Hud_DrawRotatedSprite16) void Hud_DrawRotatedSprite16(f32 x, f32 y, f32 w, f32 h, f32 angle, s32 tw, s32 th, u64 tex0)
{
	s128 first, second, third;
	s128 center, along, across;
	s128 c0, c1, c2, c3;
	u64 *packet;
	u8 *p;

	center = flat(third, x, y);
	along = flat(first, h * FastSin(angle), h * FastCos(angle));
	across = flat(second, -w * FastCos(angle), w * FastSin(angle));
	c0 = vu0_sub_xyz(vu0_add_xyz(center, along), across);
	c1 = vu0_add_xyz(vu0_add_xyz(center, along), across);
	c2 = vu0_sub_xyz(vu0_sub_xyz(center, along), across);
	c3 = vu0_add_xyz(vu0_sub_xyz(center, along), across);
	*(s32 *)(vu1_bufPtr + 0) = 0x10000007;
	*(s32 *)(vu1_bufPtr + 4) = 0;
	*(s32 *)(vu1_bufPtr + 8) = 0;
	*(s32 *)(vu1_bufPtr + 0xc) = 0x50000007;
	p = vu1_bufPtr;
	packet = (u64 *)(p + 0x10);
	vu1_bufPtr = (u8 *)packet;
	packet[0] = 0xb400000000008001UL;
	packet[1] = 0x53535353106UL;
	packet[2] = tex0;
	packet[3] = 0x154;
	packet[4] = 0x807f7f7f;
	packet[5] = tw << 4;
	packet[6] = vertex(c0);
	packet[7] = (th << 20) + (tw << 4);
	packet[8] = vertex(c1);
	packet[9] = 0;
	packet[10] = vertex(c2);
	packet[11] = th << 20;
	packet[12] = vertex(c3);
	packet[13] = 0;
	vu1_bufPtr += 0x70;
}
