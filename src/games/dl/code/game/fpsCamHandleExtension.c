// GAME_EXTRA_FLAGS: -ffast-math -mvu0-use-vf0-vf7
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/camera_place_around_pivot.c and include/vu0.h.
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

static inline s128 vu0_z_and_zero(f32 z)
{
	s128 pair;
	s32 a;
	s32 b;
	__asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,!F"(0.0f), "r,r"(z));
	return pair;
}

static inline s128 vu0_quad_floats(f32 lo, f32 hi)
{
	s128 pair;
	s32 a;
	s32 b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
	return pair;
}
#define vu0_join(xy, zw)                                                 \
	__extension__({                                                      \
		s128 v_;                                                        \
		__asm__("pcpyld %0, %1, %2" : "=r"(v_) : "r"(zw), "r"(xy));      \
		v_;                                                              \
	})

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

#define vu0_turn_row(v, x, y, z, acc)                                                    \
	({                                                                               \
		s128 r_;                                                                    \
		__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v));            \
		__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); \
		__asm__("vmaddz.xyzw %0, %2, %3z" : "=j"(r_) : "l"(acc), "j"(z), "j"(v));    \
		r_;                                                                          \
	})

static inline s128 vu0_resize_by(const s128 *v, f32 length, s128 weight)
{
	s128 out;
	s128 r;
	s128 sum;
	s128 saved[2];
	s32 bits;
	s32 q;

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

typedef struct moby {
	/* 0x00 */ u8 pad0[0xac];
	/* 0xac */ u8 *pvars;
	/* 0xb0 */ u8 padB0[0xbc - 0xb0];
	/* 0xbc */ s16 classId;
} moby_t;

typedef struct player {
	/* 0x00 */ u8 pad0[0x1afc];
	/* 0x1afc */ f32 camera_height;
	/* 0x1b00 */ u8 pad1B00[0x22f0 - 0x1b00];
	/* 0x22f0 */ moby_t *weapon_moby;
	/* 0x22f4 */ u8 pad22F4[0x2318 - 0x22f4];
	/* 0x2318 */ s32 weapon_id;
} player_t;

typedef struct camera {
	/* 0x00 */ s128 m[3];
	/* 0x30 */ s128 pos;
	/* 0x40 */ u8 pad40[0xbc - 0x40];
	/* 0xbc */ void *moby;
	/* 0xc0 */ s128 offset;
	/* 0xd0 */ f32 angles[4];
	/* 0xe0 */ u16 flags;
	/* 0xe2 */ u8 padE2[0x124 - 0xe2];
	/* 0x124 */ f32 distance;
	/* 0x128 */ f32 speed;
	/* 0x12c */ u8 pad12C[4];
	/* 0x130 */ player_t *player;
} camera_t;

typedef struct hit {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ moby_t *moby;
	/* 0x1c */ u8 pad1C[4];
	/* 0x20 */ s128 point;
	/* 0x30 */ s128 center;
} hit_t;

f32 kFpsCameraRadius = 0.4f;
f32 kFpsCameraExtRadius = 0.2f;
extern hit_t CollOutput;
extern s128 CollOutputIP;
extern s128 CollOutputPush;

extern s32 CollLine_Fix(s128 *, s128 *, s32, void *, s32);
extern s32 CollMobysSphere_Fix(s128 *, f32, s32, void *, s32);
extern s32 CollCameraLine(s128 *, s128 *);
extern f32 CollMovingSphere(f32, s128, s128, s32, void *);
extern void OrganicDelt(f32 *, f32 *, f32, f32, f32, f32);

/* The length of a vector. */

static inline f32 length_of(s128 v)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The length of a vector, for a sum that shares ACC. */

static inline f32 length_acc(s128 v)
{
	s128 saved[2];
	s32 acc;
	s128 sum = vu0_sum_acc(vu0_square(v), vu0_ones(), acc);

	return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The squared length of a vector. */

static inline f32 squared(s128 v)
{
	s128 saved[2];
	s32 acc;
	s128 sum = vu0_sum_acc(vu0_square(v), vu0_ones(), acc);
	saved[0] = sum;
	return vu0_read_x(sum);
}

/* The three rows of a turn by three angles. */

static inline void euler_rows(s128 *rows, const f32 *angle)
{
	s128 lanes;
	s128 xy;
	f32 sc[2];
	s32 vf15;
	f32 sx;
	f32 cx;
	f32 sy;
	f32 cy;
	f32 sz;
	f32 cz;
	f32 sxsy;
	f32 cxsy;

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
	rows[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
	rows[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
	xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
	rows[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* Places a camera for an eye point and the point it turns about: pulls the eye in where the way from that point hits something and, if
 * the camera has an offset, puts it that far back, shortening the distance smoothly around obstacles. */

GAME_SECTION(FPSCam_HandleExtension) void FPSCam_HandleExtension(camera_t *camera, s128 eye, s128 pivot)
{
	s128 back;
	s128 near;
	s128 beside;
	s128 start = eye;
	player_t *player = camera->player;
	f32 length = length_of(camera->offset);
	f32 distance = length;

	if (player->camera_height < 1.15f) {
		if (fabs_asm(squared(vu0_sub_xyz(eye, pivot))) > 0.01f) {
			f32 reach = CollMovingSphere(kFpsCameraRadius, pivot, eye, 0x10004, camera->moby);

			if (reach < 1.0f) {
				if (CollOutput.moby == 0 || reach > 0.0f)
					eye = CollOutput.center;
			}
		}
	}
	if (length == 0.0f) {
		camera->pos = eye;
		return;
	}
	if (camera->flags & 4) {
		camera->flags &= ~4;
		OrganicDelt(&camera->distance, &camera->speed, 0.0f, 0.022222223f, 0.044444446f, 1.3333334f);
	} else {
		back = vu0_turn(camera->offset, camera->m);
		back = vu0_resize_at(&back, length + 0.5f);
		back = vu0_add_xyz(back, start);
		if (CollLine_Fix(&eye, &back, 4, camera->moby, 0)) {
			const s128 *at = &CollOutput.point;
			s128 point = *at;

			if (CollOutput.moby != 0 && CollOutput.moby->classId != 0xd54 && CollOutput.moby->classId != 0x268b && CollOutput.moby->classId != 0x2667 &&
				CollMobysSphere_Fix(&camera->pos, 0.51f, 0, camera->moby, 0)) {
				distance = length_acc(vu0_sub_xyz(start, point)) - 0.5f;
			} else if (CollLine_Fix(&eye, &back, 2, camera->moby, 0)) {
				if (CollOutput.moby == 0 || CollOutput.moby->classId != 0x2667)
					distance = length_acc(vu0_sub_xyz(start, CollOutput.point)) - 0.5f;
			}
			if (distance < 0.0f) {
				camera->pos = eye;
				return;
			}
		}
		if (CollCameraLine(&eye, &back)) {
			distance = length_acc(vu0_sub_xyz(start, CollOutputIP)) - 0.5f;
			if (distance < 0.0f) {
				camera->pos = eye;
				return;
			}
		}
		if (distance < camera->distance) {
			camera->distance = distance;
			camera->speed = 0.0f;
		} else if (distance > camera->distance) {
			camera->speed = camera->speed > 0.0f ? camera->speed : 0.0f;
			OrganicDelt(&camera->distance, &camera->speed, distance, 0.0055555557f, 0.0055555557f, 0.33333334f);
		}
	}
	camera->pos = vu0_turn(camera->offset, camera->m);
	near = vu0_copy(vu0_resize_at(&camera->pos, camera->distance - 1.0f));
	camera->pos = vu0_resize_at(&camera->pos, camera->distance);
	camera->pos = vu0_add_xyz(camera->pos, start);
	beside = vu0_add_xyz(near, eye);
	if (player->weapon_id == 0xd && player->weapon_moby->pvars[0x12]) {
		if (CollMovingSphere(kFpsCameraExtRadius, beside, camera->pos, 0x20004, camera->moby) < 1.0f)
			camera->pos = CollOutputPush;
	}
	{
		s128 turn[3];
		s32 acc;

		euler_rows(turn, camera->angles);
		{
			s128 x = camera->m[0], y = camera->m[1], z = camera->m[2];

			camera->m[0] = vu0_turn_row(turn[0], x, y, z, acc);
			camera->m[1] = vu0_turn_row(turn[1], x, y, z, acc);
			camera->m[2] = vu0_turn_row(turn[2], x, y, z, acc);
		}
	}
}
