// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf15
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/system/font_bank_relocate.c. Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"

typedef struct entry {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s32 packets;
	/* 0x14 */ u8 pad14[0x1c - 0x14];
	/* 0x1c */ u16 packetOffset;
	/* 0x1e */ u8 pad1E[0x28 - 0x1e];
	/* 0x28 */ u8 packetCount;
	/* 0x29 */ u8 pad29[0x40 - 0x29];
} entry_t;

typedef struct request {
	/* 0x00 */ s32 texture;
	/* 0x04 */ s32 pad4[3];
	/* 0x10 */ s32 minFilter;
	/* 0x14 */ s32 magFilter;
	/* 0x18 */ s32 pad18[2];
	/* 0x20 */ s32 clampS;
	/* 0x24 */ s32 clampT;
} request_t;

typedef struct texture {
	/* 0x00 */ u8 pad0[4];
	/* 0x04 */ s16 width;
	/* 0x06 */ s16 height;
	/* 0x08 */ s16 levels;
	/* 0x0a */ s16 base;
	/* 0x0c */ s16 mipBase;
	/* 0x0e */ s16 palette;
} texture_t;

typedef struct heap {
	/* 0x00 */ u8 pad0[0x2c];
	/* 0x2c */ s32 address;
} heap_t;

extern heap_t GSmem;
extern entry_t *Tfrags;
extern s32 TfragCnt;
extern f32 TfragRadius;
extern f32 TfragDists[];
extern s32 D_00241B18[] __asm__("LevelChunk+0x18");
extern void SetTfragDists(void);

/* Takes over a loaded font bank: turns its packet offsets into addresses and rewrites every texture request as the GS registers that select it. */
GAME_SECTION(ParseTfrag) void ParseTfrag(s32 *header, texture_t *textures)
{
	s32 i;
	s32 j;
	s32 n;
	entry_t *entries;
	f32 scale;

	TfragCnt = header[1];
	scale = *(f32 *)&header[2];
	TfragRadius = scale;
	D_00241B18[0] = header[3];
	TfragDists[0] = scale * 6.0f;
	TfragDists[1] = scale * 4.0f;
	TfragDists[2] = scale + scale;
	SetTfragDists();
	entries = (entry_t *)((u8 *)header + header[0]);
	Tfrags = entries;
	for (n = 0; n < TfragCnt; n++) {
		*(s32 *)&Tfrags[n].packets = (s32)entries + *(s32 *)&Tfrags[n].packets;
	}
	for (i = 0; i < TfragCnt; i++) {
		for (j = 0; j < Tfrags[i].packetCount; j++) {
			u64 *p = (u64 *)(Tfrags[i].packets + Tfrags[i].packetOffset + j * 0x50);
			request_t *request = (request_t *)p;
			s32 heap = GSmem.address >> 8;
			s32 index = request->texture;
			texture_t *texture = &textures[index];
			s32 minFilter = request->minFilter;
			s32 magFilter = request->magFilter;
			s32 clampS = request->clampS;
			s32 clampT = request->clampT;
			s32 levels = texture->levels;
			s32 width = texture->width;
			s32 palette = texture->palette + heap;
			s32 mipBase = texture->mipBase + heap;
			s32 base = texture->base + heap;
			s32 widthBits, heightBits, bufferWidth, mipWidth;
			mipWidth = width >> 7;
			if (mipWidth <= 0) mipWidth = 1;
			bufferWidth = width >> 6;
			if (bufferWidth <= 0) bufferWidth = 1;
			heightBits = fastLog2((s32)texture->height);
			widthBits = fastLog2(width);
			p[0] = (u64)0 | ((u64)bufferWidth << 14) | ((u64)0x13 << 20) | ((u64)widthBits << 26)
				 | ((u64)heightBits << 30) | ((u64)1 << 34) | ((u64)base << 37) | ((u64)4 << 61);
			p += 2;
			p[0] = 0 | ((u64)(levels - 1) << 2) | ((u64)1 << 5) | ((u64)magFilter << 6) | ((u64)minFilter << 32);
			p += 2;
			p[0] = (u64)clampS | ((u64)clampT << 2) | ((u64)index << 24);
			p += 2;
			p[2] = 0;
			p[0] = 0 | ((u64)mipWidth << 14) | ((u64)mipBase << 20) | ((u64)1 << 34)
				| ((u64)palette << 40) | ((u64)1 << 54);
		}
	}
}
