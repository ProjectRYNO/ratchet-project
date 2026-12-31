// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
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
int GetFreeRocketMobyIndex() __asm__("GetFreeRocketMobyIndex");
extern u32 kInvalidUID;

typedef struct update6244 {
	/* 0x00 */ vec4 fireDir;
	/* 0x10 */ float actionTimer;
	/* 0x14 */ int fireCount;
	/* 0x18 */ int stage;
	/* 0x1c */ int LastCameraState;
	/* 0x20 */ moby *pTarget;
	/* 0x24 */ int targetTimer;
	/* 0x28 */ float targetModZ;
	/* 0x2c */ s16 pointlight;
	/* 0x2e */ s16 pointlighttimer;
	/* 0x30 */ moby *pCandidate;
	/* 0x34 */ int candidateTimer;
	/* 0x38 */ int lookMode;
	/* 0x3c */ int actuatorIdx;
	/* 0x40 */ Hero *pUser;
	/* 0x44 */ float blend_fac;
	/* 0x48 */ int M6244_OutAmmoFirstTime;
	/* 0x4c */ int level10;
} update6244_t;

static inline void m6244CopyXYZ(vec3 &dst, s128 src)
{
	float y = vecYFloat(src);
	dst.x = vecXFloat(src);
	dst.y = y;
	dst.z = vecZFloat(src);
}

static inline float m6244DistanceSq(s128 aim, s128 pos)
{
	s128 saved[1];
	s128 diff = vecSub3Free(vecCopyFree(aim), pos);
	s128 sq = vecSquareSelfFree(diff);
	saved[0] = accAddZSelfFree(sq, vecOneFree(), accSum2Free(sq));
	return vecXFloatVu(saved[0]);
}

void M6244_UpdateShotTargeting(MobyInstance *pMoby, tNW_GadgetEventMessage *pEvent) __asm__("M6244_UpdateShotTargeting");
GAME_SECTION(M6244_UpdateShotTargeting)
void M6244_UpdateShotTargeting(MobyInstance *pMoby, tNW_GadgetEventMessage *pEvent)
{
	tNW_GadgetEventMessage *event = pEvent;
	if (event->gadgetEventType != 8)
		return;

	register update6244_t *pVar __asm__("$16") = (update6244_t *)pMoby->pVar;
	s128 dir = pVar->pUser->mtx.m_v0.v;
	if (pVar->pUser->fps.active) {
		vec4 joint;
		GetMobyJointWorld(pMoby, 0, joint);
		register s128 aim __asm__("vf4") = pVar->pUser->fps.fVars.aim_pos.v;
		if (m6244DistanceSq(aim, pVar->pUser->pos.v) < 150.0f) {
			s128 ahead = vecScale3Free(pVar->pUser->camUMtx.m_v0.v, vecFromBitsFree(0x42200000));
			aim = vecAdd3Free(pVar->pUser->camera->pos.v, ahead);
		}
		register s128 muzzle __asm__("vf3") = vecLoad(joint.v);
		s128 v;
		s128 *p = &v;
		register s128 delta __asm__("vf1");
		VU0_ASM("vmove.xyzw %0,%1" : "=j"(delta) : "j"(aim));
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(delta) : "j"(muzzle));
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
	m6244CopyXYZ(event->targetDir, dir);
	event->extraData += 10 * GetActivePostFXMod(pVar->pUser->pGadgetBox, 4);
	if (pVar->pTarget) {
		event->targetUID = GetUID(pVar->pTarget);
		float index = GetFreeRocketMobyIndex();
		int z, x;
		__builtin_memcpy(&z, &pVar->targetModZ, sizeof(z));
		__builtin_memcpy(&x, &pVar->blend_fac, sizeof(x));
		register int zBits __asm__("$4") = z;
		s128 zw;
		MMI_OP("pextlw %0,$0,%1" : "=&r"(zw) : "r"(zBits));
		register int blend __asm__("$16") = x;
		s128 xy;
		MMI_OP("pextlw %0,%1,%2" : "=&r"(xy) : "r"(index), "r"(blend));
		m6244CopyXYZ(event->firingLoc, wordsJoinLowFree(zw, xy));
	} else {
		event->targetUID = kInvalidUID;
	}
}

JUNK_ASM(func_00427260,
	"\tsw $3, 0($6)\n"
	"\tnop\n");

void M6244_SetSoftAim(Weapon_ThirdPerson *settings) __asm__("M6244_SetSoftAim");
GAME_SECTION(M6244_SetSoftAim)
void M6244_SetSoftAim(Weapon_ThirdPerson *settings)
{
}

void M6244_GetSoftAim(Weapon_ThirdPerson *settings) __asm__("M6244_GetSoftAim");
GAME_SECTION(M6244_GetSoftAim)
void M6244_GetSoftAim(Weapon_ThirdPerson *settings)
{
}
