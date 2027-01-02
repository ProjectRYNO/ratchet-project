// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6 -ffast-math -Wa,-mips4
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/00534D70.c and include/vu0.h.
 * Local types, symbols and sections.
 * See ../drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
static inline s128 pextlw_asm(u64 a, u64 b)
{
	s128 r;
	__asm__("pextlw %0, %z1, %z2" : "=r"(r) : "rJ"(a), "rJ"(b));
	return r;
}

static inline s128 pcpyld_asm(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pcpyld %0, %z1, %z2" : "=r"(r) : "rJ"(hi), "rJ"(lo));
	return r;
}
static inline f32 vec_x(s128 v)
{
	f32 r;
	__asm__("mtc1 %1, %0" : "=f"(r) : "r"(v));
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
static inline s128 vu0_scale(s128 a, s128 b)
{
	s128 result;
	__asm__("vmulx.xyzw %0, %1, %2x" : "=j"(result) : "j"(a), "j"(b));
	return result;
}
static inline s128 vu0_sub_y_w(s128 v, s128 a, s128 b)
{
	__asm__("vsuby.w %0, %1, %2y" : "+j"(v) : "j"(a), "j"(b));
	return v;
}
static inline s128 vu0_clear(void)
{
	s128 result;
	__asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(result));
	return result;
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
static inline s128 vu0_sum_scheduled_xyz(s128 v, s128 weight)
{
	__asm__("vadday.x ACC, %0, %0y" : "+j"(v));
	__asm__("vmaddz.x %0, %0, %1z" : "+j"(weight) : "j"(v));
	return weight;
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
#define vu0_pair_const_q(lo_word, hi_word)                               \
	__extension__({                                                      \
		s128 pair_;                                                     \
		s32 hi_, lo_;                                                    \
		__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1"            \
				: "=r"(hi_), "=r"(lo_), "=r"(pair_)                      \
				: "i"(hi_word), "i"(lo_word));                           \
		pair_;                                                           \
	})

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
#define vu0_sum_acc(v, weight, acc)                                          \
	__extension__({                                                          \
		s128 sum_, v_ = (v), weight_ = (weight);                            \
		__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_));              \
		__asm__("vmaddz.x %0, %1, %2z"                                       \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc));             \
		sum_;                                                                \
	})

static inline s128 vu0_spin_back(s128 v, s128 q)
{
	s128 t;
	s32 acc;
	__asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q), "j"(v));
	__asm__("vmsubaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v), "j"(q));
	__asm__("vopmsub.xyz %0, %2, %3" : "=j"(t), "+l"(acc) : "j"(v), "j"(q));
	__asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q), "j"(t));
	__asm__("vmaddaw.xyz ACC, %1, $vf0w" : "+l"(acc) : "j"(v));
	__asm__("vopmsub.xyz %0, %1, %2" : "+j"(v) : "j"(t), "j"(q), "l"(acc));
	return v;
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
#define vu0_sin_cos(angle, pair, vf15) vu0_lanes_xy(vu0_call_c60(angle, vf15), pair)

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
typedef struct hero hero_t;
typedef struct typeL {
	/* 0x00 */ u8 f0;
} typeL_t;
typedef struct typeH {
	/* 0x00 */ char (*f0)[0x80];
} typeH_t;
typedef struct typeI {
	/* 0x00 */ s32 f0;
} typeI_t;
typedef struct typeJ {
	/* 0x00 */ f32 f0;
} typeJ_t;
typedef struct moby moby_t;
typedef union vec {
	/* 0x00 */ s128 q;
	/* 0x00 */ f32 f[4];
} vec_t;
typedef struct heroMethods {
	/* 0x00 */ u8 pad0[0x3c];
	/* 0x3c */ s32 (*set_state)(hero_t *, s32, s32, s32, s32);
	/* 0x40 */ u8 pad40[0xc];
	/* 0x4c */ s32 (*get_player_index)(hero_t *);
	/* 0x50 */ s32 (*f50)(hero_t *);
} heroMethods_t;
typedef struct typeAnim {
	/* 0x00 */ u8 pad0[0x74];
	/* 0x74 */ s32 f74;
} typeAnim_t;
struct moby {
	/* 0x00 */ u8 pad0[0x23];
	/* 0x23 */ u8 alpha;
	/* 0x24 */ typeAnim_t *class_data;
	/* 0x28 */ u8 pad28[0xc];
	/* 0x34 */ u16 mode_flags;
	/* 0x36 */ u8 pad36[6];
	/* 0x3c */ u8 f3C;
	/* 0x3d */ u8 pad3D[7];
	/* 0x44 */ f32 anim_frame;
	/* 0x48 */ s32 f48;
	/* 0x4c */ u8 pad4C[8];
	/* 0x54 */ u8 anim_id;
	/* 0x55 */ u8 anim_flags;
	/* 0x56 */ u8 pad56[0x66];
	/* 0xbc */ s16 class_id;
	/* 0xbe */ u8 fBE;
};
typedef struct heroPad {
	/* 0x00 */ u8 pad0[0x1a0];
	/* 0x1a0 */ s32 held_buttons;
	/* 0x1a4 */ s32 pressed_buttons;
	/* 0x1a8 */ u8 pad1A8[0x18];
	/* 0x1c0 */ s32 f1C0;
	/* 0x1c4 */ s32 f1C4;
	/* 0x1c8 */ u8 pad1C8[0xc];
	/* 0x1d4 */ s32 f1D4;
} heroPad_t;
typedef struct heroGadgetSlot {
	/* 0x00 */ moby_t *moby;
	/* 0x04 */ moby_t *second_moby;
	/* 0x08 */ u8 pad8[8];
	/* 0x10 */ s32 button_mask;
	/* 0x14 */ u8 pad14[5];
	/* 0x19 */ s8 f19;
	/* 0x1a */ u8 f1A;
	/* 0x1b */ u8 pad1B;
	/* 0x1c */ u8 f1C;
	/* 0x1d */ u8 pad1D[7];
	/* 0x24 */ s32 f24;
	/* 0x28 */ s32 item_id;
	/* 0x2c */ u8 pad2C[0x24];
} heroGadgetSlot_t;
typedef struct type5 {
	/* 0x00 */ s32 f0;
	/* 0x04 */ s32 f4;
	/* 0x08 */ f32 f8;
	/* 0x0c */ s32 fC;
} type5_t;
typedef struct heroAttackTiming {
	/* 0x00 */ s32 anim;
	/* 0x04 */ s32 f4;
	/* 0x08 */ s32 f8;
	/* 0x0c */ s32 fC;
	/* 0x10 */ s32 f10;
	/* 0x14 */ s32 chain_start_frame;
	/* 0x18 */ s32 f18;
	/* 0x1c */ s32 f1C[4];
} heroAttackTiming_t;
typedef struct respawnPoint {
	/* 0x00 */ s128 position;
	/* 0x10 */ s128 rotation;
} respawnPoint_t;
typedef struct type8 {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ f32 f18;
} type8_t;
typedef struct type9Target {
	/* 0x00 */ u8 pad0[0x44];
	/* 0x44 */ f32 f44;
} type9Target_t;

typedef struct type9 {
	/* 0x00 */ s32 pad0;
	/* 0x04 */ type9Target_t *f4;
} type9_t;



typedef struct typeA {
	/* 0x00 */ s32 f0;
	/* 0x04 */ u8 pad4[0x18];
} typeA_t;
typedef struct typeB {
	/* 0x00 */ u8 pad0[0xc];
	/* 0x0c */ f32 fC;
	/* 0x10 */ u8 pad10[8];
	/* 0x18 */ f32 f18;
} typeB_t;
typedef struct typeC {
	/* 0x00 */ u8 pad0[0xa8];
	/* 0xa8 */ u8 fA8[0x100];
} typeC_t;
typedef struct typeD {
	/* 0x00 */ u8 pad0[0x30];
	/* 0x30 */ s16 f30;
} typeD_t;
typedef struct typeE {
	/* 0x00 */ u8 pad0[0x24];
	/* 0x24 */ s8 f24;
} typeE_t;
typedef struct typeF {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ s32 f18;
} typeF_t;
typedef struct typeG {
	/* 0x00 */ u8 pad0[0x11];
	/* 0x11 */ u8 f11;
} typeG_t;

