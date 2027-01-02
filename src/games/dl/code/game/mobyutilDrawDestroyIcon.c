// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf7
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/moby_draw_request_marker.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct iconMoby iconMoby_t;

typedef struct mobyDrawDestroyIconCommandRequest {
	/* 0x00 */ u8 pad00[8];
	/* 0x08 */ s16 kind;
	/* 0x0a */ u8 fA;
	/* 0x0b */ u8 padB;
	/* 0x0c */ s32 place;
} mobyDrawDestroyIconCommandRequest_t;

typedef struct mobyDrawDestroyIconInfo {
	/* 0x00 */ s32 texture;
	/* 0x04 */ s32 color;
	/* 0x08 */ u8 pad08[0x18];
} mobyDrawDestroyIconInfo_t;

typedef struct mobyDrawDestroyIconPlace {
	/* 0x00 */ s128 rows[3];
	/* 0x30 */ s128 position;
	/* 0x40 */ u8 pad40[0x40];
} mobyDrawDestroyIconPlace_t;

extern s128 *FXReg;
typedef struct mobyDrawDestroyIconD_221274 {
	/* 0x00 */ s32 *colors;
	/* 0x04 */ void *texcoords;
} mobyDrawDestroyIconD_221274_t;
extern mobyDrawDestroyIconD_221274_t D_221274;
extern mobyDrawDestroyIconPlace_t *Cuboids;
extern s32 worldUpdateTime;
extern s128 D_229BE0[3];
extern mobyDrawDestroyIconInfo_t CMD_CommandData[];
extern s128 D_3CFFF0[];
extern u8 D_3D0030[];
extern mobyDrawDestroyIconCommandRequest_t *MB_GetCommandVars(iconMoby_t *);
extern f32 FastSin(f32);
extern void SetIconTexture(void *, s32, s32);
extern void SetBlendMode(void *, s32, s32, s32);
extern void FastMemCopy(void *, const void *, u32);
extern void DrawQuad___dupe3(void *, s32);

/* An entry of a table of texture coordinates. */
static inline const u8 *entry(const u8 *table, s32 index)
{
	return table + index * 0x20;
}

/* The four rows of a matrix. */
static inline void set_rows(s128 *m, s128 x, s128 y, s128 z, s128 w)
{
	m[0] = x;
	m[1] = y;
	m[2] = z;
	m[3] = w;
}

/* The point at v turned and moved by m. */
static inline void put_at(s128 *out, const s128 *v, const s128 *m)
{
	s128 r[1];

	r[0] = vu0_turn4(*v, m);
	*out = r[0];
}

/* Makes the matrix of a sprite in the plane of the screen. */
static inline void place_flat(const s128 *at, f32 size, f32 depth, s128 *m)
{
	s128 view = D_229BE0[0];
	s128 side = D_229BE0[1];
	s128 up = D_229BE0[2];
	s128 base;

	side = vu0_scale_xyz(side, vu0_float_x(size));
	up = vu0_scale_xyz(up, vu0_float_x(size));
	base = vu0_resize_at(&view, depth);
	base = vu0_add_xyz(base, *at);
	base = vu0_set_w(base, vu0_w_const(0x3f80));
	set_rows(m, view, side, up, base);
}

/* Moves a point up by half a unit. */
static inline void raise(s128 *point)
{
	*point = vu0_add_z(*point, vu0_const_x(0x3f000000));
}

/* Draws the pulsing mark over the place that a moby is asked to go to. */
GAME_SECTION(MB_DrawDestroyIcon) void MB_DrawDestroyIcon(iconMoby_t *moby)
{
	mobyDrawDestroyIconCommandRequest_t *request = MB_GetCommandVars(moby);
	s32 texture, color;
	f32 alpha;
	s128 point;
	s128 m[4];
	s32 i;

	if (request == 0 || request->place < 0 || request->kind != 2 || !request->fA) {
		return;
	}
	texture = CMD_CommandData[request->kind].texture;
	if (texture == 0) {
		return;
	}
	color = CMD_CommandData[request->kind].color;
	alpha = (FastSin((f32)(worldUpdateTime % 90) / 90.0f * 6.2831855f - 3.1415927f) + 1.0f) * 0.5f * 191.0f + 64.0f;
	color = (color & 0xffffff) | ((s32)alpha << 24);
	point = Cuboids[request->place].position;
	raise(&point);
	SetIconTexture(&FXReg, texture, 0);
	SetBlendMode(&FXReg, 0, 1, 1);
	D_221274.colors[0] = color;
	D_221274.colors[1] = color;
	D_221274.colors[2] = color;
	D_221274.colors[3] = color;
	FastMemCopy(D_221274.texcoords, entry(D_3D0030, 3), 0x20);
	place_flat(&point, 1.0f, -0.5f, m);
	for (i = 0; i < 4; i++) {
		put_at(&FXReg[i], &D_3CFFF0[i], m);
	}
	DrawQuad___dupe3(&FXReg, 1);
}
