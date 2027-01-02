#include "common.h"
#include "globals.h"
#include "partfunc.h"
#include "game_section.h"
#include "../mobyutil.h"
#include "../mathfunc_inline.h"
#include "../fastfunc.h"
#include "../FXSpawn.h"
#include "../guber/GadgetBox.h"

#include "../guber/Hero.h"
#include "guber/LocalHero.h"
#include "update/mineVars.h"
#include "update/reticuleVars.h"
#include "guber/HeroInitBodyState.h"

typedef struct update8340 {
	/* 0x00 */ moby *loadedMine;
	/* 0x04 */ short nextThrowTimer;
	/* 0x06 */ short nextLoadTimer;
	/* 0x08 */ int mineId;
	/* 0x0c */ Hero *pUser;
	/* 0x10 */ float fLoadDist;
	/* 0x14 */ float fMineRad;
	/* 0x18 */ float fShellPulse;
	/* 0x1c */ char groundArcLifeTimer1;
	/* 0x1d */ char groundArcLifeTimer2;
	/* 0x1e */ char groundArcWaitTimer1;
	/* 0x1f */ char groundArcWaitTimer2;
	/* 0x20 */ moby *pReticule;
	/* 0x24 */ int actuatorIdx;
	/* 0x28 */ int detonateFromRemote;
	/* 0x2c */ u8 cFireTriggered;
	/* 0x2d */ u8 level10;
	/* 0x2e */ u8 trajCollided;
	/* 0x2f */ u8 cpad;
	/* 0x30 */ int soundChannel;
	/* 0x34 */ int pad[3];
	/* 0x40 */ vec4 vMineLoadPos;
	/* 0x50 */ vec4 gunArc[3];
	/* 0x80 */ vec4 airArcA[2];
	/* 0xa0 */ vec4 airArcB[2];
	/* 0xc0 */ GadgetEvent delayedEvent;
	/* 0x110 */ FXU_CubicPoint gun_endPoints[3][2];
	/* 0x290 */ FXU_CubicPoint groundArcA_endPoints[2];
	/* 0x310 */ FXU_CubicPoint groundArcB_endPoints[2];
	/* 0x390 */ FXU_CubicPoint airArcA_endPoints[2];
	/* 0x410 */ FXU_CubicPoint airArcB_endPoints[2];
} update8340_t;

struct mineGunStyle;
extern mineGunStyle M8340_MineGunStyle __asm__("M8340_MineGunStyle");
extern mineGunStyle M8340_MineGunAirArcStyle __asm__("M8340_MineGunAirArcStyle");
int M8340_iGunCoreColor[2] GAME_GP_DATA = { (int)0x80805040, 0x40007eff };
int M8340_iGunGlowColor[2] __asm__("D_21E490") GAME_GP_DATA = { 0x40803020, 0x20000080 };
int M8340_iGroundCoreColor[2] __asm__("D_21E498") GAME_GP_DATA = { (int)0x80007eff, 0x40805040 };
int M8340_iGroundGlowColor[2] GAME_GP_DATA = { 0x40000080, 0x20803020 };

extern "C" {
void M8340_DrawGroundArc(moby *, FXU_CubicPoint *, char &, char &);
void CubicLine_Init(void *, FXU_CubicPoint *, int, void *, int);
void CubicLine_Draw(void *, FXU_CubicPoint *, int, void *, float);

int MB_randRangeInt(int, int);
PartInstance *SpawnPart_127(vec4 &, vec4 &, int, int, int, int, float, float, float, int);
void MB_randSphere(vec4 &, float, float);
int MB_rand(int);

GAME_SECTION(M8340_FX_SpawnElecParts)
void M8340_FX_SpawnElecParts(moby *pMoby, vec4 barrel, int count, float radius, float scaleA, float scaleB)
{
	if (pMoby->alpha < 64)
		return;
	vec4 pos, vel;
	vecStoreZero(vel.v);
	for (int i = 0; i < count; ++i) {
		MB_randSphere(pos, 0.0f, radius);
		pos.v = vecAdd3Free(pos.v, barrel.v);
		int color = ((u32)MB_randRangeInt(127, 255) << 24) | 0x804020;
		int timer = MB_randRangeInt(4, 6);
		PartInstance *part = SpawnPart_127(pos, vel, timer, MB_randRangeInt(-2, 2),
			color, color, scaleA * 210000.0f, scaleB * 210000.0f, 0.0f, 0);
		if (part) {
			part->gs_alpha = 72;
			part->tex = PartClassTexs[104][MB_rand(4)];
		}
	}
}

GAME_SECTION(M8340_FX_FireParts) void M8340_FX_FireParts(moby *pMoby, vec4 vBarrelPos)
{
	update8340_t *pVar = (update8340_t *)pMoby->pVar;
	M8340_FX_SpawnElecParts(pMoby, pVar->vMineLoadPos, 1, 1.2f, 0.3f, 0.5f);
}

struct LinePart;
LinePart *SpawnPart_029(vec4 &, vec4 &, u8, float, float, int, char);
float MB_randRange(float, float);

GAME_SECTION(M8340_FX_SpawnSparks)
void M8340_FX_SpawnSparks(moby *pMoby, vec4 pos, vec4 dir)
{
	int count = MB_randRangeInt(5, 10);
	vec4 speed, sparkPos, sparkVel;
	float amount = MB_randRange(10.0f, 15.0f) * (1.0f / 60.0f);

	speed.v = vecAddZFree(vecScale3Free(dir.v, wordsFromFloat(amount)), WORDS_CONST_X(0x3d99999a));

	for (int i = 0; i < count; ++i) {
		float x = MB_randRange(-7.0f, 7.0f) * (1.0f / 60.0f);
		float y = MB_randRange(-7.0f, 7.0f) * (1.0f / 60.0f);
		float z = MB_randRange(-7.0f, 7.0f) * (1.0f / 60.0f);
		s128 xy, zw;
		// As in floatsJoinXy, reserve the two input registers, loading x first.
		int xBits, yBits;
		MMI_OP("pextlw %2, %4, %3" : "=r"(xBits), "=r"(yBits), "=r"(xy) : "r"(x), "r"(y));
		MMI_OP("pextlw %0, $0, %1" : "=r"(zw) : "r"(z));
		s128 variance = wordsJoinXyZw(xy, zw);
		s128 prod;
		VU0_OP("vmul.xyzw %0, %1, %2" : "=j"(prod) : "j"(variance), "j"(dir.v));
		s32 acc;
		VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(prod));
		VU0_OP("vmaddz.x %0, %1, %0z" : "+j"(prod) : "j"(vecOneFree()), "l"(acc));
		s128 saved[1];
		saved[0] = prod;
		// Reflect offsets pointing along the barrel direction.
		if (vecXFloatVu(saved[0]) > 0.0f)
			variance = vecNeg3Free(variance);
		sparkVel.v = vecAdd3Free(speed.v, variance);
		vec4 origin = pos;
		MB_randSphere(sparkPos, 0.0f, 0.1f);
		sparkPos.v = vecAdd3Free(sparkPos.v, origin.v);
		SpawnPart_029(sparkPos, sparkVel, MB_randRangeInt(30, 60), 0.005f, 0.0f, 0x804065ff, 1);
	}
}

vec4 MB_SlerpVectors(vec4, vec4, float, bool);

static inline s128 strandLengthSq(s128 v, s128 one)
{
	s128 sq = vecProductFree(v, v);
	s32 acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
	s128 len;
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(len) : "j"(one), "j"(sq), "l"(acc));
	return len;
}

static inline void strandNormalize(s128 &v, s128 one, s128 *saved)
{
	// A zero-length vector stays zero instead of being scaled by Q.
	s128 len = strandLengthSq(v, one);
	int q;
	saved[0] = len;
	VU0_OP("vrsqrt Q, vf0w, %1x" : "=h"(q) : "j"(len));
	if (vecBitsFree(len)) {
		VU0_ASM("vwaitq" : : "h"(q));
		s128 r = v;
		VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(r), "+h"(q));
		v = r;
	} else {
		v = saved[1] = vecZero3Free();
	}
}

GAME_SECTION(M8340_FX_UpdateTangent)
void M8340_FX_UpdateTangent(FXU_CubicPoint *endPoints, int index, vec4 node, vec4 inner, float length, float emphasis)
{
	s128 saved[2];
	vec4 delta, toward;
	delta.v = vecSub3Free(node.v, inner.v);

	strandNormalize(delta.v, vecOneFree(), saved);
	s128 sq = strandLengthSq(delta.v, vecOneFree());
	saved[0] = sq;
	if (vecXFloatVu(sq) < 0.1f)
		return;

	endPoints[index].vTangent.v = vecScale3Free(delta.v, wordsFromFloat(length));
	toward.v = vecSub3Free(endPoints[index ^ 1].pos.v, endPoints[index].pos.v);
	strandNormalize(toward.v, vecOneFree(), saved);
	s128 v = MB_SlerpVectors(endPoints[index].vTangent, toward, emphasis, false).v;
	endPoints[index].vTangent.v = v;
	endPoints[index].vTangent.v = vecScale3Free(v, vecFromBitsFree((s64)*(int *)&length));
}

PartInstance *SpawnPart_053(vec4 &, int, float, float, int, int, int, vec4, float, int);
void GetMobyJointWorld(moby *, int, vec4 &);

