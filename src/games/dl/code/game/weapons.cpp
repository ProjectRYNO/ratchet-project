#include "common.h"
#include "game_section.h"
#include "stream.h"
#include "camera.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "fastfunc.h"
#include "mobyutil.h"
#include "vector.h"
#include "gameglobals.h"
#include "globals.h"
#include "guber/LocalHero.h"
#include "guber/GadgetBox.h"

struct WPN_VelOrientationCache { // 0x20
	/* 0x00 */ vec4 curGravity;
	/* 0x10 */ float sphericalAccuracy;
	/* 0x14 */ float cylindricalAccuracy;
	/* 0x18 */ float magneticAccuracy;
	/* 0x1c */ MobyInstance *pParent;
};

struct WPN_TargetCache { // 0x10
	/* 0x0 */ MobyInstance *pTarget;
	/* 0x4 */ MobyInstance *pParent;
	/* 0x8 */ int timer;
	/* 0xc */ int pad[1];
};

struct WPN_UpgradeModeVars { // 0xe0
	/* 0x00 */ short state;
	/* 0x02 */ short transTimer;
	/* 0x04 */ float transTimerInv;
	/* 0x08 */ short weaponId;
	/* 0x0a */ short curLevel;
	/* 0x0c */ unsigned char updateHero;
	/* 0x0d */ unsigned char updateCamera;
	/* 0x0e */ short drawEnv;
	/* 0x10 */ vec4 heroPos;
	/* 0x20 */ vec4 heroRot;
	/* 0x30 */ unsigned char rot;
	/* 0x31 */ unsigned char aligned;
	/* 0x32 */ unsigned char bGlowUp;
	/* 0x33 */ unsigned char cpad[1];
	/* 0x34 */ short scanTimer;
	/* 0x36 */ short glowTimer;
	/* 0x38 */ float fStep[2];
	/* 0x40 */ unsigned char blackOverlayAlpha;
	/* 0x50 */ vec4 camSavedPos;
	/* 0x60 */ mtx3 camSaveduMtx;
	/* 0x90 */ vec4f camSavedRot;
	/* 0xa0 */ unsigned char doZoom;
	/* 0xa4 */ int weatherSavedState;
	/* 0xa8 */ moby *pGadget[4];
	/* 0xb8 */ moby *pReserveMoby[4];
	/* 0xc8 */ int savedFadeVolumes[2];
	/* 0xd0 */ float savedScreenFade;
};

struct M9787_HoloshieldCoverInterface_t { // 0xc
	/* 0x0 */ void (*InitHoloshieldCover)();
	/* 0x4 */ void (*TurnOffHoloshieldCover)();
	/* 0x8 */ void (*TurnOnHoloshieldCover)();
};

struct M9819_Interface_t { // 0x14
	/* 0x00 */ void (*InitHoloShields)();
	/* 0x04 */ unsigned char (*AddHoloShield)();
	/* 0x08 */ unsigned char (*RemoveHoloShield)();
	/* 0x0c */ void (*TurnOnHoloShields)(int);
	/* 0x10 */ void (*TurnOffHoloShields)(int);
};

extern WPN_TargetCache WPN_targetCache[32] __asm__("WPN_targetCache");
void WPN_ClearCachedTargets(void *target) __asm__("WPN_ClearCachedTargets");
extern WPN_UpgradeModeVars _WPN_umv __asm__("_WPN_umv");
typedef struct upgradeScreenState {
	/* 0x00 */ int countdown;
	/* 0x04 */ u8 drawOverlay;
} upgradeScreenState_t;
extern upgradeScreenState_t upgradeScreen __asm__("WPN_UpdateCountDown");
int WPN_IsUpgradeMoby(void *moby) __asm__("WPN_IsUpgradeMoby");
void WPN_SetUpgradeGadgetMode(int gadget, int mode) __asm__("WPN_SetUpgradeGadgetMode");
extern WPN_VelOrientationCache WPN_velOrientationCache[] __asm__("WPN_velOrientationCache");
int WPN_OnMovingTrainUntil __asm__("D_2208D4") GAME_GP_DATA = 0;
moby *WPN_TrackMoby __asm__("WPN_TrackMoby") GAME_GP_DATA = 0;
extern int gameMode __asm__("gameMode");
extern int worldUpdateTime __asm__("worldUpdateTime");
LocalHero *GB_GetLocalHeroFromSlot(int) __asm__("GB_GetLocalHeroFromSlot");
void Camera_SetFov(int, float, int, int, float, float, float) __asm__("Camera_SetFov");
void SetTfragDistsByFOV(int) __asm__("SetTfragDistsByFOV");
void InitMobyInstance(MobyInstance *, int, bool) __asm__("InitMobyInstance");
void PostUpdateMoby(moby *) __asm__("PostUpdateMoby");
void WPN_CacheTarget(MobyInstance *, MobyInstance *, int) __asm__("WPN_CacheTarget");
int WPN_CheckCacheForTargetable(MobyInstance *, MobyInstance *) __asm__("WPN_CheckCacheForTargetable");
void WPN_RemoveVelOrientExternal(int) __asm__("WPN_RemoveVelOrientExternal");
void WPN_KillAllSoundsForPendingScene(Hero *) __asm__("WPN_KillAllSoundsForPendingScene");
void WPN_SetOClass(moby *, int) __asm__("WPN_SetOClass");
int WPN_RC3InitWeaponsOnMovingTrain(Hero *) __asm__("WPN_RC3InitWeaponsOnMovingTrain");

int FastDecTimer(int &) __asm__("FastDecTimer");
void WPN_UpdateCachedTargets(void *) __asm__("WPN_UpdateCachedTargets");
void WPN_UpgradeDrawFx(void *) __asm__("WPN_UpgradeDrawFx");

extern HelpDatum HelpDataMessages[] __asm__("HelpDataMessages");
extern int g_gameType __asm__("g_gameType");
extern moby *WPN_HoloShields[10][4] __asm__("WPN_HoloShields");
extern "C" {
	void snd_ContinueAllSoundsInGroup(int);
	void snd_FlushSoundCommands();
}
void music_Unpause() __asm__("music_Unpause");
void Help_QueueMessage(short, short, short, void *, float, float, float, float) __asm__("Help_QueueMessage");
void *MobyGetInterface(int, int, int) __asm__("MobyGetInterface___dupe2");
void WPN_UpgradeModeUnInit() __asm__("WPN_UpgradeModeUnInit");
void WPN_TurnOffHoloShields() __asm__("WPN_TurnOffHoloShields");

void WPN_BangelizeWeapons(moby *, int, int) __asm__("WPN_BangelizeWeapons");
extern LocalHero *g_Hero[10] __asm__("g_Hero");
extern volatile int g_gameRulesVol __asm__("g_gameRules");
void WPN_TurnOnHoloShields(int) __asm__("WPN_TurnOnHoloShields");

/* FXRegistrySystemInterface has no data members so &FXReg is emitted as an la macro (lui/addiu same reg, not delay-slot fillable) */
struct FXRegistrySystemInterface {
	void SetTexture(int) __asm__("SetTexture");
	void SetBlendMode(int, int, int) __asm__("SetBlendMode");
	void DrawQuad(int) __asm__("DrawQuad___dupe3");
};
extern FXRegistrySystemInterface FXReg __asm__("FXReg");
/* The registry's current strip buffers: positions, colours and (s, t) pairs. */
extern vec4 *FXRegStripXYZ __asm__("FXReg");
extern int *FXRegStripRGBA __asm__("D_221274");
extern float *FXRegStripST __asm__("D_221278");
int GetIconFrame(int, int) __asm__("GetIconFrame");
unsigned long GetFrameTex(int) __asm__("GetFrameTex");
void DrawQuadTex(vec2 *, unsigned int, unsigned long) __asm__("DrawQuad___dupe2");
void PackQuadLTRB(vec2 *, float, float, float, float) __asm__("PackQuadLTRB");
void WPN_drawIcon(void *) __asm__("WPN_drawIcon");



















extern int SphericalCageMatch;
int SphericalWorld __asm__("SphericalWorld") GAME_GP_DATA = 0;
/* small-size view (D23): retail builds the cage-match center address (SphericalCenter + 0x10) whole */
extern int SphericalCenterLa[1] __asm__("SphericalCenter");
void WPN_GetUp(vec4 &pos, vec4 &up, Hero *pHero) __asm__("WPN_GetUp");

int CollLine_Fix(vec4 *start, vec4 *end, int flags, moby *pIgnore, void *pOut) __asm__("CollLine_Fix");
int CollHotspot() __asm__("CollHotspot");
bool WPN_MP_AddGravity(vec4 &up, vec4 &pos, vec4 &vel, float gmag, bool isMagneGrav) __asm__("WPN_MP_AddGravity");

void SetMobyAmbientLights(moby *, int, int, int) __asm__("SetMobyAmbientLights");

extern "C" void snd_PauseAllSoundsInGroup(int);
extern "C" int sprintf(char *, const char *, ...);
extern "C" int strlen(const char *);
void music_Pause(int) __asm__("music_Pause");
moby *WPN_CreateMoby(int mobyClass, int oClass, MobyInstance *pReserve) __asm__("WPN_CreateMoby");
void BangelizeWeapons(MobyInstance *, int, int) __asm__("BangelizeWeapons");
extern StreamInterface StreamSys __asm__("StreamSys");
extern int g_stream_handle __asm__("g_stream_handle");
extern int gFadeVolumes[6] __asm__("gFadeVolumes");
extern float ScreenFade[2] __asm__("ScreenFade");
int WPN_UPGRADE_SOUND_QUEUED __asm__("WPN_UPGRADE_SOUND_QUEUED") GAME_GP_DATA = 0;
int WPN_UPGRADE_SOUND_FAILSAFE_TIMER __asm__("WPN_UPGRADE_SOUND_FAILSAFE_TIMER") GAME_GP_DATA = 0;
int _WPN_UPGRADE_MODE_TRANS_TIMER __asm__("_WPN_UPGRADE_MODE_TRANS_TIMER") GAME_GP_DATA = 20;
static inline bool music_StreamActive(unsigned int handle)
{
	int state;
	bool active = false;
	if (StreamSys.GetState(handle, &state) != 0 && state != 0) active = true;
	return active;
}
void WPN_UpgradeModeInit(Hero *pHero) __asm__("WPN_UpgradeModeInit");
void FontPrint(float, float, unsigned long, char *, int, float, float, int, bool, unsigned long, float, float) __asm__("FontPrint");
extern int WPN_loopcount[] __asm__("WPN_loopcount");
extern int WPN_fonttimer[] __asm__("WPN_fonttimer");
extern u8 *WPN_fontNumber[] __asm__("WPN_fontNumber");
int WPN_FontTicker(int index, int x, int y, u8 digit, int loops) __asm__("WPN_FontTicker");
char *msg_string(int) __asm__("msg_string");
extern char WPN_levelFormat[] __asm__("D_2208D0");
int WPN_startStatus __asm__("WPN_startStatus") GAME_GP_DATA = 0;
int WPN_pwrstart __asm__("WPN_pwrstart") GAME_GP_DATA = 0;
int WPN_pwrend __asm__("WPN_pwrend") GAME_GP_DATA = 0;
int WPN_scrollTimer __asm__("WPN_scrollTimer") GAME_GP_DATA = 0;
void WPN_FontScroll() __asm__("WPN_FontScroll");

/* Retail rebuilds the (5, 5, 5, 0) vector on every pass in $4-$7, so the constants
   are volatile single-instruction loads that the loop optimizer cannot hoist. */
static inline int luiBits(int hi)
{
	int r;
	__asm__ __volatile__("lui %0, %1" : "=r"(r) : "i"(hi));
	return r;
}
static inline int zeroBits()
{
	int r;
	__asm__ __volatile__("addiu %0, $0, 0" : "=r"(r));
	return r;
}
void WPN_DeleteMoby(moby *altMoby) __asm__("WPN_DeleteMoby");


JUNK_ASM(func_004E9490,
	"\taddiu $29, $29, 0x190\n"
	"\tnop\n");

int WPN_CalculateTrajectory(vec4 &startPos, vec4 &vel, float gravity, vec4 &collPos, vec4 &collNorm, moby *pIgnoreMoby, moby **pCollMoby, int *hotspot, Hero *pHero, vec4 *pvReticuleNorms, int iNumNorms, int *iReticuleNormTimer) __asm__("WPN_CalculateTrajectory") GAME_SAVE_GPR128;
void WPN_VelOrientExternal(int index, vec4 &vel, vec4 *pos, Hero *pHero) __asm__("WPN_VelOrientExternal");
void WPN_AddGravity(vec4 &pos, vec4 &vel, float gmag) __asm__("WPN_AddGravity");
int WPN_AttachVelOrientExternal(moby *pParent, vec4 *pPos, Hero *pHero, float sphericalAccuracy, float cylindricalAccuracy, float magneticAccuracy) __asm__("WPN_AttachVelOrientExternal");
extern int D_3DB540[] __asm__("D_3DB540");
extern COLLOUTPUT CollOutput __asm__("CollOutput");

/* v.xyz normalized, or zeroed when v has no length. */
static inline s128 trajNormalize(s128 v, s128 one)
{
	s128 sq;
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %2, %0z" : "=&j"(sq) : "j"(v), "j"(one));
	qInvSqrt(sq);
	if (vecBits(sq)) {
		qWait();
		v = qScale3Free(v);
	} else {
		v = vecZero3Free();
	}
	return v;
}

/* Simulates a lobbed shot from startPos for up to 300 steps of ten substeps; on a hit returns 1 with the collision point
   (nudged off the surface) and normal. The reticule normal is averaged over the last iNumNorms results. */
