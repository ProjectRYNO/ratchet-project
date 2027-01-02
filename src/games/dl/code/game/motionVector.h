// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * include/vu0.h and include/vu0_fixed.h
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#ifndef MOTION_VECTOR_H
#define MOTION_VECTOR_H
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"
#include "fastfunc.h"

static inline s128 vu0_sum_slot_xyz(s128 v, s128 weight, s128 *slot)
{
	s128 sum;
	VU0_OP("vadday.x ACC, %1, %1y" : "=m"(*slot) : "j"(v));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "m"(*slot));
	return sum;
}

static inline s128 vu0_square(s128 v)
{
	s128 product;
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(product) : "j"(v));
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

static inline s128 vu0_sum_xy(s128 v)
{
	s128 sum;
	VU0_OP("vaddy.x %0, %1, %1y" : "=j"(sum) : "j"(v));
	return sum;
}

static inline s128 vu0_sqrt(s128 sum, s128 *saved)
{
	s128 root;
	s32 q;
	saved[0] = sum; VU0_OP("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); VU0_OP("vwaitq" : : "h"(q)); VU0_OP("vaddq.x %0, vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
}

static inline s128 vu0_mul(s128 a, s128 b)
{
	s128 product;
	VU0_OP("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}

static inline s128 vu0_move_x(f32 value)
{
	s128 x;
	s32 bits;
	__asm__("mfc1 %0, %1" : "=r"(bits) : "f"(value));
	__asm__("qmtc2 %1, %0" : "=j"(x) : "r"(bits));
	return x;
}

static inline s128 vu0_copy(s128 v)
{
	s128 copy;
	VU0_OP("vmove.xyzw %0, %1" : "=j"(copy) : "j"(v));
	return copy;
}

static inline s128 vu0_sum_scheduled_xyz(s128 v, s128 weight)
{
	VU0_OP("vadday.x ACC, %0, %0y" : "+j"(v));
	VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(weight) : "j"(v));
	return weight;
}

static inline s128 vu0_reduce_scheduled_xyz(s128 product, s128 weight)
{
	VU0_OP("vadday.x ACC, %0, %0y" : "+j"(product));
	VU0_OP("vmaddz.x %0, %1, %0z" : "+j"(product) : "j"(weight));
	return product;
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

#define vu0_sum_acc(v, weight, acc) \
	__extension__({ \
		s128 sum_, v_ = (v), weight_ = (weight); \
		VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_)); \
		VU0_OP("vmaddz.x %0, %1, %2z" \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc)); \
		sum_; \
	})

static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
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

static inline s128 vu0_float_x(f32 value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}

static inline f32 vu0_lane_z(s128 v)
{
	f32 r;
	s128 a;
	__asm__("lwc1 %0, 8+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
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

static inline s128 vu0_scale_xyz(s128 v, s128 scale)
{
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
}

static inline s128 vu0_pack(u64 xy, u64 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
	return v;
}

static inline u64 vu0_xy_zero(void)
{
	u64 pair;
	s32 x, y;
	__asm__("li %1, 0\n\tli %2, 0\n\tpextlw %0, %2, %1"
			: "=r"(pair), "=r"(x), "=r"(y));
	return pair;
}

#define vu0_zw_const(z_word) \
	__extension__ ({ \
		u64 pair_; \
		s32 z_; \
		__asm__("li %1, %2\n\tpextlw %0, $0, %1" \
				: "=r"(pair_), "=r"(z_) : "i"(z_word)); \
		pair_; \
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

static inline f32 vec_z(s128 v)
{
	f32 r;
	s128 t;
	__asm__("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
	return r;
}

static inline void vu0_store_x(f32 *dst, s128 v)
{
	s128 a;
	__asm__("sw %2, %0" : "=m"(*dst), "=r"(a) : "r"(v));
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

static inline s128 vu0_add_w(s128 v, s128 x)
{
	VU0_OP("vaddx.w %0, %0, %1x" : "+j"(v) : "j"(x));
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

static inline s128 vu0_set_zw(s128 v, s128 other)
{
	VU0_OP("vmove.zw %0, %1" : "+j"(v) : "j"(other));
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

static inline s128 vu0_sqrt_into(s128 sum, s128 *saved, s128 squares)
{
	s128 root;
	s32 q;
	saved[0] = sum; VU0_OP("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); VU0_OP("vwaitq" : : ); VU0_OP("vaddq.x %0, vf0, Q" : "=j"(root) : "0"(squares), "h"(q)); saved[1] = root;
	return root;
}

static inline s128 vu0_sum_xyz(s128 v, s128 weight)
{
	VU0_OP("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "+j"(weight) : "j"(v));
	return weight;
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

static inline s128 vu0_resize_xy(const s128 *v, f32 length)
{
	s128 out, r, sum;
	s128 saved[2];
	s32 bits, q;

	vu0_resize_begin(v, length, vu0_sum_xy(vu0_mul(out, out)), r, out, sum, q);
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		VU0_OP("vwaitq" : : "h"(q));
		VU0_OP("vmulq.xy %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
	} else {
		VU0_OP("vsub.xy %0, vf0, vf0" : "+j"(out));
	}
	return out;
}

#define vu0_load_x(value) \
	__extension__({ \
		s128 x_; \
		__asm__("lw %0, %1" : "=r"(x_) : "m"(value)); \
		x_; \
	})

static inline s128 vu0_sub_z(s128 v, s128 delta)
{
	VU0_OP("vsubx.z %0, %0, %1x" : "+j"(v) : "j"(delta));
	return v;
}

#define vu0_store_here(dst, v) \
	__extension__({ __asm__("sw %1, %0" : "=m"(dst) : "r"(v)); })

static inline s128 vu0_min_z(s128 v, s128 x)
{
	VU0_OP("vminix.z %0, %0, %1x" : "+j"(v) : "j"(x));
	return v;
}

static inline s128 vu0_cross_xyz(s128 old, s128 a, s128 b)
{
	s128 r;
	s32 acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(old));
	return r;
}

static inline s128 vu0_rotated_axis(void)
{
	s128 v;
	VU0_OP("vmr32.xyzw %0, vf0" : "=j"(v));
	return v;
}

static inline s128 vu0_add_z(s128 v, s128 delta)
{
	VU0_OP("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(delta));
	return v;
}

static inline s128 vu0_reduce_xyz(s128 product, s128 weight)
{
	VU0_OP("vadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(product) : "j"(weight));
	return product;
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

#endif
