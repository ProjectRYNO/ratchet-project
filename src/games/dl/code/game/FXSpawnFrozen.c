// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf10
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/moby_draw_sparkles.c and include/vu0.h.
 * ProjectRYNO types, symbols, vector helpers and boot section layout.
 * License text: drawCamera.LICENSE.
 */
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"

static inline s128 vu0_set_w(s128 v, s128 other)
{
	VU0_OP("vmove.w %0, %1" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vu0_upper(u64 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, $0" : "=r"(v) : "r"(zw));
	return v;
}

static inline s128 vu0_w_const(u16 high)
{
	u64 zw;
	u32 bits;
	__asm__("lui %0, %2\n\tdsll32 %1, %0, 0"
			: "=r"(bits), "=r"(zw) : "i"((u32)high));
	return vu0_upper(zw);
}

static inline s32 vu0_root2_word(void)
{
	s32 word;

	__asm__("lui %0, 0x3fb5" : "=r"(word));
	__asm__("ori %0, %0, 0x4f3" : "+r"(word));
	return word;
}

static inline s128 vu0_scale(s128 a, s128 b)
{
	s128 result;
	VU0_OP("vmulx.xyzw %0, %1, %2x" : "=j"(result) : "j"(a), "j"(b));
	return result;
}

static inline s32 vu0_low_word(s128 v)
{
	s32 word;
	__asm__("qmfc2.ni %0, %1" : "=r"(word) : "j"(v));
	return word;
}

#define vu0_resize_test(length, sum, state) \
	__extension__({ \
		s128 scale_; \
		s32 word_; \
		__asm__("mfc1 %0, %1" : "=r"(word_) : "f"(length)); \
		__asm__("qmtc2 %1, %0" : "=j"(scale_) : "r"(word_)); \
		VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale_), "j"(sum)); \
		vu0_low_word(sum); \
	})

#define vu0_resize_product(out, r, state) \
	{ \
		VU0_OP("vwaitq" : : ); \
		VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(state) : "0"(r), "h"(state)); \
	}

static inline s128 vu0_clear_xyz(s128 v)
{
	VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(v));
	return v;
}

#define vu0_spin_acc(v, q, acc) \
	__extension__({ \
		s128 v_ = (v), q_ = (q), t_; \
		VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q_), "j"(v_)); \
		VU0_OP("vmaddaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v_), "j"(q_)); \
		VU0_OP("vopmsub.xyz %0, %1, %2" : "=j"(t_) : "j"(v_), "j"(q_), "l"(acc));\
		VU0_OP("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q_), "j"(t_)); \
		VU0_OP("vmaddaw.xyz ACC, %1, vf0w" : "+l"(acc) : "j"(v_)); \
		VU0_OP("vopmsub.xyz %0, %1, %2" : "+j"(v_) : "j"(t_), "j"(q_), "l"(acc));\
		v_; \
	})

#define vu0_turn4_row(v, x, y, z, w, acc) \
	__extension__({ \
		s128 r_; \
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v)); \
		VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); \
		VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v)); \
		VU0_OP("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(v)); \
		r_; \
	})

#define vu0_c60_apart(angle, vf15) \
	__extension__({ \
		s128 word_; \
		s128 lanes_; \
		__asm__("mfc1 %0, %1" : "=r"(word_) : "f"(angle)); \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(word_) : "vf15"); \
		VU0_OP("vcallms 0xc60\n\tqmfc2.i %0, $vf15" \
				: "=r"(lanes_) : "h"(vf15) : "vf15", "lo"); \
		lanes_; \
	})

static inline s128 vu0_sub_y_w(s128 v, s128 a, s128 b)
{
	VU0_OP("vsuby.w %0, %1, %2y" : "+j"(v) : "j"(a), "j"(b));
	return v;
}

static inline s128 vu0_clear(void)
{
	s128 result;
	VU0_OP("vsub.xyzw %0, vf0, vf0" : "=j"(result));
	return result;
}

static inline s128 vu0_axis_quat(s128 axis, f32 half)
{
	s32 vf15;
	s128 quat, lanes;

	lanes = vu0_c60_apart(half, vf15);
	VU0_OP("vmulx.xyz %0, %1, %2x" : "=j"(quat) : "j"(axis), "j"(lanes));
	return vu0_sub_y_w(quat, vu0_clear(), lanes);
}

static inline s128 vu0_scale_xyz(s128 v, s128 scale)
{
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
}