struct hero {
	/* 0x00 */ u8 pad0[0x14];
	/* 0x14 */ heroMethods_t *methods;
	/* 0x18 */ u8 pad18[0x8];
	/* 0x20 */ s128 f20;
	/* 0x30 */ u8 pad30[0x10];
	/* 0x40 */ s128 f40;
	/* 0x50 */ u8 pad50[0x50];
	/* 0xa0 */ vec_t position;
	/* 0xb0 */ vec_t rotation;
	/* 0xc0 */ u8 padC0[0x30];
	/* 0xf0 */ s128 fF0;
	/* 0x100 */ u8 pad100[0x30];
	/* 0x130 */ vec_t velocity;
	/* 0x140 */ u8 pad140[0x10];
	/* 0x150 */ vec_t f150;
	/* 0x160 */ u8 pad160[0x40];
	/* 0x1a0 */ s128 f1A0;
	/* 0x1b0 */ f32 speed;
	/* 0x1b4 */ f32 f1B4;
	/* 0x1b8 */ u8 pad1B8[0x60];
	/* 0x218 */ f32 wall_distance;
	/* 0x21c */ u8 pad21C[0xa];
	/* 0x226 */ u8 f226;
	/* 0x227 */ u8 pad227[0xa5];
	/* 0x2cc */ f32 ground_distance;
	/* 0x2d0 */ u8 pad2D0[0x14];
	/* 0x2e4 */ f32 f2E4;
	/* 0x2e8 */ s32 f2E8;
	/* 0x2ec */ s32 f2EC;
	/* 0x2f0 */ s32 f2F0;
	/* 0x2f4 */ u8 pad2F4[0x4];
	/* 0x2f8 */ s16 f2F8;
	/* 0x2fa */ s16 f2FA;
	/* 0x2fc */ s16 f2FC;
	/* 0x2fe */ s16 airborne_frames;
	/* 0x300 */ u8 pad300[0x70];
	/* 0x370 */ s32 state_frames;
	/* 0x374 */ u8 pad374[0x4];
	/* 0x378 */ s32 f378;
	/* 0x37c */ s32 f37C;
	/* 0x380 */ u8 pad380[0x8];
	/* 0x388 */ s16 ledge_grab_cooldown;
	/* 0x38a */ s16 f38A;
	/* 0x38c */ u8 pad38C[0x10];
	/* 0x39c */ s16 f39C;
	/* 0x39e */ u8 pad39E[0x14];
	/* 0x3b2 */ s16 respawn_timer;
	/* 0x3b4 */ u8 pad3B4[0x6];
	/* 0x3ba */ s16 input_lock_timer;
	/* 0x3bc */ s16 f3BC;
	/* 0x3be */ u8 pad3BE[0x2];
	/* 0x3c0 */ s16 airborne_stuck_frames;
	/* 0x3c2 */ u8 pad3C2[0x2];
	/* 0x3c4 */ s16 f3C4;
	/* 0x3c6 */ u8 pad3C6[0x4];
	/* 0x3ca */ s16 idle_event_cooldown;
	/* 0x3cc */ u8 pad3CC[0x10];
	/* 0x3dc */ s16 f3DC;
	/* 0x3de */ u8 pad3DE[0x1a];
	/* 0x3f8 */ s16 f3F8;
	/* 0x3fa */ u8 pad3FA[0x2];
	/* 0x3fc */ s16 f3FC;
	/* 0x3fe */ s16 f3FE;
	/* 0x400 */ u8 pad400[0x32];
	/* 0x432 */ u8 f432;
	/* 0x433 */ u8 pad433[0x2];
	/* 0x435 */ u8 death_surface;
	/* 0x436 */ u8 pad436[0x2];
	/* 0x438 */ u8 f438;
	/* 0x439 */ u8 pad439[0x2];
	/* 0x43b */ u8 footstep_surface;
	/* 0x43c */ u8 pad43C[0x4];
	/* 0x440 */ vec_t rail_position;
	/* 0x450 */ u8 pad450[0x30];
	/* 0x480 */ s128 next_rail_position;
	/* 0x490 */ s128 rail_jump_target;
	/* 0x4a0 */ s32 rail;
	/* 0x4a4 */ s32 rail_point;
	/* 0x4a8 */ f32 rail_t;
	/* 0x4ac */ s32 rail_found;
	/* 0x4b0 */ s32 rail_off_frames;
	/* 0x4b4 */ u8 pad4B4[0x8];
	/* 0x4bc */ f32 rail_yaw;
	/* 0x4c0 */ f32 rail_pitch;
	/* 0x4c4 */ s32 rail_loops;
	/* 0x4c8 */ f32 rail_yaw_offset;
	/* 0x4cc */ u8 pad4CC[0x4];
	/* 0x4d0 */ s32 is_switching_rail;
	/* 0x4d4 */ s32 next_rail;
	/* 0x4d8 */ s32 next_rail_point;
	/* 0x4dc */ f32 next_rail_t;
	/* 0x4e0 */ s32 next_rail_loops;
	/* 0x4e4 */ u8 pad4E4[0x4];
	/* 0x4e8 */ s32 rail_switch_frames;
	/* 0x4ec */ u8 pad4EC[0xc];
	/* 0x4f8 */ s32 f4F8;
	/* 0x4fc */ s16 f4FC;
	/* 0x4fe */ s16 rail_hit_pending;
	/* 0x500 */ s32 rail_jump_queued;
	/* 0x504 */ s32 rail_jump_targeted;
	/* 0x508 */ f32 f508;
	/* 0x50c */ u8 pad50C[0x2c];
	/* 0x538 */ s32 rail_falling_frames;
	/* 0x53c */ s16 rail_turn_direction;
	/* 0x53e */ u8 pad53E[0x2e];
	/* 0x56c */ s32 f56C;
	/* 0x570 */ u8 pad570[0x84];
	/* 0x5f4 */ s16 strafe_timer;
	/* 0x5f6 */ s8 strafe_anim_enabled;
	/* 0x5f7 */ u8 strafe_side;
	/* 0x5f8 */ u8 pad5F8[0x48];
	/* 0x640 */ f32 anim_speed;
	/* 0x644 */ u8 pad644[0x4];
	/* 0x648 */ s32 anim_flags;
	/* 0x64c */ s32 f64C;
	/* 0x650 */ u8 pad650[0x8];
	/* 0x658 */ f32 anim_frame;
	/* 0x65c */ u8 pad65C[0x36c];
	/* 0x9c8 */ f32 f9C8;
	/* 0x9cc */ u8 pad9CC[0xa8];
	/* 0xa74 */ f32 fA74;
	/* 0xa78 */ f32 fA78;
	/* 0xa7c */ u8 padA7C[0xd04];
	/* 0x1780 */ f32 target_speed;
	/* 0x1784 */ f32 move_speed;
	/* 0x1788 */ u8 pad1788[0x18];
	/* 0x17a0 */ f32 stick_angle;
	/* 0x17a4 */ u8 pad17A4[0x4];
	/* 0x17a8 */ f32 turn_angle;
	/* 0x17ac */ u8 pad17AC[0xa0];
	/* 0x184c */ s16 attack_index;
	/* 0x184e */ u8 pad184E[0x2];
	/* 0x1850 */ f32 leap_falling;
	/* 0x1854 */ u8 pad1854[0x11c];
	/* 0x1970 */ u8 camera_axes[0x10];
	/* 0x1980 */ u8 pad1980[0x160];
	/* 0x1ae0 */ s32 view_mode;
	/* 0x1ae4 */ u8 pad1AE4[0x18];
	/* 0x1afc */ f32 camera_height;
	/* 0x1b00 */ u8 pad1B00[0x110];
	/* 0x1c10 */ vec_t scripted_walk_target;
	/* 0x1c20 */ u8 pad1C20[0x10];
	/* 0x1c30 */ s32 scripted_walk_kind;
	/* 0x1c34 */ s32 teleport_pending;
	/* 0x1c38 */ u8 pad1C38[0x10];
	/* 0x1c48 */ s32 float_idle_delay;
	/* 0x1c4c */ u8 pad1C4C[0x42];
	/* 0x1c8e */ u8 walk_keep_gait;
	/* 0x1c8f */ u8 pad1C8F[0x1];
	/* 0x1c90 */ s32 walk_heading_held;
	/* 0x1c94 */ u8 pad1C94[0xc];
	/* 0x1ca0 */ s32 jump_curve_start_frame;
	/* 0x1ca4 */ s32 jump_curve_end_frame;
	/* 0x1ca8 */ f32 jump_curve_start_anim_frame;
	/* 0x1cac */ u8 pad1CAC[0x4];
	/* 0x1cb0 */ s32 jump_curve_anim_end_frame;
	/* 0x1cb4 */ u8 pad1CB4[0x58];
	/* 0x1d0c */ u8 jump_landed_frames;
	/* 0x1d0d */ u8 jump_curve_active;
	/* 0x1d0e */ u8 jump_falling;
	/* 0x1d0f */ u8 jump_blocks_air_moves;
	/* 0x1d10 */ u8 pad1D10[0x8];
	/* 0x1d18 */ f32 jump_height;
	/* 0x1d1c */ s16 takeoff_frames;
	/* 0x1d1e */ s16 jump_frames_to_land;
	/* 0x1d20 */ u8 pad1D20[0x18];
	/* 0x1d38 */ f32 jump_rise_anim_frame;
	/* 0x1d3c */ f32 jump_land_anim_frame;
	/* 0x1d40 */ f32 jump_recover_anim_frame;
	/* 0x1d44 */ u8 pad1D44[0x34];
	/* 0x1d78 */ f32 jump_height_min;
	/* 0x1d7c */ f32 jump_height_max;
	/* 0x1d80 */ f32 jump_fall_height;
	/* 0x1d84 */ f32 jump_anim_rate_scale;
	/* 0x1d88 */ u8 pad1D88[0x2];
	/* 0x1d8a */ s16 jump_max_frames;
	/* 0x1d8c */ u8 pad1D8C[0x4];
	/* 0x1d90 */ f32 jump_gravity;
	/* 0x1d94 */ u8 pad1D94[0x2];
	/* 0x1d96 */ s16 jump_glide_delay_frames;
	/* 0x1d98 */ u8 pad1D98[0x2];
	/* 0x1d9a */ s16 jump_fall_min_frames;
	/* 0x1d9c */ u8 pad1D9C[0x2];
	/* 0x1d9e */ u8 f1D9E;
	/* 0x1d9f */ u8 jump_can_double;
	/* 0x1da0 */ u8 pad1DA0[0x28];
	/* 0x1dc8 */ s32 ledge_found;
	/* 0x1dcc */ u8 pad1DCC[0x38];
	/* 0x1e04 */ s32 f1E04;
	/* 0x1e08 */ u8 pad1E08[0x58];
	/* 0x1e60 */ s128 push_velocity;
	/* 0x1e70 */ u8 pad1E70[0x10];
	/* 0x1e80 */ f32 fall_gravity;
	/* 0x1e84 */ f32 coast_deceleration;
	/* 0x1e88 */ u8 pad1E88[0x18];
	/* 0x1ea0 */ f32 grapple_pull_speed;
	/* 0x1ea4 */ u8 pad1EA4[0x8];
	/* 0x1eac */ f32 grapple_arrive_frames;
	/* 0x1eb0 */ u8 pad1EB0[0x60];
	/* 0x1f10 */ moby_t *gadget_target;
	/* 0x1f14 */ u8 pad1F14[0x8];
	/* 0x1f1c */ s32 f1F1C;
	/* 0x1f20 */ u8 pad1F20[0x50];
	/* 0x1f70 */ s32 f1F70;
	/* 0x1f74 */ u8 pad1F74[0x37c];
	/* 0x22f0 */ heroGadgetSlot_t gadgets[6];
	/* 0x24d0 */ u8 pad24D0[0xf4];
	/* 0x25c4 */ f32 time_scale;
	/* 0x25c8 */ u8 pad25C8[0x4];
	/* 0x25cc */ u32 state;
	/* 0x25d0 */ s32 sub_state;
	/* 0x25d4 */ s32 state_type;
	/* 0x25d8 */ s32 previous_state;
	/* 0x25dc */ s32 previous_state_type;
	/* 0x25e0 */ u8 pad25E0[0x78];
	/* 0x2658 */ u8 f2658;
	/* 0x2659 */ u8 pad2659[0x1];
	/* 0x265a */ u8 is_firing;
	/* 0x265b */ u8 pad265B[0x1];
	/* 0x265c */ s32 f265C;
	/* 0x2660 */ u8 weapon_lowered;
	/* 0x2661 */ u8 is_wading;
	/* 0x2662 */ u8 f2662;
	/* 0x2663 */ s8 weapons_disabled;
	/* 0x2664 */ u8 item_switch_blocked;
	/* 0x2665 */ u8 pad2665[0x1];
	/* 0x2666 */ u8 wrench_forced;
	/* 0x2667 */ u8 death_anim_done;
	/* 0x2668 */ u8 pad2668[0x4];
	/* 0x266c */ u8 stowed_for_hook;
	/* 0x266d */ u8 is_local;
	/* 0x266e */ u8 f266E;
	/* 0x266f */ u8 pad266F[0x39];
	/* 0x26a8 */ s32 saved_offhand_item;
	/* 0x26ac */ u8 pad26AC[0x14];
	/* 0x26c0 */ s32 offhand_restore_requested;
	/* 0x26c4 */ u8 pad26C4[0x60c];
	/* 0x2cd0 */ s128 view_camera_position;
	/* 0x2ce0 */ u8 pad2CE0[0x8];
	/* 0x2ce8 */ f32 view_camera_yaw;
	/* 0x2cec */ u8 pad2CEC[0x8c];
	/* 0x2d78 */ type5_t f2D78[5];
	/* 0x2dc8 */ u8 pad2DC8[0x8];
	/* 0x2dd0 */ s32 idle_event_index;
	/* 0x2dd4 */ s32 fire_anim_id;
	/* 0x2dd8 */ s32 anim_layer_item_id;
	/* 0x2ddc */ s32 f2DDC;
	/* 0x2de0 */ u8 pad2DE0[0x10];
	/* 0x2df0 */ s32 f2DF0;
	/* 0x2df4 */ u8 pad2DF4[0x14];
	/* 0x2e08 */ f32 stick_magnitude;
	/* 0x2e0c */ u8 pad2E0C[0x8];
	/* 0x2e14 */ f32 f2E14;
	/* 0x2e18 */ u8 pad2E18[0x8];
	/* 0x2e20 */ f32 health;
	/* 0x2e24 */ u8 pad2E24[0x8];
	/* 0x2e2c */ s16 f2E2C;
	/* 0x2e2e */ u8 pad2E2E[0x13];
	/* 0x2e41 */ s8 f2E41;
	/* 0x2e42 */ u8 pad2E42[0x8b];
	/* 0x2ecd */ u8 crouched;
	/* 0x2ece */ u8 crouch_throwing;
	/* 0x2ecf */ u8 pad2ECF[0x1];
	/* 0x2ed0 */ u8 crouch_kept;
	/* 0x2ed1 */ u8 pad2ED1[0x4];
	/* 0x2ed5 */ s8 attacker_team;
	/* 0x2ed6 */ u8 pad2ED6[0x2];
	/* 0x2ed8 */ s32 f2ED8;
	/* 0x2edc */ u8 pad2EDC[0x4];
	/* 0x2ee0 */ s32 f2EE0;
	/* 0x2ee4 */ u8 pad2EE4[0x4];
	/* 0x2ee8 */ s32 carried_moby;
	/* 0x2eec */ u8 pad2EEC[0x4];
	/* 0x2ef0 */ moby_t *moby;
	/* 0x2ef4 */ u8 pad2EF4[0x8];
	/* 0x2efc */ type8_t *view_camera;
	/* 0x2f00 */ heroPad_t *pad;
	/* 0x2f04 */ u8 pad2F04[0xc];
	/* 0x2f10 */ s32 player_index;
	/* 0x2f14 */ s32 team;
	/* 0x2f18 */ u8 pad2F18[0x10];
	/* 0x2f28 */ type9_t *net_player;
	/* 0x2f2c */ u8 pad2F2C[0x44];
	/* 0x2f70 */ s128 spawn_position;
	/* 0x2f80 */ s128 spawn_rotation;
	/* 0x2f90 */ u8 pad2F90[0xc];
	/* 0x2f9c */ s32 crouch_delay;
	/* 0x2fa0 */ u8 pad2FA0[0x20];
	/* 0x2fc0 */ f32 speed_scale;
	/* 0x2fc4 */ u8 pad2FC4[0x7];
	/* 0x2fcb */ s8 pushed;
	/* 0x2fcc */ u8 pad2FCC[0x201];
	/* 0x31cd */ u8 packet_number;
	/* 0x31ce */ u8 pad31CE[0x12];
	/* 0x31e0 */ moby_t *f31E0;
};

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
/* The placement of this inline determines where GCC spills the hoisted vector of ones. */
static inline s128 ones_here(void)
{
	s128 v;
	__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(v));
	return v;
}

#define vu0_join(xy, zw)                                                 \
	__extension__({                                                      \
		s128 v_;                                                        \
		__asm__("pcpyld %0, %1, %2" : "=r"(v_) : "r"(zw), "r"(xy));      \
		v_;                                                              \
	})

#define vu0_lit_x(value)                                       \
	__extension__({                                            \
		s128 x_;                                              \
		__asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value))); \
		x_;                                                    \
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
#define vu0_c60_apart(angle, vf15)                                           \
	__extension__({                                                          \
		s128 word_;                                                         \
		s128 lanes_;                                                        \
		__asm__("mfc1 %0, %1" : "=r"(word_) : "f"(angle));                   \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(word_) : "vf15");    \
		__asm__("vcallms 0xc60\n\tqmfc2.i %0, $vf15"                         \
				: "=r"(lanes_) : "h"(vf15) : "vf15", "lo");            \
		lanes_;                                                              \
	})

static inline s128 vu0_sqrt(s128 sum, s128 *saved)
{
	s128 root;
	s32 q;
	saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
}
static inline s128 vu0_quad_xy(f32 x, f32 y)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %4, %3" : "=r"(a), "=r"(b), "=r"(pair) : "r"(x), "r"(y));
	return pair;
}

extern typeI_t g_gameType;
extern s32 g_gameRules, Level, gameModeTimer, SphericalWorld, SphericalCageMatch, mf_activeMissionIndex, mf_missionStatus, mf_deathsInMission, gameMode;
extern s32 D_00354694[] __asm__("g_GameControllerData+0x64");
extern u8 D_21DE3C;
extern f32 HeroDeathHeight;
extern typeJ_t NtscPalSpeedPerSecAdjuster, NtscPalAccelPerSecAdjuster;
extern typeE_t *g_NW_GameOptions;
extern char D_220D48[], D_220D58[], D_003392F8[][0x80];
extern s32 D_220BC0[2];
extern s32 D_220BC4;
extern u8 MB_SelectRespawnNode[], MB_ValidateRespawnNode[];
extern typeA_t tri_mode[];
extern heroAttackTiming_t PlayerAttackDefs[];
extern typeB_t PlayerWalkSpeedTable;
extern typeC_t bootSettings;
extern typeF_t TheGame;
extern typeG_t D_1711A8;
extern hero_t *g_Hero[];
extern moby_t *coll_hit_moby[] __asm__("CollOutput+0x18");
extern s8 ScreenColorEffect[];

s32 sprintf(char *, const char *, ...);
void srand(s32);
s32 CollLine_Fix(s128 *, s128 *, s32, s32, s32);
s32 CollSphere_Fix(s128 *, f32, s32, s32);
void FadeToBlack(s32, s32);
s32 FastDecTimer(void *);
s32 FastDecTimer___dupe2(s16 *);
f32 FastAddRots(f32, f32);
f32 FastSubRots(f32, f32);
f32 FastDiffRots(f32, f32);
void FPSCam_Reset(void *, s128 *, f32, f32);
void Help_QueueMessageOnce(s32, s32, s32);
char *msg_string(s32);
respawnPoint_t *MF_GetBestSpawnPoint(void *);
void *MobyGetInterface___dupe2(s32, s32, s32);
s32 MB_randRangeInt(s32, s32);
f32 MB_randRot(void);
void MB_transAnim(void *, s32, s32, f32);
f32 MB_getJumpPeak(s128, s128, s32, f32);
f32 MB_computeLobVelocity(s128, s128, s32, f32, f32);
f32 Delt(f32 *, f32, f32);
moby_t *MB_getTargetVars(void *);
s32 MB_MayaFrameTrigger(void *, f32);
s32 MB_NumValidRespawnNodes(s32);
s32 Pad_NonLaggedBits(heroPad_t *);
s32 PadRingBitsOn(s32, s32, void *, heroPad_t *);
s32 Pad_MappedPad(s32, s32);
s32 GetPathPoint(s32, s128 *, s32 *, f32 *, f32, s32);
s32 NearestPointOnPath(s32, void *, void *, void *, void *, s32, f32, f32, f32);
s32 GUI_GetPlayerScreenMode(s32);
void GUI_NoInput(s32, s32);
s32 GUI_GetState(s32);
void GUI_PrintPrompt(s32, char *);
void GUI_PrintTimer(s32, char *, s32);
void GUI_RadarSelect(s32, s32, void *, void *, s32, s32);
void GUI_RadarSetSelectInstructions(s32, char *);
void GUI_RadarSetSelectPrompt(s32, char *);
void GUI_CancelRadarSelect(s32);
s32 GUI_IsRadarSelectActive(s32);
s32 GUI_IsRadarNodeSelected(s32);
void GuiMain_PlaySound(s32);
void HudInfo_SetPromptLerp(s32, f32);
s128 VecLimitLen3(s128, f32);
hero_t *GB_GetLocalHeroFromSlot(s32);
s32 CoreIdle(void *, s32);
void DecHitPoints(void *, f32);
void PlayJumpLandSound(void *);
void PlayFootStep(void *, s32, s32, s32, s32);
void KillLoopingSounds(void *);
void ScaleAnim(void *, f32, f32, f32, f32);
void SpawnWaterSplash(void *, s32, s32, s32);
s32 CheckWall(void *, f32 *, f32, f32);
s32 UpdateLedge(void *, void *, void *, s32);
s32 CheckGrindAtPos(void *, s128, s32 *, void *, s32 *, s32 *, s32 *, s32, s32, s32);
s32 HandGadgetID(void *);
void EndFiringAnim(void *);
s32 FUN_005185d0(void *, s32);
void Death(void *, s32);
void Resurrect(void *);
void DeIceMe(void *);
s32 OutsideStrafeDirTolerance(void *, f32);
s32 MayaFrameTrigger(void *, f32);
void GetIdealThrustFromPad(void *, s32, f32);
void ScaleMotion(void *, f32);
s32 PlaySound(void *, s32, s32);
void KillSoundByID(void *, s32);
void Warp(void *, void *, void *, s32, s32, s32, s32, s32);
void ThrowWrench(void *);
s32 GetSnapJumpSnapWindow(void *);
s32 GetSnapJumpDir(void *);
s32 JumpOrSnapJumpCheck(void *, s32, s32);
void UpdateWalkAnim(void *);
s32 GetSpecialIdle(void *, s32 *);
void JumpLandTransitions(void *);
s32 CrouchJumpTransitions(void *);
s32 CheckFloorOkAhead(void *);
s32 IdleCycleFiringTransition(void *);
void HandleLockon(void *);
void DropFlag(void *, s32);
void PlayBackpackIdle(void *);
void TransAnim(void *, s32, s32, f32, s32);
void SnapAnim(void *, s32, s32);
f32 PredictLand(void *, f32, f32, f32);
void SetDust(void *, s32, s32, s32, s32, f32, f32);
f32 RelativeZComponent(void *, void *);
void ScaleRelativeZ(void *, void *, void *, f32);
void GetJumpPeak(void *, void *, void *, s32 *, f32);
void QueueRespawnHelpMess(void *);
void CheckForSquattingYourAss(void *);
void LookmodeTransition(void *);
s32 GadgetTransitions(void *);
s32 SwimSurfTransition(void *);
s32 UnderwaterTransitions(void *);
typeD_t *GetGadgetDef(s32, s32);

