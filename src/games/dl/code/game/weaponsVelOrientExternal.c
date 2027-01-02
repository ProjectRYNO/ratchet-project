// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf9
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/weapons/projectile_path_follow_ground.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "weaponsVector.h"

typedef struct wpnMoby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[0xc0];
	/* 0xe0 */ s128 up_direction;
} wpnMoby_t;

typedef struct wpnPlayer {
	/* 0x00 */ u8 pad0[0x2f8];
	/* 0x2f8 */ s16 f2F8;
	/* 0x2fa */ u8 pad2FA[0x17e6];
	/* 0x1ae0 */ s32 view_mode;
	/* 0x1ae4 */ u8 pad1AE4[0x140c];
	/* 0x2ef0 */ wpnMoby_t *moby;
} wpnPlayer_t;

typedef struct wpnProjectilePathSlot {
	/* 0x00 */ s128 up;
	/* 0x10 */ f32 f10;
	/* 0x14 */ f32 f14;
	/* 0x18 */ f32 f18;
	/* 0x1c */ wpnMoby_t *moby;
} wpnProjectilePathSlot_t;

extern s32 g_gameType;
extern s32 SphericalWorld;
extern s32 SphericalCageMatch;
extern wpnProjectilePathSlot_t WPN_velOrientationCache[];
extern wpnPlayer_t *GB_GetLocalHeroFromSlot(s32);
extern s128 MB_FindGravity(s128, s32);

/* The four lanes with their signs changed. */
static inline s128 neg_all(s128 v)
{
	s128 r;
	VU0_OP("vsub.xyzw %0, vf0, vf0" : "=j"(r));
	VU0_OP("vsub.xyzw %0, %0, %1" : "+j"(r) : "j"(v));
	return r;
}

/* Follows the ground normal under an object and turns a direction along with the change. */
GAME_SECTION(WPN_VelOrientExternal) void WPN_VelOrientExternal(s32 index, s128 *direction, s128 *point, wpnPlayer_t *player)
{
	wpnProjectilePathSlot_t *slot;
	s128 pos, old, q;
	f32 rate;

	if (player == 0) {
		player = GB_GetLocalHeroFromSlot(0);
	}
	if (index < 0 || g_gameType == 1) {
		return;
	}
	if (SphericalWorld == 0) {
		if (SphericalCageMatch == 0 && player->f2F8 == 0) {
			return;
		}
	} else if (player->view_mode > 0) {
		return;
	}
	slot = &WPN_velOrientationCache[index];
	if (point != 0) {
		pos = *point;
	} else {
		if (slot->moby == 0) {
			return;
		}
		pos = slot->moby->position;
	}
	rate = 1.0f;
	if (g_gameType == 0) {
		if (player->f2F8 != 0) {
			if (SphericalCageMatch != 0) {
				rate = slot->f14;
			} else {
				rate = slot->f18;
			}
		} else if (SphericalCageMatch != 0) {
			rate = slot->f14;
		}
		if (SphericalWorld != 0) {
			rate = slot->f10;
		}
	}
	old = slot->up;
	if (g_gameType == 0 && player->f2F8 != 0 && SphericalCageMatch == 0) {
		slot->up = player->moby->up_direction;
	} else {
		slot->up = MB_FindGravity(pos, 1);
	}
	q = vu0_quat_between(old, slot->up, rate);
	*direction = vu0_spin_back(*direction, vu0_scale(q, vu0_root2_x()));
	*direction = vu0_spin(*direction, vu0_scale(neg_all(q), vu0_root2_x()));
}