GAME_SECTION(M8340_FX_UpdateGunStrand)
void M8340_FX_UpdateGunStrand(moby *pMoby, FXU_CubicPoint *endPoints, vec4 start, vec4 barrel, vec4 end, vec4 mine)
{
	endPoints[0].pos = start;
	endPoints[1].pos = end;
	s128 zero;
	MMI_OP("por %0, $0, $0" : "=r"(zero));
	vec4 vel;
	vel.v = zero;
	SpawnPart_053(start, 2, 0.4f, 0.4f, M8340_iGunCoreColor[0], 0, MB_rand(5), vel, 0.0f, 0);
	SpawnPart_053(end, 2, 0.4f, 0.4f, M8340_iGunCoreColor[0], 0, MB_rand(5), vel, 0.0f, 0);
	vec4 inner;
	GetMobyJointWorld(pMoby, 0, inner);
	M8340_FX_UpdateTangent(endPoints, 0, start, barrel, 1.4f, 0.0f);
	M8340_FX_UpdateTangent(endPoints, 1, end, mine, 1.4f, -0.25f);
}

extern COLLOUTPUT CollOutput;
int FastDecTimer___dupe4(char &);
int CollLine_Fix(vec4 *, vec4 *, int, moby *, void *);

GAME_SECTION(M8340_FX_UpdateGroundStrand)
void M8340_FX_UpdateGroundStrand(moby *pMoby, FXU_CubicPoint *endPoints, vec4 vStartPos, char &lifeTimer, char &waitTimer)
{
	update8340_t *pVar = (update8340_t *)pMoby->pVar;
	s128 saved[2];
	vec4 vCollStart, vCollEnd, vGroundNormal, joint, x, y, offset;
	s128 endValue;

	endPoints[0].pos = vStartPos;
	if (!FastDecTimer___dupe4(waitTimer) || *(u8 *)&lifeTimer)
		return;
	Hero *pHero = pVar->pUser;
	lifeTimer = MB_randRangeInt(10, 20);
	if (pVar->loadedMine)
		GetMobyJointWorld(pVar->loadedMine, MB_randRangeInt(0, 2), vStartPos);

	// Move from the joint along the two horizontal axes before tracing vertically.
	mtx4 *m = &pHero->mtx;
	x = m->m_v0;
	float dx = MB_randRange(-0.4f, 3.0f);
	offset.v = vecAdd3Free(vStartPos.v, vecScale3Free(x.v, wordsFromFloat(dx)));
	y = m->m_v1;
	float dy = MB_randRange(-1.5f, 1.5f);
	s128 point = vecAdd3Free(offset.v, vecScale3Free(y.v, wordsFromFloat(dy)));
	vCollStart.v = point;
	vCollEnd.v = vecAdd3Free(point, vecScale3Free(m->m_v2.v, WORDS_CONST_X(0xc0a00000)));
	vCollStart.v = vecAdd3Free(point, vecScale3Free(m->m_v2.v, WORDS_CONST_X(0x40a00000)));
	if (CollLine_Fix(&vCollStart, &vCollEnd, 2, (moby *)pVar->pUser, 0)) {
		// Trace from the origin to the ground hit and normalize the contact normal.
		vec4 *hit = &CollOutput.ip;
		vCollStart = vStartPos;
		vCollEnd = *hit;
		CollLine_Fix(&vCollStart, &vCollEnd, 2, (moby *)pVar->pUser, 0);
		vGroundNormal = CollOutput.normal;
		endValue = hit->v;
		strandNormalize(vGroundNormal.v, vecOneFree(), saved);
	} else {
		vGroundNormal = m->m_v2;
		endValue = vCollEnd.v;
	}
	vec4 vEndPos;
	vEndPos.v = endValue;
	endPoints[1].pos = vEndPos;
	if (pVar->loadedMine)
		joint = pVar->loadedMine->pos;
	else
		GetMobyJointWorld(pMoby, 1, joint);
	M8340_FX_UpdateTangent(endPoints, 0, vStartPos, joint, 1.3f, -1.0f);
	vec4 normalPos;
	normalPos.v = vecAdd3Free(vEndPos.v, vGroundNormal.v);
	M8340_FX_UpdateTangent(endPoints, 1, normalPos, vEndPos, 1.25f, -0.25f);
}


GAME_SECTION(M8340_FX_ResetAirStrand) void M8340_FX_ResetAirStrand(vec4 *airArc, FXU_CubicPoint *endPoints)
{
	vec4 saved[2], vRotAxis, q, axis;
	MB_randSphere(vRotAxis, 1.0f, 1.0f);
	MB_randSphere(airArc[0], 0.7f, 0.7f);
	float theta = MB_randRange(1.25f, 2.0f);

	// Normalize the rotation axis, retaining zero for a degenerate sample.
	s128 v = vRotAxis.v;
	register s128 one __asm__("vf2") = vecOne();
	register s128 sq __asm__("vf3") = vecSquare(v);
	s128 src = airArc[0].v;
	int acc;
	VU0_ASM("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(sq));
	register float angle __asm__("$f1") = theta;
	VU0_ASM("vmaddz.x %0,%0,%1z" : "+j"(one) : "j"(sq), "l"(acc));
	vec4 *rv = &airArc[1];
	vec4 *dst = &q;
	vec4 *p = &axis;
	vecStore(p->v, v);
	int bits = vecBits(one);
	saved[0].v = one;
	VU0_ASM("vrsqrt Q,vf0w,%0x" : : "j"(one));
	if (bits) {
		qWait();
		p->v = qScale3(p->v);
	} else {
		saved[1].v = vecZero3Free();
		axis.v = saved[1].v;
	}

	// Build the half-angle quaternion with negative cosine in W.
	register float coeff __asm__("$f0") = 0.5f;
	s128 zero;
	VU0_ASM("vsub.xyzw %0,vf0,vf0" : "=j"(zero));
	s128 rot = vecLoad(axis.v);
	const int sqrt2 = 0x3fb504f3;
	int half;
	FLOAT_BITS_REG(half, angle * coeff);
	s128 scale = vecFromBitsFree(sqrt2);
	s128 arg = vecFromBits(half);
	register int low __asm__("$4") = fastZero();
	s64 hi = (s64)low << 32;
	s128 pair = vecSinCos(arg);
	register s128 clear __asm__("$2");
	MMI_ASM("pcpyld %0, %1, $0" : "=r"(clear) : "r"(hi));
	s128 sc = vecFromBitsFree(pair);
	rot = vecScale3Free(rot, sc);
	VU0_OP("vsuby.w %0,%1,%2y" : "+j"(rot) : "j"(zero), "j"(sc));
	dst->v = rot;

	// Rotate the initial direction into the second arc point.
	s128 quat = vecLoadFree(q.v);
	VU0_OP("vmulx.xyzw %0,%0,%1x" : "+j"(quat) : "j"(scale));
	VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(quat), "j"(src));
	VU0_OP("vmsubaw.xyz ACC,%1,%2w" : "+l"(acc) : "j"(src), "j"(quat));
	register s128 mid __asm__("vf2");
	VU0_OP("vopmsub.xyz %0,%1,%2" : "=j"(mid) : "j"(src), "j"(quat), "l"(acc));
	VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(quat), "j"(mid));
	VU0_OP("vmaddaw.xyz ACC,%1,vf0w" : "+l"(acc) : "j"(src));
	VU0_OP("vopmsub.xyz %0,%1,%2" : "+j"(src) : "j"(mid), "j"(quat), "l"(acc));
	rv->v = src;

	// Restart interpolation at zero.
	register s128 w __asm__("vf2");
	w = vecFromBitsFree(clear);
	s128 a = airArc[0].v;
	VU0_OP("vmove.w %0,%1" : "+j"(a) : "j"(w));
	airArc[0].v = a;
}

