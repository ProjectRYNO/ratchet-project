// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * include/vu0.h and include/vu0_fixed.h
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#ifndef MOVE_VECTOR_H
#define MOVE_VECTOR_H
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"
#include "fastfunc.h"

static inline s128 vu0_sqrt(s128 sum, s128 *saved)
{
	s128 root;
	s32 q;
	saved[0] = sum; VU0_OP("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); VU0_OP("vwaitq" : : "h"(q)); VU0_OP("vaddq.x %0, vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
}

static inline s128 vu0_sum_xy(s128 v)
{
	s128 sum;
	VU0_OP("vaddy.x %0, %1, %1y" : "=j"(sum) : "j"(v));
	return sum;
}

static inline s128 vu0_mul(s128 a, s128 b)
{
	s128 product;
	VU0_OP("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}

static inline f32 vu0_read_x(s128 v)
{
	f32 x;
	s128 bits;
	__asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
}

static inline f32 vec_z(s128 v)
{
	f32 r;
	s128 t;
	__asm__("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
	return r;
}

static inline s128 vu0_rotated_axis(void)
{
	s128 v;
	VU0_OP("vmr32.xyzw %0, vf0" : "=j"(v));
	return v;
}

static inline f32 vu0_lane_z(s128 v)
{
	f32 r;
	s128 a;
	__asm__("lwc1 %0, 8+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
	return r;
}

static inline s128 vu0_add_z(s128 v, s128 delta)
{
	VU0_OP("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(delta));
	return v;
}

static inline s128 vu0_float_x(f32 value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}

static inline s128 vu0_sub_z(s128 v, s128 delta)
{
	VU0_OP("vsubx.z %0, %0, %1x" : "+j"(v) : "j"(delta));
	return v;
}

static inline f32 vu0_load_f(const f32 *p)
{
	f32 r;
	__asm__("lwc1 %0, %1" : "=f"(r) : "m"(*p));
	return r;
}

#define vu0_const_x(word) \
	__extension__({ \
		s128 x_; \
		__asm__("li %0, %1" : "=r"(x_) : "i"(word)); \
		x_; \
	})

#define vu0_sum_acc(v, weight, acc) \
	__extension__({ \
		s128 sum_, v_ = (v), weight_ = (weight); \
		VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_)); \
		VU0_OP("vmaddz.x %0, %1, %2z" \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc)); \
		sum_; \
	})

static inline s128 vu0_ones(void)
{
	s128 v;
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(v));
	return v;
}

static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline s128 vu0_resize_in(s128 v, f32 length, s128 *saved)
{
	s128 out, r, product, weight, sum, scale;
	s32 bits, word, acc, q;

	weight = vu0_ones();
	product = vu0_mul(v, v);
	__asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
	__asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = v; VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum)); saved[0] = sum; __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum)); if (bits) {
		VU0_OP("vwaitq" : : );
		VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
	} else {
		VU0_OP("vsub.xyz %0, vf0, vf0" : "=j"(out) : "0"(v));
	}
	return out;
}

static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline s128 vu0_sum_lo_xyz(s128 v, s128 weight)
{
	s128 sum;
	s32 acc;

	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc));
	return sum;
}

#define vu0_resize_start(v, length, weight, r, sum, state) \
	{ \
		s128 product, scale; \
		s32 word; \
		__asm__("mfc1 %0, %1" : "=r"(word) : "f"(length)); \
		__asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word)); \
		r = v; \
		product = vu0_mul(r, r); \
		sum = vu0_sum_lo_xyz(product, weight); \
		VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale), "j"(sum)); \
	}

static inline s128 vu0_resize_copy(s128 v, f32 length)
{
	s128 weight = vu0_ones();
	s128 r, sum;
	s128 saved[2];
	s32 bits, state;

	vu0_resize_start(v, length, weight, r, sum, state);
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		VU0_OP("vwaitq" : : "h"(state));
		VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
	} else {
		VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(r));
	}
	return r;
}

static inline s128 vu0_from_quad(s128 raw)
{
	s128 v;
	__asm__("qmtc2 %1, %0" : "=j"(v) : "r"(raw));
	return v;
}

static inline void vu0_normalize(s128 *unit)
{
	s128 saved[2], sum;
	s32 bits, acc, q;
	sum = vu0_sum_acc(vu0_mul(*unit, *unit), vu0_ones(), acc);
	saved[0] = sum;
	VU0_OP("vrsqrt Q, vf0w, %1x" : "=h"(q) : "j"(sum));
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		s128 r;
		VU0_OP("vwaitq" : : );
		r = *unit;
		VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
		*unit = r;
	} else {
		s128 zero;
		VU0_OP("vsub.xyz %0, vf0, vf0" : "=j"(zero));
		*unit = saved[1] = zero;
	}
}

static inline s128 vu0_min_z(s128 v, s128 x)
{
	VU0_OP("vminix.z %0, %0, %1x" : "+j"(v) : "j"(x));
	return v;
}

