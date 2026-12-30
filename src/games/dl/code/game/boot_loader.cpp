#include "types.h"
#include "common.h"
#include "game_section.h"
#include "boot.h"

extern "C" {
extern int Level;
extern u8 *LevelLoad;
extern u8 ezNetCnfInit[];
extern u8 D_1F38000[];

// Blocks sharing an entry point form one image. Levels 1 through 39 must
// leave the restricted region intact, including blocks ending at its start.
GAME_SECTION(unpackbuff) BootEntry unpackbuff(u8 *src, u8 *limit)
{
	BootEntry entry = 0;
	for (;;) {
		blockhdr *hdr = (blockhdr *)src;
		src += sizeof(*hdr);
		u32 *dst = (u32 *)hdr->address;
		u32 *input = (u32 *)src;
		if (!entry)
			entry = (BootEntry)hdr->entry;
		else if (entry != (BootEntry)hdr->entry)
			break;

		int size = hdr->size;
		if (((u32)Level - 1 >= 39 || ((u8 *)dst < limit && (u8 *)dst + size < limit)) && size) {
			if (!(size & 7) && !((u32)input & 7) && !((u32)dst & 7)) {
				u64 *s = (u64 *)input;
				u64 *d = (u64 *)dst;
				u64 *stop = (u64 *)((u8 *)dst + size);
				while (d != stop)
					*d++ = *s++;
			} else if (!(size & 3) && !((u32)input & 3) && !((u32)dst & 3)) {
				u32 *stop = (u32 *)((u8 *)dst + size);
				while (dst != stop)
					*dst++ = *input++;
			} else {
				u8 *s = (u8 *)input;
				u8 *d = (u8 *)dst;
				u8 *stop = (u8 *)dst + size;
				while (d != stop)
					*d++ = *s++;
			}
		}
		src += (hdr->size + 3) & ~3;
	}
	return entry;
}

typedef struct patchRecord {
	/* 0x00 */ u32 levels[3];
	/* 0x0c */ u32 offset;
} patchRecord_t;

typedef struct patchTable {
	/* 0x00 */ u32 header[2];
	/* 0x08 */ int active;
	/* 0x0c */ u32 unknown;
	/* 0x10 */ patchRecord_t records[100];
} patchTable_t;

extern patchTable_t *g_PatchData;

// The first mask bit covers the fallback level. A zero offset ends the table.
GAME_SECTION(ParsePatch) int ParsePatch(int level)
{
	int count = 0;
	patchTable_t *base = g_PatchData;
	if (base && base->active) {
		if ((u32)++level >= 82)
			level = 0;
		int index = level / 32;
		u32 mask = (u32)1 << (level & 31);
		for (int i = 0; i < 100 && base->records[i].offset; ++i) {
			if (base->records[i].levels[index] & mask) {
				unpackbuff((u8 *)(base->records[i].offset + (u32)g_PatchData), D_1F38000);
				++count;
			}
		}
	}
	return count;
}

// The third word of the level header points to the first packed block.
// Preserve the entry point while applying patches for the current level.
GAME_SECTION(ParseBin) BootEntry ParseBin(void)
{
	BootEntry entry = unpackbuff((u8 *)(((u32 *)LevelLoad)[2] + (u32)LevelLoad), ezNetCnfInit);
	ParsePatch(Level);
	return entry;
}
}
