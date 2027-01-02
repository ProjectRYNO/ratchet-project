// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/shadow_blob_add.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct mobyRegisterLameShadowShadow {
	/* 0x00 */ s128 pos;
	/* 0x10 */ s128 normal;
} mobyRegisterLameShadowShadow_t;

extern s32 LameShadowCnt;
extern mobyRegisterLameShadowShadow_t LameShadows[];
extern s128 CollOutputNormal[];
extern f32 GetGroundZ(s128, s32, f32, f32, s32);
extern s32 CollHotspot(void);

static inline f32 shade(f32 gap)
{
	return fastMax((8.0f - fastAbs(gap)) * 0.125f, 0.25f);
}


/* Adds a shadow blob under a moby, at most 32 a frame, smaller the higher the moby is off the ground. */
GAME_SECTION(MB_RegisterLameShadow) void MB_RegisterLameShadow(u8 *moby, f32 size, f32 ground_z)
{
	f32 height_factor;
	mobyRegisterLameShadowShadow_t *shadow;
	s32 count;
	f32 height;

	if (moby[0x31] != 0 && LameShadowCnt < 32) {
		LameShadows[LameShadowCnt].pos = *(s128 *)(moby + 0x10);
		height = ground_z;
		if (height <= 0.0f) {
			height = GetGroundZ(*(s128 *)(moby + 0x10), 0, 0.5f, 32.0f, 0);
		}
		if (CollHotspot() != 0) {
			count = LameShadowCnt;
			shadow = &LameShadows[count];
			shadow->pos = vu0_set_z(shadow->pos, vu0_float_x(height + 0.025f));
			LameShadows[count].normal = CollOutputNormal[0];
			height_factor = shade(vu0_lane_z(*(s128 *)(moby + 0x10)) - height);
			LameShadowCnt = count + 1;
			shadow->pos = vu0_set_w(shadow->pos, vu0_w_float(size * height_factor));
		}
	}
}
