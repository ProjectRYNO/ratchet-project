#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "navsyslocal.h"
#include "mathfunc_inline.h"
#include "fastfunc.h"


void *MB_GetEffectorVars(moby *pMoby) __asm__("MB_GetEffectorVars");


extern moby *MobyEffectorList[] __asm__("MobyEffectorList");
void FastMemZero16(void *dest, int size) __asm__("FastMemZero16");
/* v.w as a float: pcpyud, prot3w, then mtc1 of the low word. */
static inline float navlWFloat(s128 v)
{
	float res;
	s128 t;
	MMI_OP("pcpyud %1, %2, %2\n\tprot3w %1, %1\n\tmtc1 %1, %0" : "=f"(res), "=&r"(t) : "r"(v));
	return res;
}
moby *NAVL_GetEffectorsOfType(int &effectorCnt, moby **pEffectorList, int listMax, int effectorTypeFlags, vec4 &agentPos, float maxRange, moby **pIgnoreList, int *ignoreClassList) __asm__("NAVL_GetEffectorsOfType");
/* Not byte-exact yet: 182 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(NAVL_GetEffectorsOfType) moby *NAVL_GetEffectorsOfType(int &effectorCnt, moby **pEffectorList, int listMax, int effectorTypeFlags, vec4 &agentPos, float maxRange, moby **pIgnoreList, int *ignoreClassList)
{
	int i;
	float rangeSq;
	int useRange;
	moby *pMoby;
	moby *pResult;
	if (!pEffectorList || !listMax)
		return 0;
	if (pIgnoreList) {
		for (i = 0; i < 0x80 && pIgnoreList[i]; i++)
			;
		if (i == 0x80)
			return 0;
	}
	if (ignoreClassList) {
		for (i = 0; i < 0x80 && ignoreClassList[i] != -1; i++)
			;
		if (i == 0x80)
			return 0;
	}
	rangeSq = 0.0f;
	useRange = 0;
	if (maxRange != -1.0f) {
		s128 p = agentPos.v;
		bool nonZero = false;
		if (vecXFloat(p) != 0.0f || vecYFloat(p) != 0.0f || vecZFloat(p) != 0.0f || navlWFloat(p) != 0.0f)
			nonZero = true;
		if (nonZero) {
			rangeSq = maxRange * maxRange;
			useRange = 1;
		}
	}
	FastMemZero16(pEffectorList, listMax << 2);
	pResult = 0;
	effectorCnt = 0;
	i = 0;
	pMoby = MobyEffectorList[0];
	if (pMoby) {
		s128 one = vecOneFree();
		s128 tmp;
		do {
			EffectorVars *pEVars = (EffectorVars *)MB_GetEffectorVars(pMoby);
			i++;
			if (pEVars && (pEVars->type & effectorTypeFlags) && effectorCnt < listMax) {
				int j;
				if (pIgnoreList && pIgnoreList[0]) {
					for (j = 0; pIgnoreList[j]; j++)
						if (pMoby == pIgnoreList[j])
							break;
					if (pIgnoreList[j])
						goto next;
				}
				if (ignoreClassList && ignoreClassList[0] != -1) {
					for (j = 0; ignoreClassList[j] != -1; j++)
						if (pMoby->oClass == ignoreClassList[j])
							break;
					if (ignoreClassList[j] != -1)
						goto next;
				}
				if (useRange) {
					bool tooFar = true;
					s128 d = vecSub3(pMoby->pos.v, agentPos.v);
					s128 sq = vecSquare(d);
					accSum2(sq);
					sq = accAddZSelf(sq, one);
					tmp = sq;
					if (!(rangeSq < vecXFloat(vecToGpr(sq))))
						tooFar = false;
					if (tooFar)
						goto next;
				}
				pEffectorList[effectorCnt] = pMoby;
				effectorCnt++;
				if (pEVars->effectorMode == 1)
					pResult = pMoby;
			}
		next:
			pMoby = MobyEffectorList[i];
		} while (pMoby);
		__asm__ volatile("" : : "m"(tmp));
	}
	return pResult;
}

JUNK_ASM(func_0048F000,
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n");

int NAVL_ProcessEffectors(vec4 &accumulatedPush, vec4 &goalPos, vec4 &myPos, moby **pEffectorList, int nEffectors, float reachedGoalRange, float goalAttractStrength, moby *pIgnoreEffector, bool ThreeDCheck) __asm__("NAVL_ProcessEffectors");

/* x = a.xyz . b.xyz. */
static inline float effDot3(s128 a, s128 b, s128 one)
{
	s128 t;
	VU0_OP("vmul.xyzw %0, %1, %2\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %3, %0z" : "=&j"(t) : "j"(a), "j"(b), "j"(one));
	return vecXFloat(vecToGprFree(t));
}

