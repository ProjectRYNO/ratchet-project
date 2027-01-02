// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf8
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/menu_preview_spin_moby.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "weaponsVector.h"

typedef struct wpnMoby {
	/* 0x00 */ s128 bounding_sphere;
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 state;
	/* 0x21 */ u8 pad21[0x9b];
	/* 0xbc */ s16 class_id;
	/* 0xbe */ u8 padBE[2];
	/* 0xc0 */ s128 basis[3];
} wpnMoby_t;

typedef struct wpnEntry {
	/* 0x00 */ s32 f0;
	/* 0x04 */ f32 f4;
	/* 0x08 */ u8 pad8[8];
} wpnEntry_t;

typedef struct wpnMenuPreview {
	/* 0x00 */ u8 pad0[8];
	/* 0x08 */ s16 previewed_item;
	/* 0x0a */ u8 padA[0xae];
	/* 0xb8 */ s32 fB8[4];
} wpnMenuPreview_t;

extern s128 Camera;
extern s128 D_229BE0;
extern wpnMenuPreview_t _WPN_umv;
extern wpnEntry_t WPN_Profiles_Main[];

extern void PostUpdateMoby(wpnMoby_t *);

/* A vector scaled to length 1; a zero vector stays zero. */
static inline s128 unit_of(s128 v)
{
	s128 r, *p = &r;

	r = v;
	vu0_normalize(p);
	return r;
}

/* A vector turned around an axis. */
static inline s128 turned(s128 in, s128 axis, f32 angle)
{
	s128 clear, lanes, quat;
	s32 acc;
	f32 vf15;

	lanes = vu0_c60_fp_acc(angle * 0.5f, vf15, acc);
	clear = vu0_clear();
	quat = vu0_sub_y_w(vu0_axis_xyz(axis, lanes), clear, lanes);
	return vu0_spin_back_on_acc(in, vu0_scale(quat, vu0_root2_x()), acc);
}

/* Turns the second row of a basis around the first and makes the third fit. */
static inline void turn_rows(s128 *basis, s128 axis, f32 angle)
{
	basis[1] = turned(basis[1], axis, angle);
	basis[2] = unit_of(vu0_cross_xyz(basis[1], axis, basis[1]));
}

/* The cross product of side and up. */
static inline s128 side_of(s128 up, s128 side)
{
	return vu0_cross_xyz(side, up, side);
}

/* Makes the first row of a basis from the other two. */
static inline void set_first(s128 *basis)
{
	basis[0] = unit_of(side_of(basis[1], basis[2]));
}

/*
 * The first entry of a table, if there is one.
 * the table is never 0, so the test leaves no code. Its label ends the block in which cse knows that the pointer is a constant; without
 * it cse makes the pointer the second operand of the addu that steps it, and the disc has it first.
 */
static inline wpnEntry_t *first_of(wpnEntry_t *table)
{
	if (table == 0) {
		return 0;
	}
	return table;
}

static inline s32 is_large(wpnMoby_t *moby)
{
	return moby->class_id == 0x24f2;
}

/* Turns an object a little around the vertical and moves it with an offset. */
GAME_SECTION(WPN_ShowcaseGadget) void WPN_ShowcaseGadget(wpnMoby_t *moby, s128 offset)
{
	s128 up, move, axis;
	wpnEntry_t *entry;
	u64 none;

	if (moby == 0 || moby->state == 0xfe || moby->state == 0xfd) {
		return;
	}
	if (is_large(moby)) {
		up = vu0_scale_xyz(D_229BE0, WORDS_CONST_X(0x40200000));
	} else {
		up = vu0_scale_xyz(D_229BE0, WORDS_CONST_X(0x40400000));
	}
	none = vu0_pair_const(0, 0);
	move = vu0_pack(none, none);
	move = vu0_add_xyz(move, vu0_add_xyz(Camera, up));
	move = vu0_add_xyz(move, offset);
	entry = first_of(WPN_Profiles_Main);
	entry += _WPN_umv.previewed_item;
	move = vu0_add_xyz(move, vu0_scale_xyz(moby->basis[0], vu0_load_x(entry->f4)));
	axis = vu0_pack(none, vu0_pair_const(0x3f800000, 0));
	turn_rows(moby->basis, axis, 0.027925268f);
	set_first(moby->basis);
	move = vu0_sub_xyz(move, vu0_scale_xyz(vu0_scale_xyz(moby->bounding_sphere, WORDS_CONST_X(0x3f800000)), WORDS_CONST_X(0x3a800000)));
	moby->position = vu0_add_xyz(moby->position, move);
	PostUpdateMoby(moby);
}
