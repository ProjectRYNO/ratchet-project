// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * include/vu0.h and include/vu0_fixed.h
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#ifndef WEAPONS_VECTOR_H
#define WEAPONS_VECTOR_H
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"
#include "fastfunc.h"
register s128 vu0_vf0 __asm__("vf0");

static inline void vu0_store_unit(s128 *p)
{
	*p = vu0_vf0;
}

#define vu0_call_c60_vf(angle, vf15) \
	__extension__({ \
		s128 lanes_; \
		__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle)); \
		__asm__("qmtc2.ni %1, $vf15" : "=j"(vf15) : "r"(lanes_) : "vf15"); \
		VU0_OP("vcallms 0xc60\n\tqmfc2.i %0, $vf15" \
				: "=r"(lanes_) : "j"(vf15) : "vf15", "lo"); \
		lanes_; \
	})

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

#define vu0_turn4_row(v, x, y, z, w, acc) \
	__extension__({ \
		s128 r_; \
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v)); \
		VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); \
		VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v)); \
		VU0_OP("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(v)); \
		r_; \
	})

#define vu0_pair_const_q(lo_word, hi_word) \
	__extension__({ \
		s128 pair_; \
		s32 hi_, lo_; \
		__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1" \
				: "=r"(hi_), "=r"(lo_), "=r"(pair_) \
				: "i"(hi_word), "i"(lo_word)); \
		pair_; \
	})

static inline s128 vu0_scale_xyz(s128 v, s128 scale)
{
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
}

static inline f32 vu0_read_x(s128 v)
{
	f32 x;
	s128 bits;
	__asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
}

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

static inline s128 vu0_sum_own_ones(s128 products)
{
	s128 sum;
	s32 acc;

	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(sum));
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(products));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(sum), "j"(products), "l"(acc));
	return sum;
}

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

static inline s128 vu0_pack(u64 xy, u64 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
	return v;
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

static inline void vu0_normalize_sum_in(s128 *unit, s128 *saved, s128 sum)
{
	s32 bits, q;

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

static inline s128 vu0_set_z(s128 v, s128 z)
{
	VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(z));
	return v;
}

static inline s128 vu0_set_x(s128 v, s128 x)
{
	VU0_OP("vaddx.x %0, vf0, %1x" : "+j"(v) : "j"(x));
	return v;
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

static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

#define vu0_cross_acc(old, a, b, acc) \
	__extension__({ \
		s128 r_ = (old), a_ = (a), b_ = (b); \
		VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a_), "j"(b_)); \
		VU0_OP("vopmsub.xyz %0, %2, %3" \
				: "+j"(r_) : "l"(acc), "j"(b_), "j"(a_)); \
		r_; \
	})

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

static inline s128 vu0_w_float(f32 w)
{
	u64 zw;
	s32 a;
	__asm__("dsll32 %1, %2, 0" : "=&r"(a), "=r"(zw) : "r"(w));
	return vu0_upper(zw);
}

#define vu0_quat_rows_held(rows, q, acc) \
	{ \
		register s128 x_ __asm__("vf27"); \
		register s128 y_ __asm__("vf28"); \
		register s128 z_ __asm__("vf29"); \
		s32 in_; \
		VU0_OP("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15"); \
		VU0_OP("vcallms 0xd28\n\tvnop" \
				: "=l"(acc), "=j"(x_), "=j"(y_), "=j"(z_) : "h"(in_)); \
		(rows)[0] = x_; \
		(rows)[1] = y_; \
		(rows)[2] = z_; \
	}

#define vu0_turn_row(v, x, y, z, acc) \
	({ \
		s128 r_; \
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v)); \
		VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); \
		VU0_OP("vmaddz.xyzw %0, %2, %3z" : "=j"(r_) : "l"(acc), "j"(z), "j"(v)); \
		r_; \
	})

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

