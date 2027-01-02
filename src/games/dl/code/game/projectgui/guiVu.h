// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * include/vu0.h
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#ifndef GUI_VU_H
#define GUI_VU_H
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

static inline s128 vu0_mul(s128 a, s128 b)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}

static inline s128 vu0_sum_xy(s128 v)
{
	s128 sum;
	__asm__("vaddy.x %0, %1, %1y" : "=j"(sum) : "j"(v));
	return sum;
}

static inline s128 vu0_reduce_scheduled_xyz(s128 product, s128 weight)
{
	__asm__("vadday.x ACC, %0, %0y" : "+j"(product));
	__asm__("vmaddz.x %0, %1, %0z" : "+j"(product) : "j"(weight));
	return product;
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

static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	__asm__("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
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

static inline f32 fabs_asm(f32 x)
{
	f32 r;
	__asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
	return r;
}

#define vu0_const_x(word) \
	__extension__({ \
		s128 x_; \
		__asm__("li %0, %1" : "=r"(x_) : "i"(word)); \
		x_; \
	})

#define vu0_load_pair(lo, hi) \
	__extension__({ \
		s128 pair_; \
		s32 hi_, lo_; \
		__asm__("lw %1, %4\n\tlw %2, %3\n\tpextlw %0, %1, %2" \
				: "=r"(pair_), "=&r"(hi_), "=&r"(lo_) : "m"(lo), "m#X"(hi)); \
		pair_; \
	})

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

#define vu0_xy_mixed(x, y) \
	__extension__({ \
		s128 pair_; \
		s32 a_, b_; \
		__asm__("pextlw %2, %4, %3" \
				: "=r"(a_), "=r"(b_), "=r"(pair_) : "r#iFm"(x), "r#iFm"(y)); \
		pair_; \
	})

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

static inline s128 vu0_sqrt(s128 sum, s128 *saved)
{
	s128 root;
	s32 q;
	saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
}

static inline f32 fmin_asm(f32 a, f32 b)
{
	f32 r;
	__asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
	return r;
}

static inline f32 fmax_asm(f32 a, f32 b)
{
	f32 r;
	__asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
	return r;
}

#endif
