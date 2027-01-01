#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "camera.h"
#include "guber/RemoteHero.h"
#include "globals.h"

extern GAMECAMERA GameCamera[4] __asm__("GameCamera");
extern COLLOUTPUT CollOutput __asm__("CollOutput");
int CollLine_Fix(vec4 *start, vec4 *end, int flags, moby *pIgnore, void *pOut) __asm__("CollLine_Fix");

void Cam0_GetHeroPos(UpdateCam *pCam, vec4 &pos) __asm__("Cam0_GetHeroPos");
int GetHeroGroundPos(GAMECAMERA *gameCam, vec4 &pos, int useGroundDist) __asm__("GetHeroGroundPos");

GAME_SECTION(Cam0_GetHeroPos) void Cam0_GetHeroPos(UpdateCam *pCam, vec4 &pos)
{
	pos = GameCamera[pCam->gameCamIdx].camHeroData.pos;
}

JUNK_ASM(func_0041FDA8,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(GetHeroGroundPos) int GetHeroGroundPos(GAMECAMERA *gameCam, vec4 &pos, int useGroundDist)
{
	register int useDist __asm__("$18") = useGroundDist;
	vec4 hpos, p1, p2;
	CameraHeroData *camHeroData = &gameCam->camHeroData;
	CameraStatics *pCs = &gameCam->camStatics;

	if (!camHeroData->groundOffAny) {
		Cam0_GetHeroPos(gameCam->pCurrentUpdCam, pos);
	} else {
		Cam0_GetHeroPos(gameCam->pCurrentUpdCam, hpos);
		float dist = camHeroData->groundDist;
		if (dist >= 30.0f || !useDist) {
			s128 up = pCs->heroUpActual.v;
			p1.v = vecAdd3Free(hpos.v, vecScale3Free(up, wordsConstX(0x3e4ccccd)));
			p2.v = vecAdd3Free(hpos.v, vecScale3Free(up, wordsConstX(0xc1f00000)));
			if (CollLine_Fix(&p1, &p2, 0x1002, camHeroData->pMoby, 0)) {
				pos = CollOutput.ip;
				return 0;
			}
			pos = hpos;
			return -1;
		}

		float drop = -dist;
		register CameraStatics *baseCs __asm__("$19") = pCs;
		register s128 up __asm__("vf2");
		register s128 base __asm__("vf1");
		register int bits __asm__("$3");

		VU0_ASM("lqc2 %0, 0x30(%1)" : "=j"(up) : "r"(baseCs), "m"(pCs->heroUpActual.v));
		VU0_ASM("lqc2 %0, %1" : "=j"(base) : "m"(hpos.v));
		FLOAT_BITS_ORDERED(bits, drop);
		s128 scale = vecFromBitsV0Free(bits);
		pos.v = vecAdd3Free(base, vecScale3(up, scale));
	}
	return 1;
}

JUNK_ASM(func_0041FEF0,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

float FastArcSin(float) __asm__("FastArcSin");

/* Keep the VU accumulator dependency across the projection and length calculations. */
#define CAM_PRODUCT_SUM(a, b, acc) __extension__({ \
	s128 prod, sum; \
	VU0_OP("vmul.xyzw %0,%1,%2" : "=j"(prod) : "j"(a), "j"(b)); \
	s128 one = vecOneFree(); \
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(prod)); \
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(one), "j"(prod), "l"(acc)); \
	sum; \
})

static inline float camDotValue(s128 sum)
{
	s128 saved[1];
	saved[0] = sum;
	return vecXFloatVu(saved[0]);
}

static inline float camVectorLength(s128 sum)
{
	s128 saved[2];
	saved[0] = sum;
	int q;
	VU0_OP("vsqrt Q,%1x" : "=h"(q) : "j"(saved[0]));
	VU0_ASM("vwaitq" : : "h"(q));
	s128 root;
	VU0_OP("vaddq.x %0,vf0,Q" : "=j"(root) : "h"(q));
	saved[1] = root;
	return vecXFloatVu(root);
}

