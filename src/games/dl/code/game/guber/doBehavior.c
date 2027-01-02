// GAME_EXTRA_FLAGS: -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf7
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/hero/hero_move_by_state.c and include/vu0.h, include/vu0_fixed.h.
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
static inline s128 vu0_cross_xyz(s128 old, s128 a, s128 b)
{
	s128 r;
	s32 acc;
	__asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	__asm__("vopmsub.xyz %0, %2, %3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(old));
	return r;
}
static inline s128 vu0_copy(s128 v)
{
	s128 copy;
	__asm__("vmove.xyzw %0, %1" : "=j"(copy) : "j"(v));
	return copy;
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
#define vu0_pair_const(lo_word, hi_word)                                 \
	__extension__ ({                                                     \
		u64 pair_;                                                       \
		s32 hi_, lo_;                                                    \
		__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1"            \
				: "=r"(hi_), "=r"(lo_), "=r"(pair_)                     \
				: "i"(hi_word), "i"(lo_word));                          \
		pair_;                                                           \
	})

#define vu0_pair_const_q(lo_word, hi_word)                               \
	__extension__({                                                      \
		s128 pair_;                                                     \
		s32 hi_, lo_;                                                    \
		__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1"            \
				: "=r"(hi_), "=r"(lo_), "=r"(pair_)                      \
				: "i"(hi_word), "i"(lo_word));                           \
		pair_;                                                           \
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
static inline s128 vu0_float_x(f32 value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}
#define vu0_const_x(word)                                 \
	__extension__({                                       \
		s128 x_;                                         \
		__asm__("li %0, %1" : "=r"(x_) : "i"(word));      \
		x_;                                               \
	})

#define vu0_load_x(value)                                 \
	__extension__({                                       \
		s128 x_;                                         \
		__asm__("lw %0, %1" : "=r"(x_) : "m"(value));     \
		x_;                                               \
	})

static inline s128 vu0_turn_self(s128 v, const s128 *m)
{
	s32 acc;
	__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	__asm__("vmaddw.xyzw %0, $vf0, %0w" : "+j"(v) : "l"(acc));
	return v;
}
static inline s128 vu0_sum_slot_xyz(s128 v, s128 weight, s128 *slot)
{
	s128 sum;
	__asm__("vadday.x ACC, %1, %1y" : "=m"(*slot) : "j"(v));
	__asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "m"(*slot));
	return sum;
}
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
#define vu0_call_c60(angle, vf15)                                            \
	__extension__({                                                          \
		s128 lanes_;                                                        \
		__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle));                  \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15");   \
		__asm__("vcallms 0xc60\n\tqmfc2.i %0, $vf15"                         \
				: "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo");      \
		lanes_;                                                              \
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
#define vu0_resize_start(v, length, weight, r, sum, state)                    \
	{                                                                         \
		s128 product, scale;                                                 \
		s32 word;                                                             \
		__asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));                    \
		__asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));                 \
		r = v;                                                                \
		product = vu0_mul(r, r);                                             \
		sum = vu0_sum_lo_xyz(product, weight);                                \
		__asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale), "j"(sum));   \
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
		__asm__("vwaitq" : : "h"(state));
		__asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
	} else {
		__asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
	}
	return r;
}
static inline f32 vu0_lane_z(s128 v)
{
	f32 r;
	s128 a;
	__asm__("lwc1 %0, 8+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
	return r;
}
static inline f32 vu0_lane_w(s128 v)
{
	f32 r;
	s128 a, b;
	__asm__("lwc1 %0, 12+%3" : "=f"(r), "=r"(a), "=r"(b) : "m*r"(v));
	return r;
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
static inline s128 vu0_set_xy(s128 v, s128 xy)
{
	__asm__("vmove.xy %0, %1" : "+j"(v) : "j"(xy));
	return v;
}
static inline s128 vu0_add_xy(s128 v, s128 w)
{
	__asm__("vadd.xy %0, %0, %1" : "+j"(v) : "j"(w));
	return v;
}
static inline s128 vu0_sqrt(s128 sum, s128 *saved)
{
	s128 root;
	s32 q;
	saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
}
static inline s128 vu0_max_z(s128 v, s128 x)
{
	__asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
	return v;
}
static inline s128 vu0_copy_x(s128 v, s128 x)
{
	__asm__("vmove.x %0, %1" : "+j"(v) : "j"(x));
	return v;
}
static inline s128 vu0_copy_y(s128 v, s128 y)
{
	__asm__("vmove.y %0, %1" : "+j"(v) : "j"(y));
	return v;
}
static inline s128 vu0_resize_line(s128 v, f32 length)
{
	s128 out, sum, weight = vu0_ones(); s128 saved[2]; s32 bits, state; vu0_resize_start(v, length, weight, out, sum, state); saved[1] = sum; __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum)); if (bits) { __asm__("vwaitq" : : "h"(state)); __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(v) : "hi"); } else { __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out)); } return out;
}
static inline void vu0_store_x_star(f32 *dst, s128 v)
{
	s128 a;
	__asm__("sw %2, %0" : "=m"(*dst), "=r"(a) : "*r"(v));
}
static inline void qzero_r(void *p)
{
	register s128 zero __asm__("$0");
	*(s128 *)p = zero;
}

#ifndef MIN
#define MIN(a, b) min_f(a, b)
#endif
#ifndef MAX
#define MAX(a, b) max_f(a, b)
#endif
#define CLAMP(x, lo, hi) MAX(MIN(x, hi), lo)
#define ABSF(x) fabs_asm(x)
typedef union vec {
	/* 0x00 */ s128 q;
	/* 0x00 */ f32 f[4];
} vec_t;
typedef struct axes {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
	/* 0x08 */ f32 z;
	/* 0x0c */ f32 w;
} axes_t;
typedef struct sinCos {
	/* 0x00 */ f32 sine;
	/* 0x04 */ f32 cosine;
} sinCos_t;
typedef struct hitQuery {
	/* 0x00 */ u8 pad0[0x50];
} hitQuery_t;
typedef struct ledgeHit {
	/* 0x00 */ s128 f0;
	/* 0x10 */ u8 pad10[0x30];
} ledgeHit_t;
typedef struct moby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[0x34];
	/* 0x54 */ u8 anim_id;
	/* 0x55 */ u8 pad55[0x67];
	/* 0xbc */ s16 class_id;
	/* 0xbe */ u8 padBE[2];
	/* 0xc0 */ s128 basis[3];
	/* 0xf0 */ s128 fF0;
} moby_t;

struct hero;
typedef struct tickScale {
	/* 0x00 */ f32 rate;
} tickScale_t;
typedef struct heroMethods {
	/* 0x00 */ u8 pad0[0x38];
	/* 0x38 */ void (*f38)(struct hero *);
	/* 0x3c */ void (*set_state)(struct hero *, s32, s32, s32, s32);
} heroMethods_t;
typedef struct joint {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
	/* 0x08 */ f32 z;
	/* 0x0c */ u8 padC[0x38];
	/* 0x44 */ f32 strength;
	/* 0x48 */ f32 damping;
	/* 0x4c */ u8 pad4C[0x64];
} joint_t;
typedef struct heroAim {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ f32 f18;
} heroAim_t;
typedef struct heroPad {
	/* 0x00 */ u8 pad0[0x1d4];
	/* 0x1d4 */ s32 f1D4;
} heroPad_t;
typedef struct path {
	/* 0x00 */ s32 count;
	/* 0x04 */ u8 pad4[0xc];
	/* 0x10 */ vec_t points[1];
} path_t;
typedef struct grindRail {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ path_t *path;
	/* 0x14 */ u8 pad14[4];
	/* 0x18 */ s32 f18;
	/* 0x1c */ u8 pad1C[4];
} grindRail_t;
typedef struct sound {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ u8 f10;
	/* 0x11 */ u8 pad11[0xb];
	/* 0x1c */ moby_t *f1C;
} sound_t;
typedef struct gadget {
	/* 0x00 */ u8 pad0[0x2e];
	/* 0x2e */ s8 f2E;
} gadget_t;
typedef struct heroAttackTiming {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ s32 end_frame;
	/* 0x1c */ u8 pad1C[0x10];
} heroAttackTiming_t;
typedef struct playerStats {
	/* 0x00 */ u8 pad0[0xc];
	/* 0x0c */ s32 fC;
	/* 0x10 */ u8 pad10[0x290];
} playerStats_t;
typedef struct gameSettings {
	/* 0x00 */ u8 pad0[0xa8];
	/* 0xa8 */ u8 fA8[0x100];
} gameSettings_t;

