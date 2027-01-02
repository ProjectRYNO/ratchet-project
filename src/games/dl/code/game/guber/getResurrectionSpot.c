// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/gameplay/hero_get_spawn_point.c and include/vu0.h and include/vu0_fixed.h.
 * Local types, symbols and sections.
 * See ../drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
static inline f32 vec_x(s128 v)
{
	f32 r;
	__asm__("mtc1 %1, %0" : "=f"(r) : "r"(v));
	return r;
}
static inline f32 vec_y(s128 v)
{
	f32 r;
	s128 t;
	__asm__("prot3w %1, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
	return r;
}
static inline f32 vu0_read_x(s128 v)
{
	f32 x;
	s128 bits;
	__asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
}
static inline s128 vu0_scalar(s64 bits)
{
	s128 value;
	__asm__("qmtc2 %1, %0" : "=j"(value) : "r"(bits));
	return value;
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
static inline s128 vu0_reduce_xyz(s128 product, s128 weight)
{
	__asm__("vadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(product) : "j"(weight));
	return product;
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
static inline s128 vu0_add_z(s128 v, s128 delta)
{
	__asm__("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(delta));
	return v;
}
#define vu0_pair_const_q(lo_word, hi_word)                               \
	__extension__({                                                      \
		s128 pair_;                                                     \
		s32 hi_, lo_;                                                    \
		__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1"            \
				: "=r"(hi_), "=r"(lo_), "=r"(pair_)                      \
				: "i"(hi_word), "i"(lo_word));                           \
		pair_;                                                           \
	})

static inline s128 vu0_float_x(f32 value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}
#define vu0_const_x(word)                                 \
	__extension__({                                       \
		s128 x_;                                         \
		__asm__("li %0, %1" : "=r"(x_) : "i"(word));      \
		x_;                                               \
	})

#define vu0_call_c60(angle, vf15)                                            \
	__extension__({                                                          \
		s128 lanes_;                                                        \
		__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle));                  \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15");   \
		__asm__("vcallms 0xc60\n\tqmfc2.i %0, $vf15"                         \
				: "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo");      \
		lanes_;                                                              \
	})

static inline s128 vu0_sum_lo_xyz(s128 v, s128 weight)
{
	s128 sum;
	s32 acc;

	__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
	__asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc));
	return sum;
}
static inline s128 vu0_z_and_zero(f32 z)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,!F"(0.0f), "r,r"(z));
	return pair;
}
static inline s128 vu0_quad_floats(f32 lo, f32 hi)
{
	s128 pair;
	s32 a, b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
	return pair;
}
#define vu0_join(xy, zw)                                                 \
	__extension__({                                                      \
		s128 v_;                                                        \
		__asm__("pcpyld %0, %1, %2" : "=r"(v_) : "r"(zw), "r"(xy));      \
		v_;                                                              \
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
#define vu0_turn4_row(v, x, y, z, w, acc)                                                 \
	__extension__({                                                                      \
		s128 r_;                                                                        \
		__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v));                \
		__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v));     \
		__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v));     \
		__asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(v));        \
		r_;                                                                              \
	})

static inline s128 vu0_unit_r(void)
{
	register s128 unit __asm__("vf0");
	return unit;
}

typedef struct place {
	/* 0x00 */ s128 rows[4];
	/* 0x40 */ u8 pad40[0x30];
	/* 0x70 */ s128 angles;
} place_t;

typedef struct point {
	/* 0x00 */ s128 q;
} point_t;

typedef struct vars {
	/* 0x00 */ u8 pad0[0x2e4];
	/* 0x2e4 */ u8 team;
} vars_t;

typedef struct moby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[8];
	/* 0x28 */ struct moby *next_moby;
	/* 0x2c */ u8 pad2C[0x80];
	/* 0xac */ vars_t *pvars;
	/* 0xb0 */ u8 padB0[0xc];
	/* 0xbc */ s16 class_id;
	/* 0xbe */ u8 padBE[0x32];
	/* 0xf0 */ s128 fF0;
} moby_t;

