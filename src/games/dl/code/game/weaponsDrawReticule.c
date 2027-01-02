// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf10
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/weapons/weapon_landing_marker_draw.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "weaponsVector.h"

typedef struct wpnPlayer {
	/* 0x00 */ u8 pad0[0x25cc];
	/* 0x25cc */ s32 state;
	/* 0x25d0 */ u8 pad25D0[0x2e20 - 0x25d0];
	/* 0x2e20 */ f32 health;
	/* 0x2e24 */ u8 pad2E24[0x2fea - 0x2e24];
	/* 0x2fea */ u8 net_slot;
} wpnPlayer_t;

typedef struct wpnQuad {
	/* 0x00 */ s128 v[4];
	/* 0x40 */ s32 color[4];
	/* 0x50 */ f32 uv[4][2];
	/* 0x70 */ u64 zero;
	/* 0x78 */ u64 texture;
	/* 0x80 */ u64 clamp;
	/* 0x88 */ u64 alpha;
} wpnQuad_t;

extern s32 gameMode;
extern s32 worldUpdateTime;
extern s32 g_gameType;
extern s32 FXReg;

/* The two colours of a mark without a table of its own. */
s32 D_220858[2] GAME_GP_DATA = {0x70f0f0b0, 0x50f0f0b0};

extern void DrawQuad___dupe4(void *, wpnQuad_t *, s128 *, s32);
extern u64 GetEffectTex(s32, s32);
extern f32 FastArcTan(f32, f32);
extern f32 FastAddRots(f32, f32);
extern f32 FastWrapRot(f32);
extern s32 GUI_IsRadarSelectActive(s32);
extern wpnPlayer_t *GB_GetLocalHeroFromSlot(s32);
extern s32 WalkToPosStatus(wpnPlayer_t *);

/* A row of a matrix from its three numbers. */
static inline s128 row_of(f32 x, f32 y, f32 z)
{
	s128 xy = floatsJoinXy(x, y);

	return WORDS_JOIN_XY_ZW(xy, floatsJoinZ0(z));
}

/* The four rows of a turn by three angles. A macro, because the calls of two turns share vf15. */
#define SET_TURN(m, angle, vf15) \
	{ \
		f32 sc[2]; \
		f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy; \
		s128 x, y, z, lanes; \
 \
		vu0_store_unit(&m[3]); \
		lanes = vu0_call_c60_vf(angle[0], vf15); \
		sc[0] = sx = vec_x(lanes); \
		sc[1] = cx = vec_x(__builtin_prot3w(lanes)); \
		lanes = vu0_call_c60_vf(angle[1], vf15); \
		sc[0] = sy = vec_x(lanes); \
		sc[1] = cy = vec_x(__builtin_prot3w(lanes)); \
		lanes = vu0_call_c60_vf(angle[2], vf15); \
		sc[0] = sz = vec_x(lanes); \
		sc[1] = cz = vec_x(__builtin_prot3w(lanes)); \
		sxsy = sx * sy; \
		cxsy = cx * sy; \
		x = row_of(cy * cz, cy * sz, -sy); \
		y = row_of(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx); \
		z = row_of(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy); \
		m[0] = x; \
		m[1] = y; \
		m[2] = z; \
	}

/* A vector with its x and y squared. */
static inline s128 square_xy(s128 v)
{
	s128 r = v;

	VU0_OP("vmul.xy %0, %1, %1" : "=j"(r) : "j"(v), "0"(r));
	return r;
}

/* Draws the two spinning landing marks at a point: squares that face a direction, turned in opposite senses, in the colours of a
 * table. Nothing is drawn for a player in one of the listed states. The empty loop is the constructor of the square's corners. */
