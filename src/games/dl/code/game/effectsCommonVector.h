// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * include/vu0.h and include/vu0_fixed.h
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#ifndef EFFECTS_COMMON_VECTOR_H
#define EFFECTS_COMMON_VECTOR_H
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"
#include "fastfunc.h"
register s128 vu0_vf0 __asm__("vf0");

#define vu0_turn_acc(v, m, acc) \
	__extension__({ \
		s128 v_ = (v), r_; \
		const s128 *m_ = (m); \
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m_[0]), "j"(v_)); \
		VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m_[1]), "j"(v_)); \
		VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m_[2]), "j"(v_)); \
		VU0_OP("vmaddw.xyzw %0, vf0, %2w" : "=&j"(r_) : "l"(acc), "j"(v_)); \
		r_; \
	})

#define vu0_turn4_row(v, x, y, z, w, acc) \
	__extension__({ \
		s128 r_; \
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v)); \
		VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); \
		VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v)); \
		VU0_OP("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(v)); \
		r_; \
	})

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

static inline f32 vu0_read_x(s128 v)
{
	f32 x;
	s128 bits;
	__asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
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

#define vu0_call_c60(angle, vf15) \
	__extension__({ \
		s128 lanes_; \
		__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle)); \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15"); \
		VU0_OP("vcallms 0xc60\n\tqmfc2.i %0, $vf15" \
				: "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo"); \
		lanes_; \
	})

static inline f32 vec_x(s128 v)
{
	f32 r;
	__asm__("mtc1 %1, %0" : "=f"(r) : "r"(v));
	return r;
}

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

#define vu0_pair_mixed(lo, hi) \
	__extension__({ \
		s128 pair_; \
		s32 a_, b_; \
		__asm__("pextlw %2, %3, %4" \
				: "=r"(a_), "=r"(b_), "=r"(pair_) : "r#iFm"(hi), "r#iFm"(lo)); \
		pair_; \
	})

static inline void vu0_transpose3(s128 *out, const s128 *in)
{
	s128 a = in[0], b = in[1], c = in[2];
	s128 cd, cd2, ab, ab2;

	__asm__("pextlw %0, $0, %1" : "=r"(cd) : "r"(c));
	__asm__("pextuw %0, $0, %1" : "=r"(cd2) : "r"(c));
	__asm__("pextlw %0, %2, %1" : "=r"(ab) : "r"(a), "r"(b));
	__asm__("pextuw %0, %2, %1" : "=r"(ab2) : "r"(a), "r"(b));
	__asm__("pcpyld %0, %2, %1" : "=r"(a) : "r"(ab), "r"(cd));
	__asm__("pcpyud %0, %2, %1" : "=r"(b) : "r"(cd), "r"(ab));
	__asm__("pcpyld %0, %2, %1" : "=r"(c) : "r"(ab2), "r"(cd2));
	out[0] = a;
	out[1] = b;
	out[2] = c;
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

static inline s128 vu0_to_quad(s128 v)
{
	s128 raw;
	__asm__("qmfc2.ni %0, %1" : "=r"(raw) : "j"(v));
	return raw;
}

static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline s128 vu0_from_quad(s128 raw)
{
	s128 v;
	__asm__("qmtc2 %1, %0" : "=j"(v) : "r"(raw));
	return v;
}

static inline s128 vu0_turn_self(s128 v, const s128 *m)
{
	s32 acc;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	VU0_OP("vmaddw.xyzw %0, vf0, %0w" : "+j"(v) : "l"(acc));
	return v;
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

#define vu0_pair_const_q(lo_word, hi_word) \
	__extension__({ \
		s128 pair_; \
		s32 hi_, lo_; \
		__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1" \
				: "=r"(hi_), "=r"(lo_), "=r"(pair_) \
				: "i"(hi_word), "i"(lo_word)); \
		pair_; \
	})

static inline s128 vu0_set_xy(s128 v, s128 xy)
{
	VU0_OP("vmove.xy %0, %1" : "+j"(v) : "j"(xy));
	return v;
}

static inline s128 vu0_quad_floats(f32 lo, f32 hi)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
	return pair;
}

static inline s128 vu0_sqrt(s128 sum, s128 *saved)
{
	s128 root;
	s32 q;
	saved[0] = sum; VU0_OP("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); VU0_OP("vwaitq" : : "h"(q)); VU0_OP("vaddq.x %0, vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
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

static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

#define vu0_load_z(z) \
	__extension__({ \
		s128 pair_; \
		s32 z_; \
		__asm__("lw %0, %2\n\tpextlw %1, $0, %0" \
				: "=r"(z_), "=r"(pair_) : "m"(z)); \
		pair_; \
	})

static inline s128 vu0_quad_xy(f32 x, f32 y)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %4, %3" : "=r"(a), "=r"(b), "=r"(pair) : "r"(x), "r"(y));
	return pair;
}

#define vu0_load_x(value) \
	__extension__({ \
		s128 x_; \
		__asm__("lw %0, %1" : "=r"(x_) : "m"(value)); \
		x_; \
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

static inline s128 vu0_sum_lo_xyz(s128 v, s128 weight)
{
	s128 sum;
	s32 acc;

	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc));
	return sum;
}

static inline s128 vu0_load_x_spilled(f32 value)
{
	s128 x;

	__asm__("lw %0, %1" : "=r"(x) : "mr"(value));
	return x;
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

static inline s128 vu0_cross_xyz(s128 old, s128 a, s128 b)
{
	s128 r;
	s32 acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(old));
	return r;
}

static inline s128 vu0_cross_at_once(s128 a, s128 b)
{
	s128 r;

	VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(r) : "j"(a), "j"(b), "0"(b));
	return r;
}

static inline s128 vu0_set_z(s128 v, s128 z)
{
	VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(z));
	return v;
}

#define vu0_const_x(word) \
	__extension__({ \
		s128 x_; \
		__asm__("li %0, %1" : "=r"(x_) : "i"(word)); \
		x_; \
	})

static inline s128 vu0_sum_xy(s128 v)
{
	s128 sum;
	VU0_OP("vaddy.x %0, %1, %1y" : "=j"(sum) : "j"(v));
	return sum;
}

static inline s128 vu0_square(s128 v)
{
	s128 product;
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(product) : "j"(v));
	return product;
}

static inline s128 vu0_z_and_zero(f32 z)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,!F"(0.0f), "r,r"(z));
	return pair;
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

static inline s128 vu0_sum_slot_xyz(s128 v, s128 weight, s128 *slot)
{
	s128 sum;
	VU0_OP("vadday.x ACC, %1, %1y" : "=m"(*slot) : "j"(v));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "m"(*slot));
	return sum;
}

static inline s128 vu0_resize_at_slot(const s128 *v, f32 length)
{
	s128 out, r, sum, weight;
	s128 saved[2];
	s32 bits, q;

	weight = vu0_ones();
	vu0_resize_begin(v, length, vu0_sum_slot_xyz(vu0_square(out), weight, &saved[1]), r, out, sum, q);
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

static inline f32 vec_z(s128 v)
{
	f32 r;
	s128 t;
	__asm__("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
	return r;
}

static inline f32 vec_y(s128 v)
{
	f32 r;
	s128 t;
	__asm__("prot3w %1, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
	return r;
}

static inline void vu0_store_unit(s128 *p)
{
	*p = vu0_vf0;
}

#endif
