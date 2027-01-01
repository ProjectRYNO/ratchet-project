#include "common.h"
#include "game_section.h"
#include "../mobyutil.h"
#include "mathfunc_inline.h"
#include "guber/Hero.h"
#include "lights.h"
#include "update/rocket.h"

#include "guber/GameController.h"
#include "guber/GadgetBox.h"
#include "guber/HeroInitBodyState.h"
#include "actuator.h"

struct Hero;

typedef struct update9747 {
	/* 0x00 */ vec4 vTargetPos[6];
	/* 0x60 */ vec4 vFireDir;
	/* 0x70 */ vec4 vFirePos;
	/* 0x80 */ float actionTimer;
	/* 0x84 */ int fireCount;
	/* 0x88 */ Hero *pUser;
	/* 0x8c */ float blend_fac;
	/* 0x90 */ moby *pTarget;
	/* 0x94 */ float targetModZ;
	/* 0x98 */ short pointlight;
	/* 0x9a */ short pointlighttimer;
	/* 0x9c */ int ipad[1];
	/* 0xa0 */ int candidateTimer;
	/* 0xa4 */ int lookMode;
	/* 0xa8 */ int actuatorIdx;
	/* 0xac */ char cFlapTimer;
	/* 0xad */ char cCurShown;
	/* 0xae */ char targetTimer;
	/* 0xaf */ char cFireTimer;
} update9747_t;

extern "C" {
GAME_SECTION(M9747_GetHero)
Hero *M9747_GetHero(moby *pMoby)
{
	update9747_t *pVar = (update9747_t *)pMoby->pVar;
	return pVar->pUser;
}
}

JUNK_ASM(func_004312B8,
	"\tsltu $2, $0, $2\n"
	"\tnop\n"
	"\tsw $2, 0($28)\n"
	"\tnop\n"
	"\taddiu $2, $2, 0\n"
	"\tnop\n");

/* CollOutput.ip at +0x20. Retail loads through the member address. */
extern "C" vec4 CollOutputIP;
int CollLine_Fix(vec4 *, vec4 *, int, moby *, void *) __asm__("CollLine_Fix");
float MB_randRange2(float, float) __asm__("MB_randRange2");

bool M9747_SetupTargetPaths(vec4, mtx3 &, vec4 *, int) __asm__("M9747_SetupTargetPaths");
GAME_SECTION(M9747_SetupTargetPaths)
bool M9747_SetupTargetPaths(vec4 barrel, mtx3 &shot, vec4 *targets, int count)
{
	vec4 start, end, middle, left;
	s128 reach = WORDS_CONST_X(0x40400000);
	s128 point = barrel.v;
	start.v = point;
	point = vecAdd3Free(point, vecScale3Free(shot.m_v0.v, reach));
	end.v = point;
	middle.v = point;
	if (CollLine_Fix(&start, &end, 0x82, 0, 0))
		return false;
	start.v = vecAdd3Free(middle.v, vecScale3Free(shot.m_v2.v, reach));
	end.v = vecSub3Free(middle.v, vecScale3Free(shot.m_v2.v, reach));
	if (CollLine_Fix(&start, &end, 0x82, 0, 0))
		middle.v = vecAdd3Free(CollOutputIP.v, vecScale3Free(shot.m_v2.v, reach));
	start.v = middle.v;

	register s128 width __asm__("$16") = WORDS_CONST_X(0x40e00000);
	s128 off = shot.m_v1.v;
	VU0_OP("vmulx.xyz %0,%0,%1x" : "+j"(off) : "j"(width));
	end.v = vecAdd3Free(middle.v, off);
	int hit = CollLine_Fix(&start, &end, 0x82, 0, 0);
	s128 span = width;
	if (hit)
		left.v = CollOutputIP.v;
	else
		left.v = end.v;
	end.v = vecSub3Free(middle.v, vecScale3Free(shot.m_v1.v, span));
	s128 right = CollLine_Fix(&start, &end, 0x82, 0, 0) ? CollOutputIP.v : end.v;
	s128 step = vecScale3Free(vecSub3Free(right, left.v), wordsFromFloat(1.0f / (count + 1)));
	middle.v = left.v;
	for (int i = 0; i < count; ++i) {
		middle.v = vecAdd3Free(middle.v, step);
		targets[i].v = vecAdd3Free(middle.v, vecScale3Free(shot.m_v2.v, wordsFromFloat(MB_randRange2(0.0f, 1.0f))));
		s128 lateral = vecScale3Free(shot.m_v1.v, wordsFromFloat(MB_randRange2(0.0f, 0.4f)));
		targets[i].v = vecAdd3Free(targets[i].v, lateral);
	}
	return true;
}

