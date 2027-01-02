#include "common.h"
#include "game_section.h"
#include "update/vectorRadius.h"
#include "mathfunc_inline.h"
#include "guber/Hero.h"
#include "mobyutil.h"
#include "lights.h"
#include "update/collDamIn.h"

extern moby *WPN_HoloShields[][4] __asm__("WPN_HoloShields");
extern int g_gameType __asm__("g_gameType");
extern int *D_221274 __asm__("D_221274");

int MB_FastBsphereCheck(vec4 bSphere, float draw_dist, float *closestDistSqr) __asm__("MB_FastBsphereCheck");

typedef struct update4265 {
	/* 0x00 */ vec4 vel;
	/* 0x10 */ float rot;
	/* 0x14 */ s16 timeOut;
	/* 0x16 */ u8 mpIndex;
	/* 0x17 */ char iGadgetLevel;
	/* 0x18 */ float sideGrow;
	/* 0x1c */ float upGrow;
	/* 0x20 */ s16 soundChannel;
	/* 0x22 */ char magneGrav;
	/* 0x23 */ s8 cBlinkCounter;
	/* 0x24 */ int pointLight;
	/* 0x28 */ int hitCounter;
	/* 0x2c */ s16 level99;
	/* 0x2e */ s16 pad;
	/* 0x30 */ s16 hitTimer;
	/* 0x32 */ char cSettledDown;
	/* 0x33 */ char team;
	/* 0x34 */ float fHitRot[2];
	/* 0x3c */ float fRotSpeed;
	/* 0x40 */ moby *pTarget;
	/* 0x44 */ float ringScroll1;
	/* 0x48 */ float ringScroll2;
	/* 0x4c */ float ringScroll3;
	/* 0x50 */ vec4 vTargetPos;
	/* 0x60 */ vec4 firedFromGrav;
	/* 0x70 */ float baseScroll;
	/* 0x74 */ float shieldScroll;
	/* 0x78 */ float scanScroll;
	/* 0x7c */ float extraScroll;
} update4265_t;

Hero *GB_GetLocalHeroFromSlot(int slot) __asm__("GB_GetLocalHeroFromSlot");
Hero *GB_GetHeroFromPlayerIndex(int playerIndex) __asm__("GB_GetHeroFromPlayerIndex");
float MB_randRange(float, float) __asm__("MB_randRange");
s32 NumModActive(GadgetBox *, s32, s32) __asm__("NumModActive");
bool AddGadgetXP(GadgetBox *, s32, s32) __asm__("AddGadgetXP");
void UpgradeGadget(GadgetBox *, s32, moby *, char *, s32, bool) __asm__("UpgradeGadget");
extern int g_gameRules __asm__("g_gameRules");
extern PointLight PointLights[] __asm__("PointLights");
int CreatePointLight(vec4 &pos, float radius, float backlight, float r, float g, float b) __asm__("CreatePointLight");

void M4265_AddGadgetXP(moby *pMoby, int iXP) __asm__("M4265_AddGadgetXP");

GAME_SECTION(M4265_AddGadgetXP) void M4265_AddGadgetXP(moby *pMoby, int iXP)
{
	update4265_t *pVar = (update4265_t *)pMoby->pVar;
	float xp = iXP;
	Hero *pHero = GB_GetLocalHeroFromSlot(0);
	if (pHero)
		xp += NumModActive(pHero->pGadgetBox, 8, 6) * 0.5f * xp;
	xp += MB_randRange(0.0f, 1.0f);

	pHero = GB_GetHeroFromPlayerIndex(pVar->mpIndex);
	if (g_gameType != 1 && AddGadgetXP(pHero->pGadgetBox, 8, (int)xp)) {
		moby *pGun = pHero->gadgets[0].pMoby;
		int player = ((int (**)(Hero *))pHero->__vtable)[19](pHero);
		UpgradeGadget(pHero->pGadgetBox, 8, pGun, (char *)&pHero->noWeaponSwitching, player, true);
	}
}

int M4265_GetHoloshieldDuration(int iGadgetLevel) __asm__("FUN_004332b0");

GAME_SECTION(FUN_004332b0) int M4265_GetHoloshieldDuration(int iGadgetLevel)
{
	register float duration __asm__("$f2") = 10.0f;
	if (iGadgetLevel < 10)
		duration += iGadgetLevel * 2;
	else {
		register float delta __asm__("$f0") = (float)(iGadgetLevel - 9);
		duration = delta * 0.3f + 28.0f;
	}
	return (int)duration;
}

bool M4265_DoneGrowing(update4265_t *pVar) __asm__("M4265_DoneGrowing");

GAME_SECTION(M4265_DoneGrowing) bool M4265_DoneGrowing(update4265_t *pVar)
{
	if (g_gameType == 1)
		return pVar->sideGrow >= 2.2f && pVar->upGrow >= 1.2f;
	return pVar->sideGrow >= 3.5f && pVar->upGrow >= 1.6f;
}

