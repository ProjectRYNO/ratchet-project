// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * include/vu0.h and include/vu0_fixed.h
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#ifndef MOBYUTIL_VECTOR_H
#define MOBYUTIL_VECTOR_H
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"
#include "fastfunc.h"

static inline s128 vu0_scale_xyz(s128 v, s128 scale)
{
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
}

#define vu0_const_x(word) \
	__extension__({ \
		s128 x_; \
		__asm__("li %0, %1" : "=r"(x_) : "i"(word)); \
		x_; \
	})

static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline s128 vu0_copy(s128 v)
{
	s128 copy;
	VU0_OP("vmove.xyzw %0, %1" : "=j"(copy) : "j"(v));
	return copy;
}

static inline s128 vu0_float_x(f32 value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}

static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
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

static inline f32 vec_z(s128 v)
{
	f32 r;
	s128 t;
	__asm__("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
	return r;
}

static inline s128 vu0_set_z(s128 v, s128 z)
{
	VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(z));
	return v;
}

static inline s128 vu0_add_z(s128 v, s128 delta)
{
	VU0_OP("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(delta));
	return v;
}

static inline f32 vu0_lane_z(s128 v)
{
	f32 r;
	s128 a;
	__asm__("lwc1 %0, 8+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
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

static inline s128 vu0_sum_lo_xyz(s128 v, s128 weight)
{
	s128 sum;
	s32 acc;

	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc));
	return sum;
}

static inline s128 vu0_mul(s128 a, s128 b)
{
	s128 product;
	VU0_OP("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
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

static inline s128 vu0_ones(void)
{
	s128 v;
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(v));
	return v;
}

static inline s128 vu0_resize_at(const s128 *v, f32 length)
{
	return vu0_resize_by(v, length, vu0_ones());
}

static inline f32 vec_x(s128 v)
{
	f32 r;
	__asm__("mtc1 %1, %0" : "=f"(r) : "r"(v));
	return r;
}

static inline void vu0_lanes_xy(s128 lanes, f32 *pair)
{
	s128 y;
	pair[0] = vec_x(lanes);
	__asm__("prot3w %0, %1" : "=r"(y) : "r"(lanes));
	pair[1] = vec_x(y);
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

#define vu0_sin_cos(angle, pair, vf15) vu0_lanes_xy(vu0_call_c60(angle, vf15), pair)

static inline s128 vu0_set_xyz(s128 v, s128 xyz)
{
	VU0_OP("vmove.xyz %0, %1" : "+j"(v) : "j"(xyz));
	return v;
}

static inline s128 vu0_pack(u64 xy, u64 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
	return v;
}

static inline u64 vu0_pair_floats(f32 lo, f32 hi)
{
	u64 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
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

static inline s128 vu0_square(s128 v)
{
	s128 product;
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(product) : "j"(v));
	return product;
}

static inline s128 vu0_sum_xy(s128 v)
{
	s128 sum;
	VU0_OP("vaddy.x %0, %1, %1y" : "=j"(sum) : "j"(v));
	return sum;
}

static inline f32 vu0_lane_w(s128 v)
{
	f32 r;
	s128 a, b;
	__asm__("lwc1 %0, 12+%3" : "=f"(r), "=r"(a), "=r"(b) : "m*r"(v));
	return r;
}

static inline s128 vu0_rotated_axis(void)
{
	s128 v;
	VU0_OP("vmr32.xyzw %0, vf0" : "=j"(v));
	return v;
}

static inline f32 vec_y(s128 v)
{
	f32 r;
	s128 t;
	__asm__("prot3w %1, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
	return r;
}

#define vu0_lerp_acc(a, b, t, acc) \
	__extension__({ \
		s128 a_ = (a), b_ = (b), t_ = (t); \
		VU0_OP("vaddax.xyz ACC, %1, vf0x" : "=l"(acc) : "j"(a_)); \
		VU0_OP("vmsubax.xyz ACC, %2, %3x" \
				: "=l"(acc) : "0"(acc), "j"(a_), "j"(t_)); \
		VU0_OP("vmaddx.xyz %0, %2, %3x" \
				: "+j"(a_) : "l"(acc), "j"(b_), "j"(t_)); \
		a_; \
	})

#define vu0_sum_acc(v, weight, acc) \
	__extension__({ \
		s128 sum_, v_ = (v), weight_ = (weight); \
		VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_)); \
		VU0_OP("vmaddz.x %0, %1, %2z" \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc)); \
		sum_; \
	})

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

static inline s128 vu0_w_float(f32 w)
{
	u64 zw;
	s32 a;
	__asm__("dsll32 %1, %2, 0" : "=&r"(a), "=r"(zw) : "r"(w));
	return vu0_upper(zw);
}

static inline s128 vu0_scale(s128 a, s128 b)
{
	s128 result;
	VU0_OP("vmulx.xyzw %0, %1, %2x" : "=j"(result) : "j"(a), "j"(b));
	return result;
}

#define vu0_join(xy, zw) \
	__extension__({ \
		s128 v_; \
		__asm__("pcpyld %0, %1, %2" : "=r"(v_) : "r"(zw), "r"(xy)); \
		v_; \
	})

static inline s128 vu0_quad_xy(f32 x, f32 y)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %4, %3" : "=r"(a), "=r"(b), "=r"(pair) : "r"(x), "r"(y));
	return pair;
}

