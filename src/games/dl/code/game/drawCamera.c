// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf14
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC's rac4-decomp by the ProjectRYNO contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/camera/camera_build_view_matrices.c, include/vu0.h and include/vu0_fixed.h.
 * Changes include ProjectRYNO types, helper reuse, symbol binding and boot section layout.
 */
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"

register s128 vfUnit __asm__("vf0");
static inline s128 cameraUpper(u64 zw)
{
	s128 v;
	MMI_OP("pcpyld %0, %1, $0" : "=r"(v) : "r"(zw));
	return v;
}

static inline f32 cameraRegW(s128 v)
{
	s128 upper;
	s128 bits;
	f32 w;

	MMI_OP("pcpyud %1, %3, %3\n\t"
			"prot3w %2, %1\n\t"
			"mtc1 %2, %0"
			: "=f"(w), "=&r"(upper), "=&r"(bits) : "r"(v));
	return w;
}

static inline s128 cameraAddXYZ(s128 a, s128 b)
{
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}

static inline s128 cameraCrossXYZ(s128 old, s128 a, s128 b)
{
	s128 r;
	s32 acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(old));
	return r;
}

static inline f32 cameraLoadW(s128 v)
{
	f32 r;
	s128 a, b;

	__asm__("lwc1 %0, 12+%3" : "=f"(r), "=r"(a), "=r"(b) : "mr"(v));
	return r;
}

#define cameraLoadX(value) \
	__extension__({ \
		s128 x_; \
		__asm__("lw %0, %1" : "=r"(x_) : "m"(value)); \
		x_; \
	})

#define cameraScaleHere(v, scale) \
	__extension__({ \
		s128 v_ = (v); \
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v_) : "j"(scale)); \
		v_; \
	})

#define cameraScaleLit(v, value) __extension__({ \
	s128 v_ = (v), x_; \
	__asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value))); \
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v_) : "j"(x_)); \
	v_; })

static inline s128 cameraScaleXYZ(s128 v, s128 scale)
{
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
}

static inline s128 cameraSetW(s128 v, s128 other)
{
	VU0_OP("vmove.w %0, %1" : "+j"(v) : "j"(other));
	return v;
}

static inline void cameraStoreUnit(s128 *p)
{
	*p = vfUnit;
}

