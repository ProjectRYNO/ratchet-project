// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf8 -G16
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/menu_preview_draw_card.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "weaponsVector.h"

typedef struct wpnQuad {
	/* 0x00 */ s128 *corners;
	/* 0x04 */ s32 *colors;
	/* 0x08 */ void *image;
} wpnQuad_t;

typedef struct wpnWeaponCamera {
	/* 0x00 */ s128 position;
	/* 0x10 */ s128 f10;
	/* 0x20 */ s128 basis[3];
} wpnWeaponCamera_t;

typedef struct wpnMenuPreview {
	/* 0x00 */ u8 pad0[8];
	/* 0x08 */ s16 kind;
	/* 0x0a */ u8 padA[0x38 - 0xa];
	/* 0x38 */ f32 camera_fraction;
} wpnMenuPreview_t;

typedef struct wpnMenuPreviewLayout {
	/* 0x00 */ s32 f0;
	/* 0x04 */ f32 f4;
	/* 0x08 */ f32 depth;
	/* 0x0c */ f32 depth_span;
} wpnMenuPreviewLayout_t;

typedef struct wpnMarker {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
} wpnMarker_t;

extern wpnQuad_t FXReg;
extern wpnWeaponCamera_t Camera;
extern wpnMenuPreview_t _WPN_umv;
extern wpnMenuPreviewLayout_t WPN_Profiles_Main[];
extern u8 D_3D0030[];
extern s32 g_BloomFlag;

extern void FastMemCopy(void *, const void *, u32);
extern void SetTexture(void *, s32);
extern void SetBlendMode(void *, s32, s32, s32);
extern void DrawQuad___dupe3(void *, s32);
extern void WPN_PostFX_Screen(wpnMarker_t *);

/* Entry i of a table of 0x20 byte entries. */
static inline u8 *entry(u8 *table, s32 i)
{
	return table + i * 0x20;
}

/* Sets the corners of the quad around a point, from its two half axes. */
static inline void set_corners(s128 centre, const s128 *a, const s128 *b, s128 size)
{
	FXReg.corners[0] = vu0_sub_xyz(vu0_add_xyz(centre, vu0_scale_xyz(*a, size)), vu0_scale_xyz(*b, size));
	FXReg.corners[1] = vu0_add_xyz(vu0_add_xyz(centre, vu0_scale_xyz(*a, size)), vu0_scale_xyz(*b, size));
	FXReg.corners[2] = vu0_sub_xyz(vu0_sub_xyz(centre, vu0_scale_xyz(*a, size)), vu0_scale_xyz(*b, size));
	centre = vu0_sub_xyz(centre, vu0_scale_xyz(*a, size));
	centre = vu0_add_xyz(centre, vu0_scale_xyz(*b, size));
	FXReg.corners[3] = centre;
}

/* Gives the four corners of the quad one color. */
static inline void set_color(s32 color)
{
	FXReg.colors[0] = color;
	FXReg.colors[1] = color;
	FXReg.colors[2] = color;
	FXReg.colors[3] = color;
}

/* Draws the quad with a texture. */
static inline void draw(s32 mode)
{
	SetTexture(&FXReg, 0x16);
	SetBlendMode(&FXReg, mode, 1, 1);
	DrawQuad___dupe3(&FXReg, 1);
}

/* Stores v scaled to length 1; a zero vector stays zero. */
static inline void store_unit(s128 *out, s128 v)
{
	s128 *place = out;
	s128 r = v;

	vu0_normalize(&r);
	*place = r;
}

/* v turned around an axis. */
static inline s128 turn_about(s128 v, s128 axis, f32 angle)
{
	/* the root of 2 is pinned to $vf4. It and the sine and cosine have a rank of 1/3 and 3/10 in local-alloc.c (two
	 * references in three instructions, three in five), so the root would take $vf3 first and leave $vf4 to the other. */
	register s128 root __asm__("vf4");
	s128 quat = vu0_axis_quat(axis, angle);

	vu0_root2_to(root);

	return vu0_spin_back(v, vu0_scale(quat, root));
}

