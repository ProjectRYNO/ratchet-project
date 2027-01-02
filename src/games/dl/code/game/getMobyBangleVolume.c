// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf8
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/moby/moby_part_bounding_sphere.c and include/vu0.h.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

static inline f32 vu0_read_x(s128 v)
{
	f32 x;
	s128 bits;
	__asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
}

static inline s128 vu0_ones(void)
{
	s128 v;
	__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(v));
	return v;
}

static inline s128 vu0_mul(s128 a, s128 b)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}

static inline s128 vu0_sum_xyz(s128 v, s128 weight)
{
	__asm__("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "+j"(weight) : "j"(v));
	return weight;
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

static inline s128 vu0_turn4(s128 v, const s128 *m)
{
	s128 r;
	s32 acc;
	__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	__asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r) : "l"(acc), "j"(m[3]), "j"(v));
	return r;
}

static inline s128 vu0_w_float(f32 w)
{
	u64 zw;
	s32 a;
	__asm__("dsll32 %1, %2, 0" : "=&r"(a), "=r"(zw) : "r"(w));
	return vu0_upper(zw);
}

static inline s128 vu0_sqrt(s128 sum, s128 *saved)
{
	s128 root;
	s32 q;
	saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
}
#define vu0_turn_acc(v, m, acc)                                                \
	__extension__({                                                            \
		s128 v_ = (v), r_;                                                    \
		const s128 *m_ = (m);                                                 \
		__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m_[0]), "j"(v_)); \
		__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m_[1]), "j"(v_)); \
		__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m_[2]), "j"(v_)); \
		__asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r_) : "l"(acc), "j"(v_));  \
		r_;                                                                    \
	})

typedef struct bounds {
	/* 0x00 */ u8 pad0[6];
	/* 0x06 */ s16 first_bone;
	/* 0x08 */ u8 pad8[6];
	/* 0x0e */ s16 second_bone;
} bounds_t;
typedef union entry {
	/* 0x00 */ s64 packed[2];
	/* 0x00 */ bounds_t b;
} entry_t;

typedef struct moby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[4];
	/* 0x24 */ u8 *class_data;
	/* 0x28 */ u8 pad28[0x30];
	/* 0x58 */ s128 (*joint_matrices)[4];
	/* 0x5c */ u8 pad5C[0x14];
	/* 0x70 */ f32 f70;
	/* 0x74 */ u8 pad74[0x4c];
	/* 0xc0 */ s128 fC0[3];
} moby_t;

extern void FastVectorFromSignedShorts(s128 *, s64);

/* A point: w is 1. */

static inline s128 as_point(s128 v)
{
	__asm__("vmove.w %0, $vf0" : "+j"(v));
	return v;
}

/* Turns two vectors by the same rows. */

static inline void turn_both(s128 *a, s128 *b, const s128 *m)
{
	s32 acc;

	*a = vu0_turn_acc(*a, m, acc);
	*b = vu0_turn_acc(*b, m, acc);
}

/* The distance between two points. */

static inline f32 distance(s128 a, s128 b)
{
	s128 saved[2];

	a = vu0_sub_xyz(a, b);
	a = vu0_mul(a, a);
	return vu0_read_x(vu0_sqrt(vu0_sum_xyz(a, vu0_ones()), saved));
}

/* The sphere round one part of a moby: half way between the two corners of its box, moved by the bones they hang on. */

GAME_SECTION(GetMobyBangleVolume) void GetMobyBangleVolume(moby_t *moby, s32 part, s128 *sphere)
{
	s128 temp[1];
	s128 middle;
	f32 radius;
	const s128 *axes;
	s128 corner_low;
	s128 corner_high;
	entry_t *entry = (entry_t *)moby->class_data + moby->class_data[0x2c];

	entry += part + 4;
	FastVectorFromSignedShorts(&corner_low, entry->packed[0]);
	FastVectorFromSignedShorts(&corner_high, entry->packed[1]);
	corner_low = as_point(corner_low);
	corner_high = as_point(corner_high);
	if (entry->b.first_bone >= 0) {
		axes = (const s128 *)((entry->b.first_bone << 6) + (u32)moby->joint_matrices);
		temp[0] = vu0_turn4(corner_low, axes);
		corner_low = temp[0];
	}
	if (entry->b.second_bone >= 0) {
		axes = (const s128 *)((entry->b.second_bone << 6) + (u32)moby->joint_matrices);
		temp[0] = vu0_turn4(corner_high, axes);
		corner_high = temp[0];
	}
	corner_low = vu0_scale_xyz(corner_low, vu0_float_x(moby->f70 * 0.0009765625f));
	corner_high = vu0_scale_xyz(corner_high, vu0_float_x(moby->f70 * 0.0009765625f));
	turn_both(&corner_low, &corner_high, moby->fC0);
	corner_low = vu0_add_xyz(corner_low, moby->position);
	corner_high = vu0_add_xyz(corner_high, moby->position);
	middle = vu0_add_xyz(corner_low, corner_high);
	middle = vu0_scale_xyz(middle, vu0_const_x(0x3f000000));
	*sphere = middle;
	radius = distance(*sphere, corner_low);
	*sphere = vu0_set_w(*sphere, vu0_w_float(radius));
}
