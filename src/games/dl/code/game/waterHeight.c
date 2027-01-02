// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4 -G64
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/gameplay/water_surface_at.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "effectVu.h"

typedef struct waterHeightLayer {
	/* 0x00 */ f32 grid[16][16];
	/* 0x400 */ u8 pad400[0x80];
	/* 0x480 */ f32 edgeY[16];
	/* 0x4c0 */ f32 edgeX[16];
	/* 0x500 */ u8 pad500[0x8c];
	/* 0x58c */ f32 corner;
	/* 0x590 */ u8 pad590[0x30];
} waterHeightLayer_t;

typedef struct waterHeightArea {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
	/* 0x08 */ f32 z;
	/* 0x0c */ u8 padC[0x50 - 0xc];
	/* 0x50 */ waterHeightLayer_t cells[3];
} waterHeightArea_t;

typedef struct waterHeightGrid {
	/* 0x00 */ u8 pad0[8];
	/* 0x08 */ f32 x;
	/* 0x0c */ f32 y;
	/* 0x10 */ f32 cellW;
	/* 0x14 */ f32 cellH;
} waterHeightGrid_t;

extern waterHeightArea_t *WaterTiles;
extern waterHeightGrid_t D_3DB380[]; /* one grid; without its size it stays out of $gp's reach under -G64 */
extern s32 WaterTile_LookupTile(f32, f32, f32);

s32 Water_DP GAME_GP_DATA = 2;

/* Stores a vector, then the same vector at length 1; a zero vector stays zero. */
static inline void set_unit(s128 *out, s128 v)
{
	s128 saved[3];
	s128 weight, sum;
	s32 acc;
	s128 *unit;

	weight = vu0_ones();
	*out = v;
	sum = vu0_sum_acc(vu0_square(v), weight, acc);
	saved[2] = v;
	unit = &saved[2];
	if (vu0_begin_normalize(sum, &saved[0])) {
		*unit = vu0_apply_unit_xyz(unit);
	} else {
		saved[2] = saved[1] = vu0_clear_xyz(v);
	}
	*out = saved[2];
}

/* Finds the water surface over a point: its height, blended between the four corners of the grid cell, and its unit normal. */
GAME_SECTION(WaterTile_GetHeight) s32 WaterTile_GetHeight(f32 *height, s128 *normal, f32 x, f32 y, f32 z)
{
	waterHeightArea_t *area;
	u8 *grid;
	s32 offset;
	s32 index, ix, iy, layer;
	f32 localX, localY, u, v, h00, h10, h01, h11, bottom, top;

	index = WaterTile_LookupTile(x, y, z);
	if (index < 0) {
		return 0;
	}
	area = &WaterTiles[index];
	localX = x - (area->x + D_3DB380->x);
	localY = y - (area->y + D_3DB380->y);
	ix = (s32)(localX / D_3DB380->cellW);
	iy = (s32)(localY / D_3DB380->cellH);
	u = (localX - (f32)ix * D_3DB380->cellW) / D_3DB380->cellW;
	v = (localY - (f32)iy * D_3DB380->cellH) / D_3DB380->cellH;
	grid = (u8 *)area->cells[0].grid[0];
	offset = Water_DP * 0x5c0;
	layer = Water_DP;
	h00 = *(f32 *)(grid + ((ix << 2) + (iy << 6) + offset));
	if (ix == 15) {
		h10 = *(f32 *)((u8 *)area + ((iy << 2) + offset) + 0x510);
	} else {
		h10 = *(f32 *)(grid + (((ix + 1) << 2) + (iy << 6) + offset));
	}
	if (iy == 15) {
		h01 = area->cells[layer].edgeY[ix];
	} else {
		h01 = area->cells[layer].grid[iy + 1][ix];
	}
	if (ix == 15) {
		if (iy == 15) {
			h11 = area->cells[layer].corner;
		} else {
			h11 = area->cells[layer].edgeX[iy + 1];
		}
	} else {
		if (iy == 15) {
			h11 = area->cells[layer].edgeY[ix + 1];
		} else {
			h11 = area->cells[layer].grid[iy + 1][ix + 1];
		}
	}
	if (height) {
		bottom = h00 + (h10 - h00) * u;
		top = h01 + (h11 - h01) * u;
		*height = bottom + (top - bottom) * v + area->z;
	}
	if (normal) {
		const waterHeightGrid_t *g = D_3DB380;
		s128 rise = vu0_pair_mixed(h10 - h00, 1.0f);
		s128 width = vu0_load_pair(g->cellW, 0);
		s128 depth = vu0_load_pair(0, g->cellH);
		s128 slopeY = vu0_join(depth, rise);
		s128 slopeX = vu0_join(width, rise);
		s128 cross = vu0_cross_xyz(slopeX, slopeY, slopeX);

		set_unit(normal, cross);
	}
	return 1;
}
