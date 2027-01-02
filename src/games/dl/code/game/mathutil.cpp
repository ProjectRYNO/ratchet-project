#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mathutil.h"


JUNK_ASM(func_004FE840,
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

static inline s128 vec4SetT(float x, float y, float z, int w)
{
	s128 _xy;
	s128 _zw;
	int _tmp1 = *(int *)&x;
	int _tmp2 = *(int *)&y;
	int _tmp3 = *(int *)&z;
	int _tmp4 = w;
	_xy = wordsMergeLowNew(_tmp2, _tmp1);
	_zw = wordsMergeLowNew(_tmp4, _tmp3);
	return wordsJoinLow(_zw, _xy);
}
GAME_SECTION(GetVectorCircle) s128 MathUtilities::GetVectorCircle(float rad, float ang)
{
	register s128 a __asm__("vf15");
	s128 sc;
	register s128 zw __asm__("$3");
	s128 xy;
	float sincos[2];
	{
		register s128 bits __asm__("$4"); FLOAT_BITS_REG(bits, ang);
		a = bits;
	}
	MMI_OP("addiu $4, $0, 0\n\taddiu $2, $0, 0\n\tpextlw %0, $4, $2" : "=r"(zw) : : "$2", "$4");
	sc = vecSinCos(a);
	{
		s128 ry;
		register float sn __asm__("$f1");
		register float cs __asm__("$f2");
		float x;
		float y;
		sn = vecLowFloat(sc);
		ry = wordsYzx(sc);
		cs = vecLowFloat(ry);
		y = rad * sn;
		x = rad * cs;
		sincos[0] = sn;
		sincos[1] = cs;
		{
			register int by __asm__("$6") = floatBits(y);
			register int bx __asm__("$7") = floatBits(x);
			VU0_ASM("pextlw %0, %1, %2" : "=r"(xy) : "r"(by), "r"(bx));
		}
	}
	{
		s128 v;
		v = wordsJoinLowFree(zw, xy);
		return v;
	}
}

JUNK_ASM(func_004FE930,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tsub.s $f0, $f1, $f0\n"
	"\tnop\n");

GAME_SECTION(WrapValue) int MathUtilities::WrapValue(int value, int low, int high)
{
	int range = high - low + 1;
	while (value < low) value += range;
	while (value > high) value -= range;
	return value;
}