static inline s128 shieldResize(s128 v, float len)
{
	s128 one = vecOneFree();
	s128 saved[2];
	s128 scale = vecFromBitsFree(floatBits(len));
	s128 result = v;
	s128 sq;
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(result));
	s128 sum;
	int acc;
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(sq));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(one), "j"(sq), "l"(acc));
	int q;
	VU0_OP("vrsqrt Q,%1x,%2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(sum)) {
		VU0_ASM("vwaitq" : : "h"(q));
		result = qScale3Free(v);
	} else {
		result = vecClear3Free(result);
	}
	return result;
}

extern "C" GAME_SECTION(M4265_GrowShield) void M4265_GrowShield(moby *pMoby)
{
	update4265_t *pVar = (update4265_t *)pMoby->pVar;
	float height = g_gameType == 1 ? 1.2f : 1.6f;
	float width = g_gameType == 1 ? 2.2f : 3.5f;
	if (pVar->upGrow < height)
		pVar->upGrow += 0.1f;
	else
		pVar->upGrow = height;
	if (pVar->sideGrow < width) {
		if (pVar->upGrow == height)
			pVar->sideGrow += 0.25f;
	} else
		pVar->sideGrow = width;
	vec4 *m = &pMoby->rMtx.m_v0;
	m[1].v = shieldResize(m[1].v, pVar->sideGrow);
	vec4 *n = &pMoby->rMtx.m_v0;
	n[2].v = shieldResize(n[2].v, pVar->upGrow);
}

#include "globals.h"

extern COLLOUTPUT CollOutput __asm__("CollOutput");
int CollLine_Fix(vec4 *, vec4 *, int, moby *, void *) __asm__("CollLine_Fix");
s128 Lerp___dupe3(s128, s128, float) __asm__("Lerp___dupe3");

extern "C" GAME_SECTION(M4265_AdjustPosVsGround) bool M4265_AdjustPosVsGround(moby *pMoby)
{
	update4265_t *pVar = (update4265_t *)pMoby->pVar;
	/* The inline normalization spills its squared length and zero case. */
	s128 dot[1], zero[1];
	vec4 up, vCollStart, vCollEnd;
	vec4 *unit = &up;
	register s128 one __asm__("vf2") = vecOneFree();
	register s128 axis __asm__("vf1") = vecLoadFree(pMoby->rMtx.m_v2.v);
	register s128 sq __asm__("vf3") = vecSquareFree(axis);
	s128 acc = accSum2Free(sq);
	VU0_OP("vmaddz.x %0,%0,%1z" : "+j"(one) : "j"(sq), "j"(acc));
	vecStore(up.v, axis);
	int bits = vecBitsFree(one);
	dot[0] = one;
	qInvSqrt(one);
	if (bits) {
		qWait();
		unit->v = qScale3(vecLoad(unit->v));
	} else {
		axis = vecClear3Free(axis);
		zero[0] = axis;
		up.v = axis;
	}

	/* Retail scales the normalized shield axis by upGrow and two unit factors. */
	int val;
	__builtin_memcpy(&val, &pVar->upGrow, sizeof(val));
	s128 height = vecFromBitsFree(val);
	vec4 *start = &vCollStart;
	s128 offset = vecScale3Free(vecLoadFree(up.v), height);
	s128 unitBits = WORDS_CONST_X(0x3f800000);
	s128 pos = vecLoad(pMoby->pos.v);
	vec4 *end = &vCollEnd;
	s128 scale = vecFromBits(unitBits);
	register int flags __asm__("$6") = 2;
	offset = vecScale3(offset, scale);
	register moby *ignore __asm__("$7") = 0;
	offset = vecScale3(offset, scale);
	vecStore(vCollStart.v, pos);
	vCollEnd.v = vecSub3Free(pos, offset);
	if (CollLine_Fix(start, end, flags, ignore, 0)) {
		pMoby->pos.v = Lerp___dupe3(pMoby->pos.v, vecAdd3Free(vecLoadFree(CollOutput.ip.v), offset), 0.4f);
		return true;
	}
	return false;
}

void M4265_AddScrollSpeed(float &curScroll, float fSpeed) __asm__("M4265_AddScrollSpeed");

GAME_SECTION(M4265_AddScrollSpeed) void M4265_AddScrollSpeed(float &curScroll, float fSpeed)
{
	curScroll += fSpeed;
	if (curScroll >= 1.0f)
		curScroll -= 1.0f;
	else if (curScroll <= -1.0f)
		curScroll += 1.0f;
}

void M4265_CreatePointLight(moby *pMoby) __asm__("M4265_CreatePointLight");

