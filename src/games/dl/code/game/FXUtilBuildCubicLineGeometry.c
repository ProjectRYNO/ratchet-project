// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6 -G16
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/ribbon_build_path.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "effectsCommonVector.h"

typedef struct fxBuildCubicLineGeometryStyle {
	/* 0x00 */ s32 steps;
	/* 0x04 */ u8 pad4[0x38];
	/* 0x3c */ f32 jitter;
} fxBuildCubicLineGeometryStyle_t;

typedef struct fxBuildCubicLineGeometryRibbonPathPoint {
	/* 0x00 */ u8 pad0[9];
	/* 0x09 */ u8 style;
	/* 0x0a */ u8 padA[2];
	/* 0x0c */ s32 gap;
	/* 0x10 */ s128 position;
	/* 0x20 */ s128 handle;
	/* 0x30 */ s128 f30;
} fxBuildCubicLineGeometryRibbonPathPoint_t;

typedef struct fxBuildCubicLineGeometryTables {
	/* 0x00 */ u8 pad0[0x410];
	/* 0x410 */ f32 sines[65];
	/* 0x514 */ f32 cosines[65];
} fxBuildCubicLineGeometryTables_t;

extern fxBuildCubicLineGeometryStyle_t D_003D03C8;
extern fxBuildCubicLineGeometryStyle_t D_003D0428;
fxBuildCubicLineGeometryStyle_t *D_21EC58[3] GAME_GP_DATA = {0};
typedef struct fxBuildCubicLineGeometryFXReg {
	/* 0x00 */ u8 pad[0xc];
	/* 0x0c */ fxBuildCubicLineGeometryTables_t *tables;
} fxBuildCubicLineGeometryFXReg_t;
extern fxBuildCubicLineGeometryFXReg_t FXReg;
extern f32 D_3D0130[65];
extern f32 D_3D0238[65];
extern void FastMemCopy(void *, const void *, u32);
extern s32 rand(void);

static inline f32 distance(s128 a, s128 b)
{
	s128 saved[2];
	s128 delta = vu0_sub_xyz(b, a);

	return vu0_read_x(vu0_sqrt(vu0_sum_own_ones(vu0_mul(delta, delta)), saved));
}

/* Returns *b minus *a. */
static inline s128 before_at(const s128 *a, const s128 *b)
{
	return vu0_sub_xyz(*b, *a);
}
/* Appends a point to the path and returns the new total. */
static inline s32 add_place(s128 **place, const s128 *point, s32 total)
{
	*(*place)++ = *point;
	return total + 1;
}
/* The number of steps between two points: the style's own, or one for so much way when it is negative, from 3 to 64. */
static inline s32 steps_of(fxBuildCubicLineGeometryStyle_t *style, fxBuildCubicLineGeometryRibbonPathPoint_t *point)
{
	s32 own = style->steps;
	s32 steps;

	if (own < 0) {
		f32 way = own * -0.1f;
		register s32 low __asm__("$4");

		steps = distance(point[0].position, point[1].position) / way;
		low = 3;
		if (steps > 64) {
			steps = 64;
		}
		if (steps < 3) {
			steps = low;
		}
	} else {
		steps = own;
	}
	return steps;
}

/* Returns the control point reach behind pos. */
static inline s128 handle_before(s128 reach, s128 pos)
{
	return vu0_sub_xyz(pos, reach);
}

/* Returns the control point reach ahead of pos. */
static inline s128 handle_after(s128 reach, s128 pos)
{
	return vu0_add_xyz(pos, reach);
}

/* Loads the table value for an angle index into z. */
static inline s128 sine_z(f32 *table, s16 angle)
{
	return vu0_load_z(table[angle & 0x3f]);
}

/* Returns the table value for an angle index of 64 per turn. */
static inline f32 sine(f32 *table, s16 angle)
{
	return table[angle & 0x3f];
}

