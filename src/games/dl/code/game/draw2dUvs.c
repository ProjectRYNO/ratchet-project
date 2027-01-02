// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf9
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/quad_points_plane_coords.c and include/vu0.h.
 * Uses ProjectRYNO types, vector helpers and boot symbol registration.
 * See drawCamera.LICENSE for the full terms.
 */
#include "common.h"
#include "game_section.h"
#include "types.h"
#include "game_vu0.h"

typedef union mapRow {
	/* 0x00 */ s128 v;
	/* 0x00 */ float f[4];
} mapRow_t;

typedef struct mapPoint {
	/* 0x00 */ float x;
	/* 0x04 */ float y;
} mapPoint_t;

static inline s128 rotateRow(s128 v)
{
	s128 r;
	VU0_OP("vmr32.xyzw %0, %1" : "=j"(r) : "j"(v));
	return r;
}

static inline void identity(mapRow_t *rows)
{
	s128 z, y, x;
	VU0_OP("vmr32.xyzw %0, vf0" : "=j"(z));
	y = rotateRow(z);
	x = rotateRow(y);
	rows[0].v = x;
	rows[1].v = y;
	rows[2].v = z;
}

static inline s128 sub(s128 a, s128 b)
{
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline float laneX(s128 v)
{
	float r;
	MMI_OP("mtc1 %1, %0" : "=f"(r) : "r"(v));
	return r;
}

static inline float laneY(s128 v)
{
	float r;
	s128 y;
	MMI_OP("prot3w %1, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(y) : "r"(v));
	return r;
}

static inline s128 applyPoint(s128 v, const s128 *m)
{
	s128 out;
	int acc;
	VU0_OP("vmove.w %0, vf0" : "=j"(out));
	VU0_OP("vmulax.xyz ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	VU0_OP("vmadday.xyz ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	VU0_OP("vmaddz.xyz %0, %2, %3z" : "=j"(out) : "l"(acc), "j"(m[2]), "j"(v), "0"(out));
	return out;
}

#define turn(v, a, b, c, acc) ({ \
	s128 r_; \
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(a), "j"(v)); \
	VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(b), "j"(v)); \
	VU0_OP("vmaddz.xyzw %0, %2, %3z" : "=j"(r_) : "l"(acc), "j"(c), "j"(v)); \
	r_; })

GAME_SECTION(CalcMapUvs) void CalcMapUvs(const s128 *m, const s128 *s, mapPoint_t *suv)
{
	mapRow_t move[3], solve[3], full[3];
	s128 origin, a, b;
	s32 acc;
	float scale;
	int i;

	/* Translate the quad to the first corner, then invert the two edge vectors. */
	identity(solve);
	identity(move);
	origin = m[0];
	a = sub(m[1], origin);
	move[2].v = vecNeg3Free(origin);
	b = sub(m[2], origin);
	scale = 1.0f / (laneX(a) * laneY(b) - laneY(a) * laneX(b));
	solve[0].f[0] = laneY(b) * scale;
	solve[0].f[1] = -laneY(a) * scale;
	solve[1].f[0] = -laneX(b) * scale;
	solve[1].f[1] = laneX(a) * scale;
	full[0].v = turn(move[0].v, solve[0].v, solve[1].v, solve[2].v, acc);
	full[1].v = turn(move[1].v, solve[0].v, solve[1].v, solve[2].v, acc);
	full[2].v = turn(move[2].v, solve[0].v, solve[1].v, solve[2].v, acc);
	for (i = 0; i < 4; ++i) {
		s128 out = applyPoint(s[i], (s128 *)full);
		suv[i].x = laneX(out);
		suv[i].y = laneY(out);
	}
}
