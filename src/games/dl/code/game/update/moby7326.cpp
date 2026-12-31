// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
#include "common.h"
#include "partfunc.h"
#include "fastfunc.h"
#include "game_section.h"
#include "mobyutil.h"
#include "mobyfunc.h"
#include "mathutil.h"
#include "mathfunc_inline.h"

typedef struct update7326 {
	/* 0x00 */ vec4 groundN;
	/* 0x10 */ vec4 groundS;
	/* 0x20 */ vec4 dirtKickPos[8];
	/* 0xa0 */ float maxRadius;
	/* 0xa4 */ float maxHeight;
	/* 0xa8 */ float gravity;
	/* 0xac */ short impactTimer;
	/* 0xae */ short expandTimer;
	/* 0xb0 */ int stateTimer;
	/* 0xb4 */ int flags;
	/* 0xb8 */ float partScale;
	/* 0xbc */ char initAlpha;
	/* 0xbd */ char endAlpha;
	/* 0xbe */ u8 mode;
	/* 0xbf */ char pad1;
	/* 0xc0 */ float damage;
	/* 0xc4 */ float pad[3];
} update7326_t;

extern "C" {
float MB_randRange(float, float);
void MB_randSphere(vec4 &, float, float);
void M7326_SpawnSmoke(moby *, vec4 &, int, int, int, vec4 &, float, float, float, float, float);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby7326", M7326_Init);

extern int Level __asm__("Level");
void M7326_SetColorsByType(int &, int &, int &, int &) __asm__("M7326_SetColorsByType");
GAME_SECTION(M7326_SetColorsByType)
void M7326_SetColorsByType(int &type, int &colorS, int &colorE, int &additive)
{
	switch (type) {
	case 0:
		colorS = 0x325c66;
		colorE = 0x4c6c74;
		break;
	case 1:
		colorS = 0x325c66;
		colorE = 0x4c6c74;
		additive = 0;
		break;
	case 2:
		colorS = 0x325c66;
		colorE = 0x4c6c74;
		additive = 1;
		break;
	case 3:
		if (Level == 41 || Level == 51 || Level == 48) {
			colorS = 0xf0ebee;
			colorE = 0xf0ebee;
		} else {
			colorS = 0x5786ae;
			colorE = 0x2e475c;
		}
		additive = 0;
		break;
	case 4:
		if (Level == 41 || Level == 51 || Level == 48) {
			colorS = 0x312b2a;
			colorE = 0x312b2a;
		} else {
			colorS = 0x15212b;
			colorE = 0x192834;
		}
		additive = 0;
		break;
	}
}

extern "C" {
int MB_rand(int);
int MB_randRangeInt(int, int);
PartInstance *SpawnPart_127(vec4 &, vec4 &, int, int, int, int, float, float, float, int);
}

static inline s128 smokeVelocity(const vec4 &dir, float speed)
{
	s128 saved[2]; // Two-slot normalization scratch as in moby3303.
	s128 r = dir.v;
	register s128 one __asm__("vf2") = vecOneFree();

	s128 out = vecCopyFree(r);
	s128 sq = vecProductFree(out, out);
	int bits;
	FLOAT_BITS_ORDERED(bits, speed);
	s32 acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
	s128 scale = vecFromBitsFree(bits);
	s128 sum;
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(one), "j"(sq), "l"(acc));
	int q;
	VU0_ASM("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(sum)) {
		VU0_ASM("vwaitq" : : "h"(q));
		VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(vecCopyFree(r)), "h"(q));
	} else {
		VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(out));
	}
	return out;
}

