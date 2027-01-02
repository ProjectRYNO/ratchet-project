// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5 -funsigned-char
#include "common.h"
#include "game_section.h"
#include "mathfunc_inline.h"
#include "moby5025.h"
#include "guber/RemoteHero.h"
#include "FXUtil.h"
#include "FXSpawn.h"

extern "C" {
extern GAMECAMERA GameCamera[4];
extern int gCurrentCameraIndex;
}

#include "partfunc.h"

extern "C" {
PartInstance *SpawnPart_085(vec4 &, vec4 &, int, int, int, int, int, float, float, float, int);
PartInstance *SpawnPart_097(vec4 &, vec4 &, int, int, int, int, int, float, float, float, int);
moby *Spawn_Moby112(moby *, vec4 &, vec4 &, float, int, char, char, char, char);
moby *SpawnMoby_639(M639_paramInit *, vec4 &, moby *, vec4 *);
void M5025_DamageSphere(moby *, float);
float FastArcTan(float, float);
float FastAddRots(float, float);
float MB_randRange(float, float);
float MB_randRange2(float, float);
int MB_randRangeInt(int, int);

extern M639_paramInit M5025_PointLightFlash;
extern float M5025_RandFloats0_1[44];
int M5025_CurRandFloat GAME_GP_DATA = 0;

static inline float explosionOffset(update5025_t *pVar, int &prev)
{
	int index = (prev + 1) % 44;
	prev = index;
	*(volatile int *)&M5025_CurRandFloat = index;
	return M5025_RandFloats0_1[index] * 0.1f * pVar->exploScale;
}

static inline void explosionCircle(vec4 &v, float angle, float speed)
{
	register int raw __asm__("$3");
	FLOAT_BITS_REG(raw, angle);
	register s128 arg __asm__("vf15") = vecFromBitsFree(raw);
	register s128 pair __asm__("$3");
	VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(arg) : "i"(VU0_SIN_COS));
	float values[2];
	values[0] = vecLowFloat(pair);
	values[1] = vecLowFloat(wordsYzxFree(pair));
	s128 xy = floatsJoinXy(values[1] * speed, values[0] * speed);
	v.v = vecCopyXyzFree(vecLoadFree(v.v), wordsJoinXyZw(xy, wordsZeroPair()));
}

/* Set xyz as in retail. The particle code preserves W in the stack vectors. */
#define M5025_FRAGMENT(pMoby, pVar, externalVel, angToCam, minSize, maxSize, pos, fragVel, sz) { \
	vec4 vtmp; \
	int prev = M5025_CurRandFloat; \
	vtmp.v = vecSetXFree(vtmp.v, wordsFromFloat(explosionOffset(pVar, prev))); \
	vtmp.v = vecSetYFree(vtmp.v, wordsFromFloat(explosionOffset(pVar, prev))); \
	vtmp.v = vecSetZFree(vtmp.v, wordsFromFloat(explosionOffset(pVar, prev))); \
	pos.v = vecAdd3Free(pMoby->pos.v, vtmp.v); \
	sz = MB_randRange(minSize, maxSize) * pVar->exploScale; \
	float sp = MB_randRange(9.0f, 12.0f) * pVar->exploScale; \
	float angle = FastAddRots(angToCam, MB_randRange2(0.0f, 1.3962634f)); \
	explosionCircle(fragVel, angle, sp * 0.016666668f); \
	sp = MB_randRange(0.0f, 12.0f) * pVar->exploScale; \
	fragVel.v = vecSetZFree(fragVel.v, wordsFromFloat(sp * 0.016666668f)); \
	fragVel.v = vecAdd3Free(fragVel.v, externalVel.v); \
}

