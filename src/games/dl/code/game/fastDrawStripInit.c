// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf8
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/vu1_sprite_program_setup.c and include/vu0.h.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
static inline s128 vu0_clear_xyz(s128 v)
{
	__asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(v));
	return v;
}
static inline s128 vu0_rotate_lanes(s128 v)
{
	s128 rotated;
	__asm__("vmr32.xyzw %0, %1" : "=j"(rotated) : "j"(v));
	return rotated;
}
static inline void vu0_store_axis(s128 *p)
{
	__asm__("sqc2 $vf0, %0" : "=m"(*p));
}
static inline s128 vu0_set_w(s128 v, s128 other)
{
	__asm__("vmove.w %0, %1" : "+j"(v) : "j"(other));
	return v;
}
static inline s128 vu0_upper(u64 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, $0" : "=r"(v) : "r"(zw));
	return v;
}
static inline s128 vu0_w_const(u16 high)
{
	u64 zw;
	u32 bits;
	__asm__("lui %0, %2\n\tdsll32 %1, %0, 0"
			: "=r"(bits), "=r"(zw) : "i"((u32)high));
	return vu0_upper(zw);
}
#define vu0_scale_lit(v, value) __extension__({                    \
	s128 v_ = (v), x_;                                            \
	__asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value)));          \
	__asm__("vmulx.xyz %0, %0, %1x" : "+j"(v_) : "j"(x_));          \
	v_; })

#define vu0_turn4_row(v, x, y, z, w, acc)                                                 \
	__extension__({                                                                      \
		s128 r_;                                                                        \
		__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v));                \
		__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v));     \
		__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v));     \
		__asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(v));        \
		r_;                                                                              \
	})

typedef struct viewRenderParams {
	/* 0x00 */ u8 pad000[0x190];
	/* 0x190 */ s128 f190;
	/* 0x1a0 */ s128 f1A0;
	/* 0x1b0 */ u8 pad1B0[0x220 - 0x1b0];
	/* 0x220 */ f32 f220;
	/* 0x224 */ u8 pad224[0x238 - 0x224];
	/* 0x238 */ f32 near_fog_intensity;
	/* 0x23c */ f32 far_fog_intensity;
	/* 0x240 */ s32 scissor_left;
	/* 0x244 */ s32 scissor_right;
	/* 0x248 */ s32 scissor_top;
	/* 0x24c */ s32 scissor_bottom;
} viewRenderParams_t;

extern s128 Camera[];
extern viewRenderParams_t VC;
extern s32 active_vu1_mpg;
extern u16 D_10F690[];
extern u8 D_10F6A0[];
extern u8 *vu1_bufPtr;
extern u64 reset_gs_regs_scis[];
f32 zOffset = 0.0f;
extern void VU1_addDataRef(u8 *, u32);
extern void VU1_resetDrawContexts(void);

/* A matrix that scales all three axes by 1024. */
static inline void scale_uniform(s128 *m)
{
	s128 base[1], zero;

	zero = vu0_clear_xyz(zero);
	base[0] = zero;
	m[2] = vu0_rotate_lanes(vu0_set_w(zero, vu0_w_const(0x4480)));
	m[1] = vu0_rotate_lanes(m[2]);
	m[0] = vu0_rotate_lanes(m[1]);
	vu0_store_axis(&m[3]);
}

/* The product of two matrices: the four rows of a turned by b. */
static inline void transform_rows(s128 *out, const s128 *a, const s128 *b)
{
	s128 x, y, z, w, r0, r1, r2, r3;
	s32 acc;

	x = b[0]; y = b[1]; z = b[2]; w = b[3];r0 = a[0]; r1 = a[1]; r2 = a[2]; r3 = a[3];
	out[0] = vu0_turn4_row(r0, x, y, z, w, acc);
	out[1] = vu0_turn4_row(r1, x, y, z, w, acc);
	out[2] = vu0_turn4_row(r2, x, y, z, w, acc);
	out[3] = vu0_turn4_row(r3, x, y, z, w, acc);
}

/* Loads VU1 program 8 if it is not loaded yet, then queues its setup data: two matrices made from the
 * camera's, a uniform scale of 1024 and the view constants, and writes the scissor words in two places.
 * zero is read before it is set, as on the disc: its w is what the register held. */
GAME_SECTION(FastDrawStripInit) void FastDrawStripInit(void)
{
	s128 scale[4];
	u8 *packet;
	u8 *q;
	viewRenderParams_t *view;

	scale_uniform(scale);
	scale[3] = vu0_set_w(vu0_scale_lit(Camera[0], -1024.0f), vu0_w_const(0x3f80));
	if (active_vu1_mpg != 8) {
		VU1_addDataRef(D_10F6A0, D_10F690[0]);
		active_vu1_mpg = 8;
	}
	*(s32 *)(vu1_bufPtr + 0) = 0x10000000;
	*(s32 *)(vu1_bufPtr + 4) = 0;
	*(s32 *)(vu1_bufPtr + 8) = 0x11000000;
	*(s32 *)(vu1_bufPtr + 0xc) = 0x1000404;
	packet = vu1_bufPtr;
	*(s32 *)(packet + 0x10) = 0;
	*(s32 *)(packet + 0x14) = 0;
	*(s32 *)(packet + 0x18) = 0;
	*(s32 *)(packet + 0x1c) = 0x6c0c43a4;
	q = packet + 0x20;
	transform_rows((s128 *)q, scale, Camera - 16);
	*(f32 *)(packet + 0x58) += zOffset;
	q = packet + 0x60;
	transform_rows((s128 *)q, scale, Camera - 8);
	*(f32 *)(packet + 0x98) += zOffset;
	view = &VC;
	*(s32 *)(packet + 0xa0) = 0x8000;
	*(s32 *)(packet + 0xa4) = 0x303ec000;
	*(s32 *)(packet + 0xa8) = 0x412;
	*(f32 *)(packet + 0xac) = view->f220;
	*(s128 *)(packet + 0xb0) = view->f190;
	*(s128 *)(packet + 0xc0) = view->f1A0;
	*(f32 *)(packet + 0xd0) = view->far_fog_intensity;
	*(f32 *)(packet + 0xd4) = view->near_fog_intensity;
	*(s32 *)(packet + 0xe0) = 0x3000000;
	*(s32 *)(packet + 0xe4) = 0x20001d2;
	*(s32 *)(packet + 0xe8) = 0x15000000;
	*(s32 *)(packet + 0xd8) = 0;
	*(s32 *)(packet + 0xdc) = 0;
	*(s32 *)(packet + 0xec) = 0;
	q = packet + 0xf0;
	*(s32 *)vu1_bufPtr |= ((q - vu1_bufPtr) >> 4) - 1;
	vu1_bufPtr = q;
	reset_gs_regs_scis[2] = (u64)view->scissor_left | ((u64)view->scissor_right << 16) | ((u64)view->scissor_top << 32) | ((u64)view->scissor_bottom << 48);
	reset_gs_regs_scis[4] = (u64)view->scissor_left | ((u64)view->scissor_right << 16) | ((u64)view->scissor_top << 32) | ((u64)view->scissor_bottom << 48);
	VU1_resetDrawContexts();
}