/* Not byte-exact yet: 2 instruction words differ in scheduling. */
extern "C" GAME_SECTION(M7326_SpawnSmoke)
void M7326_SpawnSmoke(moby *pMoby, vec4 &pos, int timer, int numPoofs, int type,
	vec4 &normal, float speed, float minScale, float maxScale, float gravity, float sideSpeedScalar)
{
	update7326_t *pVar = (update7326_t *)pMoby->pVar;
	int initA = 127;
	int endA = (u8)pVar->endAlpha;
	bool meatMode = MB_rand(3) == 0;
	int colorS, colorE, additive;
	vec4 partVel;
	if (meatMode) {
		type = 4;
		minScale *= 0.7f;
		maxScale *= 0.7f;
		initA = 48;
	}
	M7326_SetColorsByType(type, colorS, colorE, additive);
	if (!pVar->mode)
		partVel.v = smokeVelocity(normal, speed * 0.016666668f);
	else {
		gravity = 0.0f;
		partVel.v = 0;
	}
	s128 xy, zw;
	register int hi __asm__("$5"), lo __asm__("$4");
	register int hi2 __asm__("$7"), lo2 __asm__("$6");
	MMI_OP("li %0, 0\n\tli %1, 0x3f800000\n\tpextlw %2, %0, %1" : "=r"(hi), "=r"(lo), "=r"(xy));
	MMI_OP("li %0, 0\n\tli %1, 0\n\tpextlw %2, %0, %1" : "=r"(hi2), "=r"(lo2), "=r"(zw));
	s128 axis = wordsJoinLowFree(zw, xy);
	if (numPoofs > 0) do {
		if (!pVar->mode) {
			float sideSpeed = MB_randRange(0.2f, sideSpeedScalar) * 0.016666668f;

			register int raw __asm__("$3") = floatBits(sideSpeed);
			register long bits __asm__("$2") = raw;
			register s128 t __asm__("vf3");
			VU0_OP("qmtc2.ni %1, %0" : "=j"(t) : "r"(bits));
			partVel.v = vecAdd3Free(vecScale3Free(axis, t), partVel.v);
		}
		int color = MB_rand(2) ? colorE : colorS;
		if (meatMode)
			color |= (u32)initA << 24;
		else
			color |= (u32)(u8)pVar->initAlpha << 24;
		if (pMoby->state == 2)
			endA = 0;
		PartInstance *pPart = SpawnPart_127(pos, partVel, timer, MB_randRangeInt(-2, 2), color,
			color & ((u32)endA << 24 | 0xffffff), minScale * pVar->partScale * 210000.0f,
			maxScale * pVar->partScale * 210000.0f, gravity, 0);
		if (pPart) {
			pPart->tex = meatMode ? PartClassTexs[97][4] : PartClassTexs[4][0];
			pPart->gs_alpha = 0x44;
		}
	} while (--numPoofs);
}

extern "C" GAME_SECTION(M7326_SmokeCluster)
void M7326_SmokeCluster(moby *pMoby, vec4 &pos, int timer, int numPoofs, int type, vec4 &normal,
	float speed, float minScale, float maxScale, float xyMax, float zMax, float gravity, float sideSpeedScalar)
{
	vec4 spawnPos;
	spawnPos.v = 0;
	update7326_t *pVar = (update7326_t *)pMoby->pVar;
	if (!pVar->mode) {
		float x = MB_randRange(-xyMax, xyMax);
		float y = MB_randRange(-xyMax, xyMax);
		float z = MB_randRange(0.0f, zMax);
		spawnPos.v = wordsJoinXyZw(floatsJoinXy(x, y), floatsJoinZ0(z));
		if (pVar->flags & 0x80) {
			s128 v = spawnPos.v;
			VU0_OP("vmulx.y %0, %0, %1x" : "+j"(v) : "j"(WORDS_CONST_X(0x3e866666)));
			spawnPos.v = v;
		}
	} else {
		MB_randSphere(spawnPos, -xyMax, xyMax);
		float distance = MB_randRange(0.0f, zMax);
		register int bits __asm__("$3");
		FLOAT_BITS_ORDERED(bits, distance);
		register int offset __asm__("$2") = bits;
		register s128 scalar __asm__("vf2");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(scalar) : "r"(offset));
		s128 d = vecScale3(normal.v, scalar);
		register s128 jitter __asm__("vf2") = spawnPos.v;
		spawnPos.v = vecAdd3Free(d, jitter);
	}
	spawnPos.v = vecAdd3Free(spawnPos.v, pos.v);
	M7326_SpawnSmoke(pMoby, spawnPos, timer, numPoofs, type, normal, speed, minScale,
		maxScale, gravity, sideSpeedScalar);
}

extern "C" {
void MB_randVector(vec4 &, float, float);
PartInstance *SpawnPart_097(vec4 &, vec4 &, int, int, int, int, int, float, float, float, int);
int M7326_CONCRETE_EFFECT_COLOR1 GAME_GP_DATA = 0x273538;
int M7326_CONCRETE_EFFECT_COLOR2 GAME_GP_DATA = 0x263438;
}

