// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf0
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/staging_buffer_add_block.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

extern s32 Stash[];

typedef struct bootStagingBlock {
	/* 0x00 */ s32 address;
	/* 0x04 */ s32 size_qwords;
	/* 0x08 */ s32 tag;
	/* 0x0c */ s32 unkC;
} bootStagingBlock_t;

extern bootStagingBlock_t Blocks[];
extern void FastMemCopy(void *, const void *, u32);

/* Appends data to a staging buffer and records an entry with its address, size and tag. Copies
   count qwords but reserves size qwords; returns the entry index, -1 when the buffer lacks room
   or -2 when 64 entries are used. */
GAME_SECTION(Stash_SendData) s32 Stash_SendData(s32 source, s32 copy_qwords, s32 size_qwords, s32 tag)
{
	s32 next_count;
	s32 index;
	s32 size_bytes;

	size_bytes = size_qwords << 4;
	if (Stash[1] - (Stash[12] - Stash[0]) < size_bytes) {
		return -1;
	}
	if (Stash[13] == 0x40) {
		return -2;
	}
	FastMemCopy((void *)Stash[12], (const void *)source, (u32)(copy_qwords << 4));
	next_count = Stash[13];
	index = next_count;
	next_count++;
	Blocks[index].address = Stash[12];
	Blocks[index].size_qwords = size_qwords;
	Blocks[index].tag = tag;
	Stash[13] = next_count;
	Stash[12] += size_bytes;
	return index;
}