typeH_t D_220D40 GAME_GP_DATA = { D_003392F8 };

/* Returns 1 when the hero is not in state 0x9b and the object at +0x2f28 has something at +4;
   probably whether he is riding. */
static inline s64 riding(hero_t *hero)
{
	s64 r = 0;
	if (hero != NULL && hero->state != 0x9b && hero->net_player != NULL) {
		{ s32 b = hero->net_player->f4 != NULL; r = b; }
	}
	return r & 0xff;
}

/* Returns 1 in states 1 and 0x1d or when either of the flags at +0x2ece and +0x2ed0 is set. */
static inline s64 strafing(hero_t *hero)
{
	s64 r = 0;
	if (hero->state == 1 || hero->state == 0x1d || hero->crouch_throwing != 0 || hero->crouch_kept != 0) {
		r = 1;
	}
	return r & 0xff;
}

/* Returns 1 when pos is under the level's death height, the hero is more than 2 units above
   ground and none of a few excluded states is active. */
static inline s64 below_floor(hero_t *hero, s128 pos)
{
	s64 r = 0;
	if (vec_z(pos) < HeroDeathHeight && hero->ground_distance > 2.0f && hero->f266E == 0 && hero->state != 0x76 && hero->state != 0x99 && hero->state != 0x7e && hero->state != 0x7a) {
		{ s32 b = hero->state != 0x31; r = b; }
	}
	return r & 0xff;
}

/* Returns 1 when both flags at +0x265a and +0x2658 are set and the hero's animation is the one
   stored at +0x2dd4. */
static inline s32 firing(hero_t *hero)
{
	s32 r = 0;
	if (hero->is_firing != 0 && hero->f2658 != 0) {
		{ s32 b = hero->moby->anim_id == hero->fire_anim_id; r = b; }
	}
	return r;
}

/* Returns x times k. */
static inline f32 times(f32 x, f32 k)
{
	return x * k;
}

/* Returns the length of the x and y parts of v. */
static inline f32 len_xy(s128 v)
{
	s128 saved[2];
	return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Returns the length of the x, y and z parts of v. */
static inline f32 len_xyz(s128 v)
{
	s128 saved[2];
	s32 acc;
	s128 one = ones_here();
	return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), one, acc), saved));
}

/* Returns the distance between two points in x, y and z. */
static inline f32 dist_xyz(s128 *p, s128 *q)
{
	s128 saved[5];
	s128 b = *q;
	s128 one = ones_here();
	s128 v = vu0_sub_xyz(*p, b);
	return vu0_read_x(vu0_sqrt(vu0_sum_scheduled_xyz(vu0_mul(v, v), one), saved));
}

/* Returns v with its z raised to at least the x of low. */
static inline s128 max_z(s128 v, s128 low)
{
	__asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(low));
	return v;
}

/* A row of three floats and a zero. */
static inline s128 row(f32 x, f32 y, f32 z)
{
	s128 zw = vu0_z_and_zero(z);
	s128 xy = vu0_quad_floats(x, y);
	return vu0_join(xy, zw);
}

/* v turned by the angles around y and z, into out. */
static inline void turn_yz(s128 *out, s128 v, f32 y, f32 z)
{
	vec_t ang;
	f32 cs[2];
	s128 m[3];
	vec_t *a = &ang;
	s32 vf15;
	f32 s0, c0, s1, c1, s2, c2;
	ang.q = 0;
	ang.f[1] = y;
	ang.f[2] = z;
	vu0_sin_cos(a->f[0], cs, vf15);
	s0 = cs[0];
	c0 = cs[1];
	vu0_sin_cos(a->f[1], cs, vf15);
	s1 = cs[0];
	c1 = cs[1];
	vu0_sin_cos(a->f[2], cs, vf15);
	s2 = cs[0];
	c2 = cs[1];
	m[0] = row(c1 * c2, c1 * s2, -s1);
	m[1] = row(c2 * (s0 * s1) - c0 * s2, c0 * c2 + s0 * s1 * s2, c1 * s0);
	m[2] = row(c0 * s1 * c2 + s0 * s2, -c2 * s0 + c0 * s1 * s2, c0 * c1);
	*out = v;
	*out = vu0_turn(*out, m);
}

/* Returns v with the x and y of d added. */
static inline s128 add_xy(s128 v, s128 d)
{
	__asm__("vadd.xy %0, %0, %1" : "+j"(v) : "j"(d));
	return v;
}

/* Returns a minus b in x, y and z. */
static inline s128 between(s128 b, s128 a)
{
	return vu0_sub_xyz(a, b);
}

/* Moves the point p by distance r in the direction angle in the xy plane. */
static inline void add_polar(s128 *point, f32 angle, f32 distance)
{
	f32 cs[2];
	s32 vf15;
	s128 q = vu0_call_c60(angle, vf15);
	cs[0] = vec_x(q);
	cs[1] = vec_x(__builtin_prot3w(q));
	*point = add_xy(*point, pcpyld_asm(0, vu0_quad_xy(cs[1] * distance, cs[0] * distance)));
}

/* Returns 1 when the hero moved less than three quarters as far as the velocity asked, or a
   collision probe reports a hit. */
static inline s32 blocked(hero_t *hero)
{
	s32 r = 0;
	f32 moved = len_xyz(hero->f150.q);
	if (moved < len_xyz(hero->velocity.q) * 0.75f || CheckWall(hero, NULL, 1.0f, 1.25f) != 0) {
		r = 1;
	}
	return r & 0xff;
}

/* Returns 1 when, in state 0xa or 0x10 and close to a surface, the hero moves less than half as
   fast as its velocity asks. */
static inline s64 stalled(hero_t *hero)
{
	s64 r = 0;
	if (hero->jump_landed_frames == 0 && (hero->state == 0xa || hero->state == 0x10) && hero->wall_distance < 0.9f && hero->f226 != 0 && len_xyz(hero->velocity.q) > 0.116666675f
		&& len_xyz(hero->f150.q) < len_xyz(hero->velocity.q) * 0.5f && hero->ledge_found == 0 && hero->ground_distance < 2.0f) {
		r = 1;
	}
	return r & 0xff;
}

/* Returns 1 when the hero is more than 1.2 units under the height at +0x2e4 or has been in the
   state for at least frames. */
static inline s64 fell(hero_t *hero, s32 frames)
{
	s64 r = 0;
	if (vu0_lane_z(hero->position.q) < hero->f2E4 - 1.2f || hero->state_frames >= frames) {
		r = 1;
	}
	return r & 0xff;
}

/* Returns 1 when pos is more than 1.2 units under the height at +0x2e4 or the hero has been in
   the state for at least frames. */
static inline s64 sank(hero_t *hero, s128 pos, s32 frames)
{
	s64 r = 0;
	if (vec_z(pos) < hero->f2E4 - 1.2f || hero->state_frames >= frames) {
		r = 1;
	}
	return r & 0xff;
}

/* A rate of the game for one frame, scaled by the hero's own. */
static inline f32 scaled(f32 rate, f32 value, f32 step)
{
	return rate * value * step;
}

