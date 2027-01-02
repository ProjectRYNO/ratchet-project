// SPDX-License-Identifier: GPL-3.0-only
// License text in ../drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * include/vu0.h and include/vu0_fixed.h
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#ifndef UPDATE_VECTOR_H
#define UPDATE_VECTOR_H
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"
#include "fastfunc.h"
register s128 vu0_vf0 __asm__("vf0");

#define vu0_sum_acc(v, weight, acc) \
	__extension__({ \
		s128 sum_, v_ = (v), weight_ = (weight); \
		VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_)); \
		VU0_OP("vmaddz.x %0, %1, %2z" \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc)); \
		sum_; \
	})

static inline s128 vu0_mul(s128 a, s128 b)
{
	s128 product;
	VU0_OP("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}

static inline s128 vu0_ones(void)
{
	s128 v;
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(v));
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

static inline s128 vu0_rotated_axis(void)
{
	s128 v;
	VU0_OP("vmr32.xyzw %0, vf0" : "=j"(v));
	return v;
}

static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline f32 vu0_read_x(s128 v)
{
	f32 x;
	s128 bits;
	__asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
}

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

static inline s128 vu0_cross_xyz(s128 old, s128 a, s128 b)
{
	s128 r;
	s32 acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(old));
	return r;
}

#define vu0_scale_lit(v, value) __extension__({ \
	s128 v_ = (v), x_; \
	__asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value))); \
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v_) : "j"(x_)); \
	v_; })

static inline s128 vu0_add_apart_xyz(s128 a, s128 b)
{
	s128 r;
	VU0_OP("vadd.xyz %0, %0, %1" : "=j"(r) : "j"(b), "0"(a));
	return r;
}

