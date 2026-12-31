// GAME_EXTRA_FLAGS: -mno-split-addresses -mvu0-use-vf0-vf5
#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "guber/RemoteHero.h"
#include "guber/Guber.h"
#include "guber/GadgetBox.h"
#include "update/moby4244.h"

s32 GetActivePostFXMod(GadgetBox *box, s32 rootID) __asm__("GetActivePostFXMod");

void GetMobyJointWorld(MobyInstance *pMoby, int joint, vec4 &pos) __asm__("GetMobyJointWorld");
extern u32 kInvalidUID[];
extern int g_gameType[];
float MB_randRange(float low, float high) __asm__("MB_randRange");

/* Prototype update4246, 0x70 bytes on EE. */
typedef struct update4246 {
	/* 0x00 */ s16 targeting;
	/* 0x02 */ s16 shotTimer;
	/* 0x04 */ float spawnTimer;
	/* 0x08 */ float init_FOV;
	/* 0x0c */ float FOV;
	/* 0x10 */ float fRailTspeed[2];
	/* 0x18 */ float fRailT[2];
	/* 0x20 */ int pointlight;
	/* 0x24 */ int pointlightTimer;
	/* 0x28 */ int actuatorIdx;
	/* 0x2c */ char cPointedAtMoby;
	/* 0x2d */ char cZoomSoundPlayed;
	/* 0x2e */ s16 targetTimer;
	/* 0x30 */ moby *pTarget;
	/* 0x34 */ s16 shotFXTimer;
	/* 0x36 */ u8 cZoomMode;
	/* 0x37 */ char cWasInLookModeLastFrame;
	/* 0x38 */ u8 cRailAlpha[2];
	/* 0x3a */ u8 cRailTex[2];
	/* 0x3c */ u8 cRailSTtimer[2];
	/* 0x3e */ char cRailST[2];
	/* 0x40 */ Hero *pUser;
	/* 0x50 */ vec4 fireDir;
	/* 0x60 */ bool earlyDrawn;
} update4246_t;

static inline void m4246CopyXYZ(vec3 &dst, s128 src)
{
	float y = vecYFloat(src);
	dst.x = vecXFloat(src);
	dst.y = y;
	dst.z = vecZFloat(src);
}

static inline float m4246DistanceSq(s128 aim, s128 pos)
{
	s128 saved[2];
	s128 diff = vecSub3Free(vecCopyFree(aim), pos);
	s128 sq = vecSquareSelfFree(diff);
	saved[0] = accAddZSelfFree(sq, vecOneFree(), accSum2Free(sq));
	return vecXFloatVu(saved[0]);
}

static inline s128 m4246Reverse(s128 v)
{
	register s128 one __asm__("vf1") = vecOneFree();
	s128 saved[2];
	s128 scale = vecFromBitsFree(floatBits(-1.0f));
	s128 result = v;
	register s128 sq __asm__("vf2") = vecSquareNewFree(result);
	s128 len;
	VU0_OP("vadday.x ACC,%1,%1y\n\tvmaddz.x %0,%2,%1z" : "=j"(len) : "j"(sq), "j"(one));
	int q;
	VU0_OP("vrsqrt Q,%1x,%2x" : "=h"(q) : "j"(scale), "j"(len));
	saved[0] = len;
	if (vecBitsFree(len)) {
		VU0_ASM("vwaitq" : : "h"(q));
		result = qScale3Free(v);
	} else {
		VU0_OP("vsub.xyz %0,vf0,vf0" : "+j"(result));
	}
	return result;
}

static inline float m4246Dot(s128 dir, s128 aim)
{
	s128 saved[2];
	register s128 left __asm__("vf3") = dir;
	register s128 right __asm__("vf1") = aim;
	s128 prod;
	VU0_OP("vmul.xyzw %0,%1,%2" : "=j"(prod) : "j"(left), "j"(right));
	saved[0] = accAddZSelfFree(prod, vecOneFree(), accSum2Free(prod));
	return vecXFloatVu(saved[0]);
}

static inline s128 m4246Spread(update4246_t *pVar, float lower, float upper)
{
	register float lo __asm__("$f20") = lower;
	register float hi __asm__("$f22") = upper;
	float x = MB_randRange(lo, hi) * pVar->pUser->move.speed;
	float y = MB_randRange(lo, hi) * pVar->pUser->move.speed;
	float z = MB_randRange(lo, hi) * pVar->pUser->move.speed;
	/* Transfer the three float bit patterns through the retail GPRs. */
	register float bx __asm__("$5") = x;
	register float by __asm__("$7") = y;
	s128 xy;
	MMI_ASM("pextlw %0,%2,%1" : "=&r"(xy) : "r"(bx), "r"(by));
	register float bz __asm__("$7") = z;
	s128 zw;
	MMI_OP("pextlw %0,$0,%1" : "=&r"(zw) : "r"(bz));
	return wordsJoinLowFree(zw, xy);
}