static inline s128 concreteScalar(float value)
{
	register int raw __asm__("$3");
	FLOAT_BITS_ORDERED(raw, value);
	register int bits __asm__("$2") = raw;
	register s128 t __asm__("vf2");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(t) : "r"(bits));
	return t;
}

static inline s128 concreteSideScalar(float value)
{
	register int raw __asm__("$3");
	FLOAT_BITS_ORDERED(raw, value);
	register int bits __asm__("$2") = raw;
	register s128 t __asm__("vf3");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(t) : "r"(bits));
	return t;
}

extern MathUtilities MU __asm__("D_222010");
extern "C" {
float MB_randRot();
extern float cpu_usage;
moby *Spawn_Moby6736(vec4 &, vec4 &, int, int, int, float, int, int *, int, short, short, float);
float rockSpeed __asm__("D_21E5E0") GAME_GP_DATA = 0.7f;
float rockMin __asm__("D_21E5E4") GAME_GP_DATA = 0.85f;
float rockMax __asm__("D_21E5E8") GAME_GP_DATA = 1.55f;
int rock1 __asm__("D_21E5EC") GAME_GP_DATA = 0x402e475c;
int M7326_ROCK_SMOKECOLOR2 GAME_GP_DATA = 0x40045395;
int rock3 __asm__("D_21E5F4") GAME_GP_DATA = 0x405786ae;
int rock4 __asm__("D_21E5F8") GAME_GP_DATA = 0x401473c3;
}

extern "C" GAME_SECTION(M7326_CollisionRockEffect)
void M7326_CollisionRockEffect(moby *pMoby, vec4 &pos)
{
	update7326_t *pVar = (update7326_t *)pMoby->pVar;
	typedef struct rockColors {
		/* 0x00 */ int c[4];
	} rockColors_t;
	// Retail copies the four selected colors before passing them to the plume.
	typedef struct rockSpawn {
		/* 0x00 */ rockColors_t smoke;
		/* 0x10 */ rockColors_t temp;
		/* 0x20 */ vec4 pos;
		/* 0x30 */ vec4 vel;
	} rockSpawn_t;
	rockSpawn_t fx;
	fx.pos = pos;
	float radius = MB_randRange(3.0f, 5.0f) * 0.016666668f * rockSpeed;
	float ang = MB_randRot();
	float elv = MB_randRange(0.436332315f, 0.785398185f);
	fx.vel.v = MU.GetVectorSphere(radius, ang, elv);
	if (!pVar->mode) {
		float z;
		FAST_ABS_REG(z, vecZFloat(fx.vel.v));
		z += MB_randRange(pVar->maxHeight * 2.75f, pVar->maxHeight * 3.75f) * 0.016666668f;
		fx.vel.v = vecSetZFree(fx.vel.v, concreteScalar(z));
	} else {
		float s = MB_randRange(pVar->maxHeight * 2.75f, pVar->maxHeight * 3.75f) * 0.016666668f;
		s128 dir = vecLoad(pVar->groundN.v);
		s128 prior = vecLoad(fx.vel.v);
		fx.vel.v = vecAdd3Free(vecScale3Free(dir, concreteSideScalar(s)), prior);
	}
	int rockColor = 0;
	float gravity = 14.6f;
	switch (Level) {
	case 32:
		rockColor = MB_rand(3) ? 0x96b3b4 : 0x699a9c;
		gravity = pVar->gravity;
		break;
	case 41:
		rockColor = MB_rand(3) ? 0x605129 : 0x5a523e;
		break;
	case 42:
		rockColor = MB_rand(3) ? 0x263438 : 0x273538;
		break;
	}
	register int first __asm__("$5") = rock1;
	register int second __asm__("$4") = M7326_ROCK_SMOKECOLOR2;
	fx.temp.c[0] = first;
	fx.temp.c[1] = second;
	fx.temp.c[2] = rock3;
	fx.temp.c[3] = rock4;
	fx.smoke = fx.temp;
	int collide = 0;
	int type = 0;
	if (cpu_usage < 0.8f) {
		collide = 1;
		if (!(pVar->flags & 4) && MB_rand(3))
			type = 1;
	}
	moby *plume = Spawn_Moby6736(fx.pos, fx.vel, MB_randRangeInt(120, 150), type, collide, 1.0f,
		rockColor, fx.smoke.c, 0, 40, 60, gravity);
	if (plume)
		plume->scale = plume->pClass->gScale * MB_randRange(rockMin, rockMax);
}

