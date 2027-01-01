#ifndef GAME_VU0_H
#define GAME_VU0_H

/*
 * VU0 macro-mode and 128-bit MMI support for game code (docs/decompilation/DECISIONS.md D20).
 * Include after game_section.h. Every function that uses these macros is listed in
 * DOCS/libraries/GAME_VU0.md.
 *
 * Game code is compiled with -mvu0-use-vf0-vf31, so the compiler allocates VU0 registers itself
 * (`j` constraint) and emits lqc2, sqc2, qmtc2 and qmfc2 for s128 values, filling delay slots
 * as retail does. Only the VU0/MMI operations it cannot express go in inline asm, one operation
 * (or a fixed group retail keeps together) per statement, through VU0_ASM or MMI_ASM, so that
 * `grep -n "VU0_ASM\|MMI_ASM"` lists every place still written as asm.
 *
 * Revisit later: these asm statements stand in for the original mathfunc_inline.h-style helpers.
 * When those helpers are reconstructed (or an intrinsic form is found that compiles to the same
 * bytes), replace the asm here with C and remove the function from GAME_VU0.md.
 */

/*
 * 128-bit values are s128/u128 from types.h (TImode, 16 bytes on every EE compiler): one VU0
 * register or one lq/sq quadword. Retail vec4 is `struct { s128 v; }` (dltypes.txt), in game/vector.h.
 */
#include "types.h"

/* Inline asm for VU0 macro instructions (vadd, vmul*, vmadd*, vcallms, ...). */
#define VU0_ASM __asm__ __volatile__

/* Inline asm for 128-bit MMI instructions the compiler does not generate (p*, qfsrv, ...). */
#define MMI_ASM __asm__ __volatile__

/*
 * Non-volatile forms for operations that produce outputs (qmtc2 from a GPR, vadd/vmul with "+j",
 * plzcw, pextuw, ...): the scheduler may move other instructions across them, as it did in retail.
 * Statements without outputs (vmula* into ACC, vcallms) must stay VU0_ASM.
 */
#define VU0_OP __asm__
#define MMI_OP __asm__

/*
 * VU0 microprogram entry points (vcallms targets, VU0 micro byte addresses), identified from the
 * reversed microcode in code/asm/build/vutext/vutext.vsm. Pass them as an immediate operand, which
 * encodes exactly like a literal: VU0_ASM("vcallms %0" : : "i"(VU0_COS_SIN));
 *
 * Resident math library: InitOnce loads the chain at 0x10f1e0 (mpg_0010f1ec, micro 0xb10-0xfb0).
 */
#define VU0_SIN_COS (0xc60)          /* in vf15.x = angle; out vf15.x = sin, vf15.y = cos */
#define VU0_COS_SIN (0xc78)          /* in vf15.x = angle; out vf15.x = cos, vf15.y = sin (FastCos) */
#define VU0_QUAT_TO_MATRIX (0xd28)   /* in vf15 = quaternion; out vf27-vf29 = rotation matrix rows */
#define VU0_ACOS (0xda0)             /* in vf15.x; out vf15.x = acos (polynomial * sqrt(1 - |x|)) */
#define VU0_SAVE_VF16_23 (0xe10)     /* store vf16-vf23 to VU0 data 16-23 */
#define VU0_SAVE_VF16_23_1_14 (0xe50) /* store vf16-vf23, then vf1-vf14 */
#define VU0_SAVE_VF1_14 (0xe90)      /* store vf1-vf14 to VU0 data 1-14 */
#define VU0_LOAD_VF16_23 (0xf00)     /* reload vf16-vf23 */
#define VU0_LOAD_VF1_14 (0xf40)      /* reload vf1-vf14 */

/* Animation programs (mobyanim / mobyfunc / transition): valid only while that program is loaded. */
#define VU0_MAT3_MUL (0xa40)         /* _dma_7 (0x117a60, micro 0xa40): vf5-vf7 x vf1-vf3 -> vf20-vf22 */
#define VU0_ANIM_SAVE_REGS (0x0)     /* _dma_1 (0x1170d0, micro 0x0): AnimSaveRegs */
#define VU0_ANIM_RESTORE_REGS (0xf0) /* _dma_1: AnimRestoreRegs */
#define VU0_ANIM_RESOLVE_MATS (0x738) /* _dma_1: AnimResolveMats */

/*
 * D25: mtc1 of the low word of a 128-bit GPR value into an FPR, where retail moves a VU0 x field
 * to a float with qmfc2 + mtc1 (the compiler emits the qmfc2 for the s128 operand).
 */
static inline float vecLowFloat(s128 v)
{
	float res;
	__asm__("mtc1 %1, %0" : "=f"(res) : "r"(v));
	return res;
}

/*
 * D25: mfc1 of a float's bits into a GPR, where retail moves a float to VU0 with mfc1 + qmtc2
 * and schedules the mfc1 as a separate instruction.
 */
