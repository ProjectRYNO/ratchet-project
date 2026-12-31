// GAME_EXTRA_FLAGS: -G16 -mvu0-use-vf0-vf6
// Keep the ring zero vector in the small constant pool so game_fix_symtab resolves D_21E670.
#include "common.h"
#include "partfunc.h"
#include "mathutil.h"
#include "guber/RemoteHero.h"
#include "game_section.h"
#include "update/vectorRadius.h"
#include "update/fxuEuler.h"
#include "../mathfunc_inline.h"
#include "../guber/Hero.h"
#include "../mobyutil.h"
#include "../mobyfunc.h"
#include "../gameglobals.h"
#include "../FXSpawn.h"

struct FXU_CubicPoint {
	/* 0x00 */ int iCoreRGBA;
	/* 0x04 */ int iGlowRGBA;
	/* 0x08 */ u8 bFadeEnd;
	/* 0x09 */ unsigned char style;
	/* 0x0a */ unsigned char count;
	/* 0x0b */ unsigned char bDisabled;
	/* 0x0c */ int iNumSkipPoints;
	/* 0x10 */ vec4 pos;
	/* 0x20 */ vec4 vTangent;
	/* 0x30 */ vec4 vTangentOccQuat;
};
struct FXU_CubicLineSet_t {
	/* 0x00 */ int iCycleFrames;
	/* 0x04 */ int iCycleOffset;
	/* 0x08 */ int fadeType;
	/* 0x0c */ int (*LineReinitCallback)(FXU_CubicLineSet_t &lineSet, int iLine);
	/* 0x10 */ FXU_CubicPoint *lines[0x20];
	/* 0x90 */ float fFadeTypeScale;
	/* 0x94 */ float fFadeScale;
	/* 0x98 */ float fFadeShift;
	/* 0x9c */ float fFadeMinValue;
	/* 0xa0 */ float fFadeMaxValue;
	/* 0xa4 */ int count;
	/* 0xa8 */ int iSetInitFrame;
	/* 0xac */ int bDeactivating;
	/* 0xb0 */ int iMinStartSkipPoints;
	/* 0xb4 */ int iMaxStartSkipPoints;
	/* 0xb8 */ int iMinEndSkipPoints;
	/* 0xbc */ int iMaxEndSkipPoints;
};

struct FXRegistrySystemInternal;
/* Match the address-only FXReg view used by fonts.cpp. */
struct fxRegistry {};
struct lightningStyle;

typedef struct update8263 {
	/* 0x00 */ moby *targets[8];
	/* 0x20 */ float targetDistSq[8];
	/* 0x40 */ vec4 impactPos;
	/* 0x50 */ float scrollTex;
	/* 0x54 */ int life;
	/* 0x58 */ float centerGlowFactor;
	/* 0x5c */ int flashTimer;
	/* 0x60 */ int shockAlpha;
	/* 0x64 */ float columnZScale;
	/* 0x68 */ short effectTime;
	/* 0x6a */ short pinchTimer;
	/* 0x6c */ float curRadius;
	/* 0x70 */ float effectRot;
	/* 0x74 */ float pinchfactor;
	/* 0x78 */ Hero *pUser;
	/* 0x7c */ lightningStyle *pStyle;
	/* 0x80 */ FXU_CubicLineSet_t lineSet;
	/* 0x140 */ FXU_CubicPoint lineEndPoints[3][11];
} update8263_t;

extern lightningStyle M8263_LightningStyle __asm__("D_3CFC88");
extern fsAABuff aaBuff __asm__("aaBuff");
extern fxRegistry FXReg __asm__("FXReg");

extern int worldUpdateTime __asm__("worldUpdateTime");
extern lightningStyle M8263_TargetStyle __asm__("D_3CFCE8");

extern moby *CollMobyList[] __asm__("CollMobyList");

float M8263_RingScroll __asm__("M8263_RingScroll") GAME_GP_DATA = 0.0f;
float M8263_SwirlRot __asm__("M8263_SwirlRot") GAME_GP_DATA = 0.0f;
float M8263_RingScroll1 __asm__("M8263_RingScroll1") GAME_GP_DATA = 1.570796371f;
float M8263_SwirlRot1 __asm__("M8263_SwirlRot1") GAME_GP_DATA = 0.0f;
float M8263_RingScroll2 __asm__("M8263_RingScroll2") GAME_GP_DATA = 3.141592741f;
float M8263_SwirlRot2 __asm__("M8263_SwirlRot2") GAME_GP_DATA = 0.0f;