static inline s128 vu0_set_w(s128 v, s128 other)
{
	VU0_OP("vmove.w %0, %1" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vu0_upper(u64 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, $0" : "=r"(v) : "r"(zw));
	return v;
}

#define vu0_w_bits(word) \
	__extension__({ \
		u64 zw_; \
		s32 bits_; \
		__asm__("li %0, %2\n\tdsll32 %1, %0, 0" \
				: "=r"(bits_), "=r"(zw_) : "i"(word)); \
		vu0_upper(zw_); \
	})

static inline s128 vu0_scale_xyz(s128 v, s128 scale)
{
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
}

static inline s128 vu0_float_x(f32 value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}

static inline f32 vec_x(s128 v)
{
	f32 r;
	__asm__("mtc1 %1, %0" : "=f"(r) : "r"(v));
	return r;
}

static inline f32 vec_y(s128 v)
{
	f32 r;
	s128 t;
	__asm__("prot3w %1, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
	return r;
}

static inline f32 vec_z(s128 v)
{
	f32 r;
	s128 t;
	__asm__("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
	return r;
}

static inline s128 vu0_pack(u64 xy, u64 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
	return v;
}

static inline u64 vu0_xy_floats(f32 x, f32 y)
{
	u64 pair;
	s32 a, b;
	__asm__("pextlw %2, %4, %3" : "=r"(a), "=r"(b), "=r"(pair) : "r"(x), "r"(y));
	return pair;
}

static inline u64 vu0_z_float(f32 z)
{
	u64 pair;
	s32 a;
	__asm__("pextlw %1, $0, %2" : "=r"(a), "=r"(pair) : "r"(z));
	return pair;
}

#define vu0_pair_const(lo_word, hi_word) \
	__extension__ ({ \
		u64 pair_; \
		s32 hi_, lo_; \
		__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1" \
				: "=r"(hi_), "=r"(lo_), "=r"(pair_) \
				: "i"(hi_word), "i"(lo_word)); \
		pair_; \
	})

static inline f32 vu0_lane_z(s128 v)
{
	f32 r;
	s128 a;
	__asm__("lwc1 %0, 8+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
	return r;
}

static inline s128 vu0_sum_lo_xyz(s128 v, s128 weight)
{
	s128 sum;
	s32 acc;

	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc));
	return sum;
}

static inline s128 vu0_add_z(s128 v, s128 delta)
{
	VU0_OP("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(delta));
	return v;
}

static inline s128 vu0_set_z(s128 v, s128 z)
{
	VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(z));
	return v;
}

static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

#define vu0_ones_here() \
	__extension__({ \
		s128 ones_; \
		VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(ones_)); \
		ones_; \
	})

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

static inline s128 vu0_z_and_zero(f32 z)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,!F"(0.0f), "r,r"(z));
	return pair;
}

static inline s128 vu0_quad_xy(f32 x, f32 y)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %4, %3" : "=r"(a), "=r"(b), "=r"(pair) : "r"(x), "r"(y));
	return pair;
}

#define vu0_z_const(z_word) \
	__extension__({ \
		s128 pair_; \
		s32 z_; \
		__asm__("li %1, %2\n\tpextlw %0, $0, %1" \
				: "=r"(pair_), "=r"(z_) : "i"(z_word)); \
		pair_; \
	})

static inline s128 vu0_sub_z(s128 v, s128 delta)
{
	VU0_OP("vsubx.z %0, %0, %1x" : "+j"(v) : "j"(delta));
	return v;
}

#define vu0_const_x(word) \
	__extension__({ \
		s128 x_; \
		__asm__("li %0, %1" : "=r"(x_) : "i"(word)); \
		x_; \
	})

static inline s128 vu0_resize_own(s128 v, f32 length)
{
	s128 out, r, product, weight, sum, scale;
	s128 saved[2];
	s32 bits, word, acc, q;

	weight = vu0_ones();
	product = vu0_mul(v, v);
	__asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
	__asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = v; VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		VU0_OP("vwaitq" : : );
		VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
	} else {
		VU0_OP("vsub.xyz %0, vf0, vf0" : "=j"(out) : "0"(v));
	}
	return out;
}

static inline s128 vu0_zero_r(void)
{
	register s128 zero __asm__("$0");
	return zero;
}

static inline s128 vu0_zero(void)
{
	s128 v;
	s32 a;
	__asm__("qmtc2 $0, %0" : "=j"(v), "=l"(a));
	return v;
}

static inline s128 vu0_copy_z(s128 v, s128 z)
{
	VU0_OP("vmove.z %0, %1" : "+j"(v) : "j"(z));
	return v;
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

#define vu0_resize_begin(v, length, squared, r, out, sum, q) \
	{ \
		s128 scale; \
		s32 word; \
		r = *(v); \
		__asm__("mfc1 %0, %1" : "=r"(word) : "f"(length)); \
		__asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word)); \
		out = r; \
		sum = squared; \
		VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum)); \
	}

static inline s128 vu0_resize_by(const s128 *v, f32 length, s128 weight)
{
	s128 out, r, sum;
	s128 saved[2];
	s32 bits, q;

	vu0_resize_begin(v, length, vu0_sum_lo_xyz(vu0_mul(out, out), weight), r, out, sum, q);
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		VU0_OP("vwaitq" : : "h"(q));
		VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
	} else {
		VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(out));
	}
	return out;
}

static inline s128 vu0_resize_at(const s128 *v, f32 length)
{
	return vu0_resize_by(v, length, vu0_ones());
}

static inline s128 vu0_sum_own_ones(s128 products)
{
	s128 sum;
	s32 acc;

	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(products));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(sum), "j"(products), "l"(acc));
	return sum;
}

static inline s128 vu0_square(s128 v)
{
	s128 product;
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(product) : "j"(v));
	return product;
}

static inline s128 vu0_resize_own_ones(const s128 *v, f32 length)
{
	s128 out, r, sum;
	s128 saved[2];
	s32 bits, q;

	vu0_resize_begin(v, length, vu0_sum_own_ones(vu0_square(out)), r, out, sum, q);
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		VU0_OP("vwaitq" : : "h"(q));
		VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
	} else {
		VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(out));
	}
	return out;
}