GAME_SECTION(M4265_CreatePointLight) void M4265_CreatePointLight(moby *pMoby)
{
	update4265_t *pVar = (update4265_t *)pMoby->pVar;
	if (!g_gameType && !g_gameRules && pVar->pointLight == -1) {
		pVar->pointLight = CreatePointLight(pMoby->pos, 5.0f, 0.0f, 0.125f, 0.25f, 0.5f);
	} else {
		PointLight *pLight = &PointLights[pVar->pointLight];
		if (pLight) {
			s128 pos = vecLoad(pMoby->pos.v);
			s128 radius = vectorRadius(0x40a0);
			s128 rg, ba;
			register int red __asm__("$2");
			int green, alpha, blue;

			/* Pack the same RGB values and zero backlight for the existing light. */
			MMI_ASM("lui %0, 0x3e80\n\tlui %1, 0x3e00\n\tpextlw %2, %0, %1"
				: "=r"(green), "=r"(red), "=r"(rg));
			s128 w = vecFromBits(radius);
			MMI_ASM("addiu %0, $0, 0\n\tlui %1, 0x3f00\n\tpextlw %2, %0, %1"
				: "=r"(alpha), "=r"(blue), "=r"(ba));
			vecStore(pLight->pos.v, pos);
			pLight->color.v = wordsJoinLow(ba, rg);
			VU0_OP("vmove.w %0, %1" : "+j"(pos) : "j"(w));
			pLight->pos.v = pos;
		}
	}
}

bool M4265_BsphereCheck(moby *pMoby) __asm__("M4265_BsphereCheck");

GAME_SECTION(M4265_BsphereCheck) bool M4265_BsphereCheck(moby *pMoby)
{
	vec4 sphere;
	s128 radius = vectorRadius(0x40c0);
	s128 pos = pMoby->pos.v;
	VU0_OP("vmove.w %0, %1" : "+j"(pos) : "j"(radius));
	sphere.v = pos;
	if (MB_FastBsphereCheck(sphere, 96.0f, 0) >= 0)
		return true;
	return false;
}

#include "partfunc.h"
extern "C" {
void MB_randSphere(vec4 &, float, float);
int MB_rand(int);
int MB_randRangeInt(int, int);
PartInstance *SpawnPart_127(vec4 &, vec4 &, int, int, int, int, float, float, float, int);
GAME_SECTION(M4265_SpawnShotParts)
void M4265_SpawnShotParts(moby *pMoby, float fRad)
{
	vec4 pos, vel;
	vecStoreZero(vel.v);
	for (int i = 0; i < 2; ++i) {
		MB_randSphere(pos, 0.05f, fRad);
		pos.v = vecAdd3Free(pos.v, pMoby->pos.v);
		int color = MB_rand(2) ? 0x7f407fff : 0x7f80dfff;
		int timer = MB_randRangeInt(10, 20);
		PartInstance *part = SpawnPart_127(pos, vel, timer, MB_randRangeInt(-2, 2),
			color, color & 0xffffff, 31500.002f, 31500.002f, 7.0f, 0);
		if (part)
			part->tex = PartClassTexs[53][0];
	}
}
}

void M4265_ApplyImpact(moby *pMoby, moby *pTarget, collDamIn_t *pDamIn, int numImpactMods) __asm__("M4265_ApplyImpact");

GAME_SECTION(M4265_ApplyImpact) void M4265_ApplyImpact(moby *pMoby, moby *pTarget, collDamIn_t *pDamIn, int numImpactMods)
{
	if (!g_gameType) {
		struct {
			/* 0x00 */ vec4 lengthSq;
			/* 0x10 */ vec4 zero;
			/* 0x20 */ vec4 delta;
		} work;
		s128 src = pMoby->pos.v;
		s128 one = vecOne();
		s128 v = vecSub3Free(pTarget->pos.v, src);
		s128 sq = vecSquareFree(v);
		vec4 *dir = &work.delta;
		vecStore(dir->v, v);
		accSum2(sq);
		s128 len = accAddZ(one, sq);
		int nonzero = vecBits(len);
		vecStore(work.lengthSq.v, len);
		qInvSqrt(len);
		if (nonzero) {
			qWait();
			s128 temp;
			VU0_ASM("lqc2 %0, 0(%1)" : "=j"(temp) : "r"(dir), "m"(dir->v));
			dir->v = qScale3(temp);
		} else {
			s128 zero = vecZero3();
			work.delta.v = zero;
			vecStore(work.zero.v, zero);
		}

		register int strength __asm__("$4") = pDamIn->damageStrength;
		register int bits __asm__("$4");
		FLOAT_BITS_REG(bits, (float)strength);
		register s128 scaled __asm__("vf1") = work.delta.v;
		s128 scale = vecFromBitsV0Free(bits);
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(scaled) : "j"(scale));
		pDamIn->momentum.v = vecScale3Free(scaled, wordsConstX(0x3d888889));
	}
	if (numImpactMods > 0)
		pDamIn->damageFlags |= 0x20;
}