typedef struct choice {
	/* 0x00 */ u8 pad0[0xac8];
	/* 0xac8 */ s32 fAC8;
	/* 0xacc */ s32 fACC;
} choice_t;

typedef struct hero {
	/* 0x00 */ u8 pad0[0xa0];
	/* 0xa0 */ s128 position;
	/* 0xb0 */ u8 padB0[0x154];
	/* 0x204 */ f32 radius;
	/* 0x208 */ u8 pad208[0x2465];
	/* 0x266d */ u8 is_local;
	/* 0x266e */ u8 pad266E[0x882];
	/* 0x2ef0 */ void *moby;
	/* 0x2ef4 */ u8 pad2EF4[0x1c];
	/* 0x2f10 */ s32 player_index;
	/* 0x2f14 */ s32 team;
	/* 0x2f18 */ u8 pad2F18[0x10];
	/* 0x2f28 */ choice_t *net_player;
	/* 0x2f2c */ u8 pad2F2C[0x2b4];
	/* 0x31e0 */ moby_t *f31E0;
} hero_t;

typedef struct nodes {
	/* 0x00 */ s32 f0[3];
	/* 0x0c */ s32 fC[3];
	/* 0x18 */ s32 f18[26];
	/* 0x80 */ s32 f80[8];
	/* 0xa0 */ s32 fA0[50];
	/* 0x168 */ s32 f168[3];
	/* 0x174 */ s32 f174[3];
} nodes_t;

typedef struct spots {
	/* 0x00 */ s32 f0[64];
	/* 0x100 */ s32 f100;
	/* 0x104 */ s32 f104;
	/* 0x108 */ s32 count;
} spots_t;

typedef struct record {
	/* 0x00 */ u8 pad0[0x658];
	/* 0x658 */ nodes_t *node_table;
	/* 0x65c */ s32 f65C;
	/* 0x660 */ spots_t *spawn_spots;
} record_t;

typedef struct setup {
	/* 0x00 */ u8 pad0[0x1a9];
	/* 0x1a9 */ u8 game_mode;
	/* 0x1aa */ u8 pad1AA[5];
	/* 0x1af */ u8 f1AF[1];
} setup_t;

typedef struct rules {
	/* 0x00 */ u8 pad0[0x25];
	/* 0x25 */ s8 f25;
} rules_t;

typedef struct hook {
	/* 0x00 */ u8 pad0[0xc];
	/* 0x0c */ moby_t *(*fC)(s32);
} hook_t;

typedef struct hit {
	/* 0x00 */ s128 position;
	/* 0x10 */ s128 f10;
	/* 0x20 */ s128 f20;
} hit_t;

f32 D_220E50 GAME_GP_DATA = 0.075f;
extern setup_t *g_NW_GameSettings;
extern rules_t *g_NW_GameOptions;
extern moby_t *MobyInstances;
extern moby_t *MobyInstanceChain;
extern place_t *Cuboids;
extern s32 D_222010[2];
extern hit_t CollOutputIP;
extern s16 mine_lists[][64] __asm__("Paths+0x3f8");
extern hero_t *g_Hero[10];
extern record_t g_GameControllerData;
extern void *memset(void *, s32, u32);
extern s32 CollLine_Fix(s128 *, s128 *, s32, void *, s32);
extern f32 FastArcTan(f32, f32);
extern hook_t *MobyGetInterface___dupe2(s32, s32, s32);
extern s32 MB_rand(s32);
extern f32 MB_randRange(f32, f32);
extern s128 GetVectorSphere(void *, f32, f32, f32);
extern void GB_FindValidResurrectionSpot(s32, s128 *, hero_t *);
extern s32 GB_GetRandomFirstRez(hero_t *, s32 *, s32);

/* The distance between two points. */
static inline f32 distance(s128 a, s128 b)
{
	s128 saved[2];
	s128 v = vu0_sub_xyz(a, b);

	v = vu0_mul(v, v);
	return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(v, vu0_ones()), saved));
}

/* The square of a vector's length. */
static inline f32 length2(s128 v)
{
	s128 saved[1];

	v = vu0_mul(v, v);
	saved[0] = vu0_reduce_xyz(v, vu0_ones());
	return vu0_read_x(saved[0]);
}

