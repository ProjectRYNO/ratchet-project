// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/weapons/aim_search_update.c and include/vu0.h, include/vu0_fixed.h.
 * Local types, symbols and sections.
 * See ../drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
static inline f32 vu0_read_x(s128 v)
{
	f32 x;
	s128 bits;
	__asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
}
static inline s128 vu0_ones(void)
{
	s128 v;
	__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(v));
	return v;
}
static inline s128 vu0_mul(s128 a, s128 b)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}
static inline s128 vu0_square(s128 v)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %1" : "=j"(product) : "j"(v));
	return product;
}
static inline s128 vu0_copy(s128 v)
{
	s128 copy;
	__asm__("vmove.xyzw %0, %1" : "=j"(copy) : "j"(v));
	return copy;
}
static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	__asm__("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}
static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	__asm__("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}
static inline s128 vu0_scale_xyz(s128 v, s128 scale)
{
	__asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
}
static inline s128 vu0_float_x(f32 value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}
static inline s128 vu0_turn(s128 v, const s128 *m)
{
	s128 r;
	s32 acc;
	__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	__asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r) : "l"(acc), "j"(v));
	return r;
}
static inline s128 vu0_sum_lo_xyz(s128 v, s128 weight)
{
	s128 sum;
	s32 acc;

	__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
	__asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc));
	return sum;
}
#define vu0_join(xy, zw)                                                 \
	__extension__({                                                      \
		s128 v_;                                                        \
		__asm__("pcpyld %0, %1, %2" : "=r"(v_) : "r"(zw), "r"(xy));      \
		v_;                                                              \
	})

#define vu0_load_z(z)                                                    \
	__extension__({                                                      \
		s128 pair_;                                                     \
		s32 z_;                                                          \
		__asm__("lw %0, %2\n\tpextlw %1, $0, %0"                         \
				: "=r"(z_), "=r"(pair_) : "m"(z));                       \
		pair_;                                                           \
	})

#define vu0_xy_const(x_word, y_word)                                     \
	__extension__({                                                      \
		s128 pair_;                                                     \
		s32 x_, y_;                                                      \
		__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %1, %0"            \
				: "=r"(x_), "=r"(y_), "=r"(pair_)                        \
				: "i"(x_word), "i"(y_word));                             \
		pair_;                                                           \
	})

#define vu0_resize_begin(v, length, squared, r, out, sum, q)                  \
	{                                                                         \
		s128 scale;                                                          \
		s32 word;                                                             \
		r = *(v);                                                             \
		__asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));                    \
		__asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));                 \
		out = r;                                                              \
		sum = squared;                                                        \
		__asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));       \
	}

static inline s128 vu0_resize_by(const s128 *v, f32 length, s128 weight)
{
	s128 out, r, sum;
	s128 saved[2];
	s32 bits, q;

	vu0_resize_begin(v, length, vu0_sum_lo_xyz(vu0_mul(out, out), weight), r, out, sum, q);
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		__asm__("vwaitq" : : "h"(q));
		__asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
	} else {
		__asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
	}
	return out;
}
static inline s128 vu0_resize_at(const s128 *v, f32 length)
{
	return vu0_resize_by(v, length, vu0_ones());
}
static inline s128 vu0_sqrt(s128 sum, s128 *saved)
{
	s128 root;
	s32 q;
	saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
}
static inline void qzero_r(void *p)
{
	register s128 zero __asm__("$0");
	*(s128 *)p = zero;
}

typedef struct guber guber_t;

typedef struct guberTable {
	/* 0x00 */ u8 pad0[0x1c];
	/* 0x1c */ s32 (*allied)(guber_t *, s32);
} guberTable_t;

struct guber {
	/* 0x00 */ u8 pad0[0x14];
	/* 0x14 */ guberTable_t *table;
};

typedef struct moby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[0x11];
	/* 0x31 */ u8 f31;
	/* 0x32 */ u8 pad32[2];
	/* 0x34 */ u16 flags;
	/* 0x36 */ u8 pad36[0x62];
	/* 0x98 */ void *collision;
	/* 0x9c */ u8 pad9C[0x20];
	/* 0xbc */ s16 kind;
	/* 0xbe */ u8 teams;
	/* 0xbf */ u8 padBF;
	/* 0xc0 */ s128 basis[4];
} moby_t;

typedef struct player {
	/* 0x00 */ u8 pad0[0xa0];
	/* 0xa0 */ s128 eye;
	/* 0xb0 */ u8 padB0[0x2f14 - 0xb0];
	/* 0x2f14 */ s32 team;
} player_t;

