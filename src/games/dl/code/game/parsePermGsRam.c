// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/level_textures_upload.c. Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

extern s32 GSmem[];
extern s32 GSloc, GSbase;
typedef struct gs {
	/* 0x00 */ u8 pad[0x3edc];
	/* 0x3edc */ s32 vram_start;
} gs_t;
extern gs_t snow;
extern u64 SnowTexture[];
extern s32 sceGsSetDefLoadImage(void *, s16, s16, s16, s32, s32, s16, s16);
extern s32 FlushCache(s32);
extern s32 sceGsExecLoadImage(u64 *, u64 *);
extern s32 sceGsSyncPath(s32, s32);

/* Uploads textures from base to GS memory: image_count entries (8-bit, 16-bit or 32-bit, chosen by
 * the entry's pixel format) at consecutive blocks, then indexed_count PSMT8H images from a second
 * VRAM base, and last a small fixed 32-bit image. Each entry is four words: format,
 * height << 16 | width and two data offsets. */
GAME_SECTION(ParsePermGsRam) void ParsePermGsRam(u8 *base, s32 image_count, s32 indexed_count, s32 *entry)
{
	u8 buf[0x60];
	s32 vram_start, high_vram, i, j;

	vram_start = GSmem[11];
	GSloc = vram_start;
	GSbase = vram_start;
	for (i = 0; i < image_count; i++, entry += 4) {
		u8 *pixels = base + entry[3];
		s32 width = entry[1] & 0xffff;
		s32 height = entry[1] >> 16;
		s32 vram_addr = GSloc;
		if (entry[0] == 0x13) {
			s32 one = 1;
			s32 t = width >> 6;
			s32 size;
			if (t == 0) t = one;
			sceGsSetDefLoadImage(buf, vram_addr >> 8, t, 0x13, 0, 0, width, height);
			size = width * height;
			if (size <= 0xff) size = 0x100;
			GSloc += size;
		} else if (entry[0] == 2) {
			sceGsSetDefLoadImage(buf, vram_addr >> 8, 1, 2, 0, 0, 0x10, 0x10);
			GSloc += 0x200;
		} else if (entry[0] == 0) {
			sceGsSetDefLoadImage(buf, vram_addr >> 8, 1, 0, 0, 0, 0x10, 0x10);
			GSloc += 0x400;
		}
		FlushCache(0);
		sceGsExecLoadImage((u64 *)buf, (u64 *)pixels);
		sceGsSyncPath(0, 0);
	}
	high_vram = GSmem[17];
	GSbase = GSloc;
	if (indexed_count > 0) {
		j = indexed_count;
		do {
			s32 width = entry[1] & 0xffff;
			s32 height = entry[1] >> 16;
			u8 *pixels = base + entry[2];
			s32 t = width >> 6;
			if (t == 0) t = 1;
			sceGsSetDefLoadImage(buf, high_vram >> 8, t, 0x1b, 0, 0, width, height);
			j--;
			entry += 4;
			high_vram += width * height * 4;
			FlushCache(0);
			sceGsExecLoadImage((u64 *)buf, (u64 *)pixels);
			sceGsSyncPath(0, 0);
		} while (j != 0);
	}
	vram_start = GSloc;
	snow.vram_start = vram_start;
	sceGsSetDefLoadImage(buf, vram_start >> 8, 1, 0, 0, 0, 8, 8);
	GSloc += 0x100;
	FlushCache(0);
	sceGsExecLoadImage((u64 *)buf, SnowTexture);
	sceGsSyncPath(0, 0);
	GSbase = GSloc;
}
