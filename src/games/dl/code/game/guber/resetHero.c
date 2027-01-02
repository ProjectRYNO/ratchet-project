// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/00511608.c and include/vu0.h.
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
static inline s128 vu0_mul(s128 a, s128 b)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}
static inline s128 vu0_set_x(s128 v, s128 x)
{
	__asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x));
	return v;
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
static inline s128 vu0_set_z(s128 v, s128 z)
{
	__asm__("vaddx.z %0, $vf0, %1x" : "+j"(v) : "j"(z));
	return v;
}
static inline s128 vu0_scale_xyz(s128 v, s128 scale)
{
	__asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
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

#define vu0_sum_acc(v, weight, acc)                                          \
	__extension__({                                                          \
		s128 sum_, v_ = (v), weight_ = (weight);                            \
		__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_));              \
		__asm__("vmaddz.x %0, %1, %2z"                                       \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc));             \
		sum_;                                                                \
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
static inline f32 vu0_lane_z(s128 v)
{
	f32 r;
	s128 a;
	__asm__("lwc1 %0, 8+%2" : "=f"(r), "=&r"(a) : "m*r"(v));
	return r;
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

static inline s128 vu0_set_xyz(s128 v, s128 xyz)
{
	__asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(xyz));
	return v;
}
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

#define vu0_ones_here()                                      \
	__extension__({                                          \
		s128 ones_;                                         \
		__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones_)); \
		ones_;                                               \
	})

/* The vector of ones of the lengths. GCC gives the hoisted ones their stack slot by the line this stands on. */
static inline s128 ones(void)
{
	return vu0_ones_here();
}

static inline void vu0_normalize_by(s128 *unit, s128 ones)
{
	s128 saved[2], sum, r;
	s32 bits, acc, q;

	sum = vu0_sum_acc(vu0_mul(*unit, *unit), ones, acc);
	saved[0] = sum;
	__asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		__asm__("vwaitq" : : );
		r = *unit;
		__asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
		*unit = r;
	} else {
		__asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r));
		*unit = saved[1] = r;
	}
}

typedef struct hero hero_t;

typedef union vector {
	/* 0x00 */ s128 q;
	/* 0x00 */ f32 f[4];
} vector_t;

typedef struct class {
	/* 0x00 */ u8 pad00[0x24];
	/* 0x24 */ f32 scale;
} class_t;

typedef struct moby {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 pad20[0x24 - 0x20];
	/* 0x24 */ class_t *class_data;
	/* 0x28 */ u8 pad28[0x34 - 0x28];
	/* 0x34 */ u16 mode_flags;
	/* 0x36 */ u8 pad36[0x70 - 0x36];
	/* 0x70 */ f32 scale;
	/* 0x74 */ u16 f74;
	/* 0x76 */ u8 pad76[0xbc - 0x76];
	/* 0xbc */ s16 class_id;
	/* 0xc0 */ s128 basis[3];
	/* 0xf0 */ vector_t fF0;
} moby_t;

typedef struct methods {
	/* 0x00 */ u8 pad00[0x28];
	/* 0x28 */ void (*f28)(hero_t *);
} methods_t;

typedef struct slot {
	/* 0x00 */ s32 f0;
	/* 0x04 */ u8 pad04[0x50 - 0x4];
} slot_t;

typedef struct rate {
	/* 0x00 */ s32 kind;
	/* 0x04 */ f32 f4;
	/* 0x08 */ f32 f8;
	/* 0x0c */ s32 fC;
} rate_t;

typedef struct game {
	/* 0x00 */ u8 pad00[0x27];
	/* 0x27 */ u8 f27[13];
	/* 0x34 */ s16 f34;
} game_t;

typedef struct setup {
	/* 0x00 */ u8 pad00[0xa8];
	/* 0xa8 */ u8 fA8[8];
} setup_t;