static inline s128 vu0_scale_z(s128 v, s128 x)
{
	VU0_OP("vmulx.z %0, %0, %1x" : "+j"(v) : "j"(x));
	return v;
}

static inline s128 vu0_max_z(s128 v, s128 x)
{
	VU0_OP("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
	return v;
}

static inline s128 vu0_sub(s128 a, s128 b)
{
	VU0_OP("vsub.xyzw %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline s128 vu0_sqrt_slot_x(s128 sum, s128 *slot)
{
	s128 root;
	VU0_OP("vsqrt Q, %0x" : : "j"(sum));
	*slot = sum;
	VU0_OP("vwaitq");
	VU0_OP("vaddq.x %0, vf0, Q" : "=j"(root) : "m"(*slot));
	return root;
}

static inline s128 vu0_lerp_xyz(s128 a, s128 b, s128 t)
{
	s32 acc;
	VU0_OP("vaddax.xyz ACC, %1, vf0x" : "=l"(acc) : "j"(a));
	VU0_OP("vmsubax.xyz ACC, %2, %3x" : "=l"(acc) : "0"(acc), "j"(a), "j"(t));
	VU0_OP("vmaddx.xyz %0, %2, %3x" : "+j"(a) : "l"(acc), "j"(b), "j"(t));
	return a;
}

#define vu0_load_x(value) \
	__extension__({ \
		s128 x_; \
		__asm__("lw %0, %1" : "=r"(x_) : "m"(value)); \
		x_; \
	})

static inline s128 vu0_sub_y_w(s128 v, s128 a, s128 b)
{
	VU0_OP("vsuby.w %0, %1, %2y" : "+j"(v) : "j"(a), "j"(b));
	return v;
}

static inline s128 vu0_clear(void)
{
	s128 result;
	VU0_OP("vsub.xyzw %0, vf0, vf0" : "=j"(result));
	return result;
}

#define vu0_c60_apart(angle, vf15) \
	__extension__({ \
		s128 word_; \
		s128 lanes_; \
		__asm__("mfc1 %0, %1" : "=r"(word_) : "f"(angle)); \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(word_) : "vf15"); \
		VU0_OP("vcallms 0xc60\n\tqmfc2.i %0, $vf15" \
				: "=r"(lanes_) : "h"(vf15) : "vf15", "lo"); \
		lanes_; \
	})

static inline s128 vu0_spin_back(s128 v, s128 q)
{
	s128 t;
	s32 acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q), "j"(v));
	VU0_OP("vmsubaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v), "j"(q));
	VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(t), "+l"(acc) : "j"(v), "j"(q));
	VU0_OP("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q), "j"(t));
	VU0_OP("vmaddaw.xyz ACC, %1, vf0w" : "+l"(acc) : "j"(v));
	VU0_OP("vopmsub.xyz %0, %1, %2" : "+j"(v) : "j"(t), "j"(q), "l"(acc));
	return v;
}

static inline s128 vu0_scale_root2(s128 quat)
{
	s128 root;
	s32 word;

	__asm__("lui %0, 0x3fb5" : "=r"(word));
	__asm__("ori %0, %0, 0x4f3" : "+r"(word));
	__asm__("qmtc2 %1, %0" : "=j"(root) : "r"(word));
	VU0_OP("vmulx.xyzw %0, %0, %1x" : "+j"(quat) : "j"(root));
	return quat;
}

static inline void vu0_lanes_xy(s128 lanes, f32 *pair)
{
	s128 y;
	pair[0] = vec_x(lanes);
	__asm__("prot3w %0, %1" : "=r"(y) : "r"(lanes));
	pair[1] = vec_x(y);
}

static inline s128 vu0_set_x(s128 v, s128 x)
{
	VU0_OP("vaddx.x %0, vf0, %1x" : "+j"(v) : "j"(x));
	return v;
}

static inline s128 vu0_set_y(s128 v, s128 y)
{
	VU0_OP("vaddx.y %0, vf0, %1x" : "+j"(v) : "j"(y));
	return v;
}

static inline f32 vu0_stored_x(s128 sum)
{
	s128 saved[1];

	saved[0] = sum;
	return vu0_read_x(sum);
}

static inline s128 vu0_w_float(f32 w)
{
	u64 zw;
	s32 a;
	__asm__("dsll32 %1, %2, 0" : "=&r"(a), "=r"(zw) : "r"(w));
	return vu0_upper(zw);
}

static inline f32 vu0_lane_w(s128 v)
{
	f32 r;
	s128 a, b;
	__asm__("lwc1 %0, 12+%3" : "=f"(r), "=r"(a), "=r"(b) : "m*r"(v));
	return r;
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

static inline s128 vu0_turn4(s128 v, const s128 *m)
{
	s128 r;
	s32 acc;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	VU0_OP("vmaddw.xyzw %0, %2, %3w" : "=j"(r) : "l"(acc), "j"(m[3]), "j"(v));
	return r;
}

#define vu0_turn4_row(v, x, y, z, w, acc) \
	__extension__({ \
		s128 r_; \
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v)); \
		VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); \
		VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v)); \
		VU0_OP("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(v)); \
		r_; \
	})

static inline s128 vu0_sum_slot_xyz(s128 v, s128 weight, s128 *slot)
{
	s128 sum;
	VU0_OP("vadday.x ACC, %1, %1y" : "=m"(*slot) : "j"(v));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "m"(*slot));
	return sum;
}

