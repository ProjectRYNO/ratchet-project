// Level image mp, .text piece unknown/005b92a8 at 0x005b92a8 (0x200 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "vector.h"

/*
 * v.xyz normalized in place, or zeroed when v has no length. sq and zero are kept in stack slots as
 * retail does. vrsqrt has a dummy output so that it does not flush CSE (the zero branch then
 * stores through the caller's address), and vwaitq takes &v so the scaled branch keeps the pointer
 * in a register.
 */
static inline void nrNormalize(vec4 &v, s128 one)
{
	s128 t;
	s128 sq;
	s128 zero;
	s128 unused;
	int bits;

	(void)&sq;
	(void)&zero;
	t = v.v;
	VU0_OP("vmul.xyzw %0, %0, %0" : "+j"(t));
	VU0_OP("vadday.x ACC, %0, %0y" : "+j"(t));
	VU0_OP("vmaddz.x %0, %2, %3z\n\tqmfc2.ni %1, %0" : "=j"(sq), "=r"(bits) : "j"(one), "j"(t));
	VU0_ASM("vrsqrt Q, vf0w, %1x" : "=j"(unused) : "j"(sq));
	if (bits) {
		VU0_ASM("vwaitq" : : "r"(&v));
		v.v = qScale3Free(v.v);
	} else {
		VU0_OP("vsub.xyz %0, vf0, vf0" : "=j"(zero));
		v.v = zero;
	}
}

/* Normalizes the three rows of m (a row with no length becomes zero). */
GAME_SECTION(func_005B92A8) void mtxNormalizeRows(vec4 *m)
{
	s128 one;
	s128 one2;

	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
	one2 = vecCopyFree(one);
	nrNormalize(m[0], one);
	nrNormalize(m[1], one2);
	nrNormalize(m[2], one2);
}

/* A second copy of mtxNormalizeRows. */
GAME_SECTION(func_005B93A8) void mtxNormalizeRowsCopy(vec4 *m)
{
	s128 one;
	s128 one2;

	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
	one2 = vecCopyFree(one);
	nrNormalize(m[0], one);
	nrNormalize(m[1], one2);
	nrNormalize(m[2], one2);
}

