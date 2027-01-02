// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf14
#include "common.h"
#include "game_section.h"
#include "vector.h"
#include "guber/Hero.h"
#include "partfunc.h"
#include "camera.h"
#include "mathfunc_inline.h"
#include "mathutil.h"


typedef struct M10080_Interface {
	/* 0x00 */ int (*CreateVehiclePlayerTeleport)(vec4 vPos, int iTeamColor, Hero *pHero);
} M10080_Interface_t;
struct FXU_CubicLineStatic;
typedef struct M8216_Interface {
	/* 0x00 */ moby *(*Lightning_SimpleTwoPoint)(vec4 &vStartPos, vec4 &vEndPos, int iLifeTime, int iNumStrands, bool bContactBothEnds, FXU_CubicLineStatic *pStyle, moby *startMoby, moby *endMoby, int color);
} M8216_Interface_t;
M10080_Interface_t *MobyGetInterface(int, int, int) __asm__("MobyGetInterface___dupe2");
extern int g_gameType __asm__("g_gameType");
extern void *pRegistered_PostDraws __asm__("pRegistered_PostDraws");
void RegisterDrawFunction(void *&, void (*)(moby *), moby *) __asm__("RegisterDrawFunction");
void FXS_DrawFrozen(moby *) __asm__("FXS_DrawFrozen");
int MB_GetRandomShadowSurfacePoints(moby *, vec4 *, int, int) __asm__("MB_GetRandomShadowSurfacePoints");
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");
float MB_randRange(float, float) __asm__("MB_randRange");
PartInstance *SpawnPart_085(vec4 &pos, vec4 &vel, int frames, int rgb, int rotSp, int initAlpha, int endAlpha, float initScale, float endScale, float gravity, int heroMult) __asm__("SpawnPart_085");

int Teleport_VehiclePlayer(void *self, Hero *pHero, vec4 vPos, bool bGettingOut) __asm__("Teleport_VehiclePlayer");
GAME_SECTION(Teleport_VehiclePlayer) int Teleport_VehiclePlayer(void *self, Hero *pHero, vec4 vPos, bool bGettingOut)
{
	M10080_Interface_t *pInterface;
	int iTeamColor;
	pInterface = MobyGetInterface(0x2760, 0, 4);
	if (!pInterface) return 0;
	iTeamColor = 0;
	if (g_gameType == 1) iTeamColor = pHero->mpTeam;
	if (bGettingOut) return pInterface->CreateVehiclePlayerTeleport(vPos, iTeamColor, pHero);
	return pInterface->CreateVehiclePlayerTeleport(vPos, iTeamColor, 0);
}