typedef struct hero {
	/* 0x00 */ u8 pad0[0x14];
	/* 0x14 */ heroMethods_t *methods;
	/* 0x18 */ u8 pad18[0x88];
	/* 0xa0 */ vec_t position;
	/* 0xb0 */ vec_t rotation;
	/* 0xc0 */ f32 fC0;
	/* 0xc4 */ f32 fC4;
	/* 0xc8 */ u8 padC8[0x28];
	/* 0xf0 */ s128 fF0;
	/* 0x100 */ f32 f100;
	/* 0x104 */ f32 f104;
	/* 0x108 */ f32 f108;
	/* 0x10c */ u8 pad10C[0x24];
	/* 0x130 */ s128 velocity;
	/* 0x140 */ u8 pad140[0x10];
	/* 0x150 */ vec_t f150;
	/* 0x160 */ vec_t f160;
	/* 0x170 */ s128 f170;
	/* 0x180 */ u8 pad180[0x20];
	/* 0x1a0 */ s128 f1A0;
	/* 0x1b0 */ f32 f1B0;
	/* 0x1b4 */ f32 f1B4;
	/* 0x1b8 */ u8 pad1B8[0x4c];
	/* 0x204 */ f32 radius;
	/* 0x208 */ u8 pad208[0x68];
	/* 0x270 */ s128 down;
	/* 0x280 */ s128 ground_position;
	/* 0x290 */ u8 pad290[0x38];
	/* 0x2c8 */ f32 ground_height;
	/* 0x2cc */ f32 height_above_ground;
	/* 0x2d0 */ u8 pad2D0[0xc];
	/* 0x2dc */ f32 f2DC;
	/* 0x2e0 */ u8 pad2E0[0x4];
	/* 0x2e4 */ f32 f2E4;
	/* 0x2e8 */ u8 pad2E8[0x16];
	/* 0x2fe */ s16 airborne_frames;
	/* 0x300 */ u8 pad300[0x60];
	/* 0x360 */ s32 f360;
	/* 0x364 */ u8 pad364[0xc];
	/* 0x370 */ s32 state_frames;
	/* 0x374 */ s32 f374;
	/* 0x378 */ s32 f378;
	/* 0x37c */ s32 f37C;
	/* 0x380 */ u8 pad380[0x20];
	/* 0x3a0 */ s16 no_collision_timer;
	/* 0x3a2 */ u8 pad3A2[0x10];
	/* 0x3b2 */ s16 respawn_timer;
	/* 0x3b4 */ u8 pad3B4[0x6];
	/* 0x3ba */ s16 input_lock_timer;
	/* 0x3bc */ u8 pad3BC[0x26];
	/* 0x3e2 */ s16 platform_turn_block_timer;
	/* 0x3e4 */ u8 pad3E4[0x10];
	/* 0x3f4 */ s32 f3F4;
	/* 0x3f8 */ u8 pad3F8[0x2a];
	/* 0x422 */ s16 hit_immunity_timer;
	/* 0x424 */ u8 pad424[0x13];
	/* 0x437 */ u8 f437;
	/* 0x438 */ u8 pad438[0x8];
	/* 0x440 */ vec_t rail_position;
	/* 0x450 */ u8 pad450[0x30];
	/* 0x480 */ s128 next_rail_position;
	/* 0x490 */ s128 rail_jump_target;
	/* 0x4a0 */ path_t *rail;
	/* 0x4a4 */ s32 rail_point;
	/* 0x4a8 */ f32 rail_t;
	/* 0x4ac */ u8 pad4AC[0x4];
	/* 0x4b0 */ s32 rail_off_frames;
	/* 0x4b4 */ f32 rail_speed;
	/* 0x4b8 */ s32 rail_direction;
	/* 0x4bc */ f32 rail_yaw;
	/* 0x4c0 */ f32 rail_pitch;
	/* 0x4c4 */ s32 rail_loops;
	/* 0x4c8 */ f32 rail_yaw_offset;
	/* 0x4cc */ s32 f4CC;
	/* 0x4d0 */ s32 is_switching_rail;
	/* 0x4d4 */ path_t *next_rail;
	/* 0x4d8 */ s32 next_rail_point;
	/* 0x4dc */ f32 next_rail_t;
	/* 0x4e0 */ s32 next_rail_loops;
	/* 0x4e4 */ f32 rail_slope_speed;
	/* 0x4e8 */ s32 rail_switch_frames;
	/* 0x4ec */ s32 rail_slope_state;
	/* 0x4f0 */ f32 rail_base_speed;
	/* 0x4f4 */ u8 pad4F4[0x10];
	/* 0x504 */ s32 rail_jump_targeted;
	/* 0x508 */ u8 pad508[0x4];
	/* 0x50c */ f32 rail_hit_speed;
	/* 0x510 */ f32 rail_lean;
	/* 0x514 */ f32 rail_lean_velocity;
	/* 0x518 */ u8 pad518[0x4];
	/* 0x51c */ f32 rail_snap_step;
	/* 0x520 */ u8 pad520[0x18];
	/* 0x538 */ s32 rail_falling_frames;
	/* 0x53c */ s16 rail_turn_direction;
	/* 0x53e */ u8 pad53E[0xb6];
	/* 0x5f4 */ s16 strafe_timer;
	/* 0x5f6 */ u8 pad5F6[0x2];
	/* 0x5f8 */ f32 strafe_move_heading;
	/* 0x5fc */ u8 pad5FC[0x44];
	/* 0x640 */ f32 anim_speed;
	/* 0x644 */ u8 pad644[0x4];
	/* 0x648 */ s32 anim_flags;
	/* 0x64c */ s32 f64C;
	/* 0x650 */ u8 pad650[0x8];
	/* 0x658 */ f32 anim_frame;
	/* 0x65c */ u8 pad65C[0x224];
	/* 0x880 */ joint_t joints[4];
	/* 0xb40 */ u8 padB40[0xc40];
	/* 0x1780 */ f32 target_speed;
	/* 0x1784 */ f32 speed;
	/* 0x1788 */ u8 pad1788[0x8];
	/* 0x1790 */ s128 target_direction;
	/* 0x17a0 */ f32 target_yaw;
	/* 0x17a4 */ u8 pad17A4[0x4];
	/* 0x17a8 */ f32 turn_angle;
	/* 0x17ac */ u8 pad17AC[0x64];
	/* 0x1810 */ s128 input_direction;
	/* 0x1820 */ s128 push_back_direction;
	/* 0x1830 */ u8 pad1830[0x4];
	/* 0x1834 */ s32 f1834;
	/* 0x1838 */ s32 has_input;
	/* 0x183c */ f32 input_yaw;
	/* 0x1840 */ f32 push_back_yaw;
	/* 0x1844 */ u8 pad1844[0x8];
	/* 0x184c */ s16 attack_index;
	/* 0x184e */ u8 pad184E[0x122];
	/* 0x1970 */ s128 f1970;
	/* 0x1980 */ u8 pad1980[0x30];
	/* 0x19b0 */ f32 camera_heading;
	/* 0x19b4 */ u8 pad19B4[0x12c];
	/* 0x1ae0 */ s32 view_mode;
	/* 0x1ae4 */ u8 pad1AE4[0x12c];
	/* 0x1c10 */ vec_t scripted_walk_target;
	/* 0x1c20 */ s128 scripted_walk_direction;
	/* 0x1c30 */ u8 pad1C30[0x4];
	/* 0x1c34 */ s32 teleport_pending;
	/* 0x1c38 */ s32 teleport_delay_frames;
	/* 0x1c3c */ moby_t *teleport_destination;
	/* 0x1c40 */ u8 pad1C40[0x8];
	/* 0x1c48 */ s32 float_idle_delay;
	/* 0x1c4c */ u8 pad1C4C[0xb4];
	/* 0x1d00 */ f32 lowest_height;
	/* 0x1d04 */ u8 pad1D04[0x8];
	/* 0x1d0c */ u8 jump_landed_frames;
	/* 0x1d0d */ u8 pad1D0D[0x93];
	/* 0x1da0 */ s128 f1DA0;
	/* 0x1db0 */ s128 ledge_edge;
	/* 0x1dc0 */ u8 pad1DC0[0x10];
	/* 0x1dd0 */ f32 ledge_start_height;
	/* 0x1dd4 */ u8 pad1DD4[0x1c];
	/* 0x1df0 */ f32 smoothed_stick_axes;
	/* 0x1df4 */ u8 pad1DF4[0xc];
	/* 0x1e00 */ f32 position_spring_velocity;
	/* 0x1e04 */ u8 pad1E04[0x2c];
	/* 0x1e30 */ s32 bubble_timer;
	/* 0x1e34 */ u8 pad1E34[0x8];
	/* 0x1e3c */ f32 float_vertical_velocity;
	/* 0x1e40 */ u8 pad1E40[0xa];
	/* 0x1e4a */ s16 water_burst_timer;
	/* 0x1e4c */ u8 pad1E4C[0x34];
	/* 0x1e80 */ f32 fall_gravity;
	/* 0x1e84 */ u8 pad1E84[0x4];
	/* 0x1e88 */ f32 fall_spin_rate_x;
	/* 0x1e8c */ f32 fall_spin_rate_y;
	/* 0x1e90 */ f32 fall_spin_target_x;
	/* 0x1e94 */ f32 fall_spin_target_y;
	/* 0x1e98 */ f32 glide_spring_velocity;
	/* 0x1e9c */ u8 pad1E9C[0x4];
	/* 0x1ea0 */ f32 grapple_pull_speed;
	/* 0x1ea4 */ moby_t *grapple_target;
	/* 0x1ea8 */ u8 pad1EA8[0x4];
	/* 0x1eac */ f32 grapple_arrive_frames;
	/* 0x1eb0 */ f32 grapple_distance;
	/* 0x1eb4 */ s32 grapple_arriving;
	/* 0x1eb8 */ u8 pad1EB8[0x4];
	/* 0x1ebc */ f32 pull_rope_length;
	/* 0x1ec0 */ f32 pull_rope_target_length;
	/* 0x1ec4 */ u8 pad1EC4[0x4c];
	/* 0x1f10 */ moby_t *gadget_target;
	/* 0x1f14 */ u8 pad1F14[0x5c];
	/* 0x1f70 */ s32 f1F70;
	/* 0x1f74 */ u8 pad1F74[0x395];
	/* 0x2309 */ u8 f2309;
	/* 0x230a */ u8 pad230A[0xe];
	/* 0x2318 */ s32 weapon_id;
	/* 0x231c */ u8 pad231C[0x2a8];
	/* 0x25c4 */ f32 time_scale;
	/* 0x25c8 */ u8 pad25C8[0x4];
	/* 0x25cc */ s32 state;
	/* 0x25d0 */ s32 substate;
	/* 0x25d4 */ u8 pad25D4[0x4];
	/* 0x25d8 */ s32 previous_state;
	/* 0x25dc */ u8 pad25DC[0x4];
	/* 0x25e0 */ s32 previous_state_frames;
	/* 0x25e4 */ u8 pad25E4[0x74];
	/* 0x2658 */ u8 f2658;
	/* 0x2659 */ u8 gravity_mode;
	/* 0x265a */ u8 pad265A[0x8];
	/* 0x2662 */ u8 f2662;
	/* 0x2663 */ u8 pad2663[0x1];
	/* 0x2664 */ u8 item_switch_blocked;
	/* 0x2665 */ u8 pad2665[0x8];
	/* 0x266d */ u8 is_local;
	/* 0x266e */ u8 pad266E[0x67a];
	/* 0x2ce8 */ f32 view_camera_yaw;
	/* 0x2cec */ u8 pad2CEC[0x4];
	/* 0x2cf0 */ s128 view_camera_basis;
	/* 0x2d00 */ u8 pad2D00[0x30];
	/* 0x2d30 */ s32 f2D30;
	/* 0x2d34 */ u8 pad2D34[0x8];
	/* 0x2d3c */ s32 f2D3C;
	/* 0x2d40 */ u8 pad2D40[0xc8];
	/* 0x2e08 */ f32 stick_amount;
	/* 0x2e0c */ u8 pad2E0C[0x10];
	/* 0x2e1c */ f32 f2E1C;
	/* 0x2e20 */ u8 pad2E20[0x14];
	/* 0x2e34 */ s16 f2E34;
	/* 0x2e36 */ u8 pad2E36[0x1e];
	/* 0x2e54 */ s16 dash_cooldown;
	/* 0x2e56 */ u8 pad2E56[0x78];
	/* 0x2ece */ u8 crouch_throwing;
	/* 0x2ecf */ u8 pad2ECF[0x1];
	/* 0x2ed0 */ u8 crouch_kept;
	/* 0x2ed1 */ u8 pad2ED1[0x1f];
	/* 0x2ef0 */ moby_t *moby;
	/* 0x2ef4 */ u8 pad2EF4[0x8];
	/* 0x2efc */ heroAim_t *view_camera;
	/* 0x2f00 */ heroPad_t *pad;
	/* 0x2f04 */ u8 pad2F04[0xc];
	/* 0x2f10 */ s32 player_index;
	/* 0x2f14 */ u8 pad2F14[0xac];
	/* 0x2fc0 */ f32 speed_scale;
} hero_t;

extern tickScale_t NtscPalAccelAdjuster;
extern tickScale_t NtscPalSpeedPerSecAdjuster;
extern tickScale_t NtscPalAccelPerSecAdjuster;
typedef struct s4 {
	/* 0x00 */ s32 v;
} s4_t;
extern s4_t SphericalWorld;
typedef struct s5 {
	/* 0x00 */ s32 v;
} s5_t;
extern s5_t g_gameType;
extern s32 GrindPathCnt;
extern grindRail_t *GrindPaths;
extern s32 ZeroVec[2];
extern f32 D_00229C98[] __asm__("GameCamera+0x18");
extern moby_t *CollMobyList[];
extern f32 PlayerWalkSpeedTable[][4];
extern heroAttackTiming_t PlayerAttackDefs[];
extern u8 D_3D41F8[];
extern const f32 D_3D4270[];
extern playerStats_t ST_PlayerStatistics[];
extern gameSettings_t bootSettings;