static inline int floatBits(float f)
{
	int res;
	__asm__("mfc1 %0, %1" : "=r"(res) : "f"(f));
	return res;
}

/* Keep the three transfers/operations on one expansion line. SN debug labels
 * between statements add a hazard nop before vrsqrt. */
#define VU0_RSQRT_FLOAT(state, bits, scale, spacing, squared) \
	VU0_OP(".set noreorder\n\tmfc1 %0,%1" : "=r"(bits) : "f"(spacing)); \
	VU0_OP("qmtc2.ni %1,%0" : "=j"(scale) : "r"(bits)); \
	VU0_OP("vrsqrt Q,%1x,%2x\n\t.set reorder" : "=h"(state) : "j"(scale), "j"(squared))

// Ordered transfers used by InitBodyState.
static inline float vecLowFloatOrdered(s128 value)
{
	float result;
	__asm__ __volatile__("mtc1 %1, %0" : "=f"(result) : "r"(value));
	return result;
}
#define VEC_LOW_ORDERED(out, value) __asm__ volatile("mtc1 %1, %0" : "=f"(out) : "r"(value))
#define VEC_LOW_STORED(out, value) __asm__ volatile("mtc1 %1, %0" : "=f"(out) : "r"(value) : "memory")
#define FLOAT_BITS_ORDERED(out, value) __asm__ volatile("mfc1 %0, %1" : "=r"(out) : "f"(value))
#define FLOAT_BITS_REG(out, value) __asm__("mfc1 %0, %1" : "=r"(out) : "f"(value))

/*
 * Shared VU0/MMI helpers. These replace identical per-file copies in the game root sources; each
 * keeps the exact asm, constraints and line layout the copies had, so the code they produce is
 * unchanged. Helpers built on mathfunc_inline.h helpers are at the end of that file.
 */

/* (x, y) packed into the low 64 bits of a GPR with pextlw. */
static inline s128 floatsJoinXy(float x, float y)
{
	s128 pair;
	int a, b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(y), "r"(x));
	return pair;
}

/* (z, 0) packed into the low 64 bits of a GPR with pextlw (the zero may come from $0). */
static inline s128 floatsJoinZ0(float z)
{
	s128 pair;
	int a, b;
	__asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,!F"(0.0f), "r,r"(z));
	return pair;
}

/* The 64-bit halves xy (low) and zw (high) joined into one quadword with pcpyld; WORDS_JOIN_XY_ZW takes halves of any GPR type. */
static inline s128 wordsJoinXyZw(s128 xy, s128 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
	return v;
}

/* wordsJoinXyZw, taking a zero half from $0. */
static inline s128 wordsJoinXyZwOrZero(s128 xy, s128 zw)
{
	s128 r;
	__asm__("pcpyld %0, %z1, %z2" : "=r"(r) : "rJ"(zw), "rJ"(xy));
	return r;
}

#define WORDS_JOIN_XY_ZW(xy, zw) __extension__({ s128 v_; __asm__("pcpyld %0, %1, %2" : "=r"(v_) : "r"(zw), "r"(xy)); v_; })

/* The 32-bit constant word loaded into the low word of a GPR with li; WORDS_CONST_X is the macro form. */
static inline s128 wordsConstX(int word)
{
	s128 x;
	__asm__("li %0, %1" : "=r"(x) : "i"(word));
	return x;
}

/* Preserve the order of constant loads feeding VU transfers and packed lanes. */
#define WORDS_CONST_X_ORDERED(out, word) MMI_ASM("li %0, %1" : "=r"(out) : "i"(word))
#define WORDS_CONST_X(word) __extension__({ s128 x_; __asm__("li %0, %1" : "=r"(x_) : "i"(word)); x_; })

/* Load a float literal into the low GPR word for a VU transfer. */
#define WORDS_CONST_FLOAT_X(value) __extension__({ s128 x_; __asm__("li.s %0, %1" : "=r"(x_) : "F"((float)(value))); x_; })

#define FLOATS_LOAD_PAIR(lo, hi) __extension__({ s128 pair_; int hi_, lo_; __asm__("lw %1, %4\n\tlw %2, %3\n\tpextlw %0, %1, %2" : "=r"(pair_), "=&r"(hi_), "=&r"(lo_) : "m"(lo), "m#X"(hi)); pair_; })

/* A float's bits in the low word of a GPR. FLOATS_LOAD_PAIR(lo, hi) above loads two floats and packs them (lo low) with lw, lw, pextlw. */
static inline s128 wordsFromFloat(float value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}

/* v.x as a float, moved out of VU0 with qmfc2 + mtc1. */
static inline float vecXFloatVu(s128 v)
{
	float x;
	s128 bits;
	__asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
}

/* vf0 = (0, 0, 0, 1) as a GPR quadword. */
static inline s128 vecUnitWGpr(void)
{
	s128 v;
	__asm__("qmfc2 %0, $vf0" : "=r"(v));
	return v;
}