extern "C" GAME_SECTION(Cam_GetCurrHeroElv) float Cam_GetCurrHeroElv(UpdateCam *pCam, float ofsZ)
{
	vec4 hpos;
	CameraStatics *pCs = &GameCamera[pCam->gameCamIdx].camStatics;
	int acc;
	Cam0_GetHeroPos(pCam, hpos);
	register s128 aim __asm__("vf3") = vecAdd3Free(vecScale3Free(pCs->heroUp.v, wordsFromFloat(ofsZ)), hpos.v);
	VU0_OP("vsub.xyz %0,%0,%1" : "+j"(aim) : "j"(pCam->pos.v));
	float d = camDotValue(CAM_PRODUCT_SUM(aim, pCam->mtx.m_v1.v, acc));
	s128 lateral = vecScale3Free(pCam->mtx.m_v1.v, wordsFromFloat(d));
	VU0_OP("vsub.xyz %0,%0,%1" : "+j"(aim) : "j"(lateral));
	s128 dir = aim;
	d = camDotValue(CAM_PRODUCT_SUM(dir, pCam->mtx.m_v0.v, acc));
	float len = camVectorLength(CAM_PRODUCT_SUM(dir, dir, acc));
	if (len == 0.0f)
		return 0.0f;
	float elv = 1.5707964f - FastArcSin(d / len);
	if (camDotValue(CAM_PRODUCT_SUM(dir, pCam->mtx.m_v2.v, acc)) < 0.0f)
		elv = -elv;
	return elv;
}

#undef CAM_PRODUCT_SUM

JUNK_ASM(func_00420070,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

void GetWorldHeightAtHeroGndOfs(GAMECAMERA *gameCam, vec4 &res, float gndOfs, int useGround) __asm__("GetWorldHeightAtHeroGndOfs");

GAME_SECTION(GetWorldHeightAtHeroGndOfs) void GetWorldHeightAtHeroGndOfs(GAMECAMERA *gameCam, vec4 &res, float gndOfs, int useGround)
{
	struct {
		/* 0x00 */ vec4 dot;
		/* 0x10 */ vec4 gnd;
		/* 0x20 */ vec4 offset;
	} work;
	CameraStatics *pCs = &gameCam->camStatics;
	register int bits __asm__("$3");
	FLOAT_BITS_REG(bits, gndOfs);
	s128 scale = vecFromBitsV0Free(bits);
	s128 up = pCs->heroUp.v;
	vecStoreGprFree(work.offset.v, up);
	s128 input = vecFromBitsFree(up);
	work.offset.v = vecScale3Free(input, scale);

	if (useGround)
		GetHeroGroundPos(gameCam, work.gnd, 1);
	else
		Cam0_GetHeroPos(gameCam->pCurrentUpdCam, work.gnd);

	s128 point = work.offset.v;
	register s128 one __asm__("vf1");
	VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
	s128 base = vecLoadFree(work.gnd.v);
	register s128 axis __asm__("vf3");
	VU0_OP("lqc2 %0, %1" : "=j"(axis) : "m"(pCs->heroUpActual.v));
	point = vecAdd3Free(point, base);
	vecStore(work.offset.v, point);
	s128 prod = vecProductFree(axis, point);
	s128 acc = accSum2Free(prod);
	s128 total = accAddZFree(one, prod, acc);
	float height = vecXFloatVu(total);
	VU0_OP("sqc2 %1, %0" : "=m"(work.dot.v) : "j"(total));
	FLOAT_BITS_REG(bits, height);
	res.v = vecScale3Free(axis, vecFromBitsV0Free(bits));
}

int kCam0MagInterpTime GAME_GP_DATA = 30;
int kCam0SphericalInterpTime GAME_GP_DATA = 10;
extern int SphericalWorld[2] __asm__("SphericalWorld");
int CollSphere_Fix(vec4 *, int, moby *, float) __asm__("CollSphere_Fix");
int FastDecTimer___dupe2(short *) __asm__("FastDecTimer___dupe2");

typedef struct cameraControlTarget0 {
	/* 0x000 */ vec4 pos;
	/* 0x010 */ vec4 upPos;
	/* 0x020 */ vec4 upOrg;
	/* 0x030 */ vec4 upTarg;
	/* 0x040 */ vec4 posOfs;
	/* 0x050 */ vec4 posOfsCam;
	/* 0x060 */ vec4 cPos;
	/* 0x070 */ vec4 prevUsedPos;
	/* 0x080 */ vec4 savedPos;
	/* 0x090 */ vec4 cSpeed;
	/* 0x0a0 */ vec4 cUpSpeed;
	/* 0x0b0 */ vec4 altPosOfs;
	/* 0x0c0 */ vec4 aSpeed;
	/* 0x0d0 */ float ofsZ;
	/* 0x0d4 */ float reqOfsZ;
	/* 0x0d8 */ float reqOfsZGain;
	/* 0x0dc */ float reqOfsZSp;
	/* 0x0e0 */ moby *pMoby;
	/* 0x0e4 */ u8 follHero;
	/* 0x0e5 */ u8 follHeroFrom;
	/* 0x0e6 */ short follTimer;
	/* 0x0e8 */ float follTimerMaxInv;
	/* 0x0ec */ float follUpTimerInv;
	/* 0x0f0 */ float follHeight;
	/* 0x0f4 */ short follUpTimer;
	/* 0x0f6 */ u8 usecPosState;
	/* 0x0f7 */ u8 follHeroColl;
	/* 0x0f8 */ u8 cPosTimer;
	/* 0x0f9 */ u8 usecPos;
	/* 0x0fa */ short reqOfsZFlag;
	/* 0x0fc */ float cpGain;
	/* 0x100 */ float cpDamp;
	/* 0x104 */ float cpUpGain;
	/* 0x108 */ float cpUpDamp;
	/* 0x10c */ short cPosTimerMax;
	/* 0x10e */ u8 cPosMagnetic;
	/* 0x10f */ s8 cPosMagneticTimer;
	/* 0x110 */ float cPosUpDist;
	/* 0x114 */ int cPosUpFrames;
	/* 0x118 */ moby *pFloor;
	/* 0x11c */ float floorLastHeight;
} cameraControlTarget0_t;

typedef struct cameraControl0 {
	/* 0x00 */ u8 position[0x20];
	/* 0x20 */ short frames;
	/* 0x22 */ u8 rotation[0x22];
	/* 0x44 */ float invFrames;
	/* 0x48 */ u8 rotationOffsets[0x18];
	/* 0x60 */ cameraControlTarget0_t target;
} cameraControl0_t;

static inline s128 cameraUpSum(s128 a, s128 b, s128 one)
{
	s128 prod = vecProductFree(a, b), sum;
	int acc;
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(prod));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(one), "j"(prod), "l"(acc));
	return sum;
}