typedef struct ringScale {
	/* 0x00 */ float value;
} ringScale_t;
ringScale_t M8263_RingGrowFactor __asm__("M8263_RingGrowFactor") GAME_GP_DATA = { 0.0f };
ringScale_t M8263_RingGrowFactor1 __asm__("M8263_RingGrowFactor1") GAME_GP_DATA = { 0.0f };
extern void *pRegistered_MobyDraws __asm__("pRegistered_MobyDraws");

static inline int blastFirstUpdate(moby *pMoby)
{
	if ((pMoby->triggers ^ 1) & 1) {
		pMoby->triggers |= 1;
		return 1;
	}
	return 0;
}

extern "C" {
int WPN_RC3InitWeaponsOnMovingTrain(Hero *);
void WPN_AddHeroExternal_Pos(vec4 &, vec4 &, Hero *);
int FastDecTimer(int &);
void RegisterDrawFunction(void *&, void (*)(moby *), moby *);
int FastBsphereCheck(vec4 &, float);
void DeleteMoby(moby *);
void M8263_Stage2_A_FX(moby *);
void M8263_Stage2_B_FX(moby *);
void M8263_DrawParticles(moby *);
float MB_randRange(float, float);
float FastAddRots(float, float);
void FX_DrawCamFacingPoly(vec4 &, int, int, int, float, float, float);
void DrawAlphaMaskPoly(void *, vec4 &, int, int, int, float, float, float, float, float, float, int);
void CubicLineSet_InitAsLightning(void *, FXU_CubicLineSet_t &, int, int, int, int, int);
void CubicLineSet_SetStyle(void *, FXU_CubicLineSet_t &, void *, int);
int CollMobysSphere_Fix(vec4 &, float, int, moby *, void *);
void DrawLayeredRing(void *, int, mtx4 &, float, float, float, int, int, float, int, int);
moby *Lightning_SimpleTwoPoint(void *, vec4 &, vec4 &, int, int, bool, lightningStyle *, moby *, moby *, int);
void MB_setState(moby *, int, int);
void M8263_SetupLightningRingVerts(moby *, float);
void M8263_DrawScreenFlash(moby *);
void M8263_DrawShrinkingRings(moby *);
void M8263_DrawPinchDistortion(moby *, float);
void CubicLineSet_Update(void *, FXU_CubicLineSet_t &, void *);
void CubicLineSet_Draw(void *, FXU_CubicLineSet_t &, void *);
void ZAddGSRegister(FXRegistrySystemInternal *, u32, unsigned long, int);
void DrawRectOverlay(int, int, int, int, unsigned long);

moby *CreateMoby(int, int);
void WPN_GetUp(vec4 &, vec4 &, Hero *);
void DecomposeMtx4ToAng(mtx3 &, vec4f &);
float MB_randRot();
extern vec4 blastCameraPos[] __asm__("Camera");
float M8263_ElecFac GAME_GP_DATA = 1.0f;
float M8263_RingRot6 GAME_GP_DATA = 0.0f;
float M8263_RingRot7 GAME_GP_DATA = 0.0f;
float M8263_RingRot8 GAME_GP_DATA = 0.0f;
float M8263_RingRot9 GAME_GP_DATA = 0.0f;
float M8263_RingRot10 GAME_GP_DATA = 0.0f;
extern float M8263_RingRot11;
static inline s128 blastSum(s128 prod)
{
	s128 one = vecOneFree();
	s128 sum;
	int acc;
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(prod));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(one), "j"(prod), "l"(acc));
	return sum;
}

static inline void blastNormalize(s128 *unit)
{
	s128 saved[2], prod;
	VU0_OP("vmul.xyzw %0,%1,%2" : "=j"(prod) : "j"(*unit), "j"(*unit));
	s128 sum = blastSum(prod);
	saved[0] = sum;
	int q;
	VU0_OP("vrsqrt Q,vf0w,%1x" : "=h"(q) : "j"(sum));
	if (vecBitsFree(sum)) {
		VU0_ASM("vwaitq" : : "h"(q));
		s128 r;
		VU0_OP("lqc2 %0,0(%1)" : "=j"(r) : "r"(unit), "m"(*unit));
		VU0_OP("vmulq.xyz %0,%0,Q" : "+j"(r), "=h"(q) : "1"(q));
		*unit = r;
	} else {
		*unit = saved[1] = vecZero3Free();
	}
}

static inline s128 blastUnit(s128 v)
{
	s128 r = v;
	blastNormalize(&r);
	return r;
}

