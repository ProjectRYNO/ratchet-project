// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/bots/nav_graph_find_containing_node.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "navVu.h"

typedef struct navNode {
	/* 0x00 */ u16 type;
	/* 0x02 */ u8 flags;
	/* 0x03 */ u8 pad3;
	/* 0x04 */ u16 first;
	/* 0x06 */ s16 count;
	/* 0x08 */ u8 pad8[0x8];
	/* 0x10 */ s128 centre;
} navNode_t;

typedef struct navLink {
	/* 0x00 */ u16 node;
	/* 0x02 */ u16 gate;
	/* 0x04 */ u8 pad4[0x4];
} navLink_t;

typedef struct navGate {
	/* 0x00 */ u8 pad0[0x2];
	/* 0x02 */ u8 flags;
	/* 0x03 */ u8 pad3[0x5];
} navGate_t;

typedef struct navGraph {
	/* 0x00 */ u8 pad0[0x3018];
	/* 0x3018 */ navNode_t *nodes;
	/* 0x301c */ u8 pad301C[0x4];
	/* 0x3020 */ navLink_t *links;
	/* 0x3024 */ u8 pad3024[0x4];
	/* 0x3028 */ navGate_t *gates;
} navGraph_t;

extern navGraph_t *g_navSys;
extern s32 navg_TestInside(navNode_t *, s128 *, s128 *);
extern f32 navg_NodeGetDistSqr(navNode_t *, s128 *, s128 *);

static inline void subtract(s128 *out, const s128 *a, const s128 *b)
{
	*out = vu0_sub_xyz(*a, *b);
}

/* Finds the node that holds the point, or else the closest one, among the given node, its neighbours and the
 * nodes behind neighbours of type 5, through open gates only; gives its distance too. 0xffff for none. */
GAME_SECTION(NAVG_NodeFindClosestNode) u16 NAVG_NodeFindClosestNode(u16 node_id, s128 *point, f32 *out)
{
	s128 distance[1];
	s128 local;
	s128 ones, away, centre, squares;
	s32 acc;
	navNode_t *start;
	navNode_t *node;
	navLink_t *link;
	navLink_t *end;
	f32 inside;
	f32 nearest;
	s32 index;
	s32 first;
	s32 best;
	s32 gate;

	first = node_id & 0xffff;
	if (g_navSys == 0 || first == 0xffff) {
		return 0xffff;
	}
	node = &g_navSys->nodes[first];
	index = first;
	start = node;
	inside = 1000000.0f;
	best = 0xffff;
	nearest = inside;
	link = g_navSys->links + start->first;
	end = link + start->count;
	/* Include the start node before walking the edge list. Use EE addresses for the sentinel. */
	link = (navLink_t *)((u32)link - sizeof(navLink_t));
	gate = 0;
	while ((u32)link < (u32)end) {
		if (!((node->flags ^ 1) & 1) && (gate == 0 || !((g_navSys->gates[gate].flags ^ 1) & 1))) {
			if (node->type == 5) {
				if (node != start) {
					navLink_t *child = g_navSys->links + node->first;
					navLink_t *last = child + node->count;

					while (child < last) {
						if (child->gate == 0 || !((g_navSys->gates[child->gate].flags ^ 1) & 1)) {
							navNode_t *other = &g_navSys->nodes[link->node];

							if (other->type != 5) {
								if (navg_TestInside(other, point, &local) != 0) {
									ones = vu0_ones();
									centre = node->centre;
									subtract(&away, point, &centre);
									squares = vu0_mul(away, away);
									vu0_sum_onto(away, squares, ones, acc);
									distance[0] = away;
									if (vu0_read_x(distance[0]) < nearest) {
										best = child->node;
										nearest = vu0_read_x_again(distance[0]);
										inside = 0.0f;
									}
								} else if (0.0f < inside) {
									f32 far = navg_NodeGetDistSqr(other, point, &local);

									if (far < inside) {
										best = child->node;
										inside = far;
									}
								}
							}
						}
						child++;
					}
				}
			} else if (navg_TestInside(node, point, &local) != 0) {
				ones = vu0_ones();
				centre = node->centre;
				subtract(&away, point, &centre);
				squares = vu0_mul(away, away);
				vu0_sum_onto(away, squares, ones, acc);
				distance[0] = away;
				if (vu0_read_x(distance[0]) < nearest) {
					best = index;
					inside = 0.0f;
					nearest = vu0_read_x_again(distance[0]);
				}
			} else if (0.0f < inside) {
				f32 far = navg_NodeGetDistSqr(node, point, &local);

				if (far < inside) {
					best = index;
					inside = far;
				}
			}
		}
		link = (navLink_t *)((u32)link + sizeof(navLink_t));
		index = link->node;
		node = &g_navSys->nodes[index];
		gate = link->gate;
	}
	if (out != 0) {
		*out = 0.0f < inside ? sqrt_asm(inside) : 0.0f;
	}
	return best;
}
