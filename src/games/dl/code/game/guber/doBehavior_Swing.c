// GAME_EXTRA_FLAGS: -ffast-math -mvu0-use-vf0-vf6
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/hero/hero_swing_update.c and include/vu0.h, include/vu0_fixed.h.
 * Local types, symbols and sections.
 * See ../drawCamera.LICENSE for license terms. */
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
static inline void vu0_store_axis(s128 *p)
{
	__asm__("sqc2 $vf0, %0" : "=m"(*p));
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
#define vu0_pair_const_q(lo_word, hi_word)                               \
	__extension__({                                                      \
		s128 pair_;                                                     \
		s32 hi_, lo_;                                                    \
		__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1"            \
				: "=r"(hi_), "=r"(lo_), "=r"(pair_)                      \
				: "i"(hi_word), "i"(lo_word));                           \
		pair_;                                                           \
	})

static inline f32 sqrt_asm(f32 x)
{
	f32 r;
	__asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
	return r;
}
#define vu0_const_x(word)                                 \
	__extension__({                                       \
		s128 x_;                                         \
		__asm__("li %0, %1" : "=r"(x_) : "i"(word));      \
		x_;                                               \
	})

#define vu0_sum_acc(v, weight, acc)                                          \
	__extension__({                                                          \
		s128 sum_, v_ = (v), weight_ = (weight);                            \
		__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_));              \
		__asm__("vmaddz.x %0, %1, %2z"                                       \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc));             \
		sum_;                                                                \
	})

static inline s128 vu0_turn4(s128 v, const s128 *m)
{
	s128 r;
	s32 acc;
	__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	__asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r) : "l"(acc), "j"(m[3]), "j"(v));
	return r;
}
#define vu0_call_c60(angle, vf15)                                            \
	__extension__({                                                          \
		s128 lanes_;                                                        \
		__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle));                  \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15");   \
		__asm__("vcallms 0xc60\n\tqmfc2.i %0, $vf15"                         \
				: "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo");      \
		lanes_;                                                              \
	})

static inline s128 vu0_sum_lo_xyz(s128 v, s128 weight)
{
	s128 sum;
	s32 acc;

	__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
	__asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc));
	return sum;
}
static inline f32 vu0_lane_z(s128 v)
{
	f32 r;
	s128 a;
	__asm__("lwc1 %0, 8+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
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
#define vu0_join(xy, zw)                                                 \
	__extension__({                                                      \
		s128 v_;                                                        \
		__asm__("pcpyld %0, %1, %2" : "=r"(v_) : "r"(zw), "r"(xy));      \
		v_;                                                              \
	})

static inline s128 vu0_set_xyz(s128 v, s128 xyz)
{
	__asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(xyz));
	return v;
}
#define vu0_resize_begin(v, length, squared, r, out, sum, q)                  \
	{                                                                         \
		s128 scale;                                                          \
		s32 word;                                                             \
		r = *(v);                                                             \
		__asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));                    \
		__asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));                 \
		out = r;                                                              \
		sum = squared;                                                        \
		__asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));       \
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

