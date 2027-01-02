// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/math/moby_random_points_in_volumes.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef union shapeData {
	/* 0x00 */ f32 height;
	/* 0x00 */ s32 joint;
	/* 0x00 */ s16 joints[2];
} shapeData_t;

typedef struct mobyrandPrimPointsShape {
	/* 0x00 */ u32 flags;
	/* 0x04 */ shapeData_t u;
	/* 0x08 */ s32 f8;
	/* 0x0c */ f32 radius;
	/* 0x10 */ s128 center;
} mobyrandPrimPointsShape_t;

typedef struct mobyrandPrimPointsShapeList {
	/* 0x00 */ s16 f0;
	/* 0x02 */ s16 f2;
	/* 0x04 */ s32 count;
	/* 0x08 */ s32 p8[2];
} mobyrandPrimPointsShapeList_t;

typedef struct mobyrandPrimPointsMobyClass {
	/* 0x00 */ u8 p0[0x10];
	/* 0x10 */ mobyrandPrimPointsShapeList_t *shapes;
} mobyrandPrimPointsMobyClass_t;

typedef struct mobyrandPrimPointsJoint {
	/* 0x00 */ s128 rows[4];
} mobyrandPrimPointsJoint_t;

typedef struct mobyrandPrimPointsMoby {
	/* 0x00 */ u8 p0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 p20[4];
	/* 0x24 */ mobyrandPrimPointsMobyClass_t *class_;
	/* 0x28 */ u8 p28[0x30];
	/* 0x58 */ mobyrandPrimPointsJoint_t *joints;
	/* 0x5c */ u8 joint_modifiers[0x14];
	/* 0x70 */ f32 scale;
	/* 0x74 */ u8 p74[0x4c];
	/* 0xc0 */ s128 basis[3];
} mobyrandPrimPointsMoby_t;

extern f32 MB_randRange(f32 low, f32 high);
extern f32 MB_randRot(void);

static inline f32 length_of(s128 v)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static inline s128 scaled(s128 v, f32 scale)
{
	return vu0_scale_xyz(v, vu0_float_x(scale));
}

static inline void add_to(s128 *v, const s128 *other)
{
	*v = vu0_add_xyz(*v, *other);
}

static inline void scale_by(s128 *v, f32 scale)
{
	*v = scaled(*v, scale);
}

static inline s128 scaled4(s128 v, f32 scale)
{
	return vu0_scale(v, vu0_float_x(scale));
}

static inline void scale4_by(s128 *v, f32 scale)
{
	*v = scaled4(*v, scale);
}

static inline s32 inside(const s128 *v, f32 radius)
{
	return length_of(*v) <= radius;
}

/* Sets points[i] to a random point inside a sphere of the moby's own space, in the world; center is still in 1/1024. */
static inline void place_in_sphere(s128 *points, s32 i, s128 center, f32 radius, const mobyrandPrimPointsMoby_t *moby)
{
	for (;;) {
		f32 x = MB_randRange(-radius, radius);
		f32 y = MB_randRange(-radius, radius);
		f32 z = MB_randRange(-radius, radius);
		s128 v = vu0_join(vu0_quad_xy(x, y), vu0_z_float_q(z));

		if ((u8)inside(&v, radius)) {
			v = vu0_add_xyz(v, vu0_scale_lit(center, 1.0f / 1024.0f));
			points[i] = vu0_add_xyz(vu0_turn_self(v, moby->basis), moby->position);
			break;
		}
	}
}

/* Fills points with random places inside the volumes of a moby's class (spheres, cylinders and capsules between
   joints): density times their total volume of them, at most limit. mask selects the volumes. Returns the number.
   offset is read before it is set, as on the disc (lqc2 from 0xd0 of the frame): only its w is left.
   The spheres of the first loop get a centre that is not used there, as in the other three games. */