/* Not byte-exact yet: 236 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(WPN_CalculateTrajectory) int WPN_CalculateTrajectory(vec4 &startPos, vec4 &vel, float gravity, vec4 &collPos, vec4 &collNorm, moby *pIgnoreMoby, moby **pCollMoby, int *hotspot, Hero *pHero, vec4 *pvReticuleNorms, int iNumNorms, int *iReticuleNormTimer)
{
	moby fakeMoby;
	vec4 simVel;
	vec4 simPos;
	vec4 oldPos;
	int timer;
	int didCollide;
	int oIndex;
	int playerNum;
	s128 one;
	s128 sum;
	int i;

	if (!pHero)
		pHero = (Hero *)GB_GetLocalHeroFromSlot(0);
	didCollide = 0;
	if (pHero->state == 0x71 || gameMode)
		return 0;
	fakeMoby.pos = startPos;
	oIndex = WPN_AttachVelOrientExternal(&fakeMoby, 0, 0, 1.0f, 1.0f, 1.0f);
	simVel = vel;
	simPos = startPos;
	timer = 300;
	oldPos = startPos;
	one = vecOneFree();
	while (!FastDecTimer(timer)) {
		oldPos = simPos;
		for (i = 9; i >= 0; i--) {
			WPN_VelOrientExternal(oIndex, simVel, 0, 0);
			simPos.v = vecAdd3(simPos.v, simVel.v);
			WPN_AddGravity(simPos, simVel, gravity);
		}
		if (CollLine_Fix(&oldPos, &simPos, 0x1002, pIgnoreMoby, 0)) {
			int collHotspot = CollHotspot();
			if (CollOutput.poly > 0 || collHotspot != -1) {
				if (hotspot)
					*hotspot = collHotspot;
				collPos = CollOutput.ip;
				break;
			}
		}
		if (!SphericalWorld && !SphericalCageMatch && !pHero->ground.magnetic) {
			if (fastAbs(((vec4f *)&startPos)->z - ((vec4f *)&simPos)->z) > 20.0f) {
				timer = 0;
				break;
			}
		}
	}
	if (timer) {
		collNorm.v = trajNormalize(vecScale3(CollOutput.normal.v, vecFromBits(floatBits(0.0009765625f))), one);
		if (pCollMoby)
			*pCollMoby = (moby *)CollOutput.pMoby;
		collPos.v = vecAdd3(collPos.v, vecScale3(collNorm.v, vecFromBits(floatBits(0.2f))));
		didCollide = 1;
	}
	playerNum = pHero->mpIndex;
	if (!pvReticuleNorms)
		pvReticuleNorms = (vec4 *)((char *)&_WPN_umv + 0xe0 + playerNum * 0xf0);
	if (!iNumNorms)
		iNumNorms = 15;
	if (!iReticuleNormTimer)
		iReticuleNormTimer = &D_3DB540[playerNum];
	(*iReticuleNormTimer)++;
	pvReticuleNorms[*iReticuleNormTimer % iNumNorms] = collNorm;
	VU0_OP("vsub.xyzw %0, vf0, vf0" : "=j"(sum));
	for (i = 0; i < iNumNorms; i++)
		sum = vecAdd3(sum, pvReticuleNorms[i].v);
	collNorm.v = trajNormalize(sum, one);
	WPN_RemoveVelOrientExternal(oIndex);
	return didCollide;
}

void WPN_AddGravity(vec4 &pos, vec4 &vel, float gmag) __asm__("WPN_AddGravity");
/* Not byte-exact yet: 2 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(WPN_AddGravity) void WPN_AddGravity(vec4 &pos, vec4 &vel, float gmag)
{
	vec4 up;
	WPN_GetUp(pos, up, 0);
	{
		register int b __asm__("$2") = *(int *)&gmag;
		register s128 u __asm__("vf2") = vecLoad(up.v);
		register s128 s __asm__("vf1") = vecFromBitsFree(b);
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(u) : "j"(s));
		up.v = u;
		register s128 v __asm__("vf1") = vel.v;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(u));
		vel.v = v;
	}
}

GAME_SECTION(WPN_GetUp) void WPN_GetUp(vec4 &pos, vec4 &up, Hero *pHero)
{
	if (pHero == 0) pHero = (Hero *)GB_GetLocalHeroFromSlot(0);
	if (pHero->ground.magnetic != 0 && SphericalCageMatch == 0) {
		up = pHero->pMoby->rMtx.m_v2;
		return;
	}
	if (SphericalCageMatch != 0) {
		vec4 n;
		s128 lenSq[1];
		vec4 ret[1];
		vec4 *self = &n;
		{
			register vec4 *pc __asm__("$3") = &((vec4 *)SphericalCenterLa)[1];
			s128 p = pos.v;
			s128 c = pc->v;
			s128 z;
			register s128 v __asm__("vf2");
			c = vecSub3Free(c, p);
			z = vecFromBitsFree(fastZero());
			up.v = c;
			v = c;
			VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(z));
			up.v = v;
			n.v = v;
		}
		{
			register s128 tmp1 __asm__("vf3");
			s128 tmp2;
			s128 acc;
			int itmp;
			tmp1 = vecOneFree();
			tmp2 = vecSquareFree(self->v);
			acc = accSum2Free(tmp2);
			tmp1 = accAddZFree(tmp1, tmp2, acc);
			itmp = vecBits(tmp1);
			lenSq[0] = tmp1;
			qInvSqrt(tmp1);
			if (itmp) {
				s128 r;
				qWait();
				r = self->v;
				r = qScale3(r);
				self->v = r;
			} else {
				s128 r;
				r = vecZero3();
				ret[0].v = r;
				n.v = r;
			}
		}
		up = n;
		return;
	}
	if (SphericalWorld != 0) {
		s128 center = pHero->sphereCenter.v;
		float gravScale = 1.0f;
		s128 hi, w;
		s128 tmp;
		s128 vA_;
		s128 ret;
		register s128 tmp1 __asm__("vf2");
		register s128 tmp2 __asm__("vf1");
		s128 lenSq[1];
		s128 acc;
		int itmp;
		{
			float ret;
			MMI_OP("pcpyud %1, %3, %3\n\tprot3w %2, %1\n\tmtc1 %2, %0" : "=f"(ret), "=&r"(hi), "=&r"(w) : "r"(center));
			if (0.0f < ret) gravScale = -1.0f;
		}
		{
			register s128 c __asm__("vf3") = center;
			s128 p = pos.v;
			tmp1 = vecOneFree();
			c = vecSub3Free(c, p);
			tmp = vecFromBitsFree(floatBits(gravScale));
			up.v = c;
			vA_ = c;
		}
		ret = vA_;
		VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(tmp2) : "j"(ret));
		acc = accSum2Free(tmp2);
		tmp1 = accAddZFree(tmp1, tmp2, acc);
		qRsqrt(tmp, tmp1);
		itmp = vecBits(tmp1);
		lenSq[0] = tmp1;
		if (itmp) {
			qWait();
			ret = vA_;
			ret = qScale3Free(ret);
		} else {
			ret = vecClear3Free(ret);
		}
		up.v = ret;
		return;
	}
	{
		s128 r;
		s128 res[1];
		r = vecUnitX();
		up.v = r;
		res[0] = r;
	}
}

GAME_SECTION(WPN_MP_AddGravity) bool WPN_MP_AddGravity(vec4 &up, vec4 &pos, vec4 &vel, float gmag, bool isMagneGrav)
{
	if (isMagneGrav) {
		vec4 tmp;
		{
			s128 vA_ = up.v;
			register s128 t __asm__("vf3");
			register s128 ret __asm__("vf4");
			register s128 tmp1 __asm__("vf1");
			register s128 tmp2 __asm__("vf2");
			s128 lenSq[1];
			vec4 out[1];
			s128 acc;
			int itmp;
			tmp1 = vecOneFree();
			t = vecFromBitsFree(floatBits(-6.0f));
			ret = vA_;
			VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(tmp2) : "j"(ret));
			acc = accSum2Free(tmp2);
			tmp1 = accAddZFree(tmp1, tmp2, acc);
			qRsqrt(t, tmp1);
			itmp = vecBits(tmp1);
			lenSq[0] = tmp1;
			if (itmp) {
				qWait();
				ret = vA_;
				ret = qScale3Free(ret);
			} else {
				ret = vecZero3Free();
			}
			tmp.v = ret;
			{
				s128 p = pos.v;
				ret = vecAdd3Free(ret, p);
			}
			tmp.v = ret;
		}
		if (CollLine_Fix(&pos, &tmp, 2, 0, 0) && CollHotspot() == 2) {
		} else {
			s128 r;
			register s128 s __asm__("vf2");
			s128 res[1];
			register long bits __asm__("$2");
			register int ib __asm__("$3");
			r = vecUnitX();
			up.v = r;
			res[0] = r;
			ib = floatBits(gmag);
			bits = ib;
			isMagneGrav = 0;
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(s) : "r"(bits));
			r = vecScale3Free(r, s);
			up.v = r;
		}
	}
	{
		s128 u = up.v;
		s128 v = vel.v;
		v = vecSub3Free(v, u);
		vel.v = v;
	}
	return isMagneGrav;
}

void WPN_MP_GetUp(Hero *pHero, vec4 &pos, vec4 &up) __asm__("WPN_MP_GetUp");
GAME_SECTION(WPN_MP_GetUp) void WPN_MP_GetUp(Hero *pHero, vec4 &pos, vec4 &up)
{
	s128 lenSq[1];
	/* frame slot of the inlined setLength result: retail reserves it but never stores to it */
	vec4 lenRet[1];
	vec4 tmp1;
	vec4 tmp2;
	if (pHero && pHero->ground.magnetic) {
		MobyInstance *pMoby = pHero->pMoby;
		register s128 one __asm__("vf2") = vecOne();
		register s128 one2 __asm__("vf7");
		VU0_OP("vmove.xyzw %0, %1" : "=j"(one2) : "j"(one));
		s128 m2 = pMoby->rMtx.m_v2.v;
		register s128 len __asm__("vf3") = vecFromBits(floatBits(0.1f));
		register s128 v __asm__("vf5");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(v) : "r"(m2));
		up.v = m2;
		register s128 vA_ __asm__("vf4");
		VU0_OP("vmove.xyzw %0, %1" : "=j"(vA_) : "j"(v));
		register s128 sq __asm__("vf1") = vecSquareNewFree(vA_);
		s128 acc = accSum2Free(sq);
		VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(sq), "j"(acc));
		qRsqrt(len, one);
		int itmp = vecBits(one);
		lenSq[0] = one;
		register s128 r __asm__("vf4");
		if (itmp) {
			qWait();
			VU0_ASM("vmove.xyzw %0, %1" : "=j"(r) : "j"(v));
			r = qScale3(r);
		} else {
			r = vecZero3();
		}
		register s128 u __asm__("vf6") = up.v;
		vecStore(tmp1.v, r);
		/* retail loads -6.0f into $f0 before the copy and moves it to a GPR after */
		register float l2 __asm__("$f0") = -6.0f;
		register s128 vB_ __asm__("vf5");
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(vB_) : "j"(u));
		int b2 = floatBits(l2);
		register s128 sq2 __asm__("vf1") = vecSquareNew(vB_);
		register s128 p __asm__("vf3") = vecLoad(pos.v);
		s128 acc2 = accSum2Free(sq2);
		register s128 len2 __asm__("vf2") = vecFromBits(b2);
		VU0_OP("vmaddz.x %0, %1, %0z" : "+j"(sq2) : "j"(one2), "j"(acc2));
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(r) : "j"(p));
		tmp1.v = r;
		qRsqrt(len2, sq2);
		int itmp2 = vecBits(sq2);
		lenSq[0] = sq2;
		register s128 r2 __asm__("vf5");
		if (itmp2) {
			qWait();
			VU0_ASM("vmove.xyzw %0, %1" : "=j"(r2) : "j"(u));
			r2 = qScale3(r2);
		} else {
			r2 = vecZero3();
		}
		register s128 p2 __asm__("vf1") = pos.v;
		tmp2.v = r2;
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(r2) : "j"(p2));
		tmp2.v = r2;
		if (CollLine_Fix(&tmp1, &tmp2, 2, 0, 0) && CollHotspot() == 2) return;
	}
	register s128 z __asm__("vf1") = vecUnitX();
	up.v = z;
	lenSq[0] = z;
}