static inline s128 vu0_add_apart_xyz(s128 a, s128 b)
{
	s128 r;
	VU0_OP("vadd.xyz %0, %0, %1" : "=j"(r) : "j"(b), "0"(a));
	return r;
}

static inline s128 vu0_scale_xyz(s128 v, s128 scale)
{
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
}

#define vu0_join(xy, zw) \
	__extension__({ \
		s128 v_; \
		__asm__("pcpyld %0, %1, %2" : "=r"(v_) : "r"(zw), "r"(xy)); \
		v_; \
	})

static inline s128 vu0_quad_floats(f32 lo, f32 hi)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
	return pair;
}

static inline s128 vu0_set_w(s128 v, s128 other)
{
	VU0_OP("vmove.w %0, %1" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vu0_add_x(s128 dst, s128 v)
{
	VU0_OP("vaddx.x %0, %0, %1x" : "+j"(dst) : "j"(v));
	return dst;
}

static inline s128 vu0_add_y(s128 dst, s128 v)
{
	VU0_OP("vaddx.y %0, %0, %1x" : "+j"(dst) : "j"(v));
	return dst;
}

#define vu0_c60_acc(angle, vf15, acc) \
	__extension__({ \
		s128 lanes_; \
		__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle)); \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15"); \
		VU0_OP("vcallms 0xc60\n\tqmfc2.i %0, $vf15" \
				: "=r"(lanes_), "=l"(acc) : "h"(vf15) : "vf15"); \
		lanes_; \
	})

static inline f32 vec_x(s128 v)
{
	f32 r;
	__asm__("mtc1 %1, %0" : "=f"(r) : "r"(v));
	return r;
}

#define vu0_lit_x_apart(value) \
	__extension__({ \
		s128 x_; \
		s32 a_; \
		__asm__("li.s %0, %2" : "=r"(x_), "=&r"(a_) : "F"((f32)(value))); \
		x_; \
	})

static inline s128 vu0_upper(u64 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, $0" : "=r"(v) : "r"(zw));
	return v;
}

static inline s128 vu0_w_bits_apart(s32 word)
{
	u64 zw;
	s32 a, b;

	__asm__("dsll32 %2, %3, 0" : "=&r"(a), "=&r"(b), "=r"(zw) : "r"(word));
	return vu0_upper(zw);
}

static inline s32 vu0_word(f32 value)
{
	s32 bits;
	__asm__("mfc1 %0, %1" : "=r"(bits) : "f"(value));
	return bits;
}

static inline f32 vu0_lane_w_from(const s128 *v)
{
	f32 r;

	__asm__("lwc1 %0, 12+%1" : "=f"(r) : "m"(*v));
	return r;
}

#define vu0_call_c60(angle, vf15) \
	__extension__({ \
		s128 lanes_; \
		__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle)); \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15"); \
		VU0_OP("vcallms 0xc60\n\tqmfc2.i %0, $vf15" \
				: "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo"); \
		lanes_; \
	})

static inline s128 vu0_set_xyz(s128 v, s128 xyz)
{
	VU0_OP("vmove.xyz %0, %1" : "+j"(v) : "j"(xyz));
	return v;
}

#define vu0_pair_const_q(lo_word, hi_word) \
	__extension__({ \
		s128 pair_; \
		s32 hi_, lo_; \
		__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1" \
				: "=r"(hi_), "=r"(lo_), "=r"(pair_) \
				: "i"(hi_word), "i"(lo_word)); \
		pair_; \
	})

static inline s128 vu0_set_z(s128 v, s128 z)
{
	VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(z));
	return v;
}

static inline s128 vu0_w_float(f32 w)
{
	u64 zw;
	s32 a;
	__asm__("dsll32 %1, %2, 0" : "=&r"(a), "=r"(zw) : "r"(w));
	return vu0_upper(zw);
}

#define vu0_load_x(value) \
	__extension__({ \
		s128 x_; \
		__asm__("lw %0, %1" : "=r"(x_) : "m"(value)); \
		x_; \
	})

#define vu0_lit_x(value) \
	__extension__({ \
		s128 x_; \
		__asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value))); \
		x_; \
	})

static inline s128 vu0_z_and_zero(f32 z)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,!F"(0.0f), "r,r"(z));
	return pair;
}

static inline void vu0_lanes_xy(s128 lanes, f32 *pair)
{
	s128 y;
	pair[0] = vec_x(lanes);
	__asm__("prot3w %0, %1" : "=r"(y) : "r"(lanes));
	pair[1] = vec_x(y);
}

#define vu0_sin_cos(angle, pair, vf15) vu0_lanes_xy(vu0_call_c60(angle, vf15), pair)

static inline s128 vu0_cross_xyz(s128 old, s128 a, s128 b)
{
	s128 r;
	s32 acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(old));
	return r;
}

#endif
