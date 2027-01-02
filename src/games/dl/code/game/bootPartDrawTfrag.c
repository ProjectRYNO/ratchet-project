// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf12
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/tfrag_draw.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

extern s128 Camera;
extern s32 *vu1_bufPtr;
extern s32 *TfragVu1Marker;
extern s32 GSloc;
extern s32 GSbase;
extern void VU1_addDataDirect(u32, s32, u32);
extern void PreserveRegs(void);
extern void FlushCache(s32);
extern void TfragProc(void);
extern void DmaTfragTextures(void);
extern void RestoreRegs(void);
extern u8 LightTfragsData[];
extern void FastFromSpr(void *, s32, s32);

/* The unit matrix, each row the next one turned by a lane. */
static inline void unit_matrix(s128 *m)
{
	s128 w = vu0_unit_r();
	s128 z = vu0_rotate_lanes(w);
	s128 y = vu0_rotate_lanes(z);
	s128 x = vu0_rotate_lanes(y);

	m[3] = w;
	m[2] = z;
	m[1] = y;
	m[0] = x;
}

/* The product of two matrices, out = b * a. */
static inline void multiply(s128 *out, const s128 *a, const s128 *b)
{
	s128 x = a[0], y = a[1], z = a[2], w = a[3];
	s128 r0, r1, r2, r3;
	s32 acc;

	r0 = vu0_turn4_row(b[0], x, y, z, w, acc);
	r1 = vu0_turn4_row(b[1], x, y, z, w, acc);
	r2 = vu0_turn4_row(b[2], x, y, z, w, acc);
	r3 = vu0_turn4_row(b[3], x, y, z, w, acc);
	out[0] = r0;
	out[1] = r1;
	out[2] = r2;
	out[3] = r3;
}

/* Remembers the packet's start and leaves room for four words. */
static inline void mark(void)
{
	s32 *q = vu1_bufPtr;

	TfragVu1Marker = q;
	q += 4;
	vu1_bufPtr = q;
}

/* Builds the view matrix, sends it to the vector unit, uploads the terrain textures and draws
   the terrain. */
GAME_SECTION(DrawTfrag) void DrawTfrag(void)
{
	s128 m[4];

	unit_matrix(m);
	m[3] = vu0_set_w(vu0_scale_xyz(Camera, vu0_const_x(0xc4800000)), vu0_w_bits(0x3f800000));
	multiply(m, &Camera - 16, m);

	GSloc = GSbase;
	mark();
	VU1_addDataDirect(5, (s32)m, 4);
	VU1_addDataDirect(0x14d, (s32)m, 4);
	PreserveRegs();
	FlushCache(0);
	TfragProc();
	DmaTfragTextures();
	RestoreRegs();
	FastFromSpr(LightTfragsData, 0x3000, 0x40);
}