JUNK_ASM(func_0044E0E8,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

moby *Lightning_SimpleTwoPoint(void *self, vec4 &vStartPos, vec4 &vEndPos, int iLifeTime, int iNumStrands, bool bContactBothEnds, FXU_CubicLineStatic *pStyle, moby *startMoby, moby *endMoby, int color) __asm__("Lightning_SimpleTwoPoint") GAME_SAVE_GPR128;

GAME_SAVE_GPR128_PRIMER(FXSpawn_SaveGpr128Primer);

GAME_SECTION(Lightning_SimpleTwoPoint) moby *Lightning_SimpleTwoPoint(void *self, vec4 &vStartPos, vec4 &vEndPos, int iLifeTime, int iNumStrands, bool bContactBothEnds, FXU_CubicLineStatic *pStyle, moby *startMoby, moby *endMoby, int color)
{
	M8216_Interface_t *pInterface = (M8216_Interface_t *)MobyGetInterface(0x2018, 0, 0x10);
	if (!pInterface) return 0;
	return pInterface->Lightning_SimpleTwoPoint(vStartPos, vEndPos, iLifeTime, iNumStrands, bContactBothEnds, pStyle, startMoby, endMoby, color);
}

JUNK_ASM(func_0044E1C0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

/* FXS_DrawFrozen is compiled from FXSpawnFrozen.c with the vf0-vf10 profile. */
void ShadowVolume_Ice(void *self, moby *pMoby, vec4 kickVel, int primMask, float intensity) __asm__("ShadowVolume_Ice");

GAME_SECTION(ShadowVolume_Ice) void ShadowVolume_Ice(void *self, moby *pMoby, vec4 kickVel, int primMask, float intensity)
{
	BSphere bs;
	int numFreezeEffects;
	vec4 points[32];
	float r;
	vec4 pos;
	vec4 vel;
	PartInstance *pPart;
	int randTex;
	int life;
	int rotSp;
	int i;
	float vol;

	if (intensity > 0.5f) RegisterDrawFunction(pRegistered_PostDraws, FXS_DrawFrozen, pMoby);
	*(s128 *)&bs = *(s128 *)&pMoby->bSphere;
	r = bs.rad * 0.0009765625f;
	vol = r * 4.18878f * r * r;
	numFreezeEffects = (int)((vol + vol) * intensity);
	if (numFreezeEffects > 0x20) numFreezeEffects = 0x20;
	if (numFreezeEffects < 1) numFreezeEffects = 1;
	/* 32 x 4 nops; the asm reads the counter so the decrement stays at the top of the loop, as in retail */
	{
		int delay = 0x1f;
		do {
			delay--;
			__asm__ volatile("nop\n\tnop\n\tnop\n\tnop" : : "r"(delay));
		} while (delay != -1);
	}
	if (MB_GetRandomShadowSurfacePoints(pMoby, points, numFreezeEffects, primMask)) {
		for (i = 0; i < numFreezeEffects; i++) {
			life = MB_randRangeInt(10, 0x28);
			pos = points[i];
			vel.v = 0;
			rotSp = MB_randRangeInt(-2, 4);
			pPart = SpawnPart_085(pos, vel, life, 0x402010, rotSp, 0x20, 0, 21000.0f, 42000.0f, MB_randRange(-2.0f, -4.0f) * 0.00027777778f, 0);
			if (pPart) {
				randTex = MB_randRangeInt(0, 3);
				if (randTex == 0) pPart->tex = *PartClassTexs[0x66];
				else if (randTex == 1) pPart->tex = *PartClassTexs[0x17];
				else if (randTex >= 2) pPart->tex = PartClassTexs[0x61][10];
			}
		}
	}
}

int GetMobyShadowVolumes(MobyInstance *pMoby, vec4 *pVolumes) __asm__("GetMobyShadowVolumes");
int MB_randPrimPoints(MobyInstance *pMoby, float dist, int maxPoints, vec4 *pPoints, int primMask) __asm__("MB_randPrimPoints");
void MB_randSphere(vec4 &, float, float) __asm__("MB_randSphere");
int MB_rand(int) __asm__("MB_rand");
/* ShadowVolume_Electric is compiled from FXSpawnElectric.c with the vf0-vf3 profile. */
static inline void waitForShadowPoints()
{
	int delay = 7;
	do {
		delay--;
		__asm__ volatile("nop\n\tnop\n\tnop\n\tnop" : : "r"(delay));
	} while (delay != -1);
}

extern "C" int rand(void);
TargetVars *MB_getTargetVars(MobyInstance *) __asm__("MB_getTargetVars");

typedef enum fireStyle { FXS_FIRE_FLAMES, FXS_FIRE_ARMOR_UPGRADE, FXS_FIRE_TELEPORTY_WATER } fireStyle_e;

/* v.w of a register value (one asm: the schedule needs pcpyud, prot3w and mtc1 as one insn). */
static inline float fireRegW(s128 v)
{
	s128 tmp2;
	s128 tmp1;
	float ret;
	MMI_OP("pcpyud %1, %3, %3\n\tprot3w %2, %1\n\tmtc1 %2, %0" : "=f"(ret), "=&r"(tmp1), "=&r"(tmp2) : "r"(v));
	return ret;
}

/* v.w read from memory with one lwc1. */
static inline float fireMemW(const vec4 *v)
{
	s128 tmp2;
	s128 tmp1;
	float ret;
	__asm__("lwc1 %0, %3" : "=f"(ret), "=r"(tmp1), "=r"(tmp2) : "m"(((const vec4f *)v)->w));
	return ret;
}

/* v.w = 1 in place. */
static inline void fireSetW1(vec4 *v)
{
	register s128 one __asm__("vf0");
	v->v = vecCopyWFree(v->v, one);
}

/* v.z += x.x in place. */
static inline void fireAddZ(vec4 *v, s128 x)
{
	v->v = vecAddZFree(v->v, x);
}

/* (x, y) packed into the low 64 bits with pextlw. */
static inline s128 fireJoinXy(float x, float y)
{
	s128 pair;
	int a, b;
	MMI_OP("pextlw %2, %4, %3" : "=r"(a), "=r"(b), "=r"(pair) : "r"(x), "r"(y));
	return pair;
}

/* a + (b - a) * t.x over xyz. */
static inline s128 fireLerp(s128 a, s128 b, s128 t)
{
	int acc;
	VU0_OP("vaddax.xyz ACC, %1, vf0x" : "=l"(acc) : "j"(a));
	VU0_OP("vmsubax.xyz ACC, %2, %3x" : "=l"(acc) : "0"(acc), "j"(a), "j"(t));
	VU0_OP("vmaddx.xyz %0, %1, %2x" : "+j"(a) : "j"(b), "j"(t), "l"(acc));
	return a;
}

/* x = v.x + v.y + v.z, weighted by the ones in weight. */
static inline s128 fireSum3(s128 v, s128 weight)
{
	s128 sum;
	int acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc));
	return sum;
}

