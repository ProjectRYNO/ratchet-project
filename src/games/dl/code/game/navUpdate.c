// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/bots/nav_path_move_start.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "navVu.h"

typedef struct navPath {
	/* 0x00 */ s128 position;
	/* 0x10 */ s128 start;
	/* 0x20 */ s128 end;
	/* 0x30 */ s32 unused;
	/* 0x34 */ s32 mask;
	/* 0x38 */ f32 reach;
	/* 0x3c */ u16 next;
	/* 0x3e */ u16 node;
} navPath_t;

/* A path that can follow a track: the point of the track it is at and the one it goes to, -1 off the track. */
typedef struct navTrackPath {
	/* 0x00 */ navPath_t base;
	/* 0x40 */ s16 point;
	/* 0x42 */ s16 goal;
} navTrackPath_t;

typedef struct navTrack {
	/* 0x00 */ s32 count;
	/* 0x04 */ u8 reserved[12];
	/* 0x10 */ s128 points[0];
} navTrack_t;

typedef struct navNode {
	/* 0x00 */ u16 kind;
	/* 0x02 */ u16 flags;
	/* 0x04 */ u8 pad04[0xc];
	/* 0x10 */ s128 position;
} navNode_t;

typedef struct navLink {
	/* 0x00 */ u16 pad0;
	/* 0x02 */ u16 flags;
	/* 0x04 */ u8 pad4[4];
} navLink_t;

typedef struct navGraph {
	/* 0x00 */ u8 pad00[0x3018];
	/* 0x3018 */ navNode_t *nodes;
	/* 0x301c */ u8 pad301C[0x3028 - 0x301c];
	/* 0x3028 */ navLink_t *links;
} navGraph_t;

extern navGraph_t *g_navSys;
extern navTrack_t *Paths[];

extern s32 NAVG_NodeGetType(u16);
extern s32 NAVG_NodeGet3DSpline(u16);
extern u16 NAVG_WpGetNode(void *);
extern void NAVG_WpSet(s128 *, s128 *, u16);
extern void NAVG_NodeGetCenter(u16, s128 *);
extern void NAVG_WpMovePos(s128 *, s128 *);
extern s32 navg_TestInside(navNode_t *, s128 *, s128 *);
extern f32 navg_NodeGetDistSqr(navNode_t *, s128 *, s128 *);

/* The squared length of a vector. */
static inline f32 square(s128 v)
{
	s128 saved[1];
	s32 acc;

	saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
	return vu0_read_x(saved[0]);
}

/* Whether the square of a vector's length is under a limit. */
static inline s32 is_under(s128 v, f32 limit)
{
	s32 under = 1;

	if (!(square(v) < limit)) {
		under = 0;
	}
	return under;
}

/* Leaves the track: the start of the path is the place, in the path's own node. */
static inline void leave_track(navPath_t *path, s128 *place)
{
	navTrackPath_t *follower = (navTrackPath_t *)path;

	follower->goal = -1;
	follower->point = -1;
	NAVG_WpSet(&path->start, place, path->node);
}

/* Goes one point on towards the goal on the track, or leaves the track there. */
static inline void step(navPath_t *path, s128 *place)
{
	navTrackPath_t *follower = (navTrackPath_t *)path;

	if (follower->goal < follower->point) {
		follower->point--;
	} else if (follower->point < follower->goal) {
		follower->point++;
	} else {
		leave_track(path, place);
	}
}

/*
 * Puts the start of a path at a place and finds the node it stands in: along a track point by point, or the
 * nearer one of the path's last node and the next one.
 */
GAME_SECTION(NAVG_UpdateMe) s32 NAVG_UpdateMe(navPath_t *path, s128 *place)
{
	navTrackPath_t *follower = (navTrackPath_t *)path;
	u16 current;

	if (!g_navSys) {
		path->position = *place;
		return 1;
	}
	if (NAVG_NodeGetType(path->node) == 5 && follower->point < 0) {
		navTrack_t *track = Paths[NAVG_NodeGet3DSpline(path->node)];

		if (square(vu0_sub_xyz(*place, track->points[0])) < square(vu0_sub_xyz(*place, *(track->points + track->count - 1)))) {
			follower->point = 0;
		} else {
			follower->point = track->count - 1;
		}
		current = path->node;
	} else {
		current = NAVG_WpGetNode(&path->start);
	}
	if (follower->point >= 0) {
		if (NAVG_NodeGet3DSpline(current) >= 0) {
			navTrack_t *track = Paths[NAVG_NodeGet3DSpline(current)];

			NAVG_WpSet(&path->start, place, current);
			if (current != path->node) {
				s128 target;
				s32 last;

				NAVG_NodeGetCenter(path->node, &target);
				last = follower->goal;
				if (square(vu0_sub_xyz(target, track->points[0])) > square(vu0_sub_xyz(target, *(track->points + track->count - 1)))) {
					follower->goal = track->count - 1;
				} else {
					follower->goal = 0;
				}
				if (last >= 0 && last != follower->goal) {
					step(path, place);
				}
			}
			if ((u8)is_under(vu0_sub_xyz(*((s128 *)track + (follower->point + 1)), *place), path->reach)) {
				step(path, place);
			}
		} else {
			leave_track(path, place);
		}
	} else if (current != 0xffff && path->node != 0xffff && path->next != 0xffff) {
		navNode_t *from = &g_navSys->nodes[current];
		navNode_t *to = &g_navSys->nodes[path->node];
		navLink_t *link = &g_navSys->links[path->next];

		if (~(link->flags & from->flags & to->flags) & 1) {
			NAVG_WpMovePos(&path->start, place);
		} else {
			s128 local;
			u16 chosen = current;
			s32 inside = navg_TestInside(from, place, &local);
			f32 far;

			if (inside) {
				far = square(vu0_sub_xyz(*place, from->position));
			} else {
				far = navg_NodeGetDistSqr(from, place, &local);
			}
			if (navg_TestInside(to, place, &local)) {
				if (!inside || (u8)is_under(vu0_sub_xyz(*place, to->position), far)) {
					chosen = path->node;
				}
			} else if (!inside && navg_NodeGetDistSqr(to, place, &local) < far) {
				chosen = path->node;
			}
			NAVG_WpSet(&path->start, place, chosen);
		}
	} else {
		NAVG_WpMovePos(&path->start, place);
	}
	return 1;
}