#include "network/nwObjects.h"
#include "guber/Gadget.h"
#include "guber/Guber.h"
#include "guber/HeroInitBodyState.h"

/* Prototype CML_OUT, 0x30 bytes on EE. */
typedef struct shieldHit {
	/* 0x00 */ vec4 ip;
	/* 0x10 */ vec4 normal;
	/* 0x20 */ moby *pMoby;
	/* 0x24 */ float t;
	/* 0x28 */ int pad[2];
} shieldHit_t;

extern "C" {
float GetGadgetDamage(GadgetBox *, int, int, int);
int GetActivePostFXMod(GadgetBox *, int);
GadgetDef &GetGadgetDef(int, int);
extern shieldHit_t shieldHits[] __asm__("D_0023AB10");
int CollMobysLine_Fix(vec4 *, vec4 *, int, moby *, int, shieldHit_t *);
void CollDamageMobyDirect(moby *, collDamIn_t &);
extern int kGidObjectTypeShift;
extern int kGidObjectTypeMask;
}

void M4265_CheckCollisions(moby *) __asm__("FUN_004339c0");
GAME_SECTION(FUN_004339c0)
void M4265_CheckCollisions(moby *self)
{
	register moby *pMoby __asm__("$21") = self;
	update4265_t *pVar = (update4265_t *)pMoby->pVar;
	float factor = 1.0f;
	Hero *hero = GB_GetHeroFromPlayerIndex(pVar->mpIndex);
	register long valid __asm__("$4") = 0;
	if (hero && hero->state != HERO_STATE_DROPPED && hero->pNetPlayer) {
		register s32 ready __asm__("$2") = hero->pNetPlayer->pNetPlayerData != 0;
		valid = ready;
	}
	register s32 flag __asm__("$2") = (u8)valid;
	if (flag)
		factor = hero->damageMultipler;

	collDamIn_t dam;
	dam.damageFlags = 0x801;
	dam.pMoby = pMoby;
	if (g_gameType == 1) {
		if ((u8)pVar->iGadgetLevel == 0)
			dam.damageHp = factor * 25.0f;
		else
			dam.damageHp = factor * 40.0f;
	} else {
		dam.damageHp = GetGadgetDamage(hero->pGadgetBox, 8, 0, 1);
	}
	dam.damageClass = 9;
	dam.flags = 0;
	if (g_gameType == 1)
		dam.damageStrength = 0;
	else
		dam.damageStrength = GetGadgetDef(8, 0).knockback;
	dam.damageIndex = pMoby->oClass;
	if (GetActivePostFXMod(hero->pGadgetBox, 8) == 3)
		dam.damageFlags |= 0x800000;
	if (GetActivePostFXMod(hero->pGadgetBox, 8) == 7)
		dam.damageFlags |= 0x80;
	if (GetActivePostFXMod(hero->pGadgetBox, 8) == 8)
		dam.damageFlags |= 0x40;
	if (GetActivePostFXMod(hero->pGadgetBox, 8) == 6)
		dam.damageFlags |= 0x100;
	if (GetActivePostFXMod(hero->pGadgetBox, 8) == 5)
		dam.damageFlags |= 0x400;

	int j = 0;
	int impact = NumModActive(hero->pGadgetBox, 8, 4);
	dam.damageStrength += impact;
	vec4 start, end;
	mtx3 &basis = pMoby->rMtx;

	/* Trace the center line, then the lower and upper edges in opposite directions. */
	for (; j < 3; ++j) {
		register s128 pos __asm__("vf3");
		switch (j) {
		case 0: {
			pos = pMoby->pos.v;
			s128 side = vecLoad(basis.m_v1.v);
			start.v = vecAdd3Free(vecCopy(pos), side);
			end.v = vecSub3Free(pos, vecLoad(basis.m_v1.v));
			break;
		}
		case 1:
		default: {
			pos = pMoby->pos.v;
			register float bits __asm__("$2") = 0.5f;
			s128 side = vecLoad(basis.m_v1.v);
			s128 up = vecLoad(basis.m_v2.v);
			s128 half = vecFromBits(bits);
			end.v = vecSub3Free(vecAdd3Free(vecCopyFree(pos), side), vecScale3Free(up, half));
			side = vecLoad(basis.m_v1.v);
			up = vecLoad(basis.m_v2.v);
			start.v = vecSub3Free(vecSub3Free(pos, side), vecScale3Free(up, half));
			break;
		}
		case 2: {
			pos = pMoby->pos.v;
			register float bits __asm__("$3") = 0.5f;
			s128 side = vecLoad(basis.m_v1.v);
			s128 up = vecLoad(basis.m_v2.v);
			s128 half = vecFromBits(bits);
			start.v = vecAdd3Free(vecAdd3Free(vecCopyFree(pos), side), vecScale3Free(up, half));
			side = vecLoad(basis.m_v1.v);
			up = vecLoad(basis.m_v2.v);
			end.v = vecAdd3Free(vecSub3Free(pos, side), vecScale3Free(up, half));
			break;
		}
		}

		Hero *owner = GB_GetHeroFromPlayerIndex(pVar->mpIndex);
		int team = owner ? owner->mpTeam : (u8)pVar->team;
		shieldHit_t *hits = shieldHits + 5;
		int count = CollMobysLine_Fix(&start, &end, 1, pMoby, 0, hits);
		for (int i = 0; i < count; ++i) {
			moby *target = hits[i].pMoby;
			if (g_gameType == 1) {
				Guber *object = GetObject(target);
				if (object && !((object->UID & kGidObjectTypeMask) >> kGidObjectTypeShift) && ((Hero *)object)->mpTeam == team)
					continue;
			}
			M4265_ApplyImpact(pMoby, target, &dam, impact);
			CollDamageMobyDirect(target, dam);
		}
	}
}

