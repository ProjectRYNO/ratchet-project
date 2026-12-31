// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
#include "common.h"
#include "game_section.h"
#include "update/fxuEuler.h"

typedef struct update7257 {
	/* 0x00 */ vec4 vel;
	/* 0x10 */ quat rotVel;
	/* 0x20 */ short timer;
	/* 0x22 */ short invTimer;
	/* 0x24 */ int upgrade;
	/* 0x28 */ int velOrientIndex;
	/* 0x2c */ int bRocketRPG;
} update7257_t;

struct Hero;
extern "C" {
moby *CreateMoby(int, int);
int MB_randRangeInt(int, int);
float MB_randRot();
float MB_randRange(float, float);
void PostUpdateMoby(moby *);
}

// Original parameter order from dlfuncs.txt:54798. EE uses separate GPR and FP argument registers.
int WPN_AttachVelOrientExternal(moby *, float, float, float, vec4 *, Hero *) __asm__("WPN_AttachVelOrientExternal");

int armDelay __asm__("D_21E8EC") GAME_GP_DATA = 0x46;

extern "C" GAME_SECTION(SpawnMoby_7257) moby *SpawnMoby_7257(vec4 &pos, vec4 &vel, int i, int upgrade, int bRocketRPG)
{
	moby *pMoby = CreateMoby(7257, 0x80);
	if (pMoby) {
		pMoby->state = 0;
		mtx3 &m = pMoby->rMtx;
		pMoby->drawDist = 0xff;
		pMoby->updateDist = 0xff;
		update7257_t *pVar = (update7257_t *)pMoby->pVar;
		pMoby->pos = pos;
		pVar->vel = vel;
		pVar->timer = MB_randRangeInt(360, 500);
		pMoby->modeBits |= 0x100;
		pMoby->rot.x = MB_randRot();
		pMoby->rot.y = MB_randRot();
		pMoby->rot.z = MB_randRot();
		fxuEulerRows(pMoby, pMoby->rot);

		float angle = MB_randRange(0.0436332338f, 0.0872664675f);
		s128 sc = vecFromBitsFree(fxuSinCos(angle * 0.5f));
		s128 zero;
		VU0_OP("vsub.xyzw %0,vf0,vf0" : "=j"(zero));
		s128 spin = vecScale3Free(m.m_v1.v, sc);
		VU0_OP("vsuby.w %0,%1,%2y" : "+j"(spin) : "j"(zero), "j"(sc));
		// Keep the quaternion store ahead of the timer read.
		*&pVar->rotVel.q = spin;
		pVar->invTimer = i + armDelay;
		pVar->upgrade = upgrade;
		pMoby->scale *= 0.35f;
		pVar->velOrientIndex = WPN_AttachVelOrientExternal(pMoby, 1.0f, 1.0f, 1.0f, 0, 0);
		PostUpdateMoby(pMoby);
	}
	return pMoby;
}