JUNK_ASM(func_004EA5E0,
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(WPN_CacheTarget) void WPN_CacheTarget(MobyInstance *pParent, MobyInstance *pTarget, int timer)
{
	// The goto loop and the mixed element forms keep retail's unrotated loop and its addressing.
	int i = 0;
	if (WPN_targetCache[0].pParent == 0) {
		WPN_targetCache[0].pTarget = pTarget;
		WPN_targetCache[0].pParent = pParent;
		WPN_targetCache[0].timer = timer;
		return;
	}
next:
	i++;
	if (i >= 0x20) return;
	if (WPN_targetCache[i].pParent != 0) goto next;
	(WPN_targetCache + i)->pParent = pParent;
	(WPN_targetCache + i)->pTarget = pTarget;
	(WPN_targetCache + i)->timer = timer;
}

GAME_SECTION(WPN_CheckCacheForTargetable) int WPN_CheckCacheForTargetable(MobyInstance *pParent, MobyInstance *pTarget)
{
	int i;
	int targetable = 1;
	for (i = 0; i < 0x20; i++) {
		if (WPN_targetCache[i].pParent == pParent && WPN_targetCache[i].pTarget == pTarget) {
			targetable = 0;
			break;
		}
	}
	return targetable;
}

JUNK_ASM(func_004EA6C0,
	"\taddiu $2, $0, -0x1\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

GAME_SECTION(WPN_UpdateCachedTargets) void WPN_UpdateCachedTargets(void *pParent)
{
	int i;
	WPN_TargetCache *pTC;
	for (i = 0; i < 32; i++) {
		if (WPN_targetCache[i].pParent != pParent) continue;
		if (!(WPN_targetCache[i].pTarget->modeBits & 0x1000)) {
			WPN_targetCache[i].pParent = 0;
			continue;
		}
		pTC = &WPN_targetCache[i];
		if (!pTC->pTarget || pTC->pTarget->state == 0xfe || pTC->pTarget->state == 0xfd) {
			pTC->pParent = 0;
		} else if (FastDecTimer(pTC->timer)) {
			WPN_targetCache[i].pParent = 0;
		}
	}
}

GAME_SECTION(WPN_ClearCachedTargets) void WPN_ClearCachedTargets(void *target)
{
	int i;
	for (i = 0; i < 32; i++) {
		if (WPN_targetCache[i].pParent == target) WPN_targetCache[i].pParent = 0;
	}
}

s128 MB_FindGravity(vec4 pos, int) __asm__("MB_FindGravity");
int WPN_AttachVelOrientExternal(moby *pParent, vec4 *pPos, Hero *pHero, float sphericalAccuracy, float cylindricalAccuracy, float magneticAccuracy) __asm__("WPN_AttachVelOrientExternal");
GAME_SECTION(WPN_AttachVelOrientExternal) int WPN_AttachVelOrientExternal(moby *pParent, vec4 *pPos, Hero *pHero, float sphericalAccuracy, float cylindricalAccuracy, float magneticAccuracy)
{
	int i;
	if (pHero == 0) pHero = GB_GetLocalHeroFromSlot(0);
	for (i = 0; i < 0x80; i++) {
		if (WPN_velOrientationCache[i].pParent == 0) {
			vec4 pos;
			if (pPos) pos = *pPos;
			else pos = pParent->pos;
			WPN_VelOrientationCache *c = &WPN_velOrientationCache[i];
			c->pParent = pParent;
			c->sphericalAccuracy = sphericalAccuracy;
			c->cylindricalAccuracy = cylindricalAccuracy;
			c->magneticAccuracy = magneticAccuracy;
			if (g_gameType == 0 && pHero->ground.magnetic) c->curGravity = pHero->pMoby->rMtx.m_v2;
			else c->curGravity.v = MB_FindGravity(pos, 1);
			return i;
		}
	}
	return -1;
}

GAME_SECTION(WPN_RemoveVelOrientExternal) void WPN_RemoveVelOrientExternal(int index)
{
	if (index < 0) return;
	WPN_VelOrientationCache *c = &WPN_velOrientationCache[index];
	c->pParent = 0;
}

void WPN_VelOrientExternal(int index, vec4 &vel, vec4 *pos, Hero *pHero) __asm__("WPN_VelOrientExternal");

/* Not byte-exact yet: 71 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(WPN_VelOrientExternal) void WPN_VelOrientExternal(int index, vec4 &vel, vec4 *pos, Hero *pHero)
{
	WPN_VelOrientationCache *pVOC;
	s128 refPos;
	float accuracy;
	s128 lenSq[1];
	s128 tmp[1];
	if (pHero == 0) pHero = GB_GetLocalHeroFromSlot(0);
	if (index < 0) return;
	if (g_gameType == 1) return;
	if (SphericalWorld == 0) {
		if (SphericalCageMatch == 0 && pHero->ground.magnetic == 0) return;
	} else if (pHero->fps.active > 0) {
		return;
	}
	pVOC = &WPN_velOrientationCache[index];
	if (pos) {
		refPos = pos->v;
	} else {
		if (pVOC->pParent == 0) return;
		refPos = pVOC->pParent->pos.v;
	}
	accuracy = 1.0f;
	if (g_gameType == 0) {
		if (pHero->ground.magnetic) {
			if (SphericalCageMatch) accuracy = pVOC->cylindricalAccuracy;
			else accuracy = pVOC->magneticAccuracy;
		} else if (SphericalCageMatch) {
			accuracy = pVOC->cylindricalAccuracy;
		}
		if (SphericalWorld) accuracy = pVOC->sphericalAccuracy;
	}
	{
		register s128 old __asm__("vf9") = pVOC->curGravity.v;
		register s128 g __asm__("vf6");
		register s128 one __asm__("vf5");
		register s128 m __asm__("vf1");
		register s128 s2a __asm__("vf4");
		register s128 s2b __asm__("vf7");
		register s128 v __asm__("vf2");
		register s128 z0 __asm__("vf8");
		register s128 q __asm__("vf3");
		register s128 sc __asm__("vf5");
		s128 acc;
		float angle;
		if (g_gameType == 0 && pHero->ground.magnetic && !SphericalCageMatch) {
			pVOC->curGravity = pHero->pMoby->rMtx.m_v2;
		} else {
			tmp[0] = old;
			pVOC->curGravity.v = MB_FindGravity(*(vec4 *)&refPos, 1);
			old = tmp[0];
		}
		g = pVOC->curGravity.v;
		one = vecOneFree();
		VU0_ASM("vmul.xyzw %0, %1, %2" : "=j"(m) : "j"(old), "j"(g));
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=j"(acc) : "j"(g), "j"(old));
		VU0_ASM("vadday.x ACC, %1, %1y" : "+j"(acc) : "j"(m));
		VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(m), "j"(acc));
		angle = -vecLowFloat(one);
		s2a = vecFromBitsFree(0x3fb504f3);
		v = vel.v;
		lenSq[0] = one;
		angle = angle * 0.5f;
		s2b = vecFromBits(0x3fb504f3);
		VU0_OP("vsub.xyzw %0, vf0, vf0" : "=j"(z0));
		VU0_OP("vsub.xyzw %0, vf0, vf0" : "=j"(q));
		angle = angle * accuracy * 0.5f;
		sc = vecFromBits(vecSinCos(vecFromBits(vecFromFloatFree(angle))));
		VU0_ASM("vopmsub.xyz %0, %0, %1" : "+j"(old) : "j"(g), "j"(acc));
		VU0_ASM("vmulx.xyz %0, %1, %2x" : "=j"(m) : "j"(old), "j"(sc));
		VU0_ASM("vsuby.w %0, %1, %2y" : "+j"(m) : "j"(z0), "j"(sc));
		VU0_ASM("vmulx.xyzw %0, %1, %0x" : "+j"(s2a) : "j"(m));
		VU0_ASM("vsub.xyzw %0, %0, %1" : "+j"(q) : "j"(m));
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=j"(acc) : "j"(s2a), "j"(v));
		VU0_ASM("vmulx.xyzw %0, %0, %1x" : "+j"(q) : "j"(s2b));
		VU0_ASM("vmsubaw.xyz ACC, %1, %2w" : "+j"(acc) : "j"(v), "j"(s2a));
		VU0_ASM("vopmsub.xyz %0, %1, %2" : "=j"(m) : "j"(v), "j"(s2a), "j"(acc));
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=j"(acc) : "j"(s2a), "j"(m));
		VU0_ASM("vmaddaw.xyz ACC, %1, vf0w" : "+j"(acc) : "j"(v));
		VU0_ASM("vopmsub.xyz %0, %1, %2" : "=j"(v) : "j"(m), "j"(s2a), "j"(acc));
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=j"(acc) : "j"(q), "j"(v));
		vel.v = v;
		VU0_ASM("vmaddaw.xyz ACC, %1, %2w" : "+j"(acc) : "j"(v), "j"(q));
		VU0_ASM("vopmsub.xyz %0, %1, %2" : "=j"(m) : "j"(v), "j"(q), "j"(acc));
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=j"(acc) : "j"(q), "j"(m));
		VU0_ASM("vmaddaw.xyz ACC, %1, vf0w" : "+j"(acc) : "j"(v));
		VU0_ASM("vopmsub.xyz %0, %1, %2" : "=j"(v) : "j"(m), "j"(q), "j"(acc));
		vel.v = v;
	}
}

JUNK_ASM(func_004EAAD8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(WPN_KillAllSoundsForPendingScene) void WPN_KillAllSoundsForPendingScene(Hero *pHero)
{
	if (pHero == 0) pHero = GB_GetLocalHeroFromSlot(0);
	if (pHero->HandGadgetID() == 5 && gameMode == 8) {
		Camera_SetFov(0, 1.1100293f, 0, 3, 0.005f, 0.2f, 0.0f);
		SetTfragDistsByFOV(1);
	}
}

JUNK_ASM(func_004EAB68,
	"\tsw $2, 0x0($28)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tsw $0, 0x0($28)\n"
	"\tnop\n");

GAME_SECTION(WPN_SetUpgradeGadgetMode) void WPN_SetUpgradeGadgetMode(int gadget, int mode)
{
	if (upgradeScreen.countdown == 0) {
		if (_WPN_umv.weaponId != gadget || _WPN_umv.curLevel != mode) {
			_WPN_umv.weaponId = gadget;
			_WPN_umv.curLevel = mode;
			upgradeScreen.countdown = 0x2d;
		}
	}
}

GAME_SECTION(WPN_UpgradeModeInit) void WPN_UpgradeModeInit(Hero *pHero)
{
	int rootID;
	int mobyClass;
	int nextLevel;

	if (pHero == 0) pHero = GB_GetLocalHeroFromSlot(0);
	_WPN_umv.heroPos = pHero->pos;
	_WPN_umv.heroRot = *(vec4 *)&pHero->rot;
	_WPN_umv.camSavedPos = Camera.pos;
	_WPN_umv.camSaveduMtx = Camera.uMtx;
	*(vec4 *)&_WPN_umv.camSavedRot = Camera.rot;
	_WPN_umv.savedFadeVolumes[0] = gFadeVolumes[0];
	_WPN_umv.savedFadeVolumes[1] = gFadeVolumes[1];
	_WPN_umv.savedScreenFade = ScreenFade[0];
	_WPN_umv.doZoom = 0;
	snd_PauseAllSoundsInGroup(0xcd);
	music_Pause(0);
	snd_FlushSoundCommands();
	if (!music_StreamActive(g_stream_handle)) {
		g_stream_handle = StreamSys.Queue(0x50, 4, 0, 0);
		WPN_UPGRADE_SOUND_QUEUED = 1;
		WPN_UPGRADE_SOUND_FAILSAFE_TIMER = 0;
	}
	_WPN_umv.blackOverlayAlpha = 0;
	_WPN_umv.state = 0;
	_WPN_umv.transTimer = _WPN_UPGRADE_MODE_TRANS_TIMER;
	_WPN_umv.transTimerInv = 1.0f / (float)_WPN_UPGRADE_MODE_TRANS_TIMER;
	_WPN_umv.updateHero = 0;
	_WPN_umv.updateCamera = 0;
	_WPN_umv.scanTimer = 0x84;
	_WPN_umv.bGlowUp = 1;
	_WPN_umv.fStep[0] = 0.0f;
	_WPN_umv.fStep[1] = 0.0f;
	_WPN_umv.glowTimer = 0;
	_WPN_umv.drawEnv = 1;
	rootID = _WPN_umv.weaponId;
	mobyClass = GadgetBox::GetGadgetDef(rootID, 0).mobyClass;
	nextLevel = _WPN_umv.curLevel + 1;
	for (int i = 0; i < 4; i++) _WPN_umv.pGadget[i] = 0;
	_WPN_umv.pGadget[0] = WPN_CreateMoby(mobyClass, -1, _WPN_umv.pReserveMoby[0]);
	if (rootID == 2) _WPN_umv.pGadget[1] = WPN_CreateMoby(mobyClass, -1, _WPN_umv.pReserveMoby[1]);
	_WPN_umv.pGadget[2] = WPN_CreateMoby(mobyClass, -1, _WPN_umv.pReserveMoby[2]);
	_WPN_umv.pGadget[3] = WPN_CreateMoby(0x2715, -1, _WPN_umv.pReserveMoby[3]);
	_WPN_umv.pGadget[3]->scale = 0.01f;
	for (int i = 0; i < 4; i++) {
		if (_WPN_umv.pGadget[i] && _WPN_umv.pGadget[i]->state != 0xfe && _WPN_umv.pGadget[i]->state != 0xfd) {
			_WPN_umv.pGadget[i]->modeBits |= 0x41;
			BangelizeWeapons(_WPN_umv.pGadget[i], rootID, nextLevel);
		}
	}
	_WPN_umv.aligned = 1;
}

GAME_SECTION(WPN_UpgradeModeUnInit) void WPN_UpgradeModeUnInit()
{
	snd_ContinueAllSoundsInGroup(0xcd);
	music_Unpause();
	snd_FlushSoundCommands();
	if (g_gameType != 1) {
		if (HelpDataMessages[0x680].timesUsed == 0) Help_QueueMessage(0x2fab, 0x680, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
		else if (HelpDataMessages[0x681].timesUsed == 0) Help_QueueMessage(0x2fac, 0x681, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
	}
	_WPN_umv.weaponId = -1;
	_WPN_umv.curLevel = -1;
}

GAME_SECTION(WPN_SetOClass) void WPN_SetOClass(moby *pMoby, int oClass)
{
	void *pVar = pMoby->pVar;
	InitMobyInstance(pMoby, oClass, false);
	pMoby->pVar = pVar;
	FastMemSet(pVar, 0, 0x80);
	if ((pMoby->modeBits & 4) == 0) PostUpdateMoby(pMoby);
}

void MB_snapAnim(MobyInstance *, int, float) __asm__("MB_snapAnim");
void FastMulQuatsTo(vec4 &ret, vec4 &a, vec4 &b) __asm__("FastMulQuats");
extern float WPN_Profiles_Main[][4] __asm__("WPN_Profiles_Main");

/* (x, y, z, w) built from word bits in GPRs, as the inlined vec4 constructor does. */
static inline s128 wpnVecBits(int x, int y, int z, int w)
{
	return wordsJoinLowFree(wordsMergeLowFree(w, z), wordsMergeLowFree(y, x));
}

/* p = normalize(p) in memory; tmp[0] receives the squared length, tmp[1] the zero vector when the length is zero. */
static inline void wpnNormalize(vec4 *p, s128 v, s128 one, s128 *tmp)
{
	s128 prod;
	s128 sum;
	register s64 len __asm__("$2");
	VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(prod) : "j"(v));
	p->v = v;
	accSum2(prod);
	VU0_ASM("vmaddz.x %0, %1, %0z" : "+j"(prod) : "j"(one));
	sum = prod;
	len = vecBits(sum);
	tmp[0] = sum;
	qInvSqrt(sum);
	if (len) {
		qWait();
		v = p->v;
		v = qScale3Free(v);
		p->v = v;
	} else {
		v = vecZero3Free();
		p->v = v;
		tmp[1] = v;
	}
}

/* Not byte-exact yet: 171 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(WPN_CreateMoby) moby *WPN_CreateMoby(int oClass, int anim, MobyInstance *altMoby)
{
	s128 tmp[2];
	vec4 qA;
	vec4 qB;
	vec4 ret;
	vec4 n1;
	vec4 n2;
	vec4 xAxis;
	vec4 zAxis;
	mtx3 *pMtx;
	if (altMoby == 0) altMoby = _WPN_umv.pReserveMoby[0];
	pMtx = &altMoby->rMtx;
	WPN_SetOClass(altMoby, oClass);
	altMoby->modeBits &= 0xffbc;
	altMoby->updateDist = 0xff;
	altMoby->drawDist = 0x20;
	altMoby->drawn = 1;
	{
		register s128 sc1 __asm__("vf6");
		register s128 sc2 __asm__("vf4");
		register s128 z __asm__("vf5");
		register s128 y __asm__("vf2");
		register s128 a __asm__("vf1");
		register s128 b __asm__("vf3");
		register s128 x __asm__("vf2");
		float scale;
		sc1 = vecFromBits(vecSinCos(vecFromBits(vecFromFloatFree(-1.0035644f))));
		scale = WPN_Profiles_Main[_WPN_umv.weaponId][0];
		z = vecFromBitsFree(wpnVecBits(0, 0, 0x3f800000, 0));
		scale = altMoby->scale * scale;
		sc2 = vecFromBits(vecSinCos(vecFromBits(vecFromFloatFree(-0.17453292f))));
		y = vecFromBitsFree(wpnVecBits(0, 0x3f800000, 0, 0));
		altMoby->pos.v = wpnVecBits(0x40a00000, 0x40a00000, 0x44610000, 0x3f800000);
		VU0_ASM("vmulx.xyz %0, %1, %2x" : "=j"(a) : "j"(y), "j"(sc2));
		VU0_ASM("vmulx.xyz %0, %1, %2x" : "=j"(b) : "j"(z), "j"(sc1));
		VU0_ASM("vsub.xyzw %0, vf0, vf0" : "=j"(y));
		pMtx->m_v0.v = z;
		VU0_ASM("vsuby.w %0, %1, %2y" : "+j"(a) : "j"(y), "j"(sc2));
		VU0_ASM("vsuby.w %0, %1, %2y" : "+j"(b) : "j"(y), "j"(sc1));
		altMoby->modeBits |= 0x100;
		x = vecFromBitsFree(wpnVecBits(0x3f800000, 0, 0, 0));
		*(s128 *)&altMoby->rot = 0;
		altMoby->scale = scale;
		qA.v = a;
		qB.v = b;
		xAxis.v = x;
		zAxis.v = z;
	}
	FastMulQuatsTo(ret, qA, qB);
	{
		register s128 q __asm__("vf1");
		register s128 x __asm__("vf2");
		register s128 z __asm__("vf5");
		register s128 s2 __asm__("vf3");
		register s128 one __asm__("vf4");
		register s128 one2 __asm__("vf6");
		register s128 t __asm__("vf3");
		register s128 v __asm__("vf2");
		s128 acc;
		q = ret.v;
		x = xAxis.v;
		s2 = vecFromBitsFree(0x3fb504f3);
		z = zAxis.v;
		VU0_ASM("vmulx.xyzw %0, %0, %1x" : "+j"(q) : "j"(s2));
		one = vecOne();
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=j"(acc) : "j"(q), "j"(x));
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(one2) : "j"(one));
		VU0_ASM("vmsubaw.xyz ACC, %1, %2w" : "+j"(acc) : "j"(x), "j"(q));
		VU0_ASM("vopmsub.xyz %0, %1, %2" : "=j"(t) : "j"(x), "j"(q), "j"(acc));
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=j"(acc) : "j"(q), "j"(t));
		VU0_ASM("vmaddaw.xyz ACC, %1, vf0w" : "+j"(acc) : "j"(x));
		VU0_ASM("vopmsub.xyz %0, %1, %2" : "=j"(v) : "j"(t), "j"(q), "j"(acc));
		pMtx->m_v1.v = v;
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=j"(acc) : "j"(z), "j"(v));
		VU0_ASM("vopmsub.xyz %0, %0, %1" : "+j"(v) : "j"(z), "j"(acc));
		wpnNormalize(&n1, v, one, tmp);
		pMtx->m_v2 = n1;
		{
			register s128 r2 __asm__("vf3") = pMtx->m_v2.v;
			register s128 r1 __asm__("vf1") = pMtx->m_v1.v;
			VU0_ASM("vopmula.xyz ACC, %1, %2" : "=j"(acc) : "j"(r2), "j"(r1));
			VU0_ASM("vopmsub.xyz %0, %0, %1" : "+j"(r1) : "j"(r2), "j"(acc));
			wpnNormalize(&n2, r1, one2, tmp);
		}
		pMtx->m_v0 = n2;
	}
	if (anim >= 0) {
		MB_snapAnim(altMoby, anim, 0.0f);
	} else if (altMoby->pClass && *(unsigned char *)((char *)altMoby->pClass + 0xc) >= 2) {
		MB_snapAnim(altMoby, 1, 0.0f);
	}
	if (altMoby->modeBits & 4) return altMoby;
	PostUpdateMoby(altMoby);
	return altMoby;
}

GAME_SECTION(WPN_DeleteMoby) void WPN_DeleteMoby(moby *altMoby)
{
	int iNumReserve = 4;
	if (altMoby) iNumReserve = 1;
	if (iNumReserve) {
		int i = iNumReserve;
		WPN_UpgradeModeVars *umv = &_WPN_umv;
		moby **pp = umv->pReserveMoby;
		do {
			moby *pMoby = altMoby;
			if (!pMoby) pMoby = *pp;
			WPN_SetOClass(pMoby, 0x3ef);
			pp++;
			{
				register s128 _xy __asm__("$3");
				register s128 _zw __asm__("$2");
				s128 five;
				register int _tmp2 __asm__("$5") = luiBits(0x40a0);
				register int _tmp1 __asm__("$4") = luiBits(0x40a0);
				MMI_OP("pextlw %0, %1, %2" : "=r"(_xy) : "r"(_tmp2), "r"(_tmp1));
				register int _tmp4 __asm__("$7") = zeroBits();
				register int _tmp3 __asm__("$6") = luiBits(0x40a0);
				MMI_ASM("pextlw %0, %1, %2" : "=r"(_zw) : "r"(_tmp4), "r"(_tmp3));
				MMI_OP("pcpyld %0, %1, %2" : "=r"(five) : "r"(_zw), "r"(_xy));
				i--;
				register unsigned short mb __asm__("$8") = pMoby->modeBits;
				pMoby->modeBits = mb | 0x43;
				pMoby->pos.v = vecCopyXyzFree(pMoby->pos.v, five);
			}
			pMoby->collData = 0;
			pMoby->updateDist = 0xff;
		} while (i);
	}
}

int _WPN_UPGRADE_MODE_OLD_DISP_TIMER __asm__("_WPN_UPGRADE_MODE_OLD_DISP_TIMER") GAME_GP_DATA = 25;
int _WPN_UPGRADE_MODE_PART_SPLASH __asm__("_WPN_UPGRADE_MODE_PART_SPLASH") GAME_GP_DATA = 40;
int _WPN_UPGRADE_MODE_XFORM __asm__("_WPN_UPGRADE_MODE_XFORM") GAME_GP_DATA = 160;
void SetupGifPaging(int) __asm__("SetupGifPaging");
void DoGifPaging() __asm__("DoGifPaging");
float GetGadgetDamageDirectly(int, int, int, int) __asm__("GetGadgetDamageDirectly");
int GetGadgetPowerDirectly(int, int) __asm__("GetGadgetPowerDirectly");
int FastDecTimerS(short &) __asm__("FastDecTimer___dupe2");
extern void *pRegistered_PostDraws __asm__("pRegistered_PostDraws");
extern void *pRegistered_FontDraws __asm__("pRegistered_FontDraws");
extern void *pRegistered_ScreenEffectDraws __asm__("pRegistered_ScreenEffectDraws");
void RegisterDrawFunction(void *&, void (*)(moby *), MobyInstance *) __asm__("RegisterDrawFunction");
void WPN_PostFX_Showcase(moby *pMoby) __asm__("WPN_PostFX_Showcase");
void WPN_PostFX_Screen(moby *pMoby) __asm__("WPN_PostFX_Screen");
void WPN_FontScrollDraw(moby *) __asm__("WPN_FontScroll");
void WPN_drawIconDraw(moby *) __asm__("WPN_drawIcon");
void WPN_UpgradeDrawFxDraw(moby *) __asm__("WPN_UpgradeDrawFx");
void WPN_ShowcaseGadgets() __asm__("WPN_ShowcaseGadgets");
float FastSin(float) __asm__("FastSin");
float FastCos(float) __asm__("FastCos");
s128 Lerp(s128, s128, float) __asm__("Lerp___dupe3");
void UpdateViewContext() __asm__("UpdateViewContext");
extern CAMERA CameraState __asm__("D_229A80");
extern ViewContext VC __asm__("VC");
extern int g_SandStormFlag __asm__("D_2209DC");
extern int ScreenMobyLodDistClamp __asm__("ScreenMobyLodDistClamp");
extern int pendingScreenMode __asm__("pendingScreenMode");
extern int prevScreenMode __asm__("prevScreenMode");
int mode_requestChange(int, int, int, int, char *) __asm__("mode_requestChange");
void SetBackgroundColor(int r, int g, int b) __asm__("SetBackgroundColor");

void WPN_UpgradeModeUpdate(Hero *pHero) __asm__("WPN_UpgradeModeUpdate");

/* Interpolate from the hero toward the saved camera using the transition timer. */
static inline void wpnUpgradeZoom(Hero *pHero)
{
	s128 target;
	register s128 saved __asm__("$16");
	vec4 *dst;
	float scaled, angle;
	s128 cg = vecLoadFree(pHero->cg.v);
	register float pz __asm__("$f1") = ((vec4f *)&pHero->pos)->z;
	float theta = (float)_WPN_umv.transTimer;
	float interval = (float)_WPN_UPGRADE_MODE_TRANS_TIMER;
	float pi = 3.1415927f;
	{

		saved = vecLoadGpr(_WPN_umv.camSavedPos.v);
		register s128 cgBits __asm__("$3") = vecToGprFree(cg);
		dst = &Camera.pos;
		register s128 zval __asm__("$2");
		MMI_ASM("pextuw %0,$0,%1" : "=r"(zval) : "r"(cgBits));
		register float cz __asm__("$f0");
		cz = vecLowFloatOrdered(zval);
		scaled = theta * pi;
		float dzf = cz - pz;
		angle = scaled / interval;
		register s32 raw __asm__("$3");
		FLOAT_BITS_ORDERED(raw, dzf);
		register long bits __asm__("$2") = raw;
		register s128 dz __asm__("vf2");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(dz) : "r"(bits));
		target = vecAddZFree(cg, dz);
	}

	dst->v = Lerp(target, saved, (1.0f - FastCos(angle)) * 0.5f);
}

static inline bool music_StreamReady(unsigned int handle)
{
	int state;
	bool ready = false;
	if (StreamSys.GetState(handle, &state) != 0 && state == 4)
		ready = true;
	return ready;
}