static inline s128 blastCross(s128 a, s128 b)
{
	s32 acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(b) : "l"(acc), "j"(b), "j"(a), "0"(b));
	return b;
}

static inline void blastLook(mtx3 &axes, s128 from, s128 to, s128 up)
{
	s128 camera = to;
	s128 pos = from;
	VU0_OP("vsub.xyz %0,%0,%1" : "+j"(camera) : "j"(pos));
	s128 frontObj;
	s128 *fp = &frontObj;
	frontObj = camera;
	blastNormalize(fp);
	s128 front = frontObj;
	s128 side = blastUnit(blastCross(up, front));
	axes.m_v0.v = front;
	axes.m_v1.v = side;
	axes.m_v2.v = blastCross(front, side);
}

GAME_SECTION(SpawnMoby_8263)
moby *SpawnMoby_8263(moby *pParent, Hero *pHero, vec4 &centerPos, vec4 &impactPos)
{
	moby *pMoby = CreateMoby(8263, 0x980);
	if (pMoby) {
		update8263_t *pVar = (update8263_t *)pMoby->pVar;
		vec4 up;
		vec4 *pUp = &up;
		pMoby->pos = centerPos;
		WPN_GetUp(pMoby->pos, *pUp, 0);
		blastNormalize(&pUp->v);
		blastLook(pMoby->rMtx, pMoby->pos.v, blastCameraPos[0].v, up.v);
		DecomposeMtx4ToAng(pMoby->rMtx, pMoby->rot);
		pMoby->updateDist = 0xff;
		pMoby->drawDist = 0xff;
		pMoby->state = 0;
		pVar->centerGlowFactor = 1.5f;
		pVar->life = 100;
		pVar->pUser = pHero;
		pVar->flashTimer = 20;
		pVar->scrollTex = 0;
		M8263_RingGrowFactor.value = 0;
		M8263_RingGrowFactor1.value = 0;
		pVar->shockAlpha = 60;
		pVar->columnZScale = 1.0f;
		pMoby->pParent = pParent;
		pVar->impactPos = impactPos;
		M8263_ElecFac = 1.0f;
		pVar->pinchfactor = 0;
		for (int i = 0; i < 8; ++i) {
			pVar->targets[i] = 0;
			pVar->targetDistSq[i] = 0;
		}
		M8263_RingRot6 = MB_randRot();
		M8263_RingRot7 = MB_randRot();
		M8263_RingRot8 = MB_randRot();
		M8263_RingRot9 = MB_randRot();
		M8263_RingRot10 = MB_randRot();
		M8263_RingRot11 = MB_randRot();
	}
	return pMoby;
}

GAME_SECTION(M8263_DrawGroundRing) void M8263_DrawGroundRing(mtx3 &rMtx, vec4 spawnPos, float radius, float radThickness, int color, int texID, int texScrollMod, int blendMode)
{
	mtx4 ringMtx;
	ringMtx.m_v0 = rMtx.m_v0;
	ringMtx.m_v1 = rMtx.m_v1;
	ringMtx.m_v2 = rMtx.m_v2;
	ringMtx.m_v3 = spawnPos;
	float step = (float)(worldUpdateTime % texScrollMod) / texScrollMod;
	DrawLayeredRing((char *)&FXSpawn + 8, 2, ringMtx, 0.1f, radius - radThickness,
		radius, texID, 0, step * 2.0f - 1.0f, color, 2);
}

extern float ringCosines[11] __asm__("D_3D0340");
extern float ringSines[11] __asm__("D_3D0370");
void CubicLineSet_SetEndPointPos(void *, FXU_CubicLineSet_t &, int, vec4 &);

static inline s128 rotateRingPoint(s128 v, mtx3 &m)
{
	s128 r;
	int acc;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m.m_v0.v), "j"(v));
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+l"(acc) : "j"(m.m_v1.v), "j"(v));
	VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+l"(acc) : "j"(m.m_v2.v), "j"(v));
	VU0_OP("vmaddw.xyzw %0, vf0, %2w" : "=&j"(r) : "l"(acc), "j"(v));
	return r;
}

