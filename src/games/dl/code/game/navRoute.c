// GAME_EXTRA_FLAGS: -mno-split-addresses
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/bots/nav_graph_find_group_route.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "navVu.h"

typedef struct navGrid {
	/* 0x00 */ u16 first;
	/* 0x02 */ u16 count;
	/* 0x04 */ u16 offset;
	/* 0x06 */ u8 rest[6];
} navGrid_t;
typedef struct navCell {
	/* 0x00 */ u16 first;
	/* 0x02 */ s16 count;
} navCell_t;
typedef struct navEntry {
	/* 0x00 */ u16 first;
	/* 0x02 */ u16 second;
	/* 0x04 */ u16 cost;
	/* 0x06 */ u16 flags;
} navEntry_t;
typedef struct navRec {
	/* 0x00 */ u16 a;
	/* 0x02 */ u16 b;
	/* 0x04 */ u16 c;
	/* 0x06 */ u16 d;
	/* 0x08 */ u16 cost;
	/* 0x0a */ u16 flags;
} navRec_t;
typedef struct navManager {
	/* 0x00 */ u8 p0[0x3004];
	/* 0x3004 */ navCell_t *pairs;
	/* 0x3008 */ navCell_t *cells;
	/* 0x300c */ s32 width;
	/* 0x3010 */ navGrid_t *grids;
	/* 0x3014 */ u8 p3014[4];
	/* 0x3018 */ u8 *objects;
	/* 0x301c */ u8 p301C[0x24];
	/* 0x3040 */ navRec_t *recs;
	/* 0x3044 */ u8 p3044[4];
	/* 0x3048 */ navEntry_t *entries;
} navManager_t;
extern navManager_t *g_navSys;

/* Finds the cheapest route between nodes of different groups of one area, adding the in-group
   legs at both ends to the route between the groups. Writes the next node, gate and cost, or
   0xffff and 0xffffff. */
GAME_SECTION(navg_FindBestInterClusterPath) void navg_FindBestInterClusterPath(u16 from_node, u16 to_node, s32 mask, u16 *next_node, u16 *next_gate, s32 *cost)
{
	u8 *obj1;
	u8 *obj2;
	navCell_t *pair;
	navRec_t *rec;
	navRec_t *rec_end;

	*next_node = 0xffff;
	*next_gate = 0xffff;
	*cost = 0xffffff;
	obj1 = g_navSys->objects + from_node * 32;
	obj2 = g_navSys->objects + to_node * 32;
	pair = g_navSys->pairs + (*(u16 *)(obj1 + 8) * g_navSys->width + *(u16 *)(obj2 + 8));
	rec = (navRec_t *)((u32)g_navSys->recs + (u32)pair->first * 12);
	rec_end = (navRec_t *)((u32)rec + (u32)pair->count * 12);
	for (; (u32)rec < (u32)rec_end; rec++) {
		if (rec->c == 0xffff) {
			continue;
		}
		if (from_node == rec->a) {
			if (to_node == rec->b) {
				s32 c;
				s32 m;
				c = rec->cost;
				c = c > 0xffff ? 0xffff : c;
				m = rec->flags;
				if (c < *cost && (m & mask) == m) {
					*next_node = rec->c;
					*next_gate = rec->d;
					*cost = c;
				}
			} else {
				navGrid_t *grid;
				navCell_t *cell;
				navEntry_t *f;
				navEntry_t *f_end;
				grid = (navGrid_t *)((u32)*(u16 *)(obj2 + 8) * 12 + (u32)g_navSys->grids);
				cell = g_navSys->cells + (grid->offset + (rec->b - grid->first) * grid->count + (to_node - grid->first));
				f = (navEntry_t *)((u32)g_navSys->entries + (u32)cell->first * 8);
				f_end = (navEntry_t *)((u32)f + (u32)cell->count * 8);
				for (; (u32)f < (u32)f_end; f++) {
					s32 c;
					s32 m;
					if (f->first == 0xffff) {
						continue;
					}
					c = rec->cost + f->cost;
					c = c > 0xffff ? 0xffff : c;
					m = rec->flags | f->flags;
					if (c < *cost && (m & mask) == m) {
						*next_node = rec->c;
						*next_gate = rec->d;
						*cost = c;
					}
				}
			}
		} else {
			navGrid_t *grid;
			navCell_t *cell;
			navEntry_t *e;
			navEntry_t *e_end;
			grid = (navGrid_t *)((u32)*(u16 *)(obj1 + 8) * 12 + (u32)g_navSys->grids);
			cell = g_navSys->cells + (grid->offset + (from_node - grid->first) * grid->count + (rec->a - grid->first));
			e = (navEntry_t *)((u32)g_navSys->entries + (u32)cell->first * 8);
			e_end = (navEntry_t *)((u32)e + (u32)cell->count * 8);
			for (; (u32)e < (u32)e_end; e++) {
				if (e->first == 0xffff) {
					continue;
				}
				if (to_node == rec->b) {
					s32 c;
					s32 m;
					c = e->cost + rec->cost;
					c = c > 0xffff ? 0xffff : c;
					m = e->flags | rec->flags;
					if (c < *cost && (m & mask) == m) {
						*next_node = e->first;
						*next_gate = e->second;
						*cost = c;
					}
				} else {
					navGrid_t *grid2;
					navCell_t *cell2;
					navEntry_t *f;
					navEntry_t *f_end;
					grid2 = (navGrid_t *)((u32)*(u16 *)(obj2 + 8) * 12 + (u32)g_navSys->grids);
					cell2 = g_navSys->cells + (grid2->offset + (rec->b - grid2->first) * grid2->count + (to_node - grid2->first));
					f = (navEntry_t *)((u32)g_navSys->entries + (u32)cell2->first * 8);
					f_end = (navEntry_t *)((u32)f + (u32)cell2->count * 8);
					for (; (u32)f < (u32)f_end; f++) {
						s32 c;
						s32 m;
						if (f->first == 0xffff) {
							continue;
						}
						m = f->flags | (e->flags | rec->flags);
						c = e->cost + rec->cost + f->cost;
						c = c > 0xffff ? 0xffff : c;
						if (c < *cost && (m & mask) == m) {
							*next_node = e->first;
							*next_gate = e->second;
							*cost = c;
						}
					}
				}
			}
		}
	}
}
