// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/map_selection_move.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "../guiVu.h"

/* A player's menu: its places, the place of the free pointer and the chosen place, -1 for none. */
typedef struct hudCursorMenu {
	/* 0x00 */ u8 pad000[0x1c];
	/* 0x1c */ s32 places[64];
	/* 0x11c */ u8 pad11C[8];
	/* 0x124 */ f32 x;
	/* 0x128 */ f32 y;
	/* 0x12c */ u8 pad12C[0x40];
	/* 0x16c */ s32 chosen;
} hudCursorMenu_t;

extern hudCursorMenu_t D_00308B80[];

extern s32 HudRadar_ValidSelection(s32);
extern f32 FastCos(f32);
extern void GetPosition(s32, f32 *, f32 *);
extern s32 GetCurrentCanvas(void);

/* The products of the lanes of two vectors. */
static inline void multiply(s128 *out, s128 a, s128 b)
{
	*out = vu0_mul(a, b);
}

/* The difference of two vectors. */
static inline void subtract(s128 *out, s128 a, s128 b)
{
	*out = vu0_sub_xyz(a, b);
}

/* The sum of the lanes x, y and z, in x of a vector of ones. */
static inline void add_up(s128 *out, s128 v)
{
	*out = vu0_reduce_scheduled_xyz(v, vu0_ones());
}

/* Copies a vector. */
static inline void set_to(s128 *out, s128 v)
{
	*out = v;
}

/* The length of a vector on the screen. */
static inline f32 length_of(const s128 *at)
{
	s128 v = *at;
	s128 saved[2];
	s128 products;

	multiply(&products, v, v);
	return vu0_read_x(vu0_sqrt(vu0_sum_xy(products), saved));
}

/* The dot product of two vectors. */
static inline f32 dot_of(const s128 *at, s128 b)
{
	s128 a = *at;
	s128 saved[2];
	s128 products;

	multiply(&products, a, b);
	add_up(&saved[0], products);
	return vu0_read_x(saved[0]);
}

/* A vector on the screen made one unit long. */
static inline s128 unit_of(s128 v)
{
	s128 r;

	set_to(&r, v);
	vu0_unit_xy(&r);
	return r;
}

/* A point of the screen. */
static inline s128 point_at(const f32 *x, const f32 *y)
{
	s128 xy = vu0_load_pair(*x, *y);
	s128 zw = vu0_pair_const_q(0, 0);

	return vu0_join(xy, zw);
}

/* Whether a place of the menu can be chosen. */
static inline s32 is_open(s32 place)
{
	s32 open = HudRadar_ValidSelection(place) != 0;

	return (u8)open;
}

/* Whether nothing has been found yet. */
static inline s32 is_none(s32 place)
{
	s32 none = place < 0;

	if (none) {
		return 1;
	}
	return 0;
}

/* Where a place of a player's menu is on the screen. */
static inline void place_of(s32 player, s32 i, f32 *x, f32 *y)
{
	GetPosition(0x70010 + D_00308B80[player].places[i] * 8, x, y);
}

/* The way from one point of the screen to another. */
static inline s128 way_to(s128 from, const f32 *x, const f32 *y)
{
	s128 to, way;

	set_to(&to, point_at(x, y));
	subtract(&way, to, from);
	return way;
}

/* How much of a unit vector lies in a direction. */
static inline f32 part_in(s128 v, s128 direction)
{
	s128 unit = unit_of(v);

	return dot_of(&unit, direction);
}

/* Whether a direction is more than 85 degrees off. */
static inline s32 is_off(f32 part)
{
	s32 off = part < FastCos(1.4835298f);

	return (u8)off;
}

/* A distance, longer for a direction that is not straight ahead. */
static inline f32 further(f32 far, f32 ahead, f32 part)
{
	return far + (ahead - part) * 0.25f;
}

/* Moves the choice of a menu to the nearest place in the direction of the pad's buttons; says whether there is one. */
GAME_SECTION(HudRadar_MoveCursor) s32 HudRadar_MoveCursor(s32 pad)
{
	s32 player = GetCurrentCanvas();
	s128 way, front, from, to;
	s128 pair = vu0_pair_const_q(0, 0);
	f32 x, y, to_x, to_y;
	f32 least;
	s32 best, chosen, i;

	way = vu0_join(pair, pair);
	if (pad & 0x8000) {
		way = vu0_set_x(way, vu0_const_x(0xbf800000));
	} else if (pad & 0x2000) {
		way = vu0_set_x(way, vu0_const_x(0x3f800000));
	}
	if (pad & 0x1000) {
		way = vu0_set_y(way, vu0_const_x(0xbf800000));
	} else if (pad & 0x4000) {
		way = vu0_set_y(way, vu0_const_x(0x3f800000));
	}
	front = unit_of(way);
	chosen = 0;
	if (D_00308B80[player].chosen < 0) {
		chosen = 1;
		x = D_00308B80[player].x;
		y = D_00308B80[player].y;
	} else {
		GetPosition(0x70010 + D_00308B80[player].places[D_00308B80[player].chosen] * 8, &x, &y);
	}
	from = point_at(&x, &y);
	least = 0.0f;
	best = -1;
	for (i = 0; i < 64; i++) {
		if (is_open(i)) {
			f32 far;

			place_of(player, i, &to_x, &to_y);
			to = way_to(from, &to_x, &to_y);
			far = length_of(&to);
			if (far <= 0.0f && !chosen) {
				continue;
			}
			if (!chosen) {
				f32 part = part_in(to, front);

				if (is_off(part)) {
					continue;
				}
				far = further(far, 1.0f, part);
			}
			if (is_none(best) || far < least) {
				least = far;
				best = i;
			}
		}
	}
	if (best >= 0) {
		D_00308B80[player].chosen = best;
		return 1;
	}
	return 0;
}
