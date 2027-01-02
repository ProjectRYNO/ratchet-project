// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * include/vu0.h and include/vu0_fixed.h
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#ifndef PATH_VU_H
#define PATH_VU_H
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

static inline f32 vec_z(s128 v)
{
	f32 r;
	s128 t;
	__asm__("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
	return r;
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

static inline f32 vu0_read_x(s128 v)
{
	f32 x;
	s128 bits;
	__asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
}

static inline s128 vu0_from_quad(s128 raw)
{
	s128 v;
	__asm__("qmtc2 %1, %0" : "=j"(v) : "r"(raw));
	return v;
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

static inline s128 vu0_sum_xy(s128 v)
{
	s128 sum;
	__asm__("vaddy.x %0, %1, %1y" : "=j"(sum) : "j"(v));
	return sum;
}

static inline s128 vu0_axis_w(void)
{
	s128 v;
	__asm__("qmfc2 %0, $vf0" : "=r"(v));
	return v;
}

static inline s128 vu0_lerp_xyz(s128 a, s128 b, s128 t)
{
	s32 acc;
	__asm__("vaddax.xyz ACC, %1, $vf0x" : "=l"(acc) : "j"(a));
	__asm__("vmsubax.xyz ACC, %2, %3x" : "=l"(acc) : "0"(acc), "j"(a), "j"(t));
	__asm__("vmaddx.xyz %0, %2, %3x" : "+j"(a) : "l"(acc), "j"(b), "j"(t));
	return a;
}

static inline s128 vu0_set_x(s128 v, s128 x)
{
	__asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x));
	return v;
}

static inline s128 vu0_set_y(s128 v, s128 y)
{
	__asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(y));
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

static inline s128 vu0_set_z(s128 v, s128 z)
{
	__asm__("vaddx.z %0, $vf0, %1x" : "+j"(v) : "j"(z));
	return v;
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

#define vu0_zw_const(z_word) \
	__extension__ ({ \
		u64 pair_; \
		s32 z_; \
		__asm__("li %1, %2\n\tpextlw %0, $0, %1" \
				: "=r"(pair_), "=r"(z_) : "i"(z_word)); \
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

static inline s128 vu0_sum_slot_xyz(s128 v, s128 weight, s128 *slot)
{
	s128 sum;
	__asm__("vadday.x ACC, %1, %1y" : "=m"(*slot) : "j"(v));
	__asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "m"(*slot));
	return sum;
}

#define vu0_sum_acc(v, weight, acc) \
	__extension__({ \
		s128 sum_, v_ = (v), weight_ = (weight); \
		__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_)); \
		__asm__("vmaddz.x %0, %1, %2z" \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc)); \
		sum_; \
	})

static inline u64 vu0_xy_floats(f32 x, f32 y)
{
	u64 pair;
	s32 a, b;
	__asm__("pextlw %2, %4, %3" : "=r"(a), "=r"(b), "=r"(pair) : "r"(x), "r"(y));
	return pair;
}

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

static inline void vu0_lanes_xy(s128 lanes, f32 *pair)
{
	s128 y;
	pair[0] = vec_x(lanes);
	__asm__("prot3w %0, %1" : "=r"(y) : "r"(lanes));
	pair[1] = vec_x(y);
}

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