/* Advance the upgrade showcase and restore the saved camera and screen state on exit. */
/* Not byte-exact yet: 12 instruction words differ from retail. */
GAME_SECTION(WPN_UpgradeModeUpdate) void WPN_UpgradeModeUpdate(Hero *arg)
{
	register Hero *pHero __asm__("$19");
	int rootID;
	int curLevel;
	int nextLevel;

	SetupGifPaging(0);
	if (!arg)
		pHero = (Hero *)GB_GetLocalHeroFromSlot(0);
	else
		pHero = arg;
	rootID = _WPN_umv.weaponId;
	curLevel = _WPN_umv.curLevel;
	nextLevel = curLevel + 1;
	WPN_pwrstart = (int)(GetGadgetDamageDirectly(rootID, curLevel, 0, 1) * 100.0f);
	WPN_pwrend = (int)(GetGadgetDamageDirectly(rootID, nextLevel, 0, 1) * 100.0f);
	WPN_pwrstart = GetGadgetPowerDirectly(rootID, curLevel);
	WPN_pwrend = GetGadgetPowerDirectly(rootID, nextLevel);
	if (_WPN_umv.pGadget[0] && _WPN_umv.pGadget[0]->state != 0xfe && _WPN_umv.pGadget[0]->state != 0xfd &&
		_WPN_umv.state > 0) {
		if (_WPN_umv.bGlowUp) {
			_WPN_umv.glowTimer++;
		} else if (FastDecTimerS(_WPN_umv.glowTimer)) {
			_WPN_umv.bGlowUp = 1;
		}
		if (_WPN_umv.glowTimer >= 20)
			_WPN_umv.bGlowUp = 0;
		_WPN_umv.fStep[1] = (float)_WPN_umv.glowTimer / 20.0f;
		if (FastDecTimerS(_WPN_umv.scanTimer) == 0) {
			upgradeScreen.drawOverlay = 0;
			_WPN_umv.fStep[0] = (float)_WPN_umv.scanTimer / 132.0f;
			RegisterDrawFunction(pRegistered_PostDraws, WPN_PostFX_Showcase, _WPN_umv.pGadget[0]);
		} else {
			upgradeScreen.drawOverlay = 1;
			RegisterDrawFunction(pRegistered_PostDraws, WPN_PostFX_Screen, _WPN_umv.pGadget[0]);
		}
		RegisterDrawFunction(pRegistered_FontDraws, WPN_FontScrollDraw, 0);
		if (nextLevel < 10)
			RegisterDrawFunction(pRegistered_PostDraws, WPN_drawIconDraw, 0);
	}
	switch (_WPN_umv.state) {
	case 0:
		if (FastDecTimerS(_WPN_umv.transTimer) && (!WPN_UPGRADE_SOUND_QUEUED || music_StreamReady(g_stream_handle) ||
												   WPN_UPGRADE_SOUND_FAILSAFE_TIMER++ >= 19)) {
			if (music_StreamReady(g_stream_handle) && WPN_UPGRADE_SOUND_QUEUED) {
				StreamSys.Start(g_stream_handle);
				WPN_UPGRADE_SOUND_QUEUED = 0;
			}
			{
				register s128 _xy __asm__("$3");
				register s128 _zw __asm__("$2");
				register int _tmp2 __asm__("$5") = luiBits(0x41c8);
				register int _tmp1 __asm__("$2") = luiBits(0x41c8);
				MMI_OP("pextlw %0, %1, %2" : "=r"(_xy) : "r"(_tmp2), "r"(_tmp1));
				register float period __asm__("$f0") = (float)_WPN_UPGRADE_MODE_OLD_DISP_TIMER;
				register int _tmp4 __asm__("$6") = zeroBits();
				register int _tmp3 __asm__("$5") = luiBits(0x4461);
				MMI_OP("pextlw %0, %1, %2" : "=r"(_zw) : "r"(_tmp4), "r"(_tmp3));
				register float inv __asm__("$f1") = 1.0f / period;
				register RenderCameraView *pView __asm__("$4") = (RenderCameraView *)&CameraState.pos;
				register s128 bits __asm__("$2") = wordsJoinLowFree(_zw, _xy);
				register s128 v __asm__("vf5");
				register s128 p __asm__("vf1");
				register s128 r2 __asm__("vf4");
				register s128 r1 __asm__("vf3");
				register s128 r0 __asm__("vf2");
				register u32 tm __asm__("$6") = *(volatile u16 *)&_WPN_UPGRADE_MODE_OLD_DISP_TIMER;
				float zero = 0.0f;
				VU0_OP("lqc2 %0, %1" : "=j"(p) : "m"(pView->pos.v));
				VU0_OP("qmtc2.ni %1, %0" : "=j"(v) : "r"(bits));
				VU0_OP("vmr32.xyzw %0, vf0" : "=j"(r2));
				_WPN_umv.state = 1;
				VU0_OP("vmr32.xyzw %0, %1" : "=j"(r1) : "j"(r2));
				register int weather __asm__("$5") = g_SandStormFlag;
				_WPN_umv.weatherSavedState = weather;
				VU0_OP("vmr32.xyzw %0, %1" : "=j"(r0) : "j"(r1));
				VU0_ASM("vmove.xyz %0, %1" : "+j"(p) : "j"(v));
				VU0_OP("sqc2 %1,%0" : "=m"(pView->uMtx.m_v0.v) : "j"(r0));
				vecStore(pView->pos.v, p);
				register CAMERA *base __asm__("$3") = &CameraState;
				base->rot.x = zero;
				*(volatile __typeof__(ScreenFade[0]) *)&ScreenFade[0] = zero;
				*(volatile __typeof__(_WPN_umv.transTimer) *)&_WPN_umv.transTimer = tm;
				_WPN_umv.transTimerInv = inv;
				WPN_UPGRADE_SOUND_FAILSAFE_TIMER = 0;
				g_SandStormFlag = 0;
				vecStore(pView->uMtx.m_v2.v, r2);
				vecStore(pView->uMtx.m_v1.v, r1);
				base->rot.y = zero;
				base->rot.z = zero;
			}
			_WPN_umv.drawEnv = 0;
			{
				float fov = 0.55501467f;
				VC.xratio = FastSin(fov) / FastCos(fov);
			}
			UpdateViewContext();
			for (int i = 0; i < 4; i++) {
				if (_WPN_umv.pGadget[i] && _WPN_umv.pGadget[i]->state != 0xfe && _WPN_umv.pGadget[i]->state != 0xfd)
					_WPN_umv.pGadget[i]->modeBits &= ~0x41;
			}
			break;
		}
		if (_WPN_umv.doZoom)
			wpnUpgradeZoom(pHero);
		RegisterDrawFunction(pRegistered_ScreenEffectDraws, WPN_UpgradeDrawFxDraw, 0);
		break;
	case 1:
		WPN_ShowcaseGadgets();
		if (FastDecTimerS(_WPN_umv.transTimer)) {
			_WPN_umv.blackOverlayAlpha = 0;
			_WPN_umv.state = 2;
			_WPN_umv.transTimer = _WPN_UPGRADE_MODE_PART_SPLASH;
			_WPN_umv.rot = 0;
			_WPN_umv.transTimerInv = 1.0f / (float)_WPN_UPGRADE_MODE_PART_SPLASH;
			break;
		}
		RegisterDrawFunction(pRegistered_ScreenEffectDraws, WPN_UpgradeDrawFxDraw, 0);
		break;
	case 2:
		WPN_ShowcaseGadgets();
		if (FastDecTimerS(_WPN_umv.transTimer)) {
			_WPN_umv.transTimer = 2;
			_WPN_umv.transTimerInv = 0.5f;
			_WPN_umv.state = 3;
		}
		break;
	case 3:
		WPN_ShowcaseGadgets();
		if (FastDecTimerS(_WPN_umv.transTimer)) {
			_WPN_umv.transTimer = 12;
			_WPN_umv.transTimerInv = 1.0f / 12.0f;
			_WPN_umv.state = 4;
		}
		break;
	case 4:
		WPN_ShowcaseGadgets();
		if (FastDecTimerS(_WPN_umv.transTimer)) {
			_WPN_umv.state = 5;
			_WPN_umv.transTimer = _WPN_UPGRADE_MODE_XFORM;
			_WPN_umv.transTimerInv = 1.0f / (float)_WPN_UPGRADE_MODE_XFORM;
		}
		break;
	case 5:
		WPN_ShowcaseGadgets();
		if (FastDecTimerS(_WPN_umv.transTimer)) {
			_WPN_umv.state = 6;
			_WPN_umv.transTimer = _WPN_UPGRADE_MODE_TRANS_TIMER;
			_WPN_umv.transTimerInv = 1.0f / (float)_WPN_UPGRADE_MODE_TRANS_TIMER;
		}
		break;
	case 6:
		WPN_ShowcaseGadgets();
		if (FastDecTimerS(_WPN_umv.transTimer)) {
			_WPN_umv.drawEnv = 1;
			_WPN_umv.transTimer = 0;
			_WPN_umv.transTimerInv = 1.0f / (float)_WPN_UPGRADE_MODE_TRANS_TIMER;
			for (int i = 0; i < 4; i++) {
				if (_WPN_umv.pGadget[i] && _WPN_umv.pGadget[i]->state != 0xfe && _WPN_umv.pGadget[i]->state != 0xfd) {
					WPN_DeleteMoby(_WPN_umv.pGadget[i]);
					_WPN_umv.pGadget[i] = 0;
				}
			}
			for (int i = 3; i >= 0; i--)
				_WPN_umv.pGadget[i] = 0;
			StreamSys.Stop(g_stream_handle, 0.0f);
			Camera.pos = _WPN_umv.camSavedPos;
			Camera.uMtx = _WPN_umv.camSaveduMtx;
			Camera.rot = *(vec4 *)&_WPN_umv.camSavedRot;
			ScreenFade[0] = _WPN_umv.savedScreenFade;
			gFadeVolumes[0] = _WPN_umv.savedFadeVolumes[0];
			gFadeVolumes[1] = _WPN_umv.savedFadeVolumes[1];
			g_SandStormFlag = _WPN_umv.weatherSavedState;
			Camera_SetFov(0, 1.1100293f, 0, 3, 0.005f, 0.2f, 0.0f);
			ScreenMobyLodDistClamp = 0xe0;
			SetTfragDistsByFOV(1);
			_WPN_umv.state = 7;
			break;
		}
		RegisterDrawFunction(pRegistered_ScreenEffectDraws, WPN_UpgradeDrawFxDraw, 0);
		break;
	case 7:
		for (int i = 0; i < 5; i++) {
			WPN_fonttimer[i] = 0;
			WPN_loopcount[i] = 0;
		}
		WPN_startStatus = 0;
		WPN_scrollTimer = 0;
		if (_WPN_umv.doZoom)
			wpnUpgradeZoom(pHero);
		if (_WPN_umv.transTimer++ >= _WPN_UPGRADE_MODE_TRANS_TIMER) {
			Camera.pos = _WPN_umv.camSavedPos;
			Camera.uMtx = _WPN_umv.camSaveduMtx;
			Camera.rot = *(vec4 *)&_WPN_umv.camSavedRot;
			pendingScreenMode = prevScreenMode;
			mode_requestChange(0, 2, 0, 0, 0);
			SetBackgroundColor(VC.backR, VC.backG, VC.backB);
		} else {
			RegisterDrawFunction(pRegistered_ScreenEffectDraws, WPN_UpgradeDrawFxDraw, 0);
		}
		break;
	}
	DoGifPaging();
}

void FastMemCopy(void *, const void *, int) __asm__("FastMemCopy");
float MB_randRange(float, float) __asm__("MB_randRange");
int FastTweenColor(int, int, float) __asm__("FastTweenColor");
extern int g_BloomFlag __asm__("g_BloomFlag");
extern char D_3D0030[] __asm__("D_3D0030");
void WPN_PostFX_Screen(moby *pMoby) __asm__("WPN_PostFX_Screen");

/* Fills the strip with a camera-facing quad at center, half-size scale.x along the camera's up and
   right axes. */
static inline void wpnScreenQuad(s128 center, s128 scale)
{
	FXRegStripXYZ[0].v = vecSub3(vecAdd3(center, vecScale3(Camera.uMtx.m_v1.v, scale)), vecScale3(Camera.uMtx.m_v2.v, scale));
	FXRegStripXYZ[1].v = vecAdd3(vecAdd3(center, vecScale3(Camera.uMtx.m_v1.v, scale)), vecScale3(Camera.uMtx.m_v2.v, scale));
	FXRegStripXYZ[2].v = vecSub3(vecSub3(center, vecScale3(Camera.uMtx.m_v1.v, scale)), vecScale3(Camera.uMtx.m_v2.v, scale));
	FXRegStripXYZ[3].v = vecAdd3(vecSub3(center, vecScale3(Camera.uMtx.m_v1.v, scale)), vecScale3(Camera.uMtx.m_v2.v, scale));
}

static inline void wpnStripRGBA(int rgba)
{
	FXRegStripRGBA[0] = rgba;
	FXRegStripRGBA[1] = rgba;
	FXRegStripRGBA[2] = rgba;
	FXRegStripRGBA[3] = rgba;
}

/* Screen overlay behind the upgrade showcase: darkens the view when no gadget is shown, then draws a
   dark backdrop, a scrolling bloomed haze and a fine scanline pass over it. */
/* Not byte-exact yet: 434 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(WPN_PostFX_Screen) void WPN_PostFX_Screen(moby *pMoby)
{
	s128 half = vecFromBits(0x3f000000);
	s128 one = vecFromBits(0x3f800000);
	s128 center;

	if (upgradeScreen.drawOverlay) {
		wpnScreenQuad(vecAdd3(Camera.pos.v, vecScale3(Camera.uMtx.m_v0.v, half)), one);
		FastMemCopy(FXRegStripST, D_3D0030 + 0x60, 0x20);
		wpnStripRGBA(0);
		FXReg.SetTexture(0x16);
		FXReg.SetBlendMode(1, 1, 1);
		FXReg.DrawQuad(1);
	}
	wpnScreenQuad(vecAdd3(Camera.pos.v, vecScale3(Camera.uMtx.m_v0.v, vecFromBits(0x41200000))), vecFromBits(0x40e00000));
	FastMemCopy(FXRegStripST, D_3D0030 + 0x60, 0x20);
	wpnStripRGBA(0x80000000);
	FXReg.SetTexture(0x16);
	FXReg.SetBlendMode(4, 1, 1);
	FXReg.DrawQuad(1);
	center = vecAdd3(Camera.pos.v, vecScale3(Camera.uMtx.m_v0.v, half));
	g_BloomFlag |= 1;
	wpnScreenQuad(center, one);
	FastMemCopy(FXRegStripST, D_3D0030 + 0x60, 0x20);
	FXRegStripST[0] = FXRegStripST[0] * 0.5f + (float)(worldUpdateTime % 500) / 500.0f;
	FXRegStripST[2] = FXRegStripST[2] * 0.5f + (float)(worldUpdateTime % 500) / 500.0f;
	FXRegStripST[4] = FXRegStripST[4] * 0.5f + (float)(worldUpdateTime % 500) / 500.0f;
	FXRegStripST[6] = FXRegStripST[6] * 0.5f + (float)(worldUpdateTime % 500) / 500.0f;
	FXRegStripST[1] = FXRegStripST[1] * 0.5f;
	FXRegStripST[3] = FXRegStripST[3] * 0.5f;
	FXRegStripST[5] = FXRegStripST[5] * 0.5f;
	FXRegStripST[7] = FXRegStripST[7] * 0.5f;
	wpnStripRGBA(FastTweenColor(0x25103940, 0, MB_randRange(0.3f, 0.4f)));
	FXReg.SetTexture(0x1f);
	FXReg.SetBlendMode(9, 1, 1);
	FXReg.DrawQuad(1);
	FastMemCopy(FXRegStripST, D_3D0030 + 0x60, 0x20);
	FastMemCopy(FXRegStripST, D_3D0030 + 0x60, 0x20);
	FXRegStripST[0] = FXRegStripST[0] * 40.0f;
	FXRegStripST[2] = FXRegStripST[2] * 40.0f;
	FXRegStripST[4] = FXRegStripST[4] * 40.0f;
	FXRegStripST[6] = FXRegStripST[6] * 40.0f;
	FXRegStripST[1] = FXRegStripST[1] * 40.0f;
	FXRegStripST[3] = FXRegStripST[3] * 40.0f;
	FXRegStripST[5] = FXRegStripST[5] * 40.0f;
	FXRegStripST[7] = FXRegStripST[7] * 40.0f;
	wpnStripRGBA(0x40000000);
	FXReg.SetTexture(0x1c);
	FXReg.SetBlendMode(5, 1, 1);
	FXReg.DrawQuad(1);
}

GAME_SECTION(WPN_FontTicker) int WPN_FontTicker(int index, int x, int y, u8 digit, int loops)
{
	if (WPN_loopcount[index] >= 0) {
		int g = 0x78;
		int b = 0x78;
		u8 fnc1 = '3';
		u8 fnc2 = '2';
		u8 *fn1 = &fnc1;
		u8 *fn2 = &fnc2;
		float t;

		if (*WPN_fontNumber[index] == '8') {
			fnc2 = *WPN_fontNumber[index] + 1;
			fnc1 = '0';
		} else if (*WPN_fontNumber[index] == '9') {
			fnc1 = '1';
			fnc2 = '0';
		} else {
			fnc1 = *WPN_fontNumber[index] + 2;
			fnc2 = *WPN_fontNumber[index] + 1;
		}
		t = (float)WPN_fonttimer[index] / 6.0f;
		FontPrint(x, y, (int)(t * 180.0f) << 24 | g << 16 | b << 8 | 0x78, (char *)fn1, 1, 2.0f, t * 2.0f, 0, false, 0x80000000, 0.0f, 0.0f);
		FontPrint(x, y + t * 20.0f, 0xb4 << 24 | g << 16 | b << 8 | 0x78, (char *)fn2, 1, 2.0f, 2.0f, 0, false, 0x80000000, 0.0f, 0.0f);
		FontPrint(x, (y + 20) + t * 20.0f, (int)((1.0f - t) * 180.0f) << 24 | g << 16 | b << 8 | 0x78, (char *)WPN_fontNumber[index], 1, 2.0f, (1.0f - t) * 2.0f, 0, false, 0x80000000, 0.0f, 0.0f);
		if (WPN_fonttimer[index] == 6) {
			WPN_fonttimer[index] = 0;
			if (*WPN_fontNumber[index] == '9') {
				*WPN_fontNumber[index] = '0';
				WPN_loopcount[index]++;
			} else {
				++*WPN_fontNumber[index];
			}
		} else {
			WPN_fonttimer[index] += 2;
		}
		if (WPN_loopcount[index] == loops && *WPN_fontNumber[index] == digit && WPN_fonttimer[index] == 2) {
			WPN_fonttimer[index] = 0;
			WPN_loopcount[index] = -1;
		}
	} else if (WPN_loopcount[index] == -1) {
		float t;
		int alpha;

		FontPrint(x, y + 10, (int)0xb4787878, (char *)WPN_fontNumber[index], 1, 2.0f, 2.0f, 0, false, 0x80000000, 0.0f, 0.0f);
		t = (float)WPN_fonttimer[index] / 6.0f;
		alpha = (int)(t * 120.0f + 120.0f) << 24;
		FontPrint(x + 10, y + 20, alpha | 0x782d1e, (char *)WPN_fontNumber[index], 1, 2.0f - t + 2.0f, 2.0f - t + 2.0f, 4, false, 0x80000000, 0.0f, 0.0f);
		FontPrint(x + 10, y + 20, alpha | 0x787878, (char *)WPN_fontNumber[index], 1, t * 3.0f + 2.0f, t * 3.0f + 2.0f, 4, false, 0x80000000, 0.0f, 0.0f);
		if (WPN_fonttimer[index] == 6) WPN_loopcount[index] = -2;
		WPN_fonttimer[index]++;
	} else if (WPN_loopcount[index] == -3) {
		FontPrint(x, y + 10, (int)0xb4787878, (char *)WPN_fontNumber[index], 1, 2.0f, 2.0f, 0, false, 0x80000000, 0.0f, 0.0f);
		if (WPN_fonttimer[index] == 6) WPN_loopcount[index] = 0;
		WPN_fonttimer[index]++;
	} else {
		FontPrint(x, y + 10, (int)0xb4787878, (char *)WPN_fontNumber[index], 1, 2.0f, 2.0f, 0, false, 0x80000000, 0.0f, 0.0f);
	}
	return 0;
}

GAME_SECTION(WPN_FontScroll) void WPN_FontScroll()
{
	int rootID = _WPN_umv.weaponId;
	float fX = 460.0f;
	GadgetDef *pGadgetDef = &GadgetBox::GetGadgetDef(rootID, 0);
	int curLevel = _WPN_umv.curLevel;
	char cLevelString[3];
	char start[7];
	int strLen;
	int len;

	sprintf(cLevelString, WPN_levelFormat, curLevel + 2);
	strLen = strlen(cLevelString);
	if (strLen >= 2) fX = 445.0f;
	FontPrint(fX, 110.0f, 0x78ffffff, msg_string(0x2f20), -1, 2.0f, 2.0f, 2, false, 0x80000000, 0.0f, 0.0f);
	FontPrint(500.0f, 110.0f, 0x78ffffff, cLevelString, strLen, 2.0f, 2.0f, 2, false, 0x80000000, 0.0f, 0.0f);
	FontPrint(500.0f, 90.0f, 0x784078ff, msg_string(pGadgetDef->quickSelectTag), -1, 1.4f, 1.4f, 2, false, 0x80000000, 0.0f, 0.0f);
	if (curLevel < 9) {
		ModBasicDef *pMod = &GadgetBox::GetModBasicDefDirectly(GadgetBox::GetDefaultBasicMod(rootID, curLevel + 1));
		FontPrint(420.0f, 389.0f, 0x78ffffff, msg_string(pMod->sModTag), -1, 1.4f, 1.4f, 2, false, 0x80000000, 0.0f, 0.0f);
		FontPrint(380.0f, 355.0f, 0x784078ff, msg_string(0x2558), -1, 1.4f, 1.4f, 2, false, 0x80000000, 0.0f, 0.0f);
	}
	sprintf(start, WPN_levelFormat, WPN_pwrstart);
	len = strlen(start);
	if (WPN_startStatus == 0) {
		FontPrint(170.0f, 350.0f, 0x78787878, start, len, 2.0f, 2.0f, 0, false, 0x80000000, 0.0f, 0.0f);
		if (WPN_scrollTimer == 20) {
			WPN_startStatus = 1;
			WPN_scrollTimer = 0;
		} else {
			WPN_scrollTimer++;
		}
	} else if (WPN_startStatus == 1) {
		float t = (float)WPN_scrollTimer / 30.0f;
		int alpha = (int)((1.0f - t) * 100.0f + 80.0f);
		float scaleVal = 2.0f - t * 0.5f;
		FontPrint(170.0f, t * 50.0f + 350.0f, alpha << 24 | 0x787878, start, len, scaleVal, scaleVal, 0, false, 0x80000000, 0.0f, 0.0f);
		if (WPN_scrollTimer == 30) {
			WPN_startStatus = 2;
			WPN_scrollTimer = 0;
		} else {
			WPN_scrollTimer++;
		}
	} else {
		int aOffset = 100;
		if (WPN_pwrend / 10000 > 0) {
			WPN_FontTicker(0, 0xaa, 0x154, WPN_pwrend / 10000 + '0', 5);
			aOffset += 20;
		}
		if (WPN_pwrend / 1000 > 0) {
			WPN_FontTicker(1, aOffset + 70, 0x154, WPN_pwrend % 10000 / 1000 + '0', 4);
			aOffset += 20;
		}
		if (WPN_pwrend / 100 > 0) {
			WPN_FontTicker(2, aOffset + 70, 0x154, WPN_pwrend % 1000 / 100 + '0', 3);
			aOffset += 20;
		}
		WPN_FontTicker(3, aOffset + 70, 0x154, WPN_pwrend % 100 / 10 + '0', 2);
		WPN_FontTicker(4, aOffset + 90, 0x154, WPN_pwrend % 10 + '0', 1);
		FontPrint(170.0f, 387.0f, 0x78787878, start, len, 1.5f, 1.5f, 0, false, 0x80000000, 0.0f, 0.0f);
	}
	char *pName;
	if (rootID == 8) pName = msg_string(0x34b2);
	else pName = msg_string(0x1604);
	FontPrint(85.0f, 355.0f, 0x784078ff, pName, -1, 1.3f, 1.3f, 0, false, 0x80000000, 0.0f, 0.0f);
}

GAME_SECTION(WPN_drawIcon) void WPN_drawIcon(void *pMoby)
{
	vec2 vPoints[4];
	ModBasicDef pMod;
	unsigned long iTex0;
	int index;
	pMod = GadgetBox::GetModBasicDefDirectly(GadgetBox::GetDefaultBasicMod(_WPN_umv.weaponId, _WPN_umv.curLevel + 1));
	PackQuadLTRB(vPoints, 390.0f, 345.0f, 430.0f, 385.0f);
	index = GetIconFrame(pMod.icon, 0);
	iTex0 = GetFrameTex(index);
	FXReg.SetBlendMode(2, 1, 1);
	DrawQuadTex(vPoints, 0xaaaaaaaa, iTex0);
}

GAME_SECTION(WPN_IsUpgradeMoby) int WPN_IsUpgradeMoby(void *moby)
{
	int i;
	if (!moby) return 0;
	for (i = 0; i < 4; i++) {
		if (_WPN_umv.pReserveMoby[i] == moby) return 1;
	}
	return 0;
}

JUNK_ASM(func_004ED7F0,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

void WPN_ShowcaseGadgetRaw(moby *pMoby, s128 vOffset) __asm__("WPN_ShowcaseGadget");

/* v.xyz normalized, or zeroed when v has no length. */
static inline s128 wsgNormalize(s128 v, s128 one)
{
	s128 sq;
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %2, %0z" : "=&j"(sq) : "j"(v), "j"(one));
	qInvSqrt(sq);
	if (vecBits(sq)) {
		qWait();
		v = qScale3Free(v);
	} else {
		v = vecZero3Free();
	}
	return v;
}

