// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf8

// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC rac4-decomp contributors
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/camera/camera_get_orbit_angles.c, src/game/camera/camera_update_orbit_blend.c and include/vu0.h.
 * ProjectRYNO types, section and symbol bindings. See drawCamera.LICENSE.
 */
#include "common.h"
#include "types.h"
#include "game_section.h"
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

static inline s128 vu0_sum_slot_xyz(s128 v, s128 weight, s128 *slot)
{
	s128 sum;
	__asm__("vadday.x ACC, %1, %1y" : "=m"(*slot) : "j"(v));
	__asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "m"(*slot));
	return sum;
}
#define vu0_sum_acc(v, weight, acc)                                          \
	__extension__({                                                          \
		s128 sum_, v_ = (v), weight_ = (weight);                            \
		__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_));              \
		__asm__("vmaddz.x %0, %1, %2z"                                       \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc));             \
		sum_;                                                                \
	})

static inline s128 vu0_root2_x(void)
{
	s128 x;
	s32 word;
	__asm__("lui %0, 0x3FB5" : "=r"(word));
	__asm__("ori %0, %0, 0x4F3" : "+r"(word));
	__asm__("qmtc2 %1, %0" : "=j"(x) : "r"(word));
	return x;
}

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
#define vu0_c60_apart(angle, vf15)                                           \
	__extension__({                                                          \
		s128 word_;                                                         \
		s128 lanes_;                                                        \
		__asm__("mfc1 %0, %1" : "=r"(word_) : "f"(angle));                   \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(word_) : "vf15");    \
		__asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
				: "=r"(lanes_) : "h"(vf15) : "vf15", "lo");            \
		lanes_;                                                              \
	})

static inline s128 vu0_sqrt_slot_into(s128 sum, s128 *slot, s128 squares)
{
	s128 root;

	__asm__("vsqrt Q, %0x" : : "j"(sum));
	*slot = sum;
	__asm__("vwaitq" : : );
	__asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "0"(squares));
	return root;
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
typedef struct orbitPosition {
	/* 0x00 */ f32 yaw;
	/* 0x04 */ f32 pitch;
	/* 0x08 */ f32 distance;
} orbitPosition_t;

extern f32 FastArcSin(f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static inline s128 unit_of(s128 v)
{
	s128 r = v;

	vu0_normalize(&r);
	return r;
}

static inline s128 dot_x(s128 a, s128 b)
{
	s128 saved[1];
	s128 sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

	saved[0] = sum;
	return sum;
}

static inline s128 root_of(s128 sum)
{
	s128 saved[2];
	return vu0_sqrt(sum, saved);
}

static inline f32 cameraOrbit_dot(s128 a, s128 b)
{
	return vu0_read_x(dot_x(a, b));
}

static inline s128 length_into(s128 v)
{
	s128 saved[2];
	s128 sum = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());

	saved[1] = vu0_sqrt_slot_into(sum, saved, sum);
	return saved[1];
}

static inline s128 keep(s128 sum)
{
	s128 saved[1];

	saved[0] = sum;
	return sum;
}