static inline s128 vu0_z_float_q(f32 z)
{
	s128 pair;
	s32 a;
	__asm__("pextlw %1, $0, %2" : "=r"(a), "=r"(pair) : "r"(z));
	return pair;
}

#define vu0_scale_lit(v, value) __extension__({ \
	s128 v_ = (v), x_; \
	__asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value))); \
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v_) : "j"(x_)); \
	v_; })

static inline s128 vu0_turn_self(s128 v, const s128 *m)
{
	s32 acc;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	VU0_OP("vmaddw.xyzw %0, vf0, %0w" : "+j"(v) : "l"(acc));
	return v;
}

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

static inline s128 vu0_quad_floats(f32 lo, f32 hi)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
	return pair;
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

#define vu0_load_x(value) \
	__extension__({ \
		s128 x_; \
		__asm__("lw %0, %1" : "=r"(x_) : "m"(value)); \
		x_; \
	})

static inline s128 vu0_sum_xyz(s128 v, s128 weight)
{
	VU0_OP("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "+j"(weight) : "j"(v));
	return weight;
}

static inline s128 vu0_unit_r(void)
{
	register s128 unit __asm__("vf0");
	return unit;
}

static inline f32 vu0_load_f(const f32 *p)
{
	f32 r;
	__asm__("lwc1 %0, %1" : "=f"(r) : "m"(*p));
	return r;
}

#define vu0_add_z_lit(v, value) __extension__({ \
	s128 v_ = (v), x_; \
	__asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value))); \
	VU0_OP("vaddx.z %0, %0, %1x" : "+j"(v_) : "j"(x_)); \
	v_; })

static inline s128 vu0_lerp_xyz(s128 a, s128 b, s128 t)
{
	s32 acc;
	VU0_OP("vaddax.xyz ACC, %1, vf0x" : "=l"(acc) : "j"(a));
	VU0_OP("vmsubax.xyz ACC, %2, %3x" : "=l"(acc) : "0"(acc), "j"(a), "j"(t));
	VU0_OP("vmaddx.xyz %0, %2, %3x" : "+j"(a) : "l"(acc), "j"(b), "j"(t));
	return a;
}

static inline s128 vu0_z_and_zero(f32 z)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,!F"(0.0f), "r,r"(z));
	return pair;
}

static inline s128 vu0_turn(s128 v, const s128 *m)
{
	s128 r;
	s32 acc;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	VU0_OP("vmaddw.xyzw %0, vf0, %2w" : "=&j"(r) : "l"(acc), "j"(v));
	return r;
}

static inline void vu0_store_quad(s128 *out, s128 v)
{
	__asm__("sq %1, %0" : "=m"(*out) : "r"(v));
}

static inline s128 vu0_scale_f(s128 v, f32 scale)
{
	s128 factor;
	s64 bits = *(s32 *)&scale;
	__asm__("qmtc2 %2, %1\n\tvmulx.xyz %0, %0, %1x" : "+j"(v), "=&j"(factor) : "r"(bits));
	return v;
}

static inline s128 vu0_sqrt_r(s128 sum, s128 *saved)
{
	register s32 q __asm__("$0"); /* Track the implicit Q dependency through the zero register. */
	s128 root;
	saved[0] = sum; VU0_OP("vsqrt Q, %1x" : "=r"(q) : "j"(sum)); VU0_OP("vwaitq" : : "r"(q)); VU0_OP("vaddq.x %0, vf0, Q" : "=j"(root) : "r"(q)); saved[1] = root;
	return root;
}

