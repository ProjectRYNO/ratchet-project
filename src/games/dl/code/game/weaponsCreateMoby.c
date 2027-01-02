// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/menu_preview_setup_moby.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "weaponsVector.h"

typedef struct wpnSequences {
	/* 0x00 */ u8 pad0[0xc];
	/* 0x0c */ u8 count;
} wpnSequences_t;

typedef struct wpnMoby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[4];
	/* 0x24 */ wpnSequences_t *sequences;
	/* 0x28 */ u8 pad28[8];
	/* 0x30 */ u8 alpha;
	/* 0x31 */ u8 mode;
	/* 0x32 */ s16 f32;
	/* 0x34 */ u16 flags;
	/* 0x36 */ u8 pad36[0x3a];
	/* 0x70 */ f32 scale;
	/* 0x74 */ u8 pad74[0x4c];
	/* 0xc0 */ s128 basis[3];
	/* 0xf0 */ s128 rotation;
} wpnMoby_t;

typedef struct wpnMenu {
	/* 0x00 */ u8 pad0[8];
	/* 0x08 */ s16 slot;
	/* 0x0a */ u8 padA[0xae];
	/* 0xb8 */ wpnMoby_t *moby;
} wpnMenu_t;

typedef struct wpnSize {
	/* 0x00 */ f32 scale;
	/* 0x04 */ u8 pad4[0xc];
} wpnSize_t;

extern wpnMenu_t _WPN_umv;
extern wpnSize_t WPN_Profiles_Main[];
extern void FastMulQuats(s128 *, s128 *, s128 *);
extern void PostUpdateMoby(wpnMoby_t *);
extern void MB_snapAnim(wpnMoby_t *, s32, f32);
extern void WPN_SetOClass(wpnMoby_t *, s32);

/* Copies a vector. */
static inline void copy(s128 *dst, s128 src)
{
	*dst = src;
}

/* A vector from its two halves. */
static inline s128 join(s128 xy, s128 zw)
{
	return wordsJoinXyZwOrZero(xy, zw);
}

/* The cross product of two vectors. */
static inline s128 cross(s128 a, s128 b)
{
	vu0_cross_onto(&b, a);
	return b;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static inline s128 unit(s128 v)
{
	vu0_normalize(&v);
	return v;
}

/* Makes the first row of a basis from the other two. */
static inline void set_first(s128 *m)
{
	m[0] = unit(cross(m[2], m[1]));
}

/* Sets up a moby shown in a menu: its class, scale, place and rotation, and the animation it
   plays. A null moby means the menu's first one; returns the moby. */
GAME_SECTION(WPN_CreateMoby) wpnMoby_t *WPN_CreateMoby(s32 class_id, s32 sequence, wpnMoby_t *moby)
{
	s128 none, one, x_axis, y_axis, z_axis;
	s128 lanes, tilt_lanes, clear, spin, tilt;
	s128 a, b, turn;
	s128 *m;
	wpnSize_t *layout;
	f32 vf15;

	if (moby == 0) {
		moby = _WPN_umv.moby;
	}
	m = moby->basis;
	WPN_SetOClass(moby, class_id);
	moby->flags &= ~0x43;
	layout = &WPN_Profiles_Main[_WPN_umv.slot];
	moby->alpha = 0xff;
	moby->f32 = 0x20;
	moby->mode = 1;
	moby->scale *= layout->scale;
	moby->flags |= 0x100;
	moby->position = join(vu0_pair_const_q(0x40a00000, 0x40a00000), vu0_pair_const_q(0x44610000, 0x3f800000));
	moby->rotation = 0;
	none = vu0_pair_const_q(0, 0);
	one = vu0_pair_const_q(0x3f800000, 0);
	x_axis = WORDS_JOIN_XY_ZW(one, none);
	y_axis = WORDS_JOIN_XY_ZW(vu0_pair_const_q(0, 0x3f800000), none);
	z_axis = WORDS_JOIN_XY_ZW(none, one);
	m[0] = z_axis;
	lanes = vu0_c60_apart_in_fp(-1.00356436f, vf15);
	tilt_lanes = vu0_c60_apart_fp(-0.174532920f, vf15);
	clear = vu0_clear();
	spin = vu0_sub_y_w(vu0_axis_xyz(z_axis, lanes), clear, lanes);
	tilt = vu0_axis_xyz(y_axis, tilt_lanes);
	/* Carry the second c60 VF15 result through its final lane operation. */
	VU0_OP("vsuby.w %0, %1, %2y" : "+j"(tilt) : "j"(clear), "j"(tilt_lanes), "f"(vf15));
	copy(&a, tilt);
	copy(&b, spin);
	FastMulQuats(&turn, &a, &b);
	m[1] = vu0_spin_back(x_axis, vu0_scale(turn, vu0_root2_x()));
	m[2] = unit(cross(z_axis, m[1]));
	set_first(moby->basis);
	if (sequence >= 0) {
		MB_snapAnim(moby, sequence, 0.0f);
	} else if (moby->sequences != 0 && moby->sequences->count >= 2) {
		MB_snapAnim(moby, 1, 0.0f);
	}
	if (!(moby->flags & 4)) {
		PostUpdateMoby(moby);
	}
	return moby;
}
