#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathutil.h"


INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/mathutil", VecSlerp);

JUNK_ASM(func_004FE840,
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/mathutil", GetVectorSphere);

GAME_SECTION(GetVectorCircle) s128 MathUtilities::GetVectorCircle(float rad, float ang)
{
	register s128 a __asm__("vf15");
	register s128 sc __asm__("$4");
	register s128 zw __asm__("$3");
	register s128 xy __asm__("$2");
	float sincos[2];
	{
		register int bits __asm__("$4") = floatBits(ang);
		VU0_OP("qmtc2.ni %1, %0" : "=j"(a) : "r"(bits));
	}
	MMI_OP("addiu $4, $0, 0\n\taddiu $2, $0, 0\n\tpextlw %0, $4, $2" : "=r"(zw) : : "$2", "$4");
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(sc), "+j"(a) : "i"(VU0_SIN_COS));
	{
		register s128 ry __asm__("$2");
		register float sn __asm__("$f1");
		register float cs __asm__("$f2");
		float x;
		float y;
		sn = vecLowFloat(sc);
		VU0_ASM("prot3w %0, %1" : "=r"(ry) : "r"(sc));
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
		register s128 v __asm__("$2");
		VU0_ASM("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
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
