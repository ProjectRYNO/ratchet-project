// GAME_EXTRA_FLAGS: -ffast-math -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/camera/camera_apply_shake.c and include/vu0.h, include/vu0_fixed.h.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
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
static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	__asm__("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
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
static inline s128 vu0_w_float(f32 w)
{
	u64 zw;
	s32 a;
	__asm__("dsll32 %1, %2, 0" : "=&r"(a), "=r"(zw) : "r"(w));
	return vu0_upper(zw);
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
#define vu0_quat_rows(rows, q, state, acc)                                                         \
	{                                                                                              \
		s32 in_;                                                                                   \
		__asm__("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15");                             \
		__asm__("vcallms 0xd28\n\tvnop"                                                            \
				: "=h"(state), "=l"(acc) : "0"(in_) : "vf27", "vf28", "vf29");                     \
		__asm__("sqc2 $vf27, %0" : "=m"((rows)[0]) : "h"(state));                                  \
		__asm__("sqc2 $vf28, %0" : "=m"((rows)[1]) : "h"(state), "m"((rows)[0]));                  \
		__asm__("sqc2 $vf29, %0" : "=m"((rows)[2]) : "h"(state), "m"((rows)[1]));                  \
	}

#define vu0_quat_turn_row(v, state, acc)                                                           \
	__extension__({                                                                                \
		s128 r_, v_ = (v);                                                                        \
		__asm__("vmulax.xyzw ACC, $vf27, %1x" : "=l"(acc) : "j"(v_), "h"(state));                  \
		__asm__("vmadday.xyzw ACC, $vf28, %2y" : "=l"(acc) : "0"(acc), "j"(v_), "h"(state));       \
		__asm__("vmaddz.xyzw %0, $vf29, %2z" : "=&j"(r_) : "l"(acc), "j"(v_), "h"(state));         \
		r_;                                                                                        \
	})

#define vu0_sum4_acc(v, weight, acc)                                         \
	__extension__({                                                          \
		s128 sum_, v_ = (v), weight_ = (weight);                            \
		__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_));              \
		__asm__("vmaddaz.x ACC, %1, %2z"                                     \
				: "+l"(acc) : "j"(weight_), "j"(v_));                        \
		__asm__("vmaddw.x %0, %1, %2w"                                       \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc));             \
		sum_;                                                                \
	})

static inline f32 vec_w_r(s128 v)
{
	s128 upper, bits;
	f32 w;

	__asm__("pcpyud %1, %3, %3\n\tprot3w %0, %1\n\tmove %2, %0" : "=&r"(bits), "=r"(upper), "=r"(w) : "r"(v));
	return w;
}
static inline void qzero_r(void *p)
{
	register s128 zero __asm__("$0");
	*(s128 *)p = zero;
}

static inline s128 vu0_zero_r(void)
{
	register s128 zero __asm__("$0");
	return zero;
}
static inline s128 vu0_resize4(s128 v, f32 length)
{
	s128 r, scale, sum;
	s128 saved[2];
	s32 acc, q, bits;

	scale = vu0_move_x(length);
	sum = vu0_sum4_acc(vu0_mul(v, v), vu0_ones(), acc);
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

typedef struct source {
	/* 0x00 */ u8 pad00[0x86];
	/* 0x86 */ s16 kind;
} source_t;

typedef struct cam {
	/* 0x00 */ s128 position;
	/* 0x10 */ u8 pad10[0x40];
	/* 0x50 */ source_t *source;
	/* 0x54 */ u8 pad54[0x33c];
	/* 0x390 */ s128 matrix[3];
	/* 0x3c0 */ u8 pad3C0[0xb0];
} cam_t;

typedef struct shake {
	/* 0x00 */ f32 strength;
	/* 0x04 */ f32 value;
	/* 0x08 */ s32 timer;
	/* 0x0c */ s32 duration;
} shake_t;

extern cam_t GameCamera[];
f32 CAM_SHAKE_TILT_SPEED = 2001.0f;
extern f32 FastWrapRot(f32);
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern s32 FastDecTimer(s32 *);

/* The quaternion of a turn about a unit axis, given the sine of half the angle. */
static inline s128 quat_of_sine(s128 axis, f32 sine)
{
	s128 w = vu0_w_float(sqrt_asm(1.0f - sine * sine));
	s128 r = vu0_resize4(axis, sine);

	return vu0_set_w(r, vu0_w_float(vec_w_r(w)));
}

/* Turns the three rows of m by the quaternion q. */
static inline void spin_basis(s128 *m, s128 q)
{
	s128 rows[3];
	s128 x, y, z;
	s32 state, acc;

	x = m[0];
	y = m[1];
	z = m[2];
	vu0_quat_rows(rows, q, state, acc);
	m[0] = vu0_quat_turn_row(x, state, acc);
	m[1] = vu0_quat_turn_row(y, state, acc);
	m[2] = vu0_quat_turn_row(z, state, acc);
}

/* Applies one of a player's camera shakes for this frame and counts its timer down: mode 0 moves the camera along its third axis, mode 1 along its first, mode 2 rolls it about the first axis. Camera type 6 cancels the shake. */
GAME_SECTION(HandleCameraShake) void HandleCameraShake(s32 player, shake_t *shake, s32 mode)
{
	cam_t *cam = &GameCamera[player];
	f32 ratio, cube, elapsed, fade, angle, phase;
	s128 offset;

	if (cam->source && cam->source->kind == 6) {
		shake->timer = 0;
		shake->duration = 0;
	} else if (shake->timer != 0) {
		if (shake->duration < shake->timer) {
			shake->duration = shake->timer;
		}
		FastDecTimer(&shake->timer);
		ratio = (f32)shake->timer / (f32)shake->duration;
		switch (mode) {
		case 0:
			shake->value = shake->strength * FastCos(FastWrapRot((f32)shake->timer * 2.0f)) * ratio * ratio;
			offset = vu0_resize_copy(cam->matrix[2], shake->value);
			cam->position = vu0_add_xyz(cam->position, offset);
			break;
		case 1:
			shake->value = shake->strength * FastCos(FastWrapRot((f32)shake->timer * 2.0f)) * ratio * ratio;
			offset = vu0_resize_copy(cam->matrix[0], shake->value);
			cam->position = vu0_add_xyz(cam->position, offset);
			break;
		case 2: {
			f32 rate = 60.0f;

			cube = ratio * ratio * ratio;
			elapsed = (f32)(shake->duration - shake->timer) / rate;
			angle = CAM_SHAKE_TILT_SPEED * 0.017453292f;
			phase = elapsed * angle - angle * 10.0f;
			fade = elapsed * 6.0f;
			fade = fade < 1.0f ? fade : 1.0f;
			shake->value = shake->strength * FastSin(FastWrapRot(phase)) * cube * fade;
			spin_basis(cam->matrix, quat_of_sine(cam->matrix[0], shake->value));
			break;
		}
		}
	} else {
		shake->duration = 0;
	}
}