GAME_SECTION(M8340_FX_UpdateAirStrand) void M8340_FX_UpdateAirStrand(moby *pMoby, vec4 vStartPos, vec4 *airArc, float fStepInc, FXU_CubicPoint *endPoints)
{
	// The rotated target, start position and tangent remain live across the slerp.
	vec4 tmp[3];
	tmp[1] = vStartPos;
	if (((vec4f *)airArc)->w >= 1.0f)
		M8340_FX_ResetAirStrand(airArc, endPoints);

	register s128 a __asm__("vf1");
	VU0_OP("lqc2 %0,0(%1)" : "=j"(a) : "r"(airArc), "m"(airArc[0].v));
	mtx3 *r = &pMoby->rMtx;
	register int normalized __asm__("$6") = 0;
	register s128 x __asm__("vf6") = r->m_v0.v;
	s128 y = r->m_v1.v;
	s128 z = r->m_v2.v;
	int acc;
	VU0_OP("vmulax.xyzw ACC,%1,%2x" : "=l"(acc) : "j"(x), "j"(a));
	VU0_OP("vmadday.xyzw ACC,%1,%2y" : "+l"(acc) : "j"(y), "j"(a));
	VU0_OP("vmaddaz.xyzw ACC,%1,%2z" : "+l"(acc) : "j"(z), "j"(a));
	s128 b = airArc[1].v;
	s128 from;
	VU0_OP("vmaddw.xyzw %0,vf0,%1w" : "=j"(from) : "j"(a), "l"(acc));

	// W of the first arc direction carries the interpolation parameter.
	register s128 bits __asm__("$4");
	VU0_ASM("qmfc2.ni %0,%1" : "=r"(bits) : "j"(a));
	register s128 hi __asm__("$3");
	hi = wordsJoinHigh(bits, bits);
	register s128 lo __asm__("$2");
	MMI_ASM("prot3w %0,%1" : "=r"(lo) : "r"(hi));
	float f;
	MMI_OP("mtc1 %1,%0" : "=f"(f) : "r"(lo));

	VU0_OP("vmulax.xyzw ACC,%1,%2x" : "=l"(acc) : "j"(x), "j"(b));
	VU0_OP("vmadday.xyzw ACC,%1,%2y" : "+l"(acc) : "j"(y), "j"(b));
	VU0_OP("vmaddaz.xyzw ACC,%1,%2z" : "+l"(acc) : "j"(z), "j"(b));
	register s128 to __asm__("vf1");
	VU0_OP("vmaddw.xyzw %0,vf0,%1w" : "=j"(to) : "j"(b), "l"(acc));
	register s128 start __asm__("$2") = tmp[1].v;
	endPoints[0].pos.v = start;
	vec4 vFrom;
	vFrom.v = from;
	vecStore(tmp[0].v, to);
	VU0_OP("vsub.xyz %0,%0,%1" : "+j"(from) : "j"(to));
	vecStore(tmp[2].v, from);

	s128 raw = MB_SlerpVectors(vFrom, tmp[0], f, normalized).v;
	register s128 diff __asm__("vf3") = vecLoad(tmp[2].v);
	register s128 result __asm__("vf2");
	VU0_ASM("qmtc2.ni %1,%0" : "=j"(result) : "r"(raw));
	register int fb __asm__("$3");
	FLOAT_BITS_ORDERED(fb, fStepInc);
	register int wide __asm__("$2") = fb;
	endPoints[1].pos.v = result;
	// Keep the tangent store ahead of the start-position reload.
	*(volatile s128 *)&endPoints[1].vTangent.v = diff;
	s128 base = *(volatile s128 *)&tmp[1].v;
	result = vecAdd3Free(result, base);
	endPoints[1].pos.v = result;
	endPoints[0].vTangent.v = tmp[0].v;

	register s128 step __asm__("vf2");
	VU0_OP("qmtc2.ni %1,%0" : "=j"(step) : "r"(wide));
	s128 v = airArc[0].v;
	VU0_OP("vaddx.w %0,%0,%1x" : "+j"(v) : "j"(step));
	airArc[0].v = v;
}

extern void *pRegistered_PostDraws;
void RegisterDrawFunction(void *&, void (*)(moby *), moby *);
void M8340_PostFX_Draw(moby *);
void M8340_FX_UpdateGroundStrand(moby *, FXU_CubicPoint *, vec4, char &, char &);

void M8340_FX_UpdateReadyLightning(moby *) __asm__("FUN_0041d388");
GAME_SECTION(FUN_0041d388)
void M8340_FX_UpdateReadyLightning(moby *pMoby)
{
	update8340_t *pVar = (update8340_t *)pMoby->pVar;
	if (!pVar->loadedMine || pVar->loadedMine->oClass != 4249)
		return;
	if (pMoby->alpha >= 64) {
		vec4 barrel, start, end;
		GetMobyJointWorld(pMoby, 0, barrel);
		GetMobyJointWorld(pMoby, 2, start);
		GetMobyJointWorld(pVar->loadedMine, 0, end);
		M8340_FX_UpdateGunStrand(pMoby, pVar->gun_endPoints[0], start, barrel, end, pVar->loadedMine->pos);
		GetMobyJointWorld(pMoby, 3, start);
		GetMobyJointWorld(pVar->loadedMine, 1, end);
		M8340_FX_UpdateGunStrand(pMoby, pVar->gun_endPoints[1], start, barrel, end, pVar->loadedMine->pos);
		GetMobyJointWorld(pMoby, 4, start);
		GetMobyJointWorld(pVar->loadedMine, 2, end);
		M8340_FX_UpdateGunStrand(pMoby, pVar->gun_endPoints[2], start, barrel, end, pVar->loadedMine->pos);
		M8340_FX_UpdateGroundStrand(pMoby, pVar->groundArcA_endPoints, pVar->loadedMine->pos,
			pVar->groundArcLifeTimer1, pVar->groundArcWaitTimer1);
		M8340_FX_UpdateGroundStrand(pMoby, pVar->groundArcB_endPoints, pVar->loadedMine->pos,
			pVar->groundArcLifeTimer2, pVar->groundArcWaitTimer2);
		M8340_FX_UpdateAirStrand(pMoby, pVar->loadedMine->pos, pVar->airArcA, 0.03f, pVar->airArcA_endPoints);
		M8340_FX_UpdateAirStrand(pMoby, pVar->loadedMine->pos, pVar->airArcB, 0.07f, pVar->airArcB_endPoints);
	}
	RegisterDrawFunction(pRegistered_PostDraws, M8340_PostFX_Draw, pMoby);
}

GAME_SECTION(M8340_FX_InitStrand) void M8340_FX_InitStrand(FXU_CubicPoint *endPoints, int *coreColor, int *glowColor)
{
	CubicLine_Init((char *)&FXSpawn + 8, endPoints, 2, &M8340_MineGunStyle, 1);
	for (int iPoint = 0; iPoint < 2; iPoint++) {
		endPoints[iPoint].bFadeEnd = 0;
		endPoints[iPoint].iNumSkipPoints = 0;
		endPoints[iPoint].iCoreRGBA = coreColor[iPoint];
		endPoints[iPoint].iGlowRGBA = glowColor[iPoint];
	}
}

GAME_SECTION(M8340_FX_InitLightning) void M8340_FX_InitLightning(moby *pMoby)
{
	update8340_t *pVar = (update8340_t *)pMoby->pVar;
	M8340_FX_InitStrand(pVar->gun_endPoints[0], M8340_iGunCoreColor, M8340_iGunGlowColor);
	M8340_FX_InitStrand(pVar->gun_endPoints[1], M8340_iGunCoreColor, M8340_iGunGlowColor);
	M8340_FX_InitStrand(pVar->gun_endPoints[2], M8340_iGunCoreColor, M8340_iGunGlowColor);
	M8340_FX_InitStrand(pVar->groundArcA_endPoints, M8340_iGroundCoreColor, M8340_iGroundGlowColor);
	M8340_FX_InitStrand(pVar->groundArcB_endPoints, M8340_iGroundCoreColor, M8340_iGroundGlowColor);
	M8340_FX_InitStrand(pVar->airArcA_endPoints, M8340_iGroundCoreColor, M8340_iGroundGlowColor);
	M8340_FX_InitStrand(pVar->airArcB_endPoints, M8340_iGroundCoreColor, M8340_iGroundGlowColor);
	register s128 bits __asm__("$3") = WORDS_CONST_X(0x3f800000);
	register s64 hi __asm__("$2") = (s64)bits << 32;
	register s128 arcA __asm__("vf2") = vecLoad(pVar->airArcA[0].v);
	register s128 one __asm__("$3");
	MMI_OP("pcpyld %0, %1, $0" : "=r"(one) : "r"(hi));
	register s128 arcB __asm__("vf1") = vecLoad(pVar->airArcB[0].v);
	s128 w = vecFromBitsFree(one);
	arcA = vecCopyWFree(arcA, w);
	arcB = vecCopyWFree(arcB, w);
	pVar->airArcA[0].v = arcA;
	pVar->airArcB[0].v = arcB;
}

extern mineGunStyle M8340_MineGunGroundArcStyle __asm__("D_3CD700");

GAME_SECTION(M8340_DrawGroundArc)
void M8340_DrawGroundArc(moby *pMoby, FXU_CubicPoint *endPoints, char &lifeTimer, char &waitTimer)
{
	int enabled = !FastDecTimer___dupe4(lifeTimer);
	s128 end = endPoints[1].pos.v;
	s128 one = vecOneFree();
	s128 diff = vecSub3Free(endPoints[0].pos.v, end);
	s128 sum = vecSum3Free(one, vecMul4Free(diff, diff));
	s128 distance[1];
	distance[0] = sum;
	int near = vecXFloatVu(distance[0]) < 7.0f;
	u8 &wait = (u8 &)waitTimer;
	if (enabled && !wait && near) {
		CubicLine_Draw((char *)&FXSpawn + 8, endPoints, 2, &M8340_MineGunGroundArcStyle, 1.0f);
		s128 zero;
		/* Read the hardware zero register to keep the velocity clear after the draw. */
		register s128 zeroReg __asm__("$0");
		MMI_OP("por %0, %1, %1" : "=r"(zero) : "r"(zeroReg));
		vec4 vel;
		vel.v = zero;
		SpawnPart_053(endPoints[1].pos, 2, 0.15f, 0.15f, 0x7fff4040, 0, MB_rand(5), vel, 0.0f, 0);
	} else if ((!enabled && !wait) || (enabled && !near))
		waitTimer = MB_randRangeInt(3, 13);
}

