#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "mathutil.h"
#include "mathfunc_inline.h"
#include "group_control.h"



extern Cuboid *Cuboids __asm__("Cuboids");
int FastPointInCuboid(Cuboid *, vec4 &, vec4 *) __asm__("FastPointInCuboid");
int MB_IsPntInCuboid(vec4 &, int, vec4 *) __asm__("MB_IsPntInCuboid");
int rand16() __asm__("rand16");
int MB_rand(int) __asm__("MB_rand");
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");
float MB_randRange(float, float) __asm__("MB_randRange");
float MB_randRange2(float, float) __asm__("MB_randRange2");
float MB_randRot() __asm__("MB_randRot");
extern MathUtilities MU __asm__("D_222010");
void MB_randVector(vec4 &, float, float) __asm__("MB_randVector");
void MB_randSphere(vec4 &, float, float) __asm__("MB_randSphere");

struct MobyInterface {
	/* 0x00 */ int unk00;
	/* 0x04 */ int (*check)(moby *);
};
struct MoveVars {
	/* 0x00 */ int unk00;
	/* 0x04 */ unsigned int flags;
};
MobyInterface *MobyGetInterface(int, int, int) __asm__("MobyGetInterface___dupe2");
MoveVars *MB_GetMoveVars(moby *) __asm__("MB_GetMoveVars_2");
int MB_IsDead(moby *) __asm__("MB_IsDead");

GAME_SECTION(MB_IsPntInCuboid) int MB_IsPntInCuboid(vec4 &pnt, int cuboidlink, vec4 *relative)
{
	if (cuboidlink == -1) return 0;
	return FastPointInCuboid(&Cuboids[cuboidlink], pnt, relative);
}

GAME_SECTION(MB_rand) int MB_rand(int max)
{
	return rand16() % max;
}

GAME_SECTION(MB_randRangeInt) int MB_randRangeInt(int min, int max)
{
	return rand16() % (max - min + 1) + min;
}

GAME_SECTION(MB_randRange) float MB_randRange(float min, float max)
{
	return min + (float)rand16() * (max - min) * 3.0517578e-05f;
}

GAME_SECTION(MB_randRange2) float MB_randRange2(float min, float max)
{
	int iret;
	float ret;
	iret = rand16();
	ret = min + (float)iret * (max - min) * 3.0517578e-05f;
	if (iret & 1) ret = -ret;
	return ret;
}

GAME_SECTION(MB_randRot) float MB_randRot()
{
	return (float)(rand16() - 0x4000) * 3.1415927f * 6.1035156e-05f;
}

static inline void mbSinCos(float angle, float *pair)
{
	register s128 arg __asm__("vf15");
	s128 lanes;
	FLOAT_BITS_REG(lanes, angle);
	arg = vecFromBitsFree(lanes);
	VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(lanes), "+j"(arg) : "i"(VU0_SIN_COS));
	pair[0] = vecLowFloat(lanes);
	pair[1] = vecLowFloat(wordsYzxFree(lanes));
}

/* As in skyfunc.cpp, the two scratch outputs let SN reuse the input registers. */
static inline s128 mbPackXY(float x, float y)
{
	s128 pair;
	s32 a, b;
	MMI_OP("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(y), "r"(x));
	return pair;
}

static inline s128 mbPackZ(float z)
{
	s128 pair;
	s32 a, b;
	MMI_OP("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,!F"(0.0f), "r,r"(z));
	return pair;
}

GAME_SECTION(MB_randVector) void MB_randVector(vec4 &v, float minRad, float maxRad)
{
	float radius = MB_randRange(minRad, maxRad);
	float turn = MB_randRot();
	float tilt = MB_randRot();
	float pair[2];

	mbSinCos(turn, pair);
	float sinTurn = pair[0];
	float cosTurn = pair[1];
	mbSinCos(tilt, pair);
	float sinTilt = pair[0];
	float cosTilt = pair[1];

	float x = cosTurn * sinTilt * radius;
	float y = sinTurn * sinTilt * radius;
	float z = cosTilt * radius;
	s128 zw = mbPackZ(z);
	s128 xy = mbPackXY(x, y);
	v.v = wordsJoinLowFree(zw, xy);
}

GAME_SECTION(MB_randSphere) void MB_randSphere(vec4 &v, float minRad, float maxRad)
{
	float a = MB_randRot();
	float b = MB_randRot();
	float r = MB_randRange(minRad, maxRad);
	v.v = MU.GetVectorSphere(r, a, b);
}

GAME_SECTION(MB_IsDead) int MB_IsDead(moby *pMoby)
{
	MobyInterface *pIface;
	MoveVars *pMove;
	if (!pMoby || pMoby->state == 0xfe || pMoby->state == 0xfd) {
		return 1;
	}
	pIface = MobyGetInterface(pMoby->oClass, 0xe, 0x1c);
	if (pIface && pIface->check && pIface->check(pMoby)) {
		return 1;
	}
	pMove = MB_GetMoveVars(pMoby);
	if (pMove && (pMove->flags & 0x100)) {
		return 1;
	}
	return 0;
}
