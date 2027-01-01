// GAME_EXTRA_FLAGS: @stackargs -fno-expensive-optimizations -mvu0-use-vf0-vf5
#include "sphereDamage.h"

typedef struct update5025 { // 0xa0
	/* 0x00 */ float initDistortScale;
	/* 0x04 */ float endDistortScale;
	/* 0x08 */ float flashInvTimer;
	/* 0x0c */ float exploScale;
	/* 0x10 */ s16 explodeTimer;
	/* 0x12 */ s16 initTime;
	/* 0x14 */ s16 flashTimer;
	/* 0x16 */ s16 bGroundRing;
	/* 0x18 */ s16 bDistort;
	/* 0x1a */ s16 bScreenFlash1;
	/* 0x1c */ s16 bShell;
	/* 0x1e */ s16 bScreenFlash2;
	/* 0x20 */ int numMoonRock;
	/* 0x24 */ int numSliver;
	/* 0x28 */ int numMoltenRock;
	/* 0x2c */ int numCloud;
	/* 0x30 */ s16 numPlumes;
	/* 0x32 */ s16 numLines;
	/* 0x34 */ s16 padA;
	/* 0x36 */ s16 bDirtyRing;
	/* 0x38 */ moby *pPlatform;
	/* 0x3c */ s16 bRandomRing;
	/* 0x3e */ s16 elecTimer;
	/* 0x40 */ int colorCenterCore1;
	/* 0x44 */ int colorCenterCore2;
	/* 0x48 */ int colorMoonRock;
	/* 0x4c */ int colorMoonRockGlow;
	/* 0x50 */ int colorSliver;
	/* 0x54 */ int colorMoltenRock;
	/* 0x58 */ int colorCloud;
	/* 0x5c */ int colorShell;
	/* 0x60 */ int colorRing;
	/* 0x64 */ int damageFlags;
	/* 0x68 */ float damageRadius;
	/* 0x6c */ float damageHp;
	/* 0x70 */ moby *pDamager;
	/* 0x74 */ moby *pDamageIgnore;
	/* 0x78 */ int padB[2];
	/* 0x80 */ vec4 groundRingNormal;
	/* 0x90 */ vec4 randomRingNormal;
} update5025_t;

#include "stack_args.h"
#include "stack_args_front.h"
#include "guber/RemoteHero.h"
#include "FXUtil.h"
#include "FXSpawn.h"