/* M4265_SpawnElecPart is compiled separately in moby4265Elec.cpp. */

void M4265_SetupStripColor(moby *pMoby, int iColor) __asm__("M4265_SetupStripColor");

GAME_SECTION(M4265_SetupStripColor) void M4265_SetupStripColor(moby *pMoby, int iColor)
{
	int edge = iColor & 0xffffff;
	for (int i = 0; i < 7; i++) {
		for (int j = 0; j < 2; j++) {
			D_221274[2 * i + j] = (i == 0 || i == 6) ? edge : iColor;
		}
	}
}

#include "draw.h"
#include "fastfunc.h"

extern "C" {
extern int *volatile shieldColors __asm__("D_221274");
float M4265_SidePosOffsets[4] GAME_GP_DATA = {1.4f, 1.35f, 1.23f, 0.9f};
extern volatile vec4 *volatile shieldXYZ __asm__("FXReg");
extern volatile st_t *volatile shieldST __asm__("D_221278");
}

extern "C" GAME_SECTION(M4265_SetupStripSTs) int M4265_SetupStripSTs(moby *pMoby, float fSofs, float fTofs,
																	 float fSrepeat, float fTrepeat)
{
	int rows = 7;
	int center = rows / 2;
	for (int i = 0; i < rows; i++) {
		int row = shieldAbsRow(center - i);
		float fS = M4265_SidePosOffsets[row] / M4265_SidePosOffsets[0] * 0.5f;
		for (int j = 0; j < 2; j++) {
			float parity = (j & 1) ? 1.0f : -1.0f;
			shieldST[i * 2 + j].s = (fS * parity + 0.5f + fSofs) * fSrepeat;
			shieldST[i * 2 + j].t = (i * (1.0f / (float)(rows - 1)) + fTofs) * fTrepeat;
		}
	}
	return rows * 2;
}
extern "C" GAME_SECTION(M4265_GetStripVerts) int M4265_GetStripVerts(moby *pMoby, vec4 *pMem)
{
	mtx3 *basis = &pMoby->rMtx;
	s128 up = vecScale3Free(basis->m_v2.v, wordsConstX(0x3f800000));
	s128 side = basis->m_v1.v;
	int rows = 7;
	int iCenterRow = rows / 2;

	up = vecScale3Free(up, wordsConstX(0x3eaaaaab));
	for (int i = 0; i < rows; ++i) {
		int iRowOfs = iCenterRow - i;
		s128 centre = vecAdd3Free(pMoby->pos.v, vecScale3Free(up, wordsFromFloat(iRowOfs)));
		iRowOfs = shieldAbsRow(iRowOfs);
		for (int j = 0; j < 2; ++j) {
			float fParity = (j & 1) ? 1.0f : -1.0f;
			register s128 width __asm__("vf2");
			VU0_OP("qmtc2.ni %1, %0" : "=j"(width) : "r"(*(volatile int *)&M4265_SidePosOffsets[iRowOfs]));
			s128 extend = vecScale3Free(vecScale3Free(side, width), wordsFromFloat(fParity));
			register s128 result __asm__("vf2");
			VU0_OP("vmove.xyzw %0, %1" : "=j"(result) : "j"(centre));
			pMem[i * 2 + j].v = vecAdd3Free(result, extend);
		}
	}
	return rows * 2;
}