/* fireSum3 with the caller's accumulator. */
#define FIRE_SUM3_ACC(sum, v, weight, acc) \
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v)); \
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc))

/* FIRE_SUM3_ACC, ordered after the previous use of the accumulator. */
#define FIRE_SUM3_AFTER(sum, v, weight, acc) \
	VU0_OP("vadday.x ACC, %1, %1y" : "+l"(acc) : "j"(v)); \
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc))

/* |v.xyz|, with the sum and the root kept in saved[0] and saved[1]. */
static inline s128 fireLength(s128 v, s128 weight)
{
	s128 saved[2];
	return vecSqrtXSaved(fireSum3(vecProductFree(v, v), weight), saved);
}

/* *unit scaled to length one, or zeroed when it has no length. */
static inline void fireNormalize(vec4 *unit, s128 sum)
{
	s128 saved[2];
	int q;
	int bits;
	saved[0] = sum;
	VU0_OP("vrsqrt Q, vf0w, %1x" : "=h"(q) : "j"(sum));
	bits = vecBitsFree(sum);
	if (bits) {
		s128 r;
		/* Keeps *unit on the stack and read through the pointer. */
		__asm__ __volatile__("" : : "r"(unit));
		VU0_ASM("vwaitq");
		r = unit->v;
		VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
		unit->v = r;
	} else {
		s128 zero;
		VU0_OP("vsub.xyz %0, vf0, vf0" : "=j"(zero));
		unit->v = saved[1] = zero;
	}
}

/* *v scaled to the given length. */
static inline void fireSetLength(vec4 *v, s128 sum, float length)
{
	if (length == 1.0f) {
		fireNormalize(v, sum);
	} else {
		s128 r;
		int q;
		VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(vecFromFloatFree(length)), "j"(sum));
		VU0_ASM("vwaitq");
		r = v->v;
		VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
		v->v = r;
	}
}

/* v.x as a float, through a saved copy. */
static inline float fireSavedX(s128 v)
{
	s128 saved[1];
	saved[0] = v;
	return vecXFloatVu(saved[0]);
}

/* One flame particle at pos; a shrinking one starts opaque with extra upward speed. */
static inline void fireParticle(vec4 pos, vec4 *vel, int life, float start, float end, int style, int tint)
{
	vec4 speed = *vel;
	PartInstance *part;
	int alpha;
	float gravity;
	if (end < start) {
		alpha = 0x7f;
		gravity = MB_randRange(15.0f, 25.0f) * 0.00027777778f;
		fireAddZ(&speed, wordsFromFloat(MB_randRange(1.0f, 6.0f) * 0.016666668f));
	} else {
		alpha = 0x40;
		gravity = MB_randRange(-4.0f, -10.0f) * 0.00027777778f;
	}
	part = SpawnPart_085(pos, speed, life, 0x808080, MB_randRangeInt(-2, 4), alpha, 0,
						 start * 3.0f * 210000.0f, end * 3.0f * 210000.0f, gravity, 0);
	if (part) {
		switch (style) {
		case FXS_FIRE_FLAMES:
			if (tint) {
				part->rgba = tint;
				part->tex = PartClassTexs[0x61][3];
				part->gs_alpha = MB_rand(4) ? 0x44 : 0x48;
			} else if (MB_rand(3)) {
				part->rgba = 0x7f407fff;
				part->tex = PartClassTexs[0x61][3];
				part->gs_alpha = MB_rand(4) ? 0x44 : 0x48;
			} else {
				part->tex = PartClassTexs[0x5b][4];
				part->gs_alpha = 0x48;
			}
			break;
		case FXS_FIRE_ARMOR_UPGRADE:
			part->rgba = tint;
			part->tex = PartClassTexs[0x61][3];
			break;
		case FXS_FIRE_TELEPORTY_WATER:
			part->tex = PartClassTexs[0x5b][4];
			part->gs_alpha = 0x48;
			break;
		}
	}
}