/* Moves a point by a vector. */
static inline void move(s128 *point, s128 by)
{
	*point = vu0_add_xyz(*point, by);
}

/* One row of a matrix. */
static inline s128 make_row(f32 x, f32 y, f32 z)
{
	return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Sets three angles with only a heading. */
static inline void set_heading(f32 *angle, f32 z)
{
	angle[0] = 0.0f;
	angle[1] = 0.0f;
	angle[2] = z;
	angle[3] = 0.0f;
}

/* A vector times a length. */
static inline s128 times(const s128 *v, f32 length)
{
	return vu0_scale_xyz(*v, vu0_float_x(length));
}

/* The sines and cosines of three angles, as pairs in one vector each. */
#define all_lanes(a, b, c, angle, vf15) \
	a = vu0_call_c60((angle)[0], vf15); \
	b = vu0_call_c60((angle)[1], vf15); \
	c = vu0_call_c60((angle)[2], vf15)

/* The matrix of three angles. */
static inline void euler_basis(s128 *m, const f32 *angle)
{
	f32 sc[2];
	s32 vf15;
	f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
	s128 a, b, c;

	all_lanes(a, b, c, angle, vf15);
	sc[0] = vec_x(a);
	sc[1] = vec_x(__builtin_prot3w(a));
	sx = sc[0];
	cx = sc[1];
	sc[0] = vec_x(b);
	sc[1] = vec_x(__builtin_prot3w(b));
	sy = sc[0];
	cy = sc[1];
	sc[0] = vec_x(c);
	sc[1] = vec_x(__builtin_prot3w(c));
	sz = sc[0];
	cz = sc[1];
	sxsy = sx * sy;
	cxsy = cx * sy;
	m[0] = make_row(cy * cz, cy * sz, -sy);
	m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
	m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Chooses the place where a hero enters the game and writes its position and its angles. The mode of the game decides
 * among the team's nodes, a carried spawn point, or the spots of a free game that are far from the others. The disc has
 * the test for mode 3 with the same offset in both arms, and copies the angles of a found point only to a local. */
GAME_SECTION(GB_GetResurrectionSpot) void GB_GetResurrectionSpot(hero_t *hero, s128 *position, s128 *angles, s32 first_spawn)
{
	f32 best = 0.0f;
	s32 *nodes = 0;
	s32 *others = 0;
	s32 point = -1;
	moby_t *found = 0;
	s32 count = 0;
	s32 mode = g_NW_GameOptions->f25;
	s32 i, j;
	s128 up, step;
	point_t from, to;

	switch (mode) {
	case 0:
	case 1:
	case 2:
		if (hero->team == 0) {
			nodes = g_GameControllerData.node_table->f0;
		} else if (hero->team == 1) {
			nodes = g_GameControllerData.node_table->fC;
		} else if (hero->team == 2) {
			nodes = g_GameControllerData.node_table->f168;
		} else if (hero->team == 3) {
			nodes = g_GameControllerData.node_table->f174;
		}
		others = g_GameControllerData.node_table->f18;
		if (mode == 0 && hero->is_local) {
			moby_t *moby;

			for (moby = MobyInstanceChain; moby; moby = moby->next_moby) {
				if (moby->class_id == 0x2075 && moby->pvars->team == hero->team) {
					count++;
					if (MB_rand(count) == 0) {
						found = moby;
					}
				}
			}
		}
		if (mode == 0 && !first_spawn && hero->is_local && !hero->f31E0 && count == 0) {
			mode = 3;
			nodes = g_GameControllerData.spawn_spots->f0;
		}
		break;
	case 3:
		nodes = g_GameControllerData.spawn_spots->f0;
		break;
	default:
		nodes = g_GameControllerData.node_table->f0;
		others = g_GameControllerData.node_table->f18;
		break;
	}
	if (mode == 3) {
		if (first_spawn) {
			point = GB_GetRandomFirstRez(hero, nodes, 64);
		} else if (g_GameControllerData.spawn_spots->f104) {
			s32 left;

			left = MB_rand(64);
			i = 0;
			while (left > 0 || nodes[i] == -1) {
				i++;
				if (i >= 64) {
					i = 0;
				}
				if (left > 0 && nodes[i] != -1) {
					left--;
				}
			}
			point = nodes[i];
		} else {
			f32 score[64];

			memset(score, 0, 0x100);
			for (j = 0; j < 10; j++) {
				if (g_Hero[j]) {
					for (i = 0; i < 64; i++) {
						if (nodes[i] != -1) {
							s128 place = Cuboids[nodes[i]].rows[3];
							f32 d = distance(g_Hero[j]->position, place);

							if (d >= 40.0f) {
								f32 past = d - 40.0f;

								score[i] += (1.0f - past * past * 0.00006103515625f) * 1000.0f;
							} else {
								f32 past = d - 40.0f;

								score[i] += (1.0f - past * past * 0.00390625f) * 1000.0f;
							}
						}
					}
				}
			}
			for (j = 0; j < 10; j++) {
				if (j != hero->player_index) {
					s32 k;

					for (k = 1; k <= mine_lists[j][0]; k++) {
						moby_t *mine = &MobyInstances[mine_lists[j][k]];

						if (mine) {
							for (i = 0; i < 64; i++) {
								if (nodes[i] != -1) {
									if (distance(mine->position, Cuboids[nodes[i]].rows[3]) < 4.0f) {
										score[i] += -1000.0f;
									}
								}
							}
						}
					}
				}
			}
			if (g_NW_GameSettings->game_mode == 1) {
				for (i = 0; i < 64; i++) {
					if (nodes[i] != -1) {
						s32 node;

						for (node = 0; node < 3; node++) {
							if (hero->team != 0 && nodes[i] == g_GameControllerData.node_table->f0[node]) {
								score[i] = 0.0f;
							}
							if (hero->team != 1 && nodes[i] == g_GameControllerData.node_table->fC[node]) {
								score[i] = 0.0f;
							}
							if (hero->team != 2 && nodes[i] == g_GameControllerData.node_table->f168[node]) {
								score[i] = 0.0f;
							}
							if (hero->team != 3 && nodes[i] == g_GameControllerData.node_table->f174[node]) {
								score[i] = 0.0f;
							}
						}
					}
				}
			}
			{
				f32 best_score[64];
				s32 best_node[64];
				s32 choice;

				for (i = 0; i < 64; i++) {
					best_score[i] = -1000000.0f;
					best_node[i] = -1;
				}
				for (i = 0; i < 64; i++) {
					for (j = 0; j < g_GameControllerData.spawn_spots->count; j++) {
						if (nodes[i] != -1 && score[i] > best_score[j]) {
							s32 k;

							for (k = g_GameControllerData.spawn_spots->count - 1; k >= j + 1; k--) {
								best_score[k] = best_score[k - 1];
								best_node[k] = best_node[k - 1];
							}
							best_score[j] = score[i];
							best_node[j] = nodes[i];
							break;
						}
					}
				}
				choice = MB_rand(g_GameControllerData.spawn_spots->count);

				for (i = 0; i < g_GameControllerData.spawn_spots->count; i++) {
				}
				point = best_node[choice];
			}
		}
	} else if (mode == 0) {
		if (hero->is_local) {
			if (hero->f31E0) {
				*position = hero->f31E0->position;
				move(position, GetVectorSphere(D_222010, 2.0f, hero->player_index * 6.2831855f * 0.125f, 0.0f));
				*position = vu0_add_z(*position, vu0_const_x(0x3fc00000));
				*angles = hero->f31E0->fF0;
				hero->f31E0 = 0;
				return;
			}
			if (found) {
				f32 turn[4];
				s128 m[3];
				s32 acc;
				s128 xy = vu0_pair_const_q(0, 0x3f800000);
				s128 zw = vu0_pair_const_q(0, 0);
				s128 way = vu0_join(xy, zw);

				*position = found->position;
				set_heading(turn, MB_randRange(0.0f, 6.282185f));
				euler_basis(m, turn);
				way = vu0_turn4_row(way, m[0], m[1], m[2], vu0_unit_r(), acc);
				way = vu0_resize_at(&way, 2.0f);
				move(position, way);
				*position = vu0_add_z(*position, vu0_scalar(0x3fc00000));
				*(s128 *)turn = found->fF0;
				return;
			}
		}
		point = nodes[g_NW_GameSettings->f1AF[hero->team]];
	} else if (mode == 1) {
		if (hero->is_local && hero->f31E0) {
			*position = hero->f31E0->position;
			*angles = hero->f31E0->fF0;
			hero->f31E0 = 0;
			return;
		}
		point = nodes[g_NW_GameSettings->f1AF[hero->team]];
	} else if (mode == 2) {
		if (first_spawn) {
			hook_t *hook = MobyGetInterface___dupe2(0x266e, 0, 0x18);

			if (hook && hook->fC) {
				moby_t *moby = hook->fC(hero->team);

				if (moby) {
					*position = moby->position;
					move(position, GetVectorSphere(D_222010, 2.0f, hero->player_index * 6.2831855f * 0.125f, 0.0f));
					*position = vu0_add_z(*position, vu0_const_x(0x3fc00000));
					*angles = moby->fF0;
					((f32 *)angles)[2] = FastArcTan(vec_x(*position) - vec_x(moby->position), vec_y(*position) - vec_y(moby->position));
					return;
				}
			}
		}
		point = nodes[MB_rand(3)];
	} else if (hero->net_player) {
		if (hero->net_player->fAC8 != -1) {
			if (hero->team == g_GameControllerData.node_table->f80[hero->net_player->fAC8]) {
				point = nodes[hero->net_player->fAC8];
			}
		} else if (hero->net_player->fACC != -1) {
			if (hero->team == g_GameControllerData.node_table->fA0[hero->net_player->fACC]) {
				point = others[hero->net_player->fACC];
			}
		}
	}
	if (point == -1) {
		nodes = g_GameControllerData.spawn_spots->f0;
		for (i = 0; i < 64; i++) {
			if (nodes[i] != -1) {
				s32 k;
				hero_t *other;
				f32 farthest = 0.0f;
				s128 at = Cuboids[nodes[i]].rows[3];

				for (k = 0, other = g_Hero[0]; k < 10; other = g_Hero[++k]) {
					if (other && other != hero) {
						f32 d = length2(vu0_sub_xyz(other->position, at));

						if (farthest < d) {
							farthest = d;
						}
					}
				}
				if (best < farthest || point == -1) {
					best = farthest;
					point = nodes[i];
				}
			}
		}
		if (point == -1) {
			point = nodes[0];
			if (point == -1) {
				return;
			}
		}
	}
	*position = Cuboids[point].rows[3];
	if (mode == 3) {
		move(position, GetVectorSphere(D_222010, hero->radius * 4.0f, hero->player_index * 6.2831855f * 0.125f, 0.0f));
		up = times(&Cuboids[point].rows[2], hero->radius * 1.05f);
		*position = vu0_add_xyz(*position, up);
		GB_FindValidResurrectionSpot(point, position, hero);
		*position = vu0_sub_xyz(*position, up);
	} else {
		step = GetVectorSphere(D_222010, hero->radius * 4.0f, hero->player_index * 6.2831855f * 0.125f, 0.0f);
		*position = vu0_add_xyz(*position, step);
		up = times(&Cuboids[point].rows[2], hero->radius * 1.05f);
		*position = vu0_add_xyz(*position, up);
		GB_FindValidResurrectionSpot(point, position, hero);
		*position = vu0_sub_xyz(*position, up);
	}

	from.q = *position;
	to.q = *position;
	move(&from.q, vu0_scale_xyz(Cuboids[point].rows[2], vu0_const_x(0x40000000)));
	move(&to.q, vu0_scale_xyz(Cuboids[point].rows[2], vu0_const_x(0xc1f00000)));
	if (CollLine_Fix(&from.q, &to.q, 0x1022, hero->moby, 0)) {
		*position = CollOutputIP.position;
		step = vu0_resize_at(&CollOutputIP.f20, D_220E50);
		*position = vu0_add_xyz(*position, step);
	}
	*angles = Cuboids[point].angles;
}