/* The size 1. */
static inline s128 full_size(void)
{
	return WORDS_CONST_X(0x3f800000);
}

/* The point at a height below the camera. */
static inline s128 above_camera(void)
{
	const s128 *view = Camera.basis;

	s128 up = vu0_scale_xyz(view[2], full_size());

	return vu0_sub_xyz(Camera.position, up);
}

/* The dot product of a and b. */
static inline f32 dot(s128 a, s128 b)
{
	s128 saved[1];
	s128 sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

	saved[0] = sum;
	return vu0_read_x(sum);
}

/* Draws the frame of a marker: a dark quad over the screen, then the marker's card with its shadow, tilted to the camera. */
GAME_SECTION(WPN_PostFX_Showcase) void WPN_PostFX_Showcase(wpnMarker_t *marker)
{
	s128 one = full_size();
	s128 m[3];
	const s128 *view = Camera.basis;
	s128 front, turned, centre, place, normal, two;
	register s128 side __asm__("vf6");
	f32 depth, span;
	s32 kind;
	const wpnMenuPreviewLayout_t *row;

	side = Camera.position;
	front = vu0_add_xyz(side, vu0_scale_xyz(view[0], WORDS_CONST_X(0x3f000000)));
	set_corners(front, &view[1], &view[2], one);
	FastMemCopy(FXReg.image, entry(D_3D0030, 3), 0x20);
	set_color(0);
	draw(1);
	front = view[0];
	side = view[1];
	m[0] = front;
	m[1] = side;
	m[2] = view[2];
	turned = turn_about(front, side, -0.17453292f);
	kind = _WPN_umv.kind;
	span = WPN_Profiles_Main[kind].depth_span + 1.5f;
	depth = WPN_Profiles_Main[kind].depth + -0.5f;
	depth += _WPN_umv.camera_fraction * span;
	{
		s128 *out = &m[0];
		s128 unit = turned;

		vu0_normalize(&unit);
		/* Keep side in vf6 across the normalization. */
		*out = unit;
	}
	{
		s128 a = m[0];
		s128 c = m[1];

		store_unit(&m[2], vu0_cross_xyz(c, a, c));
	}
	row = WPN_Profiles_Main;
	/* the test leaves no code. It ends cse's block, so cse forgets that row holds a known symbol and keeps it as
	 * the first operand of the addu below. */
	if (row == NULL) {
		row = NULL;
	}
	row = row + kind;
	centre = marker->position;
	place = centre;
	place = vu0_add_xyz(place, vu0_scale_xyz(m[0], WORDS_CONST_X(0xbf000000)));
	{
		s128 up = m[2];

		front = vu0_scale_xyz(up, wordsFromFloat(depth));
		place = vu0_add_xyz(place, vu0_sub_xyz(front, vu0_scale_xyz(up, vu0_load_x(row->f4))));
	}
	normal = vu0_sub_xyz(above_camera(), place);
	vu0_normalize(&normal);
	if (dot(normal, m[2]) < 0.0f) {
		m[0] = vu0_neg_xyz(normal);
	}
	two = WORDS_CONST_X(0x40000000);
	g_BloomFlag |= 1;
	centre = vu0_add_xyz(place, vu0_scale_xyz(m[2], WORDS_CONST_X(0x3d75c28f)));
	set_corners(centre, &m[0], &m[1], two);
	FastMemCopy(FXReg.image, entry(D_3D0030, 3), 0x20);
	set_color(0xff20b020);
	draw(1);
	centre = place;
	set_corners(centre, &m[0], &m[1], two);
	FastMemCopy(FXReg.image, entry(D_3D0030, 3), 0x20);
	set_color(0x80000000);
	draw(4);
	WPN_PostFX_Screen(marker);
}