static inline s128 vu0_to_quad(s128 v)
{
	s128 raw;
	__asm__("qmfc2.ni %0, %1" : "=r"(raw) : "j"(v));
	return raw;
}
static inline s128 vu0_sum_own_ones(s128 products)
{
	s128 sum;
	s32 acc;

	__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(sum));
	__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(products));
	__asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(sum), "j"(products), "l"(acc));
	return sum;
}
static inline s128 vu0_resize_own_ones(const s128 *v, f32 length)
{
	s128 out, r, sum;
	s128 saved[2];
	s32 bits, q;

	vu0_resize_begin(v, length, vu0_sum_own_ones(vu0_square(out)), r, out, sum, q);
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
static inline void qzero_r(void *p)
{
	register s128 zero __asm__("$0");
	*(s128 *)p = zero;
}

typedef struct swingRope {
	/* 0x00 */ u8 pad00[0xc];
	/* 0x0c */ f32 max_speed;
	/* 0x10 */ u8 pad10[0x34 - 0x10];
	/* 0x34 */ s32 f34;
} swingRope_t;

typedef struct target {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[0xac - 0x20];
	/* 0xac */ swingRope_t *rope;
	/* 0xb0 */ u8 padB0[0xf8 - 0xb0];
	/* 0xf8 */ f32 yaw;
} target_t;

typedef struct moby {
	/* 0x00 */ u8 pad00[0x54];
	/* 0x54 */ u8 anim_id;
} moby_t;

typedef struct hero {
	/* 0x00 */ u8 pad0000[0xa0];
	/* 0xa0 */ s128 position;
	/* 0xb0 */ f32 rotation[4];
	/* 0xc0 */ f32 fC0[4];
	/* 0xd0 */ u8 pad00D0[0x130 - 0xd0];
	/* 0x130 */ s128 velocity;
	/* 0x140 */ u8 pad0140[0x150 - 0x140];
	/* 0x150 */ s128 f150;
	/* 0x160 */ u8 pad0160[0x2cc - 0x160];
	/* 0x2cc */ f32 height_above_ground;
	/* 0x2d0 */ u8 pad02D0[0x2fe - 0x2d0];
	/* 0x2fe */ s16 airborne_frames;
	/* 0x300 */ u8 pad0300[0x370 - 0x300];
	/* 0x370 */ s32 state_frames;
	/* 0x374 */ u8 pad0374[0x640 - 0x374];
	/* 0x640 */ f32 anim_speed;
	/* 0x644 */ u8 pad0644[0x648 - 0x644];
	/* 0x648 */ s32 anim_flags;
	/* 0x64c */ u8 pad064C[0x17a0 - 0x64c];
	/* 0x17a0 */ f32 target_yaw;
	/* 0x17a4 */ u8 pad17A4[0x1ed4 - 0x17a4];
	/* 0x1ed4 */ target_t *swing_target;
	/* 0x1ed8 */ u8 pad1ED8[0x1edc - 0x1ed8];
	/* 0x1edc */ s16 is_swinging;
	/* 0x1ee0 */ f32 rope_rest_length;
	/* 0x1ee4 */ f32 rope_length;
	/* 0x1ee8 */ f32 rope_length_velocity;
	/* 0x1eec */ f32 swing_yaw;
	/* 0x1ef0 */ f32 swing_gravity;
	/* 0x1ef4 */ f32 f1EF4;
	/* 0x1ef8 */ f32 f1EF8;
	/* 0x1efc */ s16 f1EFC;
	/* 0x1efe */ s16 is_first_pull;
	/* 0x1f00 */ u8 pad1F00[0x1f04 - 0x1f00];
	/* 0x1f04 */ f32 f1F04;
	/* 0x1f08 */ f32 f1F08;
	/* 0x1f0c */ f32 f1F0C;
	/* 0x1f10 */ u8 pad1F10[0x25c4 - 0x1f10];
	/* 0x25c4 */ f32 time_scale;
	/* 0x25c8 */ u8 pad25C8[0x2e08 - 0x25c8];
	/* 0x2e08 */ f32 stick_amount;
	/* 0x2e0c */ u8 pad2E0C[0x2ef0 - 0x2e0c];
	/* 0x2ef0 */ moby_t *moby;
} hero_t;

typedef struct rate {
	/* 0x00 */ f32 value;
} rate_t;

extern rate_t NtscPalAccelAdjuster;
extern rate_t NtscPalSpeedPerSecAdjuster;
extern rate_t NtscPalAccelPerSecAdjuster;
extern f32 FastAddRots(f32, f32);
extern f32 FastDiffRots(f32, f32);
extern f32 FastArcTan(f32, f32);
extern f32 Delt(f32 *, f32, f32);
extern f32 AccelDelt(f32 *, f32 *, f32, f32, f32, f32);
extern f32 AccelDeltAng(f32 *, f32 *, f32, f32, f32, f32, s32);
extern void GetIdealThrustFromPad(hero_t *, s32, f32);
extern void Turn(hero_t *, s32, f32, f32, f32);
extern void TransAnim(hero_t *, s32, s32, f32, s32);
extern void AddGravity(hero_t *, s128 *, s128 *, f32);
extern f32 RelativeZComponent(hero_t *, s128 *);

/* Builds a vector from x, y and z, with w zero. */
static inline s128 make_row(f32 x, f32 y, f32 z)
{
	return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Writes the transpose of the four row matrix at in to out. */
static inline void swap_rows(s128 *out, s128 *in)
{
	s128 a, b, c, d;

	a = vu0_low_pair(in[1], in[0]);
	b = vu0_low_pair(in[3], in[2]);
	c = vu0_high_pair(in[1], in[0]);
	d = vu0_high_pair(in[3], in[2]);
	out[0] = vu0_lower_pair(b, a);
	out[1] = vu0_upper_pair(b, a);
	out[2] = vu0_lower_pair(d, c);
	out[3] = vu0_upper_pair(d, c);
}
/* Builds the three axis rows of the rotation given by the three Euler angles at angle, in
   radians. */
static inline void euler_basis(s128 *m, const f32 *angle)
{
	f32 sc[2];
	s32 vf15;
	f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
	s128 lanes;

	lanes = vu0_call_c60(angle[0], vf15);
	sc[0] = vec_x(lanes);
	sc[1] = vec_x(__builtin_prot3w(lanes));
	sx = sc[0];
	cx = sc[1];
	lanes = vu0_call_c60(angle[1], vf15);
	sc[0] = vec_x(lanes);
	sc[1] = vec_x(__builtin_prot3w(lanes));
	sy = sc[0];
	cy = sc[1];
	lanes = vu0_call_c60(angle[2], vf15);
	sc[0] = vec_x(lanes);
	sc[1] = vec_x(__builtin_prot3w(lanes));
	sz = sc[0];
	cz = sc[1];
	sxsy = sx * sy;
	cxsy = cx * sy;
	m[0] = make_row(cy * cz, cy * sz, -sy);
	m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
	m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Copies three matrix rows and sets the fourth to the unit w axis. */
static inline void copy_rows(s128 *out, const s128 *in)
{
	out[0] = in[0];
	out[1] = in[1];
	out[2] = in[2];
	out[3] = vu0_axis_w();
}

/* Returns v with its z raised to at least the x of the second argument. */
static inline s128 max_z(s128 v, s128 x)
{
	__asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
	return v;
}

/* Returns v transformed by the matrix m. */
static inline s128 turned(s128 v, const s128 *m)
{
	s128 r[1];

	r[0] = vu0_turn4(v, m);
	return r[0];
}

/* Sets the x, y and z of direction to the horizontal vector of the given length at the given
   angle. */
static inline void flat_direction(s128 *direction, f32 angle, f32 length)
{
	f32 pair[2];
	s32 vf15;
	s128 lanes = vu0_call_c60(angle, vf15);

	pair[0] = vec_x(lanes);
	pair[1] = vec_x(__builtin_prot3w(lanes));
	*direction = vu0_set_xyz(*direction, vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0)));
}

/* Returns rate times factor times step. */
static inline f32 paced(f32 rate, f32 factor, f32 step)
{
	return rate * factor * step;
}

/* Returns the length of v in the xy plane. */
static inline f32 length_xy(s128 v)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Returns the length of the x, y and z of v. */
static inline f32 length_xyz(s128 v)
{
	s128 saved[2];
	s32 acc;

	return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* Returns whether the hero is within 1.57 rope lengths of the target in the xy plane, or more
   than 1.5 above the ground. */
static inline s32 is_loose(hero_t *hero)
{
	s32 loose = 0;

	if (length_xy(vu0_sub_xyz(hero->position, hero->swing_target->position)) < hero->rope_rest_length * 1.57f || 1.5f < hero->height_above_ground) {
		loose = 1;
	}
	return (u8)loose;
}

/* Returns whether the vertical motion changed from falling to rising, or the flag at 0x1efc is
   set. */
static inline s32 has_turned(hero_t *hero, f32 rise)
{
	s32 turned = 0;

	if ((rise < 0.0f && 0.0f < ((f32 *)&hero->velocity)[2]) || hero->f1EFC != 0) {
		turned = 1;
	}
	return (u8)turned;
}

/* State handler of the hero swinging from a target: turns and tilts him towards it, lets the stick pump the swing, keeps him on
   the rope's length, which springs towards its set value, and ends the first pull when the arc turns. push and at are read
   before they are set, as on the disc: only their w is left. */
GAME_SECTION(DoBehavior_Swing) void DoBehavior_Swing(hero_t *hero)
{
	f32 tilt[4];
	f32 rise, heading, length, change, limit;
	s32 below;
	s128 way, at, rope, offset, raw;

	if (hero->anim_flags & 2) {
		if (hero->moby->anim_id == 0x1f) {
			TransAnim(hero, 0x20, 10, 12.0f, 0);
			hero->anim_speed = 0.3f;
		}
	}
	rise = vu0_lane_z(hero->velocity);
	if (hero->swing_target != 0 && hero->swing_target->rope != 0) {
		if (hero->swing_target->rope->f34 != 0) {
			heading = hero->swing_target->yaw;
			if (90.0f < FastDiffRots(heading, hero->rotation[2])) {
				heading = FastAddRots(heading, 3.1415927f);
			}
			AccelDeltAng(&hero->swing_yaw, &hero->f1EF8, heading, paced(NtscPalAccelAdjuster.value, 0.02f, hero->time_scale),
						  paced(NtscPalAccelAdjuster.value, 0.3f, hero->time_scale), 0.0f, 0);
		}
		hero->target_yaw = hero->swing_yaw;
		Turn(hero, 0, paced(NtscPalAccelAdjuster.value, 0.02f, hero->time_scale), paced(NtscPalAccelAdjuster.value, 0.3f, hero->time_scale),
					  paced(NtscPalSpeedPerSecAdjuster.value, 4.712389f, hero->time_scale));
		rope = vu0_sub_xyz(hero->swing_target->position, hero->position);
		way = rope;
		vu0_normalize(&way);
		{
			f32 angle[4];
			s128 m[4];
			s128 inverse[4];

			rope = max_z(way, vu0_const_x(0x3e6b851f));
			qzero_r(angle);
			angle[2] = hero->rotation[2];
			euler_basis(m, angle);
			vu0_store_axis(&m[3]);
			copy_rows(inverse, m);
			swap_rows(inverse, inverse);

			rope = turned(rope, inverse);
			tilt[0] = -FastArcTan(sqrt_asm(vec_x(rope) * vec_x(rope) + vec_z(rope) * vec_z(rope)), vec_y(rope));
			tilt[1] = FastArcTan(vec_z(rope), vec_x(rope));
		}
		AccelDeltAng(&hero->rotation[1], &hero->fC0[1], tilt[1], paced(NtscPalAccelAdjuster.value, 0.04f, hero->time_scale),
					  paced(NtscPalAccelAdjuster.value, 0.2f, hero->time_scale), paced(NtscPalSpeedPerSecAdjuster.value, 9.599311f, hero->time_scale), 0);
		AccelDeltAng(&hero->rotation[0], &hero->fC0[0], tilt[0], paced(NtscPalAccelAdjuster.value, 0.04f, hero->time_scale),
					  paced(NtscPalAccelAdjuster.value, 0.2f, hero->time_scale), paced(NtscPalSpeedPerSecAdjuster.value, 9.599311f, hero->time_scale), 0);
		below = vu0_lane_z(hero->position) < ((f32 *)&hero->swing_target->position)[2];
		if (hero->is_swinging != 0) {
			if (below != 0 && hero->state_frames > 0x28 && 0.25f < hero->stick_amount) {
				s128 push;

				{
					f32 pace, top;

					GetIdealThrustFromPad(hero, 0, 1.0f);
					pace = paced(NtscPalSpeedPerSecAdjuster.value, 0.21f, hero->time_scale) * hero->stick_amount;
					top = paced(NtscPalSpeedPerSecAdjuster.value, 5.0f, hero->time_scale);
					pace = top < pace ? top : pace;
					flat_direction(&push, hero->target_yaw, pace);
				}
				hero->velocity = vu0_add_xyz(hero->velocity, push);
			}
			if (hero->is_swinging != 0) {
				s128 drag;

				if (is_loose(hero)) {
					AddGravity(hero, &hero->velocity, &hero->f150, paced(NtscPalAccelPerSecAdjuster.value, 40.0f, hero->time_scale) * hero->time_scale);
					if (hero->is_first_pull != 0 && 0.0f < RelativeZComponent(hero, &hero->velocity)) {
						AddGravity(hero, &hero->velocity, &hero->velocity, paced(NtscPalAccelPerSecAdjuster.value, 57.0f, hero->time_scale));
					}
				}
				{
					f32 loss = length_xyz(hero->velocity) * paced(NtscPalSpeedPerSecAdjuster.value, 0.015f, hero->time_scale);

					drag = vu0_scale_xyz(hero->velocity, vu0_const_x(0xbf800000));
					drag = vu0_resize_own_ones(&drag, loss);
				}
				hero->velocity = vu0_add_xyz(hero->velocity, drag);
			}
		}
		if (hero->swing_target != 0 && hero->swing_target->rope != 0) {
			swingRope_t *line = hero->swing_target->rope;
			f32 speed = length_xyz(hero->velocity);

			limit = line->max_speed * hero->time_scale;
			if (limit < speed) {
				Delt(&speed, limit, paced(NtscPalAccelPerSecAdjuster.value, 15.0f, hero->time_scale));
				hero->velocity = vu0_resize_at(&hero->velocity, speed);
			}
		}
		flat_direction(&at, FastAddRots(hero->rotation[2], -1.5707964f), 0.15f);
		at = vu0_add_xyz(at, hero->position);
		offset = vu0_sub_xyz(vu0_add_xyz(at, hero->velocity), hero->swing_target->position);
		offset = vu0_resize_at(&offset, hero->rope_length);
		raw = vu0_to_quad(offset);
		rope = raw;
		hero->velocity = vu0_sub_xyz(vu0_add_xyz(hero->swing_target->position, rope), at);
		length = hero->rope_length;
		AccelDelt(&hero->rope_length, &hero->rope_length_velocity, hero->rope_rest_length, hero->f1F04, hero->f1F08, hero->f1F0C);
		change = hero->rope_length - length;
		if (hero->rope_length < length_xyz(rope)) {
			rope = vu0_resize_at(&raw, change);
			hero->position = vu0_add_xyz(hero->position, rope);
		}
		if (hero->is_first_pull != 0 && below != 0) {
			f32 pace;

			limit = paced(NtscPalSpeedPerSecAdjuster.value, 14.0f, hero->time_scale);
			pace = length_xy(hero->velocity);
			if (pace < limit) {
				s128 push;

				AccelDelt(&pace, &hero->f1EF4, limit, paced(NtscPalAccelAdjuster.value, 0.047f, hero->time_scale),
							  paced(NtscPalAccelAdjuster.value, 0.3f, hero->time_scale), 0.0f);
				flat_direction(&push, hero->swing_yaw, hero->f1EF4);
				hero->velocity = vu0_add_xyz(hero->velocity, push);
			}
		}
		if (hero->is_swinging != 0 && hero->airborne_frames != 0 && has_turned(hero, rise)) {
			hero->is_first_pull = 0;
		}
	}
}