struct hero {
	/* 0x00 */ u8 pad0000[0x14];
	/* 0x14 */ methods_t *methods;
	/* 0x18 */ u8 pad0018[0x20 - 0x18];
	/* 0x20 */ s128 basis[4];
	/* 0x60 */ s128 f60[4];
	/* 0xa0 */ vector_t fA0;
	/* 0xb0 */ vector_t fB0;
	/* 0xc0 */ u8 pad00C0[0xd0 - 0xc0];
	/* 0xd0 */ s128 fD0;
	/* 0xe0 */ u8 pad00E0[0x634 - 0xe0];
	/* 0x634 */ moby_t *f634;
	/* 0x638 */ u8 pad0638[0x1480 - 0x638];
	/* 0x1480 */ f32 shadow_light_pitch;
	/* 0x1484 */ f32 shadow_center_height;
	/* 0x1488 */ f32 shadow_half_depth;
	/* 0x148c */ u8 pad148C[0x1870 - 0x148c];
	/* 0x1870 */ s32 look_timer;
	/* 0x1874 */ f32 look_stiffness;
	/* 0x1878 */ f32 look_damping;
	/* 0x187c */ u8 pad187C[0x18d0 - 0x187c];
	/* 0x18d0 */ s128 view_level_basis[3];
	/* 0x1900 */ s128 f1900[7];
	/* 0x1970 */ u8 camera_axes[0x1a30 - 0x1970];
	/* 0x1a30 */ s128 camera_offset;
	/* 0x1a40 */ u8 pad1A40[0x1a50 - 0x1a40];
	/* 0x1a50 */ u16 view_flags;
	/* 0x1a54 */ void *aim_search_callback;
	/* 0x1a58 */ s128 *aim_reference_basis;
	/* 0x1a5c */ s128 *aim_reference_inverse;
	/* 0x1a60 */ u8 pad1A60[0x1a94 - 0x1a60];
	/* 0x1a94 */ f32 camera_offset_distance;
	/* 0x1a98 */ u8 pad1A98[0x1a9c - 0x1a98];
	/* 0x1a9c */ s32 view_pad_index;
	/* 0x1aa0 */ hero_t *view_hero;
	/* 0x1aa4 */ u8 pad1AA4[0x1aa8 - 0x1aa4];
	/* 0x1aa8 */ s32 view_player_index;
	/* 0x1aac */ u8 pad1AAC[0x1afc - 0x1aac];
	/* 0x1afc */ f32 camera_height;
	/* 0x1b00 */ u8 pad1B00[0x2318 - 0x1b00];
	/* 0x2318 */ slot_t f2318[6];
	/* 0x24f8 */ u8 pad24F8[0x2659 - 0x24f8];
	/* 0x2659 */ u8 gravity_mode;
	/* 0x265a */ u8 pad265A[0x266d - 0x265a];
	/* 0x266d */ u8 is_local;
	/* 0x266e */ u8 pad266E[0x26e8 - 0x266e];
	/* 0x26e8 */ s16 f26E8[2];
	/* 0x26ec */ u8 pad26EC[0x2d30 - 0x26ec];
	/* 0x2d30 */ s32 loop_sound_handles[9];
	/* 0x2d54 */ u8 pad2D54[0x2d78 - 0x2d54];
	/* 0x2d78 */ rate_t idle_events[4];
	/* 0x2db8 */ u8 pad2DB8[0x2e24 - 0x2db8];
	/* 0x2e24 */ f32 pickup_radius;
	/* 0x2e28 */ f32 pickup_height;
	/* 0x2e2c */ s16 f2E2C;
	/* 0x2e2e */ u8 pad2E2E[0x2e48 - 0x2e2e];
	/* 0x2e48 */ f32 launch_height;
	/* 0x2e4c */ f32 launch_gravity;
	/* 0x2e50 */ u8 pad2E50[0x2e58 - 0x2e50];
	/* 0x2e58 */ s32 f2E58;
	/* 0x2e5c */ u8 pad2E5C[0x2e60 - 0x2e5c];
	/* 0x2e60 */ s32 f2E60;
	/* 0x2e64 */ u8 pad2E64[0x2e84 - 0x2e64];
	/* 0x2e84 */ s8 f2E84;
	/* 0x2e85 */ u8 pad2E85[0x2ed5 - 0x2e85];
	/* 0x2ed5 */ s8 attacker_team;
	/* 0x2ed6 */ u8 pad2ED6[0x2ef0 - 0x2ed6];
	/* 0x2ef0 */ moby_t *moby;
	/* 0x2ef4 */ u8 pad2EF4[0x2f10 - 0x2ef4];
	/* 0x2f10 */ s32 player_index;
	/* 0x2f14 */ s32 team;
	/* 0x2f18 */ u8 pad2F18[0x2f70 - 0x2f18];
	/* 0x2f70 */ s128 spawn_position;
	/* 0x2f80 */ s128 spawn_rotation;
	/* 0x2f90 */ u8 pad2F90[0x2fc0 - 0x2f90];
	/* 0x2fc0 */ f32 speed_scale;
};