/* a x b. */
static inline s128 wsgCross(s128 a, s128 b)
{
	s128 r;
	VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(r) : "j"(a), "j"(b));
	return r;
}

/* Spins a showcased gadget slowly about z and holds it in front of the camera, shifted by vOffset. */
/* Not byte-exact yet: 145 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(WPN_ShowcaseGadget) void WPN_ShowcaseGadgetRaw(moby *pMoby, s128 vOffset)
{
	s128 one;
	s128 camOfs;
	s128 axis;
	s128 q;
	s128 sc;
	s128 zero;
	s128 t;
	s128 row1;
	s128 row2;
	s128 target;

	if (!pMoby || pMoby->state == 0xfe || pMoby->state == 0xfd)
		return;
	if (pMoby->oClass == 0x24f2)
		camOfs = vecScale3(Camera.uMtx.m_v0.v, vecFromBits(floatBits(2.5f)));
	else
		camOfs = vecScale3(Camera.uMtx.m_v0.v, vecFromBits(floatBits(3.0f)));
	axis = wordsJoinLow(wordsMergeLowNew(0, 0x3f800000), wordsMergeLowNew(0, 0));
	VU0_OP("vsub.xyzw %0, vf0, vf0" : "=j"(zero));
	sc = vecSinCos(vecFromBits(floatBits(0.013962634f)));
	q = axis;
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(q) : "j"(sc));
	VU0_OP("vsuby.w %0, %1, %2y" : "+j"(q) : "j"(zero), "j"(sc));
	VU0_OP("vmulx.xyzw %0, %0, %1x" : "+j"(q) : "j"(vecFromBitsFree(0x3fb504f3)));
	row1 = pMoby->rMtx.m_v1.v;
	VU0_OP("vopmula.xyz ACC, %1, %2\n\tvmsubaw.xyz ACC, %2, %1w\n\tvopmsub.xyz %0, %2, %1" : "=&j"(t) : "j"(q), "j"(row1));
	VU0_OP("vopmula.xyz ACC, %1, %2\n\tvmaddaw.xyz ACC, %0, vf0w\n\tvopmsub.xyz %0, %2, %1" : "+j"(row1) : "j"(q), "j"(t));
	one = vecOneFree();
	target = vecAdd3(vecAdd3(Camera.pos.v, camOfs), vOffset);
	target = vecAdd3(target, vecScale3(pMoby->rMtx.m_v0.v, vecFromBits(floatBits(WPN_Profiles_Main[_WPN_umv.weaponId][1]))));
	pMoby->rMtx.m_v1.v = row1;
	row2 = wsgNormalize(wsgCross(axis, row1), one);
	pMoby->rMtx.m_v2.v = row2;
	pMoby->rMtx.m_v0.v = wsgNormalize(wsgCross(pMoby->rMtx.m_v1.v, pMoby->rMtx.m_v2.v), one);
	target = vecSub3(target, vecScale3(*(s128 *)&pMoby->bSphere, vecFromBits(floatBits(0.0009765625f))));
	pMoby->pos.v = vecAdd3(pMoby->pos.v, target);
	PostUpdateMoby(pMoby);
}

extern float WPN_Profiles_Side[][3] __asm__("WPN_Profiles_Side");
void WPN_Showcase_Side(moby *pMoby) __asm__("WPN_Showcase_Side");
/* Not byte-exact yet: 65 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(WPN_Showcase_Side) void WPN_Showcase_Side(moby *pMoby)
{
	mtx3 *cm;
	if (!pMoby || pMoby->state == 0xfe || pMoby->state == 0xfd) return;
	int rootID = _WPN_umv.weaponId;
	cm = &Camera.uMtx;
	float *prof = WPN_Profiles_Side[rootID];
	{
		register s128 s __asm__("vf2");
		{
			register long c __asm__("$6") = 0x40400000; /* 3.0f */
			VU0_OP("qmtc2.ni %1, %0" : "=j"(s) : "r"(c));
		}
		register s128 s2 __asm__("vf3");
		{
			register long c __asm__("$8") = 0x3f333333; /* 0.7f */
			VU0_OP("qmtc2.ni %1, %0" : "=j"(s2) : "r"(c));
		}
		pMoby->scale = WPN_Profiles_Side[rootID][0] * 0.07f;
		register s128 fwd __asm__("vf4") = cm->m_v0.v;
		register s128 off __asm__("vf1");
		VU0_OP("vmove.xyzw %0, %1" : "=j"(off) : "j"(fwd));
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(off) : "j"(s));
		register s128 pos __asm__("vf2") = ((vec4 *)cm)[-2].v;
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(fwd) : "j"(s2));
		pos = vecAdd3Free(pos, off);
		register s128 side __asm__("vf3") = cm->m_v1.v;
		register long zero __asm__("$0");
		register s32 raw1 __asm__("$3");
		raw1 = floatBits(prof[1] + -1.1f);
		register long bits1 __asm__("$2") = raw1 + zero;
		register s128 t1 __asm__("vf1");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(t1) : "e"(bits1));
		pos = vecSub3Free(pos, fwd);
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(side) : "j"(t1));
		pos = vecSub3Free(pos, side);
		register s128 up __asm__("vf1") = cm->m_v2.v;
		register s32 raw2 __asm__("$2");
		raw2 = floatBits(prof[2] + 0.4f);
		register long bits2 __asm__("$3") = raw2 + zero;
		register s128 t2 __asm__("vf3");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(t2) : "e"(bits2));
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(up) : "j"(t2));
		pos = vecAdd3Free(pos, up);
		pMoby->pos.v = pos;
	}
	{
		mtx3 *r = &pMoby->rMtx;
		register s128 neg __asm__("vf2");
		{
			register long c __asm__("$9") = (int)0xbf800000; /* -1.0f */
			VU0_OP("qmtc2.ni %1, %0" : "=j"(neg) : "r"(c));
		}
		r->m_v0 = cm->m_v2;
		r->m_v1 = cm->m_v1;
		s128 v0 = cm->m_v0.v;
		v0 = vecScale3Free(v0, neg);
		r->m_v2.v = v0;
	}
	pMoby->alpha = 0x80;
	PostUpdateMoby(pMoby);
}

void WPN_Showcase_Visor(moby *pMoby) __asm__("WPN_Showcase_Visor");
GAME_SECTION(WPN_Showcase_Visor) void WPN_Showcase_Visor(moby *pMoby)
{
	mtx3 *cm;
	if (!pMoby || pMoby->state == 0xfe || pMoby->state == 0xfd) return;
	cm = &Camera.uMtx;
	{
		s128 fwd = cm->m_v0.v;
		s128 pos = ((vec4 *)cm)[-2].v;
		s128 off;
		register s128 s __asm__("vf5");
		{
			register long c __asm__("$4") = 0x40400000; /* 3.0f */
			VU0_OP("qmtc2.ni %1, %0" : "=j"(s) : "r"(c));
		}
		off = fwd;
		off = vecScale3Free(off, s);
		{
			long c = 0x4029999a; /* 2.65f */
			s = vecFromBitsFree(c);
		}
		pos = vecAdd3Free(pos, off);
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(fwd) : "j"(s));
		pos = vecSub3Free(pos, fwd);
		pMoby->pos.v = pos;
	}
	{
		mtx3 *r = &pMoby->rMtx;
		s128 neg;
		s128 v1 = cm->m_v1.v;
		s128 v0;
		{
			register long c __asm__("$5") = (int)0xbf800000; /* -1.0f */
			VU0_OP("qmtc2.ni %1, %0" : "=j"(neg) : "r"(c));
		}
		v1 = vecScale3Free(v1, neg);
		r->m_v0.v = v1;
		v0 = cm->m_v0.v;
		v0 = vecScale3Free(v0, neg);
		r->m_v1.v = v0;
		r->m_v2 = cm->m_v2;
	}
	pMoby->alpha = 0xff;
	SetMobyAmbientLights(pMoby, 0xff, 0xff, 0xff);
	PostUpdateMoby(pMoby);
}

/* WPN_ShowcaseGadget takes its vec4 by value in $5; this s128 view lets the offset stay in a VU register, as retail does */
void WPN_ShowcaseGadgetRaw(moby *pMoby, s128 vOffset) __asm__("WPN_ShowcaseGadget");
void WPN_Showcase_Side(moby *pMoby) __asm__("WPN_Showcase_Side");
void WPN_ShowcaseGadgets() __asm__("WPN_ShowcaseGadgets");
GAME_SECTION(WPN_ShowcaseGadgets) void WPN_ShowcaseGadgets()
{
	s128 vOffset;
	register s128 tmp __asm__("vf2");
	VU0_OP("qmtc2.ni $0, %0" : "=j"(vOffset));
	if (_WPN_umv.pGadget[1] && _WPN_umv.pGadget[1]->state != 0xfe && _WPN_umv.pGadget[1]->state != 0xfd) {
		register moby *pGadget0 __asm__("$3") = _WPN_umv.pGadget[0];
		register s128 scale __asm__("vf2");
		register int bits __asm__("$2");
		VU0_ASM("li %1, 0x3ecccccd\n\tqmtc2.ni %1, %0" : "=j"(scale), "=&r"(bits) : "r"(pGadget0));
		vOffset = pGadget0->rMtx.m_v2.v;
		vOffset = vecScale3Free(vOffset, scale);
		VU0_OP("vmove.xyzw %0, %1" : "=j"(tmp) : "j"(vOffset));
		VU0_ASM("vsub.xyz %0, vf0, %0" : "+j"(tmp));
		WPN_ShowcaseGadgetRaw(_WPN_umv.pGadget[1], tmp);
	}
	WPN_ShowcaseGadgetRaw(_WPN_umv.pGadget[0], vOffset);
	WPN_Showcase_Side(_WPN_umv.pGadget[2]);
	WPN_Showcase_Visor(_WPN_umv.pGadget[3]);
}

GAME_SECTION(WPN_UpgradeDrawFx) void WPN_UpgradeDrawFx(void *pMoby)
{
	float fac = (float)_WPN_umv.transTimer * _WPN_umv.transTimerInv;
	if (_WPN_umv.state == 0 || _WPN_umv.state == 6 || _WPN_umv.state == 7) {
		_WPN_umv.blackOverlayAlpha = (int)((1.0f - fac) * 128.0f);
	} else if (_WPN_umv.state == 1) {
		_WPN_umv.blackOverlayAlpha = (int)(fac * 128.0f);
	}
}