static inline s128 vu0_sum_xyz(s128 v, s128 weight)
{
	VU0_OP("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "+j"(weight) : "j"(v));
	return weight;
}

static inline s128 vu0_dot_xyz(s128 a, s128 b)
{
	s128 product = vu0_mul(a, b);
	return vu0_sum_xyz(product, vu0_ones());
}

static inline u64 vu0_pair_floats(f32 lo, f32 hi)
{
	u64 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
	return pair;
}

static inline s128 vu0_w_const(u16 high)
{
	u64 zw;
	u32 bits;
	__asm__("lui %0, %2\n\tdsll32 %1, %0, 0"
			: "=r"(bits), "=r"(zw) : "i"((u32)high));
	return vu0_upper(zw);
}

#define vu0_cross_on_acc(old, a, b, acc) \
	({ \
		s128 r__ = (old), a__ = (a), b__ = (b); \
		VU0_OP("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(a__), "j"(b__)); \
		VU0_OP("vopmsub.xyz %0, %3, %2" : "+j"(r__) : "l"(acc), "j"(a__), "j"(b__)); \
		r__; \
	})

static inline s128 vu0_sum_by(s128 product, s128 weight, s32 *acc)
{
	s128 sum;

	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(*acc) : "j"(product));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(*acc));
	return sum;
}

#define vu0_resize_at_line(v, length, acc) \
	__extension__({ \
		s128 weight__ = vu0_ones(), out__, r__, sum__, scale__, saved__[2]; \
		s32 bits__, state__, word__; \
		f32 length__ = (length); \
		r__ = *(v); \
		word__ = *(s32 *)&length__; \
		__asm__("qmtc2.ni %1, %0" : "=j"(scale__) : "r"(word__)); \
		out__ = r__; \
		sum__ = vu0_sum_by(vu0_square(out__), weight__, acc); \
		VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(state__) : "j"(scale__), "j"(sum__)); \
		saved__[0] = sum__; \
		__asm__("qmfc2.ni %0, %1" : "=r"(bits__) : "j"(sum__)); \
		if (bits__) { \
			VU0_OP("vwaitq" : : "h"(state__)); \
			VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(out__) : "0"(r__) : "hi"); \
		} else { \
			VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(out__)); \
		} \
		out__; \
	})

#define vu0_cross_acc(old, a, b, acc) \
	__extension__({ \
		s128 r_ = (old), a_ = (a), b_ = (b); \
		VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a_), "j"(b_)); \
		VU0_OP("vopmsub.xyz %0, %2, %3" \
				: "+j"(r_) : "l"(acc), "j"(b_), "j"(a_)); \
		r_; \
	})

