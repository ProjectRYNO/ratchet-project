// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6
#include "common.h"
#include "game_section.h"
#include "game_vu0.h"

/* Forward declarations for the C++ tags used by the shared game headers. */
typedef struct vec4 vec4;
typedef struct vec4f vec4f;
typedef struct mtx4 mtx4;
typedef struct mtx3 mtx3;
typedef struct BSphere BSphere;
typedef struct SceneMonitor SceneMonitor;
typedef struct SceneDef SceneDef;
typedef struct MobyInstance MobyInstance;
typedef struct MobyClass MobyClass;
typedef struct MobySeq MobySeq;
typedef struct MobyAnimLayer MobyAnimLayer;
typedef struct Manipulator Manipulator;
typedef struct FlashVars FlashVars;
typedef struct IssuedCommand IssuedCommand;
typedef struct Area Area;
typedef struct Sphere Sphere;
typedef struct Cylinder Cylinder;
typedef struct M639_paramInit M639_paramInit;
#include "mobyutil.h"

/* ChunkVars in chunk.cpp. */
typedef struct chunkVars {
	/* 0x00 */ s128 vel;
	/* 0x10 */ s128 rotQuat;
	/* 0x20 */ s128 CM;
	/* 0x30 */ s128 *vertList;
	/* 0x34 */ s16 timer;
	/* 0x36 */ s16 bangle_num;
	/* 0x38 */ float bounceDamp;
	/* 0x3c */ float bounceDrag;
	/* 0x40 */ float spinDamp;
	/* 0x44 */ float spinDrag;
	/* 0x48 */ float gravity;
	/* 0x4c */ float rotGravity;
	/* 0x50 */ s32 rgb;
	/* 0x54 */ moby *pIgnore;
	/* 0x58 */ u8 numVerts;
	/* 0x59 */ u8 pivots[3];
	/* 0x5c */ u8 numPivots;
	/* 0x5d */ u8 chunkType;
	/* 0x5e */ s8 sound;
	/* 0x5f */ u8 numJoints;
	/* 0x60 */ s32 flags;
	/* 0x64 */ s32 ipad[3];
} chunkVars_t;

s128 MB_FindGravity(vec4 pos, s32 up);
void CS_AddRotationVel(moby *pMoby, s128 *rotQuat, vec4 *rotVel);
void CS_RemoveRotationAroundAxis(moby *pMoby, s128 *rotQuat, s128 *axis);

/* The game math inlines are C++ only. */
static inline s128 vecSub3Free(s128 v, s128 other)
{
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vecOneFree(void)
{
	s128 one;
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
	return one;
}

static inline s128 vecZero3Free(void)
{
	s128 zero;
	VU0_OP("vsub.xyz %0, vf0, vf0" : "=j"(zero));
	return zero;
}

static inline s32 vecBitsFree(s128 v)
{
	s32 bits;
	VU0_OP("qmfc2.ni %0, %1" : "=r"(bits) : "j"(v));
	return bits;
}

static inline void qWait(void)
{
	VU0_ASM("vwaitq" : : );
}


#define pivotTurn(input, matrix, accumulator) ({ \
	s128 pivotInput_ = (input); \
	const s128 *pivotMatrix_ = (matrix); \
	s128 pivotResult_; \
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(accumulator) : "j"(pivotMatrix_[0]), "j"(pivotInput_)); \
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+l"(accumulator) : "j"(pivotMatrix_[1]), "j"(pivotInput_)); \
	VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+l"(accumulator) : "j"(pivotMatrix_[2]), "j"(pivotInput_)); \
	VU0_OP("vmaddw.xyzw %0, vf0, %2w" : "=&j"(pivotResult_) : "l"(accumulator), "j"(pivotInput_)); \
	pivotResult_; \
})

static inline s128 pivotDirection(s128 dir, const s128 *m)
{
	s32 acc;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(dir));
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+l"(acc) : "j"(m[1]), "j"(dir));
	VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+l"(acc) : "j"(m[2]), "j"(dir));
	VU0_OP("vmaddw.xyzw %0, vf0, %0w" : "+j"(dir) : "l"(acc));
	return dir;
}

static inline s128 pivotLengthSq(s128 v, s128 ones)
{
	s128 square, sum;
	s32 acc;
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(square) : "j"(v));
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(square));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(ones), "j"(square), "l"(acc));
	return sum;
}

static inline void pivotNormalize(s128 *dir)
{
	s128 saved[2];
	s128 sum = pivotLengthSq(*dir, vecOneFree());
	s32 q;
	saved[0] = sum;
	VU0_OP("vrsqrt Q, vf0w, %1x" : "=h"(q) : "j"(sum));
	if (vecBitsFree(sum)) {
		s128 v;
		qWait();
		v = *(volatile s128 *)dir;
		VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(v), "=h"(q) : "1"(q));
		*dir = v;
	} else {
		*dir = saved[1] = vecZero3Free();
	}
}

static inline s128 pivotUnit(s128 dir)
{
	pivotNormalize(&dir);
	return dir;
}

