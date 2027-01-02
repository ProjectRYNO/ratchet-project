// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * include/vu0.h and include/vu0_fixed.h
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#ifndef CHUNK_VU_H
#define CHUNK_VU_H
#include "common.h"
#include "types.h"
#include "game_section.h"

static inline f32 vec_x(s128 v)
{
	f32 r;
	__asm__("mtc1 %1, %0" : "=f"(r) : "r"(v));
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

static inline s128 vu0_cross_xyz(s128 old, s128 a, s128 b)
{
	s128 r;
	s32 acc;
	__asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	__asm__("vopmsub.xyz %0, %2, %3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(old));
	return r;
}

static inline s128 vu0_rotated_axis(void)
{
	s128 v;
	__asm__("vmr32.xyzw %0, $vf0" : "=j"(v));
	return v;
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

static inline f32 fabs_asm(f32 x)
{
	f32 r;
	__asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
	return r;
}

static inline f32 sqrt_asm(f32 x)
{
	f32 r;
	__asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
	return r;
}

static inline s128 vu0_move_x(f32 value)
{
	s128 x;
	s32 bits;
	__asm__("mfc1 %0, %1" : "=r"(bits) : "f"(value));
	__asm__("qmtc2 %1, %0" : "=j"(x) : "r"(bits));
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

static inline s128 vu0_w_float(f32 w)
{
	u64 zw;
	s32 a;
	__asm__("dsll32 %1, %2, 0" : "=&r"(a), "=r"(zw) : "r"(w));
	return vu0_upper(zw);
}

#define vu0_call_c60(angle, vf15) \
	__extension__({ \
		s128 lanes_; \
		__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle)); \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15"); \
		__asm__("vcallms 0xc60\n\tqmfc2.i %0, $vf15" \
				: "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo"); \
		lanes_; \
	})

static inline s128 vu0_sum_lo_xyz(s128 v, s128 weight)
{
	s128 sum;
	s32 acc;

	__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
	__asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc));
	return sum;
}

static inline void vu0_store_x(f32 *dst, s128 v)
{
	s128 a;
	__asm__("sw %2, %0" : "=m"(*dst), "=r"(a) : "r"(v));
}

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

static inline f32 vu0_load_f(const f32 *p)
{
	f32 r;
	__asm__("lwc1 %0, %1" : "=f"(r) : "m"(*p));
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
		__asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum)); \
	}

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

static inline s128 vu0_resize_by(const s128 *v, f32 length, s128 weight)
{
	s128 out, r, sum;
	s128 saved[2];
	s32 bits, q;

	vu0_resize_begin(v, length, vu0_sum_lo_xyz(vu0_mul(out, out), weight), r, out, sum, q);
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		__asm__("vwaitq" : : "h"(q));
		__asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
	} else {
		__asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
	}
	return out;
}

static inline s128 vu0_resize_at(const s128 *v, f32 length)
{
	return vu0_resize_by(v, length, vu0_ones());
}

static inline s128 vu0_sqrt_into(s128 sum, s128 *saved, s128 squares)
{
	s128 root;
	s32 q;
	saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : ); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "0"(squares), "h"(q)); saved[1] = root;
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

static inline s128 vu0_to_quad(s128 v)
{
	s128 raw;
	__asm__("qmfc2.ni %0, %1" : "=r"(raw) : "j"(v));
	return raw;
}

#define vu0_turn_acc(v, m, acc) \
	__extension__({ \
		s128 v_ = (v), r_; \
		const s128 *m_ = (m); \
		__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m_[0]), "j"(v_)); \
		__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m_[1]), "j"(v_)); \
		__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m_[2]), "j"(v_)); \
		__asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r_) : "l"(acc), "j"(v_)); \
		r_; \
	})

static inline f32 vec_w_r(s128 v)
{
	s128 upper, bits;
	f32 w;

	__asm__("pcpyud %1, %3, %3\n\tprot3w %0, %1\n\tmove %2, %0" : "=&r"(bits), "=r"(upper), "=r"(w) : "r"(v));
	return w;
}

static inline s32 vu0_low_word(s128 v)
{
	s32 word;
	__asm__("qmfc2.ni %0, %1" : "=r"(word) : "j"(v));
	return word;
}

static inline s128 vu0_times_q(s128 v, s32 state)
{
	s128 r;
	__asm__("vwaitq" : : "h"(state));
	__asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
	return r;
}

#define vu0_cross_to(out, a, b) \
	{ \
		s128 a_ = (a); \
		s32 acc_; \
		out = b; \
		__asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc_) : "j"(a_), "j"(b)); \
		__asm__("vopmsub.xyz %0, %1, %2" : "+j"(out) : "j"(b), "j"(a_), "l"(acc_)); \
	}

#define vu0_square_self(v) __asm__("vmul.xyzw %0, %0, %0" : "+j"(v))

#define vu0_sum4_own(v, acc) \
	__extension__({ \
		s128 sum_, v_ = (v); \
		__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(sum_)); \
		__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_)); \
		__asm__("vmaddaz.x ACC, %1, %2z" : "+l"(acc) : "j"(sum_), "j"(v_)); \
		__asm__("vmaddw.x %0, %0, %1w" : "+j"(sum_) : "j"(v_), "l"(acc)); \
		sum_; \
	})

static inline void vu0_normalize_if(s128 *unit, s32 kept)
{
	s128 saved[2], sum;
	s32 bits, acc, q;

	sum = vu0_sum_acc(vu0_mul(*unit, *unit), vu0_ones(), acc);
	saved[0] = sum;
	__asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));

	if (!kept) {
		sum = 0;
	}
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

static inline s128 vu0_zero_r(void)
{
	register s128 zero __asm__("$0");
	return zero;
}

#define vu0_resize4_to(r, v, length, acc) \
	{ \
		s128 scale_, sum4_; \
		s128 saved_[2]; \
		s32 bits_, q_; \
		sum4_ = vu0_sum4_own(vu0_mul(v, v), acc); \
		scale_ = vu0_move_x(length); \
		__asm__("vrsqrt Q, %1x, %2x" : "=h"(q_) : "j"(scale_), "j"(sum4_)); \
		saved_[0] = sum4_; \
		__asm__("qmfc2.ni %0, %1" : "=r"(bits_) : "j"(sum4_)); \
		if (bits_) { \
			__asm__("vwaitq" : : "h"(q_)); \
			__asm__("vmulq.xyzw %0, %1, Q" : "=j"(r) : "j"(v)); \
		} else { \
			r = vu0_zero_r(); \
		} \
	}

#endif