static inline float cameraUpDot(s128 a, s128 b, s128 one)
{
	union { s128 v; float f[4]; } sum;
	sum.v = cameraUpSum(a, b, one);
	return vecXFloatVu(sum.v);
}

static inline s128 cameraUpLerp(s128 a, s128 b, s128 t)
{
	int acc;
	VU0_OP("vaddax.xyz ACC,%1,vf0x" : "=l"(acc) : "j"(a));
	VU0_OP("vmsubax.xyz ACC,%2,%3x" : "=l"(acc) : "0"(acc), "j"(a), "j"(t));
	VU0_OP("vmaddx.xyz %0,%2,%3x" : "+j"(a) : "l"(acc), "j"(b), "j"(t));
	return a;
}

/* Not byte-exact yet: 2 instruction words differ (follHeight load and upOrg store trade places at +0x550 and +0x554). */
extern "C" GAME_SECTION(HandleSpecialTargetUpVec) void HandleSpecialTargetUpVec(UpdateCam *pCam, vec4 &upVec)
{
	GAMECAMERA *gameCam = &GameCamera[pCam->gameCamIdx];
	cameraControlTarget0_t *pTarg = &((cameraControl0_t *)pCam->control)->target;
	CameraStatics *pCs = &gameCam->camStatics;
	CameraHeroData *camHeroData = &gameCam->camHeroData;
	vec4 hpos, ground, point;
	int tilted = 0;
	float angle;
	u8 flag;

	if (cameraUpDot(pCs->heroUp.v, pCs->heroUpActual.v, vecOneFree()) < 0.999f || SphericalWorld[0])
		tilted = 1;
	if ((u8)tilted) {
		pTarg->cPosMagnetic = 1;
		if (SphericalWorld[0])
			pTarg->cPosMagneticTimer = kCam0SphericalInterpTime;
		else if (pTarg->cPosMagneticTimer <= 0)
			pTarg->cPosMagneticTimer = kCam0MagInterpTime;
		else {
			pTarg->cPosMagneticTimer += 2;
			pTarg->cPosMagneticTimer = pTarg->cPosMagneticTimer > kCam0MagInterpTime ? kCam0MagInterpTime : pTarg->cPosMagneticTimer;
		}
	}
	if (camHeroData->groundMagnetic || SphericalWorld[0] || (pTarg->cPosMagnetic && camHeroData->groundOffGood)) {
		pTarg->upPos.v = vecScale3Free(pCs->heroUpActual.v, wordsFromFloat(cameraUpDot(pTarg->pos.v, pCs->heroUpActual.v, vecOneFree())));
		pTarg->upOrg = pTarg->upPos;
		upVec = pTarg->upPos;
		if (pTarg->follHero == 5 || pTarg->follHero == 6 || pTarg->follHero == 7 || pTarg->follHero == 3)
			GetWorldHeightAtHeroGndOfs(gameCam, pTarg->upTarg, 1.5f, 1);
	}
	Cam0_GetHeroPos(pCam, hpos);
	if (camHeroData->state == 0x76) {
		upVec.v = vecScale3Free(pCs->heroUpActual.v, wordsFromFloat(cameraUpDot(pTarg->pos.v, pCs->heroUpActual.v, vecOneFree())));
		pTarg->pos.v = vecSub3Free(pTarg->pos.v, upVec.v);
		upVec.v = vecScale3Free(pCs->heroUpActual.v, wordsFromFloat(cameraUpDot(pCs->heroUpActual.v, pTarg->cPos.v, vecOneFree())));
		pTarg->upPos = upVec;
		if (pTarg->follHero != 11) {
			pTarg->follHero = 11;
			*(vec4 *)&pCam->rot = pCam->mtx.m_v0;
			cameraControl0_t *control = (cameraControl0_t *)pCam->control;
			control->frames = 90;
			control->invFrames = 1.0f / control->frames;
		}
		return;
	}

	switch (pTarg->follHero) {
	case 2:
		if (camHeroData->state == 0x11 || (camHeroData->jumpDescend && camHeroData->groundDist > 0.2f &&
			((angle = Cam_GetCurrHeroElv(pCam, pTarg->ofsZ)) < -0.01f || angle > 1.5707964f))) {
			pTarg->follHero = 1;
			pTarg->follTimer = 10;
			pTarg->follTimerMaxInv = 1.0f / pTarg->follTimer;
		}
		flag = 0;
		if (camHeroData->groundOffAny && (!camHeroData->jumpDescend || camHeroData->jumpFramesToLand >= 16))
			flag = 1;
		else if (GetHeroGroundPos(gameCam, ground, 1) != 1)
			flag = 1;
		else if (cameraUpDot(ground.v, pCs->heroUpActual.v, vecOneFree()) < camVectorLength(cameraUpSum(pTarg->upPos.v, pTarg->upPos.v, vecOneFree())))
			flag = 1;
		if (flag) {
			upVec = pTarg->upPos;
			pTarg->pos.v = vecSub3Free(hpos.v, vecScale3Free(pCs->heroUpActual.v, wordsFromFloat(cameraUpDot(hpos.v, pCs->heroUpActual.v, vecOneFree()))));
		} else {
			GetHeroGroundPos(gameCam, point, 1);
			upVec.v = vecScale3Free(pCs->heroUpActual.v, wordsFromFloat(cameraUpDot(point.v, pCs->heroUpActual.v, vecOneFree())));
			pTarg->pos.v = vecSub3Free(point.v, upVec.v);
		}
		break;
	case 3:
	case 5:
	case 6:
	case 7:
		pTarg->upPos.v = cameraUpLerp(pTarg->upTarg.v, pTarg->upOrg.v, wordsFromFloat(pTarg->follUpTimer * pTarg->follUpTimerInv));
		if (!pTarg->follHeroColl && CollSphere_Fix(&pCam->pos, 0x1002, 0, 0.2f)) {
			pTarg->follHeroColl = 1;
			pTarg->upTarg = pTarg->upPos;
		}
		upVec = pTarg->upPos;
		pTarg->pos.v = vecSub3Free(hpos.v, vecScale3Free(pCs->heroUpActual.v, wordsFromFloat(cameraUpDot(hpos.v, pCs->heroUpActual.v, vecOneFree()))));
		if (FastDecTimer___dupe2(&pTarg->follUpTimer)) {
			if (pTarg->follHero == 9) {
				pTarg->follHero = 10;
				pTarg->follUpTimer = 30;
				pTarg->upOrg = pTarg->upPos;
				register s128 mag __asm__("vf3");
				VU0_OP("qmtc2.ni %1,%0" : "=j"(mag) : "r"(*(int *)&pTarg->follHeight));
				pTarg->upTarg.v = vecSub3Free(pTarg->upOrg.v, vecScale3Free(pCs->heroUpActual.v, mag));
			} else if (pTarg->follHero == 6) {
				pTarg->follHero = 7;
				pTarg->follUpTimer = 35;
				pTarg->upTarg = pTarg->upOrg;
				pTarg->upOrg = pTarg->upPos;
			} else {
				pTarg->follHero = 4;
				pTarg->follTimer = 20;
				pTarg->follTimerMaxInv = 1.0f / pTarg->follTimer;
			}
		}
		break;
	case 8:
		upVec = pTarg->upPos;
		pTarg->pos.v = vecSub3Free(hpos.v, vecScale3Free(pCs->heroUpActual.v, wordsFromFloat(cameraUpDot(hpos.v, pCs->heroUpActual.v, vecOneFree()))));
		break;
	case 9:
	case 10:
		upVec.v = vecScale3Free(pCs->heroUpActual.v, wordsFromFloat(cameraUpDot(hpos.v, pCs->heroUpActual.v, vecOneFree())));
		pTarg->pos.v = vecSub3Free(hpos.v, upVec.v);
		upVec.v = cameraUpLerp(upVec.v, pTarg->upOrg.v, WORDS_CONST_X(0x3f000000));
		break;
	default:
		upVec.v = vecScale3Free(pCs->heroUpActual.v, wordsFromFloat(cameraUpDot(hpos.v, pCs->heroUpActual.v, vecOneFree())));
		pTarg->pos.v = vecSub3Free(hpos.v, upVec.v);
		break;
	}
}

