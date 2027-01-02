// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/view_project_point_to_screen.c and include/vu0.h.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
static inline f32 vec_w(s128 v)
{
	s128 upper;
	s128 bits;
	f32 w;

	__asm__("pcpyud %1, %3, %3\n\t"
			"prot3w %2, %1\n\t"
			"mtc1 %2, %0"
			: "=f"(w), "=&r"(upper), "=&r"(bits) : "r"(v));
	return w;
}
static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	__asm__("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}
static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	__asm__("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}
static inline s128 vu0_scale_xyz(s128 v, s128 scale)
{
	__asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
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
static inline s128 vu0_float_x(f32 value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}
#define vu0_const_x(word)                                 \
	__extension__({                                       \
		s128 x_;                                         \
		__asm__("li %0, %1" : "=r"(x_) : "i"(word));      \
		x_;                                               \
	})

static inline s128 vu0_mul_xyz(s128 v, s128 other)
{
	__asm__("vmul.xyz %0, %0, %1" : "+j"(v) : "j"(other));
	return v;
}
static inline s128 vu0_turn4_self(s128 v, const s128 *m)
{
	s32 acc;
	__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	__asm__("vmaddw.xyzw %0, %2, %0w" : "+j"(v) : "l"(acc), "j"(m[3]));
	return v;
}

typedef struct screen {
	/* 0x00 */ s128 middle;
	/* 0x10 */ s128 scale;
} screen_t;

extern s128 Camera;
extern screen_t D_1D3F70;
extern f32 view_focal_scale[] __asm__("VC+0x220");

extern void FastMemCopy(void *, const void *, s32);

/* Where a point of the world is on the screen, both lanes copied out. */
GAME_SECTION(CalcWorldSpaceUV) void CalcWorldSpaceUV(s128 point, f32 *out)
{
	s128 *eye = &Camera;
	s128 v;

	v = vu0_set_w(vu0_scale_xyz(vu0_sub_xyz(point, *eye), vu0_const_x(0x44800000)), vu0_w_const(0x3f80));
	v = vu0_turn4_self(v, eye - 0x10);
	v = vu0_scale_xyz(v, vu0_float_x(view_focal_scale[0] / vec_w(v)));
	v = vu0_add_xyz(v, D_1D3F70.middle);
	v = vu0_mul_xyz(v, D_1D3F70.scale);
	FastMemCopy(out, &v, 8);
}