static inline f32 vu0_lane_x(s128 v)
{
	f32 r;
	__asm__("lwc1 %0, %1" : "=f"(r) : "m*r"(v));
	return r;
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

static inline s128 vu0_resize_xy(const s128 *v, f32 length)
{
	s128 out, r, sum;
	s128 saved[2];
	s32 bits, q;

	vu0_resize_begin(v, length, vu0_sum_xy(vu0_mul(out, out)), r, out, sum, q);
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		__asm__("vwaitq" : : "h"(q));
		__asm__("vmulq.xy %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
	} else {
		__asm__("vsub.xy %0, $vf0, $vf0" : "+j"(out));
	}
	return out;
}

static inline void vu0_unit_xy(s128 *v)
{
	s128 saved[2];
	s128 *unit = v;
	s128 sum = vu0_sum_xy(vu0_mul(*v, *v));
	s32 bits, q;

	saved[0] = sum;
	__asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		s128 r;
		__asm__("vwaitq" : : );
		r = *unit;
		__asm__("vmulq.xy %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
		*unit = r;
	} else {
		s128 zero;
		__asm__("vsub.xy %0, $vf0, $vf0" : "=j"(zero));
		saved[1] = zero;
		*v = zero;
	}
}

#define vu0_turn_row(v, x, y, z, acc) \
	({ \
		s128 r_; \
		__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v)); \
		__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); \
		__asm__("vmaddz.xyzw %0, %2, %3z" : "=j"(r_) : "l"(acc), "j"(z), "j"(v)); \
		r_; \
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

static inline s128 vu0_upper_pair(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pcpyud %0, %2, %1" : "=r"(r) : "r"(hi), "r"(lo));
	return r;
}

static inline s128 vu0_lower_pair(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pcpyld %0, %2, %1" : "=r"(r) : "r"(lo), "r"(hi));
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

static inline s128 vu0_to_quad(s128 v)
{
	s128 raw;
	__asm__("qmfc2.ni %0, %1" : "=r"(raw) : "j"(v));
	return raw;
}

#define vu0_quat_rows(rows, q, state, acc) \
	{ \
		s32 in_; \
		__asm__("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15"); \
		__asm__("vcallms 0xd28\n\tvnop" \
				: "=h"(state), "=l"(acc) : "0"(in_) : "vf27", "vf28", "vf29"); \
		__asm__("sqc2 $vf27, %0" : "=m"((rows)[0]) : "h"(state)); \
		__asm__("sqc2 $vf28, %0" : "=m"((rows)[1]) : "h"(state), "m"((rows)[0])); \
		__asm__("sqc2 $vf29, %0" : "=m"((rows)[2]) : "h"(state), "m"((rows)[1])); \
	}

#define vu0_quat_turn_row(v, state, acc) \
	__extension__({ \
		s128 r_, v_ = (v); \
		__asm__("vmulax.xyzw ACC, $vf27, %1x" : "=l"(acc) : "j"(v_), "h"(state)); \
		__asm__("vmadday.xyzw ACC, $vf28, %2y" : "=l"(acc) : "0"(acc), "j"(v_), "h"(state)); \
		__asm__("vmaddz.xyzw %0, $vf29, %2z" : "=&j"(r_) : "l"(acc), "j"(v_), "h"(state)); \
		r_; \
	})

#define vu0_lerp_acc(a, b, t, acc) \
	__extension__({ \
		s128 a_ = (a), b_ = (b), t_ = (t); \
		__asm__("vaddax.xyz ACC, %1, $vf0x" : "=l"(acc) : "j"(a_)); \
		__asm__("vmsubax.xyz ACC, %2, %3x" \
				: "=l"(acc) : "0"(acc), "j"(a_), "j"(t_)); \
		__asm__("vmaddx.xyz %0, %2, %3x" \
				: "+j"(a_) : "l"(acc), "j"(b_), "j"(t_)); \
		a_; \
	})

#define vu0_sum4_acc(v, weight, acc) \
	__extension__({ \
		s128 sum_, v_ = (v), weight_ = (weight); \
		__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_)); \
		__asm__("vmaddaz.x ACC, %1, %2z" \
				: "+l"(acc) : "j"(weight_), "j"(v_)); \
		__asm__("vmaddw.x %0, %1, %2w" \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc)); \
		sum_; \
	})

static inline s128 vu0_zero_and_y(f32 y)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,r"(y), "r,!F"(0.0f));
	return pair;
}

static inline f32 vec_w_r(s128 v)
{
	s128 upper, bits;
	f32 w;

	__asm__("pcpyud %1, %3, %3\n\tprot3w %0, %1\n\tmove %2, %0" : "=&r"(bits), "=r"(upper), "=r"(w) : "r"(v));
	return w;
}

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

