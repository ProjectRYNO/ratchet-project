// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6 -fno-gcse
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/hero/hero_get_heading.c and include/vu0.h, include/vu0_fixed.h.
 * Local types, symbols and sections.
 * See ../drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
register s128 vu0_vf0 __asm__("vf0");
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
static inline f32 vec_z(s128 v)
{
	f32 r;
	s128 t;
	__asm__("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
	return r;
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

#define vu0_call_c60(angle, vf15)                                            \
	__extension__({                                                          \
		s128 lanes_;                                                        \
		__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle));                  \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15");   \
		__asm__("vcallms 0xc60\n\tqmfc2.i %0, $vf15"                         \
				: "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo");      \
		lanes_;                                                              \
	})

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
#define vu0_c60_acc(angle, vf15, acc)                                        \
	__extension__({                                                          \
		s128 lanes_;                                                        \
		__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle));                  \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15");   \
		__asm__("vcallms 0xc60\n\tqmfc2.i %0, $vf15"                         \
				: "=r"(lanes_), "=l"(acc) : "h"(vf15) : "vf15");             \
		lanes_;                                                              \
	})

#define vu0_turn4_row(v, x, y, z, w, acc)                                                 \
	__extension__({                                                                      \
		s128 r_;                                                                        \
		__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v));                \
		__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v));     \
		__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v));     \
		__asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(v));        \
		r_;                                                                              \
	})

#define vu0_turn4_row_hi(v, x, y, z, w, acc)                                              \
	__extension__({                                                                      \
		s128 r_;                                                                        \
		__asm__("vmulax.xyzw ACC, %1, %2x" : "=h"(acc) : "j"(x), "j"(v));                \
		__asm__("vmadday.xyzw ACC, %2, %3y" : "=h"(acc) : "0"(acc), "j"(y), "j"(v));     \
		__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=h"(acc) : "0"(acc), "j"(z), "j"(v));     \
		__asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "h"(acc), "j"(w), "j"(v));        \
		r_;                                                                              \
	})

static inline void qzero_r(void *p)
{
	register s128 zero __asm__("$0");
	*(s128 *)p = zero;
}
static inline void vu0_store_unit(s128 *p)
{
	*p = vu0_vf0;
}

typedef struct player {
	/* 0x00 */ u8 pad000[0xb0];
	/* 0xb0 */ f32 angle[4];
	/* 0xc0 */ u8 pad0C0[0x250 - 0xc0];
	/* 0x250 */ s128 ground;
} player_t;

extern f32 FastArcTan(f32, f32);

/* The turns by m; the second has ACC in HI (vu0_turn4_row_hi). */
#define turn_hi(v, m, acc) __extension__({ \
	s128 v_ = (v), x_ = m[0], y_ = m[1], z_ = m[2], w_ = m[3]; \
	vu0_turn4_row_hi(v_, x_, y_, z_, w_, acc); \
})

#define turn(v, m, acc) __extension__({ \
	s128 v_ = (v), x_ = m[0], y_ = m[1], z_ = m[2], w_ = m[3]; \
	vu0_turn4_row(v_, x_, y_, z_, w_, acc); \
})

/* The sine and cosine that the VU0 program at 0xc60 leaves in x and y. */
#define split(lanes, sine, cosine) \
	sc[0] = vec_x(lanes); \
	sc[1] = vec_x(__builtin_prot3w(lanes)); \
	sine = sc[0]; \
	cosine = sc[1]

/* The rows of the matrix that turns about x, y and z; cx_sz declares the product cx * sz. */
#define set_rows(m, cx_sz) { \
	f32 sxsy = sx * sy, cxsy = cx * sy; \
	{ \
		s128 xy = vu0_quad_floats(cy * cz, cy * sz); \
		(m)[0] = vu0_join(xy, vu0_z_and_zero(-sy)); \
	} \
	{ \
		f32 czsxsy = cz * sxsy; \
		cx_sz = cx * sz; \
		s128 xy = vu0_quad_floats(czsxsy - cxsz, cx * cz + sxsy * sz); \
		(m)[1] = vu0_join(xy, vu0_z_and_zero(cy * sx)); \
	} \
	{ \
		s128 xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz); \
		(m)[2] = vu0_join(xy, vu0_z_and_zero(cx * cy)); \
	} \
	vu0_store_unit(&(m)[3]); \
}

