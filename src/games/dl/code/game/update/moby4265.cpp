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

/* Not byte-exact yet: 2 instruction words differ (absolute value of the row offset, always -3 through 3). */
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
		iRowOfs = __builtin_abs(iRowOfs);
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

static inline s128 shieldReference()
{
	register s128 x __asm__("$5") = WORDS_CONST_X(0xbf800000);
	register int y __asm__("$4") = fastZero();
	register s128 xy __asm__("$3");
	MMI_ASM("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
	register int z __asm__("$6");
	register s128 zw __asm__("$2");
	MMI_ASM("addiu %1,$0,0\n\tpextlw %0,$0,%1" : "=r"(zw), "=&r"(z));
	register s128 word __asm__("$4");
	MMI_OP("pcpyld %0,%1,%2" : "=r"(word) : "r"(zw), "r"(xy));
	return word;
}

/* Not byte-exact yet: 6 instruction words differ (independent scheduling and addition instead of OR for the low bits of sqrt(2)). */
extern "C" GAME_SECTION(M4265_PostFX_HitLayer01) void M4265_PostFX_HitLayer01(moby *pMoby)
{
	update4265_t *pVar = (update4265_t *)pMoby->pVar;
	int color = D_3CFEE8[(u8)pVar->team];
	if (pVar->level99)
		color = MB_Level99ColorTimeBased(128);
	int light = FastTweenColor(color, -1, 0.2f);
	register int rgb __asm__("$3") = 0xffffff;
	light &= rgb;
	register int alpha __asm__("$3") = 0xb0000000;
	color = light | alpha;

	s128 scratch[1], mat[4], upSaved[1], zeroSaved[1], saved[1];
	register s128 axis __asm__("vf8") = vecLoadFree(pMoby->rMtx.m_v0.v);
	register float step __asm__("$f14") = pVar->hitTimer;
	register float threshold __asm__("$f0") = 8.0f;
	float start;
	if (step > threshold) {
		register float speed __asm__("$f1") = -32.0f;
		register float diff __asm__("$f0") = step - 40.0f;
		diff /= speed;
		step = fastAbs(diff);
		start = 0.7f;
	} else {
		step /= threshold;
		start = 0.2f;
	}
	saved[0] = axis;
	register float lerped __asm__("$f0") = Lerp___dupe2(start, 2.0f, step);
	register float scale __asm__("$f21");
	register vec4 *position __asm__("$20");
	register s128 sqrtHigh __asm__("$16");
	/* Rotate the hit quad around the shield normal and draw this layer. */
	{
		register s128 normal __asm__("vf8");
		normal = *(volatile s128 *)saved;
		scale = lerped;
		register float angle __asm__("$f1") = ((volatile update4265_t *)pVar)->fHitRot[0];
		register float half __asm__("$f2") = 0.5f;
		int bits;
		register s128 zero __asm__("vf1");
		register float nz __asm__("$f0");
		VU0_OP("vsub.xyzw %0,vf0,vf0":"=j"(zero));
		register s128 zBits __asm__("$2");
		register s128 up __asm__("vf3");
		VU0_OP("vmr32.xyzw %0,vf0":"=j"(up));
		register s128 nb __asm__("$3");
		VU0_ASM("qmfc2.ni %0,%1":"=r"(nb):"j"(normal));
		MMI_OP("pextuw %0,$0,%1":"=r"(zBits):"r"(nb));
		register float cutoff __asm__("$f3") = 0.9f;
		VU0_ASM("mtc1 %1,%0":"=f"(nz):"r"(zBits));
		angle *= half;
		register s128 sc __asm__("vf2");
		FLOAT_BITS_ORDERED(bits, angle);
		FAST_ABS_REG(nz, nz);
		register s128 arg __asm__("vf15") = vecFromBits(bits);
		*(volatile s128 *)scratch = up;
		register s128 pair __asm__("$4");
		VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1":"=r"(pair),"+j"(arg):"i"(VU0_SIN_COS));
		register vec4 *pos __asm__("$7") = &pMoby->pos;
		VU0_OP("qmtc2.ni %1,%0":"=j"(sc):"r"(pair));
		position = pos;
		register s128 quat __asm__("vf9");
		VU0_OP("vmulx.xyz %0,%1,%2x":"=j"(quat):"j"(normal),"j"(sc));
		vecStore(upSaved[0], up);
		zeroSaved[0] = zero;
		VU0_OP("vsuby.w %0,%1,%2y":"+j"(quat):"j"(zero),"j"(sc));
		register s128 side __asm__("vf1");
		int acc;
		if (nz < cutoff) {
			s128 axis = vecLoad(upSaved[0]);
			VU0_ASM("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(axis), "j"(normal));
			register s128 ref __asm__("vf2") = vecLoad(upSaved[0]);
			side = vecCopyFree(normal);
			VU0_ASM("vopmsub.xyz %0,%0,%1" : "+j"(side) : "j"(ref), "l"(acc));
			mat[0] = normal;
		} else {
			s128 axis = shieldReference();
			side = vecCopyFree(normal);
			register s128 ref __asm__("vf2") = vecFromBitsFree(axis);
			VU0_ASM("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(ref), "j"(normal));
			mat[0] = normal;
			VU0_ASM("vopmsub.xyz %0,%0,%1" : "+j"(side) : "j"(ref), "l"(acc));
		}
		mat[1] = side;
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(normal), "j"(side));
		VU0_ASM("vopmsub.xyz %0, %0, %1" : "+j"(side) : "j"(normal), "l"(acc));
		mat[2] = side;
		register int sqrtBitsx __asm__("$2");
		WORDS_CONST_X_ORDERED(sqrtBitsx, 0x3fb50000);
		register s128 x __asm__("vf5") = vecLoad(mat[0]);
		sqrtBitsx |= 0x4f3;
		register s128 factor __asm__("vf7");
		register s128 qqx __asm__("vf1");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(qqx) : "r"(sqrtBitsx));
		register int sqrtBitsy __asm__("$3") = 0x3fb504f3;
		VU0_ASM("vmulx.xyzw %0,%1,%0x" : "+j"(qqx) : "j"(quat));
		register float scaleBits __asm__("$2");
		FLOAT_BITS_REG(scaleBits, scale);
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(qqx), "j"(x));
		register s128 ttx __asm__("vf2");
		register s128 sizeBits __asm__("$2") = wordsFromFloat(scaleBits);
		VU0_ASM("vmaddaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(x), "j"(qqx));
		VU0_ASM("qmtc2.ni %1,%0":"=j"(factor):"r"(sizeBits));
		VU0_ASM("vopmsub.xyz %0, %1, %2" : "=j"(ttx) : "j"(x), "j"(qqx), "l"(acc));
		register s128 y __asm__("vf4") = vecLoad(mat[1]);
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(qqx), "j"(ttx));
		register s128 qqy __asm__("vf3");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(qqy) : "r"(sqrtBitsy));
		VU0_ASM("vmaddaw.xyz ACC, %1, vf0w" : "+l"(acc) : "j"(x));
		VU0_OP("vmulx.xyz %0,%0,%1x" : "+j"(y) : "j"(factor));
		VU0_ASM("vmulx.xyzw %0,%1,%0x" : "+j"(qqy) : "j"(quat));
		VU0_ASM("vopmsub.xyz %0, %1, %2" : "+j"(x) : "j"(ttx), "j"(qqx), "l"(acc));
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(qqy), "j"(y));
		register int sqrtBitsz __asm__("$2") = 0x3fb504f3;
		VU0_OP("vmaddaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(y), "j"(qqy));
		register s128 tty __asm__("vf6");
		VU0_ASM("vopmsub.xyz %0, %1, %2" : "=j"(tty) : "j"(y), "j"(qqy), "l"(acc));
		register s128 z __asm__("vf1") = vecLoadFree(mat[2]);
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(qqy), "j"(tty));
		register s128 qqz __asm__("vf2");
		mat[1] = y;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(qqz) : "r"(sqrtBitsz));
		VU0_ASM("vmaddaw.xyz ACC, %1, vf0w" : "+l"(acc) : "j"(y));
		VU0_OP("vmulx.xyz %0,%0,%1x" : "+j"(z) : "j"(factor));
		VU0_OP("vmulx.xyzw %0,%1,%0x" : "+j"(qqz) : "j"(quat));
		VU0_ASM("vopmsub.xyz %0, %1, %2" : "+j"(y) : "j"(tty), "j"(qqy), "l"(acc));
		register s64 high __asm__("$2");
		register s128 one __asm__("$3");
		WORDS_CONST_X_ORDERED(one, 0x3f800000);
		high = (s64)one << 32;
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(qqz), "j"(z));
		register s128 translation __asm__("vf3") = pos->v;
		VU0_ASM("vmaddaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(z), "j"(qqz));
		s128 w;
		MMI_OP("pcpyld %0, %1, $0" : "=r"(w) : "r"(high));
		register s128 ttz __asm__("vf6");
		VU0_ASM("vopmsub.xyz %0, %1, %2" : "=j"(ttz) : "j"(z), "j"(qqz), "l"(acc));
		vecStore(mat[2], z);
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(qqz), "j"(ttz));
		register s128 hom __asm__("vf7") = vecFromBitsFree(w);
		VU0_ASM("vmaddaw.xyz ACC, %1, vf0w" : "+l"(acc) : "j"(z));
		VU0_ASM("vmove.w %0, %1" : "+j"(translation) : "j"(hom));
		mat[3] = translation;
		VU0_OP("vopmsub.xyz %0, %1, %2" : "+j"(z) : "j"(ttz), "j"(qqz), "l"(acc));
		vecStore(mat[0], x);
		s128 *corners = D_3CFFF0;
		int i = 0;
		mat[1] = y;
		mat[2] = z;
		WORDS_CONST_X_ORDERED(sqrtHigh, 0x3fb50000);
		for (; i < 4; ++i) {
			register s128 c __asm__("vf3") = *corners++;
			int acc;
			register s128 out __asm__("vf1");
			s128 *dest = (s128 *)FXReg;
			VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(mat[0]), "j"(c));
			VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+l"(acc) : "j"(mat[1]), "j"(c));
			VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+l"(acc) : "j"(mat[2]), "j"(c));
			VU0_OP("vmaddw.xyzw %0, %1, %2w" : "=j"(out) : "j"(mat[3]), "j"(c), "l"(acc));
			*(volatile s128 *)scratch = out;
			dest[i] = out;
		}
		register st_t *dst __asm__("$4") = D_221278;
		register float (*coords)[4][2] __asm__("$5") = D_3D0030;
		saved[0] = normal;
		FastMemCopy(dst, coords[3], 32);
		scale *= 0.5f;
		D_221274[0] = color;
		D_221274[1] = color;
		D_221274[2] = color;
		D_221274[3] = color;
		SetTexture(&FXReg, 0x48);
		SetBlendMode(&FXReg, 1, 1, 1);
		DrawQuad___dupe3(&FXReg, 1);
	}

	color = FastTweenColor(color, -1, 0.8f);
	/* Rotate the hit quad around the shield normal and draw this layer. */
	{
		register s128 normal __asm__("vf8");
		normal = *(volatile s128 *)saved;
		register float angle __asm__("$f0") = ((volatile update4265_t *)pVar)->fHitRot[1];
		register float cutoff __asm__("$f2") = 0.9f;
		int bits;
		register s128 nb __asm__("$3");
		VU0_ASM("qmfc2.ni %0,%1":"=r"(nb):"j"(normal));
		angle *= 0.5f;
		register float nz __asm__("$f1");
		register s128 zBits __asm__("$2");
		MMI_OP("pextuw %0,$0,%1":"=r"(zBits):"r"(nb));
		VU0_ASM("mtc1 %1,%0":"=f"(nz):"r"(zBits));
		register s128 up __asm__("$4") = vecLoadGpr(upSaved[0]);
		register s128 pair __asm__("$2");
		FLOAT_BITS_REG(bits, angle);
		register s128 quat __asm__("vf9");
		register s128 zero __asm__("vf2") = vecLoadFree(zeroSaved[0]);
		FAST_ABS_REG(nz, nz);
		register s128 arg __asm__("vf15") = vecFromBitsFree(bits);
		register s128 sc __asm__("vf1");
		VU0_OP("vcallms %2\n\tqmfc2.i %0, %1":"=r"(pair),"+j"(arg):"i"(VU0_SIN_COS));
		VU0_OP("qmtc2.ni %1,%0":"=j"(sc):"r"(pair));
		*(volatile s128 *)scratch = up;
		VU0_OP("vmulx.xyz %0,%1,%2x":"=j"(quat):"j"(normal),"j"(sc));
		VU0_OP("vsuby.w %0,%1,%2y":"+j"(quat):"j"(zero),"j"(sc));
		register s128 side __asm__("vf1");
		int acc;
		if (nz < cutoff) {
			register s128 ref __asm__("vf7") = up;
			VU0_ASM("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(ref), "j"(normal));
			side = vecCopyFree(normal);
			VU0_ASM("vopmsub.xyz %0,%0,%1" : "+j"(side) : "j"(ref), "l"(acc));
			mat[0] = normal;
		} else {
			s128 axis = shieldReference();
			side = vecCopyFree(normal);
			register s128 ref __asm__("vf2") = vecFromBitsFree(axis);
			VU0_ASM("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(ref), "j"(normal));
			mat[0] = normal;
			VU0_ASM("vopmsub.xyz %0,%0,%1" : "+j"(side) : "j"(ref), "l"(acc));
		}
		mat[1] = side;
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(normal), "j"(side));
		VU0_ASM("vopmsub.xyz %0, %0, %1" : "+j"(side) : "j"(normal), "l"(acc));
		mat[2] = side;
		register s128 factor __asm__("vf7");
		register s64 sqrtBitsx __asm__("$16") = (s64)sqrtHigh + 0x4f3;
		register s128 x __asm__("vf5") = vecLoad(mat[0]);
		register s128 qqx __asm__("vf1");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(qqx) : "r"(sqrtBitsx));
		register int sqrtBase __asm__("$2");
		WORDS_CONST_X_ORDERED(sqrtBase, 0x3fb50000);
		int sqrtBitsy = sqrtBase | 0x4f3;
		VU0_OP("vmulx.xyzw %0,%1,%0x" : "+j"(qqx) : "j"(quat));
		VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(qqx), "j"(x));
		register float scaleBits __asm__("$3");
		FLOAT_BITS_REG(scaleBits, scale);
		VU0_OP("vmaddaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(x), "j"(qqx));
		register s128 ttx __asm__("vf3");
		register s128 sizeBits __asm__("$3") = wordsFromFloat(scaleBits);
		register s128 qqy __asm__("vf2");
		VU0_OP("vopmsub.xyz %0, %1, %2" : "=j"(ttx) : "j"(x), "j"(qqx), "l"(acc));
		VU0_OP("qmtc2.ni %1,%0":"=j"(factor):"r"(sizeBits));
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(qqx), "j"(ttx));
		register s128 y __asm__("vf4") = vecLoad(mat[1]);
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(qqy) : "r"(sqrtBitsy));
		VU0_ASM("vmaddaw.xyz ACC, %1, vf0w" : "+l"(acc) : "j"(x));
		VU0_OP("vmulx.xyz %0,%0,%1x" : "+j"(y) : "j"(factor));
		VU0_ASM("vmulx.xyzw %0,%1,%0x" : "+j"(qqy) : "j"(quat));
		VU0_OP("vopmsub.xyz %0, %1, %2" : "+j"(x) : "j"(ttx), "j"(qqx), "l"(acc));
		register int sqrtBitsz __asm__("$2");
		WORDS_CONST_X_ORDERED(sqrtBitsz, 0x3fb50000);
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(qqy), "j"(y));
		sqrtBitsz |= 0x4f3;
		VU0_ASM("vmaddaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(y), "j"(qqy));
		register s128 tty __asm__("vf6");
		register s128 z __asm__("vf1") = vecLoad(mat[2]);
		VU0_ASM("vopmsub.xyz %0, %1, %2" : "=j"(tty) : "j"(y), "j"(qqy), "l"(acc));
		vecStore(mat[1], y);
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(qqy), "j"(tty));
		register s128 qqz __asm__("vf3");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(qqz) : "r"(sqrtBitsz));
		VU0_ASM("vmaddaw.xyz ACC, %1, vf0w" : "+l"(acc) : "j"(y));
		VU0_OP("vmulx.xyz %0,%0,%1x" : "+j"(z) : "j"(factor));
		VU0_ASM("vmulx.xyzw %0,%1,%0x" : "+j"(qqz) : "j"(quat));
		VU0_OP("vopmsub.xyz %0, %1, %2" : "+j"(y) : "j"(tty), "j"(qqy), "l"(acc));
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(qqz), "j"(z));
		register s128 one __asm__("$3");
		WORDS_CONST_X_ORDERED(one, 0x3f800000);
		register s64 high __asm__("$2");
		high = (s64)one << 32;
		VU0_ASM("vmaddaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(z), "j"(qqz));
		register s128 translation __asm__("vf2") = position->v;
		register s128 ttz __asm__("vf6");
		VU0_ASM("vopmsub.xyz %0, %1, %2" : "=j"(ttz) : "j"(z), "j"(qqz), "l"(acc));
		s128 w;
		MMI_OP("pcpyld %0, %1, $0" : "=r"(w) : "r"(high));
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(qqz), "j"(ttz));
		vecStore(mat[2], z);
		register s128 hom __asm__("vf7") = vecFromBitsFree(w);
		VU0_ASM("vmaddaw.xyz ACC, %1, vf0w" : "+l"(acc) : "j"(z));
		VU0_OP("vmove.w %0, %1" : "+j"(translation) : "j"(hom));
		VU0_ASM("vopmsub.xyz %0, %1, %2" : "+j"(z) : "j"(ttz), "j"(qqz), "l"(acc));
		mat[3] = translation;
		mat[0] = x;
		mat[1] = y;
		mat[2] = z;
		vec4 *corners = hitCorners;

		int i;
		for (i = 0; i < 4; i++) {
			register s128 c __asm__("vf3") = (corners++)->v;
			int acc;
			register s128 out __asm__("vf1");
			s128 *dest = (s128 *)FXReg;
			VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(mat[0]), "j"(c));
			VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+l"(acc) : "j"(mat[1]), "j"(c));
			VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+l"(acc) : "j"(mat[2]), "j"(c));
			VU0_OP("vmaddw.xyzw %0, %1, %2w" : "=j"(out) : "j"(mat[3]), "j"(c), "l"(acc));
			*(volatile s128 *)scratch = out;
			dest[i] = out;
		}
		register float (*coords)[4][2] __asm__("$5") = D_3D0030;
		FastMemCopy(D_221278, coords[3], 32);
		D_221274[0] = color;
		D_221274[1] = color;
		D_221274[2] = color;
		D_221274[3] = color;
		SetTexture(&FXReg, 0x48);
		SetBlendMode(&FXReg, 1, 1, 1);
		DrawQuad___dupe3(&FXReg, 1);
	}
}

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