extern "C" GAME_SECTION(M4265_SetupStripVerts) int M4265_SetupStripVerts(moby *pMoby, int iColor)
{
	mtx3 *basis = &pMoby->rMtx;
	s128 up = vecScale3Free(basis->m_v2.v, wordsConstX(0x3f800000));
	s128 side = basis->m_v1.v;
	int rows = 7;
	int iCenterRow = rows / 2;
	up = vecScale3Free(up, wordsConstX(0x3eaaaaab));
	int edge = iColor & 0xffffff;
	for (int i = 0; i < rows; ++i) {
		int iRowOfs = iCenterRow - i;
		s128 centre = vecAdd3Free(pMoby->pos.v, vecScale3Free(up, wordsFromFloat(iRowOfs)));
		iRowOfs = shieldAbsRow(iRowOfs);
		float fS = M4265_SidePosOffsets[iRowOfs] / M4265_SidePosOffsets[0] * 0.5f;
		for (int j = 0; j < 2; ++j) {
			register float fParity __asm__("$f0") = (j & 1) ? 1.0f : -1.0f;
			int widthBits = *(volatile int *)&M4265_SidePosOffsets[iRowOfs];
			register int bits __asm__("$9");
			FLOAT_BITS_ORDERED(bits, fParity);
			s128 width = vecFromBits(widthBits);
			volatile vec4 *dest = shieldXYZ;
			s128 across = vecFromBits(side);
			register int sign __asm__("$2") = bits;
			across = vecScale3(across, width);
			int last = rows - 1;
			s128 parity;
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(parity) : "r"(sign));
			volatile vec4 *spot = (volatile vec4 *)((i * 2 + j) * sizeof(vec4) + (u32)dest);
			s128 extend = vecScale3(across, parity);
			float denom = (float)last;
			register float sMult __asm__("$f0") = fS * fParity;
			register s128 centreCopy __asm__("vf2");
			VU0_OP("vmove.xyzw %0,%1" : "=j"(centreCopy) : "j"(centre));
			spot->v = vecAdd3(centreCopy, extend);
			shieldST[i * 2 + j].s = 0.5f + sMult;
			shieldST[i * 2 + j].t = (float)i * (1.0f / denom);
			shieldColors[i * 2 + j] = (i == 0 || i == last) ? edge : iColor;
		}
	}
	return rows * 2;
}

static inline s128 shieldLengthSquared(s128 r, s128 one)
{
	s128 prod = vecSquareFree(r);
	int acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(prod));
	s128 sum;
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(one), "j"(prod), "l"(acc));
	return sum;
}

static inline s128 shieldUnit(s128 v)
{
	s128 saved[2], r;
	r = v;
	s128 sum = shieldLengthSquared(v, vecOneFree());
	s128 *at = &r;
	int valid = vecBitsFree(sum);
	int q;
	VU0_ASM("vrsqrt Q, vf0w, %1x" : "=h"(q) : "j"(sum));
	saved[0] = sum;
	if (valid) {
		VU0_ASM("vwaitq" : : "h"(q));
		s128 temp = *at;
		VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(temp) : "h"(q));
		*at = temp;
	} else {
		*at = saved[1] = vecZero3Free();
	}
	return r;
}

extern vec4 *quadFXReg __asm__("FXReg");
extern float *quadST __asm__("D_221278");

extern "C" GAME_SECTION(M4265_SetupQuadVerts)
int M4265_SetupQuadVerts(moby *pMoby, float *sideOfs, int iColor, float fSofs, float fTscale,
	float fVofs, float fSrepeat, float fTrepeat)
{
	s128 up = shieldUnit(pMoby->rMtx.m_v2.v);
	int rows = 2;
	register int vb __asm__("$3");
	FLOAT_BITS_ORDERED(vb, fVofs);
	register s128 vertical __asm__("vf4") = vecScale3Free(up, vecFromBitsV0Free(vb));
	s128 side = pMoby->rMtx.m_v1.v;
	float half = 0.5f;
	int i = 0;
	/* A conventional do-while changes how SN GCC schedules the two rows. */
drawRow:
	do {
		register float width __asm__("$f1") = sideOfs[i] / sideOfs[0] * half;
		register s128 center __asm__("vf3") = vecAdd3Free(pMoby->pos.v, vertical);
		float yb = i * fTscale * half;
		register s128 rise __asm__("vf1");
		VU0_OP("qmtc2.ni %1,%0" : "=j"(rise) : "r"(up));
		center = vecAdd3Free(center, vecScale3Free(rise, wordsFromFloat(yb)));
		int j = 0;
		register int nextRow __asm__("$14") = i + 1;
		for (; j < 2; ++j) {
			register float parity __asm__("$f2") = (j & 1) ? 1.0f : -1.0f;
			register float s __asm__("$f0") = width * parity;
			register int radius __asm__("$3") = *(volatile int *)&sideOfs[i];
			register s128 rad __asm__("vf2");
			VU0_OP("qmtc2.ni %1,%0" : "=j"(rad) : "r"(radius));
			register vec4 *vertices __asm__("$4") = (*(vec4 *volatile *)&quadFXReg);
			register float pb __asm__("$3");
			FLOAT_BITS_ORDERED(pb, parity);
			register s128 across __asm__("vf1");
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(across) : "r"(side));
			register s128 bits __asm__("$2") = wordsFromFloat(pb);
			register s128 span __asm__("vf1") = vecScale3Free(across, rad);
			register s128 arg __asm__("vf2") = vecFromBitsFree(bits);
			vertices[i * 2 + j].v = vecAdd3Free(center, vecScale3Free(span, arg));
			register float *st0 __asm__("$3") = (*(float *volatile *)&quadST);
			st0[i * 4 + j * 2] = (s + 0.5f + fSofs) * fSrepeat;
			float *st1 = (*(float *volatile *)&quadST);
			st1[i * 4 + j * 2 + 1] = (float)i;
			D_221274[i * 2 + j] = iColor;
		}
		if ((i = nextRow) < rows)
			goto drawRow;
	} while (0);
	return rows * 2;
}