JUNK_ASM(func_004207F8,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

int GetIdealPitchTarget(UpdateCam *pCam, vec4 &targOfs, vec4 &ideal, int state) __asm__("GetIdealPitchTarget");

GAME_SECTION(GetIdealPitchTarget) int GetIdealPitchTarget(UpdateCam *pCam, vec4 &targOfs, vec4 &ideal, int state)
{
	vec4 hpos;
	int ret = 1;
	vec4 *pTarg = (vec4 *)((u8 *)pCam->control + 0x60);

	switch (state) {
	case 6:
	case 7:
		{
			s128 target = pTarg->v;
			s128 offset = targOfs.v;
			ideal.v = vecAdd3Free(offset, target);
		}
		ret = 0;
		break;
	case 3:
	case 4:
	case 5:
		{
			s128 target = pTarg->v;
			s128 offset = targOfs.v;
			ideal.v = vecAdd3Free(offset, target);
		}
		ret = 0;
		break;
	case 1:
		Cam0_GetHeroPos(pCam, hpos);
		{
			s128 target = hpos.v;
			s128 offset = targOfs.v;
			ideal.v = vecAdd3Free(offset, target);
		}
		break;
	default:
		{
			s128 target = pTarg->v;
			s128 offset = targOfs.v;
			ideal.v = vecAdd3Free(offset, target);
		}
		break;
	}
	return ret;
}

JUNK_ASM(func_004208B0,
	"\taddiu $29, $29, 0x130\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x130\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x1a0\n"
	"\tnop\n"
	"\taddiu $2, $0, 0x1\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x120\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x100\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");