GAME_SECTION(M8340_DrawGroundArcs) void M8340_DrawGroundArcs(moby *pMoby)
{
	if (pMoby && pMoby->state != 0xfe && pMoby->state != 0xfd) {
		update8340_t *pVar = (update8340_t *)pMoby->pVar;
		M8340_DrawGroundArc(pMoby, pVar->groundArcA_endPoints, pVar->groundArcLifeTimer1, pVar->groundArcWaitTimer1);
		M8340_DrawGroundArc(pMoby, pVar->groundArcB_endPoints, pVar->groundArcLifeTimer2, pVar->groundArcWaitTimer2);
	}
}

GAME_SECTION(M8340_DrawBeams) void M8340_DrawBeams(moby *pMoby)
{
	update8340_t *pVar = (update8340_t *)pMoby->pVar;
	CubicLine_Draw((char *)&FXSpawn + 8, pVar->gun_endPoints[0], 2, &M8340_MineGunStyle, 1.0f);
	CubicLine_Draw((char *)&FXSpawn + 8, pVar->gun_endPoints[1], 2, &M8340_MineGunStyle, 1.0f);
	CubicLine_Draw((char *)&FXSpawn + 8, pVar->gun_endPoints[2], 2, &M8340_MineGunStyle, 1.0f);
	M8340_DrawGroundArcs(pMoby);
	CubicLine_Draw((char *)&FXSpawn + 8, pVar->airArcA_endPoints, 2, &M8340_MineGunAirArcStyle, 1.0f);
	CubicLine_Draw((char *)&FXSpawn + 8, pVar->airArcB_endPoints, 2, &M8340_MineGunAirArcStyle, 1.0f);
}

float FastWrapRot(float);
float FastSin(float);
void DrawShellEdgeFaded(void *, mtx4 &, int, float, int, int, int, float, float);

GAME_SECTION(M8340_DrawShell)
void M8340_DrawShell(moby *pMoby)
{
	update8340_t *pVar = (update8340_t *)pMoby->pVar;
	mtx4 mineMtx4;
	pVar->fShellPulse += 0.08f;
	float fPulseSin = FastSin(FastWrapRot(pVar->fShellPulse));
	float fShellScalar = 0.65f;
	float fColorFluc = 20.0f;
	fShellScalar = fPulseSin * 0.055f + fShellScalar;
	s128 size = wordsFromFloat(fShellScalar);
	mineMtx4.m_v0.v = vecScale3Free(pVar->loadedMine->rMtx.m_v0.v, size);
	mineMtx4.m_v1.v = vecScale3Free(pVar->loadedMine->rMtx.m_v1.v, size);
	mineMtx4.m_v2.v = vecScale3Free(pVar->loadedMine->rMtx.m_v2.v, size);
	mineMtx4.m_v3 = pVar->loadedMine->pos;
	fColorFluc = 40.0f - fPulseSin * fColorFluc;
	u32 iShellColor = ((u32)(0x7f - (int)fColorFluc) << 24) | 0x804080;
	fColorFluc = 80.0f - fPulseSin * 40.0f;
	iShellColor = (0x80 - (int)fColorFluc) | (iShellColor & 0xffffff00);
	DrawShellEdgeFaded((char *)&FXSpawn + 8, mineMtx4, 0x25, 1.0f, iShellColor, 10, 0, 0.75f, -2.0f);
}

extern int gCurrentCameraIndex;
LocalHero *GB_GetLocalHeroFromHero(Hero *);
void WPN_DrawReticule(vec4 &, vec4 &, float, int *, int, LocalHero *);

GAME_SECTION(M8340_PostFX_Draw)
void M8340_PostFX_Draw(moby *pMoby)
{
	if (!pMoby || pMoby->state == 0xfe || pMoby->state == 0xfd)
		return;
	update8340_t *pVar = (update8340_t *)pMoby->pVar;
	Hero *player = pVar->pUser;
	if (pMoby->alpha >= 64)
		M8340_DrawBeams(pMoby);
	moby *mine = pVar->loadedMine;
	if (!mine || mine->state == 0xfe || mine->state == 0xfd || mine->oClass != 4249)
		return;
	if (pMoby->alpha >= 64)
		M8340_DrawShell(pMoby);
	if (!player || !player->isLocal || ((int (**)(Hero *))player->__vtable)[19](player) != gCurrentCameraIndex)
		return;
	if (pMoby->state == 4 && pVar->pUser->state != HERO_STATE_DOUBLE_JUMP && pVar->pReticule && player->isLocal && pVar->trajCollided) {
		update9475_t *ret = (update9475_t *)pVar->pReticule->pVar;
		WPN_DrawReticule(ret->vReticulePos, ret->vReticuleNorm, 1.0f, 0, 1, GB_GetLocalHeroFromHero(player));
	}
}

static inline void addStrandOffset(s128 *v, const s128 *other)
{
	*v = vecAdd3Free(*v, *other);
}

extern int worldUpdateTime;
s128 Lerp___dupe3(s128, s128, float);

static inline s128 strandSum(const s128 &a, s128 b)
{
	s128 result = a;
	addStrandOffset(&result, &b);
	return result;
}

GAME_SECTION(M8340_FX_UpdateFiringLightning)
void M8340_FX_UpdateFiringLightning(moby *pMoby, bool bFirstFrame)
{
	update8340_t *pVar = (update8340_t *)pMoby->pVar;
	// The two empty countdowns are the retail vec4[3] constructor loops.
	vec4 points[6]; // Piston positions at 0x00, strand endpoints at 0x30.
	for (int j = 2; j != -1; --j) {}
	for (register int k __asm__("$2") = 2; k != -1; --k) {}

	vec4 barrel;
	GetMobyJointWorld(pMoby, 0, barrel);
	GetMobyJointWorld(pMoby, 2, points[0]);
	GetMobyJointWorld(pMoby, 3, points[1]);
	GetMobyJointWorld(pMoby, 4, points[2]);
	if (bFirstFrame || worldUpdateTime == worldUpdateTime / 4 * 4) {
		vec4 offset;
		s128 scale = WORDS_CONST_X(0x3ecccccd);

		MB_randSphere(offset, 0.0f, 0.7f);

		s128 place = vecLoadFree(pMoby->rMtx.m_v0.v);
		register s128 ahead __asm__("vf2");
		VU0_OP("qmtc2.ni %1,%0" : "=j"(ahead) : "r"(WORDS_CONST_X(0x3f666666)));
		place = vecScale3Free(place, ahead);
		register s128 delta __asm__("vf2");
		VU0_OP("lqc2 %0,%1" : "=j"(delta) : "m"(offset.v));
		place = vecAdd3Free(place, delta);
		pVar->gunArc[2].v = place;

		MB_randSphere(offset, 0.0f, 0.7f);
		pVar->gunArc[0].v = Lerp___dupe3(points[0].v, points[2].v, 0.5f);
		place = vecSub3Free(pVar->gunArc[0].v, points[1].v);
		place = vecScale3Free(place, scale);
		place = strandSum(place, offset.v);
		pVar->gunArc[0].v = place;

		MB_randSphere(offset, 0.0f, 0.7f);
		pVar->gunArc[1].v = Lerp___dupe3(points[1].v, points[2].v, 0.5f);
		place = vecSub3Free(pVar->gunArc[1].v, points[0].v);
		place = vecScale3Free(place, scale);
		place = strandSum(place, offset.v);
		pVar->gunArc[1].v = place;
	}

	for (int i = 0; i < 3; ++i) {
		s128 middle = points[i].v;
		addStrandOffset(&middle, &pVar->gunArc[i].v);
		points[i + 3].v = middle;
		M8340_FX_UpdateGunStrand(pMoby, pVar->gun_endPoints[i], points[i], barrel, points[i + 3], barrel);
	}

	M8340_FX_UpdateGroundStrand(pMoby, pVar->groundArcA_endPoints, points[MB_rand(3)],
		pVar->groundArcLifeTimer1, pVar->groundArcWaitTimer1);
	M8340_FX_UpdateGroundStrand(pMoby, pVar->groundArcB_endPoints, points[MB_rand(3)],
		pVar->groundArcLifeTimer2, pVar->groundArcWaitTimer2);
	M8340_FX_UpdateAirStrand(pMoby, points[MB_rand(3)], pVar->airArcA, 0.03f, pVar->airArcA_endPoints);
	M8340_FX_UpdateAirStrand(pMoby, points[MB_rand(3)], pVar->airArcB, 0.07f, pVar->airArcB_endPoints);
	RegisterDrawFunction(pRegistered_PostDraws, M8340_PostFX_Draw, pMoby);
}

static inline float mineParticleScale(float radius)
{
	register float size __asm__("$f12") = 210000.0f;
	return radius * size;
}


