// GAME_EXTRA_FLAGS: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf15
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/hero/camera_state_reset.c and include/vu0.h, include/vu0_fixed.h.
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
typedef union vec {
	/* 0x00 */ s128 q;
	/* 0x00 */ f32 f[4];
} vec_t;
struct cameraRadius {
	/* 0x00 */ f32 v;
} kFpsCameraRadius GAME_GP_DATA = {0.4f};

typedef struct heroCamera {
	/* 0x00 */ vec_t rows[3];
	/* 0x30 */ s128 position;
	/* 0x40 */ f32 yaw;
	/* 0x44 */ f32 roll;
	/* 0x48 */ f32 f48;
	/* 0x4c */ f32 f4C;
	/* 0x50 */ f32 f50;
	/* 0x54 */ f32 f54;
	/* 0x58 */ u8 pad58[4];
	/* 0x5c */ f32 f5C;
	/* 0x60 */ f32 pitch;
	/* 0x64 */ s32 f64;
	/* 0x68 */ f32 f68;
	/* 0x6c */ f32 f6C;
	/* 0x70 */ f32 f70;
	/* 0x74 */ f32 f74;
	/* 0x78 */ f32 f78;
	/* 0x7c */ f32 f7C;
	/* 0x80 */ s32 f80;
	/* 0x84 */ s16 f84;
	/* 0x86 */ s16 f86;
	/* 0x88 */ s32 f88;
	/* 0x8c */ s32 f8C;
	/* 0x90 */ u8 pad90[0x10];
	/* 0xa0 */ s128 fA0;
	/* 0xb0 */ s32 fB0;
	/* 0xb4 */ f32 fB4;
	/* 0xb8 */ f32 fB8;
	/* 0xbc */ void *excludeMoby;
	/* 0xc0 */ u8 padC0[0x30];
	/* 0xf0 */ s128 fF0;
	/* 0x100 */ u8 pad100[0x20];
	/* 0x120 */ f32 f120;
	/* 0x124 */ u8 pad124[8];
	/* 0x12c */ s32 f12C;
	/* 0x130 */ u8 pad130[4];
	/* 0x134 */ f32 pivot_sweep_radius;
	/* 0x138 */ s32 f138;
	/* 0x13c */ u8 pad13C[4];
	/* 0x140 */ s128 f140;
} heroCamera_t;
/* The rotation matrix of three angles. */

static inline void euler_matrix(vec_t *rows, f32 ax, f32 ay, f32 az)
{
	f32 t[2];
	s128 lanes;
	s32 vf15;
	s128 xy;
	f32 sa;
	f32 ca;
	f32 sb;
	f32 cb;
	f32 sc;
	f32 cc;
	f32 sasb;
	f32 casb;

	lanes = vu0_call_c60(ax, vf15);
	t[0] = vec_x(lanes);
	t[1] = vec_x(__builtin_prot3w(lanes));
	sa = t[0];
	ca = t[1];
	lanes = vu0_call_c60(ay, vf15);
	t[0] = vec_x(lanes);
	t[1] = vec_x(__builtin_prot3w(lanes));
	sb = t[0];
	cb = t[1];
	lanes = vu0_call_c60(az, vf15);
	t[0] = vec_x(lanes);
	t[1] = vec_x(__builtin_prot3w(lanes));
	sc = t[0];
	cc = t[1];
	sasb = sa * sb;
	casb = ca * sb;
	rows[0].q = vu0_join(vu0_quad_floats(cb * cc, cb * sc), vu0_z_and_zero(-sb));
	rows[1].q = vu0_join(vu0_quad_floats(cc * sasb - ca * sc, ca * cc + sasb * sc), vu0_z_and_zero(cb * sa));
	xy = vu0_quad_floats(casb * cc + sa * sc, -cc * sa + casb * sc);
	rows[2].q = vu0_join(xy, vu0_z_and_zero(ca * cb));
}
/* Resets a camera-like object: angles (0, pitch, yaw), position and default tuning. */

GAME_SECTION(FPSCam_Init) void FPSCam_Init(heroCamera_t *o, s128 *pos, f32 yaw, f32 pitch, void *exclude)
{
	vec_t angles;

	o->roll = 0.0f;
	o->f48 = 0.104719765f;
	o->f4C = 0.0523598827f;
	o->f50 = 0.00349065871f;
	o->f54 = 0.00193925481f;
	o->f5C = 0.5f;
	o->f68 = 0.0349065885f;
	o->f6C = 0.00145444111f;
	o->f70 = 0.6f;
	o->f74 = 0.666f;
	o->f78 = 0.85f;
	o->f7C = 0.34906584f;
	o->excludeMoby = exclude;
	o->f120 = 45.0f;
	o->fB4 = 1.48352981f;
	o->fB8 = -1.48352981f;
	o->yaw = yaw;
	o->pitch = pitch;
	o->f64 = 0;
	o->f86 = 0;
	o->f88 = 0;
	o->f84 = 0;
	o->f80 = 0;
	o->f12C = 0;
	o->f138 = 0;
	o->f8C = 0;
	o->fB0 = 0;
	qzero_r(&o->fA0);
	angles.f[0] = 0.0f;
	angles.f[1] = pitch;
	angles.f[2] = yaw;
	angles.f[3] = 0.0f;
	euler_matrix(o->rows, o->roll, pitch, yaw);
	o->fF0 = o->rows[0].q;

	o->position = *pos;
	o->f140 = *pos;
	o->pivot_sweep_radius = kFpsCameraRadius.v;
}