#define cameraTurnRow(v, x, y, z, w, acc) \
	__extension__({ \
		s128 r_; \
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v)); \
		VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); \
		VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v)); \
		VU0_OP("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(v)); \
		r_; \
	})

static inline s128 cameraWConst(u16 high)
{
	u64 zw;
	u32 bits;
	__asm__("lui %0, %2\n\tdsll32 %1, %0, 0"
			: "=r"(bits), "=r"(zw) : "i"((u32)high));
	return cameraUpper(zw);
}
/* C views of the fields used in CAMERA and ViewContext. */
typedef struct cameraMatrices {
	/* 0x000 */ s128 rMtx[4];
	/* 0x040 */ s128 fMtx[4];
	/* 0x080 */ s128 nfMtx[4];
	/* 0x0c0 */ s128 hMtx[4];
	/* 0x100 */ s128 hsMtx[4];
	/* 0x140 */ s128 position;
	/* 0x150 */ s128 reserved;
	/* 0x160 */ s128 axes[3];
} cameraMatrices_t;

typedef struct cameraParams {
	/* 0x000 */ u8 reserved[0xc0];
	/* 0x0c0 */ s128 fMtx[4];
	/* 0x100 */ s128 nfMtx[4];
	/* 0x140 */ s128 hMtx[4];
	/* 0x180 */ u8 reserved180[0x20];
	/* 0x1a0 */ s128 hvdf;
	/* 0x1b0 */ u8 reserved1b0[0x10];
	/* 0x1c0 */ f32 guardX;
	/* 0x1c4 */ f32 guardY;
} cameraParams_t;

typedef struct cameraAxis {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
	/* 0x08 */ f32 z;
	/* 0x0c */ f32 w;
} cameraAxis_t;

extern u8 CheatsActivated[8];
extern cameraMatrices_t CameraState __asm__("D_229A80");
extern cameraParams_t VC;
extern s128 FastFrustum[8];
extern void SetupUVMatrix(void);

/* The product of two matrices: the four rows of a turned by b. */
#define TRANSFORM(out, a, b) \
	{ \
		s128 *to = out; \
		const s128 *from = a, *by = b; \
		s128 x, y, z, w, r0, r1, r2, r3; \
 \
		x = by[0]; y = by[1]; z = by[2]; w = by[3]; \
		r0 = from[0]; r1 = from[1]; r2 = from[2]; r3 = from[3]; \
		to[0] = cameraTurnRow(r0, x, y, z, w, acc); \
		to[1] = cameraTurnRow(r1, x, y, z, w, acc); \
		to[2] = cameraTurnRow(r2, x, y, z, w, acc); \
		to[3] = cameraTurnRow(r3, x, y, z, w, acc); \
	}

/* Makes the second axis from the other two. */
static inline void crossAxes(s128 *axes)
{
	s128 x = axes[0], z = axes[2];

	axes[1] = cameraCrossXYZ(z, x, z);
}

/* Copies three axes. */
static inline void copyAxes(s128 *to, const s128 *from)
{
	to[0] = from[0];
	to[1] = from[1];
	to[2] = from[2];
}

#define moveRow(row, offset) cameraAddXYZ(row, cameraScaleHere(*(offset), wordsFromFloat(cameraRegW(row))))
#define moveLane(row, offset) cameraAddXYZ(row, cameraScaleHere(*(offset), wordsFromFloat(cameraLoadW(row))))

/* A projection with its first two rows scaled. */
static inline void scaleRows(s128 *to, const s128 *from, const cameraParams_t *view)
{
	to[0] = cameraScaleXYZ(from[0], cameraLoadX(view->guardX));
	to[1] = cameraScaleXYZ(from[1], cameraLoadX(view->guardY));
	to[2] = from[2];
	to[3] = from[3];
}

/* Rebuilds the renderer's view matrices from the camera's position and axes. */
GAME_SECTION(ComposeCameraMatrix) void ComposeCameraMatrix(void)
{
	cameraAxis_t axes[3];
	/* Keep the unnegated axis in $f0 and both negated components in $f1 and $f2. */
	register f32 side __asm__("$f0");
	s32 acc;

	if (CheatsActivated[1] != 0) {
		crossAxes(CameraState.axes);
	}
	copyAxes((s128 *)axes, CameraState.axes);
	CameraState.rMtx[0] = WORDS_JOIN_XY_ZW(floatsJoinXy(-axes[1].x, -axes[2].x), FLOATS_LOAD_PAIR(axes[0].x, 0.0f));
	{
		f32 up = axes[2].y;

		/* Schedule this load before the next row without emitting an instruction. */
		__asm__("" : "=f"(up) : "0"(up));
		side = axes[0].y;
		CameraState.rMtx[1] = WORDS_JOIN_XY_ZW(floatsJoinXy(-axes[1].y, -up), floatsJoinZ0(side));
	}
	/* SN GCC schedules both stores and removes the duplicate after reload. */
	cameraStoreUnit(&CameraState.rMtx[3]);
	side = axes[0].z;
	CameraState.rMtx[2] = WORDS_JOIN_XY_ZW(floatsJoinXy(-axes[1].z, -axes[2].z), floatsJoinZ0(side));
	cameraStoreUnit(&CameraState.rMtx[3]);
	TRANSFORM(CameraState.fMtx, CameraState.rMtx, VC.fMtx);
	{
		s128 *to = CameraState.nfMtx;
		const s128 *offset = &VC.hvdf;
		const s128 *from = CameraState.rMtx, *by = VC.nfMtx;
		s128 x, y, z, w, r0, r1, r2, r3;

		x = by[0]; y = by[1]; z = by[2]; w = by[3];
		r0 = from[0]; r1 = from[1]; r2 = from[2]; r3 = from[3];
		r0 = cameraTurnRow(r0, x, y, z, w, acc);
		r1 = cameraTurnRow(r1, x, y, z, w, acc);
		r2 = cameraTurnRow(r2, x, y, z, w, acc);
		r3 = cameraTurnRow(r3, x, y, z, w, acc);
		to[0] = r0;
		to[1] = r1;
		to[2] = r2;
		to[3] = r3;
		r0 = moveLane(r0, offset);
		r1 = moveLane(r1, offset);
		r2 = moveRow(r2, offset);
		r3 = moveRow(r3, offset);
		to[0] = r0;
		to[1] = r1;
		to[2] = r2;
		to[3] = r3;
	}
	TRANSFORM(CameraState.hMtx, CameraState.rMtx, VC.hMtx);
	scaleRows(CameraState.hsMtx, VC.hMtx, &VC);
	TRANSFORM(CameraState.hsMtx, CameraState.rMtx, CameraState.hsMtx);
	FastFrustum[0] = CameraState.rMtx[0];
	FastFrustum[1] = CameraState.rMtx[1];
	FastFrustum[2] = CameraState.rMtx[2];
	FastFrustum[3] = cameraSetW(cameraScaleLit(CameraState.position, 1024.0f), cameraWConst(0x4480));
	SetupUVMatrix();
}
