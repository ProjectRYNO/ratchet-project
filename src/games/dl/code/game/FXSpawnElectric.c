// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/moby_emit_drifting_volume_particles.c and include/vu0.h.
 * ProjectRYNO types, symbols, vector helpers and boot section layout.
 * License text: drawCamera.LICENSE.
 */
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"

static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline f32 vec_w(s128 v)
{
	s128 upper;
	s128 bits;
	f32 w;

	__asm__("pcpyud %1, %3, %3\n\t"
			"prot3w %2, %1\n\t"
			"mtc1 %2, %0"
			: "=f"(w), "=&r"(upper), "=&r"(bits) : "r"(v));
	return w;
}

static inline s128 vu0_lerp_xyz(s128 a, s128 b, s128 t)
{
	s32 acc;
	VU0_OP("vaddax.xyz ACC, %1, vf0x" : "=l"(acc) : "j"(a));
	VU0_OP("vmsubax.xyz ACC, %2, %3x" : "=l"(acc) : "0"(acc), "j"(a), "j"(t));
	VU0_OP("vmaddx.xyz %0, %2, %3x" : "+j"(a) : "l"(acc), "j"(b), "j"(t));
	return a;
}

#define vu0_xy_mixed(x, y) \
	__extension__({ \
		s128 pair_; \
		s32 a_, b_; \
		__asm__("pextlw %2, %4, %3" \
				: "=r"(a_), "=r"(b_), "=r"(pair_) : "r#iFm"(x), "r#iFm"(y)); \
		pair_; \
	})

static inline s128 vu0_z_float_q(f32 z)
{
	s128 pair;
	s32 a;
	__asm__("pextlw %1, $0, %2" : "=r"(a), "=r"(pair) : "r"(z));
	return pair;
}

#define vu0_add_z_lit(v, value) __extension__({ \
	s128 v_ = (v), x_; \
	__asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value))); \
	VU0_OP("vaddx.z %0, %0, %1x" : "+j"(v_) : "j"(x_)); \
	v_; })

/* A ball, or with a radius at the second point the space between two points. */
typedef struct sparkVolume {
	/* 0x00 */ s128 from;
	/* 0x10 */ s128 to;
} sparkVolume_t;

typedef struct sparkPart {
	/* 0x00 */ u8 header[2];
	/* 0x02 */ u8 tex;
	/* 0x03 */ u8 gs_alpha;
} sparkPart_t;

extern u8 *PartClassTexs[150];
extern s32 MU[2] __asm__("D_222010");

extern s32 GetMobyShadowVolumes(void *, s32);
extern s32 MB_rand(s32);
extern s32 MB_randRangeInt(s32, s32);
extern f32 MB_randRange(f32, f32);
extern f32 MB_randRot(void);
extern void MB_randSphere(s128 *, f32, f32);
extern s32 MB_randPrimPoints(void *, s32, void *, s32, f32);
extern sparkPart_t *SpawnPart_127(s128 *, s128 *, s32, s32, u32, u32, f32, f32, f32, s32);
extern s128 GetVectorSphere(void *, f32, f32, f32);

/* The vector with w = 1. */
static inline s128 with_w_one(s128 v)
{
	VU0_OP("vmove.w %0, vf0" : "+j"(v));
	return v;
}

/* Sets w of a point to 1. */
static inline void set_w_one(s128 *v)
{
	*v = with_w_one(*v);
}

/* A vector moved by another. */
static inline s128 moved(s128 v, const s128 *offset)
{
	return vu0_add_xyz(v, *offset);
}

/* A random direction with a length. */
static inline s128 direction(f32 length)
{
	f32 yaw = MB_randRot();
	f32 pitch = MB_randRot();

	return GetVectorSphere(MU, length, yaw, pitch);
}

/* A particle of the spray, with one of four textures. */
static inline void emit(s128 pos, s128 speed, s32 life, s32 delay, u32 color, u32 fade, f32 size, f32 end, f32 turn,
							s32 texture) {
	sparkPart_t *particle = SpawnPart_127(&pos, &speed, life, delay, color, fade, size, end, turn, texture);

	if (particle != 0) {
		particle->gs_alpha = 0x48;
		particle->tex = PartClassTexs[0x68][texture];
	}
}

/* Lets particles out of a moby's volumes, one from each, or else from up to eight points inside it; each only by a
 * chance, with a small speed of its own on top of the one given. */
GAME_SECTION(ShadowVolume_Electric) void ShadowVolume_Electric(void *self, void *moby, s128 drift, s32 mask, s32 color, s32 low, s32 high, f32 chance)
{
	s128 points[8];
	s128 speed;
	s128 pos;
	s32 count = GetMobyShadowVolumes(moby, 0);

	if (count != 0) {
		sparkVolume_t *volume = (sparkVolume_t *)0x70000000;
		s32 i;

		for (i = 0; i < count; i++, volume++) {
			if (chance >= 1.0f || MB_randRange(0.0f, 1.0f) < chance) {
				if (vec_w(volume->to) == 0.0f) {
					s128 offset;

					pos = volume->from;
					set_w_one(&pos);
					MB_randSphere(&offset, 0.0f, vec_w(volume->from));
					pos = vu0_add_xyz(pos, offset);
				} else {
					s128 to = with_w_one(volume->to);
					s128 from = volume->from;
					f32 x, y, z, spread, t;

					t = MB_randRange(0.0f, 1.0f);
					spread = ((f32 *)&volume->from)[3] * 0.4f;
					pos = vu0_lerp_xyz(with_w_one(from), to, wordsFromFloat(t));
					x = MB_randRange(-spread, spread);
					y = MB_randRange(-spread, spread);
					z = MB_randRange(-spread, spread);
					pos = vu0_add_xyz(pos, WORDS_JOIN_XY_ZW(vu0_xy_mixed(x, y), vu0_z_float_q(z)));
				}
				speed = moved(direction(0.0066666673f), &drift);
				speed = vu0_add_z_lit(speed, 0.0066666673f);
				emit(pos, speed, MB_randRangeInt(low, high), MB_rand(10), (color & 0xffffff) | 0x7f000000, color & 0xffffff,
					 63000.00390625f, 105000.0f, 0.0f, MB_rand(4));
			}
		}
	} else {
		s32 k;
		s32 i;

		for (k = 7; k != -1; k--) {
		}
		count = MB_randPrimPoints(moby, 8, points, mask, 6.0f);
		if (count != 0) {
			for (i = 0; i < count; i++) {
				if (chance >= 1.0f || MB_randRange(0.0f, 1.0f) < chance) {
					speed = moved(direction(0.0066666673f), &drift);
					speed = vu0_add_z_lit(speed, 0.0066666673f);
					emit(points[i], speed, MB_randRangeInt(low, high), MB_rand(10), (color & 0xffffff) | 0x7f000000, color & 0xffffff,
					 42000.0f, 84000.0f, 0.0f, MB_rand(4));
				}
			}
		}
	}
}