extern s32 actuator_dbgplaywave(u32, void *);
extern s32 FastDecTimer(s32 *);
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern f32 FastArcTan(f32, f32);
extern f32 FastAddRots(f32, f32);
extern f32 FastSubRots(f32, f32);
extern f32 FastDiffRots(f32, f32);
extern sound_t *sound_GetChannelFromHandle(s16);
extern void GetMobyJointWorld(moby_t *, s32, s128 *);
extern s32 MB_randRangeInt(s32, s32);
extern f32 MB_randRange(f32, f32);
extern f32 MB_randRange2(f32, f32);
extern s32 SolveQuad(f32 *, f32 *, f32, f32, f32);
extern void SetCollDamIn(void *, moby_t *, s32, s128, f32);
extern void DamageSphereAtPos(moby_t *, s128, s32, s32, f32, f32, f32, s32, s32);
extern void CollDamageMobyDirect___dupe2(moby_t *, moby_t *, s32, f32, s128, s128);
extern f32 Delt(f32 *, f32, f32);
extern f32 AccelDelt(f32 *, f32 *, f32, f32, f32, f32);
extern void AccelDelt___dupe2(s128 *, s128 *, f32 *, f32, f32, f32);
extern f32 SubRots(f32, f32, s32);
extern f32 DeltAng(f32, f32, f32 *, s32);
extern f32 AccelDeltAng(f32 *, f32, f32 *, f32, f32, f32, s32);
extern s32 MB_isCrate(moby_t *);
extern void SpawnPart_025(s128 *, s128 *, s32, f32, f32);
extern void *SpawnPart_034(s128 *, s128 *, s32, f32, f32);
extern s32 StepPathNode(path_t *, s32, s32, s32);
extern s32 GetPathPoint(path_t *, s128 *, s32 *, f32 *, f32, s32);
extern s32 NearestPointOnPath(path_t *, s128 *, s128 *, s32 *, f32 *, s32, f32, f32, f32);
extern void sound_Kill(s32);
extern s32 sound_MobyPlay___dupe2(s32, s32, moby_t *, s32);
extern s128 VecLimitLen2(s128, f32);
extern s128 VecLimitLen3(s128, f32);
extern void GetPadFly(hero_t *, axes_t *, f32 *, f32);
extern f32 GetAnimScaledVal(hero_t *, void *, s32);
extern void RotateAroundCG(hero_t *, f32, f32, f32);
extern void SpawnWaterRings(hero_t *, s32, s32);
extern void SpawnWaterWake(hero_t *, s32, s32);
extern void SpawnWaterDrops(hero_t *, s32, s32);
extern void SpawnWaterBubbles(hero_t *, s32, s32, s32);
extern s32 UpdateLedge(hero_t *, s128 *, s128 *, void *);
extern s32 MayaFrameTrigger(hero_t *, f32);
extern void GetIdealThrustFromPad(hero_t *, s32, f32);
extern void GetIdealThrustForWalk(hero_t *);
extern void Turn3D_XYZ(hero_t *, f32, f32, f32);
extern void Turn(hero_t *, s32, f32, f32, f32);
extern void ThrustModeAccel(hero_t *, f32, f32);
extern void ThrustToMotion(hero_t *, f32);
extern void ThrustToMotion___dupe2(hero_t *, s128 *);
extern void WallSloopMotion(hero_t *);
extern void KneeBumpMotion(hero_t *, s32);
extern void JumpTranslation(hero_t *, f32);
extern void JumpThrustGrav(hero_t *);
extern void JumpTurnTrans(hero_t *);
extern void SetAttackRot(hero_t *, f32, f32, f32);
extern void SetBankTwistSway(hero_t *);
extern void ApplyTaper(hero_t *, f32);
extern f32 ZRotDiffSpherical(hero_t *, s128 *, s32);
extern void PlayLoopSound(hero_t *, s32, moby_t *, s32);
extern void Warp(hero_t *, s128 *, s128 *, s32, s32, s32, s32, s32);
extern void EdgeStop(hero_t *, f32, f32, f32);
extern void SpawnLavaDeathParts(hero_t *);
extern void ThrowWrench(hero_t *);
extern void SurfBob(hero_t *);
extern void TransAnim(hero_t *, s32, s32, f32, s32);
extern void AddGravity(f32, hero_t *, s128 *, s128 *);
extern void CancelGravity(hero_t *, s128 *, s128 *);
extern f32 RelativeXYComponent(hero_t *, s128 *);
extern f32 RelativeZComponent(hero_t *, s128 *);
extern void ScaleRelativeZ(hero_t *, s128 *, s128 *, f32);
extern void ScaleRelativeXY(hero_t *, s128 *, s128 *, f32);
extern s32 IsOnHoverBike(hero_t *);
extern void DoBehavior_NonMoving(hero_t *);
extern void DoBehavior_Walk(hero_t *);
extern void DoBehavior_Jump(hero_t *);
extern void DoBehavior_Swing(hero_t *);
extern void DoBehavior_JumpAttack(hero_t *);
extern void DoBehavior_ComboAttack(hero_t *);
extern void DoBehavior_FlailAttack(hero_t *);
extern void DoBehavior_IceCube(hero_t *);
extern void DoBehavior_Swim(hero_t *);
extern gadget_t *GetGadgetDef(s32, s32);
extern s32 CollMobysSphere_Fix(s128 *, s32, moby_t *, f32, void *);
extern s32 MB_isMorph(moby_t *);

/* Returns the smaller of a and b. */
static inline f32 min_f(f32 a, f32 b) { return a > b ? b : a; }
/* Returns the larger of a and b. */
static inline f32 max_f(f32 a, f32 b) { return a < b ? b : a; }
/* The length of v. */
static inline f32 vec_length(s128 v)
{
	s128 saved[2];
	return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Returns the length of v (x, y, z) as a vector register value. */
static inline s128 length_s(s128 v)
{
	s128 saved[2];
	return vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved);
}
/* Returns the distance from b to a as a vector register value. */
static inline s128 distance_q(const s128 *a, const s128 *b)
{
	return length_s(vu0_sub_xyz(*a, *b));
}
/* Returns the length of v in the xy plane. */
static inline f32 vec_length_xy(s128 v)
{
	s128 saved[2];
	return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Returns the dot product of the x, y and z of a and b. */
static inline f32 vec_dot(s128 a, s128 b)
{
	s128 saved[1];
	saved[0] = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), &saved[0]);
	return vu0_read_x(saved[0]);
}

/* Returns the squared distance between a and b. */
static inline f32 vec_distance_sq(s128 a, s128 b)
{
	s128 saved[1];
	saved[0] = vu0_sum_slot_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), &saved[0]);
	return vu0_read_x(saved[0]);
}

/* Stores the vector a in v. */
static inline void vec_copy(s128 *v, s128 a) { *v = a; }
/* Returns a minus b on x, y and z. */
static inline s128 vec_sub(s128 a, s128 b) { return vu0_sub_xyz(a, b); }

/* vu0_set_z and vu0_set_xyz with the new lanes as the first argument: a call that makes them runs before the vector is read. */
static inline s128 vec_set_z(s128 lane, s128 v)
{
	return vu0_set_z(v, lane);
}

/* Returns v with its x, y and z taken from a. */
static inline s128 vec_set_xyz(s128 a, s128 v)
{
	return vu0_set_xyz(v, a);
}

/* Returns v with its w lane set to w. */
static inline s128 vec_set_w(s128 v, f32 w)
{
	return vu0_set_w(v, vu0_w_float(w));
}

/* Returns v with its z lane zeroed. */
static inline s128 set_z(s128 v, s32 z) { return vec_set_z(vu0_const_x(0x00000000), v); }
/* vec_polar(angle, length): (cos, sin, 0, 0) of angle times length. */
static inline s128 polar_q(s128 lanes, f32 length)
{
	f32 pair[4];
	vu0_lanes_xy(lanes, pair);
	return vu0_pack(vu0_pair_floats(pair[1] * length, pair[0] * length), vu0_pair_const(0, 0));
}
#define vec_polar(angle, length) __extension__({ f32 length_ = (length); polar_q(vu0_call_c60(angle, vf15), length_); })

/* Returns a minus b, with the arguments given in the order b, a. */
static inline s128 sub_from(s128 b, s128 a) { return vu0_sub_xyz(a, b); }
/* Solves for the times of motion with acceleration a, speed b and offset c; returns the solver's
   count of roots. */
static inline s32 solve_time(f32 *t0, f32 *t1, f32 a, f32 b, f32 c) { return SolveQuad(t0, t1, a * 0.5f, b, c); }

/* (x, y, 0, 0) from two float words. */
#define vec_const(x, y)                                \
	__extension__({                                    \
		s128 xy_ = vu0_pair_const_q(x, y);            \
		s128 zw_ = vu0_pair_const_q(0, 0);            \
		vu0_join(xy_, zw_);                            \
	})

/* The heading of v in the xy plane. */
static inline f32 vec_angle_xy(s128 v)
{
	return FastArcTan(vec_x(v), vec_y(v));
}

/* The heading from b to a in the xy plane. */
static inline f32 vec_heading(s128 a, s128 b)
{
	return FastArcTan(vec_x(a) - vec_x(b), vec_y(a) - vec_y(b));
}

/* The strength and damping of a joint's spring. */
static inline void set_gains(hero_t *p, s32 joint, f32 strength, f32 damping)
{
	p->joints[joint].strength = strength;
	p->joints[joint].damping = damping;
}

/* Stops the sound in handle when it still plays on moby. */
static inline void stop_sound(s32 *handle, moby_t *moby)
{
	sound_t *sound = sound_GetChannelFromHandle(*handle);
	if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
		sound_Kill(*handle);
		*handle = -1;
	}
}

/* A rate per second squared, a speed or an acceleration, scaled to this frame. */

/* Returns rate times value times step. */
static inline f32 scaled(f32 rate, f32 value, f32 step) { return rate * value * step; }
/* Returns a divided by b. */
static inline f32 ratio(f32 a, f32 b) { return a / b; }

/* Returns whether the hero is in state 1 or 0x1d, or one of two flag bytes is set. */
static inline s32 is_waiting(hero_t *p)
{
	s32 r = p->state == 1 || p->state == 0x1d || p->crouch_throwing != 0 || p->crouch_kept != 0;
	return (u8)r;
}
/* Returns whether a is greater than b. */
static inline s32 more(f32 a, f32 b) { s32 r = a > b; return (u8)r; }
/* Returns whether a is less than b. */
static inline s32 less(f32 a, f32 b) { s32 r = a < b; return (u8)r; }
typedef struct flag {
	/* 0x00 */ u8 f;
} flag_t;
/* Returns whether the hero is below the rail position while the rail switch has run for at most
   0x30 frames. */
static inline s32 is_below_hop(hero_t *p)
{
	flag_t r;
	r.f = 0;
	if (vec_z(p->position.q) < vec_z(p->rail_position.q)) {
		r.f = p->rail_switch_frames < 0x31;
	}
	return r.f;
}
/* Returns whether the hero is below the rail position and less than 1 unit above the ground. */
static inline s32 is_below_rail(hero_t *p)
{
	s32 r = 0;
	if (vec_z(p->position.q) < vu0_lane_z(p->rail_position.q) && p->height_above_ground < 1.0f) {
		r = 1;
	}
	return (u8)r;
}
/* Returns whether the hero is below its tracked lowest height. */
static inline s32 is_below_start(hero_t *p) { s32 r = vu0_lane_z(p->position.q) < p->lowest_height; return (u8)r; }

/* Runs the movement of the hero's current state, directly or through the state's own handler.
   Restarts the timers at 0x378 and 0x37c when the sub-state or the animation changed.
   sparkVel, direction and grip are read before they are set, as on the disc: only their w lane is left. */
