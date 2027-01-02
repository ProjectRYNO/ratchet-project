// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/hud_bank_upload_images.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "effectVu.h"

typedef struct hudBankHudCounts {
	/* 0x00 */ u8 pad0[0x34];
	/* 0x34 */ s32 ends[16];
	/* 0x74 */ s32 loaded[16];
} hudBankHudCounts_t;
typedef struct hudBankHudImage {
	/* 0x00 */ u32 address;
	/* 0x04 */ u16 page;
	/* 0x06 */ u8 width;
	/* 0x07 */ u8 height;
} hudBankHudImage_t;
typedef struct hudBankHudState {
	/* 0x00 */ u8 pad0[0xc];
	/* 0x0c */ hudBankHudCounts_t *counts;
	/* 0x10 */ void *f10;
	/* 0x14 */ void *f14;
	/* 0x18 */ hudBankHudImage_t *images;
} hudBankHudState_t;

extern hudBankHudState_t Hud;
extern s32 GSmem[];
extern s32 D_21EEF0;
extern void LinkHudBank(s32, s32);
extern void Hud_sendTexture(u32, s32, s32, s32, s32, s32);

/* Sends the images of one HUD bank to video memory one after the other, loading the resident bank first when this one is not in. */
GAME_SECTION(Hud_SendResidentBank) void Hud_SendResidentBank(s32 bank, s32 base, s32 immediate)
{
	hudBankHudCounts_t *counts;
	s32 address;
	s32 first;
	s32 offset;
	s32 i;
	s32 end;

	if (Hud.counts->loaded[bank] == 0) {
		LinkHudBank(0, base);
		address = GSmem[18];
	} else {
		address = GSmem[18];
	}
	counts = Hud.counts;
	offset = bank << 2;
	first = bank == 0 ? 0 : counts->ends[bank - 1];
	i = first;
	end = *(s32 *)((u8 *)Hud.counts + offset + 0x34);
	for (; i < end; i++) {
		s32 page = address >> 8;
		s32 width = Hud.images[i].width;
		s32 height = Hud.images[i].height;
		s32 size = 1 << (width + height);

		Hud_sendTexture(Hud.images[i].address, page, 0x1b, width, height, immediate);
		address += size * 4;
		Hud.images[i].page = page;
		D_21EEF0 = address;
	}
}
