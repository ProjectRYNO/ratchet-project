// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/hero/moby_anim_passed_frame.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

extern f32 MobyMayaFrame(u8 *);

/* Quantize the position and the endpoints. The interpolated endpoint is inclusive. */
GAME_SECTION(MB_MayaFrameTrigger) s32 MB_MayaFrameTrigger(u8 *moby, f32 value)
{
	f32 cur = MobyMayaFrame(moby);
	f32 len = *(f32 *)(moby + 0x48);
	s32 v = (s32)(value * 4096.0f + 0.5f);
	s32 lo = (s32)(cur * 4096.0f + 0.5f);
	s32 hi = (s32)((cur - len * 0.5f) * 4096.0f + 0.5f);

	if (len < 0.0f) {
		if (v >= lo && v < hi) {
			return 1;
		}
		return 0;
	}
	if (v <= lo && v > hi) {
		return 1;
	}
	return 0;
}