/* v.xyz scaled to length len, or zeroed when v has no length. */
static inline s128 effScaleTo(s128 v, float len, s128 one)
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

/* a x b. */
static inline s128 effCross(s128 a, s128 b)
{
	s128 r;
	VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(r) : "j"(a), "j"(b));
	return r;
}

/* Sums the pushes of nearby effectors (inverse-square repulsion, plus a sideways steer around close bunkers) and the pull
   toward goalPos into accumulatedPush; returns 1 once goalPos is within reachedGoalRange (2D unless ThreeDCheck). */
/* Not byte-exact yet: 261 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(NAVL_ProcessEffectors) int NAVL_ProcessEffectors(vec4 &accumulatedPush, vec4 &goalPos, vec4 &myPos, moby **pEffectorList, int nEffectors, float reachedGoalRange, float goalAttractStrength, moby *pIgnoreEffector, bool ThreeDCheck)
{
	s128 one = vecOneFree();
	s128 toGoal;
	float rangeSq;
	float dSq;

	accumulatedPush.v = 0;
	toGoal = vecSub3(goalPos.v, myPos.v);
	if (!ThreeDCheck)
		VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(toGoal) : "j"(vecFromBits(0)));
	rangeSq = reachedGoalRange * reachedGoalRange;
	for (; nEffectors > 0; nEffectors--, pEffectorList++) {
		moby *e = *pEffectorList;
		EffectorVars *ev;
		s128 d;
		float distSq;
		float s;
		if (!e || e == pIgnoreEffector)
			continue;
		ev = (EffectorVars *)MB_GetEffectorVars(e);
		if (!ev)
			continue;
		d = vecSub3(myPos.v, e->pos.v);
		distSq = effDot3(d, d, one);
		if (ev->strength * 32.0f < distSq || distSq <= 0.0f)
			continue;
		s = ev->strength / distSq;
		if ((ev->type & 1) && (ev->type & 0x10))
			s = -s;
		accumulatedPush.v = vecAdd3(accumulatedPush.v, effScaleTo(d, s, one));
		if ((ev->type & 1) && ev->effectorMode == 0 && distSq < ev->strength * ev->strength) {
			s128 tang = effCross(effCross(d, toGoal), d);
			float k = fastAbs(s);
			if (effDot3(tang, toGoal, one) < 0.0f)
				k = -k * 0.15f;
			else
				k = k * 0.15f;
			accumulatedPush.v = vecAdd3(accumulatedPush.v, effScaleTo(tang, k, one));
		}
	}
	if (ThreeDCheck) {
		dSq = effDot3(toGoal, toGoal, one);
		if (dSq < rangeSq)
			return 1;
		accumulatedPush.v = vecAdd3(accumulatedPush.v, effScaleTo(toGoal, goalAttractStrength, one));
	} else {
		s128 sq;
		s128 v = toGoal;
		VU0_OP("vmul.xyzw %0, %1, %1\n\tvaddy.x %0, %0, %0y" : "=&j"(sq) : "j"(toGoal));
		if (vecXFloat(vecToGprFree(sq)) < rangeSq)
			return 1;
		qRsqrt(vecFromBits(floatBits(goalAttractStrength)), sq);
		if (vecBits(sq)) {
			qWait();
			v = qScale2(v);
		} else {
			VU0_OP("vsub.xy %0, vf0, vf0" : "+j"(v));
		}
		accumulatedPush.v = vecAdd3(accumulatedPush.v, v);
		VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(accumulatedPush.v) : "j"(vecFromBits(0)));
	}
	return 0;
}

JUNK_ASM(func_0048F430,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(MB_GetEffectorVars) void *MB_GetEffectorVars(moby *pMoby)
{
	if (!pMoby || !pMoby->pVar || !(pMoby->modeBits & 0x20)) return 0;
	return ((SubVars *)pMoby->pVar)->eVars;
}

JUNK_ASM(func_0048F478,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x290\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $2, $0, -0x1\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");