GAME_SECTION(M8340_FX_MineBasic)
void M8340_FX_MineBasic(moby *pMoby, bool bDrawBarrelParts, bool bDrawSparks)
{
	vec4 vInnerBarrel, vPartPos, vPartVel;
	GetMobyJointWorld(pMoby, 0, vInnerBarrel);
	register s128 zero __asm__("$0");
	vPartVel.v = zero;
	for (int i = 2; i < 5; ++i) {
		if (bDrawSparks) {
			GetMobyJointWorld(pMoby, i, vPartPos);
			SpawnPart_053(vPartPos, 2, 0.4f, 0.4f, M8340_iGunCoreColor[0], 0, MB_rand(5), vPartVel, 0.0f, 0);

			// Normalize the joint offset, keeping a zero direction at the barrel center.
			s128 from = vInnerBarrel.v;
			vec4 direction;
			direction.v = vecSub3Free(vPartPos.v, from);
			s128 *v = &direction.v;
			s128 saved[2];
			s128 sq = vecSquareFree(*v);
			int acc;
			VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
			s128 sum = sq;
			VU0_OP("vmaddz.x %0, %1, %0z" : "+j"(sum) : "j"(vecOneFree()), "l"(acc));
			int bits = vecBitsFree(sum);
			saved[0] = sum;
			VU0_OP("vrsqrt Q,vf0w,%0x" : : "j"(sum));
			if (bits) {
				qWait();
				*v = qScale3(*v);
			} else {
				saved[1] = vecZero3Free();
				direction.v = saved[1];
			}
			M8340_FX_SpawnSparks(pMoby, vPartPos, direction);
		}
	}
	if (bDrawBarrelParts) {
		mtx3 *axes = &pMoby->rMtx;
		for (int i = 0; i < 1; ++i) {
			MB_randSphere(vPartPos, 0.0f, 0.25f);
			vPartPos.v = vecAdd3Free(vPartPos.v, vInnerBarrel.v);
			MB_randSphere(vPartVel, 0.0f, 0.25f);
			s128 step = vecAdd3Free(vPartVel.v, axes->m_v1.v);
			float speed = MB_randRange(2.4f, 15.0f);
			register float dt __asm__("$f1") = 0.016666668f;
			float scale = speed * dt;
			vPartVel.v = vecScale3Free(vecScale3Free(step, WORDS_CONST_X(0xbf800000)), wordsFromFloat(scale));
			// SN GCC evaluates these random arguments in retail call order.
			PartInstance *part = SpawnPart_127(vPartPos, vPartVel, MB_randRangeInt(13, 23), MB_randRangeInt(-2, 2),
				MB_rand(3) ? M8340_iGunCoreColor[0] : 0x7f002fff, M8340_iGunCoreColor[MB_rand(2)],
				mineParticleScale(MB_randRange(0.15f, 0.25f)), 0.1f, 15.0f, 0);
			if (part)
				part->tex = PartClassTexs[53][0];
		}
	}
}

void GadgetAmmoSub(GadgetBox *, s32, s32);
s32 NumModActive(GadgetBox *, s32, s32);
void M4249_Detonate(moby *, Hero *, char) __asm__("FUN_00415f40");
void MB_setState(moby *, int, int);

GAME_SECTION(M8340_DetonateLoadedMine) void M8340_DetonateLoadedMine(moby *pMoby)
{
	update8340_t *pVar = (update8340_t *)pMoby->pVar;
	if (pVar->pUser) {
		moby *loadedMine = pVar->loadedMine;
		GadgetAmmoSub(pVar->pUser->pGadgetBox, 6, 1);
		M4249_Detonate(loadedMine, pVar->pUser, 1);

		update8340_t *state = (update8340_t *)pMoby->pVar;
		float fShotsPerSec = GadgetBox::GetGadgetDef(6, 0).shotsPerSec1;
		int iNumSpeedMods = NumModActive(state->pUser->pGadgetBox, 6, MOD_BSC_SPEED);
		if (iNumSpeedMods)
			fShotsPerSec *= 1.0f - iNumSpeedMods * 0.05f;
		fShotsPerSec *= 2.0f;
		state->nextThrowTimer = (short)(fShotsPerSec * 60.0f);
		state->nextLoadTimer = (short)(state->nextThrowTimer * 0.85f);
		state->pUser->timers.gadgetRefire = fShotsPerSec;
		pVar->loadedMine = 0;
		MB_setState(pMoby, 6, -1);
	}
}

extern s32 g_gameType;
extern vec4 CollOutputIP;
void GetMobyJointMatrix(moby *, int, mtx4 &);
int CollSphere_Fix(vec4 *, int, moby *, float);
int MB_isCrate(moby *);
int M4249_IsMobyAnEnemy(int, moby *, Guber *);

static inline int mineIgnores(moby *pMoby, moby *target)
{
	update8340_t *pVar = (update8340_t *)pMoby->pVar;
	int skip = false;
	int type = target->oClass;
	if (type == 0x1388 || type == 0x15ee || type == 0x2094 || type == 0x2075 ||
		type == 0x268b || type == 0x10c3 || type == 0x253a || type == 0x261f ||
		type == 0x2628 || type == 0x1a27 || target == pVar->pUser->pMoby)
		skip = true;
	return skip & 0xff;
}

static inline int mineExceedsSpeed(s128 v, float speed, s128 one, s128 *saved)
{
	s128 sq = vecProductFree(v, v);
	s32 acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
	VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(sq), "l"(acc));
	saved[0] = one;
	int flag = 1;
	if (!(vecXFloatVu(saved[0]) > speed * speed))
		flag = 0;
	return flag & 0xff;
}

static inline s128 mineLimitVelocity(s128 v, float speed, s128 one, s128 *saved)
{
	int bits;
	FLOAT_BITS_REG(bits, speed);
	s128 scale = vecFromBitsFree(bits);
	s128 r = v;
	s128 sum = strandLengthSq(r, one);
	int q;
	VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(sum)) {
		VU0_ASM("vwaitq" : : "h"(q));
		r = qScale3Free(v);
	} else {
		r = vecClear3Free(r);
	}
	return r;
}

static inline float mineOffsetLength(s128 squared, s128 one, s128 *saved)
{
	s128 sum;
	int acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(squared));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(one), "j"(squared), "l"(acc));
	int q;
	VU0_ASM("vsqrt Q, %1x" : "=h"(q) : "j"(sum));
	saved[0] = sum;
	VU0_ASM("vwaitq" : : "h"(q));
	s128 length;
	VU0_OP("vaddq.x %0, vf0, Q" : "=j"(length) : "h"(q));
	saved[1] = length;
	return vecXFloatVu(saved[1]);
}