/* x = a.xyz . b.xyz; the other lanes keep one. */
static inline s128 vecDot3(s128 a, s128 b, s128 one)
{
	s128 t;
	VU0_OP("vmul.xyzw %0, %1, %2\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %3, %0z" : "=&j"(t) : "j"(a), "j"(b), "j"(one));
	return t;
}

/* x = |v.xyz|^2; the other lanes keep one. */
static inline s128 vecLengthSq3(s128 v, s128 one)
{
	s128 sq;
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %2, %0z" : "=&j"(sq) : "j"(v), "j"(one));
	return sq;
}

/* a x b over xyz. */
static inline s128 vecCross3(s128 a, s128 b)
{
	s128 r;
	VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(r) : "j"(a), "j"(b));
	return r;
}

/* x = sqrt(sum.x) by Q; the sum and the root are both stored to saved[0] and saved[1], as retail does. */
static inline s128 vecSqrtXSaved(s128 sum, s128 *saved)
{
	s128 root;
	int q;
	saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
}

/* v.x = x.x (non-volatile). */
static inline s128 vecSetXFree(s128 v, s128 x)
{
	__asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x));
	return v;
}

/* v.y = y.x (non-volatile). */
static inline s128 vecSetYFree(s128 v, s128 y)
{
	__asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(y));
	return v;
}

/* x = v.x + v.y, in a new register. */
static inline s128 vecSumXyNew(s128 v)
{
	s128 sum;
	__asm__("vaddy.x %0, %1, %1y" : "=j"(sum) : "j"(v));
	return sum;
}

/* v.w = 1.0f, taken from vf0. */
static inline s128 vecSetW1Free(s128 v)
{
	VU0_OP("vmove.w %0, vf0" : "+j"(v));
	return v;
}

/* v.xyz = -v.xyz. */
static inline s128 vecNeg3Free(s128 v)
{
	VU0_OP("vsub.xyz %0, vf0, %0" : "+j"(v));
	return v;
}

/* v.x += x.x (non-volatile). */
static inline s128 vecAddXFree(s128 v, s128 x)
{
	__asm__("vaddx.x %0, %0, %1x" : "+j"(v) : "j"(x));
	return v;
}

/* v.xyz turned by the three rows of m (m[0] * x + m[1] * y + m[2] * z); w is kept. */
static inline s128 vecRotate3Rows(s128 v, const s128 *m)
{
	s128 r;
	int acc;
	__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	__asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r) : "l"(acc), "j"(v));
	return r;
}

/* pextlw of hi and lo (low words interleaved, lo first); a zero hi comes from $0. */
static inline s128 wordsMergeLowZ(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pextlw %0, %z2, %1" : "=r"(r) : "r"(lo), "rJ"(hi));
	return r;
}

/* pextuw of hi and lo (high words interleaved, lo first); a zero hi comes from $0. */
static inline s128 wordsMergeHighZ(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pextuw %0, %z2, %1" : "=r"(r) : "r"(lo), "rJ"(hi));
	return r;
}

/* pcpyld hi, lo (lo's low half low, hi's high); wordsJoinLowFree with the operands listed lo first,
   which some callers need for retail's register choice. */
static inline s128 wordsJoinLowLoHi(s128 hi, s128 lo)
{
	s128 r;
	__asm__("pcpyld %0, %2, %1" : "=r"(r) : "r"(lo), "r"(hi));
	return r;
}

/* fastfunc_inline.h-style log2 of a power-of-two size from the leading-zero count. */
static inline int fastLog2(int value)
{
	int res;
	MMI_OP("plzcw %0, %1" : "=r"(res) : "r"(value));
	return 0x1e - res;
}

/* Retail builds both zero lanes separately before interleaving them. */
static inline s128 wordsZeroPair()
{
	s128 pair;
	int x, y;
	MMI_OP("addiu %1,$0,0\n\taddiu %2,$0,0\n\tpextlw %0,%1,%2" : "=r"(pair), "=&r"(y), "=&r"(x));
	return pair;
}

/* Pack two immediate words. The caller supplies their GPR temporaries. */
#define WORDS_CONST_PAIR(pair, lo, hi, loBits, hiBits) \
	MMI_OP("li %1," #hiBits "\n\tli %2," #loBits "\n\tpextlw %0,%1,%2" \
		: "=r"(pair), "=&r"(hi), "=&r"(lo))

/* Like floatsJoinXy, with the x input first for the offset calculation. */
static inline u64 floatsJoinXFirst(float x, float y)
{
	u64 xy;
	int xi, yi;
	MMI_OP("pextlw %2,%4,%3" : "=r"(xi), "=r"(yi), "=r"(xy) : "r"(x), "r"(y));
	return xy;
}

/* Pack (0.1f, 0.0f) into the upper half of the offset vector. */
static inline u64 wordsTenthZ()
{
	u64 zw;
	int z;
	MMI_OP("li %1, 0x3dcccccd\n\tpextlw %0,$0,%1" : "=r"(zw), "=r"(z));
	return zw;
}

#endif /* GAME_VU0_H */
