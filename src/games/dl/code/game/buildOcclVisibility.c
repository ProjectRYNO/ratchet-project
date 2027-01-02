// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/occlusion_update_from_camera.c.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

typedef struct cameraPosition {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
	/* 0x08 */ f32 z;
	/* 0x0c */ f32 w;
} cameraPosition_t __attribute__((aligned(16)));

typedef struct occlusionSplitMasks {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
	/* 0x08 */ f32 z;
	/* 0x0c */ s32 fC;
	/* 0x10 */ u8 octant_masks[8][128];
} occlusionSplitMasks_t;

extern cameraPosition_t Camera;
extern occlusionSplitMasks_t *OcclOct;
extern s32 OcclMode;
extern s32 OcclInvalidGrid;
extern u8 *OcclPreviousGrid[2];
extern s32 gCurrentCameraIndex;
extern u8 OcclVisibility[128];
extern u8 occlusion_visible_bits[][128] __asm__("OcclVisibility+0x80");

extern u8 *ParseOcclGrid(s32, s32, s32);
extern u8 *GetOcclGridFromPair(s32, s32, s32, s32, s32, s32, f32);
extern void FastMemCopy16(u8 *, u8 *, s32);
extern void FastMemZero16(u8 *, s32);
extern void FastMemOr16(u8 *, u8 *, u8 *, s32);
extern void FastMemSet(u8 *, s32, s32);

/* Puts the visibility mask for the camera cell into the active mask. When the cell has none it
   either ORs together the masks of neighboring cells or falls back as the mode word says
   (pointed table, last cell, or everything visible). The top bit of the last byte is always set. */
GAME_SECTION(BuildOcclVisibility) void BuildOcclVisibility(void)
{
	cameraPosition_t position = Camera;
	s32 ix = position.x * 0.25f;
	s32 iy = position.y * 0.25f;
	s32 iz = position.z * 0.25f;
	u8 *mask;
	u8 *a;
	u8 *b;
	u8 *c;
	occlusionSplitMasks_t *p;
	u8 *e;
	s32 i;
	s32 j;
	s32 k;

	mask = ParseOcclGrid(ix, iy, iz);
	if (mask != 0) {
		OcclInvalidGrid = 0;
		FastMemCopy16(OcclVisibility, mask, 0x80);
		OcclPreviousGrid[gCurrentCameraIndex] = mask;
	} else {
		OcclInvalidGrid = 1;
		if (OcclMode == 0) {
			a = GetOcclGridFromPair(ix - 1, iy, iz, ix + 1, iy, iz, position.x * 0.25f - ix);
			b = GetOcclGridFromPair(ix, iy - 1, iz, ix, iy + 1, iz, position.y * 0.25f - iy);
			c = GetOcclGridFromPair(ix, iy, iz - 1, ix, iy, iz + 1, position.z * 0.25f - iz);
			if (a != 0 || b != 0 || c != 0) {
				FastMemZero16(occlusion_visible_bits[gCurrentCameraIndex], 0x80);
				if (a != 0) {
					FastMemOr16(occlusion_visible_bits[gCurrentCameraIndex], occlusion_visible_bits[gCurrentCameraIndex], a, 0x80);
				}
				if (b != 0) {
					FastMemOr16(occlusion_visible_bits[gCurrentCameraIndex], occlusion_visible_bits[gCurrentCameraIndex], b, 0x80);
				}
				if (c != 0) {
					FastMemOr16(occlusion_visible_bits[gCurrentCameraIndex], occlusion_visible_bits[gCurrentCameraIndex], c, 0x80);
				}
				mask = occlusion_visible_bits[gCurrentCameraIndex];
				OcclPreviousGrid[gCurrentCameraIndex] = mask;
				FastMemCopy16(OcclVisibility, mask, 0x80);
			}
		}
		if (mask == 0) {
			switch (OcclMode) {
			case 2:
				p = OcclOct;
				if (p != 0) {
					i = position.x - p->x > 0.0f;
					j = position.y - p->y > 0.0f;
					k = position.z - p->z > 0.0f;
					FastMemCopy16(OcclVisibility, p->octant_masks[k + j * 2 + i * 4], 0x80);
					break;
				}
			case 0:
				e = OcclPreviousGrid[gCurrentCameraIndex];
				if (e != 0) {
					FastMemCopy16(OcclVisibility, e, 0x80);
					break;
				}
			case 1:
				FastMemSet(OcclVisibility, -1, 0x80);
				break;
			case 3:
			case 4:
				e = OcclPreviousGrid[gCurrentCameraIndex];
				if (e != 0) {
					FastMemCopy16(OcclVisibility, e, 0x80);
				} else {
					FastMemSet(OcclVisibility, -1, 0x80);
				}
				break;
			}
		}
	}
	OcclVisibility[0x7f] |= 0x80;
}
