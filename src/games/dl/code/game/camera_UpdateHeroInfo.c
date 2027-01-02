// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf7
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/camera/camera_update_tracking.c and include/vu0.h.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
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

#define vu0_sum_acc(v, weight, acc)                                          \
	__extension__({                                                          \
		s128 sum_, v_ = (v), weight_ = (weight);                            \
		__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_));              \
		__asm__("vmaddz.x %0, %1, %2z"                                       \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc));             \
		sum_;                                                                \
	})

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
static inline f32 vu0_lane_x(s128 v)
{
	f32 r;
	__asm__("lwc1 %0, %1" : "=f"(r) : "m*r"(v));
	return r;
}
static inline f32 vu0_lane_y(s128 v)
{
	f32 r;
	s32 a;
	__asm__("lwc1 %0, 4+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
	return r;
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
static inline s128 vu0_sqrt(s128 sum, s128 *saved)
{
	s128 root;
	s32 q;
	saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
}
static inline s128 vu0_sqrt_in_slot(s128 sum, s128 *saved)
{
	s128 root;
	saved[0] = sum; __asm__("vsqrt Q, %1x" : "=m"(saved[1]) : "j"(sum)); __asm__("vwaitq" : : "m"(saved[1])); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "m"(saved[1])); saved[1] = root;
	return root;
}
static inline void vu0_store_x_star(f32 *dst, s128 v)
{
	s128 a;
	__asm__("sw %2, %0" : "=m"(*dst), "=r"(a) : "*r"(v));
}

typedef struct floats {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
	/* 0x08 */ f32 z;
	/* 0x0c */ f32 w;
} floats_t;

typedef struct hero {
	/* 0x00 */ u8 pad0[0x40];
	/* 0x40 */ union { s128 q; floats_t f; } position;
	/* 0x50 */ u8 pad50[8];
	/* 0x58 */ f32 f58;
	/* 0x5c */ u8 pad5C[0x24];
	/* 0x80 */ s128 f80;
	/* 0x90 */ u8 pad90[0x6c];
	/* 0xfc */ s32 fFC;
	/* 0x100 */ s32 f100;
} hero_t;

typedef struct cameraTracking {
	/* 0x00 */ f32 smoothed_x;
	/* 0x04 */ f32 smoothed_y;
	/* 0x08 */ f32 smoothed_height;
	/* 0x0c */ f32 fC;
	/* 0x10 */ f32 f10[4];
	/* 0x20 */ s128 down;
	/* 0x30 */ s128 f30;
	/* 0x40 */ s128 f40;
	/* 0x50 */ s128 f50;
	/* 0x60 */ s128 last_hero_position;
	/* 0x70 */ s128 movement;
	/* 0x80 */ s128 across_direction;
	/* 0x90 */ s128 along_movement;
	/* 0xa0 */ f32 movement_distance;
	/* 0xa4 */ f32 across_distance;
	/* 0xa8 */ f32 along_distance;
	/* 0xac */ f32 value_history[5];
	/* 0xc0 */ u8 padC0[0x30];
} cameraTracking_t;

typedef struct mode {
	/* 0x00 */ u8 pad0[0x86];
	/* 0x86 */ s16 f86;
} mode_t;

typedef struct camera {
	/* 0x00 */ u8 pad0[0x50];
	/* 0x50 */ mode_t *mode;
	/* 0x54 */ u8 pad54[0xc];
	/* 0x60 */ cameraTracking_t track;
	/* 0x150 */ hero_t hero;
	/* 0x260 */ u8 pad260[0x210];
} camera_t;

extern camera_t GameCamera[];
f32 D_21EA54 = 0.2f;
f32 D_21EA58 = 0.015f;
f32 CAM_USER_HEROUP_FPS_GAIN = 0.011f;
extern s128 Cam_InterpVecs(s128, s128, s128 *, f32, f32, f32);
extern f32 Cam_InterpValues(f32 *, f32, f32, f32, f32, f32);

/* The dot product of two vectors. */
static inline f32 dot(s128 a, s128 b)
{
	s128 saved[1];
	s32 acc;
	s128 sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

	saved[0] = sum;
	return vu0_read_x(sum);
}

/* The length of a vector. */
static inline f32 length_of(s128 v)
{
	s128 saved[2];
	s32 acc;
	s128 root = vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved);

	return vu0_read_x(root);
}

/* A vector times a number. */
static inline s128 scaled(s128 v, f32 k)
{
	return vu0_scale_xyz(v, vu0_float_x(k));
}

static inline s128 length_quad(s128 v)
{
	s128 saved[2];
	s32 acc;

	s128 ones = vu0_ones();
	s128 sum = vu0_sum_acc(vu0_mul(v, v), ones, acc);

	return vu0_sqrt_in_slot(sum, saved);
}

/* Every coordinate moved by the same amount. */
static inline s128 nudge(s128 v, s128 by)
{
	__asm__("vaddx.xyz %0, %0, %1x" : "+j"(v) : "j"(by));
	return v;
}

/* Updates a player's camera tracking: a smoothed down direction, the hero's movement split into parts along and across it, a smoothed height and a short history of one hero value. */
GAME_SECTION(Camera_UpdateHeroInfo) void Camera_UpdateHeroInfo(s32 player, s32 reset)
{
	camera_t *camera = &GameCamera[player];
	hero_t *hero = &camera->hero;
	cameraTracking_t *track = &camera->track;
	s128 down = vu0_resize_copy(hero->f80, -1.0f);
	s128 last;
	s32 i;

	track->f40 = track->f30;
	track->f30 = down;
	if (reset != 0) {
		track->down = down;
		track->f50 = 0;
	} else {
		f32 stiffness, damping;

		if (dot(track->down, down) < -0.98f) {
			down = nudge(down, vu0_const_x(0x3e4ccccd));
		}
		stiffness = D_21EA58;
		damping = D_21EA54;
		if (camera->mode->f86 == 0x20) {
			stiffness = damping = CAM_USER_HEROUP_FPS_GAIN;
		}
		track->down = Cam_InterpVecs(track->down, down, &track->f50, stiffness, damping, 0.0f);
		vu0_normalize(&track->down);
	}
	last = track->last_hero_position;
	track->movement = vu0_sub_xyz(hero->position.q, last);
	vu0_store_x_star(&track->movement_distance, length_quad(track->movement));
	track->along_distance = dot(track->movement, down);
	track->along_movement = vu0_resize_at(&down, track->along_distance);
	track->across_direction = vu0_sub_xyz(track->movement, track->along_movement);
	track->across_distance = length_of(track->across_direction);
	track->across_direction = scaled(track->across_direction, 1.0f / track->across_distance);
	track->last_hero_position = hero->position.q;
	if (hero->fFC != 0x50 || hero->f100 == 0x11) {
		s128 position = hero->position.q;
		f32 x = vec_x(position);
		f32 y = vec_y(position);

		f32 z = Cam_InterpValues(track->f10, track->smoothed_height, vec_z(position), 0.0075f, 0.175f, 0.0f);

		track->smoothed_x = x;
		track->smoothed_y = y;
		track->smoothed_height = z;
		track->fC = hero->position.f.z;
	} else {
		track->smoothed_x = vu0_lane_x(hero->position.q);
		track->smoothed_y = vu0_lane_y(hero->position.q);
	}
	for (i = 0; i < 4; i++) {
		track->value_history[i] = track->value_history[i + 1];
	}
	track->value_history[i] = hero->f58;
}
