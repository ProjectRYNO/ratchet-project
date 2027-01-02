// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf9
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/weapons/throw_solve_velocity.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "weaponsVector.h"

typedef struct wpnHero wpnHero_t;

typedef struct wpnMat3 {
	/* 0x00 */ s128 r[3];
} wpnMat3_t;

typedef struct wpnHeroOps {
	/* 0x00 */ u8 pad0[0x3c];
	/* 0x3c */ s32 (*setState)(wpnHero_t *, s32, s32, s32, s32);
} wpnHeroOps_t;

typedef struct wpnMoby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 pos;
	/* 0x20 */ u8 pad20[0xc0 - 0x20];
	/* 0xc0 */ wpnMat3_t basis;
} wpnMoby_t;

typedef struct wpnCamera {
	/* 0x00 */ u8 pad0[0x390];
	/* 0x390 */ s128 basis[3];
} wpnCamera_t;

struct wpnHero {
	/* 0x00 */ u8 pad0[0x14];
	/* 0x14 */ wpnHeroOps_t *ops;
	/* 0x18 */ u8 pad18[8];
	/* 0x20 */ s128 m20[3];
	/* 0x50 */ u8 pad50[0x2f8 - 0x50];
	/* 0x2f8 */ s16 h2F8;
	/* 0x2fa */ u8 pad2FA[0x590 - 0x2fa];
	/* 0x590 */ wpnMat3_t basis;
	/* 0x5c0 */ u8 pad5C0[0x1ae0 - 0x5c0];
	/* 0x1ae0 */ s32 view_mode;
	/* 0x1ae4 */ u8 pad1AE4[0x25cc - 0x1ae4];
	/* 0x25cc */ s32 state;
	/* 0x25d0 */ u8 pad25D0[0x2664 - 0x25d0];
	/* 0x2664 */ u8 item_switch_blocked;
	/* 0x2665 */ u8 pad2665[0x2cd0 - 0x2665];
	/* 0x2cd0 */ s128 eye;
	/* 0x2ce0 */ u8 pad2CE0[0x10];
	/* 0x2cf0 */ s128 aim[3];
	/* 0x2d20 */ u8 pad2D20[0x2ece - 0x2d20];
	/* 0x2ece */ u8 crouch_throwing;
	/* 0x2ecf */ u8 pad2ECF;
	/* 0x2ed0 */ u8 crouch_kept;
	/* 0x2ed1 */ u8 pad2ED1[0x2ef0 - 0x2ed1];
	/* 0x2ef0 */ wpnMoby_t *moby;
	/* 0x2ef4 */ u8 pad2EF4[8];
	/* 0x2efc */ wpnCamera_t *camera;
};

extern s32 g_gameType;

extern s128 MB_FindGravity(s128, s32);
extern f32 FastSin(f32);
extern f32 FastCos(f32);
extern f32 Bias1(f32);

/* The dot product of two directions; saved is the caller's slot for the sum and acc its variable for ACC. */
#define dot_in(a, b, saved, acc) vu0_read_x((saved)[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc))

/* The same with a slot of its own. */
static inline f32 kept(s128 sum)
{
	s128 saved[1];

	return vu0_read_x(saved[0] = sum);
}
#define dot_acc(a, b, acc) kept(vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc))

/* The dot product of two directions. */
static inline f32 dot(s128 a, s128 b)
{
	s128 saved[1];
	s32 acc;

	return vu0_read_x(saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc));
}