GAME_SECTION(DoBehavior) void DoBehavior(hero_t *hero)
{
	moby_t *moby = hero->moby;
	s32 previous_substate = hero->substate;
	f32 length;
	s32 previous_sequence = moby->anim_id;
	s128 to_target;
	s32 vf15;

	switch (hero->state) {
	case 0x99:
		if (hero->previous_state == 0x7e) {
			DoBehavior_IceCube(hero);
			break;
		}
		hero->no_collision_timer = 2;
		if (hero->previous_state == 0x76) {
			hero->methods->f38(hero);
			break;
		}
		if (hero->previous_state == 0x7a) {
			hero->methods->f38(hero);
			break;
		}
		if (hero->previous_state == 0x7b) {
			hero->methods->f38(hero);
			break;
		}
		if (hero->previous_state == 0x68) {
			hero->methods->f38(hero);
			break;
		}
	case 0: case 1: case 3: case 4: case 0x1c: case 0x1d: case 0x1e: case 0x39:
	case 0x6f: case 0x7f: case 0x94: case 0x95: case 0x96: case 0x97:
		DoBehavior_NonMoving(hero);
		break;
	case 0x7e:
		DoBehavior_IceCube(hero);
		break;
	case 0x32: case 0x33: case 0x34:
		DoBehavior_Swim(hero);
		break;
	case 0x75: {
		s32 n = 10 - hero->state_frames / 3;
		SpawnWaterBubbles(hero, n > 8 ? 8 : n, 0, 0);
		hero->velocity = vec_set_z(vu0_const_x(0x00000000), hero->velocity);
		length = vec_length_xy(hero->velocity) * 0.92f;
		hero->velocity = VecLimitLen2(hero->velocity, length);
		KneeBumpMotion(hero, 0);
		break;
	}
	case 0x74:
		SpawnWaterRings(hero, 0xf, 0x1e);
		hero->velocity = vec_set_z(vu0_const_x(0x00000000), hero->velocity);
		length = vec_length_xy(hero->velocity) * 0.92f;
		hero->velocity = VecLimitLen2(hero->velocity, length);
		KneeBumpMotion(hero, 0);
		SurfBob(hero);
		break;
	case 0x6a: case 0x81: {
		f32 speed;
		s128 v;
		vu0_store_x_star(&speed, length_s(hero->f1A0));
		Delt(&speed, 0.0f, scaled(NtscPalAccelPerSecAdjuster.rate, 4.0f, hero->time_scale));
		v = vu0_resize_at(&hero->f1A0, speed);
		hero->f1A0 = v;
		hero->velocity = v;
		if (FastDecTimer(&hero->bubble_timer) == 2) {
			s128 start;
			s128 velocity;
			s128 offset;
			GetMobyJointWorld(hero->moby, 4, &start);
			offset = vec_const(0x3ecccccd, 0);
			offset = vu0_turn_self(offset, hero->moby->basis);
			start = vu0_add_xyz(start, offset);
			velocity = hero->f150.q;
			offset = vu0_resize_at(&offset, scaled(NtscPalSpeedPerSecAdjuster.rate, 1.5f, hero->time_scale));
			velocity = vu0_add_xyz(velocity, offset);
			velocity = vu0_add_z(velocity, vu0_float_x(scaled(NtscPalSpeedPerSecAdjuster.rate, 2.0f, hero->time_scale)));
			SpawnPart_034(&start, &velocity, 0x88a0a0a0, 25200.0f, -1.0f);
			if (hero->state_frames < 0x28) {
				hero->bubble_timer = MB_randRangeInt(2, 5) + hero->state_frames / 5;
			} else if (hero->state_frames >= 0x47) {
				hero->bubble_timer = MB_randRangeInt(10, 20);
			}
		}
		hero->float_vertical_velocity = MIN(hero->float_vertical_velocity, 0.0f);
		Delt(&hero->float_vertical_velocity, -(scaled(NtscPalSpeedPerSecAdjuster.rate, 1.5f, hero->time_scale)), scaled(NtscPalAccelPerSecAdjuster.rate, 1.5f, hero->time_scale));
		hero->velocity = vec_set_z(vu0_load_x(hero->float_vertical_velocity), hero->velocity);
		break;
	}
	case 0x35: case 0x36:
		if (hero->state == 0x36) {
			SpawnWaterRings(hero, 0xf, 0x1e);
		}
		if (hero->f1B4 > scaled(NtscPalSpeedPerSecAdjuster.rate, 1.5f, hero->time_scale)) {
			SpawnWaterDrops(hero, 4, 0xc);
		}
		if (hero->state == 0x35 && hero->f1B4 > NtscPalSpeedPerSecAdjuster.rate * hero->time_scale) {
			SpawnWaterWake(hero, 0, 1);
		}
		if (hero->water_burst_timer != 0) {
			s32 n;
			hero->water_burst_timer--;
			n = hero->water_burst_timer >> 3;
			SpawnWaterBubbles(hero, n > 6 ? 6 : n, 0, 0);
		}
		hero->anim_speed = 0.6f;
		GetIdealThrustFromPad(hero, 0, scaled(NtscPalSpeedPerSecAdjuster.rate, 3.0f, hero->time_scale));
		if (hero->pad->f1D4 == 0) {
			hero->target_speed = MAX(hero->target_speed, scaled(NtscPalSpeedPerSecAdjuster.rate, 3.0f, hero->time_scale) * 0.5f);
		}
		Turn(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.007f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.08f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 5.2359877f, hero->time_scale));
		FastDecTimer(&hero->float_idle_delay);
		if (hero->state == 0x35) {
			if (hero->pad->f1D4 != 0 && hero->float_idle_delay != 0) {
				hero->target_speed = scaled(NtscPalSpeedPerSecAdjuster.rate, 3.0f, hero->time_scale);
			}
			if (ABSF(hero->turn_angle) > 0.7853982f) {
				hero->target_speed = 0.0f;
			}
			ThrustModeAccel(hero, scaled(NtscPalAccelPerSecAdjuster.rate, 4.0f, hero->time_scale), scaled(NtscPalAccelPerSecAdjuster.rate, 5.0f, hero->time_scale));
			hero->velocity = vec_set_xyz(vec_polar(hero->rotation.f[2], hero->speed * GetAnimScaledVal(hero, D_3D41F8, 0x1e) * 5.5f), hero->velocity);
		} else {
			hero->speed = 0.0f;
			qzero_r(&hero->velocity);
		}
		if (hero->state == 0x35 && hero->f64C == 0 && hero->anim_frame > 0.0f && hero->anim_frame < 10.0f) {
			SpawnWaterBubbles(hero, 4, 1, 0);
		}
		ApplyTaper(hero, scaled(NtscPalAccelPerSecAdjuster.rate, 4.2f, hero->time_scale));
		KneeBumpMotion(hero, 0);
		SurfBob(hero);
		break;
	case 2: case 0x72:
		DoBehavior_Walk(hero);
		break;
	case 7: case 9: case 0xa: case 0xb: case 0xc: case 0xd: case 0xe: case 0xf:
	case 0x10: case 0x11: case 0x12: case 0x1b: case 0x38: case 0x67: case 0x69: case 0x70: case 0x83:
		DoBehavior_Jump(hero);
		break;
	case 0x13:
		DoBehavior_ComboAttack(hero);
		break;
	case 0x91:
		DoBehavior_FlailAttack(hero);
		break;
	case 0x92:
		if (hero->respawn_timer != 0) {
			f32 t;
			f32 span = 20.0f;
			if ((t = (hero->respawn_timer - 0x28) / span) >= -0.2f) {
				f32 s = MAX(MIN(t, 1.0f), 0.5f);
				hero->f2E34 = 1;
				hero->f100 = s;
				hero->f104 = s;
				hero->f108 = MAX(MIN(t, 1.0f), 0.9f);
			}
		}
		hero->velocity = *(s128 *)ZeroVec;
		break;
	case 0x22:
		if (bootSettings.fA8[hero->player_index] != 0
			|| (is_waiting(hero)
				&& (hero->f2662 != 0 || hero->is_local == 0))) {
			hero->target_direction = hero->f1970;
			hero->target_yaw = hero->camera_heading;
		} else if (hero->strafe_timer != 0) {
			hero->target_direction = hero->view_camera_basis;
			hero->target_yaw = hero->view_camera_yaw;
		}
		Turn(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.037f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.13f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 12.217304f, hero->time_scale));
		break;
	case 0x7d: { {
		s128 hitPos;
		s128 pos;
		s128 push;
		f32 turn;
		f32 roll;
		s32 n;
		s32 i;
		axes_t axes;
		hero->dash_cooldown = 0x1e;
		PlayLoopSound(hero, 4, hero->moby, 0xd);
		actuator_dbgplaywave(0x16, hero->pad);
		GetIdealThrustFromPad(hero, 0, 1.0f);
		hero->target_speed = scaled(hero->speed_scale * 11.5f, NtscPalSpeedPerSecAdjuster.rate, hero->time_scale);
		GetPadFly(hero, &axes, &hero->smoothed_stick_axes, scaled(NtscPalAccelAdjuster.rate, 0.17f, hero->time_scale));
		turn = scaled(NtscPalSpeedPerSecAdjuster.rate, 1.2217305f, hero->time_scale) * hero->stick_amount * axes.x;
		if (SphericalWorld.v == 0 && hero->state_frames < 0x3c) {
			hero->target_speed = scaled(hero->speed_scale * 30.0f, NtscPalSpeedPerSecAdjuster.rate, hero->time_scale);
		}
		{
			s32 frames = 0x32;
			if (hero->state_frames < frames) {
				turn *= (f32)hero->state_frames / (f32)frames;
			}
		}
		if (hero->stick_amount > 0.2f) {
			Turn3D_XYZ(hero, 0.0f, 0.0f, turn);
		}
		ThrustModeAccel(hero, scaled(hero->speed_scale * 100.0f, NtscPalAccelPerSecAdjuster.rate, hero->time_scale), scaled(hero->speed_scale * 15.0f, NtscPalAccelPerSecAdjuster.rate, hero->time_scale));
		ThrustToMotion(hero, 99999.0f);
		hero->target_yaw = hero->strafe_move_heading = hero->rotation.f[2];
		if (SphericalWorld.v != 0) {
			pos = hero->ground_position;
			AddGravity(-0.17f, hero, &pos, &pos);
			AccelDelt___dupe2(&hero->position.q, &pos, &hero->position_spring_velocity, scaled(NtscPalAccelAdjuster.rate, 0.04f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 7.5f, hero->time_scale));
		} else {
			AccelDelt(&hero->position.f[2], &hero->position_spring_velocity, hero->ground_height + 0.17f, scaled(NtscPalAccelAdjuster.rate, 0.04f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 7.5f, hero->time_scale));
		}
		hitPos = vu0_scale_xyz(hero->f150.q, vu0_const_x(0x40400000));
		hitPos = vu0_add_xyz(hitPos, hero->fF0);
		n = CollMobysSphere_Fix(&hitPos, 0, hero->moby, 0.57f, 0);
		if (n != 0) {
			push = hero->f150.q;
			push = vu0_scale_xyz(push, vu0_const_x(0x40e00000));
			for (i = 0; i < n; i++) {
				if (MB_isCrate(CollMobyList[i]) != 0 || MB_isMorph(CollMobyList[i]) != 0
					|| CollMobyList[i]->class_id == 0x1080 || CollMobyList[i]->class_id == 0x10aa
					|| CollMobyList[i]->class_id == 0x10ad || CollMobyList[i]->class_id == 0x10ae) {
					CollDamageMobyDirect___dupe2(CollMobyList[i], hero->moby, 0x800, 1.0f, hero->position.q, push);
				}
			}
		}
		if (hero->view_mode == 1) {
			hero->f3F4 = 2;
		}
		set_gains(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.017f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale));
		set_gains(hero, 2, scaled(NtscPalAccelAdjuster.rate, 0.025f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale));
		set_gains(hero, 3, scaled(NtscPalAccelAdjuster.rate, 0.03f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.27f, hero->time_scale));
		roll = turn * 27.0f;
		roll = CLAMP(roll, -1.7f, 1.7f);
		hero->joints[0].x = -roll;
		hero->joints[3].z = roll * 0.5f;
		hero->joints[2].z = roll * 0.5f;
		if (g_gameType.v != 1 && hero->player_index < 2) {
			ST_PlayerStatistics[hero->player_index].fC++;
		}
		break;
	}
	}
	case 0x27: case 0x28: case 0x29: case 0x2a: case 0x3e: case 0x3f: {
		s128 point;
		s128 point2;
		s128 toNext;
		s32 hasBoard;
		s32 canLean;
		s32 falling;
		s32 next;
		s32 i;
		f32 step;
		if (hero->state != 0x28 && hero->state != 0x3f && hero->state != 0x29 && hero->state != 0x3e) {
			PlayLoopSound(hero, 0, hero->moby, 0);
		} else {
			stop_sound(&hero->f2D30, hero->moby);
		}
		DamageSphereAtPos(hero->moby, hero->position.q, 0x400000, 0, 1.3f, 1.0f, 1.0f, 1, 0);
		if (hero->state == 0x27 || hero->state == 0x2a) {
			s128 sparkPos;
			s128 sparkVel;
			f32 angle;
			vec_copy(&sparkPos, hero->position.q);
			angle = FastAddRots(hero->rail_yaw, MB_randRange2(0.0f, 0.5235988f));
			vec_copy(&sparkVel, vec_set_xyz(vec_polar(angle, MB_randRange(scaled(NtscPalSpeedPerSecAdjuster.rate, 4.0f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 7.0f, hero->time_scale))), sparkVel));
			vec_copy(&sparkVel, vec_set_z(vu0_float_x(MB_randRange(scaled(NtscPalSpeedPerSecAdjuster.rate, 3.0f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 5.0f, hero->time_scale))), sparkVel));
			vec_copy(&sparkVel, vec_set_w(sparkVel, -(scaled(NtscPalAccelPerSecAdjuster.rate, 30.0f, hero->time_scale))));
			SpawnPart_025(&sparkPos, &sparkVel, 0, -1.0f, 0.0f);
		}
		canLean = 0;
		hasBoard = GetGadgetDef(hero->weapon_id, 0)->f2E != 0;
		if (hero->weapon_id == 0xe) {
			hasBoard = 0;
		}
		if (hasBoard) {
			canLean = hero->f2658 != 0;
		}
		NearestPointOnPath(hero->rail, &hero->position.q, &hero->rail_position.q, &hero->rail_point, &hero->rail_t, hero->rail_loops, 999.0f, 2.0f, 2.5f);
		if (hero->is_switching_rail != 0) {
			NearestPointOnPath(hero->next_rail, &hero->position.q, &hero->next_rail_position, &hero->next_rail_point, &hero->next_rail_t, hero->next_rail_loops, 999.0f, 2.0f, 2.5f);
		}
		falling = 0;
		if (hero->height_above_ground > 1.0699999f && hero->state != 0x28 && hero->state != 0x3f && hero->state != 0x3e && hero->is_switching_rail == 0) {
			falling = hero->f374 >= 0x1f;
		}
		if (falling) {
			hero->rail_falling_frames += hero->time_scale;
		} else {
			hero->rail_falling_frames = 0;
		}
		if (hero->rail_off_frames != 0) {
			hero->rail_off_frames += hero->time_scale;
		}
		if (hero->rail_off_frames != 0 || falling) {
			hero->velocity = hero->f160.q;
			if (hero->state == 0x28 || hero->state == 0x29 || hero->state == 0x3f) {
				JumpThrustGrav(hero);
				break;
			}
			if (less(vec_length_xy(hero->velocity), scaled(NtscPalSpeedPerSecAdjuster.rate, 2.5f, hero->time_scale))) {
				Delt(&hero->speed, scaled(NtscPalSpeedPerSecAdjuster.rate, 4.0f, hero->time_scale), scaled(NtscPalAccelPerSecAdjuster.rate, 40.0f, hero->time_scale));
				hero->velocity = vu0_set_xy(hero->velocity, vec_polar(hero->rail_yaw, hero->speed));
			}
			hero->velocity = vu0_sub_z(hero->velocity, vu0_float_x(scaled(NtscPalAccelPerSecAdjuster.rate, 22.0f, hero->time_scale)));
			break;
		}
		step = hero->rail_speed * (f32)hero->rail_direction;
		if (hero->state == 0x3e) {
			step = hero->rail_hit_speed * (f32)hero->rail_direction;
		}
		GetPathPoint(hero->rail, &point, &hero->rail_point, &hero->rail_t, step, hero->rail_loops);
		if (hero->is_switching_rail != 0) {
			GetPathPoint(hero->next_rail, &point2, &hero->next_rail_point, &hero->next_rail_t, step, hero->next_rail_loops);
		}
		if (hero->f374 >= 0x5b) {
			s128 ahead;
			s128 ahead2;
			s32 index;
			f32 t;
			s32 end;
			f32 distance = hero->f1B0 * 30.0f;
			ahead = hero->position.q;
			index = hero->rail_point;
			t = hero->rail_t;
			end = GetPathPoint(hero->rail, &ahead, &index, &t, distance, hero->rail_loops);
			ahead2 = hero->position.q;
			index = hero->rail_point;
			t = hero->rail_t;
			end |= GetPathPoint(hero->rail, &ahead2, &index, &t, distance + 0.1f, hero->rail_loops);
			if ((end == 0 || hero->rail_loops != 0) && hero->state == 0x27) {
				f32 lean = FastSubRots(hero->rail_yaw, vec_heading(ahead2, ahead)) * 0.47f;
				lean = MIN(lean, 0.7853982f);
				lean = MAX(lean, -0.7853982f);
				set_gains(hero, 0, 0.03f, 0.2f);
				if (hero->f4CC != 0) {
					hero->joints[0].y = -lean;
				} else {
					hero->joints[0].y = lean;
				}
			}
		}
		if (hero->state != 0x28 && hero->state != 0x3f && hero->state != 0x3e && hero->state != 0x29) {
			hero->joints[0].x = FastArcTan(vec_length_xy(hero->f150.q), vu0_lane_z(hero->f150.q));
		}
		if (hasBoard) {
			set_gains(hero, 3, scaled(NtscPalAccelAdjuster.rate, 0.017f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale));
			set_gains(hero, 1, scaled(NtscPalAccelAdjuster.rate, 0.027f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale));
			set_gains(hero, 2, scaled(NtscPalAccelAdjuster.rate, 0.027f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale));
			if (hero->state == 0x3f) {
				hero->joints[2].damping = hero->joints[2].strength = scaled(NtscPalAccelAdjuster.rate, 0.5f, hero->time_scale);
			}
			hero->joints[2].z = FastSubRots(hero->view_camera->f18, hero->rotation.f[2]);
		}
		next = StepPathNode(hero->rail, hero->rail_point, hero->rail_direction, hero->rail_loops);
		toNext = vu0_sub_xyz((next + hero->rail->points)->q, point);
		if (vec_length(toNext) < 0.001f) {
			s32 switched = 0;
			for (i = 0; i < GrindPathCnt; i++) {
				if (GrindPaths[i].f18 == 0) {
					f32 distance = vec_distance_sq(GrindPaths[i].path->points[0].q, (next + hero->rail->points)->q);
					f32 height = vu0_lane_z(hero->position.q) - vu0_lane_z(GrindPaths[i].path->points[0].q);
					if (distance < 0.25f && height < 0.9f) {
						hero->rail = GrindPaths[i].path;
						hero->methods->set_state(hero, 0x27, 1, 0, 1);
						switched = 1;
						break;
					}
				}
			}
			if (!switched && hero->rail_point == next) {
				hero->rail_off_frames = 1;
				break;
			}
		} else {
			hero->rail_yaw = vec_angle_xy(toNext);
			hero->rail_pitch = FastArcTan(vec_length_xy(toNext), vec_z(toNext));
		}
		hero->target_yaw = FastAddRots(hero->rail_yaw, hero->rail_yaw_offset);
		if (hero->state != 0x3f) {
			hero->rail_turn_direction = 0;
		}
		Turn(hero, hero->rail_turn_direction, scaled(NtscPalAccelAdjuster.rate, 0.015f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.15f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 6.2831855f, hero->time_scale));
		if (((hero->state == 0x28 || hero->state == 0x29 || hero->state == 0x3f) && hero->jump_landed_frames == 0) || hero->state == 0x3e) {
			if (hero->rail_jump_targeted != 0) {
				f32 angle = vec_heading(hero->rail_jump_target, hero->position.q);
				if (FastDiffRots(hero->rotation.f[2], angle) < 1.5707964f) {
					hero->target_yaw = angle;
					Turn(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.04f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.2f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 6.2831855f, hero->time_scale));
				}
			}
			if (hero->is_switching_rail != 0 && hero->rail_switch_frames < 0x31) {
				f32 t0;
				f32 t1;
				s128 delta;
				s128 before;
				s128 after;
				s128 rise;
				hero->rail_switch_frames++;
				t1 = ratio(hero->rail_switch_frames, 48.0f);
				t0 = ratio(hero->rail_switch_frames - 1, 48.0f);
				delta = vu0_sub_xyz(point, point2);
				before = vu0_scale_xyz(delta, vu0_float_x(t0));
				after = vu0_scale_xyz(delta, vu0_float_x(t1));
				rise = vu0_sub_xyz(point, hero->rail_position.q);
				hero->position.q = vu0_add_z(hero->position.q, vu0_float_x(vec_z(after) - vec_z(before)));
				delta = vu0_sub_xyz(vu0_add_xyz(point2, after), hero->position.q);
				hero->position.q = vu0_add_z(hero->position.q, vu0_float_x(vec_z(rise)));
				hero->velocity = vu0_copy_x(hero->velocity, delta);
				hero->velocity = vu0_copy_y(hero->velocity, delta);
				if (is_below_hop(hero)) {
					hero->position.q = vu0_max_z(hero->position.q, vu0_float_x(vec_z(hero->rail_position.q)));
				}
			} else {
				s128 delta;
				s128 rise = vu0_sub_xyz(point, hero->rail_position.q);
				hero->velocity = vu0_copy_x(hero->velocity, rise);
				hero->velocity = vu0_copy_y(hero->velocity, rise);
				hero->position.q = vu0_add_z(hero->position.q, vu0_float_x(vec_z(rise)));
				delta = vec_sub(hero->rail_position.q, hero->position.q);
				delta = set_z(delta, 0);
				if (more(vec_length(delta), NtscPalSpeedPerSecAdjuster.rate * hero->time_scale)) {
					delta = vu0_resize_at(&delta, NtscPalSpeedPerSecAdjuster.rate * hero->time_scale);
				}
				hero->position.q = vu0_add_xy(hero->position.q, delta);
			}
			if (hero->state == 0x3e) {
				hero->velocity = vu0_sub_z(hero->velocity, vu0_float_x(scaled(NtscPalAccelPerSecAdjuster.rate, 23.0f, hero->time_scale)));
			} else {
				JumpThrustGrav(hero);
			}
		} else {
			s128 behind;
			s32 index;
			f32 t;
			f32 slope;
			f32 target;
			f32 lean;
			f32 limit;
			f32 gap;
			s128 delta;
			hero->is_switching_rail = 0;
			limit = scaled(NtscPalSpeedPerSecAdjuster.rate, 14.0f, hero->time_scale);
			lean = 0.0f;
			if (hero->stick_amount > 0.2f && canLean) {
				GetIdealThrustFromPad(hero, 0, 1.0f);
				lean = FastSubRots(hero->target_yaw, hero->rail_yaw);
				lean = MIN(lean, 0.7853982f);
				lean = MAX(lean, -0.7853982f);
			}
			AccelDeltAng(&hero->rail_lean, lean, &hero->rail_lean_velocity, scaled(NtscPalAccelAdjuster.rate, 0.015f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale), 0.0f, 0);
			Delt(&hero->rail_base_speed, limit, scaled(NtscPalAccelPerSecAdjuster.rate, 17.0f, hero->time_scale));
			index = hero->rail_point;
			t = hero->rail_t;
			behind = hero->position.q;
			GetPathPoint(hero->rail, &behind, &index, &t, 0.3f, hero->rail_loops);
			slope = FastArcTan(vec_length_xy(vu0_sub_xyz(hero->rail_position.q, behind)), vu0_lane_z(behind) - vu0_lane_z(hero->rail_position.q));
			target = 0.0f;
			if (slope > 0.0f) {
				f32 steep = slope * 1.9098593f;
				target = steep * scaled(NtscPalSpeedPerSecAdjuster.rate, -2.5f, hero->time_scale);
				if (slope > 0.2617994f) {
					hero->rail_slope_state = 0;
				} else if (slope < 0.13962634f && hero->rail_slope_state == 0) {
					hero->rail_slope_state = -1;
				}
			} else {
				f32 steep = -slope * 2.864789f;
				target = steep * scaled(NtscPalSpeedPerSecAdjuster.rate, 8.0f, hero->time_scale);
				if (slope < -0.19198622f) {
					hero->rail_slope_state = 1;
				} else if (slope > -0.12217305f && hero->rail_slope_state == 1) {
					hero->rail_slope_state = -1;
				}
			}
			if (hero->rail_slope_speed < target) {
				Delt(&hero->rail_slope_speed, target, scaled(NtscPalAccelPerSecAdjuster.rate, 9.0f, hero->time_scale));
			} else {
				Delt(&hero->rail_slope_speed, target, scaled(NtscPalAccelPerSecAdjuster.rate, 2.0f, hero->time_scale));
			}
			hero->rail_slope_speed = CLAMP(hero->rail_slope_speed, scaled(NtscPalSpeedPerSecAdjuster.rate, -2.5f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 14.0f, hero->time_scale));
			hero->rail_speed = MAX(hero->rail_base_speed + hero->rail_slope_speed, 0.0f);
			hero->velocity = vu0_sub_xyz(point, hero->rail_position.q);
			delta = vu0_sub_xyz(hero->rail_position.q, hero->position.q);
			{
				f32 speed = scaled(NtscPalSpeedPerSecAdjuster.rate, 7.0f, hero->time_scale);
				to_target = delta;
				gap = -vec_length(to_target);
				AccelDelt(&gap, &hero->rail_snap_step, 0.0f, scaled(NtscPalAccelAdjuster.rate, 0.03f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale), speed);
			}
			length = vec_length(to_target);
			hero->rail_snap_step = MIN(hero->rail_snap_step, length);
			if (hero->rail_snap_step < length) {
				to_target = vu0_resize_copy(vu0_from_quad(delta), hero->rail_snap_step);
			}
			hero->position.q = vu0_add_xyz(hero->position.q, to_target);
			if (is_below_rail(hero)) {
				hero->position.q = vu0_max_z(hero->position.q, vu0_float_x(vu0_lane_z(hero->rail_position.q)));
			}
		}
		if (hero->state == 0x2a && hero->state_frames < 0x14) {
			hitQuery_t query;
			s128 direction;
			s128 from;
			f32 angle = FastAddRots(hero->rail_yaw, MB_randRange2(0.34906584f, 0.61086524f));
			direction = vec_set_xyz(vec_polar(angle, 1.0f), direction);
			SetCollDamIn(&query, hero->moby, 0x800, direction, 1.0f);
			from = hero->position.q;
			from = vu0_add_z(from, vu0_const_x(0x3f19999a));
			CollMobysSphere_Fix(&from, 0x1000, hero->moby, 1.0f, &query);
		}
		break;
	}
	case 0x78:
		hero->target_yaw = hero->f2DC;
		hero->target_speed = scaled(NtscPalSpeedPerSecAdjuster.rate, 5.5f, hero->time_scale);
		JumpTranslation(hero, scaled(NtscPalAccelPerSecAdjuster.rate, 25.0f, hero->time_scale));
		AddGravity(scaled(NtscPalAccelPerSecAdjuster.rate, 18.0f, hero->time_scale), hero, &hero->velocity, &hero->f170);
		break;
	case 6: case 0x2c:
		if (hero->state == 0x2c) {{
			vec_t angles;
			f32 lean = 0.0f;
			if (hero->height_above_ground > 4.0f) {
				lean = 0.43633232f;
			}
			angles.q = hero->rotation.q;
			AccelDeltAng(&angles.f[1], lean, &hero->fC4, scaled(NtscPalAccelAdjuster.rate, 0.02f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 2.6179938f, hero->time_scale), 0);
			AccelDeltAng(&angles.f[0], 0.0f, &hero->fC0, scaled(NtscPalAccelAdjuster.rate, 0.02f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 2.6179938f, hero->time_scale), 0);
			RotateAroundCG(hero, hero->fC0, hero->fC4, 0.0f);
			if (hero->height_above_ground > 1.0f) {
				hero->substate = 1;
			}
		}}
		GetIdealThrustForWalk(hero);
		if (hero->input_lock_timer == 0) {
			JumpTurnTrans(hero);
		}
		SetBankTwistSway(hero);
		AddGravity(hero->fall_gravity, hero, &hero->velocity, &hero->velocity);
		if (RelativeZComponent(hero, &hero->velocity) < -(scaled(NtscPalSpeedPerSecAdjuster.rate, 50.0f, hero->time_scale))) {
			ScaleRelativeZ(hero, &hero->velocity, &hero->velocity, -(scaled(NtscPalSpeedPerSecAdjuster.rate, 50.0f, hero->time_scale)));
		}
		break;
	case 0x76:
		if (hero->substate != 8) {
			hero->item_switch_blocked = 1;
			Delt(&hero->fall_spin_rate_x, hero->fall_spin_target_x, scaled(NtscPalAccelPerSecAdjuster.rate, 8.726646f, hero->time_scale));
			Delt(&hero->fall_spin_rate_y, hero->fall_spin_target_y, scaled(NtscPalAccelPerSecAdjuster.rate, 8.726646f, hero->time_scale));
			RotateAroundCG(hero, hero->fall_spin_rate_x, hero->fall_spin_rate_y, 0.0f);
			length = vec_length_xy(hero->velocity) * 0.9f;
			hero->velocity = VecLimitLen2(hero->velocity, length);
			AddGravity(hero->fall_gravity, hero, &hero->velocity, &hero->velocity);
			if (RelativeZComponent(hero, &hero->velocity) < -(scaled(NtscPalSpeedPerSecAdjuster.rate, 50.0f, hero->time_scale))) {
				ScaleRelativeZ(hero, &hero->velocity, &hero->velocity, -(scaled(NtscPalSpeedPerSecAdjuster.rate, 50.0f, hero->time_scale)));
			}
		}
		break;
	case 0x16: case 0x90: {
		f32 speed = RelativeXYComponent(hero, &hero->velocity);
		f32 drop = scaled(NtscPalAccelPerSecAdjuster.rate, 4.0f, hero->time_scale);
		if (hero->airborne_frames == 0 && hero->state_frames >= 0xb) {
			drop = scaled(NtscPalAccelPerSecAdjuster.rate, 10.0f, hero->time_scale);
		}
		speed -= drop;
		speed = MAX(speed, 0.0f);
		if (hero->f437 != 0) {
			EdgeStop(hero, 3.7f, 0.0f, 0.35f);
		}
		ScaleRelativeXY(hero, &hero->velocity, &hero->velocity, speed);
		AddGravity(0.004f, hero, &hero->velocity, &hero->velocity);
		break;
	}
	case 0x8e:
		hero->velocity = 0;
		break;
	case 0x64: {
		s128 center;
		f32 distance;
		f32 limit;
		s32 n;
		s32 i;
		{
			s128 from = hero->position.q;
			to_target = vu0_sub_xyz(hero->scripted_walk_target.q, from);
		}
		hero->target_yaw = vec_angle_xy(to_target);
		if (SphericalWorld.v != 0) {
			distance = vec_length(to_target);
		} else {
			distance = vec_length_xy(to_target);
		}
		if (distance > 0.3f) {
			if (SphericalWorld.v != 0) {
				limit = PlayerWalkSpeedTable[0][3] * hero->speed_scale;
				hero->stick_amount = 1.0f;
				hero->target_direction = hero->scripted_walk_direction;
				hero->target_speed = distance;
				if (distance < limit) {
					hero->target_speed = scaled(PlayerWalkSpeedTable[0][2] * hero->speed_scale, NtscPalSpeedPerSecAdjuster.rate, hero->time_scale);
				} else {
					hero->target_speed = scaled(PlayerWalkSpeedTable[1][2] * hero->speed_scale, NtscPalSpeedPerSecAdjuster.rate, hero->time_scale);
				}
			} else {
				hero->stick_amount = 1.0f;
				hero->target_yaw = vec_angle_xy(to_target);
				limit = PlayerWalkSpeedTable[0][3] * hero->speed_scale;
				hero->target_speed = distance;
				if (distance < limit) {
					hero->target_speed = scaled(PlayerWalkSpeedTable[0][2] * hero->speed_scale, NtscPalSpeedPerSecAdjuster.rate, hero->time_scale);
				} else {
					hero->target_speed = scaled(PlayerWalkSpeedTable[1][2] * hero->speed_scale, NtscPalSpeedPerSecAdjuster.rate, hero->time_scale);
				}
			}
		} else {
			if (SphericalWorld.v != 0) {
				hero->stick_amount = 1.0f;
				hero->target_direction = hero->scripted_walk_direction;
			} else {
				hero->target_yaw = vu0_lane_w(hero->scripted_walk_target.q);
				hero->stick_amount = 1.0f;
			}
			hero->target_speed = 0.0f;
		}
		Turn(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.03f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 7.8539815f, hero->time_scale));
		SetBankTwistSway(hero);
		ThrustModeAccel(hero, scaled(NtscPalAccelPerSecAdjuster.rate, 37.0f, hero->time_scale), scaled(NtscPalAccelPerSecAdjuster.rate, 30.0f, hero->time_scale));
		if (SphericalWorld.v != 0) {
			ThrustToMotion___dupe2(hero, &hero->target_direction);
		} else {
			ThrustToMotion(hero, 99999.0f);
		}
		KneeBumpMotion(hero, 0);
		if (hero->airborne_frames != 0) {
			AddGravity(scaled(NtscPalAccelPerSecAdjuster.rate, 25.0f, hero->time_scale), hero, &hero->velocity, &hero->f150.q);
			WallSloopMotion(hero);
		} else {
			AddGravity(scaled(NtscPalAccelPerSecAdjuster.rate, 54.0f, hero->time_scale), hero, &hero->velocity, &hero->velocity);
		}
		center = hero->fF0;
		n = CollMobysSphere_Fix(&center, 0, hero->moby, hero->radius + 0.2f, 0);
		for (i = 0; i < n; i++) {
			moby_t *hit = CollMobyList[i];
			if (hit != 0 && hit->class_id == 0xcb) {
				CollDamageMobyDirect___dupe2(hit, hero->moby, 0x800, 100.0f, hero->fF0, *(s128 *)ZeroVec);
			}
		}
		break;
	}
	case 0x65:
		{
			s128 pos = hero->position.q;
			if (vec_dot(vu0_sub_xyz(hero->scripted_walk_target.q, pos), hero->f1A0) < 0.0f) {
				qzero_r(&hero->f1A0);
			}
		}
		qzero_r(&hero->velocity);
		ApplyTaper(hero, scaled(NtscPalAccelPerSecAdjuster.rate, 27.0f, hero->time_scale));
		KneeBumpMotion(hero, 0);
		if (hero->airborne_frames != 0) {
			AddGravity(scaled(NtscPalAccelPerSecAdjuster.rate, 25.0f, hero->time_scale), hero, &hero->velocity, &hero->f150.q);
			WallSloopMotion(hero);
		} else {
			AddGravity(scaled(NtscPalAccelPerSecAdjuster.rate, 54.0f, hero->time_scale), hero, &hero->velocity, &hero->velocity);
		}
		break;
	case 0x66: {
		s128 pos;
		s128 away;
		s128 next;
		s32 i;
		qzero_r(&hero->velocity);
		if (hero->teleport_pending == 0) {
			break;
		}
		if (hero->teleport_delay_frames > 0) {
			if (hero->state_frames == 1) {
				sound_MobyPlay___dupe2(0, 0, hero->moby, 0x10c3);
			}
			if (g_gameType.v == 1) {
				hero->hit_immunity_timer = 2;
			}
			Delt(&hero->f100, 0.0f, scaled(NtscPalSpeedPerSecAdjuster.rate, 8.0f, hero->time_scale));
			Delt(&hero->f104, 0.0f, scaled(NtscPalSpeedPerSecAdjuster.rate, 8.0f, hero->time_scale));
			Delt(&hero->f108, 2.0f, scaled(NtscPalSpeedPerSecAdjuster.rate, 8.0f, hero->time_scale));
			hero->f2E34 = 1;
			hero->teleport_delay_frames--;
		}
		if (hero->teleport_pending == 0) {
			break;
		}
		if (hero->teleport_delay_frames != 0) {
			break;
		}
		hero->f100 = 0.0f;
		hero->f104 = 0.0f;
		pos = vu0_sub_xyz(hero->scripted_walk_target.q, hero->moby->position);
		vec_copy(&pos, vec_set_z(vu0_const_x(0x00000000), pos));
		next = vu0_resize_copy(pos, 0.3f);
		away = next;
		pos = vu0_add_xyz(pos, hero->teleport_destination->position);
		pos = vu0_add_z(pos, vu0_const_x(0x3e4ccccd));
		if (CollMobysSphere_Fix(&pos, 1, hero->teleport_destination, 0.5f, 0) != 0) {
			for (i = 0; i < 8; i++) {
				next = vu0_add_xyz(pos, away);
				pos = next;
				if (CollMobysSphere_Fix(&pos, 1, hero->teleport_destination, 0.5f, 0) == 0) {
					break;
				}
			}
		}
		hero->teleport_pending = 0;
		Warp(hero, &pos, &hero->teleport_destination->fF0, 0, 1, 1, 0, 1);
		sound_MobyPlay___dupe2(1, 0, hero->moby, 0x10c3);
		if (g_gameType.v == 1) {
			hero->hit_immunity_timer = 0x3c;
		}
		break;
	}
	case 0x8c: case 0x8d:
		EdgeStop(hero, 3.7f, 0.0f, 0.35f);
		hero->target_speed = 0.0f;
		ThrustModeAccel(hero, scaled(NtscPalAccelPerSecAdjuster.rate, 17.7f, hero->time_scale), scaled(NtscPalAccelPerSecAdjuster.rate, 17.7f, hero->time_scale));
		qzero_r(&hero->velocity);
		ApplyTaper(hero, scaled(NtscPalAccelPerSecAdjuster.rate, 17.7f, hero->time_scale));
		if (hero->airborne_frames != 0) {
			AddGravity(scaled(NtscPalAccelPerSecAdjuster.rate, 22.0f, hero->time_scale), hero, &hero->velocity, &hero->f160.q);
			WallSloopMotion(hero);
		} else {
			AddGravity(scaled(NtscPalAccelPerSecAdjuster.rate, 54.0f, hero->time_scale), hero, &hero->velocity, &hero->velocity);
		}
		if (hero->gadget_target != 0) {
			hero->target_yaw = vec_heading(hero->gadget_target->position, moby->position);
			Turn(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.02f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.15f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 6.2831855f, hero->time_scale));
		}
		break;
	case 0x23:
		EdgeStop(hero, 3.7f, 0.0f, 0.35f);
		hero->target_speed = 0.0f;
		ThrustModeAccel(hero, scaled(NtscPalAccelPerSecAdjuster.rate, 17.7f, hero->time_scale), scaled(NtscPalAccelPerSecAdjuster.rate, 17.7f, hero->time_scale));
		qzero_r(&hero->velocity);
		ApplyTaper(hero, scaled(NtscPalAccelPerSecAdjuster.rate, 17.7f, hero->time_scale));
		if (hero->airborne_frames != 0) {
			AddGravity(scaled(NtscPalAccelPerSecAdjuster.rate, 22.0f, hero->time_scale), hero, &hero->velocity, &hero->f160.q);
			WallSloopMotion(hero);
		} else {
			AddGravity(scaled(NtscPalAccelPerSecAdjuster.rate, 54.0f, hero->time_scale), hero, &hero->velocity, &hero->velocity);
		}
		if (hero->grapple_target != 0) {
			hero->target_yaw = vec_heading(hero->grapple_target->position, moby->position);
			Turn(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.02f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.15f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 6.2831855f, hero->time_scale));
		}
		break;
	case 0x24: {
		s128 target;
		s128 grip;
		f32 t0;
		f32 t1;
		f32 angle;
		f32 gap;
		f32 reach;
		target = hero->grapple_target->position;
		hero->grapple_distance = vec_length(vu0_sub_xyz(hero->position.q, target));
		hero->grapple_arrive_frames = 60.0f;
		if (hero->grapple_pull_speed > 0.0f) {
			hero->grapple_arrive_frames = hero->grapple_distance / hero->f1B0;
		}
		if (hero->substate == 0) {
			Delt(&hero->grapple_pull_speed, scaled(NtscPalSpeedPerSecAdjuster.rate, 27.0f, hero->time_scale), scaled(NtscPalAccelPerSecAdjuster.rate, 80.0f, hero->time_scale));
			angle = vec_heading(hero->grapple_target->position, moby->position);
			if (hero->f360 != 0 && FastDiffRots(hero->rotation.f[2], angle) > 1.5707964f) {
				angle = FastAddRots(angle, 3.1415927f);
			}
			hero->target_yaw = angle;
			Turn(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.03f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.15f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 7.330383f, hero->time_scale));
		} else if (hero->substate == 1) {
			Delt(&hero->grapple_pull_speed, 0.0f, scaled(NtscPalAccelPerSecAdjuster.rate, 42.0f, hero->time_scale));
		}
		reach = hero->grapple_distance;
		gap = reach - 1.9f;
		reach = hero->grapple_pull_speed;
		if (solve_time(&t0, &t1, -(scaled(NtscPalAccelPerSecAdjuster.rate, 42.0f, hero->time_scale)), reach, -gap) > 0 && t0 > 0.0f) {
			hero->grapple_arrive_frames = t0;
			hero->substate = 1;
		}
		hero->platform_turn_block_timer = 3;
		if (hero->grapple_arrive_frames < 20.0f) {
			hero->grapple_arriving = 1;
		}
		if (hero->grapple_arriving != 0) {
			DeltAng(0.0f, scaled(NtscPalSpeedPerSecAdjuster.rate, 3.8397243f, hero->time_scale), &hero->rotation.f[1], 0);
		} else {
			DeltAng(FastAddRots(-FastArcTan(vec_length_xy(vu0_sub_xyz(hero->position.q, target)), vu0_lane_z(target) - vu0_lane_z(hero->position.q)), 1.5707964f),
						  scaled(NtscPalSpeedPerSecAdjuster.rate, 6.4577184f, hero->time_scale), &hero->rotation.f[1], 0);
		}
		angle = FastAddRots(hero->rotation.f[2], -1.5707964f);
		grip = vec_set_xyz(vec_polar(angle, -0.57f), grip);
		grip = vu0_add_xyz(grip, hero->position.q);
		hero->velocity = vu0_resize_copy(vu0_sub_xyz(hero->grapple_target->position, grip), hero->grapple_pull_speed);
		if (hero->grapple_arrive_frames < 30.0f) {
			hero->velocity = vu0_sub_z(hero->velocity, vu0_float_x(scaled(NtscPalAccelPerSecAdjuster.rate, 29.0f, hero->time_scale) * (30.0f - hero->grapple_arrive_frames)));
		}
		break;
	}
	case 0x25: {
		s128 target;
		s128 delta;
		Delt(&hero->pull_rope_length, hero->pull_rope_target_length, scaled(NtscPalSpeedPerSecAdjuster.rate, 10.0f, hero->time_scale));
		vec_copy(&hero->velocity, hero->f150.q);
		hero->velocity = vu0_scale_xyz(hero->velocity, vu0_const_x(0x3f666666));
		hero->velocity = vu0_sub_z(hero->velocity, vu0_float_x(scaled(NtscPalAccelPerSecAdjuster.rate, 15.0f, hero->time_scale)));
		target = hero->grapple_target->position;
		vu0_store_x_star(&hero->grapple_distance, distance_q(&hero->position.q, &target));
		delta = vu0_add_xyz(hero->position.q, hero->velocity);
		delta = vu0_sub_xyz(delta, target);
		delta = vu0_resize_at(&delta, hero->pull_rope_length);
		hero->velocity = vu0_sub_xyz(vu0_add_xyz(target, delta), hero->position.q);
		break;
	}
	case 0x2b:
		DoBehavior_Swing(hero);
		break;
	case 0x14:
		DoBehavior_JumpAttack(hero);
		break;
	case 0x15: case 0x85: {
		s32 hit;
		hero->target_speed = 0.0f;
		if (hero->f64C != 0 || hero->anim_frame < (f32)PlayerAttackDefs[hero->attack_index].end_frame) {
			hero->f2309 = 2;
		}
		hit = 0;
		if ((hero->previous_state == 1 && hero->previous_state_frames >= 0x15) || hero->crouch_throwing != 0) {
			hit = 1;
		}
		if (!hit) {
			if (hero->has_input != 0 || hero->f1834 != 0) {
				f32 turn;
				f32 turnBack;
				s32 near = 0;
				if (hero->gravity_mode != 0) {
					turn = ZRotDiffSpherical(hero, &hero->input_direction, 0);
					turnBack = ZRotDiffSpherical(hero, &hero->input_direction, 1);
				} else {
					turn = FastSubRots(hero->input_yaw, hero->rotation.f[2]);
					turnBack = SubRots(hero->input_yaw, hero->rotation.f[2], 1);
				}
				if (turnBack < 4.363323f) {
					near = 1;
				}
				if (turn > 0.0f) {
					hero->anim_speed = 1.0f / (turnBack + 1.0f);
				}
				hero->target_yaw = hero->input_yaw;
				hero->target_direction = hero->input_direction;
				if (near) {
					Turn(hero, 1, scaled(NtscPalAccelAdjuster.rate, 0.057f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.2f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 16.929693f, hero->time_scale));
				} else {
					Turn(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.057f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.2f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 16.929693f, hero->time_scale));
				}
			} else {
				s32 aim = 1;
				if (hero->state == 0x85 && hero->state_frames >= 0xc) {
					aim = 0;
				} else if (hero->f64C == 0 && hero->anim_frame > 6.0f) {
					aim = 0;
				}
				if (aim && hero->state == 0x15) {
					SetAttackRot(hero, 14.0f, 0.5235988f, 0.7853982f);
				}
			}
		}
		if ((hero->f64C == 0 || hero->crouch_throwing != 0) && hero->moby->anim_id == 0x2d) {
			f32 frame = 33.0f;
			if (hero->crouch_throwing != 0) {
				frame = 32.0f;
			}
			if (MayaFrameTrigger(hero, frame) != 0 && hero->state == 0x15) {
				ThrowWrench(hero);
			}
		}
		ThrustModeAccel(hero, scaled(NtscPalAccelPerSecAdjuster.rate, 37.0f, hero->time_scale), scaled(NtscPalAccelPerSecAdjuster.rate, 28.0f, hero->time_scale));
		ThrustToMotion(hero, 99999.0f);
		if (hero->airborne_frames != 0) {
			AddGravity(scaled(NtscPalAccelPerSecAdjuster.rate, 25.0f, hero->time_scale), hero, &hero->velocity, &hero->f170);
		} else {
			AddGravity(scaled(NtscPalAccelPerSecAdjuster.rate, 54.0f, hero->time_scale), hero, &hero->velocity, &hero->velocity);
		}
		break;
	}
	case 0x17: case 0x18:
		hero->target_direction = vu0_sub_xyz(hero->ledge_edge, hero->f1DA0);
		hero->target_yaw = vec_angle_xy(hero->target_direction);
		Turn(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.04f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.2f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 6.2831855f, hero->time_scale));
		if (hero->gravity_mode != 2) {
			DeltAng(0.0f, scaled(NtscPalSpeedPerSecAdjuster.rate, 4.712389f, hero->time_scale), &hero->rotation.f[1], 0);
		}
		hero->velocity = sub_from(hero->position.q, hero->f1DA0);
		hero->velocity = VecLimitLen3(hero->velocity, scaled(NtscPalSpeedPerSecAdjuster.rate, 4.0f, hero->time_scale));
		Delt(&hero->ledge_start_height, vu0_lane_z(hero->position.q), scaled(NtscPalSpeedPerSecAdjuster.rate, 3.0f, hero->time_scale));
		break;
	case 0x19: case 0x1a: { {
		s128 side;
		s128 pos;
		s128 along;
		ledgeHit_t hit;
		s128 way;
		hero->target_direction = vu0_sub_xyz(hero->ledge_edge, hero->f1DA0);
		hero->target_yaw = vec_angle_xy(hero->target_direction);
		Turn(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.02f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.2f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 4.712389f, hero->time_scale));
		way = sub_from(hero->f1DA0, hero->ledge_edge);
		along = vu0_copy(way);
		qzero_r(&hero->velocity);
		if (hero->state == 0x19) {
			side = vu0_cross_xyz(hero->down, along, hero->down);
		} else {
			side = vu0_cross_xyz(way, hero->down, way);
		}
		side = vu0_resize_line(side, 0.2f);
		pos = vu0_add_xyz(hero->position.q, side);
		if (UpdateLedge(hero, &hero->position.q, &hero->rotation.q, 0) == 0) {
			break;
		}
		if (UpdateLedge(hero, &pos, &hero->rotation.q, &hit) == 0) {
			break;
		}
		hero->velocity = sub_from(hero->position.q, hit.f0);
		hero->velocity = vu0_resize_at(&hero->velocity, D_3D4270[(s32)hero->anim_frame] * 1.5f);
		break;
	}
	}
	case 0x79:
		Delt(&hero->speed, 0.0f, scaled(NtscPalAccelPerSecAdjuster.rate, 24.0f, hero->time_scale));
		if (SphericalWorld.v != 0) {
			hero->velocity = vu0_resize_at(&hero->push_back_direction, hero->speed);
			if (hero->height_above_ground > 0.0f) {
				AddGravity(scaled(NtscPalAccelPerSecAdjuster.rate, 25.0f, hero->time_scale), hero, &hero->velocity, &hero->f170);
			} else {
				ScaleRelativeZ(hero, &hero->velocity, &hero->velocity, 0.0f);
			}
			hero->target_direction = vu0_scale_xyz(hero->push_back_direction, vu0_const_x(0xbf800000));
		} else {
			hero->velocity = vu0_set_xy(hero->velocity, vec_polar(hero->push_back_yaw, hero->speed));
			if (hero->height_above_ground > 0.0f) {
				hero->velocity = vec_set_z(vu0_float_x(vu0_lane_z(hero->f160.q) - scaled(NtscPalAccelPerSecAdjuster.rate, 25.0f, hero->time_scale)), hero->velocity);
			} else {
				hero->velocity = vec_set_z(vu0_const_x(0x00000000), hero->velocity);
			}
			hero->target_yaw = FastAddRots(hero->push_back_yaw, 3.1415927f);
		}
		Turn(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.05f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.2f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 16.929693f, hero->time_scale));
		break;
	case 0x8f: {
		f32 heading;
		f32 lean;
		GetIdealThrustFromPad(hero, 0, scaled(NtscPalSpeedPerSecAdjuster.rate, 8.0f, hero->time_scale));
		heading = hero->target_yaw;
		hero->target_yaw = D_00229C98[0];
		Turn(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.008f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 4.363323f, hero->time_scale));
		hero->target_yaw = heading;
		JumpTranslation(hero, scaled(NtscPalAccelPerSecAdjuster.rate, 15.0f, hero->time_scale));
		lean = hero->turn_angle * 0.7f;
		lean = MIN(lean, 1.2f);
		lean = MAX(lean, -1.2f);
		set_gains(hero, 0, 0.017f, 0.33f);
		set_gains(hero, 1, 0.015f, 0.25f);
		set_gains(hero, 2, 0.015f, 0.25f);
		set_gains(hero, 3, 0.008f, 0.25f);
		hero->joints[0].x = CLAMP(-lean * 0.52f, -0.28f, 0.28f);
		hero->joints[1].z = lean * 0.58f;
		hero->joints[2].x = lean * -0.28f;
		hero->joints[3].z = CLAMP(lean * 1.2f, -0.6f, 0.6f);
		hero->joints[3].x = ABSF(lean) * 0.16f;
		hero->joints[0].y = FastAddRots(hero->joints[0].y, -0.12217305f);
		if (hero->stick_amount > 0.1f) {
			f32 angle = FastSubRots(hero->target_yaw, hero->rotation.f[2]);
			f32 amount = hero->stick_amount * 0.61086524f;
			hero->joints[0].x = -FastSin(angle) * amount;
			hero->joints[0].y = FastAddRots(hero->joints[0].y, FastCos(angle) * amount);
			hero->joints[0].x = CLAMP(hero->joints[0].x, -0.47123888f, 0.47123888f);
			hero->joints[0].y = CLAMP(hero->joints[0].y, -0.47123888f, 0.47123888f);
		}
		AddGravity(scaled(NtscPalAccelPerSecAdjuster.rate, 70.0f, hero->time_scale), hero, &hero->velocity, &hero->velocity);
		if (RelativeZComponent(hero, &hero->velocity) < -(scaled(NtscPalSpeedPerSecAdjuster.rate, 11.0f, hero->time_scale))) {
			ScaleRelativeZ(hero, &hero->velocity, &hero->velocity, -(scaled(NtscPalSpeedPerSecAdjuster.rate, 11.0f, hero->time_scale)));
		}
		break;
	}
	case 8: {
		f32 rise;
		f32 speed;
		f32 scale;
		stop_sound(&hero->f2D3C, hero->moby);
		PlayLoopSound(hero, 4, hero->moby, 0xd);
		scale = 0.72f;
		speed = scaled(NtscPalSpeedPerSecAdjuster.rate, 5.0f, hero->time_scale);
		if (hero->f2E1C != 0.0f) {
			scale = hero->f2E1C;
		}
		rise = RelativeZComponent(hero, &hero->velocity);
		GetIdealThrustFromPad(hero, 0, speed);
		Turn(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.025f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 12.566371f, hero->time_scale));
		ThrustModeAccel(hero, scaled(NtscPalAccelPerSecAdjuster.rate, 15.0f, hero->time_scale), scaled(NtscPalAccelPerSecAdjuster.rate, 7.0f, hero->time_scale));
		ThrustToMotion(hero, 99999.0f);
		SetBankTwistSway(hero);
		CancelGravity(hero, &hero->velocity, &hero->velocity);
		AccelDelt(&rise, &hero->glide_spring_velocity, -speed * scale, scaled(NtscPalAccelAdjuster.rate, 0.025f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.3f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 17.0f, hero->time_scale));
		AddGravity(-rise, hero, &hero->velocity, &hero->velocity);
		if (is_below_start(hero)) {
			Delt(&hero->lowest_height, vu0_lane_z(hero->position.q), scaled(NtscPalSpeedPerSecAdjuster.rate, 4.0f, hero->time_scale));
		}
		break;
	}
	case 0x68:
		qzero_r(&hero->velocity);
		if (hero->f2E4 - vu0_lane_z(hero->position.q) > (f32)hero->f1F70 * 0.5f) {
			CancelGravity(hero, &hero->velocity, &hero->velocity);
			AddGravity(scaled(NtscPalSpeedPerSecAdjuster.rate, 0.25f, hero->time_scale), hero, &hero->velocity, &hero->velocity);
			hero->velocity = vec_set_z(vu0_float_x(-(scaled(NtscPalSpeedPerSecAdjuster.rate, 0.25f, hero->time_scale))), hero->velocity);
		} else {
			CancelGravity(hero, &hero->velocity, &hero->velocity);
			AddGravity(NtscPalSpeedPerSecAdjuster.rate * hero->time_scale, hero, &hero->velocity, &hero->velocity);
			hero->velocity = vec_set_z(vu0_float_x(-(NtscPalSpeedPerSecAdjuster.rate * hero->time_scale)), hero->velocity);
		}
		break;
	case 0x7a:
		qzero_r(&hero->velocity);
		CancelGravity(hero, &hero->velocity, &hero->velocity);
		AddGravity(NtscPalSpeedPerSecAdjuster.rate * hero->time_scale, hero, &hero->velocity, &hero->velocity);
		break;
	case 0x7b:
		SpawnLavaDeathParts(hero);
		qzero_r(&hero->velocity);
		CancelGravity(hero, &hero->velocity, &hero->velocity);
		AddGravity(NtscPalSpeedPerSecAdjuster.rate * hero->time_scale, hero, &hero->velocity, &hero->velocity);
		break;
	case 0x31:
		if (IsOnHoverBike(hero) != 0 && (hero->anim_flags & 2) != 0) {
			TransAnim(hero, 0x24, 0, 10.0f, 0);
		}
		break;
	case 0x37:
		if (hero->moby->anim_id == 0x1b) {
			Turn(hero, 0, scaled(NtscPalAccelAdjuster.rate, 0.137f, hero->time_scale), scaled(NtscPalAccelAdjuster.rate, 0.25f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 12.217304f, hero->time_scale));
		} else {
			Turn(hero, 0, NtscPalAccelAdjuster.rate * hero->time_scale, scaled(NtscPalAccelAdjuster.rate, 0.1f, hero->time_scale), scaled(NtscPalSpeedPerSecAdjuster.rate, 24.434608f, hero->time_scale));
		}
		break;
	case 0x62: case 0x63:
		qzero_r(&hero->velocity);
		break;
	}
	if (previous_substate != hero->substate) {
		hero->f378 = 0;
	}
	if (previous_sequence != moby->anim_id) {
		hero->f37C = 0;
	}
}
