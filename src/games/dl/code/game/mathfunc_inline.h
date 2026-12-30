#ifndef MATHFUNC_INLINE_H
#define MATHFUNC_INLINE_H

#include "game_vu0.h"

/*
 * Inline vector helpers. The retail source kept its own in mathfunc_inline.h, which is lost; the
 * prototype types only give vec4 method names (Sum3, SetZ, AddZ, MinX, ...). These follow that naming:
 * the digit is how many lanes are used, and a letter names the lane that changes.
 *
 * The compiler keeps the plain helpers in source order. The Free helpers may be rescheduled.
 */

/* v.xyz += other.xyz. */
static inline s128 vecAdd3(s128 v, s128 other)
{
	VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vecAdd3Free(s128 v, s128 other)
{
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(v) : "j"(other));
	return v;
}

/* v.xyz -= other.xyz. */
static inline s128 vecSub3(s128 v, s128 other)
{
	VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vecSub3Free(s128 v, s128 other)
{
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(other));
	return v;
}

/* v *= other, per lane. */
static inline s128 vecMul4(s128 v, s128 other)
{
	VU0_ASM("vmul.xyzw %0, %0, %1" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vecMul4Free(s128 v, s128 other)
{
	VU0_OP("vmul.xyzw %0, %0, %1" : "+j"(v) : "j"(other));
	return v;
}

/* v.xyz *= other.x. */
static inline s128 vecScale3(s128 v, s128 other)
{
	VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vecScale3Free(s128 v, s128 other)
{
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.x = other.x. */
static inline s128 vecSetX(s128 v, s128 other)
{
	VU0_ASM("vaddx.x %0, vf0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.x += other.x. */
static inline s128 vecAddX(s128 v, s128 other)
{
	VU0_ASM("vaddx.x %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.x *= other.x. */
static inline s128 vecMulXFree(s128 v, s128 other)
{
	VU0_OP("vmulx.x %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.x = min(v.x, other.x). */
static inline s128 vecMinX(s128 v, s128 other)
{
	VU0_ASM("vminix.x %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.x = max(v.x, other.x). */
static inline s128 vecMaxX(s128 v, s128 other)
{
	VU0_ASM("vmaxx.x %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vecMaxXFree(s128 v, s128 other)
{
	VU0_OP("vmaxx.x %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.y = other.x. */
static inline s128 vecSetY(s128 v, s128 other)
{
	VU0_ASM("vaddx.y %0, vf0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.y += other.x. */
static inline s128 vecAddYFree(s128 v, s128 other)
{
	VU0_OP("vaddx.y %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.y *= other.x. */
static inline s128 vecMulY(s128 v, s128 other)
{
	VU0_ASM("vmulx.y %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.y = min(v.y, other.x). */
static inline s128 vecMinYFree(s128 v, s128 other)
{
	VU0_OP("vminix.y %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.y = max(v.y, other.x). */
static inline s128 vecMaxY(s128 v, s128 other)
{
	VU0_ASM("vmaxx.y %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.z = other.x. */
static inline s128 vecSetZ(s128 v, s128 other)
{
	VU0_ASM("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vecSetZFree(s128 v, s128 other)
{
	VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.z += other.x. */
static inline s128 vecAddZ(s128 v, s128 other)
{
	VU0_ASM("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vecAddZFree(s128 v, s128 other)
{
	VU0_OP("vaddx.z %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.z -= other.x. */
static inline s128 vecSubZ(s128 v, s128 other)
{
	VU0_ASM("vsubx.z %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vecSubZFree(s128 v, s128 other)
{
	VU0_OP("vsubx.z %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.z *= other.x. */
static inline s128 vecMulZFree(s128 v, s128 other)
{
	VU0_OP("vmulx.z %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.z = min(v.z, other.x). */
static inline s128 vecMinZ(s128 v, s128 other)
{
	VU0_ASM("vminix.z %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vecMinZFree(s128 v, s128 other)
{
	VU0_OP("vminix.z %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.z = max(v.z, other.x). */
static inline s128 vecMaxZ(s128 v, s128 other)
{
	VU0_ASM("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* v.xy = other.xy. */
static inline s128 vecCopyXy(s128 v, s128 other)
{
	VU0_ASM("vmove.xy %0, %1" : "+j"(v) : "j"(other));
	return v;
}

/* v.z = other.z. */
static inline s128 vecCopyZ(s128 v, s128 other)
{
	VU0_ASM("vmove.z %0, %1" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vecCopyZFree(s128 v, s128 other)
{
	VU0_OP("vmove.z %0, %1" : "+j"(v) : "j"(other));
	return v;
}

/* v.zw = other.zw. */
static inline s128 vecCopyZwFree(s128 v, s128 other)
{
	VU0_OP("vmove.zw %0, %1" : "+j"(v) : "j"(other));
	return v;
}

/* v.w = other.w. */
static inline s128 vecCopyW(s128 v, s128 other)
{
	VU0_ASM("vmove.w %0, %1" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 vecCopyWFree(s128 v, s128 other)
{
	VU0_OP("vmove.w %0, %1" : "+j"(v) : "j"(other));
	return v;
}

/* v.xyz = 0. */
static inline s128 vecClear3Free(s128 v)
{
	VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(v));
	return v;
}

/* 0, 0, 0 with w undefined. */
static inline s128 vecZero3()
{
	s128 v;
	VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(v));
	return v;
}

static inline s128 vecZero3Free()
{
	s128 v;
	VU0_OP("vsub.xyz %0, vf0, vf0" : "=j"(v));
	return v;
}

/* 0, 0 with z and w undefined. */
static inline s128 vecZero2()
{
	s128 v;
	VU0_ASM("vsub.xy %0, vf0, vf0" : "=j"(v));
	return v;
}

/* 1, 1, 1, 1. */
static inline s128 vecOne()
{
	s128 v;
	VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(v));
	return v;
}

static inline s128 vecOneFree()
{
	s128 v;
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(v));
	return v;
}

/* v * v, per lane. */
static inline s128 vecSquare(s128 v)
{
	s128 res;
	VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(res) : "j"(v));
	return res;
}

static inline s128 vecSquareFree(s128 v)
{
	s128 res;
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(res) : "j"(v));
	return res;
}

/* v * v, per lane, in the same register. */
static inline s128 vecSquareSelf(s128 v)
{
	VU0_ASM("vmul.xyzw %0, %0, %0" : "+j"(v));
	return v;
}

static inline s128 vecSquareSelfFree(s128 v)
{
	VU0_OP("vmul.xyzw %0, %0, %0" : "+j"(v));
	return v;
}

/* a * b, per lane. */
static inline s128 vecProduct(s128 a, s128 b)
{
	s128 res;
	VU0_ASM("vmul.xyzw %0, %1, %2" : "=j"(res) : "j"(a), "j"(b));
	return res;
}

static inline s128 vecProductFree(s128 a, s128 b)
{
	s128 res;
	VU0_OP("vmul.xyzw %0, %1, %2" : "=j"(res) : "j"(a), "j"(b));
	return res;
}

/* a.xyz - b.xyz with w undefined. */
static inline s128 vecDiff3(s128 a, s128 b)
{
	s128 res;
	VU0_ASM("vsub.xyz %0, %1, %2" : "=j"(res) : "j"(a), "j"(b));
	return res;
}

/* v.x = v.x + v.y. */
static inline s128 vecSum2(s128 v)
{
	VU0_ASM("vaddy.x %0, %0, %0y" : "+j"(v));
	return v;
}

static inline s128 vecSum2Free(s128 v)
{
	VU0_OP("vaddy.x %0, %0, %0y" : "+j"(v));
	return v;
}

/* one.x = v.x + v.y + v.z, where one.x is 1. */
static inline s128 vecSum3(s128 one, s128 v)
{
	VU0_ASM("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "+j"(one) : "j"(v));
	return one;
}

static inline s128 vecSum3Free(s128 one, s128 v)
{
	VU0_OP("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "+j"(one) : "j"(v));
	return one;
}

/* v.x = v.x + v.y + v.z, where one.x is 1. */
static inline s128 vecSum3Self(s128 v, s128 one)
{
	VU0_ASM("vadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(v) : "j"(one));
	return v;
}

static inline s128 vecSum3SelfFree(s128 v, s128 one)
{
	VU0_OP("vadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(v) : "j"(one));
	return v;
}

/* Full register copy. */
static inline s128 vecCopy(s128 v)
{
	s128 res;
	VU0_ASM("vmove.xyzw %0, %1" : "=j"(res) : "j"(v));
	return res;
}

/* ACC.x = v.x + v.y. */
static inline void accSum2(s128 v)
{
	VU0_ASM("vadday.x ACC, %0, %0y" : : "j"(v));
}

/* one.x = ACC.x + one.x * v.z. */
static inline s128 accAddZ(s128 one, s128 v)
{
	VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(v));
	return one;
}

/* v.x = ACC.x + one.x * v.z. */
static inline s128 accAddZSelf(s128 v, s128 one)
{
	VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(v) : "j"(one));
	return v;
}

/* ACC = row * v.x. */
static inline void accMulX(s128 row, s128 v)
{
	VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(row), "j"(v));
}

/* ACC += row * v.y. */
static inline void accMaddY(s128 row, s128 v)
{
	VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(row), "j"(v));
}

/* ACC += row * v.z. */
static inline void accMaddZ(s128 row, s128 v)
{
	VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(row), "j"(v));
}

/* ACC + row * v.w. */
static inline s128 accMaddW(s128 row, s128 v)
{
	s128 res;
	VU0_ASM("vmaddw.xyzw %0, %1, %2w" : "=j"(res) : "j"(row), "j"(v));
	return res;
}

/* row = ACC + row * v.w. */
static inline s128 accMaddWRow(s128 row, s128 v)
{
	VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(row) : "j"(v));
	return row;
}

/* v = ACC + row * v.w. */
static inline s128 accMaddWSelf(s128 v, s128 row)
{
	VU0_ASM("vmaddw.xyzw %0, %1, %0w" : "+j"(v) : "j"(row));
	return v;
}

/* ACC + row * v.z. */
static inline s128 accMaddZEnd(s128 row, s128 v)
{
	s128 res;
	VU0_ASM("vmaddz.xyzw %0, %1, %2z" : "=j"(res) : "j"(row), "j"(v));
	return res;
}

/* v = ACC + row * v.z. */
static inline s128 accMaddZEndSelf(s128 v, s128 row)
{
	VU0_ASM("vmaddz.xyzw %0, %1, %0z" : "+j"(v) : "j"(row));
	return v;
}

/* ACC + (0, 0, 0, v.w). */
static inline s128 accAddW(s128 v)
{
	s128 res;
	VU0_ASM("vmaddw.xyzw %0, vf0, %1w" : "=j"(res) : "j"(v));
	return res;
}

/* Start Q = sqrt(v.x). */
static inline void qSqrt(s128 v)
{
	VU0_ASM("vsqrt Q, %0x" : : "j"(v));
}

/* Start Q = num.x / sqrt(v.x). */
static inline void qRsqrt(s128 num, s128 v)
{
	VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(num), "j"(v));
}

/* Start Q = 1 / sqrt(v.x). */
static inline void qInvSqrt(s128 v)
{
	VU0_ASM("vrsqrt Q, vf0w, %0x" : : "j"(v));
}

/* Wait for Q. */
static inline void qWait()
{
	VU0_ASM("vwaitq");
}

/* x = Q. */
static inline s128 qRead()
{
	s128 res;
	VU0_ASM("vaddq.x %0, vf0, Q" : "=j"(res));
	return res;
}

/* Wait, then x = Q. */
static inline s128 qWaitRead()
{
	s128 res;
	VU0_ASM("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(res));
	return res;
}

/* v.xyz *= Q. */
static inline s128 qScale3(s128 v)
{
	VU0_ASM("vmulq.xyz %0, %0, Q" : "+j"(v));
	return v;
}

static inline s128 qScale3Free(s128 v)
{
	VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(v));
	return v;
}

/* v.xy *= Q. */
static inline s128 qScale2(s128 v)
{
	VU0_ASM("vmulq.xy %0, %0, Q" : "+j"(v));
	return v;
}

/* Wait, then v.xyz *= Q. */
static inline s128 qWaitScale3(s128 v)
{
	s128 res;
	VU0_ASM("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "=j"(res) : "j"(v));
	return res;
}

/* Wait, then v.xy *= Q. */
static inline s128 qWaitScale2(s128 v)
{
	s128 res;
	VU0_ASM("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xy %0, %0, Q" : "=j"(res) : "j"(v));
	return res;
}

/* x = the bits of a GPR value. */
template <class T> static inline s128 vecFromBits(T bits)
{
	s128 v;
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(v) : "r"(bits));
	return v;
}

template <class T> static inline s128 vecFromBitsFree(T bits)
{
	s128 v;
	VU0_OP("qmtc2.ni %1, %0" : "=j"(v) : "r"(bits));
	return v;
}

/* x = bits, copied into $2 for the qmtc2 (retail's move $2, $3). */
static inline s128 vecFromBitsV0Free(int bits)
{
	register int pinned __asm__("$2") = bits;
	s128 v;
	VU0_OP("qmtc2.ni %1, %0" : "=j"(v) : "r"(pinned));
	return v;
}

/* The low word of a VU0 register. */
static inline int vecBits(s128 v)
{
	int bits;
	VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(v));
	return bits;
}

static inline int vecBitsFree(s128 v)
{
	int bits;
	VU0_OP("qmfc2.ni %0, %1" : "=r"(bits) : "j"(v));
	return bits;
}

/* A VU0 register moved to a GPR. */
static inline s128 vecToGpr(s128 v)
{
	s128 res;
	VU0_ASM("qmfc2.ni %0, %1" : "=r"(res) : "j"(v));
	return res;
}

static inline s128 vecToGprFree(s128 v)
{
	s128 res;
	VU0_OP("qmfc2.ni %0, %1" : "=r"(res) : "j"(v));
	return res;
}

/* Load to VU0. */
static inline s128 vecLoad(const s128 &src)
{
	s128 v;
	VU0_ASM("lqc2 %0, %1" : "=j"(v) : "m"(src));
	return v;
}

static inline s128 vecLoadFree(const s128 &src)
{
	s128 v;
	VU0_OP("lqc2 %0, %1" : "=j"(v) : "m"(src));
	return v;
}

/* Store from VU0. */
static inline void vecStore(s128 &dst, s128 v)
{
	VU0_ASM("sqc2 %1, %0" : "=m"(dst) : "j"(v));
}

/* dst = 0 with one sq $0; a C zero goes through por first. */
static inline void vecStoreZero(s128 &dst)
{
	register s128 zero __asm__("$0");
	dst = zero;
}

/* The same store as an asm statement, which the scheduler places differently. */
static inline void vecStoreZeroAsm(s128 &dst)
{
	__asm__("sq $0, %0" : "=m"(dst));
}

/* Load to a GPR. */
static inline s128 vecLoadGpr(const s128 &src)
{
	s128 v;
	VU0_ASM("lq %0, %1" : "=r"(v) : "m"(src));
	return v;
}

static inline s128 vecLoadGprFree(const s128 &src)
{
	s128 v;
	VU0_OP("lq %0, %1" : "=r"(v) : "m"(src));
	return v;
}

/* Store from a GPR. */
template <class T> static inline void vecStoreGpr(s128 &dst, T v)
{
	VU0_ASM("sq %1, %0" : "=m"(dst) : "r"(v));
}

template <class T> static inline void vecStoreGprFree(s128 &dst, T v)
{
	VU0_OP("sq %1, %0" : "=m"(dst) : "r"(v));
}

/* lo[0], hi[0], lo[1], hi[1]. */
template <class A, class B> static inline s128 wordsMergeLow(A hi, B lo)
{
	s128 v;
	MMI_ASM("pextlw %0, %1, %2" : "=r"(v) : "r"(hi), "r"(lo));
	return v;
}

template <class A, class B> static inline s128 wordsMergeLowFree(A hi, B lo)
{
	s128 v;
	MMI_OP("pextlw %0, %1, %2" : "=r"(v) : "r"(hi), "r"(lo));
	return v;
}

/* lo[0], 0, lo[1], 0. */
template <class T> static inline s128 wordsWidenLow(T lo)
{
	s128 v;
	MMI_ASM("pextlw %0, $0, %1" : "=&r"(v) : "r"(lo));
	return v;
}

template <class T> static inline s128 wordsWidenLowFree(T lo)
{
	s128 v;
	MMI_OP("pextlw %0, $0, %1" : "=&r"(v) : "r"(lo));
	return v;
}

/* lo[2], hi[2], lo[3], hi[3]. */
static inline s128 wordsMergeHigh(s128 hi, s128 lo)
{
	s128 v;
	MMI_ASM("pextuw %0, %1, %2" : "=r"(v) : "r"(hi), "r"(lo));
	return v;
}

static inline s128 wordsMergeHighFree(s128 hi, s128 lo)
{
	s128 v;
	MMI_OP("pextuw %0, %1, %2" : "=r"(v) : "r"(hi), "r"(lo));
	return v;
}

/* Moves z to the low word. */
static inline s128 wordsZFirst(s128 v)
{
	s128 res;
	MMI_ASM("pextuw %0, $0, %1" : "=&r"(res) : "r"(v));
	return res;
}

static inline s128 wordsZFirstFree(s128 v)
{
	s128 res;
	MMI_OP("pextuw %0, $0, %1" : "=&r"(res) : "r"(v));
	return res;
}

/* lo[0], lo[1], hi[0], hi[1]. */
static inline s128 wordsJoinLow(s128 hi, s128 lo)
{
	s128 v;
	MMI_ASM("pcpyld %0, %1, %2" : "=r"(v) : "r"(hi), "r"(lo));
	return v;
}

static inline s128 wordsJoinLowFree(s128 hi, s128 lo)
{
	s128 v;
	MMI_OP("pcpyld %0, %1, %2" : "=r"(v) : "r"(hi), "r"(lo));
	return v;
}

/* lo[2], lo[3], hi[2], hi[3]. */
static inline s128 wordsJoinHigh(s128 hi, s128 lo)
{
	s128 v;
	MMI_ASM("pcpyud %0, %2, %1" : "=r"(v) : "r"(hi), "r"(lo));
	return v;
}

static inline s128 wordsJoinHighFree(s128 hi, s128 lo)
{
	s128 v;
	MMI_OP("pcpyud %0, %2, %1" : "=r"(v) : "r"(hi), "r"(lo));
	return v;
}

/* lo[0], lo[1], 0, 0. */
static inline s128 wordsClearHigh(s128 lo)
{
	s128 v;
	MMI_ASM("pcpyld %0, $0, %1" : "=r"(v) : "r"(lo));
	return v;
}

static inline s128 wordsClearHighFree(s128 lo)
{
	s128 v;
	MMI_OP("pcpyld %0, $0, %1" : "=r"(v) : "r"(lo));
	return v;
}

/* Moves y to the low word: y, z, x, w. */
static inline s128 wordsYzx(s128 v)
{
	s128 res;
	MMI_ASM("prot3w %0, %1" : "=&r"(res) : "r"(v));
	return res;
}

static inline s128 wordsYzxFree(s128 v)
{
	s128 res;
	MMI_OP("prot3w %0, %1" : "=&r"(res) : "r"(v));
	return res;
}

/* v.x as a float: mtc1 of the low word (no C form moves an s128 word to an FPR). */
static inline float vecXFloat(s128 v)
{
	float res;
	MMI_OP("mtc1 %1, %0" : "=f"(res) : "r"(v));
	return res;
}

/* v.y as a float: prot3w then mtc1 of the low word. */
static inline float vecYFloat(s128 v)
{
	float res;
	s128 t;
	MMI_OP("prot3w %1, %2\n\tmtc1 %1, %0" : "=f"(res), "=&r"(t) : "r"(v));
	return res;
}

/* v.z as a float: pextuw then mtc1 of the low word. */
static inline float vecZFloat(s128 v)
{
	float res;
	s128 t;
	MMI_OP("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(res), "=&r"(t) : "r"(v));
	return res;
}

/* Read the W lane of a vector stored in memory. */
static inline float vecWFloatMemory(const s128 &v)
{
	float w;
	__builtin_memcpy(&w, (const u8 *)&v + 0x0c, sizeof(w));
	return w;
}

/* Sine in x and cosine in y of angle.x. */
static inline s128 vecSinCos(s128 angle)
{
	register s128 arg __asm__("vf15") = angle;
	s128 res;
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(res), "+j"(arg) : "i"(VU0_SIN_COS));
	return res;
}

/* Token forms: acc stands for the accumulator, so the compiler orders only the calls that share it. */
static inline s128 accSum2Free(s128 v)
{
	s128 acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(v));
	return acc;
}

static inline s128 accAddZ(s128 one, s128 v, s128 acc)
{
	VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(v), "j"(acc));
	return one;
}

static inline s128 accAddZSelf(s128 v, s128 one, s128 acc)
{
	VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(v) : "j"(one), "j"(acc));
	return v;
}

static inline s128 accAddZFree(s128 one, s128 v, s128 acc)
{
	VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(v), "j"(acc));
	return one;
}

static inline s128 accAddZSelfFree(s128 v, s128 one, s128 acc)
{
	VU0_OP("vmaddz.x %0, %1, %0z" : "+j"(v) : "j"(one), "j"(acc));
	return v;
}

static inline s128 accMulXToken(s128 row, s128 v)
{
	s128 acc;
	VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(row), "j"(v));
	return acc;
}

static inline s128 accMaddY(s128 acc, s128 row, s128 v)
{
	VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(row), "j"(v));
	return acc;
}

static inline s128 accMaddZ(s128 acc, s128 row, s128 v)
{
	VU0_ASM("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(row), "j"(v));
	return acc;
}

static inline s128 accMaddWRow(s128 row, s128 v, s128 acc)
{
	VU0_ASM("vmaddw.xyzw %0, %0, %1w" : "+j"(row) : "j"(v), "j"(acc));
	return row;
}

/* New forms: the result never shares a register with an input. */
static inline s128 vecSquareNew(s128 v)
{
	s128 res;
	VU0_ASM("vmul.xyzw %0, %1, %1" : "=&j"(res) : "j"(v));
	return res;
}

static inline s128 vecSquareNewFree(s128 v)
{
	s128 res;
	VU0_OP("vmul.xyzw %0, %1, %1" : "=&j"(res) : "j"(v));
	return res;
}

template <class A, class B> static inline s128 wordsMergeLowNew(A hi, B lo)
{
	s128 v;
	MMI_ASM("pextlw %0, %1, %2" : "=&r"(v) : "r"(hi), "r"(lo));
	return v;
}

template <class A, class B> static inline s128 wordsMergeLowNewFree(A hi, B lo)
{
	s128 v;
	MMI_OP("pextlw %0, %1, %2" : "=&r"(v) : "r"(hi), "r"(lo));
	return v;
}

/* v.xyz = other.xyz. */
static inline s128 vecCopyXyzFree(s128 v, s128 other)
{
	VU0_OP("vmove.xyz %0, %1" : "+j"(v) : "j"(other));
	return v;
}

/* ACC = row * v.x. */
static inline s128 accMulXTokenFree(s128 row, s128 v)
{
	s128 acc;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(row), "j"(v));
	return acc;
}

static inline s128 accMaddYFree(s128 acc, s128 row, s128 v)
{
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(row), "j"(v));
	return acc;
}

static inline s128 accMaddZFree(s128 acc, s128 row, s128 v)
{
	VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(row), "j"(v));
	return acc;
}

/* ACC + row * v.z. */
static inline s128 accMaddZEndFree(s128 row, s128 v, s128 acc)
{
	s128 res;
	VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(res) : "j"(row), "j"(v), "j"(acc));
	return res;
}

/* ACC + (0, 0, 0, v.w). */
static inline s128 accAddWFree(s128 v, s128 acc)
{
	s128 res;
	VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(res) : "j"(v), "j"(acc));
	return res;
}

/* x = ACC.x + one.x * v.z, with the result in any register. */
static inline s128 accAddZAny(s128 one, s128 v)
{
	s128 res;
	VU0_ASM("vmaddz.x %0, %1, %2z" : "=j"(res) : "j"(one), "j"(v));
	return res;
}

/* 1, 0, 0, 0. */
static inline s128 vecUnitX()
{
	s128 res;
	VU0_ASM("vmr32.xyzw %0, vf0" : "=j"(res));
	return res;
}

/* Fence forms: memory accesses also stay on their side of the call. */
static inline s128 accMaddYFenceFree(s128 acc, s128 row, s128 v)
{
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(row), "j"(v) : "memory");
	return acc;
}

static inline s128 accMaddW(s128 row, s128 v, s128 acc)
{
	s128 res;
	VU0_ASM("vmaddw.xyzw %0, %1, %2w" : "=j"(res) : "j"(row), "j"(v), "j"(acc));
	return res;
}

/* x = value, through a GPR. Strict also keeps the second move in order. */
static inline s128 vecFromFloat(float value)
{
	s128 bits;
	FLOAT_BITS_ORDERED(bits, value);
	return bits;
}

static inline s128 vecFromFloatFree(float value)
{
	s128 bits;
	FLOAT_BITS_REG(bits, value);
	return bits;
}

static inline s128 vecFromFloatStrict(float value)
{
	s128 v;
	int bits;
	FLOAT_BITS_ORDERED(bits, value);
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(v) : "r"(bits));
	return v;
}

/*
 * Shared helpers built on the ones above (the self-contained ones are at the end of game_vu0.h).
 * Each replaces identical per-file copies and keeps their exact form.
 */

/* vecCopy, non-volatile. */
static inline s128 vecCopyFree(s128 v)
{
	s128 res;
	VU0_OP("vmove.xyzw %0, %1" : "=j"(res) : "j"(v));
	return res;
}

/* a.xyz . b.xyz as a float. */
static inline float vecDot3Float(s128 a, s128 b, s128 one)
{
	return vecXFloat(vecToGprFree(vecDot3(a, b, one)));
}

/* sqrt(v.x) as a float. */
static inline float vecSqrtXFloat(s128 v)
{
	qSqrt(v);
	return vecXFloat(vecToGprFree(qWaitRead()));
}

/* v.xyz scaled to length len, or zeroed when v has no length. */
static inline s128 vecScaleTo3(s128 v, float len, s128 one)
{
	s128 sq;
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %2, %0z" : "=&j"(sq) : "j"(v), "j"(one));
	qRsqrt(vecFromBits(floatBits(len)), sq);
	if (vecBits(sq)) {
		qWait();
		v = qScale3Free(v);
	} else {
		v = vecZero3Free();
	}
	return v;
}

/* A matrix row (x, y, z, 0) built in GPRs. */
static inline s128 vecRowXyz0(float x, float y, float z)
{
	s128 xy = wordsMergeLowNew(floatBits(y), floatBits(x));
	s128 zw = wordsMergeLowNew(0, floatBits(z));
	return wordsJoinLow(zw, xy);
}

#endif