extern "C" {
extern GAMECAMERA GameCamera[4];
extern int gCurrentCameraIndex;
extern vec4 CollOutputNormal;

moby *CreateMoby(int, int);
float MB_randRot();
vec4 MB_FindGravity(vec4, int);
int MB_TrackMoby_OneFrame_Vel(moby *, moby *, vec4 &, vec4 &);
void Camera_StartShake(float, int, vec4, float, float, int);
float FastArcSin(float);
int CollSphere_Fix(vec4 *, int, moby *, float);
void MB_randSphere(vec4 &, float, float);
void M5025_Explode(moby *, vec4 &, vec4 &, float);

static inline s128 explosionCross(s128 a, s128 b)
{
	int acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0, %0, %2" : "+j"(b) : "l"(acc), "j"(a));
	return b;
}

moby *SpawnMoby_5025(vec4, float, int, int, int, int, int, s16, s16,
	s16, s16, s16, s16, s16, s16, float, float, float, int, moby *,
	int, int, int, int, int, int, int, int, int, s16, moby *, moby *, vec4) STACK_ARGS;

GAME_SECTION(SpawnMoby_5025)
moby *SpawnMoby_5025(vec4 pos, float exploScale, int bCameraShake, int numMoonRock, int numSliver,
	int numMoltenRock, int numCloud, s16 numLines, s16 numPlumes, s16 bDistort, s16 bShell,
	s16 bScreenFlash1, s16 bScreenFlash2, s16 bGroundRing, s16 bRandomRing, float pointLightRadius,
	float damageHp, float damageRadius, int damageFlags, moby *pPlatform, int colorCenterCore1,
	int colorCenterCore2, int colorMoonRock, int colorMoonRockGlow, int colorSliver, int colorMoltenRock,
	int colorCloud, int colorShell, int colorRing, s16 bDirtyRing, moby *pDamager, moby *pIgnore, vec4 externalVel)
{
	moby *pMoby = CreateMoby(5025, sizeof(update5025_t));
	if (pMoby) {
		pMoby->pos = pos;
		VU0_OP("vmove.w %0, vf0" : "+j"(pMoby->pos.v));
		pMoby->state = 0;
		pMoby->updateDist = 255;
		pMoby->drawDist = 255;
		update5025_t *pVar = (update5025_t *)pMoby->pVar;
		pMoby->rot.z = MB_randRot();
		register s128 cameraPos __asm__("vf4") = GameCamera[*(volatile int *)&gCurrentCameraIndex].pos.v;
		s128 location = pMoby->pos.v;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(cameraPos) : "j"(location));
		s128 fwd = sphereNormalize(cameraPos);
		vec4 up;
		up.v = MB_FindGravity(pMoby->pos, 1).v;
		mtx3 *basis = &pMoby->rMtx;
		basis->m_v1.v = sphereNormalize(explosionCross(up.v, fwd));
		((volatile mtx3 *)basis)->m_v2.v = explosionCross(fwd, basis->m_v1.v);
		((volatile mtx3 *)basis)->m_v0.v = fwd;
		pVar->exploScale = exploScale;
		pVar->numMoonRock = numMoonRock;
		pVar->explodeTimer = 60;
		pVar->numSliver = numSliver;
		pVar->numMoltenRock = numMoltenRock;
		pVar->numCloud = numCloud;
		pVar->numLines = numLines;
		pVar->bShell = bShell;
		pVar->numPlumes = numPlumes;
		pVar->pDamager = pDamager ? pDamager : pMoby;
		pVar->pDamageIgnore = pIgnore;
		pVar->initTime = 60;
		pVar->initDistortScale = exploScale * 2.0f;
		pVar->endDistortScale = exploScale * 4.0f;
		pVar->bScreenFlash1 = bScreenFlash1;
		pVar->bScreenFlash2 = bScreenFlash2;
		pVar->bDistort = bDistort;
		pVar->bGroundRing = bGroundRing;
		pVar->bRandomRing = bRandomRing;
		pVar->elecTimer = 8;
		pVar->colorCenterCore1 = colorCenterCore1;
		pVar->colorCenterCore2 = colorCenterCore2;
		pVar->colorMoonRock = colorMoonRock;
		pVar->colorMoonRockGlow = colorMoonRockGlow;
		pVar->colorSliver = colorSliver;
		pVar->colorMoltenRock = colorMoltenRock;
		pVar->colorCloud = colorCloud;
		pVar->colorShell = colorShell;
		pVar->pPlatform = pPlatform;
		pVar->colorRing = colorRing;
		pVar->damageHp = damageHp;
		pVar->damageRadius = damageRadius;
		pVar->damageFlags = damageFlags;
		pVar->bDirtyRing = bDirtyRing;
		if (pPlatform)
			MB_TrackMoby_OneFrame_Vel(pMoby, pPlatform, pMoby->pos, externalVel);

		FXU_Drawn_e drawn = IsDrawOK((char *)&FXSpawn + 8, pMoby->pos, 128.0f, exploScale * 3.0f);
		if (drawn != FXU_DRAWN_NO) {
			pVar->flashTimer = 10;
			pVar->flashInvTimer = 0.1f;
			if (bCameraShake)
				Camera_StartShake(0.075f, 40, pMoby->pos, 40.0f, 48.0f, 0);
			if (drawn == FXU_DRAWN_PARTIAL)
				pVar->bScreenFlash1 = 0;
			if (pVar->bDistort) {
				register s128 dir __asm__("vf3") = sphereNormalize(vecSub3Free(pMoby->pos.v, GameCamera[gCurrentCameraIndex].pos.v));
				register int idx __asm__("$3") = *(volatile int *)&gCurrentCameraIndex;
				register s128 forward __asm__("vf1") = vecLoadFree(GameCamera[idx].uMtx.m_v0.v);
				s128 prod;
				VU0_OP("vmul.xyzw %0, %1, %2" : "=j"(prod) : "j"(dir), "j"(forward));
				s128 saved[1];
				saved[0] = sphereSum(prod);
				float angle = 1.5707964f - FastArcSin(vecXFloatVu(saved[0]));
				pVar->bDistort = 0;
				if (angle < 0.4537856f)
					pVar->bDistort = 1;
			}
		} else {
			pVar->flashTimer = 0;
			pVar->bDistort = 0;
		}
		if (pVar->bGroundRing) {
			float radius = 1.0f;
			if (CollSphere_Fix(&pMoby->pos, 0x1004, 0, radius)) {
				pVar->groundRingNormal = CollOutputNormal;
				pVar->groundRingNormal.v = sphereNormalize(pVar->groundRingNormal.v);
			} else {
				register float inner __asm__("$f12") = radius;
				register float outer __asm__("$f13") = inner;
				MB_randSphere(pVar->groundRingNormal, inner, outer);
			}
			if (!(pVar->colorRing & 0xff000000))
				pVar->colorRing |= 0x80000000;
		}
		if (pVar->bRandomRing) {
			MB_randSphere(pVar->randomRingNormal, 1.0f, 1.0f);
			if (!(pVar->colorRing & 0xff000000))
				pVar->colorRing |= 0x80000000;
		}
		M5025_Explode(pMoby, up, externalVel, pointLightRadius);
	}
	return pMoby;
}
}

JUNK_ASM(func_0041BB00,
	"\taddiu $29, $29, 0xd0\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby5025", M5025_Explode);

extern "C" GAME_SECTION(M5025_DamageSphere) void M5025_DamageSphere(moby *pMoby, float hpDamage)
{
	update5025_t *pVar = (update5025_t *)pMoby->pVar;
	collDamIn_t hit;
	hit.pMoby = pVar->pDamager;
	hit.damageFlags = pVar->damageFlags;
	hit.damageHp = hpDamage;
	hit.momentum.v = ZeroVec.v;
	hit.flags = 1;
	hit.momentum.v = sphereNormalize(hit.momentum.v);
	hit.momentum.v = sphereMomentum(hit.momentum.v);
	hit.damageClass = 3;
	hit.damageStrength = 2;
	hit.damageIndex = pMoby->oClass;
	CollMobysSphere_Fix(pMoby->pos, pVar->damageRadius, 0, pVar->pDamageIgnore, &hit);
}
