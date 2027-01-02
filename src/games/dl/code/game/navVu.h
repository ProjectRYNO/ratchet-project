// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * include/vu0.h
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#ifndef NAV_VU_H
#define NAV_VU_H
#include "common.h"
#include "types.h"
#include "game_section.h"

static inline f32 vec_z(s128 v)
{
	f32 r;
	s128 t;
	__asm__("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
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

static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	__asm__("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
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

#define vu0_sum_acc(v, weight, acc) \
	__extension__({ \
		s128 sum_, v_ = (v), weight_ = (weight); \
		__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_)); \
		__asm__("vmaddz.x %0, %1, %2z" \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc)); \
		sum_; \
	})

#define vu0_sum_onto(v, products, weight, acc) \
	{ \
		__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(products)); \
		__asm__("vmaddz.x %0, %2, %3z" : "=j"(v) : "0"(v), "j"(weight), "j"(products), "l"(acc)); \
	}

static inline f32 vu0_read_x_again(s128 v)
{
	f32 x;
	s128 bits;


	__asm__ __volatile__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
}

#endif
