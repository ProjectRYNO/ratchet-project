// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/camera/camera_update_collision_masks.c and include/vu0.h.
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
static inline f32 vu0_lane_z(s128 v)
{
	f32 r;
	s128 a;
	__asm__("lwc1 %0, 8+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
	return r;
}

typedef struct camera {
	/* 0x00 */ s128 pos;
	/* 0x10 */ u8 p10[0x460];
} camera_t;
typedef struct hero {
	/* 0x00 */ u8 p0[0x40];
	/* 0x40 */ s128 f40;
	/* 0x50 */ u8 p50[0x100 - 0x50];
	/* 0x100 */ s32 state;
	/* 0x104 */ s32 state_type;
	/* 0x108 */ u8 p108[0x118 - 0x108];
	/* 0x118 */ f32 f118;
	/* 0x11c */ u8 p11C[0x12e - 0x11c];
	/* 0x12e */ u8 b12E;
	/* 0x12f */ u8 b12F;
	/* 0x130 */ u8 b130;
	/* 0x131 */ u8 b131;
	/* 0x132 */ u8 b132;
} hero_t;
typedef struct track {
	/* 0x00 */ u8 p0[0xc0];
	/* 0xc0 */ s32 collision_mask;
} track_t;
extern camera_t GameCamera[];
extern s32 Level;
extern s32 CAMERA_COLL_FLAGS[2];
extern s32 CAMERA_COLL_SPHERE_FLAGS[2];
extern s32 CAMERA_COLL_BUMP_FLAGS[2];

static inline s32 below(f32 a, f32 b) { return a < b; }
static inline s32 in_box(hero_t *h)
{
	s128 p = h->f40;
	s32 r = 0;

	if (vec_x(p) > 485.7f && vec_x(p) < 570.7f) {
		if (vec_y(p) > 250.0f && vec_y(p) < 334.5f) {
			r = 1;
		}
	}
	return r;
}
// Sets a player's camera collision masks from the hero state and the level.
GAME_SECTION(Cam_HandleHotspots) void Cam_HandleHotspots(s32 player)
{
	camera_t *camera = &GameCamera[player];
	hero_t *hero = (hero_t *)((u8 *)camera + 0x150);
	track_t *track = (track_t *)((u8 *)camera + 0x60);
	s32 mask;

	CAMERA_COLL_SPHERE_FLAGS[player] = 0x1004;
	if ((u32)(hero->state_type - 0x11) < 2 || hero->state == 0x72) {
		CAMERA_COLL_SPHERE_FLAGS[player] = 0x1024;
	}
	if (hero->state_type != 0x11 && (u8)below(hero->f118, vu0_lane_z(camera->pos))) {
		CAMERA_COLL_SPHERE_FLAGS[player] = 0x1004;
	}
	if (Level == 6) {
		if ((u8)in_box(hero)) {
			CAMERA_COLL_SPHERE_FLAGS[player] = 0x1024;
		}
	}
	mask = CAMERA_COLL_SPHERE_FLAGS[player];
	CAMERA_COLL_SPHERE_FLAGS[player] = mask | 0x80;
	CAMERA_COLL_BUMP_FLAGS[player] = mask;
	CAMERA_COLL_FLAGS[player] = 0x10a4;
	if (hero->b12E != 0) {
		track->collision_mask = 0x100;
		CAMERA_COLL_FLAGS[player] = 0x11a4;
	} else if (hero->b12F != 0) {
		track->collision_mask = 0xb00;
		CAMERA_COLL_FLAGS[player] = 0x1ba4;
	} else if (hero->b130 != 0) {
		track->collision_mask = 0x300;
		CAMERA_COLL_FLAGS[player] = 0x13a4;
	} else if (hero->b131 != 0) {
		track->collision_mask = 0xd00;
		CAMERA_COLL_FLAGS[player] = 0x1da4;
	} else if (hero->b132 != 0) {
		CAMERA_COLL_FLAGS[player] = 0x10a4;
		track->collision_mask = 0;
	} else {
		CAMERA_COLL_FLAGS[player] = track->collision_mask | 0x10a4;
	}
}