extern "C" {
GAME_SECTION(M9747_SetRocketTargets)
bool M9747_SetRocketTargets(moby *pMoby, vec4 vBarrelPos, mtx3 &shotMtx)
{
	update9747_t *pVar = (update9747_t *)pMoby->pVar;
	bool result = M9747_SetupTargetPaths(vBarrelPos, shotMtx, pVar->vTargetPos, 6);
	pVar->vFirePos = vBarrelPos;
	return result;
}
}

struct GadgetEvent;
/* Retail indexes from one byte before the six rocket indices at 0x21e930. */
extern u8 rocketOrder[7] __asm__("D_21E92F");
extern "C" void GetMobyJointWorld(moby *, int, vec4 &);
extern "C" moby *SpawnMoby_9923(moby *, vec4 &, s128, s128, s128, Hero *, float, int);
extern "C" GAME_SECTION(M9747_SpawnRocket)
void M9747_SpawnRocket(moby *pMoby, GadgetEvent *pEvent)
{
	update9747_t *pVar = (update9747_t *)pMoby->pVar;
	int noId = -1;
	int rocketIndex = rocketOrder[(u8)pVar->cCurShown];
	vec4 pos;
	GetMobyJointWorld(pMoby, rocketIndex + 1, pos);
	s128 dir = rocketNormalize(vecSub3Free((rocketIndex + pVar->vTargetPos)->v, pVar->vFirePos.v));
	s128 move = rocketNormalize(vecAdd3Free(pVar->vFireDir.v, vecScale3Free(dir, WORDS_CONST_X(0x3e99999a))));
	moby *pRocket = SpawnMoby_9923(pMoby, pos, dir, (rocketIndex + pVar->vTargetPos)->v, move, pVar->pUser, 0.5f, noId);
	if (pRocket) {
		update9923_t *vars = (update9923_t *)pRocket->pVar;
		pRocket->pParent = pMoby;
		vars->shotUID = noId;
	}
}

