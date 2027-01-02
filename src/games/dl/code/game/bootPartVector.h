// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * include/vu0.h and include/vu0_fixed.h
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#ifndef BOOT_PART_VECTOR_H
#define BOOT_PART_VECTOR_H
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"
#include "fastfunc.h"
register s128 vu0_vf0 __asm__("vf0");
static inline s128 pcpyld_asm(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pcpyld %0, %z1, %z2" : "=r"(r) : "rJ"(hi), "rJ"(lo));
	return r;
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

#define vu0_pair_mixed(lo, hi) \
	__extension__({ \
		s128 pair_; \
		s32 a_, b_; \
		__asm__("pextlw %2, %3, %4" \
				: "=r"(a_), "=r"(b_), "=r"(pair_) : "r#iFm"(hi), "r#iFm"(lo)); \
		pair_; \
	})

static inline s128 vu0_from_quad(s128 raw)
{
	s128 v;
	__asm__("qmtc2 %1, %0" : "=j"(v) : "r"(raw));
	return v;
}

static inline s128 vu0_set_xy(s128 v, s128 xy)
{
	VU0_OP("vmove.xy %0, %1" : "+j"(v) : "j"(xy));
	return v;
}

#define vu0_load_pair(lo, hi) \
	__extension__({ \
		s128 pair_; \
		s32 hi_, lo_; \
		__asm__("lw %1, %4\n\tlw %2, %3\n\tpextlw %0, %1, %2" \
				: "=r"(pair_), "=&r"(hi_), "=&r"(lo_) : "m"(lo), "m#X"(hi)); \
		pair_; \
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

static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline s128 vu0_mul_xyz(s128 v, s128 other)
{
	VU0_OP("vmul.xyz %0, %0, %1" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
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

static inline s128 vu0_root2_x(void)
{
	s128 x;
	s32 word;
	__asm__("lui %0, 0x3fb5" : "=r"(word));
	__asm__("ori %0, %0, 0x4f3" : "+r"(word));
	__asm__("qmtc2 %1, %0" : "=j"(x) : "r"(word));
	return x;
}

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

static inline s128 vu0_axis_quat(s128 axis, f32 half)
{
	s32 vf15;
	s128 quat, lanes;

	lanes = vu0_c60_apart(half, vf15);
	VU0_OP("vmulx.xyz %0, %1, %2x" : "=j"(quat) : "j"(axis), "j"(lanes));
	return vu0_sub_y_w(quat, vu0_clear(), lanes);
}

static inline s32 vu0_word(f32 value)
{
	s32 bits;
	__asm__("mfc1 %0, %1" : "=r"(bits) : "f"(value));
	return bits;
}

static inline s128 vu0_square(s128 v)
{
	s128 product;
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(product) : "j"(v));
	return product;
}

static inline s128 vu0_resize_at_acc(const s128 *v, f32 length, s32 *acc)
{
	s128 weight = vu0_ones();
	s128 out, r, sum, scale;
	s128 saved[2];
	s32 bits, q, word;

	r = *v;
	word = vu0_word(length);
	__asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
	out = r;
	sum = vu0_sum_acc(vu0_square(out), weight, *acc);
	VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		VU0_OP("vwaitq" : : "h"(q));
		VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r) : "hi");
	} else {
		VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(out));
	}
	return out;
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

#define vu0_resize_into(r, v, length) \
	{ \
		s128 v_ = (v), weight_ = vu0_ones(), sum_; \
		s128 saved_[2]; \
		s32 bits_, state_; \
		vu0_resize_start(v_, length, weight_, r, sum_, state_); \
		saved_[0] = sum_; \
		__asm__("qmfc2.ni %0, %1" : "=r"(bits_) : "j"(sum_)); \
		if (bits_) { \
			VU0_OP("vwaitq" : : "h"(state_)); \
			VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v_)); \
		} else { \
			VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(r)); \
		} \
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

static inline s128 vu0_w_const(u16 high)
{
	u64 zw;
	u32 bits;
	__asm__("lui %0, %2\n\tdsll32 %1, %0, 0"
			: "=r"(bits), "=r"(zw) : "i"((u32)high));
	return vu0_upper(zw);
}

static inline s128 vu0_w_float(f32 w)
{
	u64 zw;
	s32 a;
	__asm__("dsll32 %1, %2, 0" : "=&r"(a), "=r"(zw) : "r"(w));
	return vu0_upper(zw);
}

#define vu0_scale_lit4(v, value) \
	__extension__({ \
		s128 v_ = (v), x_, r_; \
		__asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value))); \
		VU0_OP("vmulx.xyzw %0, %1, %2x" : "=j"(r_) : "j"(v_), "j"(x_)); \
		r_; \
	})

#define vu0_load_x(value) \
	__extension__({ \
		s128 x_; \
		__asm__("lw %0, %1" : "=r"(x_) : "m"(value)); \
		x_; \
	})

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

static inline s128 vu0_sum(s128 a, s128 b)
{
	s128 r;

	VU0_OP("vadd.xyzw %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
	return r;
}

#define vu0_lit_x(value) \
	__extension__({ \
		s128 x_; \
		__asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value))); \
		x_; \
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

static inline s128 vu0_add(s128 a, s128 b)
{
	VU0_OP("vadd.xyzw %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline s128 vu0_sub(s128 a, s128 b)
{
	VU0_OP("vsub.xyzw %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline void vu0_store_unit(s128 *p)
{
	*p = vu0_vf0;
}

static inline s128 vu0_turn_self_xyz(s128 v, const s128 *m)
{
	s32 acc;
	VU0_OP("vmulax.xyz ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	VU0_OP("vmadday.xyz ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	VU0_OP("vmaddz.xyz %0, %2, %0z" : "+j"(v) : "l"(acc), "j"(m[2]));
	return v;
}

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

static inline s128 vu0_z_and_zero(f32 z)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,!F"(0.0f), "r,r"(z));
	return pair;
}

static inline s128 vu0_unit_r(void)
{
	register s128 unit __asm__("vf0");
	return unit;
}

static inline s128 vu0_rotate_lanes(s128 v)
{
	s128 rotated;
	VU0_OP("vmr32.xyzw %0, %1" : "=j"(rotated) : "j"(v));
	return rotated;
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

#define vu0_w_bits(word) \
	__extension__({ \
		u64 zw_; \
		s32 bits_; \
		__asm__("li %0, %2\n\tdsll32 %1, %0, 0" \
				: "=r"(bits_), "=r"(zw_) : "i"(word)); \
		vu0_upper(zw_); \
	})

#endif