static inline s128 pivotRate(const s128 *axis, float rate)
{
	s128 ones = vecOneFree();
	s128 saved[1];
	s128 v;
	s128 scale;
	s32 word;
	s128 r;
	s128 sum;
	s32 q;
	v = *axis;
	FLOAT_BITS_REG(word, rate);
	VU0_OP("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
	r = v;
	sum = pivotLengthSq(r, ones);
	VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(sum)) {
		VU0_ASM("vwaitq" : : "h"(q));
		VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(r), "=h"(q) : "0"(v));
	} else {
		VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(r));
	}
	return r;
}

#define pivotRow(v, rows, accumulator) ({ \
	s128 pivotRowInput_ = (v); \
	s128 pivotRowResult_; \
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(accumulator) : "j"((rows)[0]), "j"(pivotRowInput_)); \
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+l"(accumulator) : "j"((rows)[1]), "j"(pivotRowInput_)); \
	VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(pivotRowResult_) : "j"((rows)[2]), "j"(pivotRowInput_), "l"(accumulator)); \
	pivotRowResult_; \
})

static inline void pivotCross(s128 *out, const s128 *a, const s128 *b)
{
	s32 acc;
	s128 normal;
	s128 x = *a, y = *b;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(x), "j"(y));

	VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(normal) : "l"(acc), "j"(y), "j"(x), "0"(y));
	*out = normal;
}

GAME_SECTION(CS_MovePivot) void CS_MovePivot(moby *pMoby)
{
	chunkVars_t *pVar = (chunkVars_t *)pMoby->pVar;
	s128 pivot, oldOffset, newOffset, grav;
	s128 dir;
	vec4 rotVel, pivotAxis;
	s32 acc;

	/* Two contacts constrain rotation to the line joining them. */
	if (pVar->numPivots >= 2) {
		u32 matrix;
		s128 from;
		s128 half;
		register s32 bits __asm__("$2");
		register s128 *verts __asm__("$4");
		s128 a;
		register s128 b __asm__("vf2");
		bits = 0x3f000000;
		VU0_OP("qmtc2.ni %1, %0" : "=j"(half) : "r"(bits));
		verts = ((volatile chunkVars_t *)pVar)->vertList;
		b = verts[pVar->pivots[1]];
		a = verts[((volatile chunkVars_t *)pVar)->pivots[0]];
		from = a;
		VU0_OP("vaddax.xyz ACC, %1, vf0x" : "=l"(acc) : "j"(a));
		VU0_OP("vmsubax.xyz ACC, %1, %2x" : "+l"(acc) : "j"(a), "j"(half));
		VU0_OP("vmaddx.xyz %0, %2, %3x" : "+j"(from) : "l"(acc), "j"(b), "j"(half));
		pivot = from;
		pivotAxis.v = vecSub3Free(a, b);
		matrix = (u32)&pMoby->rMtx;
		{
			s128 axis = pivotAxis.v, rotated;
			const s128 *m = (const s128 *)matrix;
			register s128 m2 __asm__("vf2");
			VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(axis));
			VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+l"(acc) : "j"(m[1]), "j"(axis) : "memory");
			m2 = m[2];
			VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+l"(acc) : "j"(m2), "j"(axis));
			VU0_OP("vmaddw.xyzw %0, vf0, %2w" : "=&j"(rotated) : "l"(acc), "j"(axis));
			pivotAxis.v = rotated;
		}
	} else {
		pivot = pVar->vertList[pVar->pivots[0]];
	}

	oldOffset = pivotTurn(pivot, (s128 *)&pMoby->rMtx, acc);
	grav = MB_FindGravity(pMoby->pos, 1);
	dir = vecSub3Free(pivot, pVar->CM);
	dir = pivotDirection(dir, (s128 *)&pMoby->rMtx);
	dir = pivotUnit(dir);
	pivotCross(&rotVel.v, &grav, &dir);
	rotVel.v = pivotRate(&rotVel.v, pVar->rotGravity);
	CS_AddRotationVel(pMoby, &pVar->rotQuat, &rotVel);
	if (pVar->numPivots >= 2)
		CS_RemoveRotationAroundAxis(pMoby, &pVar->rotQuat, &pivotAxis.v);
	{
		s128 *m = (s128 *)&pMoby->rMtx;
		s128 rows[3];
		register s128 input __asm__("vf15");
		s128 a, b, c;

		register s128 x __asm__("vf27");
		register s128 y __asm__("vf28");
		register s128 z __asm__("vf29");
		VU0_OP("vmove.xyzw %0, %1" : "=j"(input) : "j"(pVar->rotQuat));
		VU0_OP("vcallms %4\n\tvnop" : "=l"(acc), "=j"(x), "=j"(y), "=j"(z) : "i"(VU0_QUAT_TO_MATRIX), "j"(input));
		rows[0] = x;
		rows[1] = y;
		rows[2] = z;
		a = m[0];
		b = m[1];
		c = m[2];
		m[0] = pivotRow(a, rows, acc);
		m[1] = pivotRow(b, rows, acc);
		m[2] = pivotRow(c, rows, acc);
	}

	/* Translate by the change in offset to keep the pivot fixed in world space. */
	newOffset = pivotTurn(pivot, (s128 *)&pMoby->rMtx, acc);
	pMoby->pos.v = vecSub3Free(pMoby->pos.v, vecSub3Free(newOffset, oldOffset));
}