typedef struct aimSearch {
	/* 0x00 */ s128 direction;
	/* 0x10 */ u8 pad10[0x20];
	/* 0x30 */ s128 position;
	/* 0x40 */ u8 pad40[0x3c];
	/* 0x7c */ f32 cone;
	/* 0x80 */ u8 pad80[0xc];
	/* 0x8c */ moby_t *target;
	/* 0x90 */ s128 last;
	/* 0xa0 */ s128 velocity;
	/* 0xb0 */ f32 strength;
	/* 0xb4 */ u8 padB4[8];
	/* 0xbc */ moby_t *owner;
	/* 0xc0 */ u8 padC0[0x22];
	/* 0xe2 */ s16 team;
	/* 0xe4 */ u8 padE4[0x2c];
	/* 0x110 */ s128 aim;
	/* 0x120 */ f32 range;
	/* 0x124 */ u8 pad124[8];
	/* 0x12c */ s32 view;
	/* 0x130 */ player_t *player;
} aimSearch_t;

typedef struct hit {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ moby_t *moby;
} hit_t;

typedef struct camera {
	/* 0x00 */ u8 pad0[0x434];
	/* 0x434 */ f32 fov;
	/* 0x438 */ u8 pad438[0x38];
} camera_t;

typedef struct roster {
	/* 0x00 */ u8 pad0[0x1a9];
	/* 0x1a9 */ u8 mode;
} roster_t;

typedef struct matchRules {
	/* 0x00 */ u8 pad0[0x32];
	/* 0x32 */ u8 f32;
	/* 0x33 */ u8 pad33;
	/* 0x34 */ s8 f34;
} matchRules_t;

typedef struct record {
	/* 0x00 */ u8 pad0[0x14];
	/* 0x14 */ f32 height;
} record_t;

extern roster_t *g_NW_GameSettings;
extern matchRules_t *g_NW_GameOptions;
extern s32 g_gameType;
extern camera_t GameCamera[];
extern hit_t CollOutput;
extern s128 CollOutputIP;
extern moby_t *aim_search_candidate_mobys[] __asm__("D_23EE00+0x40");
extern s32 CollLine_Fix(s128 *, s128 *, s32, void *, s32);
extern f32 FastCos(f32);
extern record_t *MB_getTargetVars(void *);
extern guber_t *GetObject___dupe3(moby_t *);
extern s32 mpFPSCam_NetTargetingAnnoyingSpecialCases(player_t *, moby_t *, guber_t *);

/* The square of the distance from a to b. */
static inline f32 distance2(s128 a, s128 b)
{
	s128 saved[2];
	s128 sum = vu0_sum_lo_xyz(vu0_square(vu0_sub_xyz(b, a)), vu0_ones());

	saved[0] = sum;
	return vu0_read_x(sum);
}

static inline f32 size_of(s128 v)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

static inline f32 dot(s128 a, s128 b)
{
	s128 saved[2];
	s128 sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

	saved[0] = sum;
	return vu0_read_x(sum);
}

/* Whether a point is nearer to the search's place than the player's eye is. */
static inline s32 is_nearer(aimSearch_t *search, s128 point)
{
	s32 nearer = 1;

	if (!(distance2(search->position, point) < distance2(search->position, search->player->eye))) {
		nearer = 0;
	}
	return nearer;
}

static inline s32 is_point_nearer(aimSearch_t *search, s128 point)
{
	s64 nearer = is_nearer(search, point);

	return nearer;
}

static inline s32 is_moby_nearer(aimSearch_t *search, moby_t *moby)
{
	if (!is_nearer(search, moby->position)) {
		return 0;
	}
	return 1;
}

static inline void clear_entries(void)
{
	s32 n;

	for (n = 15; n != -1; n--) {
	}
}

static inline s32 is_hit(moby_t *moby)
{
	return CollOutput.moby == moby;
}

static inline s128 offset_at(const s128 *a, s128 b)
{
	return vu0_add_xyz(b, *a);
}

static inline f32 size_at(const s128 *a)
{
	return size_of(*a);
}

/* Finds what a player aims at: the first object of another team on the line of sight, else the best object in the
 * aim cone, by distance and angle, with a clear line to it. Then follows the movement of a target that stays. */
