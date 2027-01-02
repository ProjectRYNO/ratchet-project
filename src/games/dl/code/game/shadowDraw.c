// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2 -G16
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/shadow_volumes_draw.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "effectVu.h"

typedef struct shadowDrawTag {
	/* 0x00 */ u32 w0;
	/* 0x04 */ u32 w1;
	/* 0x08 */ u32 w2;
	/* 0x0c */ u32 w3;
} shadowDrawTag_t;

typedef struct shadowDrawCaster {
	/* 0x00 */ s32 count;
	/* 0x04 */ s32 closed;
} shadowDrawCaster_t;

typedef struct shadowDrawDisplay {
	/* 0x00 */ u8 pad0[0x150];
	/* 0x150 */ u16 width;
	/* 0x152 */ u16 height;
} shadowDrawDisplay_t;

extern u32 *vu1_bufPtr;
extern u64 shadow_init_gs_regs[];
extern u8 D_3D9CC0[];
extern u8 aaBuff[];
extern s32 ShadowScreenTL[4];
extern u8 CheatsActivated[2];
extern u8 ShadowPlane[16];
s32 D_21FC98[2] GAME_GP_DATA = {0,0};


extern void ShadowClearStencil(void);
extern void ShadowDrawStencil(s32, s32);
extern void ShadowSetupMatrices(void);
extern void ShadowSetupVectors(shadowDrawCaster_t *);
extern s32 ShadowCreatePillVolume(u8 *);
extern s128 ShadowProjectPointsClipped(u8 *, s32);
extern void ShadowProjectPoints(u8 *, s32);
extern s32 FastBsphereCheck(s128 *, f32);
extern s32 ShadowTransformPointsWorldToFrustum(s32);
extern void ShadowTransformPointsFrustumToScreenWithBFC(s32);
extern void ShadowTransformPointsWorldToScreenWithBFC(s32);
extern void ShadowBackfaceCullingClipped(s32);
extern void ShadowBackfaceCullingTB(void);
extern void ShadowDrawVolumeClipped(s32, s32, s32, s32);
extern void ShadowCapVolume(s32, s32, s32);
extern void ShadowDrawVolume(s32, s32, s32, s32);

/* Writes the size of the packet into its opening tag, or drops the tag when nothing followed it. */
static inline void end_packet(u32 *start)
{
	s32 n = ((vu1_bufPtr - start) >> 2) - 1;

	if (n > 0) {
		start[0] = 0x10000000 | n;
		start[2] = 0;
		start[3] = n | 0x50000000;
	} else {
		vu1_bufPtr = start;
	}
}

/* Draws the shadow volumes of each caster's shapes into the packet, after setting up the draw
   area and the screen offset. */
GAME_SECTION(DrawShadow) void DrawShadow(u8 *next, s32 a1, s32 a2, s32 first, s32 last)
{
	u32 *tag;
	s32 front, back;
	shadowDrawCaster_t *caster;
	s32 i;
	s32 n;
	s32 closed;
	f32 x, y;

	if (first != 0) {
		ShadowClearStencil();
	}
	caster = (shadowDrawCaster_t *)next;
	vu1_bufPtr[0] = 0x30000007;
	vu1_bufPtr[1] = (u32)shadow_init_gs_regs;
	vu1_bufPtr[2] = 0x13000000;
	vu1_bufPtr[3] = 0x50000007;
	vu1_bufPtr += 4;
	vu1_bufPtr[0] = 0x30000003;
	vu1_bufPtr[1] = (u32)D_3D9CC0;
	vu1_bufPtr[2] = 0x13000000;
	vu1_bufPtr[3] = 0x50000003;
	x = ((s16)((shadowDrawDisplay_t *)aaBuff)->width >> 1) - 2047.5f;
	y = ((s16)((shadowDrawDisplay_t *)aaBuff)->height >> 1) - 2047.5f;
	vu1_bufPtr += 4;
	tag = vu1_bufPtr;
	*(s128 *)ShadowScreenTL = vu0_set_xy(*(s128 *)ShadowScreenTL, vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0)));
	vu1_bufPtr += 4;
	if (CheatsActivated[1] != 0) {
		front = 0;
		back = 1;
	} else {
		front = 1;
		back = 0;
	}
	ShadowSetupMatrices();
	while (caster->count != 0) {
		next += 0x30;
		ShadowSetupVectors(caster);
		for (i = 0; i < caster->count; i++) {
			closed = caster->closed;
			n = ShadowCreatePillVolume(next);
			next += 0x30;
			if (n < 4) {
				continue;
			}
			if (closed != 0) {
				s128 point = ShadowProjectPointsClipped(ShadowPlane, n);
				s32 side = FastBsphereCheck(&point, 1.0e20f);

				if (side == -1) {
					continue;
				}
				if (side == 1) {
					closed = 0;
				}
			} else {
				ShadowProjectPoints(ShadowPlane, n);
			}
			if (closed != 0) {
				s32 mask = ShadowTransformPointsWorldToFrustum(n);

				if (mask & 0xc00) {
					continue;
				}
				if ((mask & 0x3c0) && !(mask & 0x20)) {
					continue;
				}
				closed = mask & 0x3f;
				if (closed == 0) {
					ShadowTransformPointsFrustumToScreenWithBFC(n);
				}
			} else {
				ShadowTransformPointsWorldToScreenWithBFC(n);
			}
			if (closed != 0) {
				s32 flag;

				n--;
				flag = last == 0;
				ShadowBackfaceCullingClipped(n);
				ShadowDrawVolumeClipped(front, n, D_21FC98[0], flag);
				if (closed & 0x20) {
					ShadowCapVolume(D_21FC98[0], n, flag);
				}
				ShadowDrawVolumeClipped(back, n, D_21FC98[1], flag);
			} else {
				ShadowBackfaceCullingTB();
				n--;
				ShadowDrawVolume(front, n, D_21FC98[0], last == 0);
				ShadowDrawVolume(back, n, D_21FC98[1], last == 0);
			}
		}
		caster = (shadowDrawCaster_t *)next;
	}
	end_packet(tag);
	ShadowDrawStencil(a1, a2);
}