GAME_SECTION(M8263_SetupLightningRingVerts)
void M8263_SetupLightningRingVerts(moby *pMoby, float radius)
{
	update8263_t *pVar = (update8263_t *)pMoby->pVar;
	vec4 vEndPoint;
	s128 offset = pVar->impactPos.v;
	for (int i = 0; i < 11; ++i) {
		s128 v = 0;
		VU0_OP("vaddx.x %0, vf0, %1x" : "+j"(v) : "j"(wordsFromFloat(radius * ringCosines[i])));
		VU0_OP("vaddx.y %0, vf0, %1x" : "+j"(v) : "j"(wordsFromFloat(radius * ringSines[i])));
		vEndPoint.v = rotateRingPoint(v, pMoby->rMtx);
		vEndPoint.v = vecAdd3Free(vEndPoint.v, offset);
		CubicLineSet_SetEndPointPos((char *)&FXSpawn + 8, pVar->lineSet, i, vEndPoint);
	}
}

GAME_SECTION(M8263_InitLightningRing) void M8263_InitLightningRing(moby *pMoby)
{
	update8263_t *pVar = (update8263_t *)pMoby->pVar;
	pVar->curRadius = 0.1f;
	pVar->lineSet.count = 3;
	for (int iLine = 0; iLine < 3; iLine++) {
		pVar->lineSet.lines[iLine] = pVar->lineEndPoints[iLine];
		pVar->lineSet.lines[iLine]->bFadeEnd = 0;
		pVar->lineSet.lines[iLine]->iNumSkipPoints = 0;
	}
	CubicLineSet_InitAsLightning((char *)&FXSpawn + 8, pVar->lineSet, 11,
		0x7f7f7f7f, 0x7f7f2000, 0x7f5f3f3f, 0x7f4f1000);
	pVar->lineSet.fadeType = 0;
	pVar->pStyle = &M8263_LightningStyle;
	CubicLineSet_SetStyle((char *)&FXSpawn + 8, pVar->lineSet, pVar->pStyle, 1);
	M8263_SetupLightningRingVerts(pMoby, pVar->curRadius);
}

GAME_SECTION(M8263_UpdateLightningRing) void M8263_UpdateLightningRing(moby *pMoby)
{
	update8263_t *pVar = (update8263_t *)pMoby->pVar;
	pVar->curRadius += 1.0f;
	M8263_SetupLightningRingVerts(pMoby, pVar->curRadius);
	CubicLineSet_Update((char *)&FXSpawn + 8, pVar->lineSet, &M8263_LightningStyle);
}

GAME_SECTION(M8263_DrawLightningRing) void M8263_DrawLightningRing(moby *pMoby)
{
	update8263_t *pVar = (update8263_t *)pMoby->pVar;
	CubicLineSet_Draw((char *)&FXSpawn + 8, pVar->lineSet, &M8263_LightningStyle);
}

static inline void getPinchAxes(mtx3 *axes, s128 &side, s128 &front, s128 &up)
{
	side = axes->m_v0.v;
	front = axes->m_v1.v;
	up = axes->m_v2.v;
}

void DrawPinchDistort(void *, mtx4, int, float, float, int, int, int, int, int, int);

static inline s128 addPinch(s128 v, s128 k)
{
	VU0_OP("vaddx.xyz %0, %0, %1x" : "+j"(v) : "j"(k));
	return v;
}

GAME_SECTION(M8263_DrawPinchDistortion)
void M8263_DrawPinchDistortion(moby *pMoby, float step)
{
	mtx4 matrix;
	mtx4 *rows = &matrix;
	s128 side, front, up;
	getPinchAxes(&pMoby->rMtx, side, front, up);
	s128 back = side;
	side = vecScale3Free(side, WORDS_CONST_X(0));
	front = vecScale3Free(front, WORDS_CONST_X(0x40000000));
	front = addPinch(front, wordsFromFloat(step * 1.75f));
	up = vecScale3Free(up, WORDS_CONST_X(0x3fa00000));
	up = addPinch(up, wordsFromFloat(step));
	back = vecScale3Free(back, WORDS_CONST_X(0x40133333));
	back = vecAdd3Free(back, pMoby->pos.v);
	rows->m_v0.v = side;
	rows->m_v1.v = front;
	rows->m_v2.v = up;
	rows->m_v3.v = back;
	DrawPinchDistort((char *)&FXSpawn + 8, matrix, 32, step * 0.5f + 0.25f, 0.0f,
		0x808080, 0x7f808080, 0x80808080, 0x80808080, 0x4d, -1);
}

GAME_SECTION(M8263_Stage1_A_RegFX) void M8263_Stage1_A_RegFX(moby *pMoby)
{
	update8263_t *pVar = (update8263_t *)pMoby->pVar;
	float step = 1.0f - (pVar->life - 90) / 10.0f;
	M8263_DrawShrinkingRings(pMoby);
	M8263_DrawPinchDistortion(pMoby, step);
}

