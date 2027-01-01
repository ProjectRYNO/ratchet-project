#include "common.h"
#include "game_section.h"
#include "../mobyutil.h"
#include "mathfunc_inline.h"
#include "guber/Hero.h"
#include "lights.h"
#include "update/rocket.h"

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby9747", FUN_00431a50);