extern game_t HeroSave;
extern setup_t bootSettings;
extern s32 Level;
extern s32 g_gameType;
extern s32 g_gameRules;
extern s32 SphericalWorld;
extern s32 mf_activeMissionIndex;
u16 D_220C10[1] GAME_GP_DATA = {0x1002};
extern s32 SphericalCenter[2];
extern moby_t *MobyInstances;
extern moby_t *MobyInstancePermEnd;
extern s128 CollOutputIP[];
extern s32 CollLine_Fix(s128 *, s128 *, s32, void *, s32);
extern s32 CollSphere_Fix(s128 *, s32, void *, f32);
extern void FPSCam_Init(void *, s128 *, f32, f32, void *);
extern void SwitchArmor2(s32);
extern void SwitchMobyToCoOpArmor(moby_t *);
extern moby_t *CreateMoby(s32, s32);
extern s32 MB_randRangeInt(s32, s32);
extern s32 MB_SetOClass(moby_t *, s32);
extern void MB_SpawnInit(void *, void *);
extern void MB_SetMobyTeamTex(moby_t *, s32);
extern void SetMobyObjectPtrToMe(hero_t *, moby_t *);
extern void InitTweakers(hero_t *);
extern void MapToMoby(hero_t *);
extern void GetGroundInfo(hero_t *, s32);
extern void RequestGadgetEquip(hero_t *, s32);
extern void SnapAnim(hero_t *, s32, s32);
extern void mpFPSCam_NetTargeting(void *);
extern void InitGadgetBox(hero_t *);
extern void CleanTemporaryWeapons(hero_t *);
extern void VoidTemporaryWeaponList(hero_t *);

/* Sine and cosine of an angle. */
static inline void sin_cos(f32 angle, f32 *s, f32 *c)
{
	f32 sc[2];
	s32 vf15;
	s128 lanes = vu0_call_c60(angle, vf15);

	sc[0] = vec_x(lanes);
	sc[1] = vec_x(__builtin_prot3w(lanes));
	*s = sc[0];
	*c = sc[1];
}

/* A row (x, y, z, 0) from three floats. */
static inline void set_row(s128 *row, const f32 *x, const f32 *y, const f32 *z)
{
	s128 xy = vu0_quad_floats(*x, *y);
	s128 zw = vu0_z_and_zero(*z);

	*row = vu0_join(xy, zw);
}

/* x and y times by. */
static inline void scale_pair(f32 *a, f32 *b, f32 by, f32 x, f32 y)
{
	*a = x * by;
	*b = y * by;
}

/* The three rows of the rotation of the Euler angles. */
static inline void euler_basis(moby_t *part, const f32 *angle)
{
	s128 row;
	f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
	f32 x, y, z;

	sin_cos(angle[0], &sx, &cx);
	sin_cos(angle[1], &sy, &cy);
	sin_cos(angle[2], &sz, &cz);
	scale_pair(&sxsy, &cxsy, sy, sx, cx);
	x = cy * cz;
	y = cy * sz;
	z = -sy;
	set_row(&row, &x, &y, &z);
	part->basis[0] = row;
	x = cz * sxsy - cx * sz;
	y = cx * cz + sxsy * sz;
	z = cy * sx;
	set_row(&row, &x, &y, &z);
	part->basis[1] = row;
	x = cxsy * cz + sx * sz;
	y = -cz * sx + cxsy * sz;
	z = cx * cy;
	set_row(&row, &x, &y, &z);
	part->basis[2] = row;
}