GAME_SECTION(M8263_Stage2_A_RegFX) void M8263_Stage2_A_RegFX(moby *pMoby)
{
	M8263_DrawScreenFlash(pMoby);
}

float MB_randRange2(float, float);
int MB_randRangeInt(int, int);
float FastArcTan(float, float);
extern vec4 sprayCamera[] __asm__("Camera");
PartInstance *SpawnPart_097(vec4 &, vec4 &, int, int, int, int, int, float, float, float, int);

GAME_SECTION(M8263_Stage2_A_FX) void M8263_Stage2_A_FX(moby *pMoby)
{
	update8263_t *pVar = (update8263_t *)pMoby->pVar;
	float sc[2];
	vec4 fragVel, pos;

	RegisterDrawFunction(pRegistered_MobyDraws, M8263_Stage2_A_RegFX, pMoby);
	for (int i = 49; i >= 0; --i) {
		float x = MB_randRange2(0.0f, 0.15f);
		float y = MB_randRange2(0.0f, 0.15f);
		u64 xy = floatsJoinXFirst(x, y);
		u64 zw = wordsTenthZ();
		pos.v = vecAdd3Free(pVar->impactPos.v, WORDS_JOIN_XY_ZW(xy, zw));
		s128 cam = sprayCamera[0].v;
		s128 hero = pVar->pUser->pos.v;
		float angToCam = FastArcTan(vecLowFloat(hero) - vecLowFloat(cam),
			vecYFloat(hero) - vecYFloat(cam));
		float ang = FastAddRots(angToCam, MB_randRange2(0.0f, -6.2831855f));
		s128 pair = fxuSinCos(ang);
		sc[0] = vecLowFloat(pair);
		sc[1] = vecLowFloat(wordsYzxFree(pair));
		s128 velXY = floatsJoinXy(sc[1] * (1.0f / 6.0f), sc[0] * (1.0f / 6.0f));
		s128 vel = wordsJoinLowFree(wordsZeroPair(), velXY);
		s128 dst = vecLoadFree(fragVel.v);
		VU0_OP("vmove.xyz %0,%1" : "+j"(dst) : "j"(vel));
		fragVel.v = dst;
		int life = MB_randRangeInt(20, 40);
		int spin = MB_randRangeInt(-2, -4);
		PartInstance *pPart = SpawnPart_097(pos, fragVel, life, 0x606060, spin, 64, 0, 126000.0078125f, 231000.0f, 0.0f, 0);
		if (pPart)
			pPart->tex = PartClassTexs[23][0];
	}
}

extern GAMECAMERA GameCamera[4];
extern vec4 ZeroVec;
struct PartInstance;
PartInstance *SpawnPart_053(vec4 &, int, float, float, int, int, int, vec4, float, int);
PartInstance *SpawnPart_092(vec4 &, int, float, float, int, int, int, vec4 &, int, int, short, int);

static inline float blastDistance(const vec4 &a, const vec4 &b)
{
	s128 saved[2];
	s128 d = vecSub3Free(a.v, b.v);
	s128 one = vecOneFree();
	s128 sq = vecSquareFree(d);
	int acc, q;
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(sq));
	s128 sum;
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(one), "j"(sq), "l"(acc));
	saved[0] = sum;
	VU0_OP("vsqrt Q,%1x" : "=h"(q) : "j"(sum));
	VU0_ASM("vwaitq" : : "h"(q));
	s128 root;
	VU0_OP("vaddq.x %0,vf0,Q" : "=j"(root) : "h"(q));
	saved[1] = root;
	return vecXFloatVu(root);
}

static inline void blastShake(GAMECAMERA *camera, float dist)
{
	if (dist < 20.0f)
		camera->shake.strength = 0.4f - dist * 0.02f;
	else
		camera->shake.strength = 0.0f;
}