/* vu0_resize_copy with this file's ones. */
static inline s128 resized(s128 v, f32 length)
{
	s128 weight = ones_here();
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

/* vu0_normalize with this file's ones. */
static inline void make_unit(s128 *unit)
{
	s128 saved[2], sum;
	s32 bits, acc, q;
	sum = vu0_sum_acc(vu0_mul(*unit, *unit), ones_here(), acc);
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

/* v made one unit long. */
static inline s128 unit_of(s128 v)
{
	s128 r = v;
	make_unit(&r);
	return r;
}

/* v times the float whose IEEE word is given. The quadword is built and used
 * in one variable. */
static inline s128 scale_word(s128 v, s32 w)
{
	s128 x;
	__asm__("qmtc2 %1, %0" : "=j"(x) : "r"(w));
	x = vu0_scale(v, x);
	return x;
}

/* The quaternion of a turn around an axis. */
static inline void axis_quat(s128 *quat, s128 axis, f32 angle)
{
	s128 u = unit_of(axis);
	s32 vf15;
	s128 lanes = vu0_c60_apart(angle * 0.5f, vf15);
	*quat = vu0_sub_y_w(vu0_scale_xyz(u, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static inline void turn_about(s128 *out, s128 in, s128 axis, f32 angle)
{
	s128 quat;
	axis_quat(&quat, axis, angle);
	*out = vu0_spin_back(in, scale_word(quat, 0x3fb504f3 /* the square root of 2 */));
}

/* Returns the hero's local-player flag. */
static inline u8 is_mine(hero_t *hero)
{
	return hero->is_local;
}

/* Copies the vector s into d. */
static inline void copy_to(s128 *d, const s128 *s)
{
	*d = *s;
}

/* Stores the x, y and z sum of a and b in d. */
static inline void add_to(s128 *d, const s128 *a, const s128 *b)
{
	*d = vu0_add_xyz(*a, *b);
}

/* The step of length r in the direction of angle, in x and y. */
static inline s128 polar(f32 angle, f32 r)
{
	f32 cs[2];
	s32 vf15;
	s128 q = vu0_call_c60(angle, vf15);
	cs[0] = vec_x(q);
	cs[1] = vec_x(__builtin_prot3w(q));
	return pcpyld_asm(0, vu0_quad_xy(cs[1] * r, cs[0] * r));
}

/* Stores in d the xy step of length r in the direction angle. */
static inline void polar_to(s128 *d, f32 angle, f32 r)
{
	*d = polar(angle, r);
}

/* Stores a with the x and y of b added in d. */
static inline void add_xy_to(s128 *d, const s128 *a, const s128 *b)
{
	__asm__("vadd.xy %0, %1, %2" : "=j"(*d) : "0"(*a), "j"(*b));
}

/* p moved by r in the direction of angle. */
static inline void move_polar(s128 *p, f32 angle, f32 r)
{
	s128 d, step, sum;
	polar_to(&d, angle, r);
	copy_to(&step, &d);
	add_xy_to(&sum, p, &step);
	copy_to(p, &sum);
}

/* Advances a position along a path through `GetPathPoint` and returns 1 when it succeeds. */
static inline s32 rail_step(s32 path, s128 *p, s32 *idx, f32 *t, f32 step, s32 wrap)
{
	return GetPathPoint(path, p, idx, t, step, wrap) != 0;
}

/* Retail saves the full 128 bits of s2 even though its local holds a scalar. */
GAME_SECTION(Transitions) void Transitions(hero_t *o) __attribute__((register_precision(s2, 128)));

/* The hero's per-frame state transitions: checks the ways out of the current movement state
   (input, timers, animation end, falling, death) and changes to the next state. */
GAME_SECTION(Transitions) void Transitions(hero_t *hero)
{
	moby_t *hero_moby;
	s32 previous_state_type;
	s32 previous_sub_state;
	s32 previous_anim;

	hero_moby = hero->moby;
	previous_state_type = hero->state_type;
	previous_sub_state = hero->sub_state;
	previous_anim = hero_moby->anim_id;
	if (FUN_005185d0(hero, 1) != 0) {
		goto end;
	}
	HandleLockon(hero);
	if (hero->health <= 0.0f) {
		if (hero->is_local != 0 || !riding(hero) || hero->net_player->f4->f44 <= 0.0f) {
			if (hero->state < 3 || hero->state == 0x7d || hero->state == 0x37 || hero->state == 0x1d || hero->state == 7 || hero->state == 0xb || hero->state == 0x11 || hero->state == 0x12 || hero->state == 0x17 || hero->state == 0x18 || hero->state == 0x13 || hero->state == 0x91 || hero->state == 0x95 || hero->state == 0x96 || hero->state == 0x97 || hero->state == 0x2b) {
				hero->methods->set_state(hero, 0x39, 1, 0, 1);
				goto end;
			}
		}
	}
	if (GadgetTransitions(hero) != 0) {
		goto end;
	}
	if (g_gameType.f0 != 1) {
		if (SwimSurfTransition(hero) != 0) {
			goto end;
		}
		if (UnderwaterTransitions(hero) != 0) {
			goto end;
		}
	}
	if ((hero->pad->pressed_buttons & Pad_MappedPad(0x10, 0)) || (hero->pad->f1C4 & Pad_MappedPad(0x10, 0))) {
		if (hero->gadgets[0].f1C != 2 && tri_mode[hero->player_index].f0 == 0 && gameModeTimer >= 8 && !strafing(hero) && hero->state_type != 0x14 && hero->stowed_for_hook == 0
			&& (hero->item_switch_blocked == 0 || hero->f38A != 0) && (hero->wrench_forced == 0 || hero->f38A != 0)) {
			hero->f2ED8 = 0x168;
		}
	}
	if (below_floor(hero, hero->position.q)) {
		if (Level % 20 == 5) {
			hero->methods->set_state(hero, 0x7a, 1, 0, 1);
		} else {
			hero->methods->set_state(hero, 0x76, 1, 0, 1);
		}
		goto end;
	}
	switch (hero->state) {
	case 0x0: {
		s32 loose;
		s32 now;
		s32 go;
		s32 turned;

		if (hero->f2EE0 == 0) {
			LookmodeTransition(hero);
		}
		loose = 1;
		hero->strafe_anim_enabled = 0;
		if (hero->gadgets[3].f24 == 2) {
			if (hero->gadgets[3].moby != NULL && (hero->gadgets[3].moby->anim_flags & 2) && hero->gadgets[3].moby->anim_id != 1) {
				MB_transAnim(hero->gadgets[3].moby, 1, 7, 0.0f);
			}
			if (hero->gadgets[3].second_moby != NULL && (hero->gadgets[3].second_moby->anim_flags & 2) && hero->gadgets[3].second_moby->anim_id != 1) {
				MB_transAnim(hero->gadgets[3].second_moby, 1, 7, 0.0f);
			}
		}
		if (hero->gadgets[0].item_id == 5) {
			loose = 0;
		}
		now = hero_moby->anim_id;
		if (now == CoreIdle(hero, 0) && loose) {
			s32 pick;
			if (GetSpecialIdle(hero, &pick) != 0) {
				type5_t *row;
				hero->idle_event_cooldown = 0x78;
				hero->idle_event_index = pick;
				row = &hero->f2D78[pick];
				row->fC = row->f8 * 60.0f;
				TransAnim(hero, row->f0, 0, 12.0f, 0);
			}
		} else if (hero->anim_flags & 2) {
			if (!firing(hero)) {
				hero->is_firing = 0;
				if (hero->moby->anim_id == hero->fire_anim_id) {
					if (hero->gadgets[0].item_id == 3) {
						TransAnim(hero, 0x3e, 0, -2.0f, 0);
						MB_transAnim(hero->gadgets[0].moby, 4, -2, 0.0f);
					} else {
						TransAnim(hero, CoreIdle(hero, 0), 0, -2.0f, 0);
					}
				} else {
					TransAnim(hero, CoreIdle(hero, 0), 0, -2.0f, 0);
				}
			}
		}
		if (hero->state_frames >= 0xb) {
			moby_t *item = hero->gadgets[3].second_moby;
			if (item != NULL && item->anim_id == 1 && FastDecTimer(&hero->f265C) != 0 && hero->fA78 < 0.55850536f && hero->fA74 < 0.34906584f && hero->gadgets[3].f24 == 2) {
				hero->f265C = MB_randRangeInt(0x6e, 0x10e);
				PlayBackpackIdle(hero);
			}
		}
		if (hero->is_firing != 0 && hero->f64C == 0 && hero->f2658 != 0 && hero->weapon_lowered == 0) {
			s32 item = -1;
			if (hero->gadgets[0].f24 == 2) {
				item = hero->gadgets[0].item_id;
			}
			if (item != hero->anim_layer_item_id) {
				EndFiringAnim(hero);
			} else {
				s16 a = GetGadgetDef(item, 0)->f30;
				if (hero->moby->anim_id != a) {
					hero->fire_anim_id = a;
					TransAnim(hero, a, 0, -4.0f, 0);
				}
			}
		}
		GetIdealThrustFromPad(hero, 0, 1.0f);
		if (hero->f438 != 0 && hero->f2FC == 0) {
			hero->methods->set_state(hero, 0x78, 1, 0, 1);
			break;
		}
		if (hero->airborne_frames >= 5 && hero->ground_distance > 0.4f) {
			if (hero->previous_state != 8 || hero->state_frames >= 0xf) {
				hero->methods->set_state(hero, 6, 1, 0, 1);
			}
			break;
		}
		if (hero->input_lock_timer != 0) {
			break;
		}
		if (g_gameType.f0 == 1) {
			s32 mask = bootSettings.fA8[hero->player_index] != 0 ? 1 : 4;
			if ((Pad_NonLaggedBits(hero->pad) & mask) && hero->state != 1 && hero->state != 0x1d) {
				if (Pad_NonLaggedBits(hero->pad) & 0x20) {
					if (hero->f2EE0 == 0) {
						CheckForSquattingYourAss(hero);
					}
					hero->f2EE0 = 5;
					if (hero->is_local != 0) {
						GUI_NoInput(hero->methods->get_player_index(hero), 2);
					}
					hero->methods->set_state(hero, 0x95, 1, 0, 1);
					break;
				}
				if (Pad_NonLaggedBits(hero->pad) & 0x10) {
					if (hero->f2EE0 == 0) {
						CheckForSquattingYourAss(hero);
					}
					hero->f2EE0 = 5;
					if (hero->is_local != 0) {
						GUI_NoInput(hero->methods->get_player_index(hero), 2);
					}
					hero->methods->set_state(hero, 0x96, 1, 0, 1);
					break;
				}
				if (Pad_NonLaggedBits(hero->pad) & 0x40) {
					if (hero->f2EE0 == 0) {
						CheckForSquattingYourAss(hero);
					}
					hero->f2EE0 = 5;
					if (hero->is_local != 0) {
						GUI_NoInput(hero->methods->get_player_index(hero), 2);
					}
					hero->methods->set_state(hero, 0x97, 1, 0, 1);
					break;
				}
			}
		}
		{
			s32 ok = 1;
			if (hero->previous_state == 1 || hero->previous_state == 0x1d) {
				if (hero->state_frames <= 4) {
					ok = 0;
				}
			}
			if (ok && hero->f2F8 != 1) {
				if (JumpOrSnapJumpCheck(hero, hero->f3BC != 0 ? 1 : 7, 0) != 0) {
					break;
				}
			}
		}
		if (hero->f2F8 == 1 && SphericalCageMatch == 0 && PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 7, 0, hero->pad) != 0) {
			hero->methods->set_state(hero, 0x70, 1, 0, 1);
			break;
		}
		Pad_MappedPad(8, hero->player_index);
		if (hero->rail_found != 0) {
			hero->methods->set_state(hero, 0x27, 1, 0, 1);
			break;
		}
		go = 1;
		if ((hero->previous_state == 1 || hero->previous_state == 0x1d) && hero->state_frames < 0x18 && hero->f2F8 != 1) {
			GetIdealThrustFromPad(hero, 0, 1.0f);
			if (FastDiffRots(hero->stick_angle, hero->view_camera_yaw) > 1.2217305f && dist_xyz(&hero->position.q, &hero->view_camera_position) < 2.5f) {
				go = 0;
			}
		}
		turned = OutsideStrafeDirTolerance(hero, 0.17453292f);
		if (go && (turned != 0 || hero->stick_magnitude > 0.22f)) {
			u8 side = hero->footstep_surface;
			PlayFootStep(hero, side, 0, 0, 0x1e);
			PlayFootStep(hero, side, 1, 0, 0x1e);
			hero->methods->set_state(hero, 2, 1, 0, 1);
			break;
		}
		break;
	}
	case 0x95:
	case 0x96:
	case 0x97: {
		s32 go;
		s32 turned;

		if (hero->anim_flags & 2) {
			hero->methods->set_state(hero, 0, 1, 0, 1);
		}
		if (hero->airborne_frames >= 5 && hero->ground_distance > 0.4f) {
			if (hero->previous_state != 8 || hero->state_frames >= 0xf) {
				hero->methods->set_state(hero, 6, 1, 0, 1);
			}
			break;
		}
		go = 1;
		if ((hero->previous_state == 1 || hero->previous_state == 0x1d) && hero->state_frames < 0x18 && hero->f2F8 != 1) {
			GetIdealThrustFromPad(hero, 0, 1.0f);
			if (FastDiffRots(hero->stick_angle, hero->view_camera_yaw) > 1.2217305f && dist_xyz(&hero->position.q, &hero->view_camera_position) < 2.5f) {
				go = 0;
			}
		}
		turned = OutsideStrafeDirTolerance(hero, 0.17453292f);
		if (go && (turned != 0 || hero->stick_magnitude > 0.22f)) {
			u8 side = hero->footstep_surface;
			PlayFootStep(hero, side, 0, 0, 0x1e);
			PlayFootStep(hero, side, 1, 0, 0x1e);
			hero->methods->set_state(hero, 2, 1, 0, 1);
			break;
		}
		{
			s32 mask = bootSettings.fA8[hero->player_index] == 0 ? 4 : 1;
			if ((Pad_NonLaggedBits(hero->pad) & mask) && hero->state != 1 && hero->state != 0x1d) {
				if (Pad_NonLaggedBits(hero->pad) & 0x20) {
					hero->f2EE0 = 5;
					if (hero->is_local != 0) {
						GUI_NoInput(hero->methods->get_player_index(hero), 2);
					}
					hero->methods->set_state(hero, 0x95, 1, 0, 1);
					break;
				}
				if (Pad_NonLaggedBits(hero->pad) & 0x10) {
					hero->f2EE0 = 5;
					if (hero->is_local != 0) {
						GUI_NoInput(hero->methods->get_player_index(hero), 2);
					}
					hero->methods->set_state(hero, 0x96, 1, 0, 1);
					break;
				}
				if (Pad_NonLaggedBits(hero->pad) & 0x40) {
					hero->f2EE0 = 5;
					if (hero->is_local != 0) {
						GUI_NoInput(hero->methods->get_player_index(hero), 2);
					}
					hero->methods->set_state(hero, 0x97, 1, 0, 1);
					break;
				}
			}
		}
		go = 1;
		if ((hero->previous_state == 1 || hero->previous_state == 0x1d) && hero->state_frames < 0x18 && hero->f2F8 != 1) {
			GetIdealThrustFromPad(hero, 0, 1.0f);
			if (FastDiffRots(hero->stick_angle, hero->view_camera_yaw) > 1.2217305f && dist_xyz(&hero->position.q, &hero->view_camera_position) < 2.5f) {
				go = 0;
			}
		}
		turned = OutsideStrafeDirTolerance(hero, 0.17453292f);
		if (go && (turned != 0 || hero->stick_magnitude > 0.22f)) {
			u8 side = hero->footstep_surface;
			PlayFootStep(hero, side, 0, 0, 0x1e);
			PlayFootStep(hero, side, 1, 0, 0x1e);
			hero->methods->set_state(hero, 2, 1, 0, 1);
			break;
		}
		break;
	}
	case 0x39:
	case 0x6a:
	case 0x7f:
	case 0x81:
	case 0x94: {
		s32 kind = hero->state != 0x39 && hero->state != 0x94;
		if ((hero->anim_flags & 2) || hero->death_anim_done != 0) {
			s32 wait = 0x50;
			if (g_gameType.f0 == 1) {
				wait = 1;
			}
			if (hero->f3DC != 0) {
				hero->anim_speed = 0.0f;
				hero->death_anim_done = 1;
				FastDecTimer___dupe2(&hero->f3DC);
				return;
			}
			if (hero->state_frames > wait) {
				Death(hero, kind);
			}
			return;
		}
		if (FastDecTimer(&hero->f3F8) == 2) {
			Death(hero, kind);
		}
		break;
	}
	case 0x99: {
		s64 mine = is_mine(hero);

		if (is_mine(hero) == 0) {
			if (hero->anim_flags & 2) {
				hero->anim_speed = 0.0f;
			}
			return;
		}
		if (g_gameType.f0 == 1 && (D_00354694[0] != 0 || hero->respawn_timer < 0 || g_NW_GameOptions->f24 < 0) && (u8)mine) {
			if (GUI_IsRadarSelectActive(hero->methods->get_player_index(hero)) != 0) {
				GUI_CancelRadarSelect(hero->methods->get_player_index(hero));
			}
			return;
		}
		if (g_gameType.f0 != 0 || g_gameRules != 1) {
			if (hero->respawn_timer != 0) {
				if (g_gameType.f0 == 1 && hero->is_local != 0 && hero->respawn_timer % 60 == 0) {
					GuiMain_PlaySound(0x1c);
				}
				FastDecTimer___dupe2(&hero->respawn_timer);
				if (g_gameType.f0 == 1 && hero->is_local != 0) {
					s32 who;
					s32 secs;
					s32 cents;
					f32 rate;
					s32 lives;
					s32 last;

					who = hero->methods->get_player_index(hero);
					D_220D40.f0 = D_003392F8;
					if (hero->respawn_timer == 0) {
						GuiMain_PlaySound(0x1c);
					}
					if (GUI_GetPlayerScreenMode(who) == 3 || GUI_GetPlayerScreenMode(who) == 4) {
						D_220D40.f0 = &D_003392F8[who];
					}
					secs = hero->respawn_timer / 60;
					rate = 60.0f;
					cents = (s32)(hero->respawn_timer / rate * 100.0f) % 100;
					sprintf(*D_220D40.f0, D_220D48, msg_string(0x25fb), secs, cents);
					lives = MB_NumValidRespawnNodes(who);
					if (GUI_IsRadarSelectActive(who) != 0 && lives <= 0) {
						GUI_CancelRadarSelect(who);
					}
					if (GUI_IsRadarSelectActive(who) != 0) {
						GUI_RadarSetSelectPrompt(who, *D_220D40.f0);
						last = lives < 2;
						GUI_RadarSetSelectInstructions(who, last ? D_220D58 : msg_string(0x25fa));
						if (!last) {
							Help_QueueMessageOnce(0x333d, 0x788, 2);
						}
					} else {
						hero_t *p;
						s32 shown = 0;
						p = GB_GetLocalHeroFromSlot(who);
						if (p->f31E0 != NULL && p->f31E0->class_id == 0x2075) {
							s32 (**cb)(moby_t *) = MobyGetInterface___dupe2(0x2075, 0, 0x24);
							if (cb != NULL && *cb != NULL && p->team != (*cb)(p->f31E0)) {
								p->f31E0 = NULL;
								if (lives > 0) {
									GUI_RadarSetSelectPrompt(who, *D_220D40.f0);
									GUI_RadarSetSelectInstructions(who, lives < 2 ? D_220D58 : msg_string(0x25fa));
									shown = 1;
									GUI_RadarSelect(who, 0x10, MB_SelectRespawnNode, MB_ValidateRespawnNode, 3, 0);
								}
							}
						}
						if (!shown) {
							GUI_PrintPrompt(who, *D_220D40.f0);
						}
					}
					HudInfo_SetPromptLerp(who, 2.0f);
				}
			} else if (g_gameType.f0 == 1 && hero->is_local != 0) {
				s32 who;
				who = hero->methods->get_player_index(hero);
				if (GUI_IsRadarSelectActive(who) != 0 && MB_NumValidRespawnNodes(who) <= 0) {
					GUI_CancelRadarSelect(who);
				}
				if (GUI_IsRadarSelectActive(who) != 0) {
					GUI_RadarSetSelectPrompt(who, msg_string(0x12a5));
				} else {
					hero_t *p = GB_GetLocalHeroFromSlot(who);
					if (p != NULL && p->f31E0 == NULL) {
						GUI_PrintPrompt(who, msg_string(0x12a5));
					}
				}
			}
			if (is_mine(hero) != 0) {
				s32 again = 0;
				s32 who = hero->methods->get_player_index(hero);
				s32 mode;
				if (GUI_GetState(who) != 2) {
					again = (hero->pad->pressed_buttons >> 6) & 1;
				}
				mode = g_gameType.f0;
				if (mode == 1) {
					hero_t *p = GB_GetLocalHeroFromSlot(who);
					if (p != NULL && p->f31E0 != NULL) {
						again = 1;
					}
				}
				if (hero->respawn_timer == 0 && again) {
					if (GUI_IsRadarSelectActive(who) != 0) {
						if (GUI_IsRadarNodeSelected(who) == 0) {
							GUI_CancelRadarSelect(who);
						}
					} else {
						QueueRespawnHelpMess(hero);
						Resurrect(hero);
					}
				}
			}
		} else {
			if (hero->respawn_timer != 0) {
				FastDecTimer___dupe2(&hero->respawn_timer);
				if (Level != 0x1e || mf_activeMissionIndex != 4) {
					GUI_PrintTimer(hero->player_index, msg_string(0x25fb), hero->respawn_timer);
				} else {
					hero->respawn_timer = 0x64;
					mf_missionStatus = 2;
				}
				{
					s32 i;
					hero_t *other;
					for (i = 0, other = g_Hero[0]; i < 10; i++, other = g_Hero[i]) {
						if (other != NULL && other != hero && other->state == 0x99) {
							mf_deathsInMission = mf_deathsInMission + 1;
							FadeToBlack(0x10, 0);
							TheGame.f18 = 1;
							D_1711A8.f11 = 1;
						}
					}
				}
			} else {
				QueueRespawnHelpMess(hero);
				Resurrect(hero);
				hero->f39C = 0x2f;
			}
		}
		return;
	}
	case 0x36:
		if (hero->f3C4 == 0 && PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 8, 0, hero->pad) != 0 && hero->state_frames >= 0xb) {
			hero->methods->set_state(hero, 0x12, 1, 0, 1);
			break;
		}
		hero->wrench_forced = 1;
		if (hero->is_wading != 0 && hero->f2E14 < 0.4f && hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
			TransAnim(hero, CoreIdle(hero, 0), 0, 18.0f, 0);
		}
		if (hero->stick_magnitude > 0.2f && hero->state_frames >= 0xb) {
			hero->methods->set_state(hero, 0x35, 1, 0, 1);
		}
		break;
	case 0x35: {
		s32 a;
		s128 zero;

		if (hero->f3C4 == 0 && PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 8, 0, hero->pad) != 0) {
			hero->methods->set_state(hero, 0x12, 1, 0, 1);
			break;
		}
		if (hero->is_wading != 0 && hero->f2E14 < 0.7f) {
			hero->methods->set_state(hero, 0x72, 0, 0, 1);
			a = 0xb;
			if (hero->moby->class_data->f74 == 0) {
				a = 6;
			}
			TransAnim(hero, a, 0, 17.0f, 0);
			zero = vu0_const_x(0);
			hero->velocity.q = vu0_set_z(hero->velocity.q, zero);
			hero->f150.q = vu0_set_z(hero->f150.q, zero);
		}
		if (hero->stick_magnitude < 0.1f && hero->move_speed == 0.0f && hero->float_idle_delay == 0) {
			hero->methods->set_state(hero, 0x36, 1, 0, 1);
		}
		break;
	}
	case 0x74:
		if (hero->state_frames >= 0x33) {
			hero->methods->set_state(hero, 0x36, 0, 0, 1);
		}
		break;
	case 0x14: {
		heroAttackTiming_t *row;
		s32 early;

		if (hero->state == 0x14) {
			s32 n = PredictLand(hero, 60.0f, scaled(NtscPalAccelPerSecAdjuster.f0, 130.0f, hero->time_scale), -1.0f);
			s32 k = 0x1a;
			if (hero->airborne_frames != 0 && n >= 0x10) {
				hero->anim_speed = 0.01f;
			} else if (hero->leap_falling == 0.0f) {
				hero->anim_speed = 0.33f;
			} else if (hero->leap_falling != 0.0f && hero->airborne_frames != 0 && n != 0 && k - hero->anim_frame > 1.0f) {
				ScaleAnim(hero, k, n, 0.5f, -1.0f);
				if (hero->ground_distance < 0.7f) {
					hero->anim_speed = (hero->anim_speed > 0.75f ? hero->anim_speed : 0.75f);
				}
			} else if (hero->airborne_frames == 0 && hero->anim_frame < k) {
				hero->anim_speed = 2.0f;
			} else {
				hero->anim_speed = 1.0f;
			}
		}
		row = &PlayerAttackDefs[hero->attack_index];
		early = ((s32)hero->anim_frame - row->fC) * 2;
		if (hero->f2F0 != 0 && row->chain_start_frame < hero->anim_frame && hero->f64C == 0 && PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), early, 0, hero->pad) != 0) {
			Pad_MappedPad(8, hero->player_index);
			hero->methods->set_state(hero, 7, 1, 0, 1);
			break;
		}
		if (hero->f64C == 0 && row->f18 < hero->anim_frame) {
			hero->methods->set_state(hero, 0, 0, 0, 1);
		}
		break;
	}
	case 0x91:
		if (hero->gadgets[0].item_id != 0xf) {
			hero->methods->set_state(hero, 0, 1, 0, 1);
			break;
		}
	case 0x13:
	case 0x15: {
		heroAttackTiming_t *row = &PlayerAttackDefs[hero->attack_index];
		s32 early = ((s32)hero->anim_frame - row->fC) * 2;

		if (hero->state == 0x15) {
			early = 8;
		}
		if (hero->f2F0 != 0 && hero->crouch_throwing == 0 && row->chain_start_frame < hero->anim_frame && hero->f64C == 0 && !(hero->state == 0x15 && hero->f2F8 == 1)
			&& PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), early, 0, hero->pad) != 0) {
			Pad_MappedPad(8, hero->player_index);
			hero->methods->set_state(hero, 7, 1, 0, 1);
			break;
		}
		if (hero->f64C == 0 && hero->anim_frame > 34.0f) {
			if (hero->crouch_throwing != 0) {
				hero->methods->set_state(hero, 1, 1, 0, 1);
				break;
			}
			if (hero->stick_magnitude > 0.9f) {
				hero->methods->set_state(hero, 2, 0, 0, 1);
				if (hero->state == 2) {
					TransAnim(hero, 6, D_220BC0[hero->sub_state], 13.0f, 0);
				}
				break;
			}
		}
		if (hero->f64C == 0 && row->f18 < hero->anim_frame) {
			if (hero->stick_magnitude > 0.8f) {
				hero->methods->set_state(hero, 2, 1, 0, 1);
				break;
			}
			if (row->f18 + 5 < hero->anim_frame || (hero->anim_flags & 2)) {
				hero->methods->set_state(hero, 0, 0, 0, 1);
			}
			break;
		}
		if (hero->state == 0x15) {
			if (hero->gadgets[0].item_id != 1) {
				hero->methods->set_state(hero, 0, 1, 0, 1);
				break;
			}
			if (hero->gadgets[0].f1A == 0 && hero->anim_frame < 59.0f && hero->anim_frame > 2.5f && hero->state_frames >= 0xa) {
				SnapAnim(hero, 0x2d, 8);
			}
		}
		break;
	}
	case 0x85:
		if (hero->anim_frame > 37.0f && hero->f64C == 0 && PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 7, 0, hero->pad) != 0) {
			Pad_MappedPad(8, hero->player_index);
			hero->methods->set_state(hero, 7, 1, 0, 1);
			break;
		}
		if (hero->f64C == 0 && hero->anim_frame > 37.0f) {
			hero->methods->set_state(hero, 0, 0, 0, 1);
			TransAnim(hero, CoreIdle(hero, 0), 0, 15.0f, 0);
			break;
		}
		if (hero->state == 0x15 && hero->state_frames >= 0x43 && hero->anim_frame < 80.0f) {
			break;
		}
	case 0x79:
		if (hero->anim_flags & 2) {
			hero->methods->set_state(hero, 0, 1, 0, 1);
		}
		break;
	case 0x2:
	case 0x2e:
	case 0x72: {
		s32 frames;

		if (g_gameType.f0 != 1) {
			LookmodeTransition(hero);
		}
		if (hero->walk_keep_gait != 0) {
			hero->walk_keep_gait = 0;
		}
		if (hero->f438 != 0 && hero->f2FC == 0) {
			hero->methods->set_state(hero, 0x78, 1, 0, 1);
			break;
		}
		if (hero->airborne_frames >= 7 && !(hero->previous_state_type == 0x12 && hero->is_wading != 0) && hero->ground_distance > 1.35f && CheckFloorOkAhead(hero) == 0) {
			hero->methods->set_state(hero, 6, 1, 0, 1);
			break;
		}
		frames = hero->f3BC != 0 ? 1 : 9;
		if (PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), frames, 0, hero->pad) != 0 && (hero->airborne_frames < 8 || hero->airborne_stuck_frames != 0)) {
			GetIdealThrustFromPad(hero, 0, 1.0f);
			if (JumpOrSnapJumpCheck(hero, frames, 1) == 0) {
				if (hero->stick_magnitude > 0.85f) {
					s32 kind;
					if (hero->strafe_timer != 0 || ((kind = hero->view_mode) == 1 && PadRingBitsOn(0x28, 2, 0, hero->pad) != 0 && HandGadgetID(hero) != kind && HandGadgetID(hero) != 0xf)) {
						if (hero->state != 0x10) {
							hero->methods->set_state(hero, 7, 1, 0, 1);
							break;
						}
					}
					hero->methods->set_state(hero, 9, 1, 0, 1);
				} else {
					hero->methods->set_state(hero, 7, 1, 0, 1);
				}
				break;
			}
			break;
		}
		if (hero->airborne_frames != 0) {
			break;
		}
		Pad_MappedPad(8, hero->player_index);
		if (hero->state == 2) {
			if (hero->is_wading != 0) {
				hero->methods->set_state(hero, 0x72, 1, 0, 1);
			}
		} else if (hero->state == 0x72 && hero->is_wading == 0) {
			hero->methods->set_state(hero, 2, 1, 0, 1);
		}
		if (hero->rail_found != 0) {
			hero->methods->set_state(hero, 0x27, 1, 0, 1);
			break;
		}
		{
			s32 turned = OutsideStrafeDirTolerance(hero, 0.034906585f);
			if (hero->state == 2) {
				if ((hero->stick_magnitude < 0.17f || hero->input_lock_timer != 0) && turned == 0 && (hero->walk_heading_held == 0 || __builtin_fabsf(hero->turn_angle) < 0.017453292f)) {
					if (IdleCycleFiringTransition(hero) != 0) {
						break;
					}
					if (hero->is_firing == 0 || hero->gadgets[0].item_id == 2 || hero->gadgets[0].item_id == 0xd || hero->gadgets[0].item_id == 0xb) {
						if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
							s32 a;
							hero->f1A0 = VecLimitLen3(hero->f1A0, 0.025000002f);
							hero->move_speed = (hero->move_speed < 0.025000002f ? hero->move_speed : 0.025000002f);
							a = CoreIdle(hero, 0);
							if (hero->gadgets[0].item_id == 5 && hero->strafe_side < 2) {
								TransAnim(hero, a, 0, 16.0f, 0);
							} else {
								TransAnim(hero, a, 0, -1.0f, 0);
							}
						}
					} else {
						UpdateWalkAnim(hero);
					}
				} else {
					UpdateWalkAnim(hero);
				}
			} else if (hero->state == 0x72) {
				if (hero->pad->f1D4 != 0) {
					s32 slow = len_xy(hero->velocity.q) < scaled(NtscPalSpeedPerSecAdjuster.f0, 3.2f, hero->time_scale);
					if ((slow & 0xff) && hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
						TransAnim(hero, CoreIdle(hero, 0), 0, 17.0f, 0);
					}
				}
				hero->anim_speed = ((hero->speed * 35.0f > 0.6f ? hero->speed * 35.0f : 0.6f) < 1.05f ? (hero->speed * 35.0f > 0.6f ? hero->speed * 35.0f : 0.6f) : 1.05f);
			}
		}
		if (hero->f2F8 == 0 && hero->gadgets[1].item_id == 0x12 && hero->saved_offhand_item != 0) {
			hero->offhand_restore_requested = 1;
		}
		break;
	}
	case 0x7d: {
		s32 done;

		done = 0;
		if (hero->f2F8 != 0) {
			done = 1;
		}
		if (hero->state_frames >= 0x3d) {
			done = 1;
		}
		if (hero->is_firing != 0) {
			done = 1;
		}
		if (done) {
			if (hero->saved_offhand_item != 0) {
				hero->offhand_restore_requested = 1;
			}
			if (bootSettings.fA8[hero->player_index] == 1) {
				s128 dir;
				dir = resized(hero->f40, hero->camera_height);
				dir = vu0_add_xyz(dir, hero->position.q);
				FPSCam_Reset(&hero->camera_axes, &dir, hero->rotation.f[2], 0.0f);
			}
			PlaySound(hero, 9, 0);
			hero->input_lock_timer = 0x1e;
			hero->methods->set_state(hero, 3, 0, 0, 1);
			TransAnim(hero, 0xa, 4, 11.0f, 0);
			break;
		}
		if (hero->f1E04 != 0) {
			hero->methods->set_state(hero, 0, 0, 0, 1);
			TransAnim(hero, CoreIdle(hero, 0), 0, -2.0f, 0);
			break;
		}
		if (hero->f226 != 0 && blocked(hero)) {
			if (bootSettings.fA8[hero->player_index] == 1) {
				s128 dir;
				dir = resized(hero->f40, hero->camera_height);
				dir = vu0_add_xyz(dir, hero->position.q);
				FPSCam_Reset(&hero->camera_axes, &dir, hero->rotation.f[2], 0.0f);
			}
			hero->methods->set_state(hero, 0x79, 1, 0, 1);
		}
		break;
	}
	case 0x64:
		if (SphericalWorld != 0) {
			if (len_xyz(between(hero->scripted_walk_target.q, hero->position.q)) < 0.4f) {
				if (hero->speed < scaled(NtscPalSpeedPerSecAdjuster.f0, 2.7f, hero->time_scale)) {
					hero->methods->set_state(hero, 0x66, 1, 0, 1);
				}
				break;
			}
		} else {
			if (len_xy(between(hero->scripted_walk_target.q, hero->position.q)) < 0.3f) {
				if (hero->speed < scaled(NtscPalSpeedPerSecAdjuster.f0, 2.7f, hero->time_scale) && FastDiffRots(hero->rotation.f[2], vu0_lane_w(hero->scripted_walk_target.q)) < 0.034906585f) {
					hero->methods->set_state(hero, 0x66, 1, 0, 1);
				}
				break;
			}
		}
		UpdateWalkAnim(hero);
		break;
	case 0x65:
		if (hero->anim_flags & 2) {
			hero->methods->set_state(hero, 0x64, 1, 0, 1);
		}
		break;
	case 0x66:
		if (D_21DE3C != 0) {
			hero->methods->set_state(hero, 0, 1, 0, 1);
			break;
		}
		if (hero->teleport_pending == 0 && ((hero->anim_flags & 2) || hero->scripted_walk_kind != 0)) {
			hero->methods->set_state(hero, 0, 1, 0, 1);
		}
		if (hero->teleport_pending == 0 && len_xy(between(hero->scripted_walk_target.q, hero->position.q)) > 0.2f) {
			hero->methods->set_state(hero, 0x64, 1, 0, 1);
		}
		break;
	case 0x68: {
		if (hero->f1F70 < 3 && hero->state_frames > hero->f1F70 * 7 + 0xa) {
			s128 info;
			if (PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 7, &info, hero->pad) != 0) {
				hero->methods->set_state(hero, 0x69, 1, 0, 1);
			}
		}
		if (fell(hero, 0xab)) {
			hero->health = 0.0f;
			if (g_gameType.f0 == 1) {
				PlaySound(hero, 0x3e, 0);
			} else {
				PlaySound(hero, 0x2b, 0);
			}
			Death(hero, 0);
			return;
		}
		break;
	}
	case 0x7a:
		if (sank(hero, hero->position.q, 0x97)) {
			hero->health = 0.0f;
			Death(hero, 1);
			return;
		}
		break;
	case 0x7b:
		if (sank(hero, hero->position.q, 0x65)) {
			hero->health = 0.0f;
			Death(hero, 1);
			return;
		}
		break;
	case 0x92:
		if (g_gameType.f0 == 0) {
			respawnPoint_t *spot;
			moby_t *part;
			s32 i;

			if (hero->respawn_timer != 0) {
				FastDecTimer___dupe2(&hero->respawn_timer);
				return;
			}
			hero->f2662 = 0;
			hero->attacker_team = -1;
			hero->moby->mode_flags &= 0x7fff;
			hero->f266E = 0;
			DeIceMe(hero);
			hero->f2DF0 = 0;
			part = MB_getTargetVars(hero->moby);
			if (part != NULL) {
				part->f3C = 1;
			}
			spot = MF_GetBestSpawnPoint(hero);
			if (spot != NULL) {
				Warp(hero, &spot->position, &spot->rotation, hero->respawn_timer != 0 ? 0 : 0x93, 1, 1, 1, 1);
			} else {
				Warp(hero, &hero->spawn_position, &hero->spawn_rotation, hero->respawn_timer != 0 ? 0 : 0x93, 1, 1, 1, 1);
			}
			if (hero->respawn_timer == 0) {
				hero->respawn_timer = 0x14;
				hero->f2662 = 1;
			} else {
				hero->moby->alpha = 0x80;
				for (i = 0; i < 6; i++) {
					hero_t *p = (hero_t *)((u8 *)hero + i * 0x50);
					if (p->gadgets[0].moby != NULL) {
						p->gadgets[0].moby->alpha = 0x80;
					}
					if (p->gadgets[0].second_moby != NULL) {
						p->gadgets[0].second_moby->alpha = 0x80;
					}
				}
			}
			if (g_gameType.f0 != 1) {
				PlaySound(hero, 0x2a, 0x10);
			} else {
				PlaySound(hero, 0x3b, 0x10);
			}
		}
		return;
	case 0x93:
		if (FastDecTimer___dupe2(&hero->respawn_timer) != 0 || gameMode == 2) {
			hero->methods->set_state(hero, 0, 1, 1, 1);
			hero->f39C = 0x2f;
		}
		break;
	case 0x6f:
		if (PlayerAttackDefs[hero->attack_index].f18 < hero->anim_frame) {
			hero->methods->set_state(hero, 0, 1, 0, 1);
		}
		break;
	case 0x3:
		LookmodeTransition(hero);
		if (hero->input_lock_timer == 0 && (hero->pad->pressed_buttons & Pad_MappedPad(0x40, hero->player_index))) {
			hero->methods->set_state(hero, 7, 1, 0, 1);
			break;
		}
		if (hero->input_lock_timer == 0) {
			Pad_MappedPad(8, hero->player_index);
		}
		if (hero->airborne_frames >= 9 && hero->ground_distance > 0.3f) {
			hero->methods->set_state(hero, 6, 1, 0, 1);
			break;
		}
		if (hero->anim_flags & 2) {
			hero->methods->set_state(hero, 0, 1, 0, 1);
			break;
		}
		if (hero->rail_found != 0) {
			hero->methods->set_state(hero, 0x27, 1, 0, 1);
			break;
		}
		if (hero->stick_magnitude > 0.2f && hero->input_lock_timer == 0) {
			hero->methods->set_state(hero, 0, 0, 0, 1);
		}
		break;
	case 0x4:
		if (hero->input_lock_timer == 0 && (hero->pad->held_buttons & Pad_MappedPad(4, hero->player_index)) && FastDecTimer(&hero->crouch_delay) != 0 && hero->state_frames > 0
			&& (bootSettings.fA8[hero->player_index] != 2 || hero->gadgets[0].item_id == 5) && hero->state_type != 0x14 && hero->methods->f50(hero) == 0) {
			hero->methods->set_state(hero, 1, 0, 0, 1);
			break;
		}
		if (!(hero->pad->held_buttons & Pad_MappedPad(4, hero->player_index)) && bootSettings.fA8[hero->player_index] != 0) {
			hero->crouch_delay = 0xa;
		}
		if (hero->f438 != 0 && hero->f2FC == 0) {
			hero->methods->set_state(hero, 0x78, 1, 0, 1);
			break;
		}
		if (CrouchJumpTransitions(hero) != 0) {
			break;
		}
		if (PadRingBitsOn(0x80, 0xf, 0, hero->pad) != 0 && hero->gadgets[0].f1A == 0 && hero->gadgets[0].item_id == 1) {
			if (hero->carried_moby != 0) {
				DropFlag(hero, 0);
			} else {
				hero->methods->set_state(hero, 0x15, 1, 0, 1);
			}
		}
		if (hero->airborne_frames >= 9 && (hero->previous_state != 8 || hero->state_frames >= 0xf)) {
			hero->methods->set_state(hero, 6, 1, 0, 1);
		}
		break;
	case 0x8c:
		if (hero->gadgets[0].item_id != 0xe) {
			hero->methods->set_state(hero, 0, 1, 0, 1);
			break;
		}
		if (hero->f1F1C != 0) {
			if (hero->gadget_target != NULL) {
				hero->gadget_target->fBE |= 4;
			}
			hero->methods->set_state(hero, 0x8d, 1, 0, 1);
		}
		break;
	case 0x8d:
		if (hero->state_frames >= 0x5b) {
			hero->methods->set_state(hero, 0, 1, 0, 1);
		}
		break;
	case 0x23:
		if (MB_MayaFrameTrigger(hero->moby, 8.0f) != 0) {
			hero->methods->set_state(hero, 0x24, 1, 0, 1);
		}
		break;
	case 0x24: {
		s32 near;

		ScaleAnim(hero, 10.0f, hero->grapple_arrive_frames, 0.5f, -1.0f);
		if (hero->grapple_arrive_frames < 22.0f && hero->grapple_arrive_frames < 30.0f) {
			TransAnim(hero, 0x14, 0, 16.0f, 0);
		}
		near = 0;
		if (hero->sub_state == 1 && hero->grapple_pull_speed < 0.06666667f) {
			near = 1;
		}
		if (near) {
			hero->move_speed = (hero->grapple_pull_speed < 0.116666675f ? hero->grapple_pull_speed : 0.116666675f);
			if (hero->ground_distance < 0.3f) {
				hero->methods->set_state(hero, 0, 0, 0, 1);
				TransAnim(hero, CoreIdle(hero, 0), 0, 30.0f, 0);
				break;
			}
			if (hero->moby->anim_id == 0x14) {
				hero->methods->set_state(hero, 6, 0, 0, 1);
			} else {
				hero->methods->set_state(hero, 6, 0, 0, 1);
				TransAnim(hero, 0x14, 0, 17.0f, 0);
			}
			hero->coast_deceleration = scaled(NtscPalAccelPerSecAdjuster.f0, 42.0f, hero->time_scale);
			hero->f2DDC = 0;
			hero->fall_gravity = scaled(NtscPalAccelPerSecAdjuster.f0, 29.0f, hero->time_scale);
		}
		break;
	}
	case 0x25:
		if (!(hero->pad->held_buttons & hero->gadgets[0].button_mask)) {
			hero->move_speed = (hero->grapple_pull_speed < 0.116666675f ? hero->grapple_pull_speed : 0.116666675f);
			if (hero->ground_distance < 0.4f) {
				hero->methods->set_state(hero, 0, 1, 0, 1);
				break;
			}
			hero->methods->set_state(hero, 6, 1, 0, 1);
			hero->f2DDC = 0;
		}
		break;
	case 0x2b:
		if (!(hero->pad->held_buttons & hero->gadgets[0].button_mask) && hero->state_frames >= 0xb) {
			hero->methods->set_state(hero, 0x2c, 1, 0, 1);
			hero->coast_deceleration = scaled(NtscPalAccelPerSecAdjuster.f0, 7.0f, hero->time_scale);
			hero->fall_gravity = scaled(NtscPalAccelPerSecAdjuster.f0, 27.0f, hero->time_scale);
		}
		break;
	case 0x27:
	case 0x28:
	case 0x29:
	case 0x2a:
	case 0x3e:
	case 0x3f:
		if (hero->state == 0x3e) {
			hero->rail_hit_pending = 0;
		}
		if (hero->state == 0x2a) {
			hero->gadgets[0].f19 = 2;
		}
		if (hero->state != 0x3e) {
			s64 hit = 0;
			if (hero->f226 != 0) {
				f32 radius = 0.5f;
				f32 up = 0.02f;
				s128 probe;
				if (hero->state - 0x28 < 2) {
					up = 0.45f;
				}
				turn_yz(&probe, vu0_join(vu0_pair_const_q(0x3e800000, 0), vu0_z_and_zero(up + radius)), -hero->rail_pitch, hero->rail_yaw);
				probe = vu0_add_xyz(probe, hero->position.q);
				if (CollSphere_Fix(&probe, radius, 2, 0) != 0) {
					if (coll_hit_moby[0] != NULL && coll_hit_moby[0]->class_id == 0x1212) {
						coll_hit_moby[0]->fBE |= 4;
					}
					hit = 1;
				}
			}
			if (hit || hero->rail_hit_pending != 0) {
				hero->rail_hit_pending = 0;
				hero->methods->set_state(hero, 0x3e, 1, 0, 1);
				break;
			}
		}
		if (hero->state == 0x27) {
			if (PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 7, 0, hero->pad) != 0) {
				if (hero->f4F8 != 0) {
					hero->rail_jump_queued = 1;
				} else if (g_gameType.f0 != 1) {
					hero->methods->set_state(hero, 0x28, 1, 0, 1);
				} else {
					hero->methods->set_state(hero, 7, 1, 0, 1);
				}
				break;
			}
			if (hero->rail_off_frames >= 6 || hero->rail_falling_frames >= 6) {
				if (hero->ground_distance > 8.0f) {
					hero->input_lock_timer = 0x46;
				}
				hero->ledge_grab_cooldown = 0x46;
				hero->methods->set_state(hero, 6, 1, 0, 1);
				hero->ledge_grab_cooldown = 0x46;
				hero->f3FE = 8;
				break;
			}
			FastDiffRots(hero->view_camera->f18, FastAddRots(hero->rail_yaw, hero->rail_yaw_offset));
			if (FastDiffRots(hero->view_camera->f18, FastAddRots(hero->rail_yaw, hero->rail_yaw_offset)) > 2.0943952f) {
				if (FastSubRots(hero->stick_angle, FastAddRots(hero->rotation.f[2], hero->f9C8)) > 0.0f) {
					hero->rail_turn_direction = -1;
				} else {
					hero->rail_turn_direction = 1;
				}
				hero->rail_yaw_offset = FastAddRots(hero->rail_yaw_offset, 3.1415927f);
				hero->methods->set_state(hero, 0x3f, 1, 0, 1);
				break;
			}
			if (hero->rail_off_frames == 0 && hero->rail_falling_frames == 0) {
				PadRingBitsOn(0x80, 0xa, 0, hero->pad);
			}
			if (hero->f4FC != 0) {
				if (hero->rail_jump_queued != 0) {
					f32 y;
					hero->methods->set_state(hero, 0x28, 1, 0, 1);
					hero->rail_jump_targeted = 1;
					y = MB_computeLobVelocity(hero->position.q, hero->rail_jump_target, 0, hero->f1B4, -hero->jump_gravity);
					{
						y = MB_getJumpPeak(0, vu0_join(vu0_pair_const_q(0, 0), vu0_z_and_zero(y)), 0, hero->jump_gravity);
					}
					hero->jump_height_min = y;
					hero->jump_gravity = hero->f508;
					hero->jump_height = y;
					hero->jump_height_max = y + 0.05f;
				}
			}
			hero->f4F8 = 0;
			hero->f4FC = 0;
		} else if (hero->state == 0x2a) {
			if (PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 5, 0, hero->pad) != 0 && PlayerAttackDefs[hero->attack_index].chain_start_frame <= hero->anim_frame) {
				hero->methods->set_state(hero, 0x28, 1, 0, 1);
				break;
			}
			if (hero->rail_off_frames == 0 && hero->rail_falling_frames == 0) {
				PadRingBitsOn(0x80, 0xa, 0, hero->pad);
			}
			if (PlayerAttackDefs[hero->attack_index].f18 < hero->anim_frame) {
				hero->methods->set_state(hero, 0x27, 1, 0, 1);
				break;
			}
			if (hero->rail_off_frames >= 6 || hero->rail_falling_frames >= 6) {
				hero->methods->set_state(hero, 6, 1, 0, 1);
				hero->f3FE = 8;
				hero->ledge_grab_cooldown = 0x46;
			}
		} else if (hero->state - 0x28 < 2 || hero->state == 0x3f) {
			if ((hero->rail_off_frames >= 6 || hero->rail_jump_targeted != 0) && hero->rail_found != 0 && vu0_lane_z(hero->position.q) - vu0_lane_z(hero->rail_position.q) < 0.35f) {
				hero->methods->set_state(hero, 0x27, 1, 0, 1);
				break;
			}
			if (hero->rail_off_frames >= 6) {
				hero->methods->set_state(hero, 6, 1, 0, 1);
				break;
			}
			if (hero->state == 0x28 && hero->state_frames < 0xa && hero->jump_falling == 0 && hero->stick_magnitude > 0.5f && hero->is_switching_rail == 0) {
				GetIdealThrustFromPad(hero, 0, 1.0f);
				if (FastDiffRots(FastDiffRots(hero->stick_angle, hero->rail_yaw), 1.5707964f) < 1.2217305f) {
					f32 side = FastAddRots(hero->rail_yaw, 1.5707964f);
					f32 r;
					f32 lim;
					if (FastDiffRots(hero->stick_angle, side) > 1.5707964f) {
						side = FastAddRots(hero->rail_yaw, -1.5707964f);
					}
					lim = 4.5f;
					for (r = 2.0f; r <= lim; r += 0.75f) {
						s128 p;
						s32 idx;
						f32 t;
						f32 none;
						f32 unused;
						s32 path;
						s128 cross;
						s32 e0;
						s32 e4;
						s32 e8;

						copy_to(&p, &hero->position.q);
						idx = hero->rail_point;
						t = hero->rail_t;
						/* Scoped Transitions exception. OpenRAC's zero constraint keeps the
						 * multiplication under -ffast-math and the zero load inside the loop. */
						__asm__("" : "=f,!r"(none), "=f,f"(unused) : "0,F"(0.0f));
						if (rail_step(hero->rail, &p, &idx, &t, hero->speed * none, hero->rail_loops) != 0) {
							s128 ahead = vu0_scale_xyz(hero->f150.q, vu0_lit_x(48.0f));
							add_to(&p, &hero->position.q, &ahead);
						}
						move_polar(&p, side, r);
						if (CheckGrindAtPos(hero, p, &path, &cross, &e0, &e4, &e8, hero->rail, 0, 1) != 0) {
							hero->next_rail_point = hero->rail_point;
							hero->next_rail = hero->rail;
							hero->next_rail_t = hero->rail_t;
							hero->next_rail_loops = hero->rail_loops;
							hero->next_rail_position = hero->rail_position.q;
							hero->rail = path;
							hero->rail_loops = e8;
							NearestPointOnPath(path, &hero->position, &hero->rail_position, &hero->rail_point, &hero->rail_t, e8, 999.0f, 2.0f, none);
							hero->is_switching_rail = 1;
							hero->rail_switch_frames = 0;
							hero->methods->set_state(hero, 0x29, 1, 0, 1);
							break;
						}
					}
				}
			}
			if (hero->takeoff_frames < hero->state_frames && RelativeZComponent(hero, &hero->velocity) < 0.001f) {
				hero->jump_falling = 1;
			}
			if (hero->state_frames >= hero->takeoff_frames + 1 && hero->state_frames < hero->takeoff_frames + 9 && hero->jump_falling == 0 && hero->f64C == 0) {
				s32 span;
				GetJumpPeak(hero, &hero->position, &hero->velocity, &span, hero->jump_gravity);
				ScaleAnim(hero, hero->jump_rise_anim_frame, span, 0.5f, 0.25f);
				if (hero->is_switching_rail != 0) {
					hero->anim_speed = ((hero->anim_speed < 2.0f ? hero->anim_speed : 2.0f) > 0.5f ? (hero->anim_speed < 2.0f ? hero->anim_speed : 2.0f) : 0.5f);
				}
			} else if (hero->jump_falling != 0 && hero->jump_landed_frames == 0) {
				hero->jump_frames_to_land = 0x1e;
				if (hero->rail_off_frames == 0) {
					hero->jump_frames_to_land = PredictLand(hero, 60.0f, hero->jump_gravity, vu0_lane_z(hero->rail_position.q));
				}
				if (hero->jump_frames_to_land != 0) {
					ScaleAnim(hero, hero->jump_land_anim_frame, hero->jump_frames_to_land, 0.5f, 0.25f);
				}
				if (hero->is_switching_rail != 0) {
					hero->anim_speed = ((hero->anim_speed < 2.0f ? hero->anim_speed : 2.0f) > 0.5f ? (hero->anim_speed < 2.0f ? hero->anim_speed : 2.0f) : 0.5f);
				}
				if (hero->rail_off_frames == 0 && hero->rail_falling_frames == 0 && hero->ground_distance < 0.5f) {
					f32 z = vu0_lane_z(hero->position.q);
					f32 next = z + vec_z(hero->velocity.q);
					f32 floor = vu0_lane_z(hero->rail_position.q);
					s32 landed = next < floor;
					if (landed & 0xff) {
						hero->anim_speed = 1.0f;
						hero->jump_landed_frames = 1;
						hero->velocity.q = vu0_set_z(hero->velocity.q, vu0_float_x(floor - z));
					}
				}
				if (vu0_lane_z(hero->position.q) - vu0_lane_z(hero->rail_position.q) < -2.5f) {
					hero->methods->set_state(hero, 6, 1, 0, 1);
					hero->input_lock_timer = 0x46;
					hero->f3FE = 8;
					hero->ledge_grab_cooldown = 0x46;
					break;
				}
			}
			if (hero->f56C != 0) {
				hero->methods->set_state(hero, 0x73, 1, 0, 1);
				break;
			}
			if (hero->jump_landed_frames != 0) {
				hero->state = 0x27;
				hero->jump_landed_frames = hero->jump_landed_frames + hero->time_scale;
				TransAnim(hero, 0x6b, 0, 10.0f, 0);
			} else if (hero->rail_off_frames != 0 && hero->airborne_frames == 0 && hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
				TransAnim(hero, 0x15, 4, 6.0f, 0);
			}
		} else if (hero->state == 0x3e) {
			s32 near;
			if (vu0_lane_z(hero->velocity.q) > 0.0f) {
				s32 span;
				f32 rate = scaled(NtscPalAccelPerSecAdjuster.f0, 23.0f, hero->time_scale);
				GetJumpPeak(hero, &hero->position, &hero->velocity, &span, rate);
				ScaleAnim(hero, 9.0f, span, 0.5f, -1.0f);
			}
			if (hero->rail_off_frames != 0 && hero->f2F0 != 0) {
				if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
					TransAnim(hero, 0x15, 4, 6.0f, 0);
				}
				break;
			}
			if (hero->anim_flags & 2) {
				hero->methods->set_state(hero, 0x27, 1, 0, 1);
				break;
			}
			near = 0;
			if (hero->state_frames >= 0xb && vu0_lane_z(hero->velocity.q) < 0.0f && __builtin_fabsf(vu0_lane_z(hero->position.q) - vu0_lane_z(hero->rail_position.q)) < 0.3f) {
				near = 1;
			}
			if (near & 0xff) {
				hero->methods->set_state(hero, 0x27, 1, 0, 1);
			}
		}
		break;
	case 0x17:
		if (hero->anim_frame > 12.0f) {
			hero->methods->set_state(hero, 0x18, 0, 0, 1);
		}
		break;
	case 0x18: {
		if ((hero->anim_flags & 2) && hero->moby->anim_id == 0x46) {
			TransAnim(hero, 0x47, 0, 5.0f, 0);
		}
		GetIdealThrustFromPad(hero, 0, 1.0f);
		if (UpdateLedge(hero, &hero->position, &hero->rotation, 0) == 0) {
			hero->methods->set_state(hero, 6, 1, 0, 1);
			hero->ledge_grab_cooldown = 0x1e;
			break;
		}
		if ((hero->stick_magnitude > 0.5f && PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 9, 0, hero->pad) != 0 && FastDiffRots(hero->stick_angle, hero->rotation.f[2]) > 2.3561945f) || (hero->pad->pressed_buttons & Pad_MappedPad(8, hero->player_index))) {
			hero->methods->set_state(hero, 6, 1, 0, 1);
			hero->weapons_disabled = 1;
			hero->ledge_grab_cooldown = 0xa;
			break;
		}
		if (PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 0x11, 0, hero->pad) != 0) {
			hero->methods->set_state(hero, 0x1b, 1, 0, 1);
			break;
		}
		if (hero->stick_magnitude > 0.5f && FastDiffRots(hero->stick_angle, FastAddRots(hero->rotation.f[2], 1.5707964f)) < 0.7853982f) {
			s128 p;
			s128 *q = &p;
			p = hero->position.q;
			add_polar(q, FastAddRots(hero->rotation.f[2], 1.5707964f), 0.3f);
			if (UpdateLedge(hero, q, &hero->rotation, 0) != 0) {
				hero->methods->set_state(hero, 0x19, 1, 0, 1);
			}
		} else if (hero->stick_magnitude > 0.5f && FastDiffRots(hero->stick_angle, FastAddRots(hero->rotation.f[2], -1.5707964f)) < 0.7853982f) {
			s128 p;
			s128 *q = &p;
			p = hero->position.q;
			add_polar(q, FastAddRots(hero->rotation.f[2], -1.5707964f), 0.3f);
			if (UpdateLedge(hero, q, &hero->rotation, 0) != 0) {
				hero->methods->set_state(hero, 0x1a, 1, 0, 1);
			}
		}
		break;
	}
	case 0x19:
	case 0x1a: {
		f32 side = 1.5707964f;
		s128 p;
		s128 *q = &p;

		p = hero->position.q;
		if (hero->state == 0x1a) {
			side = -1.5707964f;
		}
		add_polar(q, FastAddRots(hero->rotation.f[2], side), 0.3f);
		GetIdealThrustFromPad(hero, 0, 1.0f);
		if ((hero->stick_magnitude < 0.5f || FastDiffRots(hero->stick_angle, FastAddRots(hero->rotation.f[2], side)) > 0.7853982f || UpdateLedge(hero, q, &hero->rotation, 0) == 0)
			&& (hero->anim_flags & 2)) {
			hero->methods->set_state(hero, 0x18, 1, 0, 1);
			break;
		}
		if (hero->stick_magnitude > 0.5f && PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 9, 0, hero->pad) != 0 && FastDiffRots(hero->stick_angle, hero->rotation.f[2]) > 2.3561945f) {
			hero->methods->set_state(hero, 6, 1, 0, 1);
			hero->weapons_disabled = 1;
			hero->ledge_grab_cooldown = 0x28;
			break;
		}
		if (PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 9, 0, hero->pad) != 0) {
			hero->methods->set_state(hero, 0x1b, 1, 0, 1);
		}
		break;
	}
	case 0x78:
		if (hero->is_local != 0 && hero->state_frames >= 0x12d) {
			DecHitPoints(hero, 50.0f);
			hero->methods->set_state(hero, 0x76, 0, 0, 0);
			Death(hero, 1);
		}
		if (hero->f438 == 0) {
			if (hero->airborne_frames != 0) {
				hero->methods->set_state(hero, 6, 1, 0, 1);
			} else {
				hero->methods->set_state(hero, 0, 1, 0, 1);
			}
		}
		break;
	case 0x6:
	case 0x2c:
		if (hero->sub_state == 0 && (hero->state_frames >= 0x12 || hero->ground_distance > 1.75f)) {
			TransAnim(hero, 0x14, 0, 16.0f, 0);
			hero->sub_state = 1;
			if (hero->state == 0x2c) {
				hero->f2DDC = 7;
			} else {
				hero->f2DDC = 0;
			}
		}
		if (hero->airborne_frames == 0) {
			s32 hard;
			s128 low;

			PlayJumpLandSound(hero);
			low = vu0_const_x(0xbe19999a);
			hero->f150.q = max_z(hero->f150.q, low);
			hero->velocity.q = max_z(hero->velocity.q, low);
			if (hero->health <= 0.0f) {
				hero->methods->set_state(hero, 0x39, 1, 0, 1);
				break;
			}
			hard = 1;
			if (hero->f2EC != 0) {
				hard = 0;
			}
			if (hero->state_frames >= 0x5a) {
				if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
					TransAnim(hero, 0x15, 4, 6.0f, 0);
				}
				if (hard) {
					hero->input_lock_timer = 0x16;
				}
				SetDust(hero, 0xa, 4, 0, 1, 0.022f, 0.004f);
				break;
			}
			if (hero->sub_state == 1) {
				if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
					TransAnim(hero, 0x15, 9, -1.0f, 0);
				}
				ScaleRelativeZ(hero, &hero->f1A0, &hero->f1A0, 0.0f);
				hero->f1A0 = VecLimitLen3(hero->f1A0, 0.116666675f);
				hero->input_lock_timer = 7;
				if (hero->previous_state == 0x2c) {
					hero->input_lock_timer = 0xa;
				}
				if (hard && hero->state_frames >= 0x33) {
					hero->input_lock_timer = 0x12;
				}
				SetDust(hero, 0xa, 2, 0, 1, 0.019f, 0.002f);
				break;
			}
			if (hero->stick_magnitude > 0.5f && hero->input_lock_timer == 0) {
				hero->methods->set_state(hero, 2, 1, 0, 1);
				SetDust(hero, 7, 2, 0, 1, 0.016f, 0.002f);
				break;
			}
			if (hero->f1B4 > 0.050000004f) {
				if (hero->methods->set_state(hero, 3, 0, 0, 1) != 0) {
					TransAnim(hero, 0xa, 0, 12.0f, 0);
					hero->f1A0 = VecLimitLen3(hero->f1A0, 0.12833333f);
				}
				break;
			}
			hero->methods->set_state(hero, 0, 1, 0, 1);
			SetDust(hero, 5, 2, 0, 1, 0.016f, 0.002f);
			break;
		}
		if (hero->health <= 0.0f) {
			break;
		}
		if ((hero->pad->held_buttons & Pad_MappedPad(0x40, hero->player_index)) && hero->f2E2C == 0 && hero->input_lock_timer == 0 && hero->ground_distance > 0.6f) {
			hero->methods->set_state(hero, 8, 1, 0, 1);
			break;
		}
		if (hero->airborne_stuck_frames >= 0x15) {
			if (JumpOrSnapJumpCheck(hero, hero->f3BC != 0 ? 1 : 6, 0) != 0) {
				break;
			}
			if (hero->is_local != 0) {
				s32 i;
				for (i = 0; i < 10; i++) {
					s128 dir;
					s128 out;
					f32 a;
					srand(hero->packet_number);
					if (i < 4) {
						a = i * 1.5707964f;
					} else {
						a = MB_randRot();
					}
					turn_about(&dir, hero->f20, hero->f40, a);
					dir = resized(dir, 0.3f);
					out = resized(dir, 0.75f);
					out = vu0_add_xyz(out, hero->fF0);
					if (CollLine_Fix(&hero->fF0, &out, 2, 0, 0) == 0) {
						hero->pushed = 1;
						dir = vu0_scale_xyz(dir, vu0_const_x(0xbf800000));
						hero->push_velocity = dir;
						break;
					}
				}
			}
		}
		if (hero->ledge_found != 0) {
			hero->methods->set_state(hero, 0x17, 1, 0, 1);
			break;
		}
		if (hero->rail_found != 0) {
			hero->methods->set_state(hero, 0x27, 1, 0, 1);
		}
		break;
	case 0x76:
	case 0x7e:
		if (hero->state_frames >= 0x79) {
			hero->health = 0.0f;
			Death(hero, 1);
			return;
		}
		break;
	case 0x8f:
		if (hero->ground_distance < 3.0f) {
			hero->methods->set_state(hero, 8, 1, 0, 1);
		}
		break;
	case 0x8:
		if (hero->state_frames >= 0x1f && hero->f3FC == 0 && !(hero->pad->held_buttons & Pad_MappedPad(0x40, hero->player_index)) && !(hero->pad->f1C0 & Pad_MappedPad(0x40, hero->player_index))) {
			hero->methods->set_state(hero, 6, 1, 0, 1);
			break;
		}
		if (hero->ledge_found != 0) {
			hero->methods->set_state(hero, 0x17, 1, 0, 1);
			break;
		}
		if (hero->airborne_frames != 0) {
			if (hero->ground_distance < 0.4f) {
			} else {
				break;
			}
		}
		if (hero->state_frames < 0xa) {
			hero->f3BC = 0xc - hero->state_frames;
		}
		GetIdealThrustFromPad(hero, 0, 1.0f);
		if (hero->previous_state == 0x10 && hero->state_frames < 4) {
			if (hero->methods->set_state(hero, 3, 0, 0, 1) != 0) {
				TransAnim(hero, 9, 0, -1.0f, 0);
				hero->input_lock_timer = 0x22;
			}
			break;
		}
		if (PlayerWalkSpeedTable.fC * hero->speed_scale < hero->target_speed && FastDiffRots(hero->stick_angle, hero->rotation.f[2]) < 1.5707964f) {
			if (hero->f432 != 0 || hero->is_wading != 0) {
				hero->methods->set_state(hero, 2, 1, 0, 1);
				break;
			}
			hero->methods->set_state(hero, 2, 0, 0, 1);
			if (hero->state == 2) {
				hero->sub_state = 1;
				TransAnim(hero, 7, 2, 8.0f, 0);
				hero->walk_keep_gait = 1;
			}
			SetDust(hero, 5, 2, 1, 0, 0.016f, 0.002f);
			break;
		}
		if (PlayerWalkSpeedTable.fC * hero->speed_scale < hero->target_speed) {
			if (hero->f432 != 0 || hero->is_wading != 0) {
				hero->methods->set_state(hero, 2, 1, 0, 1);
				break;
			}
			hero->methods->set_state(hero, 2, 0, 0, 1);
			if (hero->state == 2) {
				hero->sub_state = 1;
				TransAnim(hero, 7, D_220BC4, 12.0f, 0);
			}
			SetDust(hero, 5, 2, 1, 0, 0.016f, 0.002f);
			break;
		}
		if (hero->airborne_frames == 0) {
			if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
				TransAnim(hero, CoreIdle(hero, 0), 0, -2.0f, 0);
				SetDust(hero, 5, 2, 0, 1, 0.016f, 0.002f);
			}
		} else if (hero->methods->set_state(hero, 0, 0, 0, 1) != 0) {
			TransAnim(hero, 0xe, 0x17, 9.0f, 0);
			SetDust(hero, 5, 2, 0, 1, 0.016f, 0.002f);
		}
		break;
	case 0x7:
	case 0x9:
	case 0xa:
	case 0xb:
	case 0xc:
	case 0xd:
	case 0xe:
	case 0xf:
	case 0x10:
	case 0x11:
	case 0x12:
	case 0x1b:
	case 0x38:
	case 0x69:
	case 0x70:
	case 0x83: {
		s32 slam;
		s32 kind;

		if (hero->f1D9E != 0) {
			s32 n = GetSnapJumpSnapWindow(hero);
			if (n > 0 && (hero->state_frames < n || hero->jump_landed_frames != 0) && hero->f2F0 != 0 && (hero->state != 0xb || PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 7, 0, hero->pad) != 0)) {
				s32 can = 1;
				if (hero->state == 0x1b || hero->jump_landed_frames != 0) {
					can = PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 7, 0, hero->pad) == 0 ? 0 : can;
				}
				if (bootSettings.fA8[hero->player_index] == 2) {
					can = hero->strafe_side == 3 ? 0 : can;
				}
				if (hero->state == 0xb) {
					can = hero->jump_landed_frames == 0 ? 0 : can;
				}
				if (can && PadRingBitsOn(0x1f000, 5, 0, hero->pad) != 0) {
					Pad_MappedPad(8, hero->player_index);
				}
			}
		}
		if (hero->state == 0x1b && hero->state_frames >= 0x15 && hero->wall_distance > 0.7f) {
			hero->weapons_disabled = 0;
			hero->item_switch_blocked = 0;
		}
		if (hero->state_frames < 7) {
			PadRingBitsOn(Pad_MappedPad(8, hero->player_index), 2, 0, hero->pad);
		}
		if (hero->rail_found != 0) {
			hero->methods->set_state(hero, 0x27, 1, 0, 1);
			break;
		}
		if (hero->jump_max_frames < hero->state_frames && hero->jump_landed_frames == 0) {
			hero->methods->set_state(hero, 6, 1, 0, 1);
			break;
		}
		if (stalled(hero)) {
			KillSoundByID(hero, 0x19);
			hero->methods->set_state(hero, 0x79, 1, 0, 1);
			break;
		}
		slam = 0;
		if (hero->state == 0xe && hero->anim_frame < 30.0f) {
			slam = 1;
		}
		if (hero->state_frames <= hero->takeoff_frames) {
			break;
		}
		if (hero->state_frames == hero->takeoff_frames + 1) {
			if (hero->jump_curve_active != 0) {
				f32 span = hero->jump_curve_start_frame - hero->state_frames;
				if (span > 0.0f) {
					ScaleAnim(hero, hero->jump_curve_start_anim_frame, span, hero->jump_anim_rate_scale, -1.0f);
				}
			} else if (hero->state != 0xe) {
				s32 n;
				GetJumpPeak(hero, &hero->position, &hero->velocity, &n, hero->jump_gravity);
				ScaleAnim(hero, hero->jump_rise_anim_frame, n, hero->jump_anim_rate_scale, -1.0f);
				hero->anim_speed = (hero->anim_speed < 1.5f ? hero->anim_speed : 1.5f);
			}
			break;
		}
		if (hero->jump_curve_active != 0 && hero->state_frames >= hero->jump_curve_start_frame && hero->state_frames < hero->jump_curve_end_frame) {
			f32 span = hero->jump_curve_anim_end_frame - hero->jump_curve_start_frame;
			if (span > 0.0f) {
				ScaleAnim(hero, hero->jump_rise_anim_frame, span, hero->jump_anim_rate_scale, -1.0f);
			}
			break;
		}
		if (hero->f2E8 == 1) {
			PlaySound(hero, 0xc, 0);
			SpawnWaterSplash(hero, 3, 0x18, 1);
		}
		if (hero->jump_landed_frames != 0) {
			hero->jump_landed_frames = hero->jump_landed_frames + hero->time_scale;
		} else if (hero->airborne_frames == 0 && hero->jump_falling != 0 && !slam) {
			PlayJumpLandSound(hero);
			hero->jump_landed_frames = 1;
			hero->f2E41 = 0;
			if (hero->stick_magnitude < 0.2f) {
				hero->move_speed = (hero->move_speed < 0.041666668f ? hero->move_speed : 0.041666668f);
			}
			SetDust(hero, 5, 2, 0, 1, 0.016f, 0.002f);
			{
				s32 frame = (s32)hero->jump_recover_anim_frame + 2;
				if (hero->anim_frame < hero->jump_land_anim_frame - 1.5f) {
					TransAnim(hero, hero_moby->anim_id, frame, 7.0f, 0);
				}
			}
		}
		if (hero->jump_landed_frames != 0) {
			hero->anim_speed = 1.0f;
		} else {
			if (hero->jump_falling != 0) {
				if (hero_moby->anim_frame < hero->jump_recover_anim_frame) {
					if (hero->state == 0xe && hero->anim_frame < 37.0f) {
						Delt(&hero->anim_speed, 1.0f, 0.15f);
					} else {
						hero->jump_frames_to_land = PredictLand(hero, 60.0f, hero->jump_gravity, -1.0f);
						ScaleAnim(hero, hero->jump_land_anim_frame, hero->jump_frames_to_land, hero->jump_anim_rate_scale, 0.2f);
					}
					if (!slam) {
						s32 frame = (s32)hero->jump_recover_anim_frame + 2;
						if (hero->anim_speed > 1.8f) {
							TransAnim(hero, hero_moby->anim_id, frame, hero->jump_frames_to_land + 3, 0);
						}
					}
					hero->anim_speed = ((hero->anim_speed > 0.2f ? hero->anim_speed : 0.2f) < 2.7f ? (hero->anim_speed > 0.2f ? hero->anim_speed : 0.2f) : 2.7f);
				}
				if (hero->state == 9 && hero->jump_land_anim_frame - hero->anim_frame > 6.0f && (hero_moby->anim_id == 0xc ? 1 : hero_moby->anim_id == 0xd)
					&& hero->target_speed < times(times(PlayerWalkSpeedTable.f18, 0.016666668f), 0.1f) * hero->speed_scale && hero->f1B4 < 0.041666668f) {
					f32 rate = 9.0f / hero->anim_speed;
					TransAnim(hero, 0xe, ((s32)hero->anim_frame + 4) / 2, (rate < 10.0f ? rate : 10.0f), 0);
					hero->state = 7;
				}
				if ((s32)hero->anim_frame == (s32)hero->jump_land_anim_frame) {
					if (hero->ground_distance > 1.25f) {
						hero->methods->set_state(hero, 6, 1, 0, 1);
					} else {
						hero->moby->f48 = 0;
						hero->anim_speed = 0.0f;
					}
				}
			}
		}
		if (hero->jump_landed_frames != 0) {
			if (hero->state == 0xa) {
				if (hero->methods->set_state(hero, 3, 0, 0, 1) != 0) {
					TransAnim(hero, 9, 0, -2.0f, 0);
					hero->f1A0 = vu0_scale_xyz(hero->f1A0, vu0_const_x(0x3f4ccccd));
				}
				break;
			}
			if (hero->f438 == 0 && hero->input_lock_timer == 0 && PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 8, 0, hero->pad) != 0 && hero->airborne_frames < 4) {
				if ((hero->strafe_timer != 0 || ((kind = hero->view_mode) == 1 && PadRingBitsOn(0x28, 2, 0, hero->pad) != 0 && HandGadgetID(hero) != kind && HandGadgetID(hero) != 0xf)) && hero->state != 0x10 && hero->stick_magnitude > 0.9f && GetSnapJumpDir(hero) != 2 && (bootSettings.fA8[hero->player_index] != 2 || hero->strafe_side != 3)) {
					hero->methods->set_state(hero, 0xb, 1, 0, 1);
				} else if (PlayerWalkSpeedTable.fC * hero->speed_scale < hero->target_speed && FastDiffRots(hero->stick_angle, hero->rotation.f[2]) < 1.0471976f
						   && times(times(PlayerWalkSpeedTable.f18 * hero->speed_scale, 0.016666668f), 0.85f) < hero->f1B4) {
					hero->methods->set_state(hero, 9, 1, 0, 1);
				} else {
					hero->methods->set_state(hero, 7, 1, 0, 1);
				}
				break;
			}
		}
		if (hero->jump_landed_frames >= 2 && hero->state != 0xa) {
			JumpLandTransitions(hero);
		} else if (hero->jump_falling != 0 && hero->state_frames >= hero->jump_fall_min_frames && hero->ground_distance > hero->jump_fall_height) {
			hero->methods->set_state(hero, 6, 1, 0, 1);
		}
		if (hero->state == 0x10 && hero->state_frames >= 0x3d && hero->ground_distance > 1.5f) {
			hero->methods->set_state(hero, 6, 1, 0, 1);
			break;
		}
		if ((hero->state == 0xa || hero->state == 0x10) && hero->state_frames >= 0x1a && hero->f2FA != 0) {
			hero->jump_glide_delay_frames = 0x14;
		}
		{
			s32 wait = hero->state == 0x10 ? 8 : 0x14;
			s32 n;
			if (hero->state == 0xe && hero->ground_distance > 4.0f) {
				if (hero->jump_falling == 0 && hero->anim_speed < 1.3f) {
					Delt(&hero->anim_speed, 1.3f, 0.1f);
				}
				wait = 0x11;
				hero->jump_glide_delay_frames = 0x11;
			}
			n = hero->state_frames - 4;
			n = n < 2 ? 2 : n;
			n = n > 0x1e ? 0x1e : n;
			if (hero->jump_landed_frames == 0 && hero->jump_blocks_air_moves == 0) {
				if (PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), n, 0, hero->pad) != 0 || hero->state == 0xe || hero->state == 0xf || hero->state == 0xd) {
				if (hero->state != 0xe && (hero->f438 == 0 || (hero->ground_distance < 0.4f) == 0) && hero->jump_can_double != 0
					&& hero->state_frames >= 0xb && (hero->jump_falling == 0 || (hero->ground_distance > 0.7f && fabs_asm(RelativeZComponent(hero, &hero->velocity)) < 0.09666667f))) {
					hero->methods->set_state(hero, 0xe, 1, 0, 1);
				} else if (hero->f2E2C == 0 && (hero->pad->held_buttons & Pad_MappedPad(0x40, hero->player_index)) && wait < hero->state_frames && hero->jump_glide_delay_frames < hero->state_frames) {
					f32 h = 0.6f;
					if (hero->state == 9 || hero->state == 7) {
						h = 1.0f;
					}
					if (hero->state == 0xe) {
						h = 1.5f;
					}
					if (h < hero->ground_distance) {
						hero->methods->set_state(hero, 8, 1, 0, 1);
					}
				}
				}
			}
		}
		if (hero->ledge_found != 0 && hero->state != 0xb) {
			hero->methods->set_state(hero, 0x17, 1, 0, 1);
		}
		break;
	}
	case 0x90:
		if (hero->state_frames >= 0x29) {
			if (hero->health <= 0.0f) {
				hero->methods->set_state(hero, 0x39, 1, 0, 1);
			} else {
				hero->methods->set_state(hero, 0, 1, 0, 1);
			}
		}
		break;
	case 0x16:
		if (hero->anim_frame > 16.0f && hero->airborne_frames != 0 && hero->ground_distance > 1.0f) {
			if (hero->previous_state == 0x8f) {
				if (hero->health <= 0.0f) {
					hero->methods->set_state(hero, 0x76, 1, 0, 1);
					break;
				}
				hero->methods->set_state(hero, 0x8f, 0, 0, 1);
				TransAnim(hero, 0x6f, 0, 11.0f, 0);
				break;
			}
			hero->methods->set_state(hero, 6, 1, 0, 1);
			break;
		}
		if (hero->state_frames >= 0x1c) {
			if (hero->health <= 0.0f) {
				if (hero->death_surface != 0) {
					hero->methods->set_state(hero, 0x7b, 1, 0, 1);
				} else if (hero->previous_state == 0x8f) {
					hero->methods->set_state(hero, 0x76, 1, 0, 1);
				} else {
					hero->methods->set_state(hero, 0x39, 1, 0, 1);
				}
				break;
			}
			if (hero->crouch_kept != 0) {
				hero->methods->set_state(hero, 0x1d, 1, 0, 1);
				break;
			}
			if (hero->previous_state == 0x8f) {
				hero->methods->set_state(hero, 0x8f, 1, 0, 1);
				break;
			}
			ScaleMotion(hero, 0.2f);
			hero->methods->set_state(hero, 0, 0, 0, 1);
		}
		break;
	case 0x8e:
		if (hero->anim_flags & 2) {
			TransAnim(hero, 0x36, 0, 2.0f, 0);
		}
		if (hero->state_frames >= 0x3d || (hero->is_local == 0 && hero->state_frames >= 0x29)) {
			Death(hero, 0);
		}
		break;
	case 0x1:
	case 0x1d: {
		s32 now;

		if (hero->airborne_frames >= 5 && hero->ground_distance > 0.4f) {
			if (hero->previous_state != 8 || hero->state_frames >= 0xf) {
				hero->methods->set_state(hero, 6, 1, 0, 1);
			}
			break;
		}
		if (hero->crouch_throwing != 0) {
			if (hero->anim_frame > 34.0f || hero->gadgets[0].item_id != 1) {
				hero->crouch_throwing = 0;
			}
			if (MayaFrameTrigger(hero, 32.0f) != 0) {
				ThrowWrench(hero);
			}
			break;
		}
		now = hero_moby->anim_id;
		if (now != CoreIdle(hero, 0) && (hero->anim_flags & 2) && !firing(hero)) {
			hero->is_firing = 0;
			TransAnim(hero, CoreIdle(hero, 0), 0, -2.0f, 0);
		}
		if (hero->f2658 == 0 || hero->f2662 != 0) {
			if (hero->crouched == 0) {
				Pad_MappedPad(8, hero->player_index);
			}
			if (!(hero->pad->held_buttons & Pad_MappedPad(8, hero->player_index)) && hero->moby->anim_id != 0 && hero->moby->anim_id != 6) {
				hero->crouched = 0;
			}
		}
		if (!(hero->pad->held_buttons & Pad_MappedPad(4, hero->player_index)) || (hero->is_local != 0 && GUI_IsRadarSelectActive(hero->methods->get_player_index(hero)) != 0)) {
			s32 want;
			s32 frames;

			Pad_MappedPad(8, hero->player_index);
			if (bootSettings.fA8[hero->player_index] != 0) {
				hero->crouch_delay = 0x14;
			}
			hero->methods->set_state(hero, 0, 0, 0, 1);
			want = CoreIdle(hero, 1);
			if (hero->gadgets[0].item_id == 1) {
				want = hero->gadgets[0].f1A == 0 ? want : 0x2d;
			}
			frames = hero->moby->anim_id == 0x2d ? 0xc : 8;
			if (hero->moby->anim_id != want) {
				if (want == 0x2d) {
					hero->methods->set_state(hero, 0x15, 1, 0, 1);
					TransAnim(hero, 0x2d, 1, frames, 0);
				} else {
					TransAnim(hero, want, 0, frames, 0);
				}
			}
			ScreenColorEffect[0] = 0;
		}
		break;
	}
	case 0x1f:
		if (hero->gadgets[0].moby != NULL && hero->f64C == 0 && hero->anim_frame > 20.0f) {
			hero->methods->set_state(hero, 0, 0, 0, 1);
		}
		break;
	case 0x22:
		if (hero->anim_frame > 19.0f && PadRingBitsOn(Pad_MappedPad(0x40, hero->player_index), 0xb, 0, hero->pad) != 0) {
			Pad_MappedPad(8, hero->player_index);
			hero->methods->set_state(hero, 7, 1, 0, 1);
			break;
		}
		if (hero->anim_frame >= 21.0f) {
			hero->methods->set_state(hero, 0, 0, 0, 1);
		}
		break;
	}
end:
	if (previous_state_type != hero->state_type) {
		KillLoopingSounds(hero);
	}
	if (previous_sub_state != hero->sub_state) {
		hero->f378 = 0;
	}
	if (previous_anim != hero_moby->anim_id) {
		hero->f37C = 0;
	}
}