GAME_SECTION(WPN_DrawReticule) void WPN_DrawReticule(const s128 *position, const s128 *direction, f32 scale, const s32 *colors, s32 unused, wpnPlayer_t *player)
{
	wpnQuad_t quad;
	s128 m[4];
	s128 spin[4];
	f32 angles[4];
	f32 turn[4];
	s32 i, n;

	if (player == 0)
		player = GB_GetLocalHeroFromSlot(0);
	{
		s32 left;

		for (left = 3; left != -1; left--)
			;
	}
	if (g_gameType == 0) {
		s32 state = player->state;

		if ((u32)(state - 0x17) < 2 || state == 0x1b || state == 0x19 || state == 0x1a || state == 0x71)
			return;
		if (WalkToPosStatus(player))
			return;
	}
	if (g_gameType == 1) {
		s32 state;

		if (player->health <= 0.0f)
			return;
		state = player->state;
		if (state == 0x17)
			return;
		if (state == 0x18)
			return;
		if (state == 0x19)
			return;
		if (state == 0x1a)
			return;
		if (GUI_IsRadarSelectActive(player->net_slot))
			return;
	}
	if (gameMode == 2)
		return;
	i = 0;
	do {
		f32 angle;
		s32 odd, texture;
		s128 rx, ry, rz, rw;
		s128 vf15;
		s32 acc;
		s128 minus, plus, one, other;
		s128 squares = square_xy(*direction);
		f32 y = vec_y(*direction);

		angles[0] = FastAddRots(-FastArcTan(fastSqrt(vec_x(squares) + vec_z(squares)), y), 1.5707964f);
		angles[1] = FastArcTan(vec_z(*direction), vec_x(*direction));
		angles[2] = 0.0f;
		angles[3] = 0.0f;
		turn[0] = 0.0f;
		angle = FastWrapRot((f32)(worldUpdateTime % 180) * 6.2831855f / 180.0f);
		odd = i & 1;
		if ((u8)odd)
			angle = -angle;
		turn[1] = angle;
		turn[2] = 0.0f;
		turn[3] = 0.0f;
		SET_TURN(spin, turn, vf15);
		SET_TURN(m, angles, vf15);
		rx = m[0];
		ry = m[1];
		rz = m[2];
		rw = m[3];
		m[0] = vu0_turn4_row(spin[0], rx, ry, rz, rw, acc);
		m[1] = vu0_turn4_row(spin[1], rx, ry, rz, rw, acc);
		m[2] = vu0_turn4_row(spin[2], rx, ry, rz, rw, acc);
		m[3] = vu0_turn4_row(spin[3], rx, ry, rz, rw, acc);
		m[3] = *position;
		if (colors == 0) {
			for (n = 3; n >= 0; n--)
				quad.color[n] = D_220858[i];
		} else {
			s32 *p = quad.color;

			for (n = 3; n >= 0; n--)
				*p++ = colors[i];
		}
		texture = !(i & 1) ? 1 : 2;
		__asm__("" : : "l"(acc)); /* no instruction; the disc keeps the three ACC steps of the fourth row though its store is dead, so ACC was live behind the row; without a reader flow deletes them. */
		quad.texture = GetEffectTex(texture, 1);
		minus = vu0_pair_const_q(0xbf800000, 0);
		one = vu0_pair_const_q(0x3f800000, 0x3f800000);
		plus = vu0_pair_const_q(0x3f800000, 0);
		other = vu0_pair_const_q(0xbf800000, 0x3f800000);
		quad.clamp = 0xff9000000260;
		quad.alpha = 0x8000000044;
		quad.zero = 0;
		quad.v[0] = WORDS_JOIN_XY_ZW(minus, one);
		quad.v[1] = WORDS_JOIN_XY_ZW(plus, one);
		quad.v[2] = WORDS_JOIN_XY_ZW(minus, other);
		quad.v[3] = WORDS_JOIN_XY_ZW(plus, other);
		quad.v[0] = vu0_scale_xyz(quad.v[0], wordsFromFloat(scale));
		quad.v[1] = vu0_scale_xyz(quad.v[1], wordsFromFloat(scale));
		quad.v[2] = vu0_scale_xyz(quad.v[2], wordsFromFloat(scale));
		quad.v[3] = vu0_scale_xyz(quad.v[3], wordsFromFloat(scale));
		quad.uv[0][0] = 0.0f;
		quad.uv[0][1] = 1.0f;
		quad.uv[1][0] = 1.0f;
		quad.uv[1][1] = 1.0f;
		quad.uv[2][0] = 0.0f;
		quad.uv[2][1] = 0.0f;
		quad.uv[3][0] = 1.0f;
		quad.uv[3][1] = 0.0f;
		DrawQuad___dupe4(&FXReg, &quad, m, 1);
	} while (++i < 2);
}