/* Not byte-exact yet: 2 instruction words differ in scheduling. */
extern "C" GAME_SECTION(M7326_ConcreteEffectByPos)
void M7326_ConcreteEffectByPos(moby *pMoby, vec4 &pos)
{
	update7326_t *pVar = (update7326_t *)pMoby->pVar;
	union { vec4 v; vec4f f; } vel;
	for (int i = 1; i >= 0; --i) {
		MB_randVector(vel.v, 0.016666668f, 0.041666668f);

		if (!pVar->mode) {
			float z;
			FAST_ABS_REG(z, vel.f.z);
			z += MB_randRange(pVar->maxHeight * 3.5f, pVar->maxHeight * 5.25f) * 0.016666668f;
			vel.v.v = vecSetZFree(vel.v.v, concreteScalar(z));
		} else {
			float s = MB_randRange(pVar->maxHeight * 3.5f, pVar->maxHeight * 5.25f) * 0.016666668f;
			s128 dir = vecLoad(pVar->groundN.v);
			s128 prior = vecLoad(vel.v.v);
			vel.v.v = vecAdd3Free(vecScale3Free(dir, concreteSideScalar(s)), prior);
		}
		float gravity = 15.6f;
		float scale = MB_randRange(0.06f, 0.22f);
		int color = MB_rand(3) ? M7326_CONCRETE_EFFECT_COLOR2 : M7326_CONCRETE_EFFECT_COLOR1;
		switch (Level) {
		case 32:
			color = MB_rand(3) ? 0x364e4e : 0x688383;
			gravity = pVar->gravity;
			break;
		case 41:
			color = MB_rand(3) ? 0x605129 : 0x5a523e;
			break;
		case 42:
			color = MB_rand(3) ? 0x263438 : 0x273538;
			break;
		}
		PartInstance *pConcrete = SpawnPart_097(pos, vel.v, MB_randRangeInt(90, 150),
			color, -2, 127, 127, scale * 210000.0f, scale * 210000.0f, gravity * 0.000277777785f, 0);
		if (pConcrete) {
			pConcrete->tex = PartClassTexs[97][10 + MB_rand(3)];
			pConcrete->gs_alpha = 0x44;
		}
	}
}

moby *SpawnMoby_5025(vec4 pos, float exploScale, int bCameraShake, int numMoonRock, int numSliver, int numMoltenRock,
	int numCloud, short numLines, short numPlumes, int bDistort, int bShell, int bScreenFlash1, int bScreenFlash2,
	int bGroundRing, int bRandomRing, float pointLightRadius, float damageHp, float damageRadius,
	int damageFlags, moby *pPlatform, int colorCenterCore1, int colorCenterCore2, int colorMoonRock, int colorMoonRockGlow,
	int colorSliver, int colorMoltenRock, int colorCloud, int colorShell, int colorRing,
	int bDirtyRing, moby *pDamager, moby *pIgnore, vec4 externalVel) __asm__("SpawnMoby_5025");
extern "C" {
extern int ZeroVecWords[2] __asm__("ZeroVec");
void M7326_Init(moby *);
void MB_setState(moby *, int, int);
void DeleteMoby(moby *);
int FastDecTimer(int *);
void DecomposeMtx4ToAng(mtx4 &, vec4f &);
int M7326_IMPACT_TIMER GAME_GP_DATA = 15;
int M7326_EXPAND_TIMER GAME_GP_DATA = 10;
int M7326_IMPACT_RANDROCK GAME_GP_DATA = 8;
float M7326_IMPACT_SPEED GAME_GP_DATA = 0.3f;
float M7326_IMPACT_MINSCALE GAME_GP_DATA = 0.6f;
float M7326_IMPACT_MAXSCALE GAME_GP_DATA = 1.5f;
float M7326_IMPACT_SIDESCALAR GAME_GP_DATA = 1.4f;
float M7326_IMPACT_TIMERMULT GAME_GP_DATA = 0.7f;
int M7326_EXPAND_RANDSMOKE GAME_GP_DATA = 2;
float M7326_EXPAND_SPEED GAME_GP_DATA = 0.3f;
float M7326_EXPAND_MINSCALE GAME_GP_DATA = 0.8f;
float M7326_EXPAND_MAXSCALE GAME_GP_DATA = 0.5f;
float M7326_EXPAND_SIDESCALAR GAME_GP_DATA = 1.8f;
}