static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline f32 vu0_lane_z(s128 v)
{
	f32 r;
	s128 a;
	__asm__("lwc1 %0, 8+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
	return r;
}

static inline s128 vu0_zero_r(void)
{
	register s128 zero __asm__("$0");
	return zero;
}

static inline s128 vu0_from_quad(s128 raw)
{
	s128 v;
	__asm__("qmtc2 %1, %0" : "=j"(v) : "r"(raw));
	return v;
}

static inline s128 vu0_clear(void)
{
	s128 result;
	VU0_OP("vsub.xyzw %0, vf0, vf0" : "=j"(result));
	return result;
}

static inline s128 vu0_quat_between(s128 from, s128 to, f32 rate)
{
	s128 saved[1];
	s128 product, ones, sum, word, lanes, axis;
	s32 vf15, acc;
	f32 angle;

	product = vu0_mul(from, to);
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(to), "j"(from));
	ones = vu0_ones();
	VU0_OP("vadday.x ACC, %1, %1y" : "+l"(acc) : "j"(product));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(ones), "j"(product), "l"(acc));
	saved[0] = sum;
	angle = -vu0_read_x(sum) * 0.5f * rate;
	__asm__("mfc1 %0, %1" : "=r"(word) : "f"(angle * 0.5f));
	__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(word) : "vf15");
	VU0_OP("vcallms 0xc60\n\tqmfc2.i %0, $vf15" : "=r"(word), "+l"(acc) : "h"(vf15) : "vf15");
	VU0_OP("vopmsub.xyz %0, %0, %2" : "+j"(from), "+l"(acc) : "j"(to));
	lanes = vu0_from_quad(word);
	VU0_OP("vmulx.xyz %0, %1, %2x" : "=j"(axis) : "j"(from), "j"(lanes));
	VU0_OP("vsuby.w %0, %1, %2y" : "+j"(axis) : "j"(vu0_clear()), "j"(lanes));
	return axis;
}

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

static inline s128 vu0_scale(s128 a, s128 b)
{
	s128 result;
	VU0_OP("vmulx.xyzw %0, %1, %2x" : "=j"(result) : "j"(a), "j"(b));
	return result;
}

static inline s128 vu0_root2_x(void)
{
	s128 x;
	s32 word;
	__asm__("lui %0, 0x3fb5" : "=r"(word));
	__asm__("ori %0, %0, 0x4f3" : "+r"(word));
	__asm__("qmtc2 %1, %0" : "=j"(x) : "r"(word));
	return x;
}

static inline s128 vu0_spin(s128 v, s128 q)
{
	s128 t;
	s32 acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q), "j"(v));
	VU0_OP("vmaddaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v), "j"(q));
	VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(t), "+l"(acc) : "j"(v), "j"(q));
	VU0_OP("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q), "j"(t));
	VU0_OP("vmaddaw.xyz ACC, %1, vf0w" : "+l"(acc) : "j"(v));
	VU0_OP("vopmsub.xyz %0, %1, %2" : "+j"(v) : "j"(t), "j"(q), "l"(acc));
	return v;
}

static inline void vu0_cross_onto(s128 *v, s128 a)
{
	s32 acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(*v));
	VU0_OP("vopmsub.xyz %0, %0, %3" : "=j"(*v) : "l"(acc), "0"(*v), "j"(a));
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

/* The first c60 call has no live ACC chain and only consumes VF15. */
#define vu0_c60_apart_in_fp(angle, vf15) \
	__extension__({ \
		s128 angle_, lanes_; \
		__asm__("mfc1 %0, %1" : "=r"(angle_) : "f"(angle)); \
		__asm__("qmtc2.ni %1, $vf15" : "=f"(vf15) : "r"(angle_) : "vf15"); \
		VU0_OP("vcallms 0xc60\n\tqmfc2.i %0, $vf15" \
				: "=r"(lanes_) : "f"(vf15) : "vf15"); \
		lanes_; \
	})

