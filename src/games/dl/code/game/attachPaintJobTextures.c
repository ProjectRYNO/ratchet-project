// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/texture_bundle_upload.c. Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"

typedef struct texImage {
	/* 0x00 */ s32 pad0[2];
	/* 0x08 */ s32 width;
	/* 0x0c */ s32 height;
	/* 0x10 */ s32 pad10[4];
	/* 0x20 */ u8 clut[0x400];
	/* 0x420 */ u8 pixels[1];
} texImage_t;

extern void sceGsSetDefLoadImage(void *, s16, s16, s16, s32, s32, s16, s16);
extern void FlushCache(s32);
extern int sceGsExecLoadImage(u64 *p1, u64 *p2);
extern s32 sceGsSyncPath(s32, s32);

/* Uploads each CLUT and image of a texture bundle to GS memory, writes one packed TEX0 word per image
 * to out and returns the next free texture base. */
GAME_SECTION(AttachPaintJobTextures) s32 AttachPaintJobTextures(s32 tbp, s32 cbp, s32 *bundle, s32 *countp, u64 *out)
{
	u64 gs[12];
	s32 *offp = bundle;
	s32 i;

	*countp = *offp++;
	for (i = 0; i < *countp;) {
		texImage_t *img = (texImage_t *)((u8 *)bundle + *offp);
		u8 *clut = img->clut;
		s32 cbp8 = cbp >> 8;
		s32 tbp8;
		s32 tbw;
		s32 lw;

		sceGsSetDefLoadImage(gs, cbp8, 1, 0, 0, 0, 16, 16);
		FlushCache(0);
		tbp8 = tbp >> 8;
		sceGsExecLoadImage(gs, (u64 *)clut);
		cbp += 0x400;
		offp++;
		sceGsSyncPath(0, 0);
		tbw = img->width >> 6;
		lw = fastLog2(img->width);
		if (tbw <= 0) {
			tbw = 1;
		}
		sceGsSetDefLoadImage(gs, tbp8, tbw, 0x1b, 0, 0, img->width, img->height);
		FlushCache(0);
		sceGsExecLoadImage(gs, (u64 *)img->pixels);
		sceGsSyncPath(0, 0);
		out[i] = (u64)tbp8 | ((u64)tbw << 14) | ((u64)0x1b << 20) | ((u64)lw << 26) | ((u64)lw << 30)
			   | ((u64)1 << 34) | ((u64)cbp8 << 37) | ((u64)4 << 61);
		tbp += img->width * img->height * 4;
		i++;
	}
	return tbp;
}