static inline s128 shieldTrailSum(s128 v)
{
	s128 sq = vecSquareFree(v);
	s128 sum;
	int acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(vecOneFree()), "j"(sq), "l"(acc));
	return sum;
}

static inline float shieldTrailLength(s128 v)
{
	s128 saved[2];
	return vecXFloatVu(vecSqrtXSaved(shieldTrailSum(v), saved));
}

static inline s128 shieldTrailStep(s128 delta, float spacing)
{
	s128 saved[2];
	saved[0] = shieldTrailSum(delta);
	s128 dir = vecCopyFree(delta);
	int bits;
	int state;
	s128 scale;
	VU0_RSQRT_FLOAT(state, bits, scale, spacing, saved[0]);
	register s128 step __asm__("vf1");
	if (vecBitsFree(saved[0])) {
		qWait();
		VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(step), "=h"(state) : "0"(dir), "h"(state));
	} else {
		step = vecClear3Free(delta);
	}
	return step;
}

static inline u8 shieldTrailBlend(int alpha)
{
	if (alpha == 64)
		return 72;
	return 68;
}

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

/* Not byte-exact yet: 1 instruction word differs (subtraction from zero for strictly positive speed). */
extern "C" GAME_SECTION(M4265_DrawParticleTrail)
void M4265_DrawParticleTrail(moby *pMoby, vec4 posIn, vec4 lpos)
{
	vec4 to, from;
	from = lpos;
	to = posIn;
	update4265_t *pVar = (update4265_t *)pMoby->pVar;
	Hero *hero = GB_GetHeroFromPlayerIndex(pVar->mpIndex);
	if (!shieldTrailHeroReady(hero))
		hero = GB_GetLocalHeroFromSlot(0);
	float length = shieldTrailLength(pVar->vel.v);
	int num = (int)(length / 0.1f);
	vec4 pos = from;
	s128 step = shieldTrailStep(vecSub3Free(to.v, from.v), length / num);
	for (int i = 0; i < num; ++i) {
		vec4 vel;
		float zero = 0.0f;
		int spin = (int)MB_randRange2(1.0f, 3.0f);
		float speed = MB_randRange(0.1f, 0.2f) * 0.016666668f;
		vel.v = vecScale3Free(hero->ground.gravity.v, wordsFromFloat(zero - speed));
		int life = MB_randRangeInt(3, 6);
		int alpha, color;
		if (rand() & 2) {
			alpha = 64;
			color = 0xff7f40;
		} else {
			alpha = 96;
			color = 0xff4040;
		}
		PartInstance *part = SpawnPart_044(pos, vel, life, alpha, color, spin, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
		pos.v = vecAdd3Free(pos.v, step);
		if (part) {
			part->tex = PartClassTexs[23][0];
			part->gs_alpha = shieldTrailBlend(alpha);
		}
	}
	if (pVar->timeOut < 60 && MB_rand(2)) {
		vec4 fragVel;
		fragVel.v = vecScale3Free(pVar->vel.v, WORDS_CONST_X(0xbd088889));
		s128 jitter = MB_RandomizeVector(0.10000001f);
		fragVel.v = vecAdd3Free(fragVel.v, jitter);
		s128 *raised = &fragVel.v;
		*raised = vecAddZFree(*raised, WORDS_CONST_X(0x3d4cccce));
		int color = MB_rand(2) ? 0x7f407fff : 0x7f80dfff;
		PartInstance *part = SpawnPart_015(pMoby->pos, fragVel, color, 255, 94500.0f, MB_randRangeInt(10, 20), 0, -1, -1, 0);
		if (part) {
			register s128 bits __asm__("$3") = WORDS_CONST_X(0x3ada740e);
			register s64 upper __asm__("$2") = (s64)bits << 32;
			s128 value;
			VU0_ASM("lqc2 %0, %1" : "=j"(value) : "m"(*(s128 *)part->update));
			s128 lane;
			MMI_OP("pcpyld %0,%1,$0" : "=r"(lane) : "r"(upper));
			VU0_OP("vmove.w %0, %1" : "+j"(value) : "j"(lane));
			*(s128 *)part->update = value;
			part->tex = PartClassTexs[53][0];
		}
	}
}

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

#include "mobyfunc.h"
#include "sound.h"
#include "guber/LocalHero.h"

extern "C" {
extern LocalHero *MyHero;
extern int *gNumLocalHeroes;
extern LocalHero g_LocalHero[];
extern moby *CollMobyList[];
extern vec4 CollOutputIP;
extern void *pRegistered_PostDraws;
void M4265_SpawnElecPart(moby *);
bool WPN_MP_AddGravity(vec4 &, vec4 &, vec4 &, float, bool);
int FastDecTimer___dupe2(short &);
void MB_setState(moby *, int, int);
void *MobyGetInterface___dupe2(int, int, int);
void RegisterDrawFunction(void *&, void (*)(moby *), moby *);
void DeletePointLight(int);
SoundData *sound_GetChannelFromHandle(s16);
void sound_Kill(int);
void WPN_ClearCachedTargets(moby *);
void DeleteMoby(moby *);
s16 sound_MobyPlay(u32, u32, moby *);
int CollMobysSphere_Fix(vec4 &, float, int, moby *, collDamIn_t *);
TargetVars *MB_getTargetVars(moby *);
int WPN_CheckCacheForTargetable(moby *, moby *);
void WPN_CacheTarget(moby *, moby *, int);
moby *SpawnMoby6249(moby *, vec4, vec4, float, int, int);
void WPN_AddGravity(vec4 &, vec4 &, float);
void SetMobyAmbientLights(moby *, u32, u32, u32);
int IsMobyPlayingSound(moby *, s16);
void WPN_UpdateCachedTargets(moby *);
int Lerp(int, int, float);
void PostUpdateMoby(moby *);
}

static inline vec4 shieldVector(s128 value)
{
	vec4 v = {value};
	return v;
}

static inline moby *shieldOwner(Hero *p)
{
	return shieldTrailHeroReady(p) ? p->pMoby : 0;
}

static inline vec4 shieldSphere(const s128 &source)
{
	register s128 value __asm__("$3");
	WORDS_CONST_X_ORDERED(value, 0x40c00000);
	register s64 high __asm__("$2") = (s64)value << 32;
	s128 v = source;
	s128 w;
	MMI_OP("pcpyld %0, %1, $0" : "=r"(w) : "r"(high));
	register s128 radius __asm__("vf5") = vecFromBitsFree(w);
	VU0_OP("vmove.w %0, %1" : "+j"(v) : "j"(radius));
	return shieldVector(v);
}

static inline void shieldUnitAt(s128 *at)
{
	s128 saved[2];
	register s128 v __asm__("vf1") = *at;
	register s128 sum __asm__("vf2") = shieldLengthSquared(v, vecOneFree());

	int valid = vecBitsFree(sum);
	vecStore(saved[0], sum);
	int q;
	VU0_ASM("vrsqrt Q, vf0w, %1x" : "=h"(q) : "j"(sum));
	if (valid) {
		VU0_ASM("vwaitq" : : "h"(q));
		s128 temp = *at;
		VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(temp) : "h"(q));
		*at = temp;
	} else {
		*at = saved[1] = vecZero3Free();
	}
}