GAME_SECTION(M8263_Stage2_B_FX) void M8263_Stage2_B_FX(moby *pMoby)
{
	float dist = blastDistance(GameCamera[0].pos, pMoby->pos);
	blastShake(GameCamera, dist);
	GameCamera[0].shake.time = 25;
	GameCamera[0].shake.div = 0;
	vec4 *vel = &ZeroVec;
	SpawnPart_053(pMoby->pos, 20, 17.5f, 0.1f, 0xbf804020, 2, 2, *vel, 0.0f, 1);
	SpawnPart_053(pMoby->pos, 20, 12.5f, 0.1f, 0xbf604020, 2, -2, *vel, 0.0f, 1);
	SpawnPart_053(pMoby->pos, 20, 8.75f, 0.1f, 0xc0ffffff, 2, 2, *vel, 0.0f, 1);
	SpawnPart_053(pMoby->pos, 20, 6.25f, 0.1f, 0xb0ffffff, 2, -2, *vel, 0.0f, 1);
	SpawnPart_092(pMoby->pos, 24, 2.6999998f, 2.1f, 0x46787878, 2, 2, *vel, 0, 2, 6, 1);
	SpawnPart_092(pMoby->pos, 24, 5.1000004f, 2.1f, 0x46787878, 2, -1, *vel, 1, 2, 6, 1);
	SpawnPart_092(pMoby->pos, 24, 6.0f, 4.5f, 0x2d787878, 2, 1, *vel, 1, 2, 6, 1);
}

GAME_SECTION(M8263_Stage3_A_RegFX) void M8263_Stage3_A_RegFX(moby *pMoby)
{
	update8263_t *pVar = (update8263_t *)pMoby->pVar;
	vec4 spawnPos;
	spawnPos.v = vecAdd3Free(vecScale3Free(pMoby->rMtx.m_v2.v, wordsConstX(0xbf333333)), pMoby->pos.v);
	float step = pVar->flashTimer / 20.0f;
	float radStep = 1.0f - step;
	u32 color = 0x300505 | ((u32)(int)(step * 47.0f) << 24);
	float radThick2 = radStep * 1.7f + 0.4f;
	M8263_DrawGroundRing(pMoby->rMtx, spawnPos, radStep * 9.0f, radStep * 0.7f + 0.3f,
		color, 43, 10, 0);
	M8263_DrawGroundRing(pMoby->rMtx, spawnPos, radStep * 18.0f, radThick2, color, 43, 10, 0);
	M8263_DrawLightningRing(pMoby);
}

GAME_SECTION(M8263_LoadExplodeTarget) void M8263_LoadExplodeTarget(moby *pMoby)
{
	update8263_t *pVar = (update8263_t *)pMoby->pVar;
	int numhit = CollMobysSphere_Fix(pMoby->pos, 20.0f, 1, pMoby, 0);
	int count = 0;
	for (int i = 0; i < numhit && i < 8; i++) {
		moby *pHit = CollMobyList[i];
		if (pHit != pVar->pUser->pMoby && (pHit->modeBits & 0x1000) &&
			pHit && pHit->pClass && pHit->pClass->type == 5) {
			pVar->targets[count] = pHit;
			register s128 hitPos __asm__("vf1");
			VU0_OP("lqc2 %0, %1" : "=j"(hitPos) : "m"(pHit->pos.v));
			s128 delta = vecSub3Free(pMoby->pos.v, hitPos);
			s128 sq = vecSquareFree(delta);
			s128 dot = vecSum3SelfFree(sq, vecOneFree());
			s128 lenSq[1];
			vecStore(lenSq[0], dot);
			register int raw __asm__("$3");
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(raw) : "j"(dot));
			int bits = raw;
			__builtin_memcpy(&pVar->targetDistSq[count++], &bits, sizeof(bits));
		}
	}
}

GAME_SECTION(M8263_ExplodeTargetFX) void M8263_ExplodeTargetFX(moby *pMoby, moby *pTarget)
{
	if (pMoby && pTarget) {
		vec4 targetPos;
		__builtin_memcpy(&targetPos, &pTarget->bSphere, sizeof(targetPos));
		targetPos.v = vecScale3Free(targetPos.v, wordsConstX(0x3a800000));
		Lightning_SimpleTwoPoint(&FXSpawn, pMoby->pos, targetPos, 20, 3, true,
			&M8263_TargetStyle, pMoby->pParent, pTarget, 0x7f7f2000);
	}
}

GAME_SECTION(M8263_ProcessTargets) void M8263_ProcessTargets(moby *pMoby)
{
	update8263_t *pVar = (update8263_t *)pMoby->pVar;
	bool allDone = true;
	float radSq = pVar->curRadius * pVar->curRadius;
	for (int i = 0; i < 8; i++) {
		if (pVar->targets[i]) {
			allDone = false;
			if (pVar->targetDistSq[i] < radSq) {
				M8263_ExplodeTargetFX(pMoby, pVar->targets[i]);
				pVar->targets[i] = 0;
			}
		}
	}
	if (allDone)
		MB_setState(pMoby, 4, -1);
}