JUNK_ASM(func_004EDD80,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

void MB_TrackMoby_OneFrame(moby *, moby *, vec4, vec4f &, vec4 &, vec4f &) __asm__("MB_TrackMoby_OneFrame");
void WPN_AddHeroExternal_Pos(vec4 &, vec4 &, Hero *) __asm__("WPN_AddHeroExternal_Pos");
GAME_SECTION(WPN_AddHeroExternal_Pos) void WPN_AddHeroExternal_Pos(vec4 &res, vec4 &vec, Hero *pHero)
{
	/* Retail stores $0 as a quadword. */
	register s128 zero __asm__("$0");
	vec4f oldRot;
	vec4f crapRot;
	if (pHero == 0) pHero = GB_GetLocalHeroFromSlot(0);
	if (WPN_TrackMoby != 0) {
		if (g_gameType != 1) {
			*(s128 *)&crapRot = zero;
			MB_TrackMoby_OneFrame(pHero->pMoby, WPN_TrackMoby, vec, crapRot, res, oldRot);
		}
	} else {
		res = vec;
	}
}

JUNK_ASM(func_004EDE10,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(WPN_RC3InitWeaponsOnMovingTrain) int WPN_RC3InitWeaponsOnMovingTrain(Hero *pHero)
{
	if (pHero == 0) pHero = GB_GetLocalHeroFromSlot(0);
	int ret;
	if (WPN_OnMovingTrainUntil >= worldUpdateTime) {
		WPN_TrackMoby = pHero->ground.pMoby;
		if (WPN_TrackMoby) {
			ret = WPN_TrackMoby->oClass;
		} else {
			ret = 1;
		}
	} else {
		WPN_TrackMoby = 0;
		ret = 0;
	}
	return ret;
}

JUNK_ASM(func_004EDEA0,
	"\tsw $2, -0x4000($28)\n"
	"\tnop\n");

GAME_SECTION(WPN_BangelizeWeapons) void WPN_BangelizeWeapons(moby *pMoby, int rootID, int wpnLvl)
{
	GadgetDef *pGadget = &GadgetBox::GetGadgetDef(rootID, 0);
	switch (rootID) {
	case 2:
		if (wpnLvl != 9) {
			pMoby->bangles = 0;
			return;
		}
		pMoby->bangles = 1;
		break;
	case 3:
		if (wpnLvl == 9) {
			pMoby->bangles = 0x31;
		} else {
			pMoby->bangles = 3;
		}
		break;
	case 6:
		if (wpnLvl != 9) {
			pMoby->bangles = 0;
			return;
		}
		pMoby->bangles = 0xf;
		break;
	case 7:
		if (wpnLvl != 9) {
			pMoby->bangles = 0;
			return;
		}
		pMoby->bangles = 7;
		break;
	case 4:
		if (wpnLvl == 9) {
			pMoby->bangles = 0xc;
		} else {
			pMoby->bangles = 3;
		}
		break;
	case 8:
		if (wpnLvl == 9) {
			pMoby->bangles = 0xf;
		} else {
			pMoby->bangles = 1;
		}
		break;
	case 5:
		if (wpnLvl != 9) {
			pMoby->bangles = 1;
			return;
		}
		pMoby->bangles = 6;
		break;
	case 15:
		if (wpnLvl == 9) {
			pMoby->bangles = 0x1f;
		} else {
			pMoby->bangles = 3;
		}
		break;
	case 9:
		if (pMoby->oClass == 0x24f2) {
			if (wpnLvl == 9) {
				pMoby->bangles = 3;
			} else {
				pMoby->bangles = 0;
			}
		} else {
			if (pMoby->oClass != pGadget->ammoClass) {
				return;
			}
			if (wpnLvl == 9) {
				pMoby->bangles = 7;
			} else {
				pMoby->bangles = 6;
			}
		}
		break;
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	default:
		return;
	}
}

extern volatile int g_gameTypeVol __asm__("g_gameType");
GAME_SECTION(WPN_TurnOnHoloShields) void WPN_TurnOnHoloShields(int teamIndex)
{
	int i;
	int j;
	M9787_HoloshieldCoverInterface_t *pCover;
	M9819_Interface_t *pShields;
	for (i = 0; i < 10; i++) {
		if (g_Hero[i] == 0 || (g_Hero[i]->mpTeam != teamIndex && (g_gameTypeVol != 0 || g_gameRulesVol != 1 || teamIndex < 0))) {
			for (j = 0; j < 4; j++) {
				moby *pMoby = WPN_HoloShields[i][j];
				if (pMoby) {
					pMoby->collData = (int *)pMoby->pClass->collision;
				}
			}
		}
	}
	if (g_gameType == 0 && teamIndex == -1) {
		pCover = (M9787_HoloshieldCoverInterface_t *)MobyGetInterface(0x263b, 0, 0xc);
		if (pCover && pCover->TurnOnHoloshieldCover) {
			pCover->TurnOnHoloshieldCover();
		}
	}
	if (g_gameType == 1) {
		pShields = (M9819_Interface_t *)MobyGetInterface(0x265b, 0, 0x14);
		if (pShields && pShields->TurnOnHoloShields) {
			pShields->TurnOnHoloShields(teamIndex);
		}
	}
}

GAME_SECTION(WPN_TurnOffHoloShields) void WPN_TurnOffHoloShields()
{
	int i;
	int j;
	for (i = 0; i < 10; i++) {
		for (j = 0; j < 4; j++) {
			if (WPN_HoloShields[i][j]) WPN_HoloShields[i][j]->collData = 0;
		}
	}
	if (g_gameType == 0) {
		M9787_HoloshieldCoverInterface_t *pCover = (M9787_HoloshieldCoverInterface_t *)MobyGetInterface(0x263b, 0, 0xc);
		if (pCover && pCover->TurnOffHoloshieldCover) pCover->TurnOffHoloshieldCover();
	}
	if (g_gameType == 1) {
		M9819_Interface_t *pShields = (M9819_Interface_t *)MobyGetInterface(0x265b, 0, 0x14);
		if (pShields && pShields->TurnOffHoloShields) pShields->TurnOffHoloShields(-1);
	}
}

JUNK_ASM(func_004EE230,
	"\tsw $2, 0x0($28)\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n");

#include "quad.h"

int WPN_ReticuleRGBA[2] __asm__("D_220858") GAME_GP_DATA = {0x70f0f0b0, 0x50f0f0b0};
float FastArcTan(float, float) __asm__("FastArcTan");
float FastAddRots(float, float) __asm__("FastAddRots");
float FastWrapRot(float) __asm__("FastWrapRot");
s32 WalkToPosStatus(Hero *) __asm__("WalkToPosStatus");
bool GUI_IsRadarSelectActive(s32) __asm__("GUI_IsRadarSelectActive");
u64 GetEffectTex(int, int) __asm__("GetEffectTex");
void DrawQuad(FXRegistrySystemInterface *, QuadDef *, mtx4 *, int) __asm__("DrawQuad___dupe4");
void WPN_DrawReticule(vec4 &pos, vec4 &normal, float scale, int *colorOverride, int bStyleRC3,
					  LocalHero *pHero) __asm__("WPN_DrawReticule");

#define RETICULE_SIN_COS_FREE(result, inputVec)                                                                        \
	VU0_OP("vcallms %2\n\tqmfc2.i %0,%1" : "=r"(result), "+j"(inputVec) : "i"(VU0_SIN_COS))
#define RETICULE_SIN_COS(result, inputVec)                                                                             \
	VU0_ASM("vcallms %2\n\tqmfc2.i %0,%1" : "=r"(result), "+j"(inputVec) : "i"(VU0_SIN_COS))

/* Not byte-exact yet: 8 instruction words differ from retail. */
GAME_SECTION(WPN_DrawReticule)
void WPN_DrawReticule(vec4 &pos, vec4 &normal, float scale, int *colorOverride, int bStyleRC3, LocalHero *pHero)
{
	QuadDef quad_t;
	mtx4 mtx;
	mtx4 mtx2;
	vec4f rot;
	vec4f rot2;
	register int i __asm__("$16");
	int k;

	if (!pHero)
		pHero = GB_GetLocalHeroFromSlot(0);
	/* Retail retains this countdown at 0x4e8e48. */
	for (k = 3; k != -1; k--) {
	}
	if (g_gameType == 0) {
		int state = pHero->state;
		/* ledge grab/idle/traverse/jump, cut scenes and walk-to-position */
		if (state == 23 || state == 24 || state == 27 || state == 25 || state == 26 || state == 113 ||
			WalkToPosStatus(pHero))
			return;
	}
	if (g_gameType == 1) {
		if (pHero->hitPoints <= 0.0f || pHero->state == 23 || pHero->state == 24 || pHero->state == 25 ||
			pHero->state == 26 || GUI_IsRadarSelectActive(pHero->slot))
			return;
	}
	i = 0;
	if (gameMode == 2)
		return;
	{
		float t[2];
		s128 vscale[1];
		union {
			/* 0x00 */ float f;
			/* 0x00 */ int i;
		} scaleBits;
		scaleBits.f = scale;
		int raw = scaleBits.i;
		register s64 bits __asm__("$3") = raw;
		VU0_OP("sq %1,%0" : "=m"(vscale[0]) : "r"(bits));
		float unit = 1.0f;
		for (; i < 2;) {
			s128 n = normal.v;
			s128 sq;
			float ang;
			int color;
			int j;
			int flip;

			register s128 yBits __asm__("$3");
			yBits = wordsYzxFree(n);
			float yAng;
			VU0_ASM("mtc1 %1,%0" : "=f"(yAng) : "r"(yBits));
			s128 v;
			v = vecFromBitsFree(n);
			/* Square only X and Y, leaving Z intact for the angle calculation. */
			VU0_OP("vmul.xy %0,%0,%0" : "+j"(v));
			sq = v;
			s128 p = vecToGprFree(sq);
			s128 q = wordsZFirstFree(p);
			float qz;
			qz = vecLowFloatOrdered(q);
			float px;
			px = vecLowFloat(p);
			float yaw = FastAddRots(-FastArcTan(fastSqrt(px + qz), yAng), 1.5707964f);
			register s128 n2 __asm__("$2") = normal.v;
			float zn = vecZFloat(n2);
			float nx = vecLowFloat(n2);
			rot.x = yaw;
			rot.y = FastArcTan(zn, nx);
			rot.z = 0.0f;
			rot.w = 0.0f;
			rot2.x = 0.0f;
			ang = FastWrapRot(((float)(worldUpdateTime % 180) * 6.2831855f) / 180.0f);
			register int low __asm__("$2") = i & 1;
			flip = low;
			if ((u8)low)
				ang = -ang;
			int zeroInt = 0;
			__builtin_memcpy(&rot2.z, &zeroInt, 4);

			{

				s128 pair0;
				{
					register s128 arg __asm__("vf15");
					FLOAT_BITS_REG(pair0, rot2.x);
					arg = vecFromBitsFree(pair0);
					RETICULE_SIN_COS_FREE(pair0, arg);
				}
				s128 pair1;
				{
					register s128 arg __asm__("vf15");
					FLOAT_BITS_REG(pair1, ang);
					arg = vecFromBitsFree(pair1);
					RETICULE_SIN_COS_FREE(pair1, arg);
				}
				register s128 pair2 __asm__("$7");
				{
					register s128 arg __asm__("vf15");
					FLOAT_BITS_REG(pair2, rot2.z);
					arg = vecFromBitsFree(pair2);
					RETICULE_SIN_COS_FREE(pair2, arg);
				}
				s128 pair3;
				{
					register s128 arg __asm__("vf15");
					FLOAT_BITS_REG(pair3, rot.x);
					arg = vecFromBitsFree(pair3);
					RETICULE_SIN_COS_FREE(pair3, arg);
				}
				register float bsx __asm__("$f19"), asy;
				s128 pair4;
				s128 pair5;
				{
					register s128 arg __asm__("vf15");
					FLOAT_BITS_REG(pair4, rot.y);
					FLOAT_BITS_REG(pair5, rot.z);
					arg = vecFromBitsFree(pair4);
					bsx = vecLowFloatOrdered(pair3);
					RETICULE_SIN_COS(pair4, arg);
				};
				s128 cy3;
				MMI_ASM("prot3w %0,%1" : "=r"(cy3) : "r"(pair3));
				{
					register s128 arg __asm__("vf15");
					arg = vecFromBits(pair5);
					asy = vecLowFloatOrdered(pair1);
					RETICULE_SIN_COS(pair5, arg);
				};
				register float bcx __asm__("$f17") = vecLowFloatOrdered(cy3);
				s128 cy5;
				MMI_ASM("prot3w %0,%1" : "=r"(cy5) : "r"(pair5));
				float bsz = vecLowFloatOrdered(pair5);
				float bcz = vecLowFloatOrdered(cy5);
				float bsy = vecLowFloatOrdered(pair4);
				float na = -asy;
				s128 cy2;
				MMI_ASM("prot3w %0,%1" : "=r"(cy2) : "r"(pair2));
				register float acz __asm__("$f14") = vecLowFloatOrdered(cy2);
				register s128 cy4 __asm__("$4");
				MMI_ASM("prot3w %0,%1" : "=r"(cy4) : "r"(pair4));
				float nb = -bsy;
				register s128 cy1 __asm__("$3");
				MMI_ASM("prot3w %0,%1" : "=r"(cy1) : "r"(pair1));
				float asz = vecLowFloatOrdered(pair2);
				float acy = vecLowFloatOrdered(cy1);
				float bcy = vecLowFloatOrdered(cy4);
				s128 cy0;
				MMI_ASM("prot3w %0,%1" : "=r"(cy0) : "r"(pair0));
				register float bxy __asm__("$f4") = bsx * bsy;
				register float asx __asm__("$f11") = vecLowFloatOrdered(pair0);
				float acx = vecLowFloatOrdered(cy0);
				register int zeroA __asm__("$4") = 0;
				register int az __asm__("$5");
				FLOAT_BITS_ORDERED(az, na);
				register float ax1 __asm__("$f3") = acy * acz;
				register s128 ah __asm__("$6");
				MMI_ASM("pextlw %0,%1,%2" : "=r"(ah) : "r"(zeroA), "r"(az));
				register float ay1 __asm__("$f2") = acy * asz;
				t[0] = asx;
				register int bz __asm__("$8");
				FLOAT_BITS_ORDERED(bz, nb);
				register s128 bh __asm__("$7");
				MMI_ASM("pextlw %0,%1,%2" : "=r"(bh) : "r"(zeroA), "r"(bz));
				register float by3 __asm__("$f23") = bxy * bsz;
				float bx1 = bcy * bcz;
				t[0] = asy;
				register int ay __asm__("$5");
				FLOAT_BITS_ORDERED(ay, ay1);
				register int ax __asm__("$8");
				FLOAT_BITS_ORDERED(ax, ax1);
				float by1 = bcy * bsz;
				register s128 al __asm__("$2");
				MMI_ASM("pextlw %0,%1,%2" : "=r"(al) : "r"(ay), "r"(ax));
				float bcyy = bcx * bsy;
				register s128 ar __asm__("$3");
				MMI_ASM("pcpyld %0,%1,%2" : "=r"(ar) : "r"(ah), "r"(al));
				register s128 arV __asm__("vf7");
				VU0_OP("qmtc2.ni %1,%0" : "=j"(arV) : "r"(ar));
				register float bx3 __asm__("$f20") = bcx * bsz;
				register float bx2 __asm__("$f4") = bcz * bxy;
				t[1] = acx;
				float by2 = bcx * bcz;
				VU0_ASM("sqc2 $vf0, %0" : "=m"(mtx.m_v3.v));
				t[1] = acy;
				float bneg = -bcz;
				register int by __asm__("$6");
				FLOAT_BITS_ORDERED(by, by1);
				register int bx __asm__("$8");
				FLOAT_BITS_ORDERED(bx, bx1);
				float bx4 = bx2 - bx3;
				register s128 bl __asm__("$3");
				MMI_ASM("pextlw %0,%1,%2" : "=r"(bl) : "r"(by), "r"(bx));
				register float by5 __asm__("$f24") = bcyy * bsz;
				register s128 br __asm__("$2");
				MMI_ASM("pcpyld %0,%1,%2" : "=r"(br) : "r"(bh), "r"(bl));
				register s128 brV __asm__("vf6");
				register float by4 __asm__("$f6") = by2 + by3;
				VU0_ASM("qmtc2.ni %1,%0" : "=j"(brV) : "r"(br));
				float axy = asx * asy;
				register int zeroB __asm__("$7") = 0;
				float bz4 = bcy * bsx;
				s128 acc;
				register s128 out0, out1 __asm__("vf9"), out2;
				VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(brV), "j"(arV));
				register float by6 __asm__("$f10") = bneg * bsx;
				s128 axis = vecLoad(mtx.m_v3.v);
				float bx5 = bcyy * bcz;
				t[0] = asz;
				register float bx6 __asm__("$f22") = bsx * bsz;
				t[1] = acz;
				register int bhy __asm__("$4");
				FLOAT_BITS_ORDERED(bhy, by4);
				register int bhx __asm__("$6");
				FLOAT_BITS_ORDERED(bhx, bx4);
				register s128 bl2 __asm__("$5");
				MMI_OP("pextlw %0,%1,%2" : "=r"(bl2) : "r"(bhy), "r"(bhx));
				register int bhz __asm__("$8");
				FLOAT_BITS_ORDERED(bhz, bz4);
				register float ay3 __asm__("$f20") = axy * asz;
				register s128 bh2 __asm__("$2");
				MMI_ASM("pextlw %0,%1,%2" : "=r"(bh2) : "r"(zeroB), "r"(bhz));
				float ay2 = acx * acz;
				register s128 br2 __asm__("$3");
				MMI_OP("pcpyld %0,%1,%2" : "=r"(br2) : "r"(bh2), "r"(bl2));
				s128 br2V;
				register float bx7 __asm__("$f8") = bx5 + bx6;
				VU0_ASM("qmtc2.ni %1,%0" : "=j"(br2V) : "r"(br2));
				float by7 = by6 + by5;
				VU0_ASM("vmadday.xyzw ACC, %2, %3y" : "=j"(acc) : "0"(acc), "j"(br2V), "j"(arV));
				float bz7 = bcx * bcy;
				t[0] = bsx;
				float ax3 = acx * asz;
				VU0_ASM("sqc2 $vf0, %0" : "=m"(mtx2.m_v3.v));
				register float ax2 __asm__("$f9") = acz * axy;
				t[1] = bcx;
				register float ay4 __asm__("$f2") = ay2 + ay3;
				vecStore(mtx.m_v0.v, brV);
				register int bjy __asm__("$5");
				FLOAT_BITS_ORDERED(bjy, by7);
				register int bjx __asm__("$6");
				FLOAT_BITS_ORDERED(bjx, bx7);
				register s128 bl3 __asm__("$3");
				MMI_ASM("pextlw %0,%1,%2" : "=r"(bl3) : "r"(bjy), "r"(bjx));
				register int bjz __asm__("$8");
				FLOAT_BITS_ORDERED(bjz, bz7);
				float acyy = acx * asy;
				register s128 bh3 __asm__("$2");
				MMI_ASM("pextlw %0,%1,%2" : "=r"(bh3) : "r"(zeroB), "r"(bjz));
				float aneg = -acz;
				register s128 br3 __asm__("$4");
				MMI_ASM("pcpyld %0,%1,%2" : "=r"(br3) : "r"(bh3), "r"(bl3));
				s128 br3V;
				float ax4 = ax2 - ax3;
				VU0_OP("qmtc2.ni %1,%0" : "=j"(br3V) : "r"(br3));
				register float az4 __asm__("$f0") = acy * asx;
				VU0_ASM("vmaddaz.xyzw ACC, %2, %3z" : "=j"(acc) : "0"(acc), "j"(br3V), "j"(arV));
				register int ahy __asm__("$5");
				FLOAT_BITS_REG(ahy, ay4);
				VU0_ASM("vmaddw.xyzw %0, %2, %3w" : "=j"(out0) : "j"(acc), "j"(axis), "j"(arV));
				float ay6 = aneg * asx;
				vecStore(mtx.m_v1.v, br2V);
				float ay5 = acyy * asz;
				vecStore(mtx.m_v2.v, br3V);
				register int ahx __asm__("$6");
				FLOAT_BITS_ORDERED(ahx, ax4);
				float ax5 = acyy * acz;
				register s128 al2 __asm__("$3");
				MMI_OP("pextlw %0,%1,%2" : "=r"(al2) : "r"(ahy), "r"(ahx));
				float ax6 = asx * asz;
				t[0] = bsy;
				register int ahz __asm__("$8");
				FLOAT_BITS_ORDERED(ahz, az4);
				float az7 = acx * acy;
				register s128 ah2 __asm__("$2");
				MMI_ASM("pextlw %0,%1,%2" : "=r"(ah2) : "r"(zeroB), "r"(ahz));
				register s128 ar2 __asm__("$4");
				MMI_ASM("pcpyld %0,%1,%2" : "=r"(ar2) : "r"(ah2), "r"(al2));
				s128 ar2V;
				float ay7 = ay6 + ay5;
				float ax7 = ax5 + ax6;
				VU0_ASM("qmtc2.ni %1,%0" : "=j"(ar2V) : "r"(ar2));
				register int ajz __asm__("$6");
				FLOAT_BITS_ORDERED(ajz, az7);
				VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(brV), "j"(ar2V));
				register s128 ah3 __asm__("$3");
				MMI_ASM("pextlw %0,%1,%2" : "=r"(ah3) : "r"(zeroB), "r"(ajz));
				register int ajy __asm__("$8");
				FLOAT_BITS_ORDERED(ajy, ay7);
				register int ajx __asm__("$4");
				FLOAT_BITS_ORDERED(ajx, ax7);
				VU0_ASM("vmadday.xyzw ACC, %2, %3y" : "=j"(acc) : "0"(acc), "j"(br2V), "j"(ar2V));
				register s128 al3 __asm__("$2");
				MMI_ASM("pextlw %0,%1,%2" : "=r"(al3) : "r"(ajy), "r"(ajx));
				VU0_ASM("vmaddaz.xyzw ACC, %2, %3z" : "=j"(acc) : "0"(acc), "j"(br3V), "j"(ar2V));
				register s128 ar3 __asm__("$5");
				MMI_ASM("pcpyld %0,%1,%2" : "=r"(ar3) : "r"(ah3), "r"(al3));
				VU0_ASM("vmaddw.xyzw %0, %2, %3w" : "=j"(out1) : "j"(acc), "j"(axis), "j"(ar2V));
				register s128 ar3V __asm__("vf2");
				VU0_ASM("qmtc2.ni %1,%0" : "=j"(ar3V) : "r"(ar3));
				t[1] = bcy;
				VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(brV), "j"(ar3V));
				s128 axis2 = vecLoad(mtx2.m_v3.v);
				VU0_ASM("vmadday.xyzw ACC, %2, %3y" : "=j"(acc) : "0"(acc), "j"(br2V), "j"(ar3V));
				s128 position = pos.v;
				VU0_ASM("vmaddaz.xyzw ACC, %2, %3z" : "=j"(acc) : "0"(acc), "j"(br3V), "j"(ar3V));
				vecStore(mtx.m_v0.v, out0);
				VU0_ASM("vmaddw.xyzw %0, %2, %3w" : "=j"(out2) : "j"(acc), "j"(axis), "j"(ar3V));
				vecStore(mtx.m_v1.v, out1);
				vecStore(mtx.m_v2.v, out2);
				VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(brV), "j"(axis2));
				rot2.y = ang;
				VU0_ASM("vmadday.xyzw ACC, %2, %3y" : "=j"(acc) : "0"(acc), "j"(br2V), "j"(axis2));
				rot2.w = 0.0f;
				VU0_ASM("vmaddaz.xyzw ACC, %2, %3z" : "=j"(acc) : "0"(acc), "j"(br3V), "j"(axis2));
				vecStore(mtx2.m_v0.v, arV);
				vecStore(mtx2.m_v1.v, ar2V);
				vecStore(mtx2.m_v2.v, ar3V);
				t[0] = bsz;
				t[1] = bcz;
				mtx.m_v3.v = position;
			}
			if (!colorOverride) {
				register int *base __asm__("$2") = WPN_ReticuleRGBA;
				register int k __asm__("$3") = i * 4;
				int *entry = (int *)((char *)base + k);
				color = *entry;
				++i;
				for (j = 3; j >= 0; j--)
					quad_t.rgba[j] = color;
			} else {
				register int offset __asm__("$3") = i * 4;
				int *entry2 = (int *)((char *)colorOverride + offset);
				color = *entry2;
				++i;
				register int *c __asm__("$3") = quad_t.rgba;
				for (j = 3; j >= 0; j--)
					*c++ = color;
			}
			int type = 2;
			if (!flip)
				type = 1;
			register u64 tex __asm__("$2") = GetEffectTex(type, 1);
			{
				register s128 row0 __asm__("$10");
				{
					register int hi __asm__("$4") = zeroBits();
					register int lo __asm__("$3") = luiBits(0xbf80);
					MMI_OP("pextlw %0,%1,%2" : "=r"(row0) : "r"(hi), "r"(lo));
				}
				register s128 row1 __asm__("$5");
				{
					register int hi __asm__("$7") = luiBits(0x3f80);
					register int lo __asm__("$6") = luiBits(0x3f80);
					MMI_OP("pextlw %0,%1,%2" : "=r"(row1) : "r"(hi), "r"(lo));
				}
				register s128 row2 __asm__("$3");
				{
					register int hi __asm__("$9") = zeroBits();
					register int lo __asm__("$8") = luiBits(0x3f80);
					MMI_OP("pextlw %0,%1,%2" : "=r"(row2) : "r"(hi), "r"(lo));
				}
				register s128 row3 __asm__("$4");
				{
					register int hi __asm__("$7") = luiBits(0x3f80);
					register int lo __asm__("$6") = luiBits(0xbf80);
					MMI_OP("pextlw %0,%1,%2" : "=r"(row3) : "r"(hi), "r"(lo));
				}
				register s128 v3 __asm__("$6");
				MMI_ASM("pcpyld %0,%1,%2" : "=r"(v3) : "r"(row3), "r"(row2));
				register s128 v1 __asm__("$7");
				MMI_ASM("pcpyld %0,%1,%2" : "=r"(v1) : "r"(row1), "r"(row2));
				register s128 v0 __asm__("$3");
				MMI_ASM("pcpyld %0,%1,%2" : "=r"(v0) : "r"(row1), "r"(row0));
				register s128 v2 __asm__("$8");
				MMI_ASM("pcpyld %0,%1,%2" : "=r"(v2) : "r"(row3), "r"(row0));
				register s128 q3 __asm__("vf4");
				VU0_ASM("qmtc2.ni %1,%0" : "=j"(q3) : "r"(v3));
				register u64 tex1 __asm__("$5") = 0xff9000000260;
				register s128 q1 __asm__("vf2");
				VU0_ASM("qmtc2.ni %1,%0" : "=j"(q1) : "r"(v1));
				quad_t.tex1 = tex1;
				register s128 q2 __asm__("vf3");
				VU0_ASM("qmtc2.ni %1,%0" : "=j"(q2) : "r"(v2));
				quad_t.tex0 = tex;
				register s128 q0 __asm__("vf1");
				VU0_ASM("qmtc2.ni %1,%0" : "=j"(q0) : "r"(v0));
				register FXRegistrySystemInterface *fx __asm__("$4") = &FXReg;
				register s128 scaleV __asm__("vf5") = vecLoad(vscale[0]);
				register u64 alpha __asm__("$3") = 0x8000000044;
				VU0_ASM("sqc2 %1,%0" : "=m"(quad_t.xyzw[0].v) : "j"(q0));
				register QuadDef *qp __asm__("$5") = &quad_t;
				VU0_ASM("sqc2 %1,%0" : "=m"(quad_t.xyzw[1].v) : "j"(q1));
				VU0_ASM("vmulx.xyz %0,%0,%1x" : "+j"(q0) : "j"(scaleV));
				VU0_ASM("sqc2 %1,%0" : "=m"(quad_t.xyzw[2].v) : "j"(q2));
				VU0_ASM("vmulx.xyz %0,%0,%1x" : "+j"(q1) : "j"(scaleV));
				VU0_ASM("sqc2 %1,%0" : "=m"(quad_t.xyzw[3].v) : "j"(q3));
				VU0_ASM("vmulx.xyz %0,%0,%1x" : "+j"(q2) : "j"(scaleV));
				VU0_ASM("vmulx.xyz %0,%0,%1x" : "+j"(q3) : "j"(scaleV));
				quad_t.alpha = alpha;
				quad_t.xyzw[0].v = q0;
				quad_t.xyzw[1].v = q1;
				quad_t.xyzw[2].v = q2;
				quad_t.xyzw[3].v = q3;
				quad_t.clamp = 0;
				quad_t.st[0][0] = 0.0f;
				quad_t.st[0][1] = unit;
				quad_t.st[1][0] = unit;
				quad_t.st[1][1] = unit;
				quad_t.st[2][0] = 0.0f;
				quad_t.st[2][1] = 0.0f;
				quad_t.st[3][0] = unit;
				quad_t.st[3][1] = 0.0f;
				DrawQuad(fx, qp, &mtx, 1);
			}
		}
	}
}
#undef RETICULE_SIN_COS_FREE
#undef RETICULE_SIN_COS