#define vu0_sum4_own(v, acc) \
	__extension__({ \
		s128 sum_, v_ = (v); \
		__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(sum_)); \
		__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_)); \
		__asm__("vmaddaz.x ACC, %1, %2z" : "+l"(acc) : "j"(sum_), "j"(v_)); \
		__asm__("vmaddw.x %0, %0, %1w" : "+j"(sum_) : "j"(v_), "l"(acc)); \
		sum_; \
	})

#define vu0_quat_rows_held(rows, q, acc) \
	{ \
		register s128 x_ __asm__("vf27"); \
		register s128 y_ __asm__("vf28"); \
		register s128 z_ __asm__("vf29"); \
		s32 in_; \
		__asm__("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15"); \
		__asm__("vcallms 0xd28\n\tvnop" \
				: "=l"(acc), "=j"(x_), "=j"(y_), "=j"(z_) : "h"(in_)); \
		(rows)[0] = x_; \
		(rows)[1] = y_; \
		(rows)[2] = z_; \
	}

#define vu0_rsqrt_by(length, sum, state) __asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(length), "j"(sum))

static inline s128 vu0_turn_to(s128 v, s32 offset)
{
	s128 r;

	__asm__("nop\n\tnop\n\tnop\n\tmtsab %2, 0\n\tqfsrv %0, %1, %1" : "=r"(r) : "r"(v), "r"(offset));
	return r;
}

static inline f32 vu0_lane_by(s128 v, s32 lane)
{
	s128 saved[1];
	f32 r;
	s32 a;

	v = vu0_turn_to(v, lane * 4);
	saved[0] = v;
	__asm__("mtc1 %2, %0" : "=f"(r), "=r"(a) : "r"(v));
	return r;
}

#define vec_x_here(v) \
	__extension__({ \
		f32 f_; \
		__asm__("mtc1 %1, %0" : "=f"(f_) : "r"(v)); \
		f_; \
	})

static inline void vu0_store_x_star(f32 *dst, s128 v)
{
	s128 a;
	__asm__("sw %2, %0" : "=m"(*dst), "=r"(a) : "*r"(v));
}

#define vu0_cross_on_acc(old, a, b, acc) \
	({ \
		s128 r__ = (old), a__ = (a), b__ = (b); \
		__asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(a__), "j"(b__)); \
		__asm__("vopmsub.xyz %0, %3, %2" : "+j"(r__) : "l"(acc), "j"(a__), "j"(b__)); \
		r__; \
	})

#define vu0_c60_out_acc(angle, vf15, acc) \
	__extension__({ \
		s128 lanes_; \
		__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle)); \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15"); \
		__asm__("vcallms 0xc60\n\tqmfc2.i %0, $vf15" \
				: "=r"(lanes_), "=h"(vf15), "=l"(acc) : "h"(vf15) : "vf15"); \
		lanes_; \
	})

static inline s128 vu0_zero_r(void)
{
	register s128 zero __asm__("$0");
	return zero;
}

static inline s128 vu0_resize4_sum(s128 v, f32 length, s128 sum)
{
	s128 r, scale;
	s128 saved[2];
	s32 q, bits;

	scale = vu0_move_x(length);
	__asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		__asm__("vwaitq" : : "h"(q));
		__asm__("vmulq.xyzw %0, %1, Q" : "=j"(r) : "j"(v));
	} else {
		r = vu0_zero_r();
	}
	return r;
}

static inline s128 vu0_resize4_by(s128 v, s128 scale, s128 sum)
{
	s128 r;
	s128 saved[2];
	s32 q, bits;

	vu0_rsqrt_by(scale, sum, q);
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		__asm__("vwaitq" : : "h"(q));
		__asm__("vmulq.xyzw %0, %1, Q" : "=j"(r) : "j"(v));
	} else {
		r = vu0_zero_r();
	}
	return r;
}

#endif
