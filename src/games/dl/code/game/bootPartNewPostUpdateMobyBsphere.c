// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/moby/moby_update_bounding_center.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootPull {
	/* 0x00 */ s128 *point;
	/* 0x04 */ u8 pad4[0xc];
	/* 0x10 */ struct bootPull *next;
	/* 0x14 */ s32 f14;
	/* 0x18 */ f32 weight;
} bootPull_t;

typedef struct bootMoby {
	/* 0x00 */ s128 bounding_sphere;
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 state;
	/* 0x21 */ u8 pad21[0x1f];
	/* 0x40 */ s128 *anim_sequence;
	/* 0x44 */ u8 pad44[0xc];
	/* 0x50 */ bootPull_t *anim_layers;
	/* 0x54 */ u8 anim_id;
	/* 0x55 */ u8 pad55;
	/* 0x56 */ u8 bounds_anim_id;
	/* 0x57 */ u8 pad57[0x19];
	/* 0x70 */ f32 scale;
	/* 0x74 */ u8 pad74[0xc];
	/* 0x80 */ s128 local_center;
	/* 0x90 */ u8 pad90[4];
	/* 0x94 */ u16 f94;
	/* 0x96 */ u8 pad96[2];
	/* 0x98 */ s32 collision;
	/* 0x9c */ u8 pad9C[8];
	/* 0xa4 */ u8 grid_cells;
	/* 0xa5 */ u8 padA5[0x1b];
	/* 0xc0 */ s128 basis[3];
} bootMoby_t;

extern void UpdateMobyGrids(bootMoby_t *, s32);

/* Works out where the middle of an object's bounds is: the centre, pulled towards the points in its list, scaled and
 * turned, plus 1024 times its place. When that takes it to another cell of the grid, it is filed there. */
GAME_SECTION(NewPostUpdateMobyBsphere) void NewPostUpdateMobyBsphere(bootMoby_t *moby)
{
	s128 m[4];
	s128 centre;
	s128 middle;
	bootPull_t *pull;
	s128 *axes;

	if (moby->state & 0x80) {
		return;
	}
	if (moby->anim_id == moby->bounds_anim_id) {
		centre = moby->local_center;
	} else {
		centre = *moby->anim_sequence;
		moby->bounds_anim_id = moby->anim_id;
		moby->local_center = centre;
	}
	for (pull = moby->anim_layers; pull != NULL; pull = pull->next) {
		centre = vu0_add(centre, vu0_scale(vu0_sub(*pull->point, centre), vu0_load_x(pull->weight)));
	}
	axes = moby->basis;
	m[0] = axes[0];
	m[1] = axes[1];
	m[2] = axes[2];
	vu0_store_unit(&m[3]);
	middle = vu0_turn_self_xyz(vu0_scale(centre, vu0_load_x(moby->scale)), m);
	middle = vu0_add_xyz(middle, vu0_scale_xyz(moby->position, vu0_const_x(0x44800000)));
	moby->f94++;
	moby->bounding_sphere = middle;
	if (moby->collision != 0) {
		s32 r = vec_w(middle);
		s32 x = vec_x(middle);
		s32 y = vec_y(middle);
		s32 cell = ((y + r) >> 14 << 24) | (((x + r) >> 14 & 0xff) << 16) | ((y - r) >> 6 & 0xff00) | ((x - r) >> 14 & 0xff);

		if (cell != moby->grid_cells && !(cell & 0xc0c0)) {
			UpdateMobyGrids(moby, cell);
		}
	}
}
