// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6 -fno-rerun-loop-opt
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/collision/moby_debris_piece_collide_corners.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "chunkVu.h"
#include "chunkState.h"

extern s32 Level;
extern s32 CollPolyList;
extern s32 vu1_DmaBuffers[];
extern s32 vu1_bufPtr;
extern s32 vu1_bufSize;
extern s32 vu1_bufId;
extern s128 CollOutputIP[];
extern s32 CollSphere_Fix(s128 *, s32, chunkMoby_t *, f32);
extern s32 CollLineList(s128 *, s128 *, s32, s32);
extern s32 MB_rand(s32);
extern void VU1_syncChain(s32);

/* The dot product of two vectors. */
static inline f32 dot(s128 a, s128 b)
{
	s128 saved[1];
	s32 acc;

	saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
	return vu0_read_x(saved[0]);
}

/* The dot product of a vector and the vector at b. */
static inline f32 dot_with(s128 a, const s128 *b)
{
	return dot(a, *b);
}

/* The up axis. */
static inline s128 up_axis(void)
{
	s128 up[1];

	up[0] = vu0_rotated_axis();
	return up[0];
}

/* How far an axis points up. */
static inline f32 height_of(s128 axis)
{
	s128 up = up_axis();

	return dot(axis, up);
}

/* The way from one point to the point at to. */
static inline s128 way_to(const s128 *to, s128 from)
{
	return vu0_sub_xyz(*to, from);
}

/* A vector scaled to length 1; a zero vector stays zero, and so does one that is not solid. */
static inline s128 unit_of(s128 v, s32 solid)
{
	s128 r, *p = &r;

	r = v;
	vu0_normalize_if(p, solid);
	return r;
}

/* Stores the unit vector of v. */
static inline void set_unit(s128 *out, s128 v, s32 solid)
{
	*out = unit_of(v, solid);
}

/* Whether a piece rests: its flags say so at once, when it points up, or by chance. */
static inline u8 idle(chunkVars_t *vars)
{
	struct {
		/* 0x00 */ u8 on;
	} skip;

	skip.on = 0;

	if ((vars->flags & 1) || ((vars->flags & 2) && height_of(vars->velocity.q) > 0.0f) || ((vars->flags & 8) && MB_rand(3) != 0) ||
		((vars->flags & 4) && MB_rand(2) != 0)) {
		skip.on = 1;
	}
	return skip.on;
}

/* Whether a corner is among those that touch the ground already. */
static inline s32 touches(chunkVars_t *vars, s32 corner)
{
	s32 found = 0;
	s32 k;

	for (k = 0; k < vars->count; k++) {
		if (vars->indices[k] == corner) {
			found = 1;
			break;
		}
	}
	return found;
}

/* Tests the corners of a piece against the ground, except those that touch it already. Pushes the piece back
   out at the first one that went through and returns its index, or returns -1. */
GAME_SECTION(CS_DoCollision) s32 CS_DoCollision(chunkMoby_t *moby)
{
	chunkVars_t *pvars = moby->vars;
	s128 middle, corner, past;
	s32 kind, nearby, corner_index;
	s32 solid, back;
	f32 depth;

	if (idle(pvars)) {
		return -1;
	}
	middle = vu0_turn(pvars->center.q, moby->rows);
	middle = vu0_add_xyz(middle, moby->position);
	CollPolyList = vu1_DmaBuffers[vu1_bufId] + vu1_bufSize - 0x8000;
	if (CollPolyList < vu1_bufPtr) {
		VU1_syncChain(1);
		CollPolyList = vu1_DmaBuffers[1 - vu1_bufId] + vu1_bufSize - 0x8000;
	}
	switch (Level) {
	case 0x2a:
	case 0x2d:
		kind = 0xb20;
		break;
	case 0x29:
		kind = 0xd20;
		break;
	default:
		kind = 0x20;
		break;
	}
	nearby = CollSphere_Fix(&middle, kind | 0x42, pvars->owner, pvars->center.lanes[3]);
	if (nearby != 0) {
		solid = 1;
		for (corner_index = 0; corner_index < pvars->pointCount; corner_index++) {
			if (!touches(pvars, corner_index)) {
				corner = vu0_turn(pvars->points[corner_index], moby->rows);
				corner = vu0_add_xyz(corner, moby->position);
				if (CollLineList(&middle, &corner, nearby, 0) != 0) {
					past = way_to(&corner, CollOutputIP[0]);
					set_unit(&CollOutputIP[2], CollOutputIP[2], solid);

					back = 1;
					depth = dot_with(past, &CollOutputIP[2]);
					/* The eliminated test separates the two vector constant loads during CSE. */
					if (back) {
						depth = -depth;
					} else {
						depth = 0.0f;
					}
					past = vu0_resize_at(&CollOutputIP[2], depth);
					moby->position = vu0_add_xyz(moby->position, past);
					return corner_index;
				}
			}
		}
	} else {
		pvars->count = 0;
	}
	return -1;
}