void ShadowVolume_Fire(void *, moby *, vec4, int, float, int, fireStyle_e) __asm__("ShadowVolume_Fire");

/* Flames over a moby: along its shadow volumes when it has them (spheres, or segments between two
   points), otherwise at random points on its prims. */
GAME_SECTION(ShadowVolume_Fire)
void ShadowVolume_Fire(void *self, moby *pMoby, vec4 kickVel, int primMask, float intensity, int color,
					   fireStyle_e style)
{
	vec4 points[8];
	vec4 pos;
	int count = GetMobyShadowVolumes(pMoby, 0);
	if (count != 0) {
		vec4 *prims = (vec4 *)0x70000000;
		int is;
		for (is = 0; is < count; is++, prims += 2) {
			if (intensity >= 1.0f || MB_randRange(0.0f, 1.0f) < intensity) {
				if (fireRegW(prims[1].v) == 0.0f) {
					vec4 offset;
					pos = prims[0];
					fireSetW1(&pos);
					MB_randSphere(offset, 0.0f, fireRegW(prims[0].v));
					pos.v = vecAdd3Free(pos.v, offset.v);
				} else {
					vec4 to;
					vec4 from;
					float t, spread, x, y, z;
					to = prims[1];
					fireSetW1(&to);
					from = prims[0];
					t = MB_randRange(0.0f, 1.0f);
					spread = fireMemW(&prims[0]) * 0.4f;
					{
						register s128 one __asm__("vf0");
						from.v = vecCopyWFree(from.v, one);
					}
					pos.v = fireLerp(from.v, to.v, wordsFromFloat(t));
					x = MB_randRange(-spread, spread);
					y = MB_randRange(-spread, spread);
					z = MB_randRange(-spread, spread);
					pos.v = vecAdd3Free(pos.v, wordsJoinXyZw(fireJoinXy(x, y), wordsWidenLowFree(z)));
				}
				if (rand() & 4)
					fireParticle(pos, &kickVel, MB_randRangeInt(10, 20), fireMemW(&prims[0]) * 0.8f,
								 fireMemW(&prims[0]) * 0.2f, style, color);
				else
					fireParticle(pos, &kickVel, MB_randRangeInt(10, 20), fireMemW(&prims[0]) * 0.9f,
								 fireMemW(&prims[0]) * 2.0f, style, color);
			}
		}
	} else {
		TargetVars *target = MB_getTargetVars(pMoby);
		int number;
		int i;
		if (target && target->targetHeight > 5.0f)
			return;
		/* 8 x 4 nops, as in retail */
		waitForShadowPoints();
		number = MB_randPrimPoints(pMoby, 6.0f, 8, points, primMask);
		if (number != 0) {
			for (i = 0; i < number; i++) {
				if (intensity >= 1.0f || MB_randRange(0.0f, 1.0f) < intensity) {
					vec4 away;
					vec4 unit;
					int acc;
					s128 sum;
					/* Pull the point 20% toward the moby; the length is computed and unused. */
					away.v = vecSub3Free((points + i)->v, pMoby->pos.v);
					fireLength(away.v, vecOneFree());
					away.v = vecScale3Free(away.v, WORDS_CONST_FLOAT_X(0.8f));
					(points + i)->v = vecAdd3Free(away.v, pMoby->pos.v);
					unit = away;
					FIRE_SUM3_ACC(sum, vecProductFree(unit.v, unit.v), vecOneFree(), acc);
					fireSetLength(&unit, sum, 1.0f);
					{
						s128 dot;
						float rise;
						int extra;
						int j;
						/* Points facing the moby's up axis live longer. */
						FIRE_SUM3_AFTER(dot, vecProductFree(unit.v, pMoby->rMtx.m_v2.v), vecOneFree(), acc);
						rise = fireSavedX(dot);
						extra = rise * rise * rise * rise * rise * rise * 20.0f;
						for (j = 0; j < 1; j++) {
							if (rand() & 4)
								fireParticle(*(points + i), &kickVel, MB_randRangeInt(10, 20) + extra, 0.2f, 0.1f,
											 style, color);
							else
								fireParticle(*(points + i), &kickVel, MB_randRangeInt(10, 20) + extra, 0.3f, 1.0f,
											 style, color);
						}
					}
				}
			}
		}
	}
}