static inline int shieldEnteredState(moby *m)
{
	if ((m->triggers ^ 1) & 1) {
		m->triggers |= 1;
		return 1;
	}
	return 0;
}

static inline int shieldOutsideMap(s128 p)
{
	int r = 0;
	if (vecXFloat(p) < 2.0f || vecXFloat(p) > 1021.0f || vecYFloat(p) < 2.0f || vecYFloat(p) > 1021.0f
		|| vecZFloat(p) < 2.0f || vecZFloat(p) > 1021.0f) {
		r = 1;
	}
	return (u8)r;
}

/* Squared distance between two points. */
static inline float shieldDistanceSquared(s128 a, s128 b)
{
	s128 saved[2];
	s128 product = vecSquareFree(vecSub3Free(a, b));
	s128 sum = vecSum3SelfFree(product, vecOneFree());

	saved[0] = sum;
	return vecXFloat(sum);
}

static inline int shieldWithinDistance(s128 a, s128 b, float limit)
{
	int r = 1;
	s128 saved[2];
	s128 product = vecSquareFree(vecSub3Free(a, b));
	s128 sum = vecSum3Free(vecOneFree(), product);

	register s128 bits __asm__("$2") = vecToGpr(sum);
	saved[0] = sum;
	if (!(vecXFloat(bits) < limit)) {
		r = 0;
	}
	return (u8)r;
}