#include "camera.h"

extern "C" {
extern int D_3CFEE8[];
extern st_t D_21EA10[];
extern st_t *D_221278;
extern int FXReg;
float D_21EA08[2] GAME_GP_DATA = {0.91f, 1.41f};
int MB_Level99ColorTimeBased(int);
int FastTweenColor(int, int, float);
int M4265_SetupStripSTs(moby *, float, float, float, float);
/* The EE passes the two floats of st_t together in a single argument register. */
void STScale(void *, u64, float, float, int, st_t *);
void SetTexture(void *, int);
void SetBlendMode(int *, int, int, int);
void DrawStrip(void *, int, int, int);
}

static inline float shieldFacing(const mtx3 &cam, s128 b)
{
	s128 saved[1], one = vecOneFree(), prod = vecProductFree(cam.m_v0.v, b);
	int acc;
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(prod));
	VU0_OP("vmaddz.x %0,%0,%2z" : "+j"(one) : "l"(acc), "j"(prod));
	saved[0] = one;
	return vecXFloatVu(saved[0]);
}

static inline void shieldScale(const st_t &source, float scale, int count)
{
	st_t anchor = source;
	union { st_t st; u32 bits[2]; } copy;
	copy.st = anchor;
	STScale(&FXReg, ((u64)copy.bits[1] << 32) | copy.bits[0], scale, 1.0f, count, D_221278);
}

extern "C" GAME_SECTION(M4265_PostFX_Layer01) void M4265_PostFX_Layer01(moby *pMoby)
{
	update4265_t *pVar = (update4265_t *)pMoby->pVar;
	int team = (u8)pVar->team;
	int iColor = D_3CFEE8[team];
	if (pVar->level99)
		iColor = MB_Level99ColorTimeBased(0x80);
	iColor = (FastTweenColor(iColor, 0xff000000, 0.75f) & 0xffffff) | 0x99000000;
	if (pMoby->state == 5) {
		float time = pVar->timeOut;
		iColor = FastTweenColor(0, iColor, time / 20.0f);
	}

	int reverse = shieldFacing(Camera.uMtx, pMoby->rMtx.m_v0.v) > 0.0f;
	int iNumVerts = M4265_SetupStripVerts(pMoby, iColor);
	st_t stAnchor = D_21EA10[0];
	float flip = -1.0f;
	M4265_SetupStripSTs(pMoby, pVar->baseScroll, 0.0f, 1.0f, 1.0f);
	shieldScale(stAnchor, 1.0f, iNumVerts);
	SetTexture(&FXReg, 0x2a);
	SetBlendMode(&FXReg, 1, 1, 1);
	DrawStrip(&FXReg, iNumVerts, 1, 1);

	M4265_SetupStripSTs(pMoby, -pVar->baseScroll, 0.0f, 1.0f, 1.0f);
	shieldScale(stAnchor, flip, iNumVerts);
	DrawStrip(&FXReg, iNumVerts, 1, 1);

	if (g_gameType != 1) {
		M4265_SetupStripSTs(pMoby, pVar->extraScroll, -0.1f, 1.0f, 2.0f);
		shieldScale(stAnchor, 1.0f, iNumVerts);
		SetTexture(&FXReg, 0x1a);
		SetBlendMode(&FXReg, 0, 1, 1);
		DrawStrip(&FXReg, iNumVerts, 1, 1);
	}
	if (g_gameType != 1) {
		M4265_SetupStripSTs(pMoby, 0.0f, pVar->scanScroll, 1.0f, 2.5f);
		M4265_SetupStripColor(pMoby, 0xff151515);
		SetTexture(&FXReg, 0x1c);
		SetBlendMode(&FXReg, 0, 1, 1);
		DrawStrip(&FXReg, iNumVerts, 1, 1);
	}
	if (g_gameType != 1) {
		float fScroll = pVar->shieldScroll;
		if (reverse)
			fScroll = -fScroll;
		M4265_SetupQuadVerts(pMoby, D_21EA08, 0xaf202020, fScroll, -3.0f, 1.7f, 2.0f, 1.0f);
		if (reverse)
			shieldScale(stAnchor, flip, 4);
		SetTexture(&FXReg, 9);
		SetBlendMode(&FXReg, 0, 1, 1);
		DrawStrip(&FXReg, 4, 1, 1);
	}
}

