// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf14
#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "mobyfunc.h"
#include "move.h"

typedef struct update9479 {
	/* 0x00 */ vec4 vel;
	/* 0x10 */ vec4 rotVel;
	/* 0x20 */ float groundZ;
	/* 0x24 */ int fading;
	/* 0x28 */ float colorT;
	/* 0x2c */ float scale;
} update9479_t;

extern "C" {
void *MB_GetMoveVars_2(moby *);
float MB_GetShadowSurface(moby *);
int MB_GetRandomShadowSurfacePoints(moby *, vec4 *, int, int);
moby *CreateMoby(int, int);
int MB_rand(int);
float MB_randRot();
float MB_randRange(float, float);
int FastTweenColor(int, int, float);
void SetMobyAmbientLights(moby *, int, int, int);
}

extern "C" GAME_SECTION(SpawnMoby_9479s) void SpawnMoby_9479s(moby *pParent)
{
	if (!pParent)
		return;
	MoveVars_V2 *mVars = (MoveVars_V2 *)MB_GetMoveVars_2(pParent);
	if (!mVars)
		return;

	vec4 points[24];
	// The empty countdown matches the generated vec4[24] constructor loop.
	for (int j = 23; j != -1; j--) {
	}

	float volA = MB_GetShadowSurface(pParent);
	float volB;
	if (mVars && mVars->pAttach)
		volB = MB_GetShadowSurface(mVars->pAttach);
	else
		volB = 0.0f;
	float total = volA + volB;
	int numIceChunks = (int)total;
	if (numIceChunks > 24)
		numIceChunks = 24;
	if (numIceChunks < 2)
		numIceChunks = 2;
	int numB = (int)(numIceChunks * volB / total);
	int numA = numIceChunks - numB;
	if (numA > 0)
		MB_GetRandomShadowSurfacePoints(pParent, points, numA, -1);
	if (numB > 0)
		MB_GetRandomShadowSurfacePoints(mVars->pAttach, &points[numA], numB, -1);

	int numPoints = numA + numB;
	for (int i = 0; i < numPoints; i++) {
		moby *pMoby = CreateMoby(9479, sizeof(update9479_t));
		if (!pMoby)
			continue;
		pMoby->updateDist = 0xff;
		update9479_t *pVar = (update9479_t *)pMoby->pVar;
		pMoby->drawDist = pParent->drawDist;
		pMoby->lights = pParent->lights;
		pMoby->bangles = (1 << MB_rand(3)) | 0x8000;
		pMoby->pParent = pParent;
		pMoby->modeBits |= 0x808;
		pMoby->alpha = 0x10;
		pMoby->pos = points[i];
		float x = MB_randRot();
		float y = MB_randRot();
		float z = MB_randRot();
		vec4f &rot = pMoby->rot;
		rot.x = x;
		rot.y = y;
		rot.z = z;
		pMoby->scale = pMoby->pClass->gScale * MB_randRange(0.5f, 0.75f);
		pMoby->collData = 0;
		pVar->groundZ = mVars->groundZ;
		pVar->fading = 0;
		pVar->colorT = MB_randRange(0.0f, 1.0f);
		pVar->scale = pMoby->scale;
		pMoby->scale *= 0.5f;
		pVar->vel.v = 0;
		int c = FastTweenColor(0x80803030, 0x80806060, pVar->colorT);
		int b = (c >> 16) & 0xff;
		int g = (c >> 8) & 0xff;
		SetMobyAmbientLights(pMoby, c & 0xff, g, b);
	}
}

// D21: stranded delay-slot instructions and padding after a return. No incoming references.
JUNK_ASM(func_00430BB0,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\tsw $3, 0x0($6)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");
