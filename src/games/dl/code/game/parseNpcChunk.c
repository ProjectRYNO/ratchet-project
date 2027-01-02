// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/system/level_header_load.c. Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

typedef struct sceneBlockData {
	/* 0x00 */ u8 p0[0x14];
	/* 0x14 */ s32 f14;
	/* 0x18 */ s32 *f18;
	/* 0x1c */ s32 data;
} sceneBlockData_t;

typedef struct sceneMobyBlock {
	/* 0x00 */ s32 class_id;
	/* 0x04 */ s32 data_offset;
	/* 0x08 */ u8 p8[0x8];
	/* 0x10 */ sceneBlockData_t moby_data;
} sceneMobyBlock_t;

typedef struct sceneHeader {
	/* 0x00 */ s16 frame_count;
	/* 0x02 */ s16 moby_count;
	/* 0x04 */ s16 f4;
	/* 0x06 */ s16 f6;
	/* 0x08 */ s16 f8;
	/* 0x0a */ u8 pA[0x2];
	/* 0x0c */ s32 camera_offset;
	/* 0x10 */ u128 f10[4];
	/* 0x50 */ s32 f50[1];
} sceneHeader_t;

typedef struct mobyClass {
	/* 0x00 */ u8 p0[0x6];
	/* 0x06 */ u8 f6;
} mobyClass_t;

typedef struct object_464648 {
	/* 0x00 */ u8 p0[0x24];
	/* 0x24 */ mobyClass_t *moby_class;
	/* 0x28 */ u8 p28[0xa];
	/* 0x32 */ s16 f32;
	/* 0x34 */ u16 mode_bits;
	/* 0x36 */ u8 p36[0x2];
	/* 0x38 */ u64 color;
	/* 0x40 */ void *pvars;
	/* 0x44 */ u8 p44[0x20];
	/* 0x64 */ u8 f64;
	/* 0x65 */ u8 f65;
	/* 0x66 */ u8 f66;
	/* 0x67 */ u8 p67[0x31];
	/* 0x98 */ s32 f98;
	/* 0x9c */ u8 p9C[0x10];
	/* 0xac */ void *fAC;
	/* 0xb0 */ u8 pB0[0x4];
	/* 0xb4 */ s16 fB4;
} object_464648_t;

typedef struct moby {
	/* 0x00 */ u8 p0[0x38];
	/* 0x38 */ u64 color;
} moby_t;

typedef struct hero {
	/* 0x00 */ u8 p0[0x2ef0];
	/* 0x2ef0 */ moby_t *moby;
} hero_t;

typedef struct levelLoadState {
	/* 0x00 */ u8 p0[0x78];
	/* 0x78 */ s32 camera_frame;
	/* 0x7c */ u8 p7C[0x4];
	/* 0x80 */ s16 frame_count;
	/* 0x82 */ u8 p82[0x2];
	/* 0x84 */ s16 moby_count;
	/* 0x86 */ u8 p86[0x2];
	/* 0x88 */ s16 f88;
	/* 0x8a */ u8 p8A[0xa];
	/* 0x94 */ u8 *camera_keys;
	/* 0x98 */ u8 p98[0x10];
	/* 0xa8 */ void *compressed_data;
	/* 0xac */ sceneHeader_t *data;
	/* 0xb0 */ u8 pB0[0x1c];
	/* 0xcc */ s16 fCC;
	/* 0xce */ s16 fCE;
	/* 0xd0 */ u8 pD0[0x120];
	/* 0x1f0 */ object_464648_t *mobys[1];
} levelLoadState_t;

extern s32 D_1170D0[];
extern levelLoadState_t Scene;
extern u128 level_header_colors[] __asm__("Scene+0x30");
extern hero_t *g_Hero[];
u8 g_NoSetTransformInParseNpcChunk GAME_GP_DATA = 0;
extern void VU0_loadMicroProgram(const void *packet);
extern u32 FastDecompress(const void *, void *);
extern object_464648_t *CreateMoby(s32 classId, s32 flags);

/* Load the current level header: copy its counters and colours and spawn one object per block. */
GAME_SECTION(ParseNpcChunk) void ParseNpcChunk(void)
{
	levelLoadState_t *state = &Scene;
	sceneHeader_t *header;
	s32 i;

	VU0_loadMicroProgram(D_1170D0);
	FastDecompress(state->compressed_data, state->data);
	header = state->data;
	state->camera_frame = 0;
	state->frame_count = header->frame_count;
	state->moby_count = header->moby_count;
	state->f88 = header->f8;
	state->camera_keys = (u8 *)header + header->camera_offset;
	if (header->f4 != 0) {
		if (header->f6 < 7) {
			header->f4 += 5;
		}
		header->f4++;
		header->f6++;
		state->fCC = header->f4;
		state->fCE = header->f6;
	}
	if (g_NoSetTransformInParseNpcChunk == 0) {
		level_header_colors[0] = header->f10[0];
		level_header_colors[1] = header->f10[1];
		level_header_colors[2] = header->f10[2];
		level_header_colors[3] = header->f10[3];
	} else {
		g_NoSetTransformInParseNpcChunk--;
	}
	for (i = 0; i < Scene.moby_count; i++) {
		sceneMobyBlock_t *block = (sceneMobyBlock_t *)((u8 *)header + ((s32 *)header)[i + 0x14]);
		sceneBlockData_t *sub = &block->moby_data;
		object_464648_t *object;
		if (sub->f18 != 0) {
			*sub->f18 = 0;
		}
		sub->f14 = 0;
		sub->data = (s32)sub + sub->data;
		object = Scene.mobys[i];
		if (object == 0) {
			object = CreateMoby(block->class_id, 0);
			object->f32 = 0x1ff;
			object->mode_bits |= 6;
			object->f64 = 0xff;
			object->f65 = 0xff;
			object->f98 = 0;
			object->fB4 = 0;
			if (g_Hero[0] == 0 || g_Hero[0]->moby == 0) {
				object->color = 0x38383800000000;
			} else {
				object->color = g_Hero[0]->moby->color;
			}
			if (object->moby_class->f6 != 0) {
				object->f66 = 0x18;
			}
			Scene.mobys[i] = object;
		}
		object->fAC = (u8 *)header + block->data_offset;
		object->pvars = sub;
	}
}