GAME_SECTION(UpdateMoby_8263) void UpdateMoby_8263(moby *pMoby)
{
	update8263_t *pVar = (update8263_t *)pMoby->pVar;
	if (WPN_RC3InitWeaponsOnMovingTrain(0))
		WPN_AddHeroExternal_Pos(pMoby->pos, pMoby->pos, 0);
	switch (pMoby->state) {
	case 0:
		pVar->centerGlowFactor -= 0.13f;
		FastDecTimer(pVar->life);
		if (pVar->life >= 91) {
			pVar->pinchfactor += 0.1f;
			RegisterDrawFunction(pRegistered_MobyDraws, M8263_Stage1_A_RegFX, pMoby);
		} else {
			MB_setState(pMoby, 1, -1);
		}
		M8263_InitLightningRing(pMoby);
		break;
	case 1:
		FastDecTimer(pVar->life);
		if (pVar->life >= 88) {
			M8263_Stage2_A_FX(pMoby);
		} else {
			M8263_Stage2_B_FX(pMoby);
			MB_setState(pMoby, 2, -1);
		}
		break;
	case 2:
		pVar->centerGlowFactor += 0.4f;
		M8263_RingGrowFactor.value += 0.5f;
		M8263_RingGrowFactor1.value += 0.7f;
		pVar->centerGlowFactor = pVar->centerGlowFactor <? 1.6f;
		M8263_UpdateLightningRing(pMoby);
		FastDecTimer(pVar->flashTimer);
		if (pVar->flashTimer > 0) {
			vec4 bSphere = pMoby->pos;
			s128 radius = vectorRadius(0x4000);
			s128 center = bSphere.v;
			VU0_OP("vmove.w %0, %1" : "+j"(center) : "j"(radius));
			bSphere.v = center;
			if (FastBsphereCheck(bSphere, 100.0f) != -1) {
				pVar->shockAlpha -= 4;
				if (pVar->shockAlpha < 0)
					pVar->shockAlpha = 0;
				RegisterDrawFunction(pRegistered_MobyDraws, M8263_Stage3_A_RegFX, pMoby);
			}
			M8263_DrawParticles(pMoby);
		} else {
			MB_setState(pMoby, 3, -1);
		}
		break;
	case 3:
		if (blastFirstUpdate(pMoby)) {
			M8263_LoadExplodeTarget(pMoby);
			pVar->curRadius = 0.3f;
		}
		if (pVar->curRadius > 20.0f)
			MB_setState(pMoby, 4, -1);
		M8263_ProcessTargets(pMoby);
		pVar->curRadius += 0.5f;
		break;
	case 4:
		DeleteMoby(pMoby);
		break;
	}
}

extern MathUtilities MU __asm__("D_222010");
s128 MB_FindGravity(vec4, int);
float MB_randRot();
s128 MB_RandomizeVector___dupe2(float, float);
int MB_randRangeInt(int, int);
PartInstance *SpawnPart_091(vec4 &, vec4 &, int, int, float, int, int, float, int, int, int);
void MB_randSphere(vec4 &, float, float);
PartInstance *SpawnPart_111(vec4 &, vec4 &, int, float);

