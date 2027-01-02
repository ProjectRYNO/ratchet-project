// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * include/vu0.h and include/vu0_fixed.h
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#ifndef EFFECT_VU_H
#define EFFECT_VU_H
#include "common.h"
#include "types.h"
#include "game_section.h"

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

static inline s128 vu0_scale(s128 a, s128 b)
{
	s128 result;
	__asm__("vmulx.xyzw %0, %1, %2x" : "=j"(result) : "j"(a), "j"(b));
	return result;
}

static inline s128 vu0_clear_xyz(s128 v)
{
	__asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(v));
	return v;
}

static inline s128 vu0_mul(s128 a, s128 b)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}

static inline s128 vu0_square(s128 v)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %1" : "=j"(product) : "j"(v));
	return product;
}

static inline s128 vu0_sum_xyz(s128 v, s128 weight)
{
	__asm__("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "+j"(weight) : "j"(v));
	return weight;
}

static inline s128 vu0_dot_xyz(s128 a, s128 b)
{
	s128 product = vu0_mul(a, b);
	return vu0_sum_xyz(product, vu0_ones());
}

static inline s128 vu0_sum_xy(s128 v)
{
	s128 sum;
	__asm__("vaddy.x %0, %1, %1y" : "=j"(sum) : "j"(v));
	return sum;
}

static inline s128 vu0_cross_xyz(s128 old, s128 a, s128 b)
{
	s128 r;
	s32 acc;
	__asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	__asm__("vopmsub.xyz %0, %2, %3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(old));
	return r;
}

static inline void vu0_start_unit(s128 squared, s128 *saved)
{
	*saved = squared;
	__asm__("vrsqrt Q, $vf0w, %0x" : : "j"(squared));
}

static inline s32 vu0_begin_normalize(s128 squared, s128 *saved)
{
	s32 bits;
	__asm__("qmfc2 %0, %1" : "=r"(bits) : "j"(squared));
	vu0_start_unit(squared, saved);
	return bits;
}

static inline s128 vu0_apply_unit_xyz(const s128 *v)
{
	s128 r;
	__asm__("vwaitq\n\tlqc2 %0, 0(%1)\n\tvmulq.xyz %0, %0, Q" : "=j"(r) : "r"(v), "m"(*v));
	return r;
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

static inline s128 vu0_neg_xyz(s128 v)
{
	__asm__("vsub.xyz %0, $vf0, %0" : "+j"(v));
	return v;
}

static inline s128 vu0_scale_xyz(s128 v, s128 scale)
{
	__asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
}

static inline s128 vu0_add_z(s128 v, s128 delta)
{
	__asm__("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(delta));
	return v;
}

static inline s128 vu0_sub_z(s128 v, s128 delta)
{
	__asm__("vsubx.z %0, %0, %1x" : "+j"(v) : "j"(delta));
	return v;
}

static inline s128 vu0_set_w(s128 v, s128 other)
{
	__asm__("vmove.w %0, %1" : "+j"(v) : "j"(other));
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

static inline s128 vu0_pack(u64 xy, u64 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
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

#define vu0_const_x(word) \
	__extension__({ \
		s128 x_; \
		__asm__("li %0, %1" : "=r"(x_) : "i"(word)); \
		x_; \
	})

static inline s128 vu0_turn(s128 v, const s128 *m)
{
	s128 r;
	s32 acc;
	__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	__asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r) : "l"(acc), "j"(v));
	return r;
}

#define vu0_sum_acc(v, weight, acc) \
	__extension__({ \
		s128 sum_, v_ = (v), weight_ = (weight); \
		__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_)); \
		__asm__("vmaddz.x %0, %1, %2z" \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc)); \
		sum_; \
	})

static inline u64 vu0_pair_floats(f32 lo, f32 hi)
{
	u64 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
	return pair;
}

static inline s128 vu0_w_float(f32 w)
{
	u64 zw;
	s32 a;
	__asm__("dsll32 %1, %2, 0" : "=&r"(a), "=r"(zw) : "r"(w));
	return vu0_upper(zw);
}

static inline s128 vu0_root2_x(void)
{
	s128 x;
	s32 word;
	__asm__("lui %0, 0x3FB5" : "=r"(word));
	__asm__("ori %0, %0, 0x4F3" : "+r"(word));
	__asm__("qmtc2 %1, %0" : "=j"(x) : "r"(word));
	return x;
}

#define vu0_call_c60(angle, vf15) \
	__extension__({ \
		s128 lanes_; \
		__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle)); \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15"); \
		__asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" \
				: "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo"); \
		lanes_; \
	})

static inline void vu0_lanes_xy(s128 lanes, f32 *pair)
{
	s128 y;
	pair[0] = vec_x(lanes);
	__asm__("prot3w %0, %1" : "=r"(y) : "r"(lanes));
	pair[1] = vec_x(y);
}

#define vu0_sin_cos(angle, pair, vf15) vu0_lanes_xy(vu0_call_c60(angle, vf15), pair)

static inline s128 vu0_sum_lo_xyz(s128 v, s128 weight)
{
	s128 sum;
	s32 acc;

	__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
	__asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc));
	return sum;
}

#define vu0_load_pair(lo, hi) \
	__extension__({ \
		s128 pair_; \
		s32 hi_, lo_; \
		__asm__("lw %1, %4\n\tlw %2, %3\n\tpextlw %0, %1, %2" \
				: "=r"(pair_), "=&r"(hi_), "=&r"(lo_) : "m"(lo), "m#X"(hi)); \
		pair_; \
	})

static inline s128 vu0_z_and_zero(f32 z)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,!F"(0.0f), "r,r"(z));
	return pair;
}

static inline s128 vu0_quad_floats(f32 lo, f32 hi)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
	return pair;
}