#define weaponMulX(d, s) VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(d) : "j"(s)) /* d.xyz *= s.x */

#include "guber/HeroInitBodyState.h"

float Bias1(float) __asm__("Bias1");

/*
 * Retail keeps every short-lived VU0 value in a fixed register, so the work below runs on
 * register variables pinned to those registers, and the helpers are macros so the pinned
 * variables stay direct asm operands. The acc token models ACC, so the
 * accumulator chains keep their order.
 */
#define PV_ONE(d) VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(d)) /* d = (1, 1, 1, 1) */
#define PV_MUL(d, a, b) VU0_OP("vmul.xyzw %0, %1, %2" : "=j"(d) : "j"(a), "j"(b)) /* d = a * b */
#define PV_SUM(d, one, m) { \
	acc = accSum2Free(m); \
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(d) : "j"(one), "j"(m), "j"(acc)); \
} /* d.x = m.x + m.y + m.z */
#define PV_SUB(d, s) VU0_OP("vsub.xyz %0, %0, %1" : "+j"(d) : "j"(s)) /* d.xyz -= s.xyz */
#define PV_FROMF(d, f) { \
	register int a_ __asm__("$3"); \
	FLOAT_BITS_REG(a_, f); \
	d = vecFromBitsV0Free(a_); \
}
#define PV_DOTF(f, a, b) { \
	s128 t_[1]; \
	V1 = vecProductFree(a, b); \
	PV_SUM(V1, one, V1); \
	f = vecXFloatVu(V1); \
	t_[0] = V1; \
}
#define PV_NORMALIZE(vec_, s, one) { vec4 *p_ = &(vec_); PV_NORMALIZEP(vec_, p_, s, one); }
#define PV_NORMALIZEP(vec_, ptr, s, one) { \
	s128 t_[1]; \
	s128 t2_[1]; \
	int b_; \
	b_ = vecBitsFree(s); \
	t_[0] = s; \
	qInvSqrt(s); \
	if (b_) { qWait(); \
	V1 = (ptr)->v; \
	V1 = qScale3(V1); \
	(ptr)->v = V1; \
	} else { V1 = vecZero3Free(); \
	t2_[0] = V1; \
	(vec_).v = V1; \
	}; \
} /* vec_ /= |vec_| (s = |vec_|^2), or zero */
#define PV_TURN(d, input) { \
	register s128 basisX __asm__("vf27") = adjMtx.m_v0.v; \
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(basisX), "j"(input)); \
	acc = accMaddYFree(acc, adjMtx.m_v1.v, input); \
	VU0_OP("vmaddz.xyzw %0, %2, %3z" : "=j"(d) : "j"(acc), "j"(adjMtx.m_v2.v), "j"(input)); \
} /* d = adjMtx rows times input.xyz */
#define PV_STEEP() { \
	register s128 zb_ __asm__("$3"); \
	float x_; \
	zb_ = wordsConstX(0x3f66eb70); \
	x_ = fastSqrt(0.186341882f); \
	VU0_OP("qmtc2.ni %1, %0" : "=j"(V2) : "r"(zb_)); \
	V1 = vel.v; \
	VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(V1) : "j"(V2)); \
	register int fa_ __asm__("$3"); \
	register int fb_ __asm__("$2"); \
	FLOAT_BITS_REG(fa_, x_); \
	fb_ = fa_; \
	V2=V1; \
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(V3) : "r"(fb_)); \
	VU0_OP("vaddx.x %0, vf0, %1x" : "+j"(V2) : "j"(V3)); \
	vel.v = V2; \
	mtx4 *m_ = &pHero->mtx; \
	V1=vecLoad(m_->m_v0.v); \
	VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(V1), "j"(V2)); \
	VU0_ASM("lqc2 %0,16(%1)":"=j"(V3):"r"(m_),"m"(m_->m_v1.v)); \
	VU0_ASM("lqc2 %0,32(%1)":"=j"(V4):"r"(m_),"m"(m_->m_v2.v)); \
	acc = accMaddY(acc, V3, V2); \
	acc = accMaddZ(acc, V4, V2); \
	VU0_ASM("vmaddw.xyzw %0, vf0, %2w" : "=j"(V1) : "j"(acc), "j"(V2)); \
	vel.v = V1; \
}

/* The hero is aiming: looking, targeting, or looking while throwing the wrench or getting hit. */
static inline int pvIsLooking(Hero *pHero)
{
	return pHero->state == HERO_STATE_LOOK || pHero->state == HERO_STATE_TARGETING ||
		   pHero->lookAndThrowWrench || pHero->lookAndGetHit;
}

void WPN_MP_CalcProjectileVelocity(Hero *pHero, vec4 &vel, vec4 &throwPos, float minDist, float maxDist, float maxSpeed, float gravity, moby *pTarget, moby *pMoby) __asm__("WPN_MP_CalcProjectileVelocity") __attribute__((register_precision($19, 128)));

static inline float pvProjectionX(s128 sum)
{
	s128 tmp[1];
	register float x __asm__("$f4");
	s128 bits;
	VU0_OP("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(sum));
	tmp[0] = sum;
	return x;
}

/* Project a position along gravity. The two VU operations share ACC.x. */
#define PV_PROJECT_GRAVITY(pos, grav, token) pvProjectionX(__extension__ ({ \
	s128 product = vecProductFree(pos, grav); \
	s128 weight = vecOneFree(); \
	s128 sum; \
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(token) : "j"(product)); \
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(token)); \
	sum; \
}))

/* Not byte-exact yet: 11 instruction words differ from retail. */
GAME_SECTION(WPN_MP_CalcProjectileVelocity)
void WPN_MP_CalcProjectileVelocity(Hero *pHero, vec4 &vel, vec4 &throwPos, float minDist, float maxDist,
								   float maxSpeed, float gravity, moby *pTarget, moby *pMoby)
{
	register s128 V1 __asm__("vf1");
	register s128 V2 __asm__("vf2");
	register s128 V3 __asm__("vf3");
	register s128 V4 __asm__("vf4");
	register s128 V5 __asm__("vf5");
	s128 V6;
	register s128 V7 __asm__("vf7");
	mtx3 fireMtx;
	vec4 mobyPos;
	vec4 worldGrav;
	s128 one;
	vec4 horzComp;
	vec4 vertComp;
	vec4 targetPos;
	s128 negOne;
	float newMaxDist;
	register s128 acc __asm__("vf30");

	if (pMoby) {
		s128 r2 = pMoby->rMtx.m_v2.v;
		fireMtx.m_v0.v = pMoby->rMtx.m_v0.v;
		fireMtx.m_v1.v = pMoby->rMtx.m_v1.v;
		fireMtx.m_v2.v = r2;
		mobyPos = pMoby->pos;
	} else {
		mobyPos = pHero->pMoby->pos;
		if (pHero->fps.active && g_gameType != 1)
			fireMtx = pHero->camera->uMtx;
		else
			fireMtx = pHero->fireDir.m;
	}
	{
		register s128 _xy __asm__("$3");
		register s128 _zw __asm__("$2");
		s128 v;
		register int _tmp4 __asm__("$5") = zeroBits();
		register int _tmp3 __asm__("$4") = luiBits(0x3f80);
		MMI_OP("pextlw %0, %1, %2" : "=r"(_xy) : "r"(_tmp4), "r"(_tmp3));
		register int _tmp2 __asm__("$7") = zeroBits();
		register int _tmp1 __asm__("$6") = zeroBits();
		MMI_ASM("pextlw %0, %1, %2" : "=r"(_zw) : "r"(_tmp2), "r"(_tmp1));
		v = wordsJoinLowFree(_zw, _xy);
		vel.v = v;
	}
	/* Magnetic boots use the local surface normal to orient gravity. */
	if (pHero && pHero->ground.magnetic) {
		s128 nb;
		nb = wordsConstX(0xbf800000);
		VU0_OP("qmtc2.ni %1, %0" : "=j"(V1) : "r"(nb));
		negOne = nb;
		worldGrav.v = pHero->pMoby->rMtx.m_v2.v;
		worldGrav.v = vecScale3Free(worldGrav.v, V1);
	} else {
		negOne = wordsConstX(0xbf800000);
		worldGrav.v = vecFromBitsFree(MB_FindGravity(mobyPos, 0));
	}
	newMaxDist = maxDist;
	if (!pTarget) {
		u8 look;
		if (pHero->state == HERO_STATE_LOOK) {
			typedef s32 (*initBodyState_t)(Hero *, s32, s32, bool, bool);
			((initBodyState_t *)pHero->__vtable)[15](pHero, HERO_STATE_TARGETING, 0, false, true);
		}
		look = pvIsLooking(pHero);
		V4 = fireMtx.m_v0.v;
		if (look && !pHero->gadgetsOff) {
			mtx3 horzMtx;
			mtx3 adjMtx;
			vec4 vn;
			vec4 w;
			vec4 dir;
			register float d __asm__("$f4");
			V2 = pHero->camUMtx.m_v0.v;
			V1 = vecOne();
			V3 = vecProductFree(V2, V2);
			one = V1;
			PV_SUM(V1, V1, V3);
			vn.v = V2;
			PV_NORMALIZE(vn, V1, one);
			V4 = vn.v;
			PV_DOTF(d, V4, worldGrav.v);
			if (d < -0.933f) {
				PV_STEEP();
				goto scale;
			}
			PV_FROMF(V1, d);
			V5 = worldGrav.v;
			V3 = V4;
			V5 = vecScale3Free(V5, V1);
			PV_SUB(V3, V5);
			V1 = vecProductFree(V3, V3);
			w.v = V3;
			acc = accSum2Free(V1);
			V1 = accAddZSelfFree(V1, one, acc);
			PV_NORMALIZE(w, V1, one);
			{
				s128 axis;
				float adjAng;
				VU0_OP("vopmula.xyz ACC, %2, %3\n\tvmove.xyzw %0, %3\n\tvopmsub.xyz %0, %0, %2" : "=&j"(axis),
					   "=j"(acc) : "j"(w.v), "j"(V4));
				PV_DOTF(adjAng, V4, w.v);
				adjAng *= 0.5f;
				float sn = FastSin(adjAng);
				register float hcos __asm__("$f12") = adjAng;
				PV_FROMF(V1, sn);
				V2 = axis;
				weaponMulX(V2, V1);
				axis = V2;
				{
					register int cb __asm__("$5");
					s64 hb;
					register s128 hw __asm__("$2");
					register s128 in __asm__("vf15");
					register s128 R0 __asm__("vf27");
					register s128 R1 __asm__("vf28");
					register s128 R2 __asm__("vf29");
					mtx3 *cm;
					vec4 *dp;
					FLOAT_BITS_REG(cb, FastCos(hcos));
					dp = &dir;
					hb = (s64)((u64)(u32)cb << 32);
					MMI_OP("pcpyld %0, %1, $0" : "=r"(hw) : "r"(hb));
					V3 = vecLoad(pHero->camUMtx.m_v0.v);
					V1 = vecFromBitsFree(hw);
					V2 = axis;
					cm = &pHero->camUMtx;
					VU0_OP("vmove.w %0, %1" : "+j"(V2) : "j"(V1));
					in = vecCopyFree(V2);
					VU0_OP("vcallms %5\n\tvnop" : "=j"(R0), "=j"(R1), "=j"(R2), "=j"(acc) : "j"(in),
						   "i"(VU0_QUAT_TO_MATRIX) : "vf17", "vf22", "vf23", "vf24", "vf25", "vf26");
					adjMtx.m_v0.v = R0;
					adjMtx.m_v1.v = R1;
					adjMtx.m_v2.v = R2;

					PV_TURN(V7, V3);
					V2 = mobyPos.v;
					PV_MUL(V5, V2, worldGrav.v);
					V6 = vecSquareFree(V3);
					V1 = cm->m_v1.v;
					PV_TURN(V4, V1);
					V2 = cm->m_v2.v;
					horzMtx.m_v0.v = V7;
					dir.v = V3;
					PV_TURN(V1, V2);
					horzMtx.m_v1.v = V4;
					horzMtx.m_v2.v = V1;
					{
						float worldPlaneDist;
						float dd;
						{
							s128 t_[1];
							float f0;
							PV_SUM(V5, one, V5);
							f0 = vecXFloatVu(V5);
							t_[0] = V5;
							worldPlaneDist = -f0;
						}
						PV_SUM(V6, one, V6);
						PV_NORMALIZEP(dir, dp, V6, one);
						V4 = dir.v;
						PV_DOTF(dd, worldGrav.v, V4);
						if (dd > 0.0f) {
							float plnDistSclr;
							register float pg __asm__("$f4");
							V3 = pHero->camPos.v;
							PV_DOTF(plnDistSclr, worldGrav.v, V3);
							V5 = worldGrav.v;
							V2 = V3;
							plnDistSclr = (plnDistSclr + worldPlaneDist) / dd;
							PV_FROMF(V1, plnDistSclr);
							V4 = vecScale3Free(V4, V1);
							V2 = vecSub3Free(V2, V4);
							V2 = vecSub3Free(V2, V3);
							PV_DOTF(pg, V2, worldGrav.v);
							PV_FROMF(V1, pg);
							V5 = vecScale3Free(V5, V1);
							PV_SUB(V2, V5);
							{
								s128 t_[1];
								s128 t2_[1];
								V2 = vecMul4Free(V2, V2);
								acc = accSum2Free(V2);
								V2 = accAddZSelfFree(V2, one, acc);
								qSqrt(V2);
								t_[0] = V2;
								V1 = qWaitRead();
								newMaxDist = vecXFloatVu(V1);
								t2_[0] = V1;
							}
							if (maxDist < newMaxDist)
								newMaxDist = maxDist;
							else if (newMaxDist < minDist)
								newMaxDist = minDist;
						} else {
							newMaxDist = maxDist;
						}
					}
				}
			}
			newMaxDist = maxDist * Bias1(newMaxDist / maxDist);
			V3 = vel.v;
			V1 = horzMtx.m_v0.v;
			V2 = horzMtx.m_v1.v;
			VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(V1), "j"(V3));
			VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=j"(acc) : "0"(acc), "j"(V2), "j"(V3));
			V1 = horzMtx.m_v2.v;
			acc = accMaddZFree(acc, V1, V3);
			V2 = accAddWFree(V3, acc);
			vel.v = V2;
		} else {
			register float d __asm__("$f4");
			s128 t_[1];
			V1 = vecOne();
			V2 = vecProductFree(V4, worldGrav.v);
			one = V1;
			VU0_ASM("vadday.x ACC,%1,%1y" : "=j"(acc) : "j"(V2));
			float threshold = -0.933f;
			VU0_ASM("vmaddz.x %0,%1,%2z" : "=j"(V1) : "j"(V1), "j"(V2), "j"(acc));
			d = vecXFloatVu(V1);
			t_[0] = V1;
			if (d < threshold) {
				PV_STEEP();
			} else {
				V3 = vel.v;
				V1 = fireMtx.m_v1.v;
				acc = accMulXTokenFree(V4, V3);
				VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=j"(acc) : "0"(acc), "j"(V1), "j"(V3));
				V2 = fireMtx.m_v2.v;
				VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=j"(acc) : "0"(acc), "j"(V2), "j"(V3));
				VU0_OP("vmaddw.xyzw %0, vf0, %2w" : "=j"(V1) : "j"(acc), "j"(V3));
				vel.v = V1;
			}
		}
	scale: {
		s128 t_[1];
		int b;
		V4 = vel.v;
		V2 = vecFromFloatStrict(newMaxDist);
		V3 = V4;
		PV_MUL(V1, V3, V3);
		acc = accSum2Free(V1);
		V1 = accAddZSelfFree(V1, one, acc);
		qRsqrt(V2, V1);
		t_[0] = V1;
		b = vecBitsFree(V1);
		if (b) {
			qWait();
			V3 = V4;
			V3 = qScale3(V3);
		} else {
			V3 = vecClear3Free(V3);
		}
		targetPos.v = V3;
		targetPos.v = vecAdd3Free(targetPos.v, mobyPos.v);
		vel.v = V3;
	}
	} else {
		targetPos.v = pTarget->pos.v;
		one = vecOne();
	}
	{
		register float tsn __asm__("$f4");
		float len;
		register float ticks __asm__("$f2");
		float trcp;
		int projectionAcc;
		{
			s128 t_[1];
			V1 = throwPos.v;
			V4 = vecFromBitsFree(floatBits(maxSpeed));
			V2 = targetPos.v;
			V2 = vecSub3Free(V2, V1);
			V5 = worldGrav.v;
			V1 = vecProductFree(V2, worldGrav.v);
			PV_ONE(V3);
			V1 = vecSum3SelfFree(V1, one);
			{
				register s128 bits __asm__("$3");
				VU0_OP("qmfc2 %1,%2\n\tmtc1 %1,%0" : "=f"(tsn), "=&r"(bits) : "j"(V1));
			}
			t_[0] = V1;
			PV_FROMF(V1, tsn);
			V5 = vecScale3Free(V5, V1);
			PV_SUB(V2, V5);
		}
		{
			s128 t_[1];
			int b;
			V5 = V2;
			PV_MUL(V1, V5, V5);
			V3 = vecSum3Free(V3, V1);
			qRsqrt(V4, V3);
			t_[0] = V3;
			b = vecBitsFree(V3);
			if (b) {
				qWait();
				V2 = qScale3(V2);
			} else {
				V2 = V5;
				V2 = vecClear3Free(V2);
			}
		}
		{
			s128 tmp[2];
			PV_MUL(V1, V5, V5);
			vel.v = V2;
			V1 = vecSum3SelfFree(V1, one);
			V5 = vecSqrtXSaved(V1, tmp);
			len = vecXFloatVu(V5);
		}

		/* Travel time is based on the horizontal range relative to gravity. */
		ticks = len / maxSpeed;
		trcp = 1.0f / ticks;
		vertComp.v = vecScale3Free(worldGrav.v, wordsFromFloat(PV_PROJECT_GRAVITY(throwPos.v, worldGrav.v, projectionAcc)));
		s128 drop = vecScale3Free(worldGrav.v, wordsFromFloat(PV_PROJECT_GRAVITY(targetPos.v, worldGrav.v, projectionAcc)));

		/* Compensate for the drop over the full flight before dividing by time. */
		register float half __asm__("$f3") = 0.5f;
		s128 pull = vecScale3Free(worldGrav.v, wordsFromFloat(gravity * (ticks * ticks) * half));
		vertComp.v = vecAdd3Free(vecSub3Free(vertComp.v, drop), pull);
		vertComp.v = vecScale3Free(vertComp.v, negOne);
		horzComp.v = vel.v;
		vel.v = vecAdd3Free(horzComp.v, vecScale3Free(vertComp.v, wordsFromFloat(trcp)));
	}
}
#undef PV_PROJECT_GRAVITY
#undef PV_ONE
#undef PV_MUL
#undef PV_SUM
#undef PV_SUB
#undef PV_FROMF
#undef PV_DOTF
#undef PV_NORMALIZE
#undef PV_NORMALIZEP
#undef PV_TURN
#undef PV_STEEP

