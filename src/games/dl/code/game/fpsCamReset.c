// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf15 -mno-split-addresses -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/hero/camera_place_at_heading.c and include/vu0.h, include/vu0_fixed.h.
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
#define vu0_call_c60(angle, vf15)                                            \
	__extension__({                                                          \
		s128 lanes_;                                                        \
		__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle));                  \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15");   \
		__asm__("vcallms 0xc60\n\tqmfc2.i %0, $vf15"                         \
				: "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo");      \
		lanes_;                                                              \
	})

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

static inline void qzero_r(void *p)
{
	register s128 zero __asm__("$0");
	*(s128 *)p = zero;
}

typedef struct camera {
	/* 0x00 */ s128 basis[3];
	/* 0x30 */ s128 position;
	/* 0x40 */ f32 f40;
	/* 0x44 */ f32 f44;
	/* 0x48 */ u8 pad48[0x18];
	/* 0x60 */ f32 f60;
	/* 0x64 */ s32 f64;
	/* 0x68 */ u8 pad68[0x18];
	/* 0x80 */ s32 f80;
	/* 0x84 */ u8 pad84[8];
	/* 0x8c */ s32 f8C;
	/* 0x90 */ u8 pad90[0x10];
	/* 0xa0 */ s128 fA0;
	/* 0xb0 */ s32 fB0;
	/* 0xb4 */ f32 pitch_max;
	/* 0xb8 */ f32 pitch_min;
	/* 0xbc */ u8 padBC[0x34];
	/* 0xf0 */ s128 view_direction;
	/* 0x100 */ u8 pad100[0x40];
	/* 0x140 */ s128 target_point;
} camera_t;

extern s128 D_222010;
extern void FPSCam_HandleExtension(camera_t *, s128, s128);
extern s128 GetVectorSphere(void *, f32, f32, f32);
/* A row (x, y, z, 0). */

static inline s128 make_row(f32 x, f32 y, f32 z)
{
	return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Three angles to the basis of the camera. */

static inline void euler_basis(camera_t *camera, const f32 *angle)
{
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
	camera->basis[0] = make_row(cy * cz, cy * sz, -sy);
	camera->basis[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
	camera->basis[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Points the camera along the given heading and pitch at the given place, and keeps the pitch
 * within the camera's limits. */

GAME_SECTION(FPSCam_Reset) void FPSCam_Reset(camera_t *camera, s128 *target, f32 yaw, f32 pitch)
{
	f32 angle[4];
	f32 limited;

	camera->f44 = 0.0f;
	qzero_r(&camera->fA0);
	camera->f40 = yaw;
	camera->f64 = 0;
	camera->f60 = pitch;
	angle[0] = 0.0f;
	angle[1] = pitch;
	angle[2] = yaw;
	angle[3] = 0.0f;
	euler_basis(camera, angle);
	camera->f80 = 0;
	camera->f8C = 0;
	camera->fB0 = 0;
	camera->position = *target;
	camera->target_point = *target;
	FPSCam_HandleExtension(camera, *target, *target);
	limited = camera->f60;
	limited = limited > camera->pitch_max ? camera->pitch_max : limited;
	limited = limited < camera->pitch_min ? camera->pitch_min : limited;
	camera->f60 = limited;
	camera->view_direction = GetVectorSphere(&D_222010, 1.0f, camera->f40, -camera->f60);
}