void M4246_UpdateShotTargeting(MobyInstance *pMoby, tNW_GadgetEventMessage *pEvent) __asm__("M4246_UpdateShotTargeting");
GAME_SECTION(M4246_UpdateShotTargeting)
void M4246_UpdateShotTargeting(MobyInstance *pMoby, tNW_GadgetEventMessage *pEvent)
{
	register update4246_t *pVar __asm__("$18") = (update4246_t *)pMoby->pVar;
	/* Reserve the event defaults while the owner and event type are loaded. */
	register int inactive __asm__("$6") = -1;
	register u32 shot __asm__("$7") = 8;
	pEvent->targetUID = kInvalidUID[0];
	pEvent->activeTime = inactive;
	pEvent->playerIndex |= 0x40;
	if (pEvent->gadgetEventType != shot)
		return;

	vec4 origin;
	pEvent->extraData += 10 * GetActivePostFXMod(pVar->pUser->pGadgetBox, 5);
	if (pVar->pUser && pVar->pUser->fps.active == 2 && pVar->pUser->state == 0x1d) {
		s128 camPos = vecLoad(pVar->pUser->fps.camPos.v);

		/* Offset the camera origin by 0.1 along X and -0.2 along Z. */
		register int dx __asm__("$3") = 0x3dcccccd;

		s128 sx;
		VU0_ASM("qmtc2.ni %1,%0" : "=j"(sx) : "r"(dx));
		register int dz __asm__("$4") = 0xbe4ccccd;
		vecStore(origin.v, camPos);
		mtx3 &mtx = pVar->pUser->fps.fVars.mtx;
		s128 x = mtx.m_v0.v;
		s128 side = vecScale3Free(x, sx);
		s128 toward = vecAdd3Free(camPos, side);
		register s128 z __asm__("vf3");
		VU0_ASM("lqc2 %0,%1" : "=j"(z) : "m"(mtx.m_v2.v));
		origin.v = toward;
		s128 sz;
		VU0_OP("qmtc2.ni %1,%0" : "=j"(sz) : "r"(dz));
		origin.v = vecAdd3(origin.v, vecScale3Free(z, sz));
		if (pVar->pUser->state == 0x1d)
			pEvent->playerIndex |= 0x80;
	} else {
		GetMobyJointWorld(pMoby, 0, origin);
	}
	m4246CopyXYZ(pEvent->firingLoc, origin.v);
	if (pVar->pUser) {
		if (pVar->pUser->raisedGunArm) {
			m4246CopyXYZ(pEvent->targetDir, m4246Reverse(pMoby->rMtx.m_v1.v));
		} else if (pVar->pUser->fps.active) {
			if (pVar->pUser->fps.fVars.pTarget) {
				Guber *obj = GetObject(pVar->pTarget);
				if (obj && pVar->pUser->fps.fVars.target_blend_fac >= 1.0f)
					pEvent->targetUID = obj->UID;
			}
			s128 aim = pVar->pUser->fps.fVars.aim_pos.v;
			if (pVar->pUser->isLocal && m4246DistanceSq(aim, vecLoad(origin.v)) < 64.0f) {
				register GAMECAMERA *cam __asm__("$4") = pVar->pUser->camera;
				s128 ahead = vecScale3Free(cam->uMtx.m_v0.v, vecFromBitsFree(0x42c80000));
				aim = vecAdd3Free(cam->pos.v, ahead);
			}
			s128 dir;
			{
				s128 muzzle = vecLoad(origin.v);
				s128 v;
				s128 *p = &v;
				s128 delta = vecCopy(aim);
				delta = vecSub3Free(delta, muzzle);
				v = delta;
				s128 saved[2];

				s128 sq = vecSquareNewFree(v);
				sq = accAddZSelfFree(sq, vecOneFree(), accSum2Free(sq));
				int bits = vecBitsFree(sq);
				saved[0] = sq;
				qInvSqrt(sq);
				if (bits) {
					qWait();
					*p = qScale3Free(*p);
				} else {
					v = saved[1] = vecZero3Free();
				}

				dir = v;
			}
			float threshold = 0.5f;
			if (m4246Dot(dir, pVar->pUser->fireDir.v.v) < threshold) {
				m4246CopyXYZ(pEvent->targetDir, pVar->pUser->fireDir.v.v);
			} else if (g_gameType[0] == 1) {
				/* Reuse the dot threshold for the lower spread argument. */
				float hi = -0.5f;
				float x = MB_randRange(threshold, hi) * pVar->pUser->move.speed;
				float y = MB_randRange(threshold, hi) * pVar->pUser->move.speed;
				float z = MB_randRange(threshold, hi) * pVar->pUser->move.speed;
				s128 facing = vecFromBitsFree(dir);
				register float bx __asm__("$5") = x;
				register float by __asm__("$7") = y;
				s128 xy;
				MMI_ASM("pextlw %0,%2,%1" : "=&r"(xy) : "r"(bx), "r"(by));
				register float bz __asm__("$6") = z;
				s128 zw;
				MMI_OP("pextlw %0,$0,%1" : "=&r"(zw) : "r"(bz));
				s128 spread = wordsJoinLowFree(zw, xy);
				m4246CopyXYZ(pEvent->targetDir, vecAdd3Free(facing, spread));
			} else {
				m4246CopyXYZ(pEvent->targetDir, dir);
			}
		} else {
			s128 spread = m4246Spread(pVar, 0.5f, -0.5f);
			s128 front = vecLoadGprFree(pVar->pUser->mtx.m_v0.v);
			m4246CopyXYZ(pEvent->targetDir, vecAdd3Free(front, spread));
		}
	} else {
		register s128 b __asm__("$2") = pMoby->rMtx.m_v1.v;
		s128 scale = vecFromBitsFree(0xbf800000);
		register s128 back __asm__("vf3");
		VU0_OP("vmulx.xyz %0,%0,%2x" : "=j"(back) : "0"(b), "j"(scale));
		m4246CopyXYZ(pEvent->targetDir, back);
	}
}

JUNK_ASM(func_00415738,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xf0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tsw $3, 0($6)\n");

void M4246_SetSoftAim(Weapon_ThirdPerson *settings) __asm__("M4246_SetSoftAim");
GAME_SECTION(M4246_SetSoftAim)
void M4246_SetSoftAim(Weapon_ThirdPerson *settings)
{
}

void M4246_GetSoftAim(Weapon_ThirdPerson *settings) __asm__("M4246_GetSoftAim");
GAME_SECTION(M4246_GetSoftAim)
void M4246_GetSoftAim(Weapon_ThirdPerson *settings)
{
}
