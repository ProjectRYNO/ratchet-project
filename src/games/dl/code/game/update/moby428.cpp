// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "mathfunc_inline.h"

typedef struct update428 {
	/* 0x00 */ vec4 vel;
	/* 0x10 */ float ang1;
	/* 0x14 */ float ang2;
	/* 0x18 */ float amp1;
	/* 0x1c */ int lifetime;
	/* 0x20 */ float terminalVel;
	/* 0x24 */ int yAngDir;
	/* 0x28 */ float rotZspeed;
	/* 0x2c */ float rotYspeed;
} update428_t;

typedef struct debrisScale {
	/* 0x00 */ float value;
} debrisScale_t;
typedef struct debrisLifetime {
	/* 0x00 */ int value;
} debrisLifetime_t;

debrisScale_t M428_scale_mul __asm__("M428_scale_mul") GAME_GP_DATA = { 9.0f };
debrisLifetime_t M428_lifetime __asm__("M428_lifetime") GAME_GP_DATA = { 240 };

extern "C" {
moby *CreateMoby(int, int);
float MB_randRange(float, float);
float MB_randRange2(float, float);
int MB_randRangeInt(int, int);
int rand();
float MB_randRot();
void PostUpdateMoby(moby *);
void SetMobyAmbientLights(moby *, int, int, int);
}

extern "C" GAME_SECTION(SpawnMoby_428)
moby *SpawnMoby_428(moby *parent, vec4 &pos, vec4 &vel)
{
	moby *pMoby = CreateMoby(428, 0x80);
	if (pMoby) {
		register int drawDist __asm__("$4") = 32;
		pMoby->drawDist = drawDist;
		register int drawn __asm__("$5") = 1;
		pMoby->drawn = drawn;
		pMoby->updateDist = 0xff;
		pMoby->modeBits |= 0x1000;
		pMoby->state = 0;
		pMoby->subState = 0;
		pMoby->pos.v = pos.v;
		update428_t *pVar = (update428_t *)pMoby->pVar;
		float lift = MB_randRange(0.2f, 0.7f);
		float minAngle = 0.17453292f;
		register int bits __asm__("$3");
		FLOAT_BITS_ORDERED(bits, lift);
		register int offset __asm__("$2") = bits;
		register s128 dz __asm__("vf1");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(dz) : "r"(offset));
		s128 start = pMoby->pos.v;
		VU0_OP("vaddx.z %0, %0, %1x" : "+j"(start) : "j"(dz));
		register s128 scale __asm__("$3") = WORDS_CONST_X(0x40400000);
		pMoby->pos.v = start;
		register s128 scaleV __asm__("vf3");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(scaleV) : "r"(scale));
		s128 shift = vecScale3Free(vel.v, scaleV);
		VU0_OP("vadd.xy %0, %0, %1" : "+j"(start) : "j"(shift));
		pMoby->pos.v = start;
		pVar->vel.v = vel.v;
		pMoby->rot.y = MB_randRange2(minAngle, 0.52359879f);
		pMoby->rot.x = MB_randRange(minAngle, 0.785398185f);
		pVar->rotYspeed = MB_randRange(200.0f, 370.0f) * 0.017453292f * 0.016666668f;
		pVar->yAngDir = -1;
		if (rand() & 1) {
			pVar->yAngDir = 1;
			pMoby->rot.y = -pMoby->rot.y;
		}
		pMoby->rot.z = MB_randRot();
		pVar->rotZspeed = -(MB_randRange(200.0f, 550.0f) * 0.017453292f * 0.016666668f);
		pVar->ang1 = MB_randRot();
		pVar->ang2 = MB_randRot();
		pVar->lifetime = MB_randRangeInt((int)(M428_lifetime.value * 0.7f), (int)(M428_lifetime.value * 1.2f));
		pMoby->scale *= M428_scale_mul.value;
		pVar->terminalVel = MB_randRange(-1.2f, -0.4f) * 0.016666668f;
		pMoby->rMtx.m_v1.v = vecScale3Free(pMoby->rMtx.m_v1.v, WORDS_CONST_X(0x3f000000));
		PostUpdateMoby(pMoby);
		SetMobyAmbientLights(pMoby, 0x90, 0x90, 0);
	}
	return pMoby;
}