static inline void spawnImpact(moby *pMoby, update7326_t *pVar)
{
	SpawnMoby_5025(pMoby->pos, 0.45f, 0, 20, 2, 10, 20, 0, 2, 0, 1, 0, 0, 1, 0,
			0.0f, pVar->damage, 5.0f, 0x80800, 0, 0x388ef7, 0x63f7, 0x407fff, 0x20ff, 0x8fff,
			0x3064ff, 0x7f60a0ff, 0x280000ff, 0x3064ff, 0, 0, 0, *(vec4 *)ZeroVecWords);
}

extern "C" GAME_SECTION(UpdateMoby_7326)
void UpdateMoby_7326(moby *arg)
{
	register moby *pMoby __asm__("$20") = arg;
	update7326_t *pVar = (update7326_t *)pMoby->pVar;
	switch (pMoby->state) {
	case 0: {
		M7326_Init(pMoby);
		spawnImpact(pMoby, pVar);
		MB_setState(pMoby, 1, -1);
		pVar->stateTimer = M7326_IMPACT_TIMER;
		break;
	}
	case 1: {
		for (int i = 0; i < 8; ++i) {
			if (i < 3 && !MB_rand(M7326_IMPACT_RANDROCK) && !MB_rand(2)) {
				M7326_ConcreteEffectByPos(pMoby, pVar->dirtKickPos[i]);
				M7326_CollisionRockEffect(pMoby, pVar->dirtKickPos[i]);
			}
			float xyMax = 2.0f;
			float maxScale = M7326_IMPACT_MAXSCALE;
			if (pVar->mode) {
				maxScale *= 0.7f;
				xyMax = 0.5f;
			}
			if (!(pVar->flags & 8) && !MB_rand(2))
				M7326_SmokeCluster(pMoby, pVar->dirtKickPos[i], pVar->impactTimer, 2, 3, pVar->groundN,
					M7326_IMPACT_SPEED, M7326_IMPACT_MINSCALE, maxScale, xyMax, 0.8f,
					pVar->gravity * M7326_IMPACT_TIMERMULT, M7326_IMPACT_SIDESCALAR);
		}
		if (FastDecTimer(&pVar->stateTimer)) {
			MB_setState(pMoby, 2, -1);
			pVar->stateTimer = M7326_EXPAND_TIMER;
		}
		break;
	}
	case 2: {
		if (pVar->stateTimer > M7326_EXPAND_TIMER - 4) {
			mtx4 ground;
			register mtx4 *m __asm__("$6") = &ground;
			vec4f splashRot;
			m->m_v2 = pVar->groundN;
			m->m_v0 = pVar->groundS;
			s128 n = pVar->groundN.v;
			s128 s = pVar->groundS.v;
			int acc;
			VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(n), "j"(s));
			register s128 zero __asm__("$0");
			m->m_v3.v = zero;
			VU0_OP("vopmsub.xyz %0,%0,%1" : "+j"(s) : "j"(n), "l"(acc));
			m->m_v1.v = s;
			DecomposeMtx4ToAng(*m, splashRot);
		}
		float maxScale = M7326_EXPAND_MAXSCALE;
		if (pVar->mode)
			maxScale *= 1.35f;
		register int *timer __asm__("$18") = &pVar->stateTimer;
		for (int i = 7; i >= 0; --i) {
			if (!MB_rand(M7326_EXPAND_RANDSMOKE)) {
				if (MB_rand(2))
					M7326_SmokeCluster(pMoby, pMoby->pos, pVar->expandTimer, 2, 3, pVar->groundN,
						M7326_EXPAND_SPEED, M7326_EXPAND_MINSCALE, maxScale, 0.25f, pVar->maxHeight,
						pVar->gravity, M7326_EXPAND_SIDESCALAR);
				else
					M7326_SmokeCluster(pMoby, pMoby->pos, pVar->expandTimer, 2, 3, pVar->groundN,
						M7326_EXPAND_SPEED, M7326_EXPAND_MINSCALE, maxScale, 0.5f, pVar->maxHeight * 0.75f,
						pVar->gravity, M7326_EXPAND_SIDESCALAR);
			}
		}
		if (FastDecTimer(timer))
			MB_setState(pMoby, 4, -1);
		break;
	}
	case 3:
		break;
	case 4:
		DeleteMoby(pMoby);
		break;
	}
}