extern "C" {
extern PointLight PointLights[];
int CreatePointLight(vec4 &, float, float, float, float, float);
void DeletePointLight(int);
int FastDecTimer___dupe2(short *);
void GetMobyJointWorld(moby *, int, vec4 &);

/* Not byte-exact yet: the red and green mfc1 instructions are reversed. */
GAME_SECTION(M9747_UpdatePointLights)
void M9747_UpdatePointLights(moby *pMoby)
{
	update9747_t *pVar = (update9747_t *)pMoby->pVar;
	typedef struct fireVectors {
		/* 0x00 */ vec4 pos;
		/* 0x10 */ vec4 dir;
	} fireVectors_t;
	fireVectors_t fire;
	if (!pVar->pUser)
		return;
	if (pMoby->animSeqId != 2 && pVar->pointlighttimer > 0) {
		float r, g, b;

		if (pVar->pointlighttimer > 12) {
			int dur = 15 - pVar->pointlighttimer;
			float durInv = 1.0f / 3.0f;
			r = dur * durInv;
			g = dur * 0.8f * durInv;
			b = dur * 0.5f * durInv;
		} else {
			int dur = pVar->pointlighttimer;
			float durInv = 1.0f / 12.0f;
			r = dur * durInv;
			g = dur * 0.8f * durInv;
			b = dur * 0.5f * durInv;
		}
		if (pVar->pUser->raisedGunArm) {
			register s128 vertical __asm__("$2") = pMoby->rMtx.m_v1.v;
			fire.dir.v = vertical;
			register int neg __asm__("$2") = 0xbf800000;
			s128 scale;
			VU0_OP("qmtc2.ni %1,%0" : "=j"(scale) : "r"(neg));
			fire.dir.v = vecScale3Free(vecLoadFree(fire.dir.v), scale);
			GetMobyJointWorld(pMoby, 0, fire.pos);
		} else {
			register s128 dir __asm__("$3") = pVar->pUser->fireDir.v.v;
			fire.dir.v = dir;
			GetMobyJointWorld(pMoby, 0, fire.pos);
		}
		register s128 dir __asm__("vf3") = fire.dir.v;
		register s128 pos __asm__("vf2") = fire.pos.v;
		VU0_OP("vadd.xyz %0,%0,%1" : "+j"(pos) : "j"(dir));
		fire.pos.v = pos;
		register s128 step __asm__("$4") = WORDS_CONST_X(0x3e99999a);
		register s128 offset __asm__("vf3");
		VU0_OP("qmtc2.ni %1,%0" : "=j"(offset) : "r"(step));
		pos = vecAdd3Free(pos, vecScale3Free(pVar->pUser->pMoby->rMtx.m_v2.v, offset));
		fire.pos.v = pos;
		register int index __asm__("$4") = pVar->pointlight;
		if (index == -1) {
			pVar->pointlight = CreatePointLight(fire.pos, 8.0f, 0.0f, r, g, b);
		} else {
			PointLight *light = &PointLights[index];
			light->pos.v = pos;
			register int green __asm__("$7"), red __asm__("$8");
			FLOAT_BITS_REG(green, g);
			FLOAT_BITS_REG(red, r);
			register s128 rg __asm__("$5");
			rg = wordsMergeLowFree(green, red);
			register int blue __asm__("$8");
			FLOAT_BITS_REG(blue, b);
			register int alpha __asm__("$2") = 0;
			register s128 ba __asm__("$3");
			MMI_OP("pextlw %0,%1,%2" : "=r"(ba) : "r"(alpha), "r"(blue));
			s128 color = vecLoad(light->color.v);
			// Pack the radius in W and preserve the existing backlight in color.w.
			register int eight __asm__("$8");
			register s64 zw __asm__("$2");
			MMI_OP("lui %0,0x4100\n\tdsll32 %1,%0,0" : "=r"(eight), "=r"(zw));
			register s128 radius __asm__("$2");
			MMI_OP("pcpyld %0,%1,$0" : "=r"(radius) : "r"(zw));
			register s128 rgb __asm__("$3");
			MMI_OP("pcpyld %0,%1,%2" : "=r"(rgb) : "r"(ba), "r"(rg));
			register s128 w __asm__("vf3");
			w = vecFromBitsFree(radius);
			VU0_OP("vmove.w %0,%1" : "+j"(pos) : "j"(w));
			register s128 c __asm__("vf3");
			c = vecFromBitsFree(rgb);
			VU0_ASM("vmove.xyz %0,%1" : "+j"(color) : "j"(c));
			vecStore(light->pos.v, pos);
			light->color.v = color;
		}
		FastDecTimer___dupe2(&pVar->pointlighttimer);
	} else if (pVar->pointlight != -1) {
		DeletePointLight(pVar->pointlight);
		pVar->pointlight = -1;
		pVar->pointlighttimer = 0;
	}
	if (pMoby->animSeqId == 2) {
		if (pVar->pointlight != -1)
			DeletePointLight(pVar->pointlight);
		pVar->pointlight = -1;
		pVar->pointlighttimer = 0;
	}
}
}

