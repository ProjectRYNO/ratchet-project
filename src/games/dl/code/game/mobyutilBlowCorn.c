// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/moby_break_into_pieces.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

GAME_SAVE_GPR128_PRIMER(mobyutilMB_BlowCornPrimer);

typedef void (*Fn)(s32, s32 *, s32, s32, s32, f32, f32);

extern s32 SphericalWorld;
extern void GetMobyBangleStats(u8 *, s32 *, s32 *);
extern f32 MB_randRot(void);
extern f32 MB_randRange(f32, f32);
extern s32 MB_randRangeInt(s32, s32);
extern s32 CS_SpawnChunk(void *, s32, s32, s32, s128, void *, s128, s32, f32, f32, s32, s32, s32, s32);
extern Fn *MobyGetInterface(s32, s32);

/* The sum of two velocities. */
static inline s128 add_velocity(s128 velocity, const s128 *base)
{
	return vu0_add_xyz(velocity, *base);
}

/* A life of more than 180 frames is cut to a random one that is not shorter than that. */
static inline s32 limit_life(s32 life)
{
	return life > 180 ? MB_randRangeInt(180, life) : life;
}

void MB_BlowCorn(u8 *moby, s32 mask, s128 base, f32 speed_min, f32 speed_max, f32 rise_min, f32 rise_max, u8 type, f32 spin, f32 size, s32 life, s32 color, s32 is_reported, s32 reason, f32 strength, f32 unused_scale, s32 unused_h, s32 unused_h2, u8 *parent, s32 flags) GAME_SAVE_GPR128;

/* Throws up to 15 pieces off a broken moby, one for each set bit of the mask, then hands them to a class callback.
 * velocity is read before it is set, as on the disc: only its w is left. */
GAME_SECTION(MB_BlowCorn) void MB_BlowCorn(u8 *moby, s32 mask, s128 base, f32 speed_min, f32 speed_max, f32 rise_min, f32 rise_max, u8 type, f32 spin, f32 size, s32 life, s32 color, s32 is_reported, s32 reason, f32 strength, f32 unused_scale, s32 unused_h, s32 unused_h2, u8 *parent, s32 flags)
{
	s32 pieces[15];
	union { s128 q; f32 f[4]; } spot;
	s32 first_bangle, last_bangle;
	s32 piece, vf15;
	s128 velocity;
	s32 count = 0;
	s32 i = 0;
	f32 heading, scale, piece_size, piece_spin;
	Fn *callback;

	if (!parent) {
		parent = moby;
	}
	for (i = 0; i < 15; i++) {
		if (((mask >> i) ^ 1) & 1) {
			continue;
		}
		GetMobyBangleStats(moby, &first_bangle, &last_bangle);
		heading = MB_randRot();
		scale = MB_randRange(speed_min, speed_max) * 0.016666668f;
		vu0_sin_cos(heading, spot.f, vf15);
		velocity = vu0_set_xyz(velocity, vu0_join(vu0_quad_floats(spot.f[1] * scale, spot.f[0] * scale), vu0_pair_const(0, 0)));
		velocity = vu0_set_z(velocity, vu0_float_x(MB_randRange(rise_min, rise_max) * 0.016666668f));
		if (SphericalWorld) {
			velocity = vu0_turn_self(velocity, (s128 *)(moby + 0xc0));
		}
		velocity = add_velocity(velocity, &base);
		if (size == -1.0f) {
			piece_size = MB_randRange(200.0f, 350.0f);
		} else {
			piece_size = MB_randRange(size * 0.75f, size * 1.25f);
		}
		if (spin == -1.0f) {
			piece_spin = MB_randRange(10.0f, 20.0f);
		} else {
			piece_spin = MB_randRange(spin * 0.75f, spin * 1.25f);
		}
		life = limit_life(life);
		piece = CS_SpawnChunk(parent, 2, *(s16 *)(moby + 0xbc), i, *(s128 *)(moby + 0x10), (spot.q = *(s128 *)(moby + 0xf0), &spot), velocity, type, piece_size, piece_spin, life, color, 0x80, flags);
		pieces[count] = piece;
		if (piece) {
			count++;
		}
	}
	if (is_reported) {
		callback = MobyGetInterface(0x1cd7, 4);
		if (callback) {
			(*callback)(count, pieces, reason, 7, 5, strength, -100000.0f);
		}
	}
}
