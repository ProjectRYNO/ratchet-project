// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/moby_pulse_color.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "effectsCommonVector.h"

GAME_SAVE_GPR128_PRIMER(effectsTransition_MovieRobotEyeGlowPrimer);

extern s32 worldUpdateTime;
extern f32 FastSin(f32);
extern s32 FastTweenColor(s32, s32, f32);

void Transition_MovieRobotEyeGlow(u8 *object, s32 red_base, s32 green_base, s32 blue_base, s32 alpha, s32 red_swing, s32 green_swing, s32 blue_swing, s32 period) GAME_SAVE_GPR128;

/* Pulses the colour of an object: a sine of the given period moves each channel around its base value plus half its
 * swing, and the object's colour goes 5% of the way there. */
GAME_SECTION(Transition_MovieRobotEyeGlow) void Transition_MovieRobotEyeGlow(u8 *object, s32 red_base, s32 green_base, s32 blue_base, s32 alpha, s32 red_swing, s32 green_swing, s32 blue_swing, s32 period)
{
	f32 phase = (f32)(worldUpdateTime % period) / (f32)period;
	f32 wave = FastSin((phase + phase) * 3.1415927f + -3.1415927f);

	blue_base += (s32)(wave * (f32)blue_swing) + blue_swing / 2;
	green_base += (s32)(wave * (f32)green_swing) + green_swing / 2;
	red_base += (s32)(wave * (f32)red_swing) + red_swing / 2;
	*(s32 *)(object + 0x60) = FastTweenColor(*(s32 *)(object + 0x60), (alpha << 24) | (blue_base << 16) | (green_base << 8) | red_base, 0.05f);
}