extern "C" {
extern int worldUpdateTime;
extern int BFG_WorldFireTime;
extern int BFG_NumTargets;
extern moby *BFG_TargetList[30];
/* Linker address of the aligned vec4 at 0x2210e0. */
extern char firePosStart __asm__("BFG_FirePos");
int BFG_FireHandled GAME_GP_DATA = 1;
int BFG_ClassIgnoreList[3] GAME_GP_DATA = {0x23f7, 0x2613, -1};
moby *MB_autoTarget3D(vec4, vec4, float, float, float, int &, moby **, int, moby **, float, float, int, int *, short, short, short, int);

GAME_SECTION(M9747_PickTargets)
void M9747_PickTargets(vec4 vPos, vec4 vFireDir)
{
	*(vec4 *)&firePosStart = vPos;
	BFG_WorldFireTime = worldUpdateTime;
	BFG_FireHandled = 0;
	MB_autoTarget3D(vPos, vFireDir, 4.712389f, 1.3962634f, 70.0f, BFG_NumTargets, BFG_TargetList, 30, 0,
		1.3962634f, 1.22173047f, 1, BFG_ClassIgnoreList, 1, -1, 0, 0);
}
}

extern "C" {
extern GameData g_GameControllerData;
void GB_AssignLocalPlayerToWeapon(moby *, Hero **);
void GB_SetGunpointMobyIfTarget(Hero *);
int GetGadgetLevel(GadgetBox *, int);
void BangelizeWeapons(moby *, int, int);
s32 GetGadgetEvent(Hero *, u8, bool, GadgetEvent *);
void MB_setState(moby *, int, int);
void MB_transAnim(moby *, int, float, int);
int FastDecTimer___dupe5(float *);
int FastDecTimer___dupe4(char *);
s16 sound_MobyPlay(u32, u32, moby *);
void actuator_killWave(int, PAD *);
int actuator_SetWave(actuatorWave *, PAD *);
int GadgetAmmoAdd(GadgetBox *, int, int);
int GB_GadgetIdToIndex(int);
float GetGadgetRefireRate(int);
void PlayFiringAnim(Hero *, int);
}
extern actuatorWave M9747_AW[8] __asm__("D_3CEEB0");

static inline int launcherFirstFrame(moby *m)
{
	if ((m->triggers ^ 1) & 1) {
		m->triggers |= 1;
		return 1;
	}
	return 0;
}

static inline s128 launcherCross(s128 a, s128 b)
{
	int acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	s128 r = vecCopyFree(b);
	VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(r));
	return r;
}

static inline s128 launcherCrossInPlace(s128 a, s128 b)
{
	int acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(b) : "l"(acc), "j"(b), "j"(a), "0"(b));
	return b;
}