static inline void set_vector(s128 *to, const s128 *from)
{
	*to = *from;
}

static inline void move_by(s128 *place, const s128 *way)
{
	*place = vu0_add_xyz(*place, *way);
}

static inline void move_to(s128 *place, const s128 *goal)
{
	*place = vu0_add_xyz(*place, vu0_sub_xyz(*goal, *place));
}



static inline void unit_to(s128 *out, const s128 *v)
{
	*out = *v;
	vu0_normalize_by(out, ones());
}

static inline void scale_to(s128 *out, const s128 *v, s128 x)
{
	*out = vu0_scale_xyz(*v, x);
}

/* Sets a hero up for a new life: finds or makes his moby, puts it on the ground at its start, and resets his state, his
   camera and his rates. */
GAME_SECTION(ResetHero) void ResetHero(hero_t *hero, moby_t *moby, s128 *position, s128 *rotation, s32 player_index)
{
	s32 kept[6];
	s128 way, from;
	struct {
		/* 0x00 */ s128 q;
	} to;
	s32 i;

	for (i = 0; i < 6; i++) {
		slot_t *slot = &hero->f2318[i];
		kept[i] = slot->f0;
	}
	hero->methods->f28(hero);
	hero->player_index = player_index;
	InitTweakers(hero);
	for (i = 0; i < 6; i++) {
		slot_t *slot = &hero->f2318[i];
		kept[i] = slot->f0;
	}
	if (SphericalWorld != 0) {
		hero->fD0 = *(s128 *)SphericalCenter;
		hero->gravity_mode = 2;
	}
	if (moby != 0) {
		hero->moby = moby;
		hero->moby->position = *position;
		hero->moby->fF0.q = *rotation;
		hero->fA0.q = *position;
		hero->fB0.q = *rotation;
	} else {
		moby_t *other, *list;

		for (i = 0, list = MobyInstances; list + i < MobyInstancePermEnd; i++) {
			other = list + i;
			if (other->class_id == 0x171c) {
				s128 way, from;
				struct {
					/* 0x00 */ s128 q;
				} to;

				if (player_index == 0) {
					MB_SetOClass(other, 0x23f7);
					hero->moby = &MobyInstances[i];
					hero->moby->f74 |= D_220C10[0];
					hero->team = 1;
					MB_SetMobyTeamTex(hero->moby, 1);
				} else {
					s128 at, lift, side;
					s32 tries = 0;
					moby_t *copy = CreateMoby(0x23f7, 0xf0);

					MB_SpawnInit(copy, 0);
					hero->moby = copy;
					copy->f74 |= D_220C10[0];
					SwitchMobyToCoOpArmor(copy);
					SwitchArmor2(HeroSave.f34);
					scale_to(&side, &MobyInstances[i].basis[1], vu0_float_x(player_index * 0.45f * 2.0f));
					at = vu0_add_xyz(MobyInstances[i].position, side);
					set_vector(&hero->moby->fF0.q, &MobyInstances[i].fF0.q);
					lift = vu0_scale_xyz(MobyInstances[i].basis[2], vu0_const_x(0x3ef1eb84));
					move_by(&at, &lift);
					while (CollSphere_Fix(&at, 0x24, hero->moby, 0.45f) && tries < 4) {
						tries++;
						move_to(&at, &CollOutputIP[1]);
					}
					at = vu0_sub_xyz(at, lift);
					hero->moby->position = at;
					hero->fA0.q = hero->moby->position;
				}
				euler_basis(hero->moby, hero->moby->fF0.f);
				hero->fB0.q = hero->moby->fF0.q;
				to.q = vu0_resize_by(&hero->moby->basis[2], -3.0f, ones());
				set_vector(&way, &hero->moby->basis[2]);
				unit_to(&way, &way);
				from = way;
				move_by(&from, &hero->moby->position);
				move_by(&to.q, &hero->moby->position);
				if (CollLine_Fix(&from, &to.q, 2, hero->moby, 0)) {
					hero->moby->position = CollOutputIP[0];
				}
				hero->fA0.q = hero->moby->position;
				break;
			} else if (other->class_id == 0x23f7) {
				s128 way, from;
				struct {
					/* 0x00 */ s128 q;
				} to;

				if (player_index == 0) {
					hero->moby = other;
					hero->moby->f74 |= D_220C10[0];
					hero->team = 1;
					MB_SetMobyTeamTex(hero->moby, 1);
				} else {
					s32 here, elsewhere;
					moby_t *copy = CreateMoby(0x23f7, 0xf0);

					MB_SpawnInit(copy, 0);
					hero->moby = copy;
					copy->f74 |= D_220C10[0];
					SwitchMobyToCoOpArmor(copy);
					SwitchArmor2(HeroSave.f34);
					elsewhere = Level != 0x1f;
					here = mf_activeMissionIndex == 2;
					if (elsewhere) {
						here = 0;
					}
					if (here) {
						s128 xy = vu0_pair_const_q(0x44080000, 0x44084000);
						s128 zw = vu0_pair_const_q(0x42c80000, 0);

						hero->moby->position = vu0_set_xyz(hero->moby->position, vu0_join(xy, zw));
						hero->moby->fF0.f[2] = 2.6f;
						hero->fA0.q = hero->moby->position;
					} else {
						s128 at, lift, side;
						s32 tries = 0;

						scale_to(&side, &MobyInstances[i].basis[1], vu0_float_x(player_index * 0.45f * 2.0f));
						at = vu0_add_xyz(MobyInstances[i].position, side);
						set_vector(&hero->moby->fF0.q, &MobyInstances[i].fF0.q);
						lift = vu0_scale_xyz(MobyInstances[i].basis[2], vu0_const_x(0x3ef1eb84));
						move_by(&at, &lift);
						while (CollSphere_Fix(&at, 0x24, hero->moby, 0.45f) && tries < 4) {
							tries++;
							move_to(&at, &CollOutputIP[1]);
						}
						at = vu0_sub_xyz(at, lift);
						hero->moby->position = at;
						hero->fA0.q = hero->moby->position;
					}
				}
				euler_basis(hero->moby, hero->moby->fF0.f);
				hero->fB0.q = hero->moby->fF0.q;
				to.q = vu0_resize_by(&hero->moby->basis[2], -3.0f, ones());
				set_vector(&way, &hero->moby->basis[2]);
				unit_to(&way, &way);
				from = way;
				move_by(&from, &hero->moby->position);
				move_by(&to.q, &hero->moby->position);
				if (CollLine_Fix(&from, &to.q, 2, hero->moby, 0)) {
					hero->moby->position = CollOutputIP[0];
				}
				hero->fA0.q = hero->moby->position;
				break;
			}
		}
	}
	hero->moby->mode_flags |= 8;
	SetMobyObjectPtrToMe(hero, hero->moby);
	euler_basis(hero->moby, hero->moby->fF0.f);
	to.q = vu0_resize_by(&hero->moby->basis[2], -3.0f, ones());
	set_vector(&way, &hero->moby->basis[2]);
	unit_to(&way, &way);
	from = way;
	move_by(&from, &hero->fA0.q);
	move_by(&to.q, &hero->fA0.q);
	if (CollLine_Fix(&from, &to.q, 2, hero->moby, 0)) {
		hero->fA0.q = CollOutputIP[0];
	}
	hero->moby->mode_flags |= 2;
	hero->moby->scale = hero->moby->class_data->scale * 1.2f;
	hero->f634 = hero->moby;
	GetGroundInfo(hero, 1);
	MapToMoby(hero);
	SnapAnim(hero, 0, 0);
	hero->attacker_team = -1;
	for (i = 1; i >= 0; i--) {
		hero->f26E8[i] = -1;
	}
	if (g_gameType == 0 && g_gameRules == 1 && hero->player_index == 1) {
		if (HeroSave.f27[0] != 0) {
			HeroSave.f27[1] = HeroSave.f27[0] == HeroSave.f27[1];
			if (HeroSave.f27[1] != 0) {
				if (HeroSave.f27[0] == 2) {
					HeroSave.f27[1] = 3;
				} else {
					HeroSave.f27[1] = 2;
				}
			}
		}
	}
	if (g_gameType != 1 && HeroSave.f27[hero->player_index] != 0) {
		RequestGadgetEquip(hero, HeroSave.f27[hero->player_index]);
	}
	for (i = 8; i >= 0; i--) {
		hero->loop_sound_handles[i] = -1;
	}
	hero->pickup_radius = 2.125f;
	hero->pickup_height = 1.25f;
	hero->look_timer = MB_randRangeInt(180, 300);
	hero->look_stiffness = 0.007f;
	hero->look_damping = 0.3f;
	hero->shadow_light_pitch = 1.16f;
	hero->shadow_center_height = vu0_lane_z(hero->fA0.q);
	hero->shadow_half_depth = 0.12f;
	hero->launch_height = 10.0f;
	hero->launch_gravity = 13.0f;
	hero->f2E58 = 0;
	hero->f2E60 = 11;
	FPSCam_Init(hero->camera_axes, &hero->fA0.q, hero->fB0.f[2], 0.0f, hero->f634);
	hero->camera_height = 1.15f;
	if (hero->is_local != 0) {
		hero->aim_reference_basis = hero->view_level_basis;
		hero->aim_reference_inverse = hero->f1900;
	} else {
		hero->aim_reference_basis = hero->basis;
		hero->aim_reference_inverse = hero->f60;
	}
	if (g_gameType == 1 || bootSettings.fA8[hero->player_index] == 0) {
		hero->view_flags |= 1;
	}
	hero->view_pad_index = hero->player_index;
	hero->view_player_index = hero->player_index;
	hero->view_hero = hero;
	hero->aim_search_callback = mpFPSCam_NetTargeting;
	if (bootSettings.fA8[hero->player_index] == 1) {
		if (Level == 1) {
			hero->camera_offset = vu0_set_x(hero->camera_offset, vu0_const_x(0xc0c00000));
			hero->camera_offset_distance = 6.0f;
		} else {
			hero->camera_offset = vu0_set_x(hero->camera_offset, vu0_const_x(0xc0c00000));
			hero->camera_offset_distance = 6.0f;
		}
		hero->camera_offset = vu0_set_z(hero->camera_offset, vu0_const_x(0));
		hero->view_flags &= ~1;
	}
	hero->f2E84 = -1;
	if (SphericalWorld != 0) {
		hero->fD0 = *(s128 *)SphericalCenter;
	}
	InitGadgetBox(hero);
	hero->speed_scale = 1.0f;
	CleanTemporaryWeapons(hero);
	VoidTemporaryWeaponList(hero);
	hero->f2E2C = 1;
	hero->idle_events[0].kind = 1;
	hero->idle_events[0].f4 = 10.0f;
	hero->idle_events[0].f8 = 5.5f;
	hero->idle_events[1].kind = 2;
	hero->idle_events[1].f4 = 10.0f;
	hero->idle_events[1].f8 = 5.5f;
	hero->idle_events[2].kind = 4;
	hero->idle_events[2].f4 = 8.0f;
	hero->idle_events[2].f8 = 5.0f;
	hero->idle_events[3].kind = 0x67;
	hero->idle_events[3].f4 = 8.0f;
	hero->idle_events[3].f8 = 5.0f;
	hero->spawn_position = hero->fA0.q;
	hero->spawn_rotation = hero->fB0.q;
}