#define vu0_join(xy, zw) \
	__extension__({ \
		s128 v_; \
		__asm__("pcpyld %0, %1, %2" : "=r"(v_) : "r"(zw), "r"(xy)); \
		v_; \
	})

#define vu0_lit_x(value) \
	__extension__({ \
		s128 x_; \
		__asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value))); \
		x_; \
	})

#define vu0_pair_mixed(lo, hi) \
	__extension__({ \
		s128 pair_; \
		s32 a_, b_; \
		__asm__("pextlw %2, %3, %4" \
				: "=r"(a_), "=r"(b_), "=r"(pair_) : "r#iFm"(hi), "r#iFm"(lo)); \
		pair_; \
	})

static inline void vu0_normalize(s128 *unit)
{
	s128 saved[2], sum;
	s32 bits, acc, q;
	sum = vu0_sum_acc(vu0_mul(*unit, *unit), vu0_ones(), acc);
	saved[0] = sum;
	__asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		s128 r;
		__asm__("vwaitq" : : );
		r = *unit;
		__asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
		*unit = r;
	} else {
		s128 zero;
		__asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
		*unit = saved[1] = zero;
	}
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

static inline s128 vu0_set_xy(s128 v, s128 xy)
{
	__asm__("vmove.xy %0, %1" : "+j"(v) : "j"(xy));
	return v;
}

static inline s128 vu0_sqrt(s128 sum, s128 *saved)
{
	s128 root;
	s32 q;
	saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
}

#define vu0_cross_acc(old, a, b, acc) \
	__extension__({ \
		s128 r_ = (old), a_ = (a), b_ = (b); \
		__asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a_), "j"(b_)); \
		__asm__("vopmsub.xyz %0, %2, %3" \
				: "+j"(r_) : "l"(acc), "j"(b_), "j"(a_)); \
		r_; \
	})

#define vu0_spin_acc(v, q, acc) \
	__extension__({ \
		s128 v_ = (v), q_ = (q), t_; \
		__asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q_), "j"(v_)); \
		__asm__("vmaddaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v_), "j"(q_)); \
		__asm__("vopmsub.xyz %0, %1, %2" : "=j"(t_) : "j"(v_), "j"(q_), "l"(acc));\
		__asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q_), "j"(t_)); \
		__asm__("vmaddaw.xyz ACC, %1, $vf0w" : "+l"(acc) : "j"(v_)); \
		__asm__("vopmsub.xyz %0, %1, %2" : "+j"(v_) : "j"(t_), "j"(q_), "l"(acc));\
		v_; \
	})

#define vu0_turn4_row(v, x, y, z, w, acc) \
	__extension__({ \
		s128 r_; \
		__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v)); \
		__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); \
		__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v)); \
		__asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(v)); \
		r_; \
	})

#define vu0_float_here(value) \
	__extension__({ \
		s128 x_; \
		__asm__("move %0, %1" : "=r"(x_) : "r"((f32)(value))); \
		x_; \
	})

#define vu0_scale_here(v, scale) \
	__extension__({ \
		s128 v_ = (v); \
		__asm__("vmulx.xyz %0, %0, %1x" : "+j"(v_) : "j"(scale)); \
		v_; \
	})

static inline s128 vu0_resize_own(s128 v, f32 length)
{
	s128 out, r, product, weight, sum, scale;
	s128 saved[2];
	s32 bits, word, acc, q;

	weight = vu0_ones();
	product = vu0_mul(v, v);
	__asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
	__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
	__asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
	__asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = v; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		__asm__("vwaitq" : : );
		__asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
	} else {
		__asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
	}
	return out;
}

#define vu0_w_bits_q(word) \
	__extension__({ \
		s128 zw_, v_; \
		s32 bits_; \
		__asm__("li %0, %2\n\tdsll32 %1, %0, 0" \
				: "=r"(bits_), "=r"(zw_) : "i"(word)); \
		__asm__("pcpyld %0, %1, $0" : "=r"(v_) : "r"(zw_)); \
		v_; \
	})

#define vu0_turn4_row_self(v, x, y, z, w, acc) \
	__extension__({ \
		s128 r_ = (v); \
		__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(r_)); \
		__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(r_)); \
		__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(r_)); \
		__asm__("vmaddw.xyzw %0, %2, %0w" : "+j"(r_) : "l"(acc), "j"(w)); \
		r_; \
	})

static inline void qzero_r(void *p)
{
	register s128 zero __asm__("$0");
	*(s128 *)p = zero;
}

static inline s128 vu0_unit_r(void)
{
	register s128 unit __asm__("vf0");
	return unit;
}

static inline void vu0_transpose_unit(s128 *dst, const s128 *src)
{
	s128 a, b, c, d;
	s128 ab, ab2, cd, cd2;
	dst[0] = src[0];
	dst[1] = src[1];
	dst[2] = src[2];
	dst[3] = vu0_unit_r();
	a = dst[0];
	b = dst[1];
	c = dst[2];
	d = dst[3];
	ab = vu0_low_pair(b, a);
	ab2 = vu0_high_pair(b, a);
	cd = vu0_low_pair(d, c);
	cd2 = vu0_high_pair(d, c);
	__asm__("pcpyld %0, %2, %1" : "=r"(a) : "r"(ab), "r"(cd));
	__asm__("pcpyud %0, %2, %1" : "=r"(b) : "r"(cd), "r"(ab));
	__asm__("pcpyld %0, %2, %1" : "=r"(c) : "r"(ab2), "r"(cd2));
	__asm__("pcpyud %0, %2, %1" : "=r"(d) : "r"(cd2), "r"(ab2));
	dst[0] = a;
	dst[1] = b;
	dst[2] = c;
	dst[3] = d;
}

#endif