/* Returns a random unit direction built from the sine and cosine tables. */
static inline s128 direction(f32 *sines, f32 *cosines)
{
	s8 a = rand() & 0x3f;
	s8 b = rand() & 0x3f;
	f32 x = sine(sines, b) * sine(sines, a);
	f32 y = sine(cosines, b) * sine(sines, a);

	return vu0_join(vu0_quad_xy(x, y), sine_z(cosines, a));
}

/* Adds v to *sum. */
static inline void add_to(s128 *sum, s128 v)
{
	*sum = vu0_add_xyz(*sum, v);
}

/* Returns the following point. */
static inline fxBuildCubicLineGeometryRibbonPathPoint_t *next_point(fxBuildCubicLineGeometryRibbonPathPoint_t *point)
{
	return point + 1;
}

/* Lays a smooth line through a row of points and shakes it as its style asks; returns the number of steps in it. */
GAME_SECTION(FXU_BuildCubicLineGeometry) s32 FXU_BuildCubicLineGeometry(s128 *path, fxBuildCubicLineGeometryRibbonPathPoint_t *point, s32 count, fxBuildCubicLineGeometryStyle_t *style)
{
	s128 handles[2];
	f32 *sines = FXReg.tables->sines;
	f32 *cosines = FXReg.tables->cosines;
	s128 *place;
	s32 total;
	s32 i, k;

	FastMemCopy(sines, D_3D0130, 0x104);
	FastMemCopy(cosines, D_3D0238, 0x104);
	total = 0;
	if (point->gap == 0) {
		*path = point->position;
		place = path + 1;
		total = 1;
	} else {
		place = path;
	}
	for (i = 0; i < count - 1; i++, point = next_point(point)) {
		s32 steps, start, end, last;
		f32 step;
		s128 a, b, c, shake;
		s128 out_;
		s32 n;

		for (n = 1; n != -1; n--) { /* the disc has this empty loop */
		}
		if (point->style != 0) {
			style = D_21EC58[point->style];
		}
		steps = steps_of(style, point);
		if (i == 0) {
			handles[0] = handle_before(point->handle, point->position);
		} else {
			handles[0] = handle_after(point->handle, point->position);
		}
		handles[1] = handle_before(point[1].handle, point[1].position);
		shake = vu0_load_x(style->jitter);
		out_ = before_at(&point->position, &handles[0]);
		a = vu0_sub_xyz(handles[1], point[1].position);
		a = vu0_sub_xyz(a, out_);
		b = vu0_sub_xyz(out_, a);
		c = vu0_sub_xyz(point[1].position, handles[0]);
		start = 1;
		if (point->gap != 0) {
			start = point->gap;
		}
		if (point[1].gap != 0) {
			last = steps - 1;
			end = steps - point[1].gap + 1;
		} else {
			end = steps - 1;
			last = end;
		}
		step = 1.0f / last;
		for (k = start; k < end; k++) {
			f32 u = k * step;
			f32 uu = u * u;
			f32 uuu = uu * u;
			s128 spot = vu0_scale_xyz(a, vu0_float_x(uuu));

			spot = vu0_add_xyz(spot, vu0_scale_xyz(b, vu0_float_x(uu)));
			spot = vu0_add_xyz(spot, vu0_scale_xyz(c, vu0_float_x(u)));
			spot = vu0_add_xyz(spot, point->position);
			*place = spot;
			if (style->jitter > 0.0f) {
				s128 aside = direction(sines, cosines);

				aside = vu0_scale_xyz(aside, shake);
				add_to(place, aside);
			}
			place++;
			total++;
		}
		if (point[1].gap == 0) {
			total = add_place(&place, &point[1].position, total);
		}
	}
	if (point->gap == 0) {
		total++;
		place[0] = vu0_sub_xyz(place[-1], place[-2]);
		place[0] = vu0_add_xyz(place[0], place[-1]);
	}
	return total - 1;
}