GAME_SECTION(mpFPSCam_NetTargeting) void mpFPSCam_NetTargeting(aimSearch_t *search)
{
	s128 end;
	moby_t *previous = search->target;
	s128 place;
	s32 teams = search->team == 0 ? 0x10 : (search->team == 1 ? 8 : 0);
	s32 found;
	s32 flags;
	s32 count;
	s32 i;
	s32 j;
	s32 k;
	f32 best;
	f32 limit;

	search->target = 0;
	search->strength = 0.0f;
	end = vu0_resize_at(&search->direction, search->range);
	end = vu0_add_xyz(end, search->position);
	found = 0;
	flags = 0;
	for (i = 0; CollLine_Fix(&search->position, &end, flags, search->owner, 0) && i < 2; i++) {
		moby_t *moby = CollOutput.moby;
		s32 blocked = 0;

		if (moby != 0 && (moby->flags & 0x1000)) {
			s32 same = moby->teams & teams;

			blocked = same != 0;
			if (!blocked) {
				guber_t *guber = GetObject___dupe3(moby);

				if (guber != 0) {
					blocked = 1;
					if (!guber->table->allied(guber, search->team) && !is_moby_nearer(search, CollOutput.moby)
						&& !mpFPSCam_NetTargetingAnnoyingSpecialCases(search->player, CollOutput.moby, guber)) {
						blocked = 0;
						search->target = CollOutput.moby;
						search->strength = 1.0f;
					}
				}
			}
		}
		if (blocked && i == 0 && distance2(CollOutputIP, search->position) < 25.0f) {
			flags = 2;
			continue;
		}
		found = 1;
		search->aim = CollOutputIP;
		break;
	}
	if (!found) {
		search->aim = end;
	}
	if (search->target == 0 && search->range != 0.0f) {{
		moby_t *candidates[16];
		s128 points[16];
		f32 weights[16];

		count = 0;
		best = 3.7e7f;
		limit = FastCos(search->cone * ((GameCamera + search->view)->fov / 1.1100293f));
		clear_entries();
		for (k = 0; k < 256; k++) {
			moby_t *moby = aim_search_candidate_mobys[k];
			record_t *record;
			guber_t *guber;
			s128 offset;
			s128 point;
			f32 distance;
			f32 along;
			f32 weight;
			f32 score;
			s32 n;

			if (moby == 0) {
				continue;
			}
			if (moby->collision == 0) {
				continue;
			}
			if (moby == search->owner) {
				continue;
			}
			if (g_NW_GameSettings->mode != 2 && (moby->teams & teams)) {
				continue;
			}
			if (moby->f31 == 0) {
				if (g_gameType != 1) {
					continue;
				}
				if (g_NW_GameOptions->f32 == 0) {
					continue;
				}
				if (g_NW_GameOptions->f34 == 0) {
					continue;
				}
				if (moby->kind == 0x10c2) {
					continue;
				}
				for (n = 0; n < 10; n++) {
				}
			}
			record = MB_getTargetVars(moby);
			if (record == 0) {
				continue;
			}
			point = vu0_turn(vu0_join(vu0_xy_const(0, 0), vu0_load_z(record->height)), moby->basis);

			place = offset_at(&moby->position, point);
			offset = vu0_copy(vu0_sub_xyz(place, search->position));
			distance = size_at(&offset);
			if (search->range < distance) {
				continue;
			}
			offset = vu0_scale_xyz(offset, vu0_float_x(1.0f / distance));
			along = dot(offset, search->direction);
			if (along < limit) {
				continue;
			}
			weight = (along - limit) / (1.0f - limit);
			score = distance + (distance + distance) * (1.0f - weight);
			guber = GetObject___dupe3(moby);
			if (guber != 0 && search->player != 0 && guber->table->allied(guber, search->player->team)) {
				continue;
			}
			if (!(score < best)) {
				continue;
			}
			if (guber != 0 && mpFPSCam_NetTargetingAnnoyingSpecialCases(search->player, moby, guber)) {
				continue;
			}
			best = score;
			candidates[count] = moby;
			*(points + count) = place;
			weights[count] = weight;
			count++;
			if (count >= 16) {
				break;
			}
		}
		for (j = count - 1; j >= 0; j--) {
			s64 nearer = is_point_nearer(search, *(points + j));

			if (nearer) {
				continue;
			}
			if (!CollLine_Fix(&search->position, &points[j], 0, search->owner, 0) || is_hit(candidates[j])
				|| (candidates[j]->kind == 0x109f && CollOutput.moby != 0 && CollOutput.moby->kind == 0x109e)) {
				search->target = candidates[j];
				search->strength = weights[j];
				break;
			}
		}
	}}
	if (search->target != 0) {
		if (search->target == previous) {
			search->velocity = vu0_sub_xyz(search->target->position, search->last);
			if (size_of(search->velocity) > 0.2f) {
				search->velocity = vu0_resize_at(&search->velocity, 0.2f);
			}
		}
		search->last = search->target->position;
	} else {
		qzero_r(&search->velocity);
	}
}