static inline s128 vu0_reduce_xyz(s128 product, s128 weight)
{
	VU0_OP("vadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(product) : "j"(weight));
	return product;
}

static inline s128 vu0_sum_slot_xyz(s128 v, s128 weight, s128 *slot)
{
	s128 sum;
	VU0_OP("vadday.x ACC, %1, %1y" : "=m"(*slot) : "j"(v));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "m"(*slot));
	return sum;
}

static inline f32 vu0_lane_x(s128 v)
{
	f32 r;
	__asm__("lwc1 %0, %1" : "=f"(r) : "m*r"(v));
	return r;
}

static inline f32 vu0_lane_y(s128 v)
{
	f32 r;
	s32 a;
	__asm__("lwc1 %0, 4+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
	return r;
}

static inline s128 vu0_axis_w(void)
{
	s128 v;
	__asm__("qmfc2 %0, vf0" : "=r"(v));
	return v;
}

static inline s128 vu0_low_pair(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pextlw %0, %z2, %1" : "=r"(r) : "r"(lo), "rJ"(hi));
	return r;
}

static inline s128 vu0_high_pair(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pextuw %0, %z2, %1" : "=r"(r) : "r"(lo), "rJ"(hi));
	return r;
}

static inline s128 vu0_lower_pair(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pcpyld %0, %2, %1" : "=r"(r) : "r"(lo), "r"(hi));
	return r;
}

static inline s128 vu0_upper_pair(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pcpyud %0, %2, %1" : "=r"(r) : "r"(hi), "r"(lo));
	return r;
}

static inline void vu0_transpose(s128 *out, const s128 *in)
{
	s128 a = in[0], b = in[1], c = in[2], d = in[3];
	s128 ab, cd, ab2, cd2;

	cd = vu0_low_pair(d, c);
	ab = vu0_low_pair(b, a);
	cd2 = vu0_high_pair(d, c);
	ab2 = vu0_high_pair(b, a);
	out[0] = vu0_lower_pair(cd, ab);
	out[1] = vu0_upper_pair(cd, ab);
	out[2] = vu0_lower_pair(cd2, ab2);
	out[3] = vu0_upper_pair(cd2, ab2);
}

static inline s128 vu0_cross_xyz(s128 old, s128 a, s128 b)
{
	s128 r;
	s32 acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(old));
	return r;
}

#define vu0_quat_rows(rows, q, state, acc) \
	{ \
		s32 in_; \
		VU0_OP("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15"); \
		VU0_OP("vcallms 0xd28\n\tvnop" \
				: "=h"(state), "=l"(acc) : "0"(in_) : "vf27", "vf28", "vf29"); \
		__asm__("sqc2 $vf27, %0" : "=m"((rows)[0]) : "h"(state)); \
		__asm__("sqc2 $vf28, %0" : "=m"((rows)[1]) : "h"(state), "m"((rows)[0])); \
		__asm__("sqc2 $vf29, %0" : "=m"((rows)[2]) : "h"(state), "m"((rows)[1])); \
	}

#define vu0_quat_turn_row(v, state, acc) \
	__extension__({ \
		s128 r_, v_ = (v); \
		VU0_OP("vmulax.xyzw ACC, $vf27, %1x" : "=l"(acc) : "j"(v_), "h"(state)); \
		VU0_OP("vmadday.xyzw ACC, $vf28, %2y" : "=l"(acc) : "0"(acc), "j"(v_), "h"(state)); \
		VU0_OP("vmaddz.xyzw %0, $vf29, %2z" : "=&j"(r_) : "l"(acc), "j"(v_), "h"(state)); \
		r_; \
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

static inline s128 vu0_w_const(u16 high)
{
	u64 zw;
	u32 bits;
	__asm__("lui %0, %2\n\tdsll32 %1, %0, 0"
			: "=r"(bits), "=r"(zw) : "i"((u32)high));
	return vu0_upper(zw);
}

#define vu0_lit_x(value) \
	__extension__({ \
		s128 x_; \
		__asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value))); \
		x_; \
	})

#define vu0_xy_const(x_word, y_word) \
	__extension__({ \
		s128 pair_; \
		s32 x_, y_; \
		__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %1, %0" \
				: "=r"(x_), "=r"(y_), "=r"(pair_) \
				: "i"(x_word), "i"(y_word)); \
		pair_; \
	})

#define vu0_z_const(z_word) \
	__extension__({ \
		s128 pair_; \
		s32 z_; \
		__asm__("li %1, %2\n\tpextlw %0, $0, %1" \
				: "=r"(pair_), "=r"(z_) : "i"(z_word)); \
		pair_; \
	})

#endif