/* Release the light, looping sound and shield cache entry. */
static inline void shieldRelease(moby *pMoby, update4265_t *q)
{
	SoundData *snd;
	if (q->pointLight != -1) {
		DeletePointLight(q->pointLight);
	}
	q->pointLight = -1;
	snd = sound_GetChannelFromHandle(q->soundChannel);
	if (snd != 0 && pMoby == snd->pMoby && snd->status != 0) {
		sound_Kill(q->soundChannel);
		q->soundChannel = -1;
	}
	M4265_RemoveHoloShield(pMoby, q->mpIndex);
}

static inline void shieldDestroy(moby *pMoby, update4265_t *q)
{
	shieldRelease(pMoby, q);
	if ((u8)q->iGadgetLevel >= 9) {
		WPN_ClearCachedTargets(pMoby);
	}
	DeleteMoby(pMoby);
}

void UpdateMoby_4265(moby *) __asm__("FUN_00433f30");
/* Not byte-exact yet: 14 instruction words differ (scheduling and vector register allocation). */
GAME_SECTION(FUN_00433f30) void UpdateMoby_4265(moby *pMoby)
{
	update4265_t *pVar = (update4265_t *)pMoby->pVar;
	Hero *pHero = GB_GetHeroFromPlayerIndex(pVar->mpIndex);
	vec4 vLastPos = pMoby->pos;
	float fMaxUp;
	float fMaxSide;
	float scale;
	s128 *mtx;
	float size;

	if ((u8)pVar->iGadgetLevel >= 0x62) {
		pVar->level99 = 1;
	}
	M4265_AddScrollSpeed(pVar->baseScroll, 0.01f);
	M4265_AddScrollSpeed(pVar->extraScroll, 0.006f);
	M4265_AddScrollSpeed(pVar->scanScroll, 0.005f);
	M4265_AddScrollSpeed(pVar->shieldScroll, 0.015f);
	pVar->fHitRot[0] = FastAddRots(pVar->fHitRot[0], 0.0f);
	pVar->fHitRot[1] = FastAddRots(pVar->fHitRot[1], pVar->fRotSpeed);
	if ((u8)pVar->iGadgetLevel >= 9 && pMoby->state != 0) {
		M4265_SpawnElecPart(pMoby);
	}
	fMaxUp = 1.6f;
	if (g_gameType == 1) {
		fMaxUp = 1.2f;
	}
	fMaxSide = 3.5f;
	if (g_gameType == 1) {
		fMaxSide = 2.2f;
	}
	switch (pMoby->state) {
	case 0: {
		/* In flight, test the center and both edges before deploying. */
		vec4 aim;
		s128 vCollCS, vCollCE, vCollRS, vCollRE, vCollLS, vCollLE;
		int hit;

		if (shieldEnteredState(pMoby)) {
			pVar->timeOut = 0x14;
		}
		aim.v = shieldResize(pVar->firedFromGrav.v, 0.2f);
		aim.v = vecAdd3Free(aim.v, pMoby->pos.v);
		pVar->magneGrav = WPN_MP_AddGravity(pVar->firedFromGrav, aim, pVar->vel, (1.0f / 300.0f), (u8)pVar->magneGrav != 0);
		pMoby->pos.v = vecAdd3Free(pMoby->pos.v, pVar->vel.v);
		if (shieldOutsideMap(pMoby->pos.v)) {
			shieldDestroy(pMoby, pVar);
			return;
		}
		{
			u32 where = (u32)(&pMoby->rMtx.m_v0.v);

			mtx = (s128 *)where;
		}
		{
			s128 pos = pMoby->pos.v;
			s128 half = wordsConstX(0x3f000000);
			s128 step;

			vCollCS = vecSub3Free(pos, vecScale3Free(mtx[2], half));
			step = vecScale3Free(pVar->vel.v, wordsConstX(0x40400000));
			vCollCE = vecSub3Free(vecAdd3Free(pos, step), vecScale3Free(mtx[2], half));
			vCollRS = vecSub3Free(vecAdd3Free(pos, mtx[1]), vecScale3Free(mtx[2], half));
			vCollRE = vecSub3Free(vecAdd3Free(vecAdd3Free(pos, mtx[1]), step), vecScale3Free(mtx[2], half));
			vCollLS = vecSub3Free(vecSub3Free(pos, mtx[1]), vecScale3Free(mtx[2], half));
			vCollLE = vecSub3Free(vecAdd3Free(vecSub3Free(pos, mtx[1]), step), vecScale3Free(mtx[2], half));
		}
		hit = 0;
		if (CollLine_Fix((vec4 *)&vCollCS, (vec4 *)&vCollCE, 0x82, 0, 0) != 0
			|| CollLine_Fix((vec4 *)&vCollRS, (vec4 *)&vCollRE, 0x82, 0, 0) != 0
			|| CollLine_Fix((vec4 *)&vCollLS, (vec4 *)&vCollLE, 0x82, 0, 0) != 0) {
			hit = 2;
		}
		M4265_GrowShield(pMoby);
		if (M4265_DoneGrowing(pVar) == 0) {
			M4265_AdjustPosVsGround(pMoby);
		}
		if (hit == 0) {
			moby *ride = shieldOwner(pHero);
			int restore = 0;
			void *hook;

			if (ride != 0 && ride->collData != 0) {
				ride->collData = 0;
				restore = 1;
			}
			hook = MobyGetInterface___dupe2(0x260a, 0, 4);
			if (hook != 0) {
				(*(void (**)(int))hook)(0);
			}
			if (CollLine_Fix(&vLastPos, &pMoby->pos, 0x1000, pMoby->pParent, 0) != 0) {
				moby *h = CollOutput.pMoby;
				if (h != 0 && h->state != 0xfe && h->state != 0xfd) {
					if (h->oClass != 0x253a && h->oClass != 0x2554 && h->oClass != 0x2555 && h->oClass != 0x2556) {
						if (h->oClass != 0x2557) {
							hit = 1;
						}
					}
				} else {
					hit = 2;
				}
			}
			if (hook != 0) {
				(*(void (**)(int))hook)(1);
			}
			if (restore) {
				ride->collData = (int *)ride->pClass->collision;
			}
		}
		if (FastDecTimer___dupe2(pVar->timeOut) != 0 || hit != 0) {
			s128 n;
			register s128 side __asm__("vf4");
			register s128 wide __asm__("$3");
			register s128 top __asm__("vf6");
			s128 move;
			register s128 up __asm__("vf3");
			mtx3 *m;

			move = shieldResize(pVar->firedFromGrav.v, 0.1f);
			pMoby->pos.v = vecAdd3Free(pMoby->pos.v, move);
			MB_setState(pMoby, 1, -1);
			{
				s128 way = pVar->firedFromGrav.v;

				shieldUnitAt(&way);
				/* Build the shield basis and scale its side and up vectors independently. */
				register s128 forward __asm__("vf1") = pMoby->rMtx.m_v0.v;
				n = way;

				register float len __asm__("$f0") = ((volatile update4265_t *)pVar)->sideGrow;
				register s128 ahead __asm__("vf2");
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(ahead) : "r"(n));
				register int magnitude __asm__("$2");
				FLOAT_BITS_ORDERED(magnitude, len);
				int acc;
				VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(ahead), "j"(forward));
				VU0_OP("vmove.xyzw %0, %1" : "=j"(side) : "j"(forward));
				VU0_OP("vopmsub.xyz %0, %1, %2" : "+j"(side) : "j"(forward), "j"(ahead), "l"(acc));
				VU0_OP("vmove.xyzw %0, %1" : "=j"(top) : "j"(ahead));
				VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(side), "j"(ahead));
				register s128 sq __asm__("vf1");
				VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(side));
				VU0_ASM("vopmsub.xyz %0, %1, %2" : "+j"(top) : "j"(ahead), "j"(side), "l"(acc));
				register s128 scaleSide __asm__("vf3");
				VU0_OP("qmtc2.ni %1, %0" : "=j"(scaleSide) : "r"(magnitude));
				s128 scratch[2];
				VU0_ASM("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
				register s128 one __asm__("vf2") = vecOneFree();
				VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(sq) : "j"(one), "l"(acc));
				register s128 copy __asm__("vf5");
				int q;
				/* Keep each VU setup and its vrsqrt together to preserve EE scheduling. */
				VU0_ASM("vmove.xyzw %0, %1" : "=j"(copy) : "j"(side)); VU0_ASM("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scaleSide), "j"(sq));

				scratch[0] = sq;
				if (vecBitsFree(sq)) {
					VU0_ASM("vwaitq" : : "h"(q));
					VU0_OP("vmove.xyzw %0, %1" : "=j"(side) : "j"(copy));
					VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(side) : "h"(q));
				} else {
					side = vecZero3();
				}
				copy = n;
				len = pVar->upGrow;
				VU0_OP("vmove.xyzw %0, %1" : "=j"(up) : "j"(copy));
				FLOAT_BITS_ORDERED(magnitude, len);
				VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(up));
				VU0_OP("qmfc2.ni %0, %1" : "=r"(wide) : "j"(side));
				VU0_ASM("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
				register s128 ones __asm__("vf4") = vecOneFree();
				VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(sq) : "j"(ones), "l"(acc));
				register s128 scaleUp __asm__("vf2");
				VU0_ASM("qmtc2.ni %1, %0" : "=j"(scaleUp) : "r"(magnitude)); VU0_ASM("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scaleUp), "j"(sq));

				scratch[0] = sq;
				if (vecBitsFree(sq)) {
					VU0_ASM("vwaitq" : : "h"(q));
					VU0_OP("vmove.xyzw %0, %1" : "=j"(up) : "j"(copy));
					VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(up) : "h"(q));
				} else {
					up = vecZero3Free();
				}
			}
			m = &pMoby->rMtx;
			m->m_v0.v = top;
			m->m_v2.v = up;
			m->m_v1.v = wide;
		}
		M4265_CreatePointLight(pMoby);
		if (MB_FastBsphereCheck(shieldSphere(pMoby->pos.v), 96.0f, 0) >= 0) {
			RegisterDrawFunction(pRegistered_PostDraws, M4265_DrawFlyingBall, pMoby);
			M4265_DrawParticleTrail(pMoby, pMoby->pos, vLastPos);
		}
		break;
	}
	case 1:
		if (shieldEnteredState(pMoby)) {
			pVar->timeOut = 0;
		}
		if (M4265_HoloShieldCacheFull(pVar->mpIndex) == 0) {
			M4265_AddHoloShield(pMoby, pVar->mpIndex);
		}
		pVar->ringScroll3 = 0.0f;
		pVar->fHitRot[0] = 0.0f;
		pVar->fHitRot[1] = 0.0f;
		pVar->pTarget = 0;
		pVar->cBlinkCounter = 0x14;
		sound_MobyPlay(1, 0, pMoby);
		MB_setState(pMoby, 2, -1);
		break;
	case 2: {
		s128 move;

		if (shieldOutsideMap(pMoby->pos.v)) {
			shieldRelease(pMoby, pVar);
			DeleteMoby(pMoby);
			return;
		}
		M4265_CreatePointLight(pMoby);
		M4265_GrowShield(pMoby);
		if (fMaxSide <= pVar->sideGrow && fMaxUp <= pVar->upGrow) {
			MB_setState(pMoby, 7, -1);
		}
		move = shieldResize(pVar->firedFromGrav.v, 0.01f);
		pMoby->pos.v = vecAdd3Free(pMoby->pos.v, move);
		if (M4265_BsphereCheck(pMoby) != 0) {
			RegisterDrawFunction(pRegistered_PostDraws, M4265_PostFX_Layer01, pMoby);
			M4265_DrawParticleTrail(pMoby, pMoby->pos, vLastPos);
		}
		break;
	}
	case 4: {
		/* A hit can trigger a return shot, then resume the active shield update. */
		float t;
		int first = shieldEnteredState(pMoby);

		if (first) {
			pVar->hitCounter++;
			pVar->hitTimer = 0x28;
			sound_MobyPlay(2, 0, pMoby);
			M4265_AddGadgetXP(pMoby, 1);
			if ((u8)pVar->iGadgetLevel >= 9) {
				int i;
				int count = CollMobysSphere_Fix(pMoby->pos, 16.0f, 1, MyHero->pMoby, 0);
				for (i = 0; i < count; i++) {
					moby *m = CollMobyList[i];
					TargetVars *tg = MB_getTargetVars(m);

					if (m != shieldOwner(pHero) && m != 0 && m->state != 0xfe && m->state != 0xfd && m->pClass != 0
						&& m->pClass->type == 5 && (m->modeBits & 0x1000)
						&& WPN_CheckCacheForTargetable(pMoby, m) != 0 && tg != 0 && tg->hitPoints > 0.0f && !(m->modeBits & 2)) {
						pVar->pTarget = m;
					}
				}
			}
			if (g_gameType == 0) {
				void *hook = MobyGetInterface___dupe2(0x2682, 0, 0x28);
				if (hook != 0 && ((void (**)())hook)[9] != 0) {
					((void (**)())hook)[9]();
				}
			}
		}
		t = (float)pVar->hitTimer / 40.0f;
		if (FastDecTimer___dupe2(pVar->hitTimer) != 0) {
			pMoby->state = 3;
			pVar->hitTimer = 0x28;
			if ((u8)pVar->iGadgetLevel >= 9 && pVar->pTarget != 0 && pVar->pTarget->state != 0xfe && pVar->pTarget->state != 0xfd) {
				TargetVars *tg = MB_getTargetVars(pVar->pTarget);
				if (tg != 0 && tg->hitPoints > 0.0f && !(pVar->pTarget->modeBits & 2)) {
					s128 dir;
					s128 way;
					float range;

					dir = pVar->pTarget->pos.v;
					register s128 targetPos __asm__("vf3");
					VU0_OP("qmtc2.ni %1, %0" : "=j"(targetPos) : "r"(dir));
					dir = vecAdd3(targetPos, vecScale3Free(pHero->mtx.m_v2.v, vecFromBitsFree(*(int *)&tg->targetHeight)));
					sound_MobyPlay(5, 0, pMoby);
					way = vecSub3Free(dir, pMoby->pos.v);
					dir = way;
					dir = shieldResize(dir, 1.25f);
					WPN_CacheTarget(pMoby, pVar->pTarget, 0x23);
					range = GetGadgetDamage(pHero->pGadgetBox, 8, 0, 1);
					SpawnMoby6249(pMoby, pMoby->pos, shieldVector(dir), range, GetActivePostFXMod(pHero->pGadgetBox, 8),
					NumModActive(pHero->pGadgetBox, 8, 4));
					break;
				}
			}
			pVar->pTarget = 0;
		} else if ((u8)pVar->iGadgetLevel >= 9) {
			if (pVar->pTarget != 0 && pVar->pTarget->state != 0xfe && pVar->pTarget->state != 0xfd && M4265_BsphereCheck(pMoby) != 0) {
				RegisterDrawFunction(pRegistered_PostDraws, M4265_PostFX_HitLayer01, pMoby);
				M4265_SpawnShotParts(pMoby, t * 0.4f);
			}
		}
	}
	/* Fall through. */
	case 3:
	case 7: {
		Hero *r = GB_GetHeroFromPlayerIndex(pVar->mpIndex);
		int team;
		int i;
		int found;
		LocalHero *player;
		mtx3 *m;
		s128 *pos;
		void *hook;
		vec4 from;
		vec4 to;

		if (r != 0) {
			team = r->mpTeam;
		} else {
			team = (u8)pVar->team;
		}
		found = 0;
		for (i = 0, player = &g_LocalHero[0]; i < *gNumLocalHeroes; i++, player = &g_LocalHero[i]) {
			if (player->mpTeam != team && shieldDistanceSquared(player->pos.v, pMoby->pos.v) < 25.0f) {
				found = 1;
				break;
			}
		}
		if (g_gameType != 1 || found != 0) {
			M4265_CheckCollisions(pMoby);
		}
		if (pMoby->state == 7) {
			MB_setState(pMoby, 3, -1);
			if (g_gameType == 1) {
				if ((u8)pVar->iGadgetLevel != 0) {
					pVar->timeOut = 0x5dc;
				} else {
					pVar->timeOut = 0x384;
				}
			} else {
				pVar->timeOut = (int)((float)M4265_GetHoloshieldDuration((u8)pVar->iGadgetLevel) * 60.0f);
			}
		}
		pos = &pMoby->pos.v;
		from.v = *pos;
		m = &pMoby->rMtx;
		to.v = vecSub3Free(from.v, vecScale3Free(m->m_v2.v, wordsFromFloat(fMaxUp)));
		hook = MobyGetInterface___dupe2(0x260a, 0, 4);
		if (hook != 0) {
			(*(void (**)(int))hook)(0);
		}
		if (CollLine_Fix(&from, &to, 0, 0, 0) == 0) {
			WPN_AddGravity(*(vec4 *)pos, pVar->vel, (1.0f / 180.0f));
			pVar->vel.v = shieldResize(pVar->vel.v, 0.116666675f);
			pMoby->pos.v = vecAdd3Free(pMoby->pos.v, pVar->vel.v);
		} else if ((g_gameType != 1 || CollLine_Fix(&from, &to, 0x2002, 0, 0) != 0) && (u8)pVar->cSettledDown == 0
			&& shieldWithinDistance(CollOutputIP.v, pMoby->pos.v, fMaxUp * fMaxUp * 0.85f)) {
			register s128 delta __asm__("vf4");
			VU0_OP("qmtc2.ni %1, %0" : "=j"(delta) : "r"(wordsConstX(0x3c888889)));
			pMoby->pos.v = vecAdd3Free(pMoby->pos.v, vecScale3Free(m->m_v2.v, delta));
		} else {
			pVar->cSettledDown = 1;
		}
		if (hook != 0) {
			(*(void (**)(int))hook)(1);
		}
		if (pVar->timeOut < 0xb4) {
			if (pVar->cBlinkCounter > 0) {
				SetMobyAmbientLights(pMoby, 0xff, 0, 0);
			} else {
				SetMobyAmbientLights(pMoby, 0, 0, 0);
			}
			if (pVar->cBlinkCounter == 0x14) {
				sound_MobyPlay(3, 0, pMoby);
			}
			if (--pVar->cBlinkCounter < -0x13) {
				pVar->cBlinkCounter = 0x14;
			}
		}
		if (FastDecTimer___dupe2(pVar->timeOut) != 0) {
			MB_setState(pMoby, 5, -1);
		}
		M4265_GrowShield(pMoby);
		if (IsMobyPlayingSound(pMoby, pVar->soundChannel) == 0) {
			pVar->soundChannel = sound_MobyPlay(0, 4, pMoby);
		}
		if (M4265_BsphereCheck(pMoby) != 0) {
			RegisterDrawFunction(pRegistered_PostDraws, M4265_PostFX_Layer01, pMoby);
		}
		if ((u8)pVar->iGadgetLevel >= 9) {
			WPN_UpdateCachedTargets(pMoby);
		}
		break;
	}
	case 5: {
		float t;

		if (shieldEnteredState(pMoby)) {
			pVar->timeOut = 0x14;
		}
		t = (float)pVar->timeOut / 20.0f;
		if (FastDecTimer___dupe2(pVar->timeOut) != 0) {
			shieldDestroy(pMoby, pVar);
			return;
		}
		if (M4265_BsphereCheck(pMoby) != 0) {
			pMoby->alpha = Lerp(0, 0x32, t);
			RegisterDrawFunction(pRegistered_PostDraws, M4265_PostFX_Layer01, pMoby);
		}
		break;
	}
	}
	size = pVar->sideGrow;
	scale = pMoby->scale;
	pMoby->collDamage = 0xff;
	pMoby->scale = size * scale;
	pMoby->collData = (int *)pMoby->pClass->collision;
	PostUpdateMoby(pMoby);
	pMoby->scale = scale;
	pMoby->collData = 0;
}