/* The length of a vector, with the caller's two slots. */
static inline f32 length_in(s128 v, s128 *saved)
{
	s32 acc;

	return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* The length of a vector. */
static inline f32 length(s128 v)
{
	s128 saved[2];
	s32 acc;

	return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* A vector turned around. */
static inline s128 reversed(s128 v)
{
	return vu0_scale_xyz(v, WORDS_CONST_X(0xbf800000));
}

/* A copy of v resized to length; a zero vector stays zero. */
static inline s128 resized(s128 v, f32 length)
{
	s128 out, r, product, sum;
	s128 saved[2];
	s32 nonzero, q;

	product = vu0_mul(v, v);
	sum = vu0_sum_own_ones(product);
	r = v;
	saved[0] = sum;
	nonzero = vu0_resize_test(length, sum, q);
	if (nonzero) {
		vu0_resize_product(out, r, q);
	} else {
		out = vu0_clear_xyz(v);
	}
	return out;
}

/* Whether the hero is throwing from the first person view. */
static inline s32 is_aiming(wpnHero_t *hero)
{
	s32 aiming = 0;

	if (hero->state == 1 || hero->state == 0x1d || hero->crouch_throwing || hero->crouch_kept)
		aiming = 1;
	return aiming;
}

/* Works out the velocity of a thrown object. The point to hit is the target moby or, without one, a point between
 * nearest and farthest away along the hero's aim. velocity gets a level part of the given speed and the rise that makes
 * the arc under gravity come down on that point. */
GAME_SECTION(WPN_MP_CalcProjectileVelocity) void WPN_MP_CalcProjectileVelocity(wpnHero_t *hero, s128 *velocity, s128 *origin, f32 nearest, f32 farthest, f32 speed,
				   f32 gravity, wpnMoby_t *target, wpnMoby_t *frame)
{
	wpnMat3_t basis;
	s128 pos;
	s128 down;
	s128 hit;
	s128 way;
	s128 rise;
	s128 part;
	f32 range;
	f32 time;
	f32 rate;
	f32 along;
	s128 drop;
	s128 pull;
	s32 acc;

	if (frame != 0) {
		pos = frame->pos;
		basis = frame->basis;
	} else {
		pos = hero->moby->pos;
		if (hero->view_mode != 0 && g_gameType != 1) {
			basis.r[0] = hero->camera->basis[0];
			basis.r[1] = hero->camera->basis[1];
			basis.r[2] = hero->camera->basis[2];
		} else {
			basis = hero->basis;
		}
	}
	*velocity = vu0_pack(vu0_pair_const(0x3f800000, 0), vu0_pair_const(0, 0));
	if (hero != 0 && hero->h2F8 != 0)
		down = reversed(hero->moby->basis.r[2]);
	else
		down = MB_FindGravity(pos, 0);
	range = farthest;
	if (target == 0) {
		if (hero->state == 1)
			hero->ops->setState(hero, 0x1d, 0, 0, 1);
		if ((u8)is_aiming(hero) && hero->item_switch_blocked == 0) {
			s128 turned[3];
			s128 turn[3];
			s128 saved[2];
			s128 up;
			s128 flat;
			s128 dir;
			s128 sight;
			s128 *aim;

			aim = &up;
			up = hero->aim[0];
			vu0_normalize_sum_in(aim, saved, vu0_sum_acc(vu0_mul(up, up), vu0_ones(), acc));
			dir = up;
			along = dot_in(dir, down, saved, acc);
			if (along < -0.933f) {
				*velocity = vu0_set_z(*velocity, WORDS_CONST_X(0x3f66eb70));
				*velocity = vu0_set_x(*velocity, wordsFromFloat(fastSqrt(0.18634188f)));
				*velocity = vu0_turn(*velocity, hero->m20);
			} else {
				s128 x, y, z;
				s128 *to;
				s128 quat;
				s128 side;
				f32 half;
				f32 height;
				f32 t;

				part = vu0_scale_xyz(down, wordsFromFloat(along));
				side = vu0_sub_xyz(dir, part);
				flat = side;
				aim = &flat;
				vu0_normalize_sum_in(aim, saved, vu0_sum_acc(vu0_square(flat), vu0_ones(), acc));
				side = flat;
				quat = vu0_cross_acc(dir, side, dir, acc);
				half = dot_in(dir, side, saved, acc) * 0.5f;
				quat = vu0_scale_xyz(quat, wordsFromFloat(FastSin(half)));
				quat = vu0_set_w(quat, vu0_w_float(FastCos(half)));
				to = &sight;
				aim = hero->aim;
				x = aim[0];
				vu0_quat_rows_held(turn, quat, acc);
				y = aim[1];
				z = aim[2];
				turned[0] = vu0_turn_row(x, turn[0], turn[1], turn[2], acc);
				turned[1] = vu0_turn_row(y, turn[0], turn[1], turn[2], acc);
				turned[2] = vu0_turn_row(z, turn[0], turn[1], turn[2], acc);
				height = -dot_in(pos, down, saved, acc);
				sight = hero->aim[0];
				vu0_normalize_sum_in(to, saved, vu0_sum_acc(vu0_mul(sight, sight), vu0_ones(), acc));
				t = dot_in(down, sight, saved, acc);
				if (0.0f < t) {
					s128 v;
					f32 above;

					side = hero->eye;
					above = dot_in(down, side, saved, acc);
					above = (above + height) / t;
					v = vu0_scale_xyz(sight, wordsFromFloat(above));
					v = vu0_sub_xyz(vu0_sub_xyz(side, v), side);
					along = dot_in(v, down, saved, acc);
					part = vu0_scale_xyz(down, wordsFromFloat(along));
					v = vu0_sub_xyz(v, part);
					range = length_in(v, saved);
					if (farthest < range)
						range = farthest;
					else if (range < nearest)
						range = nearest;
				} else {
					range = farthest;
				}
				range = farthest * Bias1(range / farthest);
				*velocity = vu0_turn(*velocity, turned);
			}
		} else {
			along = dot(basis.r[0], down);
			if (along < -0.933f) {
				*velocity = vu0_set_z(*velocity, WORDS_CONST_X(0x3f66eb70));
				*velocity = vu0_set_x(*velocity, wordsFromFloat(fastSqrt(0.18634188f)));
				*velocity = vu0_turn(*velocity, hero->m20);
			} else
				*velocity = vu0_turn(*velocity, basis.r);
		}
		*velocity = vu0_resize_at(velocity, range);
		hit = vu0_add_xyz(*velocity, pos);
	} else {
		hit = target->pos;
	}
	way = vu0_sub_xyz(hit, *origin);
	along = dot_acc(way, down, acc);
	part = vu0_scale_xyz(down, wordsFromFloat(along));
	part = vu0_sub_xyz(way, part);
	*velocity = resized(part, speed);
	time = length(part) / speed;
	rate = 1.0f / time;
	along = dot_acc(*origin, down, acc);
	rise = vu0_scale_xyz(down, wordsFromFloat(along));
	along = dot_acc(hit, down, acc);
	drop = vu0_scale_xyz(down, wordsFromFloat(along));
	pull = vu0_scale_xyz(down, wordsFromFloat(gravity * (time * time) * 0.5f));
	rise = vu0_sub_xyz(rise, drop);
	rise = vu0_add_xyz(rise, pull);
	rise = reversed(rise);
	rise = vu0_scale_xyz(rise, wordsFromFloat(rate));
	*velocity = vu0_add_xyz(*velocity, rise);
}