bool M8340_UpdateMinePos(moby *pMoby) __asm__("FUN_0041e3b0");
GAME_SECTION(FUN_0041e3b0)
bool M8340_UpdateMinePos(moby *pMoby)
{
	update8340_t *pVar = (update8340_t *)pMoby->pVar;
	moby *loadedMine;
	if (pVar->loadedMine && pVar->loadedMine->oClass != 4249) {
		pVar->loadedMine = 0;
		goto fail;
	}
	loadedMine = pVar->loadedMine;
	if (!loadedMine)
		goto fail;

	{
		mtx4 innerMtx;
		s128 saved[2];
		vec4 piston[3];
		// Ray start, end and collision direction. Placement holds the load position and hero up axis.
		vec4 ray[3], placement[2];
		GetMobyJointMatrix(pMoby, 1, innerMtx);
		GetMobyJointWorld(pMoby, 2, piston[0]);
		GetMobyJointWorld(pMoby, 3, piston[1]);
		GetMobyJointWorld(pMoby, 4, piston[2]);
		if (pMoby->alpha < 64)
			loadedMine->alpha = 0;
		else if (!pVar->level10)
			loadedMine->alpha = 128;

		// Place the mine behind the barrel joint and cast from 2.5 units above it to one below.
		register Hero *user __asm__("$2") = pVar->pUser;
		register int backBits __asm__("$3") = 0xbf800000;
		register float margin __asm__("$f1") = 0.04f;
		register s128 back __asm__("vf2");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(back) : "r"(backBits));
		register s128 upBits __asm__("$2") = user->mtx.m_v2.v;
		register int distBits __asm__("$3") = *(int *)&pVar->fLoadDist;
		register s128 offset __asm__("vf1") = vecLoad(innerMtx.m_v1.v);
		vec4 *pStart = &ray[0];
		VU0_OP("sq %1, %0" : "=m"(placement[1].v) : "r"(upBits));
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(offset) : "j"(back));
		register int factorBits __asm__("$2") = 0x3fc00000;
		register s128 distance __asm__("vf3");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(distance) : "r"(distBits));
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(offset) : "j"(distance));
		register s128 down __asm__("vf4") = vecLoad(placement[1].v);
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(distance) : "r"(factorBits));
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(down) : "j"(back));
		register s128 loadBits __asm__("$2") = innerMtx.m_v3.v;
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(offset) : "j"(distance));
		vec4 *pEnd = &ray[1];
		register vec4 *castStart __asm__("$4") = pStart;
		register s128 pos __asm__("vf3");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(pos) : "r"(loadBits));
		VU0_ASM("sq %1, %0" : "=m"(placement[0].v) : "r"(loadBits));
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(pos) : "j"(offset));
		int bits = 0x40200000;
		register s128 factor __asm__("vf1");
		VU0_ASM("sqc2 %1, %0" : "=m"(placement[0].v) : "j"(pos));
		register vec4 *castEnd __asm__("$5") = pEnd;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(factor) : "r"(bits));
		register int castMask __asm__("$6") = 0x82;
		register s128 rise __asm__("vf3") = vecLoad(placement[1].v);
		register void *castData __asm__("$8") = 0;
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(rise) : "j"(factor));
		register s128 lower __asm__("vf2") = vecLoad(placement[0].v);
		register s128 upper __asm__("vf1") = vecLoadFree(placement[0].v);
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(lower) : "j"(down));
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(upper) : "j"(rise));
		ray[1].v = lower;
		ray[0].v = upper;

		// Smooth both terrain contacts and contacts with other mines.
		float hover = pVar->fMineRad + margin;
		if (CollLine_Fix(castStart, castEnd, castMask, (moby *)pVar->pUser, castData)) {
			register s128 localDir __asm__("vf1") = placement[1].v;
			register s128 radius __asm__("vf2") = vecFromBitsFree(wordsFromFloat(hover));
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(localDir) : "j"(radius));
			register s128 hit __asm__("vf2") = CollOutputIP.v;
			VU0_OP("vadd.xyz %0, %0, %1" : "+j"(hit) : "j"(localDir));
			placement[0].v = Lerp___dupe3(pVar->vMineLoadPos.v, hit, 0.5f);
		}
		if (CollLine_Fix(pStart, pEnd, 1, pMoby, 0) && CollOutput.pMoby && CollOutput.pMoby->oClass == 4249) {
			register s128 hit __asm__("vf1") = CollOutput.ip.v;
			register s128 localDir __asm__("vf3") = placement[1].v;
			register s128 radius __asm__("vf2") = wordsFromFloat(hover);
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(localDir) : "j"(radius));
			VU0_OP("vadd.xyz %0, %0, %1" : "+j"(hit) : "j"(localDir));
			placement[0].v = Lerp___dupe3(pVar->vMineLoadPos.v, hit, 0.5f);
		}

		// Detonate on a live enemy contact. Otherwise push the load position out of the surface.
		if (CollSphere_Fix(&loadedMine->pos, 0x81, loadedMine, hover)) {
			moby *target = CollOutput.pMoby;
			Hero *hero = pVar->pUser;
			if (target && !MB_isCrate(target) && !mineIgnores(pMoby, target) &&
				M4249_IsMobyAnEnemy(hero->mpTeam, target, 0) && pMoby->drawn && hero->hitPoints > 0.0f &&
				(g_gameType != 1 || (pVar->pUser && pVar->pUser->isLocal))) {
				M8340_DetonateLoadedMine(pMoby);
				goto fail;
			}
			if (!target || !mineIgnores(pMoby, target) || pVar->pUser->pMoby == target) {
				ray[2].v = vecSub3Free(placement[0].v, CollOutputIP.v);
				register vec4 *direction __asm__("$4") = &ray[2];
				strandNormalize(direction->v, vecOneFree(), saved);
				s128 hoverBits = wordsFromFloat(hover);
				register s128 hit __asm__("vf1");
				register vec4 *ip __asm__("$3") = &CollOutputIP;
				register s128 localDir __asm__("vf2") = vecLoad(ray[2].v);
				register s128 radius __asm__("vf3");
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(radius) : "r"(hoverBits));
				register float half __asm__("$f20") = 0.5f;
				VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(localDir) : "j"(radius));
				VU0_ASM("lqc2 %0, %1" : "=j"(hit) : "m"(*(volatile s128 *)&ip->v));
				VU0_OP("vadd.xyz %0, %0, %1" : "+j"(hit) : "j"(localDir));
				s128 point = Lerp___dupe3(*(volatile s128 *)&placement[0].v, hit, half);
				s128 loadPos = point;
				vecStoreGprFree(placement[0].v, point);
				register s128 minePos __asm__("$5") = *(volatile s128 *)&loadedMine->pos.v;
				loadedMine->pos.v = Lerp___dupe3(loadPos, minePos, half);
			}
		}

		// Limit the previous velocity before pulling the mine toward its new load position.
		pVar->vMineLoadPos = placement[0];
		update4249_t *mine = (update4249_t *)loadedMine->pVar;
		float maxSpeed = 0.033333335f;
		register s128 unit __asm__("vf2");
		VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(unit));
		s128 one;
		VU0_OP("vmove.xyzw %0, %1" : "=j"(one) : "j"(unit));
		if (mineExceedsSpeed(mine->vel.v, maxSpeed, unit, saved))
			mine->vel.v = mineLimitVelocity(mine->vel.v, maxSpeed, one, saved);
		register s128 current __asm__("vf2") = loadedMine->pos.v;
		s128 delta = placement[0].v;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(delta) : "j"(current));
		s128 amount = vecFromBits(WORDS_CONST_X(0x3e19999a));
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(delta) : "j"(amount));
		register s128 velocity __asm__("vf2") = *(volatile s128 *)&mine->vel.v;
		s128 sq = vecSquare(delta);
		mine->vel.v = vecAdd3Free(velocity, delta);
		if (mineOffsetLength(sq, one, saved) < 2.0f)
			loadedMine->pos = placement[0];
		else
			loadedMine->pos.v = vecAdd3Free(loadedMine->pos.v, mine->vel.v);

		// Both X and Y use the old X rotation in retail.
		float x = FastWrapRot(loadedMine->rot.x + 0.075f);
		float y = FastWrapRot(loadedMine->rot.x + 0.075f);
		float z = FastWrapRot(loadedMine->rot.z + 0.075f);
		vec4f *rot = &loadedMine->rot;
		rot->x = x;
		rot->y = y;
		rot->z = z;
		return true;
	}
fail:
	return false;
}

extern vec4 arr_M8340_DefaultDoubleThrowDir;
vec4 &M8340_DefaultDoubleThrowDir GAME_GP_DATA = arr_M8340_DefaultDoubleThrowDir;

void WPN_MP_CalcProjectileVelocity(Hero *, vec4 &, vec4 &, float, float, float, float, moby *, moby *);
int WPN_CalculateTrajectory(vec4 &, vec4 &, float, vec4 &, vec4 &, moby *, moby **, int *, Hero *, vec4 *, int, int *);

static inline s128 mineSum(s128 product, s128 weight)
{
	int acc;
	s128 sum;
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(product));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
	return sum;
}

static inline float mineDot(s128 a, s128 b)
{
	s128 saved[1];
	saved[0] = mineSum(vecProductFree(a, b), vecOneFree());
	return vecXFloatVu(saved[0]);
}

static inline float mineLength(s128 v)
{
	s128 saved[2];
	return vecXFloatVu(vecSqrtXSaved(mineSum(vecSquareFree(v), vecOneFree()), saved));
}

static inline s128 mineForward(s128 forward)
{
	s128 result, saved[2];
	int state, bits;
	FLOAT_BITS_REG(bits, 0.125f);
	s128 scale = vecFromBits(bits);
	result = vecCopyFree(forward);
	s128 sq = vecSquareFree(result);
	s128 sum = vecSum3SelfFree(sq, vecOneFree());
	VU0_OP("vrsqrt Q,%1x,%2x" : "=h"(state) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(saved[0])) {
		VU0_ASM("vwaitq" : : "h"(state));
		result = qScale3Free(vecCopyFree(forward));
	} else {
		VU0_OP("vsub.xyz %0,vf0,vf0" : "+j"(result));
	}
	return result;
}

static inline s128 mineTransform(mtx4 &matrix, s128 direction)
{
	int acc;
	s128 result[1], world;
	VU0_OP("vmulax.xyzw ACC,%1,%2x" : "=l"(acc) : "j"(matrix.m_v0.v), "j"(direction));
	VU0_OP("vmadday.xyzw ACC,%2,%3y" : "=l"(acc) : "0"(acc), "j"(matrix.m_v1.v), "j"(direction));
	VU0_OP("vmaddaz.xyzw ACC,%2,%3z" : "=l"(acc) : "0"(acc), "j"(matrix.m_v2.v), "j"(direction));
	VU0_OP("vmaddw.xyzw %0,%2,%3w" : "=j"(world) : "l"(acc), "j"(matrix.m_v3.v), "j"(direction));
	result[0] = world;
	return result[0];
}

GAME_SECTION(M8340_CalcTrajectory)
vec4 M8340_CalcTrajectory(moby *pMoby)
{
	update8340_t *pVar = (update8340_t *)pMoby->pVar;
	moby *loadedMine = pVar->loadedMine;
	vec4 vMineVel;
	if (!loadedMine) {
		vec4 nil;
		nil.v = 0;
		return nil;
	}
	update4249_t *pMineVar = (update4249_t *)loadedMine->pVar;
	if (pVar->pUser->state == HERO_STATE_DOUBLE_JUMP) {
		if (mineDot(pMineVar->vel.v, pMineVar->vel.v) < 0.004166667f)
			vMineVel.v = mineForward(pVar->pUser->mtx.m_v0.v);
		else
			vMineVel.v = vecScale3Free(pMineVar->vel.v, WORDS_CONST_X(0x40000000));

		// Preserve the throw speed when redirecting a mine that would travel sideways or back.
		float speed = mineLength(vMineVel.v);
		if (mineDot(vecScale3Free(vMineVel.v, wordsFromFloat(1.0f / speed)), pVar->pUser->mtx.m_v0.v) < 0.2f) {
			vec4 dir;
			{
				s128 *v = &dir.v;
				register s128 input __asm__("vf1") = M8340_DefaultDoubleThrowDir.v;
				s128 sum = mineSum(vecSquareFree(input), vecOneFree());
				dir.v = input;
				int bits = vecBitsFree(sum);
				s128 tmp[2];
				tmp[0] = sum;
				qInvSqrt(tmp[0]);
				if (bits) {
					qWait();
					*v = qScale3(*v);
				} else {
					s128 clear = vecZero3Free();
					vecStore(dir.v, clear);
					tmp[1] = clear;
				}
			}
			vMineVel.v = vecScale3Free(mineTransform(pVar->pUser->mtx, dir.v), wordsFromFloat(speed));
		}
	} else {
		float maxDist = pVar->pUser->fps.active ? 12.0f : 6.5f;
		WPN_MP_CalcProjectileVelocity(pVar->pUser, vMineVel, pVar->vMineLoadPos, 0.00001f, maxDist, 0.10833334f, 0.0033333334f, 0, 0);
	}
	if (pVar->pReticule) {
		update9475_t *ret = (update9475_t *)pVar->pReticule->pVar;
		pVar->trajCollided = WPN_CalculateTrajectory(pVar->vMineLoadPos, vMineVel, 0.0033333334f, ret->vReticulePos, ret->vReticuleNorm, pMoby, 0, 0, pVar->pUser, ret->pvReticuleNorms, 15, &ret->iReticuleNormTimer);
		s128 zero = WORDS_CONST_X(0);
		s128 d = vecSub3Free(vecSetZFree(ret->vReticulePos.v, zero), vecSetZFree(loadedMine->pos.v, zero));
		if (mineDot(d, d) < 4.0f) {
			// A nearby landing point makes the mine pop straight up.
			s128 rise = WORDS_CONST_X(0x3daaaaab);
			s128 x = vecFromBitsFree(WORDS_CONST_X(0));
			s128 afterX = vecSetXFree(vMineVel.v, x);
			s128 y = vecFromBitsFree(WORDS_CONST_X(0));
			register s128 afterY __asm__("vf2") = vecCopyFree(afterX);
			afterY = vecSetYFree(afterY, y);
			vecStore(vMineVel.v, afterX);
			vMineVel.v = afterY;
			register s128 z __asm__("vf4");
			VU0_OP("qmtc2.ni %1,%0" : "=j"(z) : "r"(rise));
			vMineVel.v = vecSetZFree(vMineVel.v, z);
		}
	}
	return vMineVel;
}

}