#define vu0_spin_acc(v, q, acc) \
	__extension__({ \
		s128 v_ = (v), q_ = (q), t_; \
		VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q_), "j"(v_)); \
		VU0_OP("vmaddaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v_), "j"(q_)); \
		VU0_OP("vopmsub.xyz %0, %1, %2" : "=j"(t_) : "j"(v_), "j"(q_), "l"(acc));\
		VU0_OP("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q_), "j"(t_)); \
		VU0_OP("vmaddaw.xyz ACC, %1, vf0w" : "+l"(acc) : "j"(v_)); \
		VU0_OP("vopmsub.xyz %0, %1, %2" : "+j"(v_) : "j"(t_), "j"(q_), "l"(acc));\
		v_; \
	})

static inline s128 vu0_scale(s128 a, s128 b)
{
	s128 result;
	VU0_OP("vmulx.xyzw %0, %1, %2x" : "=j"(result) : "j"(a), "j"(b));
	return result;
}

static inline s128 vu0_root2_q(void)
{
	s128 x;
	s128 word;
	__asm__("lui %0, 0x3fb5" : "=r"(word));
	__asm__("ori %0, %0, 0x4f3" : "+r"(word));
	__asm__("qmtc2 %1, %0" : "=j"(x) : "r"(word));
	return x;
}

static inline s128 vu0_axis_quat(s128 axis, f32 half)
{
	s32 vf15;
	s128 quat, lanes;

	lanes = vu0_c60_apart(half, vf15);
	VU0_OP("vmulx.xyz %0, %1, %2x" : "=j"(quat) : "j"(axis), "j"(lanes));
	return vu0_sub_y_w(quat, vu0_clear(), lanes);
}

#define vu0_xy_const(x_word, y_word) \
	__extension__({ \
		s128 pair_; \
		s32 x_, y_; \
		__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %1, %0" \
				: "=r"(x_), "=r"(y_), "=r"(pair_) \
				: "i"(x_word), "i"(y_word)); \
		pair_; \
	})

static inline s32 vu0_low_word(s128 v)
{
	s32 word;
	__asm__("qmfc2.ni %0, %1" : "=r"(word) : "j"(v));
	return word;
}

#define vu0_resize_test(length, sum, state) \
	__extension__({ \
		s128 scale_; \
		s32 word_; \
		__asm__("mfc1 %0, %1" : "=r"(word_) : "f"(length)); \
		__asm__("qmtc2 %1, %0" : "=j"(scale_) : "r"(word_)); \
		VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale_), "j"(sum)); \
		vu0_low_word(sum); \
	})

#define vu0_resize_product(out, r, state) \
	{ \
		VU0_OP("vwaitq" : : ); \
		VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(state) : "0"(r), "h"(state)); \
	}

static inline s128 vu0_clear_xyz(s128 v)
{
	VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(v));
	return v;
}

static inline f32 vu0_load_f(const volatile f32 *p)
{
	f32 r;
	__asm__("lwc1 %0, %1" : "=f"(r) : "m"(*p));
	return r;
}

static inline s128 vu0_from_quad(s128 raw)
{
	s128 v;
	__asm__("qmtc2 %1, %0" : "=j"(v) : "r"(raw));
	return v;
}

static inline s128 vu0_resize_self_acc(s128 v, f32 length, s32 *acc)
{
	s128 r, product, weight, sum, scale;
	s128 saved[2];
	s32 bits, word, q;

	word = *(s32 *)&length;
	weight = vu0_ones();
	product = vu0_mul(v, v);
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(*acc) : "j"(product));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(*acc));
	__asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = v; VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		VU0_OP("vwaitq" : : );
		VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(v), "=h"(q) : "0"(r), "h"(q));
	} else {
		VU0_OP("vsub.xyz %0, vf0, vf0" : "=j"(v) : "0"(v));
	}
	return v;
}


#endif