static inline s128 kept(s128 v)
{
	s128 r[1];

	r[0] = v;
	return r[0];
}

static inline s32 is_tilted(s128 v)
{
	s32 tilted = 0;

	if (vec_x(v) != 0.0f || vec_y(v) != 0.0f) {
		tilted = 1;
	}
	return (u8)tilted;
}

/* The direction (cosine, sine, 0) from the lanes of one angle. */
static inline s128 direction(s128 lanes)
{
	f32 pair[2];

	pair[0] = vec_x(lanes);
	pair[1] = vec_x(__builtin_prot3w(lanes));
	return vu0_join(vu0_quad_floats(pair[1], pair[0]), vu0_pair_const_q(0, 0));
}

/* The direction of angle 0, and the matrix of the three angles in m. */
static inline s128 facing(s128 start, s128 *m, const f32 *angle)
{
	s32 vf15;

	start = vu0_set_xyz(start, direction(vu0_call_c60(0.0f, vf15)));
	{
		f32 sc[2];
		s128 lanes;
		f32 sx, cx, sy, cy, sz, cz;

		lanes = vu0_call_c60(angle[0], vf15);
		split(lanes, sx, cx);
		lanes = vu0_call_c60(angle[1], vf15);
		split(lanes, sy, cy);
		lanes = vu0_call_c60(angle[2], vf15);
		split(lanes, sz, cz);
		set_rows(m, f32 cxsz);
	}
	return start;
}

static inline void set_turn(s128 *m, const f32 *angle)
{
	s32 vf15, acc;
	f32 sc[2];
	s128 lanes;
	f32 sx, cx, sy, cy, sz, cz;

	lanes = vu0_c60_acc(angle[0], vf15, acc);
	split(lanes, sx, cx);
	lanes = vu0_c60_acc(angle[1], vf15, acc);
	split(lanes, sy, cy);
	lanes = vu0_c60_acc(angle[2], vf15, acc);
	split(lanes, sz, cz);
	set_rows(m, f32 cxsz);
}

/* The heading of the player: the direction that its angles face, turned level first when the ground under it is tilted.
 * heading is read before it is set, as on the disc: only its w is left. */
GAME_SECTION(RelativeZAngle) f32 RelativeZAngle(player_t *player)
{
	s128 m[4];
	s128 heading;
	s128 forward;
	s128 level;
	s32 acc, vf15;

	heading = facing(heading, m, player->angle);
	forward = kept(turn(heading, m, acc));
	level = player->ground;
	heading = forward;
	if (is_tilted(level)) {
		s32 acc_hi;
		f32 yaw[4];
		f32 tilt[4];
		s128 ground;

		ground = player->ground;
		qzero_r(yaw);
		qzero_r(tilt);
		yaw[2] = -FastArcTan(vec_x(ground), vec_y(ground));
		set_turn(m, yaw);
		heading = kept(turn_hi(forward, m, acc_hi));
		ground = kept(turn_hi(ground, m, acc_hi));
		tilt[1] = -FastArcTan(vec_z(ground), vec_z(ground));
		{
			f32 sc[2];
			f32 sx, cx, sy, cy, sz, cz;
			s128 x = vu0_call_c60(tilt[0], vf15);
			s128 y = vu0_call_c60(tilt[1], vf15);
			s128 z = vu0_call_c60(tilt[2], vf15);

			split(x, sx, cx);
			split(y, sy, cy);
			split(z, sz, cz);
			set_rows(m, f32 cxsz);
		}
		heading = kept(turn(heading, m, acc));
		yaw[2] = -yaw[2];
		{
			f32 sc[2];
			f32 sx, cx, sy, cy, sz, cz;
			s128 x = vu0_c60_acc(yaw[0], vf15, acc);
			s128 y = vu0_c60_acc(yaw[1], vf15, acc);
			s128 z = vu0_c60_acc(yaw[2], vf15, acc);

			split(x, sx, cx);
			split(y, sy, cy);
			split(z, sz, cz);
			/* FAKEMATCH: a pin; cx * sz (2 references, life 19) and yaw[2] (5 references, life 95) have the same priority in
			 * local-alloc, which then gives $f19 to yaw[2], the one that is set first. */
			set_rows(m, register f32 cxsz __asm__("$f19"));
		}
		heading = kept(turn(heading, m, acc));
	}
	return FastArcTan(vec_x(heading), vec_y(heading));
}
