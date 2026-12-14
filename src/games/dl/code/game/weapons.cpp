#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "fastfunc.h"
#include "mobyutil.h"
#include "vector.h"
#include "gameglobals.h"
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
extern int WPN_UpdateCountDown __asm__("WPN_UpdateCountDown");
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
	void SetBlendMode(int, int, int) __asm__("SetBlendMode");
};
extern FXRegistrySystemInterface FXReg __asm__("FXReg");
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_DrawReticule);

JUNK_ASM(func_004E9490,
	"\taddiu $29, $29, 0x190\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_MP_CalcProjectileVelocity);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_CalculateTrajectory);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_AddGravity);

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
			register s128 p __asm__("vf2") = pos.v;
			register s128 c __asm__("vf1") = pc->v;
			register s128 z __asm__("vf4");
			register s128 v __asm__("vf2");
			VU0_OP("vsub.xyz %0, %0, %1" : "+j"(c) : "j"(p));
			VU0_OP("qmtc2.ni %1, %0" : "=j"(z) : "r"(fastZero()));
			up.v = c;
			v = c;
			VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(z));
			up.v = v;
			n.v = v;
		}
		{
			register s128 tmp1 __asm__("vf3");
			register s128 tmp2 __asm__("vf4");
			s128 acc;
			int itmp;
			VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(tmp1));
			VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(tmp2) : "j"(self->v));
			VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(tmp2));
			VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(tmp1) : "j"(tmp2), "j"(acc));
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(itmp) : "j"(tmp1));
			lenSq[0] = tmp1;
			VU0_ASM("vrsqrt Q, vf0w, %0x" : : "j"(tmp1));
			if (itmp) {
				register s128 r __asm__("vf1");
				VU0_ASM("vwaitq");
				r = self->v;
				VU0_ASM("vmulq.xyz %0, %0, Q" : "+j"(r));
				self->v = r;
			} else {
				register s128 r __asm__("vf1");
				VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(r));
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
		register s128 tmp __asm__("vf4");
		register s128 vA_ __asm__("vf6");
		register s128 ret __asm__("vf5");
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
			register s128 p __asm__("vf1") = pos.v;
			VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(tmp1));
			VU0_OP("vsub.xyz %0, %0, %1" : "+j"(c) : "j"(p));
			VU0_OP("qmtc2.ni %1, %0" : "=j"(tmp) : "r"(floatBits(gravScale)));
			up.v = c;
			vA_ = c;
		}
		ret = vA_;
		VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(tmp2) : "j"(ret));
		VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(tmp2));
		VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(tmp1) : "j"(tmp2), "j"(acc));
		VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(tmp), "j"(tmp1));
		VU0_ASM("qmfc2.ni %0, %1" : "=r"(itmp) : "j"(tmp1));
		lenSq[0] = tmp1;
		if (itmp) {
			VU0_ASM("vwaitq");
			ret = vA_;
			VU0_ASM("vmulq.xyz %0, %0, Q" : "+j"(ret));
		} else {
			VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(ret));
		}
		up.v = ret;
		return;
	}
	{
		register s128 r __asm__("vf1");
		s128 res[1];
		VU0_ASM("vmr32.xyzw %0, vf0" : "=j"(r));
		up.v = r;
		res[0] = r;
	}
}

GAME_SECTION(WPN_MP_AddGravity) bool WPN_MP_AddGravity(vec4 &up, vec4 &pos, vec4 &vel, float gmag, bool isMagneGrav)
{
	if (isMagneGrav) {
		vec4 tmp;
		{
			register s128 vA_ __asm__("vf5") = up.v;
			register s128 t __asm__("vf3");
			register s128 ret __asm__("vf4");
			register s128 tmp1 __asm__("vf1");
			register s128 tmp2 __asm__("vf2");
			s128 lenSq[1];
			vec4 out[1];
			s128 acc;
			int itmp;
			VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(tmp1));
			VU0_OP("qmtc2.ni %1, %0" : "=j"(t) : "r"(floatBits(-6.0f)));
			ret = vA_;
			VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(tmp2) : "j"(ret));
			VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(tmp2));
			VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(tmp1) : "j"(tmp2), "j"(acc));
			VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(t), "j"(tmp1));
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(itmp) : "j"(tmp1));
			lenSq[0] = tmp1;
			if (itmp) {
				VU0_ASM("vwaitq");
				ret = vA_;
				VU0_ASM("vmulq.xyz %0, %0, Q" : "+j"(ret));
			} else {
				VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(ret));
			}
			tmp.v = ret;
			{
				register s128 p __asm__("vf1") = pos.v;
				VU0_OP("vadd.xyz %0, %0, %1" : "+j"(ret) : "j"(p));
			}
			tmp.v = ret;
		}
		if (CollLine_Fix(&pos, &tmp, 2, 0, 0) && CollHotspot() == 2) {
		} else {
			register s128 r __asm__("vf1");
			register s128 s __asm__("vf2");
			s128 res[1];
			register long bits __asm__("$2");
			register int ib __asm__("$3");
			VU0_ASM("vmr32.xyzw %0, vf0" : "=j"(r));
			up.v = r;
			res[0] = r;
			ib = floatBits(gmag);
			bits = ib;
			isMagneGrav = 0;
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(s) : "r"(bits));
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(r) : "j"(s));
			up.v = r;
		}
	}
	{
		register s128 u __asm__("vf2") = up.v;
		register s128 v __asm__("vf1") = vel.v;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(u));
		vel.v = v;
	}
	return isMagneGrav;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_MP_GetUp);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_VelOrientExternal);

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
	if (WPN_UpdateCountDown == 0) {
		if (_WPN_umv.weaponId != gadget || _WPN_umv.curLevel != mode) {
			_WPN_umv.weaponId = gadget;
			_WPN_umv.curLevel = mode;
			WPN_UpdateCountDown = 0x2d;
		}
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_UpgradeModeInit);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_CreateMoby);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_DeleteMoby);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", FUN_004eb388);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_PostFX_Showcase);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_PostFX_Screen);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_FontTicker);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_FontScroll);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_ShowcaseGadget);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_Showcase_Side);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_Showcase_Visor);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/weapons", WPN_ShowcaseGadgets);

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