void UpdateMoby_9747(moby *) __asm__("FUN_00431a50");
GAME_SECTION(FUN_00431a50)
void UpdateMoby_9747(moby *pMoby)
{
	update9747_t *pVar = (update9747_t *)pMoby->pVar;
	vec4 barrel;

	GadgetEvent event;
	if (pMoby->state == 0)
		GB_AssignLocalPlayerToWeapon(pMoby, &pVar->pUser);
	if (!M9747_GetHero(pMoby))
		return;
	if (!pVar->pUser->isLocal)
		GB_SetGunpointMobyIfTarget(pVar->pUser);
	M9747_UpdatePointLights(pMoby);
	BangelizeWeapons(pMoby, 10, GetGadgetLevel(pVar->pUser->pGadgetBox, 10));
	pMoby->bangles = 0;
	for (int i = 0; i < (u8)pVar->cCurShown; ++i)
		pMoby->bangles |= 1 << i;
	GetMobyJointWorld(pMoby, 0, barrel);
	int trigger = GetGadgetEvent(pVar->pUser, 0, true, &event);
	switch (pMoby->state) {
	case 0:
		MB_setState(pMoby, 1, -1);
		pVar->pointlight = -1;
		pVar->candidateTimer = 5;
		pVar->cCurShown = 6;
		pVar->actuatorIdx = -1;
		pVar->pointlighttimer = 0;
		pVar->pTarget = 0;
		pVar->actionTimer = 0.0f;
		pVar->lookMode = 0;
	case 1:
		if (pMoby->animFlags & 2)
			MB_transAnim(pMoby, 1, 0.0f, 4);
		FastDecTimer___dupe5(&pVar->actionTimer);
		if (pVar->pUser->state == HERO_STATE_LOOK) {
			Hero *h = pVar->pUser;
			typedef s32 (*initBodyState_t)(Hero *, s32, s32, bool, bool);
			((initBodyState_t *)h->__vtable)[15](h, HERO_STATE_TARGETING, 0, false, true);
		}
		if (pVar->pUser->lockOn.pMoby)
			pVar->pUser->attack.pGunPointMoby = pVar->pUser->lockOn.pMoby;
		if (trigger == 8)
			MB_setState(pMoby, 2, -1);
		else if (trigger == 4)
			sound_MobyPlay(2, 0, pMoby);
		if ((trigger != 8 || !pVar->pUser->firing) && pVar->actuatorIdx >= 0) {
			actuator_killWave(pVar->actuatorIdx, pVar->pUser->pPad);
			pVar->actuatorIdx = -1;
		}
		if (pMoby->state != 2)
			break;
	case 2:
		if (launcherFirstFrame(pMoby)) {
			mtx3 shot;
			// Preserve the temporary up vector at sp + 0x80.
			volatile vec4 up;
			register s128 shotUp __asm__("vf2");
			VU0_OP("vmr32.xyzw %0, vf0" : "=j"(shotUp));
			up.v = shotUp;
			shot.m_v2.v = shotUp;
			s128 forward = pVar->pUser->mtx.m_v0.v;
			VU0_OP("sqc2 %1, %0" : "=m"(shot.m_v0.v) : "j"(forward));
			s128 side = launcherCross(shotUp, forward);
			shot.m_v1.v = side;
			shot.m_v0.v = launcherCrossInPlace(side, shotUp);
			if ((!M9747_SetRocketTargets(pMoby, barrel, shot)) & 0xff) {
				GadgetAmmoAdd(pVar->pUser->pGadgetBox, 10, 1);
				MB_setState(pMoby, 1, -1);
				sound_MobyPlay(3, 0, pMoby);
				break;
			}
			sound_MobyPlay(0, 0, pMoby);
			g_GameControllerData.playerStats.weaponShotsFired[pVar->pUser->mpIndex][GB_GadgetIdToIndex(10)]++;
			pVar->actionTimer = GetGadgetRefireRate(10);
			pVar->pointlighttimer = 15;
			pVar->actuatorIdx = actuator_SetWave(M9747_AW, pVar->pUser->pPad);
			pVar->vFireDir = shot.m_v0;
			MB_transAnim(pMoby, 2, 0.0f, 0);
			PlayFiringAnim(pVar->pUser, -1);
			M9747_PickTargets(pMoby->pos, shot.m_v0);
		}
		if (FastDecTimer___dupe4(&pVar->cFireTimer)) {
			pVar->cFireTimer = 6;
			M9747_SpawnRocket(pMoby, &event);
			if (FastDecTimer___dupe4(&pVar->cCurShown))
				MB_setState(pMoby, 3, -1);
		}
		break;
	case 3:
		if (launcherFirstFrame(pMoby) && pVar->pUser)
			pVar->cFlapTimer = pVar->pUser->timers.gadgetRefire * 0.7f;
		if (FastDecTimer___dupe4(&pVar->cFlapTimer)) {
			MB_transAnim(pMoby, 1, 0.0f, 15);
			if (!*(u8 *)&pVar->cCurShown)
				pVar->cCurShown = 6;
			MB_setState(pMoby, 4, -1);
		}
		break;
	case 4:
		if (pMoby->animFlags & 2)
			MB_setState(pMoby, 1, -1);
		break;
	}
}