#define vu0_c60_apart_fp(angle, vf15) \
	__extension__({ \
		s128 angle_, lanes_; \
		__asm__("mfc1 %0, %1" : "=r"(angle_) : "f"(angle)); \
		__asm__("qmtc2.ni %1, $vf15" : "=f"(vf15) : "r"(angle_) : "vf15"); \
		VU0_OP("vcallms 0xc60\n\tqmfc2.i %0, $vf15" \
				: "=r"(lanes_), "=f"(vf15) : "f"(vf15) : "vf15", "lo"); \
		lanes_; \
	})

static inline s128 vu0_sub_y_w(s128 v, s128 a, s128 b)
{
	VU0_OP("vsuby.w %0, %1, %2y" : "+j"(v) : "j"(a), "j"(b));
	return v;
}

static inline s128 vu0_axis_xyz(s128 v, s128 x)
{
	s128 r;
	VU0_OP("vmulx.xyz %0, %1, %2x" : "=j"(r) : "j"(v), "j"(x));
	return r;
}

static inline s128 vu0_add_z(s128 v, s128 delta)
{
	VU0_OP("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(delta));
	return v;
}

static inline s128 vu0_rotated_axis(void)
{
	s128 v;
	VU0_OP("vmr32.xyzw %0, vf0" : "=j"(v));
	return v;
}

static inline s128 vu0_rotate_lanes(s128 v)
{
	s128 rotated;
	VU0_OP("vmr32.xyzw %0, %1" : "=j"(rotated) : "j"(v));
	return rotated;
}

static inline s128 vu0_set_xyz(s128 v, s128 xyz)
{
	VU0_OP("vmove.xyz %0, %1" : "+j"(v) : "j"(xyz));
	return v;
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

static inline s128 vu0_axis_quat(s128 axis, f32 half)
{
	s32 vf15;
	s128 quat, lanes;

	lanes = vu0_c60_apart(half, vf15);
	VU0_OP("vmulx.xyz %0, %1, %2x" : "=j"(quat) : "j"(axis), "j"(lanes));
	return vu0_sub_y_w(quat, vu0_clear(), lanes);
}

static inline s32 vu0_root2_word(void)
{
	s32 word;

	__asm__("lui %0, 0x3fb5" : "=r"(word));
	__asm__("ori %0, %0, 0x4f3" : "+r"(word));
	return word;
}

#define vu0_root2_to(out) __asm__("qmtc2 %1, %0" : "=j"(out) : "r"(vu0_root2_word()))

static inline s128 vu0_cross_xyz(s128 old, s128 a, s128 b)
{
	s128 r;
	s32 acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(old));
	return r;
}

#define vu0_load_x(value) \
	__extension__({ \
		s128 x_; \
		__asm__("lw %0, %1" : "=r"(x_) : "m"(value)); \
		x_; \
	})

static inline s128 vu0_neg_xyz(s128 v)
{
	VU0_OP("vsub.xyz %0, vf0, %0" : "+j"(v));
	return v;
}

#define vu0_c60_fp_acc(angle, vf15, acc) \
	__extension__({ \
		s128 angle_, lanes_; \
		__asm__("mfc1 %0, %1" : "=r"(angle_) : "f"(angle)); \
		__asm__("qmtc2.ni %1, $vf15" : "=f"(vf15) : "r"(angle_) : "vf15"); \
		VU0_OP("vcallms 0xc60\n\tqmfc2.i %0, $vf15" \
				: "=r"(lanes_), "=f"(vf15), "=l"(acc) : "f"(vf15) : "vf15"); \
		lanes_; \
	})

#define vu0_spin_back_on_acc(v, q, acc) \
	__extension__({ \
		s128 v_ = (v), q_ = (q), t_; \
		VU0_OP("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q_), "j"(v_)); \
		VU0_OP("vmsubaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v_), "j"(q_)); \
		VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(t_), "+l"(acc) : "j"(v_), "j"(q_)); \
		VU0_OP("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q_), "j"(t_)); \
		VU0_OP("vmaddaw.xyz ACC, %1, vf0w" : "+l"(acc) : "j"(v_)); \
		VU0_OP("vopmsub.xyz %0, %1, %2" : "+j"(v_) : "j"(t_), "j"(q_), "l"(acc)); \
		v_; \
	})

#endif
