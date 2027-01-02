#include "../mathfunc_inline.h"
#include "mobyfunc.h"
#include "common.h"
#include "game_section.h"
#include "mobyutil.h"

/* The address operand keeps pos in s2. The memory operand describes the full quadword read. */
static inline s128 loadPosition(vec4 &pos)
{
	s128 tmp;
	VU0_OP("lq %0, 0(%1)" : "=r"(tmp) : "r"(&pos), "m"(pos));
	return tmp;
}

/* The early-clobber TI scratch keeps the red mask ahead of the moby move. */
static inline float loadPositionZ(const s128 &v)
{
	float z;
	s128 tmp;
	__asm__("lwc1 %0, 8(%2)" : "=f"(z), "=&r"(tmp) : "r"(&v), "m"(v));
	return z;
}

extern "C" {
float MB_randRot();

typedef struct update775 {
	/* 0x00 */ float minSize;
	/* 0x04 */ float maxSize;
	/* 0x08 */ float initZ;
	/* 0x0c */ int startFrame;
	/* 0x10 */ u8 alternateMotion;
	/* 0x11 */ u8 pad[15];
} update775_t;

extern int SphericalWorld[1];
extern int worldUpdateTime;
moby *CreateMoby(int, int);
void PostUpdateMoby(moby *);
void MB_SetDefaultLights(moby *);
void SetMobyAmbientLights(moby *, int, int, int);
s128 MB_FindGravity(s128, int);
void MB_AlignWithGravity(mtx3 &, s128, mtx3 *);
void DecomposeMtx4ToAng(mtx3 &, vec4f &);

GAME_SECTION(SpawnMoby_775_V2)
moby *SpawnMoby_775_V2(vec4 &pos, vec4f &rot, float initScale, float maxScale, int clr)
{
	moby *pMoby = CreateMoby(775, 0x20);
	if (pMoby) {
		update775_t *pVar = (update775_t *)pMoby->pVar;
		MB_SetDefaultLights(pMoby);
		int blue = (clr >> 16) & 0xff;
		SetMobyAmbientLights(pMoby, clr & 0xff, (clr >> 8) & 0xff, blue);
		pVar->startFrame = worldUpdateTime;
		pVar->initZ = loadPositionZ(pos.v);
		pVar->minSize = initScale;
		pVar->maxSize = maxScale;
		pVar->alternateMotion = 0;
		pMoby->updateDist = 0xff;
		pMoby->drawDist = 64;
		pMoby->scale = pMoby->pClass->gScale * pVar->minSize;
		pMoby->pos.v = loadPosition(pos);
		if (rot.x != 0.0f || rot.y != 0.0f || rot.z != 0.0f)
			*(s128 *)&pMoby->rot = *(s128 *)&rot;
		else if (SphericalWorld[0]) {
			mtx3 adjMtx;
			MB_AlignWithGravity(pMoby->rMtx, MB_FindGravity(pMoby->pos.v, 0), &adjMtx);
			DecomposeMtx4ToAng(pMoby->rMtx, pMoby->rot);
		} else {
			pMoby->rot.z = MB_randRot();
		}
		PostUpdateMoby(pMoby);
	}
	return pMoby;
}

GAME_SECTION(SpawnMoby_775rot)
moby *SpawnMoby_775rot(vec4 &pos, vec4f &rot, float scale, float growSpd, u8 alphaFade, u8 alternateMotion)
{
	moby *pMoby = CreateMoby(775, 0x80);
	if (pMoby) {
		update775_t *pVar = (update775_t *)pMoby->pVar;
		MB_SetDefaultLights(pMoby);
		SetMobyAmbientLights(pMoby, 40, 40, 70);
		pVar->startFrame = worldUpdateTime;
		pVar->minSize = scale;
		pVar->maxSize = scale * 2.85f;
		/* Keep the height store ahead of the motion flag as in retail. */
		((volatile update775_t *)pVar)->initZ = ((vec4f *)&pos)->z;
		((volatile update775_t *)pVar)->alternateMotion = alternateMotion;
		pMoby->updateDist = 0xff;
		pMoby->drawDist = 64;
		pMoby->scale = pMoby->pClass->gScale * pVar->minSize;
		pMoby->pos.v = loadPosition(pos);
		pMoby->rot.z = MB_randRot();
		if (rot.x != 0.0f || rot.y != 0.0f || rot.z != 0.0f)
			*(s128 *)&pMoby->rot = *(s128 *)&rot;
		else if (SphericalWorld[0]) {
			mtx3 adjMtx;
			MB_AlignWithGravity(pMoby->rMtx, MB_FindGravity(pMoby->pos.v, 0), &adjMtx);
			DecomposeMtx4ToAng(pMoby->rMtx, pMoby->rot);
		}
		PostUpdateMoby(pMoby);
	}
	return pMoby;
}

GAME_SECTION(SpawnMoby_775)
moby *SpawnMoby_775(vec4 &pos, float scale, float growSpd, u8 alphaFade, u8 alternateMotion)
{
	vec4f rot;
	rot.z = MB_randRot();
	rot.x = 0.0f;
	rot.y = 0.0f;
	rot.w = 0.0f;
	return SpawnMoby_775rot(pos, rot, scale, growSpd, alphaFade, alternateMotion);
}
}
