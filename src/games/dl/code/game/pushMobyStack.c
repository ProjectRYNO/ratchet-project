// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/moby/moby_extra_class_register.c. Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"

typedef struct classStack {
	/* 0x00 */ s32 count;
	/* 0x04 */ s32 ids[40];
	/* 0xa4 */ s32 starts[40];
	/* 0x144 */ s32 slots[40];
	/* 0x1e4 */ s32 addresses[40];
	/* 0x284 */ s32 flags[40];
} classStack_t;

typedef struct textureFile {
	/* 0x00 */ s32 unused[2];
	/* 0x08 */ s32 width;
	/* 0x0c */ s32 height;
	/* 0x10 */ s32 f10;
	/* 0x14 */ s32 unused14[2];
	/* 0x1c */ s32 format;
	/* 0x20 */ u8 clut[0x400];
	/* 0x420 */ u8 data[1];
} textureFile_t;

typedef struct textureRecord {
	/* 0x00 */ u32 unused;
	/* 0x04 */ s16 width;
	/* 0x06 */ s16 height;
	/* 0x08 */ s16 format;
	/* 0x0a */ s16 base;
	/* 0x0c */ s16 palette;
	/* 0x0e */ s16 unusedE;
} textureRecord_t;

extern u8 MobyClassLookup[];
extern classStack_t MobyStack;
extern s32 MobyClassIndex;
extern s32 MobyTexCnt;
typedef struct vram {
	/* 0x00 */ s32 next;
} vram_t;
extern vram_t GSbase;
extern s32 GSloc;
extern u32 MobyTexLocs[];
extern s32 MobyMipDists[];
extern u8 D_00247160[] __asm__("MobyTexLookup-0x10");
typedef struct vramLayout {
	/* 0x00 */ s32 unused[11];
	/* 0x2c */ s32 f2C;
} vramLayout_t;
extern vramLayout_t GSmem;
extern u64 ArmorLoad[];
extern u64 ViewerGsRegs[][3];
u8 dummy_tex_refs GAME_GP_DATA = 0;

extern void VU1_syncChain(s32);
extern void FastMemSet(void *, s32, s32);
extern void SwizzleTextureInPlace(void *, s32, s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s16, s16, s32, s32, s16, s16);
extern void FlushCache(s32);
extern s32 sceGsExecLoadImage(void *, void *);
extern void sceGsSyncPath(s32, s32);
extern void ParseMoby(void *, void *, void *, s32);

/* Registers an extra object class on top of the level's own unless it is already registered: saves the state
   needed to undo it when asked, uploads its textures when given, and registers it. Without textures, modes 1 to
   3 use ready-made texture entries. */
GAME_SECTION(PushMobyStack) void PushMobyStack(s32 class_id, void *class_data, s32 *textures, s32 mode, s32 temp)
{
	u8 head[16] __attribute__((aligned(16)));
	textureRecord_t rows[15];
	u8 packet[96];
	s32 *offsets;
	textureFile_t *tex;
	textureRecord_t *row;
	s32 i, count, slot;

	if (MobyClassLookup[class_id] != 255) {
		return;
	}
	if (temp) {
		if (MobyStack.count >= 40) {
			return;
		}
		VU1_syncChain(1);
		MobyStack.ids[MobyStack.count] = class_id;
		MobyStack.starts[MobyStack.count] = MobyClassIndex;
		MobyStack.slots[MobyStack.count] = MobyTexCnt;
		MobyStack.addresses[MobyStack.count] = GSbase.next;
		MobyStack.flags[MobyStack.count] = 0;
		MobyStack.count++;
	}
	slot = MobyTexCnt;
	FastMemSet(head, -1, 0x10);
	if (textures) {
		offsets = textures;
		count = *offsets++;
		for (i = 0; i < count; i++, offsets++) {
			s32 amount;
			row = &rows[i];
			tex = (textureFile_t *)((u8 *)textures + *offsets);
			head[i] = MobyTexCnt;
			MobyTexLocs[MobyTexCnt] = (u32)tex->data;
			MobyTexLocs[MobyTexCnt] += (fastLog2(tex->width)) << 28;
			SwizzleTextureInPlace(tex->data, tex->f10, tex->width, tex->height);
			if (tex->format >= 2) {
				SwizzleTextureInPlace(tex->data + tex->width * tex->height, tex->f10, tex->width >> 1, tex->height >> 1);
			}
			if (MobyTexCnt < 256) {
				MobyTexCnt++;
			}
			row->width = tex->width;
			row->height = tex->height;
			row->format = tex->format;
			row->format = row->format < 4 ? row->format : 3;
			sceGsSetDefLoadImage(packet, GSbase.next >> 8, 1, 0, 0, 0, 16, 16);
			FlushCache(0);
			sceGsExecLoadImage(packet, tex->clut);
			sceGsSyncPath(0, 0);
			row->base = (GSbase.next - GSmem.f2C) >> 8;
			GSbase.next += 0x400;
			if (tex->format >= 3) {
				sceGsSetDefLoadImage(packet, GSbase.next >> 8, 1, 19, 0, 0, tex->width >> 2, tex->height >> 2);
				FlushCache(0);
				{
					s32 size = tex->width * tex->height;
					sceGsExecLoadImage(packet, tex->data + ((size * 5) >> 2));
				}
				sceGsSyncPath(0, 0);
				row->palette = (GSbase.next - GSmem.f2C) >> 8;
				row->unusedE = 0;
				amount = (tex->width * tex->height) >> 4;
				if (amount < 256) {
					amount = 256;
				}
				GSbase.next += amount;
			}
		}
		GSloc = GSbase.next;
	} else if (mode) {
		if (mode == 1) {
			s32 j;
			for (j = 0; j < 2; j++) {
				ViewerGsRegs[j][0] = ArmorLoad[9 + j];
			}
		} else if (mode == 2) {
			s32 j;
			for (j = 0; j < 2; j++) {
				ViewerGsRegs[j][0] = ArmorLoad[12 + j];
			}
		} else if (mode == 3) {
			s32 j;
			for (j = 0; j < 3; j++) {
				ViewerGsRegs[j][0] = ArmorLoad[15 + j];
			}
		}
		{
			s32 k;
			for (k = 0; k < 4; k++) {
				ViewerGsRegs[k][1] = 0xffa0000000e0UL;
				ViewerGsRegs[k][2] = 0x40000400004000UL;
			}
		}
		ParseMoby(class_data, 0, &dummy_tex_refs, class_id);
		MobyMipDists[MobyClassIndex - 1] = 0xfffc0000;
		FastMemSet(D_00247160 + MobyClassIndex * 16, -1, 0x10);
		return;
	}
	ParseMoby(class_data, (u8 *)rows - slot * 16, head, class_id);
}
