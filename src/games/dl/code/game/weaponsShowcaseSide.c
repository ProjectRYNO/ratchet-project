// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/menu_preview_place_item.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "weaponsVector.h"

typedef struct wpnMoby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 state;
	/* 0x21 */ u8 pad21[2];
	/* 0x23 */ u8 alpha;
	/* 0x24 */ u8 pad24[0x4c];
	/* 0x70 */ f32 scale;
	/* 0x74 */ u8 pad74[0x4c];
	/* 0xc0 */ s128 basis[3];
} wpnMoby_t;

typedef struct wpnMenuItemPlacement {
	/* 0x00 */ f32 size;
	/* 0x04 */ f32 side_offset;
	/* 0x08 */ f32 up_offset;
} wpnMenuItemPlacement_t;

extern s128 D_229BE0[3];
typedef struct wpnDisplay {
	/* 0x00 */ s16 state;
	/* 0x02 */ s16 transTimer;
	/* 0x04 */ f32 transTimerInv;
	/* 0x08 */ s16 weaponId;
} wpnDisplay_t;
extern wpnDisplay_t _WPN_umv;
extern wpnMenuItemPlacement_t WPN_Profiles_Side[];
extern void PostUpdateMoby(wpnMoby_t *);

/* Puts an object in front of the camera, facing it, with the size and the offset of the chosen entry. */
GAME_SECTION(WPN_Showcase_Side) void WPN_Showcase_Side(wpnMoby_t *moby)
{
	if (moby != NULL && moby->state != 0xfe && moby->state != 0xfd) {
		s32 index = _WPN_umv.weaponId;
		s128 *axes = D_229BE0;
		s128 *matrix = moby->basis;
		f32 across;
		f32 up;
		s128 place;

		moby->scale = WPN_Profiles_Side[index].size * 0.07f;
		across = WPN_Profiles_Side[index].side_offset + -1.1f;
		up = WPN_Profiles_Side[index].up_offset + 0.4f;
		place = vu0_add_xyz(axes[-2], vu0_scale_xyz(axes[0], WORDS_CONST_X(0x40400000)));
		place = vu0_sub_xyz(place, vu0_scale_xyz(axes[0], WORDS_CONST_X(0x3f333333)));
		place = vu0_sub_xyz(place, vu0_scale_xyz(axes[1], wordsFromFloat(across)));
		place = vu0_add_xyz(place, vu0_scale_xyz(axes[2], wordsFromFloat(up)));
		moby->position = place;
		matrix[0] = axes[2];
		matrix[1] = axes[1];
		matrix[2] = vu0_scale_xyz(axes[0], WORDS_CONST_X(0xbf800000));
		moby->alpha = 0x80;
		PostUpdateMoby(moby);
	}
}