static inline s128 blastResize(s128 *velocity, float len, s128 one)
{
	s128 v = *velocity;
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

GAME_SECTION(M8263_DrawParticles) void M8263_DrawParticles(moby *pMoby)
{
	vec4 partPos, partVel, start, direction;
	s128 one = vecOneFree();
	int wpnLvl = 0;
	MB_FindGravity(pMoby->pos, 1);
	for (int j = 2; j >= 0; --j) {
		float elv = MB_randRange(-0.9599311f, -1.3962634f);
		float ang = MB_randRot();
		partVel.v = MU.GetVectorSphere(MB_randRange(0.0f, 0.5f) * (1.0f / 60.0f), ang, elv);
		float scale = MB_randRange(0.65f, 0.85f) * 210000.0f;
		s128 dev = MB_RandomizeVector___dupe2(0.0f, 0.3f);
		partPos.v = vecAdd3Free(pMoby->pos.v, dev);
		int color = 0x28323232;
		if (wpnLvl >= 2)
			color = (color & 0xff000000) | 0x204080;
		PartInstance *pPart = SpawnPart_091(partPos, partVel, color, 0x08101010, scale, MB_randRangeInt(15, 25), 1, 0.5f, 1, -1, 1);
		if (pPart) {
			pPart->tex = PartClassTexs[0x5b][1];
			if (wpnLvl == 2)
				pPart->tex = PartClassTexs[0x5b][3];
			if (wpnLvl == 3)
				pPart->tex = PartClassTexs[0x5b][3];
		}
	}
	MB_randSphere(start, 0.0f, 0.025f);
	start.v = vecAdd3Free(start.v, pMoby->pos.v);
	direction.v = vecSub3Free(pMoby->pos.v, start.v);
	direction.v = blastResize(&direction.v, -0.012500001f, one);
	SpawnPart_111(start, direction, 20, 5.0f);
}

GAME_SECTION(M8263_DrawScreenFlash) void M8263_DrawScreenFlash(moby *pMoby)
{
	ZAddGSRegister((FXRegistrySystemInternal *)&FXReg, 0x42, 0x48, 0);
	DrawRectOverlay(0, aaBuff.drawH, 0, aaBuff.drawW, (int)0x80808080);
}

GAME_SECTION(M8263_DrawShrinkingRings) void M8263_DrawShrinkingRings(moby *pMoby)
{
	update8263_t *pVar = (update8263_t *)pMoby->pVar;
	vec4 &pos = pMoby->pos;
	M8263_RingScroll = FastAddRots(M8263_RingScroll, MB_randRange(-1.0f, -2.0f) * 0.017453292f);
	M8263_SwirlRot = FastAddRots(M8263_SwirlRot, MB_randRange(-2.0f, -4.0f) * 0.017453292f);
	M8263_RingScroll1 = FastAddRots(M8263_RingScroll1, MB_randRange(-1.0f, -3.0f) * 0.017453292f);
	M8263_SwirlRot1 = FastAddRots(M8263_SwirlRot1, MB_randRange(-3.0f, -5.0f) * 0.017453292f);
	M8263_RingScroll2 = FastAddRots(M8263_RingScroll2, MB_randRange(-1.0f, -3.0f) * 0.017453292f);
	M8263_SwirlRot2 = FastAddRots(M8263_SwirlRot2, MB_randRange(-1.0f, -4.0f) * 0.017453292f);

	float firstScale;
	__builtin_memcpy(&firstScale, &pVar->centerGlowFactor, sizeof(firstScale));
	FX_DrawCamFacingPoly(pos, 0x49, 0x7f400505, 0, firstScale * 1.2f * 2.0f, 0.01f, M8263_SwirlRot1);
	FX_DrawCamFacingPoly(pos, 0x49, 0x7f200505, 0, pVar->centerGlowFactor * 1.1f * 2.0f, 0.01f, -M8263_SwirlRot2);
	FX_DrawCamFacingPoly(pos, 0x49, 0x7f400505, 0, pVar->centerGlowFactor * 0.9f * 2.0f, 0.01f, M8263_SwirlRot);
	FX_DrawCamFacingPoly(pos, 0x49, 0x7f200505, 0, pVar->centerGlowFactor * 2.0f, 0.01f, -M8263_SwirlRot);
	FX_DrawCamFacingPoly(pos, 0x4a, 0x7f400505, 0, pVar->centerGlowFactor * 1.2f * 2.0f, 0.01f, -M8263_SwirlRot1);
	FX_DrawCamFacingPoly(pos, 0x4a, 0x7f200505, 0, pVar->centerGlowFactor * 1.1f * 2.0f, 0.01f, M8263_SwirlRot2);
	FX_DrawCamFacingPoly(pos, 0x4a, 0x7f400505, 0, pVar->centerGlowFactor * 0.9f * 2.0f, 0.01f, -M8263_SwirlRot);
	FX_DrawCamFacingPoly(pos, 0x4a, 0x7f200505, 0, pVar->centerGlowFactor * 2.0f, 0.01f, M8263_SwirlRot);

	DrawAlphaMaskPoly((char *)&FXSpawn + 8, pos, 0x47, 0x48, 0x35ff0032, pVar->centerGlowFactor * 1.4f * 2.0f,
		1.0f, 1.0f, M8263_RingScroll, -M8263_SwirlRot, 0.0f, 0);
	DrawAlphaMaskPoly((char *)&FXSpawn + 8, pos, 0x47, 0x48, 0x35804020, pVar->centerGlowFactor * 1.4f * 2.0f,
		1.0f, 1.0f, -M8263_RingScroll1, M8263_SwirlRot1, 0.05f, 0);
	DrawAlphaMaskPoly((char *)&FXSpawn + 8, pos, 0x47, 0x48, 0x357f2020, pVar->centerGlowFactor * 1.4f * 2.0f,
		1.0f, 1.0f, M8263_RingScroll2, -M8263_SwirlRot2, 0.1f, 0);
}
}