void WPN_PostFX_Showcase(moby *pMoby) __asm__("WPN_PostFX_Showcase");

/* Reload strip pointers after each quadword store, which can alias the registry. */
extern s128 *wpsStripXYZ __asm__("FXReg");
/* Read the texture pointer at offset 4 from the color pointer. */
extern void *wpsStripRS[2] __asm__("D_221274");


#define wpsAdd(d, x) VU0_OP("vadd.xyz %0, %0, %1" : "+j"(d) : "j"(x))	 /* d.xyz += x.xyz */
#define wpsMulXv(d, s) VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(d) : "j"(s))
#define wpsSub(d, x) VU0_OP("vsub.xyz %0, %0, %1" : "+j"(d) : "j"(x)) /* d.xyz -= x.xyz */

/* The interlocked transfer waits for the sin/cos microprogram to finish. */
static inline s128 vecSinCosFree(s128 angle)
{
	register s128 arg __asm__("vf15") = angle;
	s128 res;
	VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(res), "+j"(arg) : "i"(VU0_SIN_COS));
	return res;
}

/* Build the four strip corners around c. Reload the saved scale after the camera quad starts. */
static inline void wpsQuadA(s128 *first, s128 c, const vec4 &a, const vec4 &b, const s128 &s, int reload,
							s128 initial = 0)
{
	s128 s4;
	s128 s6;
	s128 a2;
	register s128 b3 __asm__("vf3");
	register s128 p1 __asm__("vf1");
	register s128 p4 __asm__("vf4");
	register s128 p3 __asm__("vf3");
	register s128 a1 __asm__("vf1");
	register s128 b2 __asm__("vf2");

	a2 = a.v;
	b3 = b.v;
	if (reload) {
		s4 = vecFromBitsFree(initial);
		a2 = vecScale3Free(a2, s4);
		b3 = vecScale3Free(b3, s4);
	} else {
		a2 = vecScale3Free(a2, s);
		weaponMulX(b3, s);
	}
	p1 = c;
	wpsAdd(p1, a2);
	p1 = vecSub3Free(p1, b3);
	*first = p1;
	if (reload) {
		s6 = *(volatile s128 *)&s;
		p4 = vecCopyFree(c);
		p3 = c;
		a1 = *(volatile s128 *)&a.v;
		a1 = vecScale3Free(a1, s6);
		b2 = b.v;
		b2 = vecScale3Free(b2, s6);
		p4 = vecAdd3Free(p4, a1);
		p4 = vecAdd3Free(p4, b2);
		wpsStripXYZ[1] = p4;
	} else {
		s128 *next = wpsStripXYZ;
		p4 = c;
		p3 = vecCopyFree(c);
		a1 = a.v;
		VU0_OP("lqc2 %0,%1" : "=j"(b2) : "m"(b.v));
		weaponMulX(a1, s);
		b2 = vecScale3Free(b2, s);
		p4 = vecAdd3Free(p4, a1);
		p4 = vecAdd3Free(p4, b2);
		next[1] = p4;
	}
	a1 = a.v;
	if (reload)
		a1 = vecScale3Free(a1, s6);
	else
		a1 = vecScale3Free(a1, s);
	b2 = b.v;
	if (reload)
		b2 = vecScale3Free(b2, s6);
	else
		b2 = vecScale3Free(b2, s);
	wpsSub(p3, a1);
	p3 = vecSub3Free(p3, b2);
	wpsStripXYZ[2] = p3;
	a1 = a.v;
	if (reload)
		weaponMulX(a1, s6);
	else
		weaponMulX(a1, s);
	b2 = b.v;
	if (reload)
		b2 = vecScale3Free(b2, s6);
	else
		b2 = vecScale3Free(b2, s);
	c = vecSub3Free(c, a1);
	c = vecAdd3Free(c, b2);
	wpsStripXYZ[3] = c;
}

/* As wpsQuadA, with corner 0 built in vf3 from vf1 and vf2 */
static inline void wpsQuadB(s128 *first, s128 c, const vec4 &a, const vec4 &b, s128 s)
{
	s128 a1;
	s128 b2;
	register s128 p3 __asm__("vf3");
	register s128 p4 __asm__("vf4");
	register s128 p6 __asm__("vf6");

	a1 = a.v;
	b2 = b.v;
	a1 = vecScale3Free(a1, s);
	b2 = vecScale3Free(b2, s);
	p3 = c;
	wpsAdd(p3, a1);
	p3 = vecSub3Free(p3, b2);
	*first = p3;
	p4 = c;
	p6 = c;
	a1 = a.v;
	b2 = b.v;
	a1 = vecScale3Free(a1, s);
	b2 = vecScale3Free(b2, s);
	wpsAdd(p4, a1);
	p4 = vecAdd3Free(p4, b2);
	wpsStripXYZ[1] = p4;
	a1 = a.v;
	b2 = b.v;
	a1 = vecScale3Free(a1, s);
	b2 = vecScale3Free(b2, s);
	wpsSub(p6, a1);
	p6 = vecSub3Free(p6, b2);
	wpsStripXYZ[2] = p6;
	VU0_OP("lqc2 %0,%1" : "=j"(a1) : "m"(a.v));
	VU0_OP("lqc2 %0,%1" : "=j"(b2) : "m"(b.v));
	a1 = vecScale3Free(a1, s);
	b2 = vecScale3Free(b2, s);
	c = vecSub3Free(c, a1);
	c = vecAdd3Free(c, b2);
	wpsStripXYZ[3] = c;
}

/* The strip texture coordinates from the given base row */
static inline void wpsSetST(int root)
{
	FastMemCopy(wpsStripRS[1], D_3D0030 + root * 0x20, 0x20);
}

/* The strip quad half a unit in front of the camera, spanning its up and right axes by s */
static inline void wpsCamQuad(s128 *first, const mtx3 &m, const s128 &s, s128 initial)
{
	s128 off = vecScale3Free(m.m_v0.v, vecFromBitsFree(0x3f000000));

	register s128 pos __asm__("vf5") = *(volatile s128 *)&Camera.pos.v;
	wpsQuadA(first, vecAdd3Free(pos, off), m.m_v1, m.m_v2, s, 1, initial);
}

static inline void wpsStripRGBA(int rgba)
{
	FXRegStripRGBA[0] = rgba;
	FXRegStripRGBA[1] = rgba;
	FXRegStripRGBA[2] = rgba;
	FXRegStripRGBA[3] = rgba;
}

/* x = one.x * sq.z + sq.x + sq.y */
static inline s128 wpsSum3(s128 one, s128 sq)
{
	s128 sum;
	int acc;

	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(one), "j"(sq), "l"(acc));
	return sum;
}

/* v scaled to unit length in place (self is v's address), or zeroed when it has no length; tmp[0] and tmp[1] keep the
 * squared length and the zero */
static inline void wpsNormalize(vec4 &v, vec4 *self, s128 *tmp, int late = 0)
{
	s128 len;
	int bits;
	register int q __asm__("hi");

	len = wpsSum3(vecOneFree(), vecSquareFree(v.v));
	if (late)
		bits = vecBits(len);
	else {
		bits = vecBitsFree(len);
	}
	if (late) {
		vecStore(tmp[0], len);
		VU0_ASM("vrsqrt Q, vf0w, %1x" : "=h"(q) : "j"(len));
	} else {
		tmp[0] = len;
		VU0_OP("vrsqrt Q, vf0w, %1x" : "=h"(q) : "j"(len));
	}
	if (bits) {
		VU0_ASM("vwaitq" : : "h"(q));
		s128 x;
		VU0_ASM("lqc2 %0,0(%1)" : "=j"(x) : "r"(self), "m"(self->v));
		x = qScale3Free(x);
		self->v = x;
	} else {
		s128 z = vecZero3Free();
		tmp[1] = z;
		v.v = z;
	}
}

/* a x b over xyz */
static inline s128 wpsCross(s128 a, s128 b)
{
	int acc;

	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0, %0, %1" : "+j"(b) : "j"(a), "l"(acc));
	return b;
}

/* Draw the camera overlay, then the two weapon highlights tilted ten degrees. */
/* Not byte-exact yet: 7 instruction words differ from retail. */
GAME_SECTION(WPN_PostFX_Showcase) void WPN_PostFX_Showcase(moby *pMoby)
{
	struct {
		/* 0x00 */ mtx3 quadMtx;
		/* 0x30 */ s128 tmp[2];
		/* 0x50 */ vec4 dir;
		/* 0x60 */ vec4 side;
		/* 0x70 */ vec4 toCam;
		/* 0x80 */ s128 scale;
		/* 0x90 */ vec4 vQuadPos;
	} f;
	s128 two;
	s128 s8;
	vec4 *cself;
	register float push __asm__("$f3");
	register int id __asm__("$8");

	s128 *first = wpsStripXYZ;
	register s128 scale __asm__("$3") = WORDS_CONST_X(0x3f800000);
	*(volatile s128 *)&f.scale = scale;
	wpsCamQuad(first, Camera.uMtx, f.scale, scale);
	wpsSetST(3);
	wpsStripRGBA(0);
	FXReg.SetTexture(0x16);
	FXReg.SetBlendMode(1, 1, 1);
	FXReg.DrawQuad(1);

	{
		const mtx3 &m = Camera.uMtx;
		mtx3 &out = f.quadMtx;
		vec4 &dir = f.dir;
		register s128 r0 __asm__("vf5") = m.m_v0.v;
		s128 r1 = m.m_v1.v;
		s128 sc;
		register s128 rt2 __asm__("vf4");
		s128 q;
		s128 z;
		s128 t;
		register s128 d __asm__("vf3");
		s128 lanes = vecSinCosFree(vecFromBitsFree(floatBits(-0.17453292f)));
		int acc;

		out.m_v2 = m.m_v2;
		sc = vecFromBitsFree(lanes);
		VU0_OP("vmulx.xyz %0, %1, %2x" : "=j"(q) : "j"(r1), "j"(sc));
		VU0_OP("vsub.xyzw %0, vf0, vf0" : "=j"(z));
		VU0_OP("vsuby.w %0, %1, %2y" : "+j"(q) : "j"(z), "j"(sc));
		rt2 = vecFromBitsFree(0x3fb504f3);
		WPN_UpgradeModeVars *umv = &_WPN_umv;
		id = umv->weaponId;
		s8 = f.scale;

		register float step __asm__("$f1") = umv->fStep[0];
		VU0_OP("vmulx.xyzw %0, %0, %1x" : "+j"(q) : "j"(rt2));
		VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q), "j"(r0));
		VU0_OP("vmsubaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(r0), "j"(q));
		VU0_OP("vopmsub.xyz %0, %1, %2" : "=j"(t) : "j"(r0), "j"(q), "l"(acc));
		VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q), "j"(t));
		VU0_OP("vmaddaw.xyz ACC, %1, vf0w" : "+l"(acc) : "j"(r0));
		float low = WPN_Profiles_Main[id][2] + -0.5f;
		register float high __asm__("$f2") = WPN_Profiles_Main[id][3];
		high += 1.5f;
		d = r0;
		VU0_OP("vopmsub.xyz %0, %1, %2" : "+j"(d) : "j"(t), "j"(q), "l"(acc));
		out.m_v0.v = r0;
		VU0_OP("sqc2 %1,%0" : "=m"(out.m_v1.v) : "j"(r1));
		dir.v = d;
		push = low + step * high;
	}
	{
		mtx3 *m = &f.quadMtx;
		register vec4 *self __asm__("$7") = &f.dir;

		wpsNormalize(f.dir, self, f.tmp);
		m->m_v0 = f.dir;
	}
	{
		vec4 *row = &f.quadMtx.m_v2;
		vec4 *self = &f.side;

		f.side.v = wpsCross(vecLoad(f.quadMtx.m_v0.v), f.quadMtx.m_v1.v);
		wpsNormalize(f.side, self, f.tmp, 1);
		*row = f.side;
	}
	{
		register int pidx __asm__("$4");
		pidx = id << 4;
		register char *pbase __asm__("$2") = (char *)WPN_Profiles_Main;
		float *row = (float *)(pbase + pidx);
		const mtx3 *cm = &Camera.uMtx;
		s128 v2;
		register s128 back __asm__("vf4");
		register s128 pr __asm__("vf6");
		register s128 h __asm__("vf2");
		s128 ps;
		register s128 t1 __asm__("vf1");
		s128 pg;
		s128 p1;
		s128 c2;
		register s128 c1 __asm__("vf1");
		register s128 q4 __asm__("vf4");
		register int pb3 __asm__("$3");
		register int pb5 __asm__("$5");

		FLOAT_BITS_ORDERED(pb3, push);
		pb5 = pb3;
		cself = &f.toCam;

		v2 = vecLoad(f.quadMtx.m_v2.v);
		int hk = 0xbf000000;
		h = vecFromBitsFree(hk);
		VU0_OP("lqc2 %0,%1" : "=j"(back) : "m"(f.quadMtx.m_v0.v));
		pr = vecFromBitsFree(({
			union {
				float f;
				int i;
			} bits;
			bits.f = row[1];
			bits.i;
		}));

		wpsMulXv(back, h);
		pg = pMoby->pos.v;
		t1 = v2;
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(ps) : "r"(pb5));
		wpsMulXv(t1, pr);
		v2 = vecScale3(v2, ps);
		f.vQuadPos.v = pg;
		v2 = vecSub3(v2, t1);
		p1 = vecFromBits(pg);
		c2 = cm->m_v2.v;
		p1 = vecAdd3(p1, back);
		f.vQuadPos.v = p1;
		c2 = vecScale3(c2, s8);
		c1 = Camera.pos.v;
		c1 = vecSub3(c1, c2);
		VU0_ASM("lqc2 %0, %1" : "=j"(q4) : "m"(f.vQuadPos));
		q4 = vecAdd3(q4, v2);
		c1 = vecSub3(c1, q4);
		VU0_ASM("sqc2 %1, %0" : "=m"(f.vQuadPos) : "j"(q4));
		f.toCam.v = c1;
	}
	wpsNormalize(f.toCam, cself, f.tmp, 1);
	{
		s128 dot;

		VU0_OP("vmul.xyzw %0, %1, %2" : "=j"(dot) : "j"(f.toCam.v), "j"(f.quadMtx.m_v2.v));
		dot = wpsSum3(vecOneFree(), dot);
		register float zero __asm__("$f1") = 0.0f;
		register int raw __asm__("$2");
		VU0_OP("qmfc2.ni %0,%1" : "=r"(raw) : "j"(dot));
		union {
			int i;
			float f;
		} u;
		u.i = raw;
		float cmp = u.f;
		f.tmp[0] = dot;
		if (cmp < zero)
			f.quadMtx.m_v0.v = vecNeg3Free(f.toCam.v);
	}

	{
		int kbits = 0x3d75c28f;
		register s128 o __asm__("vf1") = vecLoad(f.quadMtx.m_v2.v);
		register s128 k __asm__("vf6") = vecFromBits(kbits);
		s128 *first = wpsStripXYZ;
		int tbits = 0x40000000;
		register s128 c __asm__("vf7") = vecLoad(f.vQuadPos.v);
		weaponMulX(o, k);
		two = vecFromBits(tbits);
		wpsAdd(c, o);
		g_BloomFlag |= 1;
		wpsQuadB(first, c, f.quadMtx.m_v0, f.quadMtx.m_v1, two);
	}
	wpsSetST(3);
	wpsStripRGBA(0xff20b020);
	FXReg.SetTexture(0x16);
	FXReg.SetBlendMode(1, 1, 1);
	FXReg.DrawQuad(1);

	{
		register s128 c __asm__("vf7") = f.vQuadPos.v;

		wpsQuadA(wpsStripXYZ, c, f.quadMtx.m_v0, f.quadMtx.m_v1, two, 0);
	}
	wpsSetST(3);
	wpsStripRGBA(0x80000000);
	FXReg.SetTexture(0x16);
	FXReg.SetBlendMode(4, 1, 1);
	FXReg.DrawQuad(1);
	WPN_PostFX_Screen(pMoby);
}

#undef weaponMulX
#undef wpsAdd
#undef wpsMulXv
#undef wpsSub
