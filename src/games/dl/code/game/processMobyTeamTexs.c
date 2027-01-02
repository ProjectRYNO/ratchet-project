// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/moby_upload_palettes.c.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

typedef struct data {
	/* 0x00 */ u8 pad[0xb];
	/* 0x0b */ u8 dimensions;
	/* 0x0c */ u8 padC[0x14];
	/* 0x20 */ u8 *data;
} data_t;

typedef struct object {
	/* 0x00 */ u8 pad[0x24];
	/* 0x24 */ data_t *data;
} object_t;

typedef struct entry {
	/* 0x00 */ u32 *packet;
	/* 0x04 */ u32 taggedObject;
} entry_t;
extern entry_t *MobyTeamTexPtr;
extern entry_t MobyTeamTexList[];
extern u8 *vu1_bufPtr;
extern u8 D_3D82F0[], Gif_Tex_Flush[];
extern void FastMemCopy16(void *, const void *, s32);

GAME_SECTION(ProcessMobyTeamTexs) void ProcessMobyTeamTexs(void)
{
	u32 *header;
	entry_t *entry;
	if (MobyTeamTexPtr == MobyTeamTexList)
		return;
	header = (u32 *)vu1_bufPtr;
	vu1_bufPtr = (u8 *)(header + 4);
	for (entry = MobyTeamTexList; entry < MobyTeamTexPtr; entry++) {
		u32 *packet = entry->packet;
		u32 value = entry->taggedObject;
		object_t *object;
		data_t *data;
		s32 width, height, index;
		u8 *base;
		s32 i;
		packet[0] = 0x20000000;
		index = value & 15;
		object = (object_t *)(value & ~15);
		packet[1] = (u32)vu1_bufPtr;
		packet[3] = 0x11000000;
		data = object->data;
		height = data->dimensions >> 4;
		width = data->dimensions & 15;
		base = data->data - ((width * height) << 10) - 16;
		for (i = 0; i < height; i++) {
			s16 value = ((s16 *)base)[i];
			FastMemCopy16(vu1_bufPtr, D_3D82F0, 0x70);
			*(s16 *)(vu1_bufPtr + 0x24) = value;
			*(u8 **)(vu1_bufPtr + 0x64) = base + (index << 10) + 16 + ((i * width) << 10);
			vu1_bufPtr = vu1_bufPtr + 0x70;
		}
		((u32 *)vu1_bufPtr)[0] = 0x30000003;
		((u32 *)vu1_bufPtr)[1] = (u32)Gif_Tex_Flush;
		((u32 *)vu1_bufPtr)[2] = 0;
		((u32 *)vu1_bufPtr)[3] = 0x50000003;
		vu1_bufPtr += 0x10;
		((u32 *)vu1_bufPtr)[0] = 0x20000000;
		((u32 *)vu1_bufPtr)[1] = (u32)(packet + 4);
		((u32 *)vu1_bufPtr)[2] = 0;
		((u32 *)vu1_bufPtr)[3] = 0;
		vu1_bufPtr = vu1_bufPtr + 0x10;
	}
	header[0] = 0x20000000;
	header[1] = (u32)vu1_bufPtr;
	header[2] = 0;
	header[3] = 0;
}