extern vec4 hitCorners[4] __asm__("D_3CFFF0");
extern float D_3D0030[4][4][2] __asm__("D_3D0030");
extern s128 D_3CFFF0[4] __asm__("D_3CFFF0");
float Lerp___dupe2(float, float, float) __asm__("Lerp___dupe2");
void FastMemCopy(void *, const void *, int) __asm__("FastMemCopy");
void DrawQuad___dupe3(void *, int) __asm__("DrawQuad___dupe3");

extern "C" void M4265_PostFX_HitLayer01(moby *pMoby);
/* M4265_PostFX_HitLayer01 is built from moby4265PostFXHitLayer01.c. */

float FastAddRots(float, float) __asm__("FastAddRots");
float MB_randRot() __asm__("MB_randRot");
void FX_DrawCamFacingPoly(vec4 &, int, int, int, float, float, float) __asm__("FX_DrawCamFacingPoly");

extern "C" GAME_SECTION(M4265_DrawFlyingBall) void M4265_DrawFlyingBall(moby *pMoby)
{
	update4265_t *pVar = (update4265_t *)pMoby->pVar;
	float rot = FastAddRots(pVar->rot, 0.017453292f);
	pVar->rot = rot;
	FX_DrawCamFacingPoly(pMoby->pos, 0x39, 0x40505050, 1, 0.5f, 0.08f, FastAddRots(rot * 2.5f, 0.0f));
	FX_DrawCamFacingPoly(pMoby->pos, 0x2a, 0x207f2040, 1, 0.5f, 0.08f, FastAddRots(-pVar->rot * 1.5f, 0.0f));
	FX_DrawCamFacingPoly(pMoby->pos, 0x2c, 0x207f2040, 1, 0.5f, 0.08f, FastAddRots(pVar->rot, 0.0f));
	FX_DrawCamFacingPoly(pMoby->pos, 0x31, 0x20ff7f00, 1, 0.36f, 0.08f, pVar->rot * 0.5f);
	FX_DrawCamFacingPoly(pMoby->pos, 0x31, 0x0020ff7f, 1, 0.36f, 0.08f, pVar->rot * -0.5f);
	FX_DrawCamFacingPoly(pMoby->pos, 0x2f, 0x507f7f7f, 1, 0.11f, 0.08f, MB_randRot());
}

float MB_randRange2(float, float) __asm__("MB_randRange2");
s128 MB_RandomizeVector(float) __asm__("MB_RandomizeVector");
extern "C" int rand(void);
extern "C" PartInstance *SpawnPart_015(vec4 &, vec4 &, int, int, float, int, int, int, int, int);
extern "C" PartInstance *SpawnPart_044(vec4 &, vec4 &, int, int, int, int, float, float, float, float, float);

static inline int shieldTrailHeroReady(Hero *hero)
{
	typedef struct localFlag {
		/* 0x00 */ u8 value;
	} localFlag_t;
	localFlag_t valid;
	valid.value = 0;
	if (hero && hero->state != HERO_STATE_DROPPED && hero->pNetPlayer) {
		s32 ready = hero->pNetPlayer->pNetPlayerData != 0;
		valid.value = ready;
	}
	return valid.value;
}

extern "C"
void M4265_DrawParticleTrail(moby *pMoby, vec4 posIn, vec4 lpos);
/* M4265_DrawParticleTrail is built from moby4265DrawParticleTrail.c. */

void M4265_AddHoloShield(moby *pMoby, int playerIndex) __asm__("M4265_AddHoloShield");

GAME_SECTION(M4265_AddHoloShield) void M4265_AddHoloShield(moby *pMoby, int playerIndex)
{
	for (int i = 0; i < 4; i++) {
		if (!WPN_HoloShields[playerIndex][i]) {
			WPN_HoloShields[playerIndex][i] = pMoby;
			return;
		}
	}
}

int M4265_HoloShieldCacheFull(int playerIndex) __asm__("M4265_HoloShieldCacheFull");

GAME_SECTION(M4265_HoloShieldCacheFull) int M4265_HoloShieldCacheFull(int playerIndex)
{
	for (int i = 0; i < 4; i++) {
		if (!WPN_HoloShields[playerIndex][i])
			return 0;
	}
	return 1;
}

int M4265_RemoveHoloShield(moby *pMoby, int playerIndex) __asm__("M4265_RemoveHoloShield");

GAME_SECTION(M4265_RemoveHoloShield) int M4265_RemoveHoloShield(moby *pMoby, int playerIndex)
{
	for (int i = 0; i < 4; i++) {
		if (WPN_HoloShields[playerIndex][i] == pMoby) {
			WPN_HoloShields[playerIndex][i] = 0;
			return 1;
		}
	}
	return 0;
}

/* UpdateMoby_4265 is built from moby4265Update.c. */