#include "guber/GameController.h"
#include "actuator.h"
#include "mobyfunc.h"

extern "C" {
extern GameData g_GameControllerData;
// D23. Use the same short address form as the mine launcher data.
extern int mineGameType[1] __asm__("g_gameType");
extern int ZeroVecWords[2] __asm__("ZeroVec");
extern u8 pathData[] __asm__("Paths");
extern actuatorWave M8340_AW[8];
moby *SpawnMoby_9475(moby *);
void GB_AssignLocalPlayerToWeapon(moby *, Hero **);
int FastDecTimer___dupe2(short &);
void actuator_killWave(int, PAD *);
int actuator_SetWave(actuatorWave *, PAD *);
bool GadgetHasAmmo(GadgetBox *, s32);
void EndFiringAnim(Hero *);
s32 GetGadgetLevel(GadgetBox *, s32);
s32 GetGadgetEvent(Hero *, u8, bool, GadgetEvent *);
s16 sound_MobyPlay(u32, u32, moby *);
void sound_Kill(int);
void sound_KillByMoby(moby *, int);
void MB_transAnim___dupe2(moby *, int, float, int, int);
void MB_transAnim(moby *, int, float, int);
float MobyMayaFrame(moby *);
void FastMemCopy(void *, const void *, int);
s32 GetActivePostFXMod(GadgetBox *, s32);
bool GadgetIsModSupported(s32, modPostFXType_e) __asm__("GadgetIsModSupported___dupe2");
void AddPoolMod(GadgetBox *, modPostFXType_e, s32, s32) __asm__("AddPoolMod___dupe2");
moby *M4249_FindMineMoby(int, int);
moby *Spawn_Moby4249_mine(moby *, Hero *, vec4 &, vec4 &, int, u32);
void PlayFiringAnim(Hero *, int);
int GB_GadgetIdToIndex(int);
void FUN_0041a4a0(vec4 &, moby *, vec4 &);
void MB_AddMobyToDynamicGroup(moby *, short *, short);

static inline int mineFirstFrame(moby *m)
{
	if ((m->triggers ^ 1) & 1) {
		m->triggers |= 1;
		return 1;
	}
	return 0;
}

static inline void mineWaitPose(moby *m)
{
	if (m->animFlags & 2) {
		if (m->animSeqId != 1)
			MB_transAnim___dupe2(m, 1, 0.0f, 2, 0);
		else if (mineGameType[0] == 1)
			m->animSpeed = 0.0f;
	}
}

static inline void mineRestartArcs(update8340_t *pVar)
{
	pVar->groundArcLifeTimer1 = MB_rand(15);
	pVar->groundArcLifeTimer2 = MB_rand(15);
	pVar->groundArcWaitTimer1 = 0;
	pVar->groundArcWaitTimer2 = 0;
}

static inline void mineRefire(moby *pMoby)
{
	update8340_t *state = (update8340_t *)pMoby->pVar;
	float fShotsPerSec = GadgetBox::GetGadgetDef(6, 0).shotsPerSec1;
	int iNumSpeedMods = NumModActive(state->pUser->pGadgetBox, 6, MOD_BSC_SPEED);
	if (iNumSpeedMods)
		fShotsPerSec *= 1.0f - iNumSpeedMods * 0.05f;
	state->nextThrowTimer = (short)(fShotsPerSec * 60.0f);
	state->nextLoadTimer = (short)(state->nextThrowTimer * 0.85f);
	state->pUser->timers.gadgetRefire = fShotsPerSec;
}

static inline s128 mineLoadRadius(s128 a, s128 b, s128 one)
{
	s128 saved[2];
	s128 d = vecSub3Free(a, b);
	return vecSqrtXSaved(vecSum3Free(one, vecSquareFree(d)), saved);
}

static inline int mineReady(moby *weapon)
{
	return MobyMayaFrame(weapon) > 17.9f;
}

void UpdateMoby_8340(moby *) __asm__("FUN_0041eda0");
GAME_SECTION(FUN_0041eda0)
void UpdateMoby_8340(moby *pMoby)
{
	if (!pMoby)
		return;
	update8340_t *pVar = (update8340_t *)pMoby->pVar;
	if (!pMoby->state) {
		mineRestartArcs(pVar);
		pVar->nextThrowTimer = 0;
		pVar->pReticule = SpawnMoby_9475(pMoby);
		pVar->detonateFromRemote = 0;
		pVar->actuatorIdx = -1;
		pVar->soundChannel = -1;
		GB_AssignLocalPlayerToWeapon(pMoby, &pVar->pUser);
	}
	Hero *hero = pVar->pUser;
	if (!hero)
		return;
	FastDecTimer___dupe2(pVar->nextThrowTimer);
	if (hero->state == HERO_STATE_LOOK) {
		typedef s32 (*initBodyState_t)(Hero *, s32, s32, bool, bool);
		((initBodyState_t *)hero->__vtable)[15](hero, HERO_STATE_TARGETING, 1, false, true);
	}
	if (!hero->firing && pVar->actuatorIdx >= 0) {
		actuator_killWave(pVar->actuatorIdx, hero->pPad);
		pVar->actuatorIdx = -1;
	}
	if (hero->timers.firing >= 31 || !GadgetHasAmmo(hero->pGadgetBox, 6))
		EndFiringAnim(hero);
	if (pVar->pUser && pVar->pUser->pGadgetBox) {
		int level = GetGadgetLevel(pVar->pUser->pGadgetBox, 6);
		if (level >= 98)
			pVar->level10 = 2;
		else if (level >= 9)
			pVar->level10 = 1;
	}
	switch (pMoby->state) {
	case 0:
		M8340_FX_InitLightning(pMoby);
		GetMobyJointWorld(pMoby, 1, pVar->vMineLoadPos);
		MB_setState(pMoby, 1, -1);
		// Fall through.
	case 1:
		if (pMoby->animFlags & 2) {
			if (GadgetHasAmmo(pVar->pUser->pGadgetBox, 6)) {
				hero->gadgetNotReady = 0;
				MB_setState(pMoby, 2, -1);
			} else {
				MB_setState(pMoby, 3, -1);
			}
		}
		break;
	case 3: {
		GadgetEvent event;
		int trigger = GetGadgetEvent(hero, 0, true, &event);
		if (!pVar->nextThrowTimer && trigger == 4)
			sound_MobyPlay(2, 0, pMoby);
		if (pVar->soundChannel != -1) {
			sound_Kill(pVar->soundChannel);
			pVar->soundChannel = -1;
		}
		mineWaitPose(pMoby);
		if (pMoby->drawn || (pVar->loadedMine && pVar->loadedMine->drawn))
			M8340_FX_MineBasic(pMoby, false, false);
		if (GadgetHasAmmo(pVar->pUser->pGadgetBox, 6))
			MB_setState(pMoby, 2, -1);
		break;
	}
	case 4: {
		// Wait for the throw frame during a double jump.
		if (!pVar->loadedMine || pVar->loadedMine->state == 0xfe || pVar->loadedMine->state == 0xfd || pVar->loadedMine->oClass != 4249) {
			MB_setState(pMoby, 2, -1);
			break;
		}
		mineWaitPose(pMoby);
		if (mineFirstFrame(pMoby)) {
			pVar->fShellPulse = 0.0f;
			pVar->cFireTriggered = 0;
		}
		if (pVar->soundChannel == -1)
			pVar->soundChannel = sound_MobyPlay(0, 4, pMoby);
		M8340_CalcTrajectory(pMoby);
		GadgetEvent event;
		int fire = 0;
		int trigger = GetGadgetEvent(hero, 0, true, &event);
		if (!pVar->nextThrowTimer)
			fire = trigger == 8;
		int jumping = pVar->pUser->pMoby->animSeqId == 15;
		int delayed = 0;
		if (jumping) {
			delayed = mineReady(pVar->pUser->pMoby);
			if (fire)
				pVar->cFireTriggered = 1;
		}
		if (fire)
			FastMemCopy(&pVar->delayedEvent, &event, sizeof(event));
		if ((delayed && pVar->cFireTriggered) || (!jumping && fire)) {
			pVar->mineId = pVar->delayedEvent.gadgetEventMsg.targetUID >> 16;
			if (mineGameType[0] == 1 && !hero->isLocal) {
				u8 mod = pVar->delayedEvent.gadgetEventMsg.extraData / 10u;
				if (mod && GetActivePostFXMod(hero->pGadgetBox, 6) != mod && GadgetIsModSupported(6, (modPostFXType_e)mod))
					AddPoolMod(hero->pGadgetBox, (modPostFXType_e)mod, -1, 6);
			}
			if (pVar->delayedEvent.gadgetEventMsg.firingLoc.x >= 0.0f) {
				moby *old = M4249_FindMineMoby(pVar->delayedEvent.gadgetEventMsg.playerIndex, (int)pVar->delayedEvent.gadgetEventMsg.firingLoc.x);
				if (old) {
					((update4249_t *)old->pVar)->spawnTime = -1;
					old->updateDist = 255;
				}
			}
			MB_setState(pMoby, 5, -1);
		}
		if (pVar->detonateFromRemote) {
			M8340_DetonateLoadedMine(pMoby);
			pVar->detonateFromRemote = 0;
		} else if (M8340_UpdateMinePos(pMoby) && hero->hitPoints > 0.0f && hero->timers.postTeleportTimer <= 0.0f &&
			pMoby->alpha && (pMoby->drawn || (pVar->loadedMine && pVar->loadedMine->drawn))) {
			M8340_FX_UpdateReadyLightning(pMoby);
			M8340_FX_SpawnElecParts(pMoby, pVar->loadedMine->pos, 1, 0.4f, 0.2f, 0.3f);
		}
		break;
	}
	case 6: {
		bool first = false;
		if (mineFirstFrame(pMoby)) {
			pVar->groundArcLifeTimer1 = 0;
			pVar->groundArcLifeTimer2 = 0;
			pVar->groundArcWaitTimer1 = 0;
			pVar->groundArcWaitTimer2 = 0;
			first = true;
		}
		mineWaitPose(pMoby);
		if (!pVar->loadedMine || pVar->loadedMine->state == 0xfe || pVar->loadedMine->state == 0xfd || pVar->loadedMine->oClass != 4249)
			pVar->loadedMine = 0;
		if (FastDecTimer___dupe2(pVar->nextLoadTimer)) {
			pVar->loadedMine = 0;
			if (GadgetHasAmmo(pVar->pUser->pGadgetBox, 6)) {
				hero->gadgetNotReady = 0;
				MB_setState(pMoby, 2, -1);
			} else {
				MB_setState(pMoby, 3, -1);
			}
		} else {
			vec4 barrel;
			GetMobyJointWorld(pMoby, 0, barrel);
			M8340_FX_FireParts(pMoby, barrel);
			M8340_FX_UpdateFiringLightning(pMoby, first);
			M8340_FX_MineBasic(pMoby, true, first);
		}
		break;
	}
	case 2: {
		// Reload the mine between the barrel joints.
		if (pVar->loadedMine) {
			if (pVar->level10) {
				pVar->loadedMine->alpha = 64;
				pVar->loadedMine->scale = pVar->loadedMine->pClass->gScale * 2.0f;
			}
		} else {
			vec4 load, inner, piston;
			mineWaitPose(pMoby);
			mineRestartArcs(pVar);
			GetMobyJointWorld(pMoby, 1, load);
			GetMobyJointWorld(pMoby, 0, inner);
			moby *mine = Spawn_Moby4249_mine(pMoby, hero, inner, *(vec4 *)ZeroVecWords, worldUpdateTime, 0xffffffff);
			if (!mine)
				break;
			pVar->loadedMine = mine;
			mine->scale *= 1.5f;
			GetMobyJointWorld(pMoby, 2, piston);
			s128 one;
			{
				s128 saved[2];
				s128 sq = vecSquareFree(vecSub3Free(piston.v, mine->pos.v));
				saved[0] = mineSum(sq, vecOneFree());
				int state;
				VU0_OP("vsqrt Q, %1x" : "=h"(state) : "j"(saved[0]));
				VU0_ASM("vwaitq" : : "h"(state));
				s128 root;
				VU0_OP("vaddq.x %0, vf0, Q" : "=j"(root) : "h"(state));
				one = vecOne();
				vecStore(saved[1], root);
				union { int bits; float value; } radius;
				radius.bits = vecBits(root);
				pVar->fMineRad = radius.value;
			}
			pVar->fLoadDist = vecXFloatVu(mineLoadRadius(load.v, vecLoadFree(inner.v), one)) * 0.5f;
			pVar->vMineLoadPos = load;
			update4249_t *mv = (update4249_t *)mine->pVar;
			vecStoreZero(mv->vel.v);
			if (pVar->level10) {
				pVar->loadedMine->alpha = 48;
				pVar->loadedMine->scale *= 2.0f;
				pVar->loadedMine->modeBits |= 0x200;
				pVar->loadedMine->modeBits2 |= 8;
				mv->level10 = pVar->level10;
			}
		}
		MB_setState(pMoby, 4, -1);
		break;
	}
	case 5: {
		// Transfer the held mine to the player's active mine list.
		moby *mine = pVar->loadedMine;
		if (mine) {
			update4249_t *mv = (update4249_t *)mine->pVar;
			mv->mineId = pVar->mineId;
			MB_transAnim(pMoby, 2, 0.0f, 10);
			PlayFiringAnim(hero, -1);
			pVar->actuatorIdx = actuator_SetWave(M8340_AW, hero->pPad);
			g_GameControllerData.playerStats.weaponShotsFired[pVar->pUser->mpIndex][GB_GadgetIdToIndex(6)]++;
			sound_MobyPlay(1, 0, pMoby);
			vec4 vel = M8340_CalcTrajectory(pMoby);
			mv->vel = vel;
			FUN_0041a4a0(mine->pos, mine, vel);
			mine->collActive = 1;
			mineRefire(pMoby);
			mineList_t *mines = (mineList_t *)(pathData + 0x3f8);
			MB_AddMobyToDynamicGroup(mine, mines[hero->mpIndex].indices, 63);
			pVar->loadedMine->alpha = 255;
			pVar->loadedMine = 0;
			MB_setState(pMoby, 6, -1);
		}
		break;
	}
	case 7:
		sound_KillByMoby(pMoby, 1);
		break;
	}
}

extern moby *MobyInstances __asm__("MobyInstances");
extern u8 pathData[] __asm__("Paths");

extern "C" s32 GetActivePostFXMod(GadgetBox *, s32);

GAME_SECTION(M8340_UpdateShotTargeting) void M8340_UpdateShotTargeting(MobyInstance *pMoby, tNW_GadgetEventMessage *pEvent)
{
	update8340_t *pVar = (update8340_t *)pMoby->pVar;
	Hero *pPlayer = pVar->pUser;
	if (!pPlayer || !pPlayer->isLocal)
		return;

	LocalHero *local = (LocalHero *)pPlayer;
	int seqFrame = local->curPadMsgFrame;
	int seqNum = local->curPadMsgSequenceNum;
	if (seqFrame == 3)
		seqNum += 2;
	else
		seqNum++;
	seqFrame = (seqFrame + 1) % 4;
	seqNum %= 256;

	if (pEvent->gadgetEventType != 8)
		return;
	pEvent->targetUID = ((u32)local->lastMineId << 16) | (seqNum << 8) | seqFrame;
	local->lastMineId++;
	local->lastMineId %= 8192;
	pEvent->extraData += 10 * GetActivePostFXMod(pVar->pUser->pGadgetBox, 6);

	mineList_t *mines = (mineList_t *)(pathData + 0x3f8);
	int totalCount = 0;
	moby *oldest = 0;
	int oldestTime = 0;
	int owner = pPlayer->mpIndex;
	int i = 1;
	if (mines[owner].indices[0] >= 1) {
		do {
			u32 row = owner * sizeof(mineList_t);
			u32 offset = i * sizeof(short) + row;
			moby *pOther = &MobyInstances[*(short *)(offset + (u32)mines)];
			if (pOther && pOther->state != 0xfe && pOther->state != 0xfd) {
				update4249_t *mine = (update4249_t *)pOther->pVar;
				if (mine && mine->pUserIdx == pPlayer->mpIndex) {
					if (!oldest || mine->spawnTime < oldestTime) {
						oldest = pOther;
						oldestTime = mine->spawnTime;
					}
					totalCount++;
				}
			}
			owner = pPlayer->mpIndex;
			i++;
		} while (i <= mines[owner].indices[0]);
	}
	if (totalCount >= 8) {
		update4249_t *pOldestVar = (update4249_t *)oldest->pVar;
		pEvent->firingLoc.x = pOldestVar->mineId;
	} else {
		pEvent->firingLoc.x = -1.0f;
	}
}
}