GAME_SECTION(MB_randPrimPoints) s32 MB_randPrimPoints(mobyrandPrimPointsMoby_t *moby, s32 limit, s128 *points, u32 mask, f32 density)
{
	f32 volumes[20];
	mobyrandPrimPointsShape_t *shapes[20];
	mobyrandPrimPointsShape_t *shape = (mobyrandPrimPointsShape_t *)moby->class_->shapes;
	f32 total;
	s32 count, index, last, n, i;

	if (shape == NULL) {
		return 0;
	}
	if (((mobyrandPrimPointsShapeList_t *)shape)->count <= 0) {
		return 0;
	}
	total = 0.0f;
	count = 0;
	index = 0;
	shape = (mobyrandPrimPointsShape_t *)((mobyrandPrimPointsShapeList_t *)shape + 1);
	do {
		const s16 *joints = shape->u.joints;
		u32 flags = shape->flags;
		s32 kind = flags & 0xff;
		s32 active = flags & 0x20000;

		last = flags >> 31;
		if (!((((s32)mask >> index) ^ 1) & 1) && active) {
			shapes[count] = shape;
			switch (kind) {
			case 0:
			case 1:
			case 2: {
				s128 center;
				f32 radius;

				if (kind < 2) {
					center = shape->center;
					scale4_by(&center, moby->scale * (1.0f / 1024.0f));
					radius = vec_w(center);
				} else {
					s128 offset = shape->center;

					center = moby->joints[shape->u.joint].rows[3];
					add_to(&center, &offset);
					scale_by(&center, moby->scale * (1.0f / 1024.0f));
					radius = shape->radius * moby->scale * (1.0f / 1024.0f);
				}
				volumes[count] = radius * 4.1887903f * radius * radius;
				break;
			}
			case 3: {
				s128 center = shape->center;
				f32 radius, height;

				scale_by(&center, moby->scale);
				radius = vec_w(center) * moby->scale * (1.0f / 1024.0f);
				height = shape->u.height * (moby->scale * (1.0f / 1024.0f));
				volumes[count] = radius * 4.1877432f * radius * radius + radius * 1.5707964f * radius * height;
				break;
			}
			case 4: {
				s128 from = moby->joints[joints[0]].rows[3];
				s128 to = moby->joints[joints[1]].rows[3];
				f32 scale = moby->scale * (1.0f / 1024.0f);
				f32 length = length_of(vu0_sub_xyz(scaled(from, scale), scaled(to, scale)));
				f32 radius = shape->radius * moby->scale * (1.0f / 1024.0f);

				volumes[count] = radius * 1.5707964f * radius * length;
				break;
			}
			}
			total += volumes[count++];
		}
		shape++;
		index++;
	} while (!last);
	n = (s32)(density * total + 0.5f);
	if (limit < n) {
		n = limit;
	}
	for (i = 0; i < n; i++) {
		f32 value = MB_randRange(0.0f, total);
		mobyrandPrimPointsShape_t *volume;
		s32 kind;
		s32 j;

		for (j = 0; j < count; j++) {
			if (value < volumes[j]) {
				break;
			}
			value -= volumes[j];
		}
		volume = shapes[j];
		kind = *(u8 *)volume;
		switch (kind) {
		case 0:
		case 1:
		case 2: {
			s128 center;
			f32 radius;

			if (kind < 2) {
				center = scaled4(volume->center, moby->scale);
				radius = vec_w(center) * moby->scale;
			} else {
				center = scaled(vu0_add_xyz(moby->joints[volume->u.joint].rows[3], volume->center), moby->scale);
				radius = volume->radius * moby->scale;
			}
			radius *= 1.0f / 1024.0f;
			place_in_sphere(points, i, center, radius, moby);
			break;
		}
		case 3: {
			s128 center = scaled(volume->center, moby->scale);
			f32 height = volume->u.height * moby->scale;
			f32 radius = vec_w(center) * moby->scale;
			f32 distance, z;
			s128 offset;

			center = vu0_scale_lit(center, 1.0f / 1024.0f);
			height *= 1.0f / 1024.0f;
			radius *= 1.0f / 1024.0f;
			distance = fastSqrt(MB_randRange(0.0f, radius * radius));
			z = MB_randRange(0.0f, height);
			{
				f32 pair[2];
				s32 vf15;
				s128 lanes = vu0_call_c60(MB_randRot(), vf15);

				pair[0] = vec_x(lanes);
				pair[1] = vec_x(__builtin_prot3w(lanes));
				offset = vu0_set_xyz(offset, vu0_join(vu0_quad_floats(pair[1] * distance, pair[0] * distance), vu0_pair_const_q(0, 0)));
			}
			offset = vu0_set_z(offset, vu0_float_x(z));
			offset = vu0_add_xyz(offset, moby->position);
			points[i] = vu0_add_xyz(center, offset);
			break;
		}
		case 4: {
			s128 from = moby->joints[volume->u.joints[0]].rows[3];
			s128 along = moby->joints[volume->u.joints[1]].rows[3];
			s128 place;
			s128 length_scale = vu0_load_x(moby->scale);
			f32 radius;

			from = vu0_scale_xyz(from, length_scale);
			along = vu0_scale_xyz(along, length_scale);
			along = vu0_sub_xyz(along, from);
			place = vu0_add_xyz(scaled(along, MB_randRange(0.0f, 1.0f)), from);
			radius = volume->radius * moby->scale;
			radius *= 1.0f / 1024.0f;
			place_in_sphere(points, i, place, radius, moby);
			break;
		}
		}
	}
	return n;
}