GAME_SECTION(M5025_Explode)
void M5025_Explode(moby *pMoby, vec4 &gravity, vec4 &externalVel, float pointLightRadius)
{
	update5025_t *pVar = (update5025_t *)pMoby->pVar;
	float initSz = pVar->exploScale * 3.0f * 210000.0f;
	float endSz = pVar->exploScale * 4.5f * 210000.0f;
	PartInstance *part;
	part = SpawnPart_085(pMoby->pos, externalVel, 30, pVar->colorCenterCore1, 0, 100, 0, initSz, endSz, 0.0f, 0);
	if (part)
		part->tex = PartClassTexs[92][0];
	part = SpawnPart_085(pMoby->pos, externalVel, 30, pVar->colorCenterCore2, 0, 100, 0, initSz, endSz, 0.0f, 0);
	if (part)
		part->tex = PartClassTexs[92][0];
	for (int i = 0; i < 2; ++i) {
		part = SpawnPart_085(pMoby->pos, externalVel, 30, pVar->colorCenterCore1, 0, 127, 0, initSz, endSz, 0.0f, 0);
		if (part)
			part->tex = PartClassTexs[92][5];
	}
	for (int i = 0; i < 2; ++i) {
		part = SpawnPart_085(pMoby->pos, externalVel, 30, pVar->colorCenterCore1, 0, 127, 0, initSz, endSz, 0.0f, 0);
		if (part)
			part->tex = PartClassTexs[92][6];
	}
	s128 camera = GameCamera[gCurrentCameraIndex].pos.v;
	float angToCam = FastArcTan(vecXFloat(camera) - vecXFloat(pMoby->pos.v), vecYFloat(camera) - vecYFloat(pMoby->pos.v));
	for (int i = 0; i < pVar->numMoonRock; ++i) {
		int rot = (int)MB_randRange2(2.0f, 5.0f);
		vec4 pos, fragVel;
		float sz;
		M5025_FRAGMENT(pMoby, pVar, externalVel, angToCam, 0.6f, 1.0f, pos, fragVel, sz);
		SpawnPart_097(pos, fragVel, MB_randRangeInt(30, 50), pVar->colorMoonRock, rot, 127, 127, sz * 210000.0f,
			pVar->exploScale * 0.01f * 210000.0f, 0.004055556f, 1);
		rot *= -2;
		PartInstance *part = SpawnPart_097(pos, fragVel, MB_randRangeInt(30, 50), pVar->colorMoonRockGlow, rot, 48, 48,
			sz * 6.0f * 210000.0f, pVar->exploScale * 0.02f * 210000.0f, 0.004055556f, 0);
		if (part)
			part->tex = PartClassTexs[53][0];
	}
	for (int i = 0; i < pVar->numSliver; ++i) {
		int rot = (int)MB_randRange2(2.0f, 5.0f);
		vec4 pos, fragVel;
		float sz;
		M5025_FRAGMENT(pMoby, pVar, externalVel, angToCam, 0.75f, 1.5f, pos, fragVel, sz);
		SpawnPart_097(pos, fragVel, MB_randRangeInt(30, 50), pVar->colorSliver, rot, 127, 127, sz * 210000.0f,
			pVar->exploScale * 0.01f * 210000.0f, 0.004055556f, 5);
	}
	for (int i = 0; i < pVar->numMoltenRock; ++i) {
		int rot = (int)MB_randRange2(2.0f, 5.0f);
		vec4 pos, fragVel;
		float sz;
		M5025_FRAGMENT(pMoby, pVar, externalVel, angToCam, 0.6f, 1.0f, pos, fragVel, sz);
		SpawnPart_097(pos, fragVel, MB_randRangeInt(30, 50), pVar->colorMoltenRock, rot, 127, 127, sz * 210000.0f,
			pVar->exploScale * 2100.0f, 0.004055556f, 3);
	}
	if (pVar->bShell) {
		vec4 vel;
		vel.v = wordsJoinXyZw(wordsZeroPair(), floatsJoinZ0(pVar->exploScale * 8.0f * 0.016666668f));
		vel.v = vecAdd3Free(vel.v, externalVel.v);
		int color = ((volatile update5025_t *)pVar)->colorShell;
		int b = color >> 16;
		Spawn_Moby112(pMoby, pMoby->pos, vel, pVar->exploScale * 3.5f, 16, color, color >> 8, b, (u32)color >> 24);
	}
	if (pointLightRadius > 0.0f && IsDrawOK((char *)&FXSpawn + 8, pMoby->pos, 64.0f, pointLightRadius) != FXU_DRAWN_NO) {
		M5025_PointLightFlash.radius_peak = pointLightRadius;
		M5025_PointLightFlash.radius_min = pointLightRadius;
		M5025_PointLightFlash.radius_start = pointLightRadius;
		SpawnMoby_639(&M5025_PointLightFlash, pMoby->pos, 0, 0);
	}
	if (pVar->damageHp > 0.0f)
		M5025_DamageSphere(pMoby, pVar->damageHp);
}
}

#undef M5025_FRAGMENT