#define vu0_sum_acc(v, weight, acc) \
	__extension__({ \
		s128 sum_, v_ = (v), weight_ = (weight); \
		VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_)); \
		VU0_OP("vmaddz.x %0, %1, %2z" \
				: "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc)); \
		sum_; \
	})

static inline s128 vu0_mul(s128 a, s128 b)
{
	s128 product;
	VU0_OP("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}

static inline s128 vu0_ones(void)
{
	s128 v;
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(v));
	return v;
}

static inline s128 vu0_add_xyz(s128 a, s128 b)
{
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

typedef union frozenSphere {
	/* 0x00 */ s128 q;
	/* 0x00 */ f32 f[4];
} frozenSphere_t;

typedef struct frozenMoby {
	/* 0x00 */ s128 sphere;
} frozenMoby_t;

typedef struct frozenStrip {
	/* 0x00 */ s32 *colors;
	/* 0x04 */ void *texcoords;
} frozenStrip_t;

extern s32 worldUpdateTime;
extern s128 *FXReg;
extern frozenStrip_t D_221274;
extern s128 cameraAxes[3] __asm__("D_229BE0");
extern s128 D_3CFFF0[];
extern u8 D_3D0030[];

extern void srand(s32);
extern s32 MB_GetRandomShadowSurfacePoints(frozenMoby_t *, s128 *, s32, s32);
extern void SetTexture(void *, s32);
extern void SetBlendMode(void *, s32, s32, s32);
extern void FastMemCopy(void *, const void *, u32);
extern void DrawQuad___dupe3(void *, s32);
extern f32 MB_randRange(f32, f32);
extern f32 MB_randRot(void);

/* An entry of a table of texture coordinates. */
static inline const u8 *entry(const u8 *table, s32 index)
{
	return table + index * 0x20;
}

/* The four rows of a matrix: three axes and a place, which becomes a point (w = 1). */
static inline void set_rows(s128 *m, s128 x, s128 y, s128 z, s128 place)
{
	place = vu0_set_w(place, vu0_w_const(0x3f80));
	m[0] = x;
	m[1] = y;
	m[2] = z;
	m[3] = place;
}

/* v times the square root of 2; the word stays in its register over a loop. */
static inline s128 scale_root2(s128 v)
{
	s32 word = vu0_root2_word();
	s128 x;

	__asm__("qmtc2 %1, %0" : "=j"(x) : "r"(word));
	x = vu0_scale(v, x);
	return x;
}

/* A vector scaled to a length; sum is its squared length. */
static inline s128 resized(s128 v, f32 length, s128 sum)
{
	s128 out, r = v;
	s128 saved[2];
	s32 q, bits;

	saved[0] = sum;
	bits = vu0_resize_test(length, sum, q);
	if (bits) {
		vu0_resize_product(out, r, q);
	} else {
		out = vu0_clear_xyz(v);
	}
	return out;
}

/* v turned by a unit quaternion; acc is the accumulator of the caller. */
#define TURN(v, quat, acc) \
	vu0_spin_acc(v, scale_root2(quat), acc)

/* A corner of a sheet of one by one. */
static inline s128 corner(s32 index)
{
	return D_3CFFF0[index];
}

/* A corner turned by the four rows of a sheet. */
static inline void turn(s128 *out, s128 v, s128 first, const s128 *rows)
{
	s128 turned[1];
	s32 acc;

	turned[0] = vu0_turn4_row(v, first, rows[1], rows[2], rows[3], acc);
	*out = turned[0];
}

/* Draws a spark in the plane of the screen at a place, turned by an angle. */
static inline void draw_spark(const s128 *at, f32 size, f32 depth, f32 angle)
{
	s128 x = cameraAxes[0];
	s128 y = cameraAxes[1];
	s128 z = cameraAxes[2];
	s128 quat = vu0_axis_quat(x, angle * 0.5f);
	s128 base, front, side, up;
	s128 m[4];
	s128 *rows;
	s32 acc, i;

	front = TURN(x, quat, acc);
	side = TURN(y, quat, acc);
	up = TURN(z, quat, acc);
	side = vu0_scale_xyz(side, wordsFromFloat(size));
	up = vu0_scale_xyz(up, wordsFromFloat(size));
	rows = m;
	base = resized(front, depth, vu0_sum_acc(vu0_mul(front, front), vu0_ones(), acc));
	base = vu0_add_xyz(base, *at);
	set_rows(rows, front, side, up, base);
	for (i = 0; i < 4; i++) {
		const s128 *row = m;

		turn(&FXReg[i], corner(i), row[0], row);
	}
	DrawQuad___dupe3(&FXReg, 1);
}

/* Retail saves the three scalar root-two registers as quadwords. SN GCC ignores
 * the first register_precision attribute, so repeat the $s3 declaration. */
void FXS_DrawFrozen(frozenMoby_t *moby)
	__attribute__((register_precision(s3, 128)))
	__attribute__((register_precision(s3, 128)))
	__attribute__((register_precision(s4, 128)))
	__attribute__((register_precision(s5, 128)));

/* Draws the flickering lights of an object at points in its volume; their number follows the volume of its bounding
 * sphere, and the points stay the same from frame to frame. The empty loop is the one the disc has over the array of points. */
GAME_SECTION(FXS_DrawFrozen) void FXS_DrawFrozen(frozenMoby_t *moby)
{
	frozenSphere_t sphere;
	s128 points[32];
	f32 radius;
	s32 count;
	s32 i, k;

	sphere.q = moby->sphere;
	radius = sphere.f[3] * 0.0009765625f;
	count = radius * 4.18878f * radius * radius * 0.3f;
	if (count > 32) {
		count = 32;
	}
	if (count < 1) {
		count = 1;
	}
	srand((s32)moby);
	for (k = 31; k != -1; k--) {
	}
	if (MB_GetRandomShadowSurfacePoints(moby, points, count, -1)) {
		SetTexture(&FXReg, 0x3c);
		SetBlendMode(&FXReg, 2, 1, 1);
		D_221274.colors[0] = 0x30ffb0b0;
		D_221274.colors[1] = 0x30ffb0b0;
		D_221274.colors[2] = 0x30ffb0b0;
		D_221274.colors[3] = 0x30ffb0b0;
		FastMemCopy(D_221274.texcoords, entry(D_3D0030, 3), 0x20);
		for (i = 0; i < count; i++) {
			f32 size = MB_randRange(0.2f, 0.3f);

			draw_spark(&points[i], size, -0.1f, MB_randRot());
		}
	}
	srand(worldUpdateTime);
}