/* The quaternion of a turn around an axis. */
static inline void cameraOrbit_axis_quat(s128 *quat, s128 axis, f32 angle)
{
	s128 unit = unit_of(axis);
	s32 vf15;
	s128 lanes = vu0_c60_apart(angle * 0.5f, vf15);
	*quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static inline void turn_about(s128 *out, s128 in, s128 axis, f32 angle)
{
	s128 quat;
	cameraOrbit_axis_quat(&quat, axis, angle);
	*out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

/* The yaw, pitch and distance of a point as seen from a place with three axes. */
GAME_SECTION(Camera_Pos2Polar3d) void Camera_Pos2Polar3d(orbitPosition_t *orbit, s128 *target, s128 *origin, s128 *forward, s128 *side, s128 *up)
{
	s128 at = *origin, way = vu0_sub_xyz(*target, at);
	s128 flat = vu0_sub_xyz(way, vu0_resize_at(up, cameraOrbit_dot(way, *up)));
	s128 ahead;
	s128 unit;
	f32 angle, along, length;
	s32 acc;

	along = vu0_read_x(keep(vu0_sum_acc(vu0_mul(*forward, flat), vu0_ones(), acc)));
	length = vu0_read_x(root_of(vu0_sum_acc(vu0_mul(flat, flat), vu0_ones(), acc)));

	if (length == 0.0f) {
		length = 0.0001f;
	}
	along = along / length;
	angle = 1.5707964f - FastArcSin(along);
	unit = unit_of(flat);
	if (cameraOrbit_dot(*side, unit) < 0.0f) {
		angle = -angle;
	}
	orbit->yaw = angle;
	turn_about(&ahead, *forward, *up, angle);
	along = vu0_read_x(keep(vu0_sum_acc(vu0_mul(ahead, way), vu0_ones(), acc)));
	length = vu0_read_x(root_of(vu0_sum_acc(vu0_mul(way, way), vu0_ones(), acc)));
	if (length == 0.0f) {
		length = 0.0001f;
	}
	along = along / length;
	angle = -(1.5707964f - FastArcSin(along));
	unit = unit_of(way);
	if (cameraOrbit_dot(*up, unit) < 0.0f) {
		angle = -angle;
	}
	orbit->pitch = angle;
	vu0_store_x(&orbit->distance, length_into(way));
}

/* The orbit blend uses the same VU0 register profile as Camera_Pos2Polar3d.
 * Keeping them together also preserves the retail spill slots for zero and one. */
static inline s128 vu0_cross_xyz(s128 old, s128 a, s128 b)
{
	s128 r;
	s32 acc;
	__asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	__asm__("vopmsub.xyz %0, %2, %3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(old));
	return r;
}
static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	__asm__("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}
static inline s32 plzcw_asm(s32 x)
{
	s32 r;
	__asm__("plzcw %0, %1" : "=r"(r) : "r"(x));
	return r;
}

static inline s32 abs_asm(s32 x)
{
	__asm__(".set push\n\t.set noreorder\n\tblezl %0, 1f\n\tsub %0, $0, %0\n\t.set pop\n1:" : "+r"(x));
	return x;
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

#define vu0_quat_rows_held(rows, q, acc)                                       \
	{                                                                          \
		register s128 x_ __asm__("vf27");  \
		register s128 y_ __asm__("vf28");  \
		register s128 z_ __asm__("vf29");  \
		s32 in_;                                                               \
		__asm__("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15");         \
		__asm__("vcallms 0xd28\n\tvnop"                                        \
				: "=l"(acc), "=j"(x_), "=j"(y_), "=j"(z_) : "h"(in_));         \
		(rows)[0] = x_;                                                        \
		(rows)[1] = y_;                                                        \
		(rows)[2] = z_;                                                        \
	}

#define vu0_spin_back_acc(v, q, acc)                                                \
	__extension__({                                                                 \
		s128 v_ = (v), q_ = (q), t_;                                               \
		__asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q_), "j"(v_));          \
		__asm__("vmsubaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v_), "j"(q_));         \
		__asm__("vopmsub.xyz %0, %2, %3" : "=j"(t_), "+l"(acc) : "j"(v_), "j"(q_)); \
		__asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q_), "j"(t_));          \
		__asm__("vmaddaw.xyz ACC, %1, $vf0w" : "+l"(acc) : "j"(v_));                \
		__asm__("vopmsub.xyz %0, %1, %2" : "+j"(v_) : "j"(t_), "j"(q_), "l"(acc));  \
		v_;                                                                         \
	})

#define vu0_resize_begin_acc(v, length, acc)                                                                        \
	__extension__({                                                                                                 \
		s128 out__, r__, sum__, weight__, saved__[2];                                                              \
		s32 bits__, state__;                                                                                        \
		weight__ = vu0_ones();                                                                                      \
		vu0_resize_begin(v, length, vu0_sum_acc(vu0_mul(out__, out__), weight__, acc), r__, out__, sum__, state__); \
		saved__[0] = sum__;                                                                                         \
		__asm__("qmfc2.ni %0, %1" : "=r"(bits__) : "j"(sum__));                                                     \
		if (bits__) {                                                                                               \
			__asm__("vwaitq" : : "h"(state__));                                                                     \
			__asm__("vmulq.xyz %0, %0, Q" : "=j"(out__), "=h"(state__) : "0"(r__));                                 \
		} else {                                                                                                    \
			__asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out__));                                                       \
		}                                                                                                           \
		out__;                                                                                                      \
	})

typedef struct moby {
	/* 0x00 */ u8 pad0[0xc0];
	/* 0xc0 */ s128 basis[3];
} moby_t;

typedef struct camera {
	/* 0x00 */ s128 f0[4];
	/* 0x40 */ u8 pad40[0x94 - 0x40];
	/* 0x94 */ s32 player_index;
} camera_t;

typedef struct cameraOrbitBlend {
	/* 0x00 */ f32 yaw;
	/* 0x04 */ f32 pitch;
	/* 0x08 */ f32 distance;
	/* 0x0c */ s32 frames_left;
	/* 0x10 */ f32 f10;
	/* 0x14 */ s32 f14;
	/* 0x18 */ u8 pad18[8];
	/* 0x20 */ s128 f20;
	/* 0x30 */ s128 f30;
	/* 0x40 */ s128 rotation;
	/* 0x50 */ s128 position;
	/* 0x60 */ s128 f60;
} cameraOrbitBlend_t;

typedef struct cameraSeat {
	/* 0x00 */ u8 pad0[0x40];
	/* 0x40 */ s128 f40;
	/* 0x50 */ u8 pad50[0x80 - 0x50];
	/* 0x80 */ s128 f80;
	/* 0x90 */ u8 pad90[0xf0 - 0x90];
	/* 0xf0 */ moby_t *moby;
	/* 0xf4 */ u8 padF4[0x100 - 0xf4];
} cameraSeat_t;

typedef struct playerCamera {
	/* 0x00 */ s128 position;
	/* 0x10 */ u8 pad10[0x150 - 0x10];
	/* 0x150 */ cameraSeat_t seat;
	/* 0x250 */ u8 pad250[0x2b2 - 0x250];
	/* 0x2b2 */ u8 f2B2;
	/* 0x2b3 */ u8 pad2B3[0x390 - 0x2b3];
	/* 0x390 */ s128 f390[3];
	/* 0x3c0 */ u8 pad3C0[0x470 - 0x3c0];
} playerCamera_t;

extern playerCamera_t GameCamera[];

extern f32 MB_CosineInterpolate(f32, f32, f32);

extern f32 FastSubRots(f32, f32);
extern f32 FastAddRots(f32, f32);
extern f32 FastArcSin(f32);
extern void SetFromMat3(s128 *, s128 *);
extern s32 FastDecTimer(s32 *);

static inline void copy(s128 *dst, const s128 *src)
{
	*dst = *src;
}

/* A vector scaled to length 1; a zero vector stays zero. */

/* The x lane of the sum of three products. */
static inline f32 sum_of(s128 products)
{
	s128 saved[1];
	s128 sum;
	s32 acc;

	sum = vu0_sum_acc(products, vu0_ones(), acc);
	saved[0] = sum;
	return vu0_read_x(sum);
}

static inline f32 dot(s128 a, s128 b)
{
	return sum_of(vu0_mul(a, b));
}

/* The cross product of two vectors. */
static inline s128 cross_of(const s128 *a, const s128 *b)
{
	s128 second = *b, first = *a;

	return vu0_cross_xyz(first, second, first);
}

static inline s128 cross_with(s128 a, s128 b)
{
	return vu0_cross_xyz(a, b, a);
}

/* The quaternion of a turn about an axis of length 1. */
static inline s128 unit_quat(s128 axis, f32 angle)
{
	s32 vf15;
	s128 lanes = vu0_c60_apart(angle * 0.5f, vf15);

	s128 zero = vu0_clear();
	return vu0_sub_y_w(vu0_scale_xyz(axis, lanes), zero, lanes);
}

/* The quaternion of a turn about an axis of any length. */
static inline void axis_quat(s128 *quat, const s128 *axis, f32 angle)
{
	s128 unit;
	s128 *place = &unit;

	unit = *axis;
	vu0_normalize(place);
	*quat = unit_quat(unit, angle);
}

/* A vector turned by a quaternion. */
static inline s128 spin(s128 v, s128 quat)
{
	return vu0_spin_back(v, vu0_scale(quat, vu0_root2_x()));
}

/* A quaternion scaled for the turn. */
static inline s128 scaled(const s128 *quat)
{
	return vu0_scale(*quat, vu0_root2_x());
}

/* Turns the vector *v about an axis into *out. */
#define turn(out, v, axis, angle, acc)                                      \
	{                                                                       \
		s128 *out_ = (out);                                                \
		s128 in_ = *(v), quat_;                                            \
		axis_quat(&quat_, axis, angle);                                     \
		*out_ = vu0_spin_back_acc(in_, scaled(&quat_), acc);                     \
	}

/* FAKEMATCH: the disc saves $s0, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
s32 Camera_BlendCamsPolQuat(camera_t *cam, cameraOrbitBlend_t *blend) __attribute__((register_precision(s0, 128)));

/* Moves a camera blend that circles its subject on by one frame: eases yaw, pitch and distance, places the camera and turns its axes. Returns 1 when no frames are left. */
GAME_SECTION(Camera_BlendCamsPolQuat) s32 Camera_BlendCamsPolQuat(camera_t *cam, cameraOrbitBlend_t *blend)
{
	orbitPosition_t orbit;
	s128 centre, front, up, side, offset;
	playerCamera_t *view;
	cameraSeat_t *seat;
	f32 ease, yaw;
	s32 acc;

	if (blend->frames_left <= 0) {
		return 1;
	}
	view = &GameCamera[cam->player_index];
	seat = &view->seat;
	ease = 1.0f / MB_CosineInterpolate(1.0f, (f32)blend->f14, (f32)blend->frames_left * blend->f10);
	if (view->f2B2 == 2) {
		copy(&centre, &view->seat.f40);
		front = blend->f20;
		up = blend->f30;
		side = cross_of(&front, &up);
		Camera_Pos2Polar3d(&orbit, &cam->f0[3], &centre, &front, &side, &up);
	} else {
		copy(&centre, &cam->f0[3]);
		front = unit_of(seat->moby->basis[0]);
		up = unit_of(seat->moby->basis[2]);
		orbit.distance = 0.0f;
		orbit.pitch = 0.0f;
		orbit.yaw = 3.1415927f;
	}
	yaw = FastSubRots(orbit.yaw, blend->yaw);
	blend->yaw = FastAddRots(blend->yaw, yaw * ease);
	blend->pitch = FastAddRots(blend->pitch, FastSubRots(orbit.pitch, blend->pitch) * ease);
	blend->distance += (orbit.distance - blend->distance) * ease;
	offset = vu0_resize_at(&front, blend->distance);
	turn(&offset, &offset, &up, blend->yaw, acc);
	side = cross_of(&offset, &up);
	vu0_normalize(&side);
	turn(&offset, &offset, &side, blend->pitch, acc);
	blend->position = vu0_add_xyz(centre, offset);
	offset = vu0_resize_begin_acc(&front, orbit.distance, acc);
	turn(&offset, &offset, &up, orbit.yaw, acc);
	side = cross_of(&offset, &up);
	{ f32 tilt; vu0_normalize(&side); tilt = orbit.pitch; turn(&offset, &offset, &side, tilt, acc); }
	view->position = blend->position;
	{
		s128 basis[3];
		s128 flat, right, other, full, x, y, z;
		s128 *rows;
		f32 angle, sign, step;

		vu0_quat_rows_held(basis, blend->rotation, acc);
		flat = vu0_sub_xyz(cam->f0[0], vu0_scale_xyz(basis[2], vu0_float_x(sum_of(vu0_mul(basis[2], cam->f0[0])))));
		vu0_normalize(&flat);
		angle = 1.5707964f - FastArcSin(dot(basis[0], flat));
		if (dot(flat, basis[1]) < 0.0f) {
			angle = -angle;
		}
		if (fabs_asm(yaw) > 1.5707964f && ((yaw >= 0.0f && angle < 0.0f) || (yaw < 0.0f && angle >= 0.0f))) {
			if (angle < 0.0f) {
				angle += 6.2831855f;
			} else {
				angle -= 6.2831855f;
			}
		}
		step = angle * ease;
		if (fabs_asm(step) < 0.00001f) {
			right = basis[0];
			other = basis[1];
		} else {
			s128 quat = unit_quat(basis[2], step);

			right = vu0_spin_back_acc(basis[0], vu0_scale(quat, vu0_root2_x()), acc);
			other = vu0_spin_back_acc(basis[1], vu0_scale(quat, vu0_root2_x()), acc);
		}
		if (fabs_asm(angle) < 0.00001f) {
			full = basis[0];
		} else {
			full = spin(basis[0], unit_quat(basis[2], angle));
		}
		angle = 1.5707964f - FastArcSin(dot(full, cam->f0[0]));
		sign = dot(full, cam->f0[2]);
		if (sign >= 0.0f) {
			sign = 1.0f;
		} else {
			sign = -1.0f;
		}
		angle *= sign;
		angle *= ease;
		turn(&right, &right, &other, angle, acc);
		x = unit_of(right);
		y = cross_with(right, seat->f80);
		y = vu0_resize_at(&y, -1.0f);
		z = cross_with(y, right);
		rows = view->f390;
		rows[0] = x;
		rows[1] = y;
		rows[2] = z;
		SetFromMat3(&blend->f60, view->f390);
		blend->rotation = blend->f60;
		FastDecTimer(&blend->frames_left);
	}
	return 0;
}
