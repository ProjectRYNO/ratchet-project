#include "common.h"
#include "game_section.h"
#include "vector.h"
#include "guber/Hero.h"
#include "partfunc.h"


typedef struct M10080_Interface {
	/* 0x00 */ int (*CreateVehiclePlayerTeleport)(vec4 vPos, int iTeamColor, Hero *pHero);
} M10080_Interface_t;
struct FXU_CubicLineStatic;
typedef struct M8216_Interface {
	/* 0x00 */ moby *(*Lightning_SimpleTwoPoint)(vec4 &vStartPos, vec4 &vEndPos, int iLifeTime, int iNumStrands, bool bContactBothEnds, FXU_CubicLineStatic *pStyle, moby *startMoby, moby *endMoby, int color);
} M8216_Interface_t;
M10080_Interface_t *MobyGetInterface(int, int, int) __asm__("MobyGetInterface___dupe2");
extern int g_gameType __asm__("g_gameType");
extern void *pRegistered_PostDraws __asm__("pRegistered_PostDraws");
void RegisterDrawFunction(void *&, void (*)(moby *), moby *) __asm__("RegisterDrawFunction");
void FXS_DrawFrozen(moby *) __asm__("FXS_DrawFrozen");
int MB_GetRandomShadowSurfacePoints(moby *, vec4 *, int, int) __asm__("MB_GetRandomShadowSurfacePoints");
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");
float MB_randRange(float, float) __asm__("MB_randRange");
PartInstance *SpawnPart_085(vec4 &pos, vec4 &vel, int lifespan, int rgb, int rotSp, int initAlpha, int endAlpha, float initScale, float endScale, float gravity, int texID) __asm__("SpawnPart_085");

int Teleport_VehiclePlayer(void *self, Hero *pHero, vec4 vPos, bool bGettingOut) __asm__("Teleport_VehiclePlayer");
GAME_SECTION(Teleport_VehiclePlayer) int Teleport_VehiclePlayer(void *self, Hero *pHero, vec4 vPos, bool bGettingOut)
{
	M10080_Interface_t *pInterface;
	int iTeamColor;
	pInterface = MobyGetInterface(0x2760, 0, 4);
	if (!pInterface) return 0;
	iTeamColor = 0;
	if (g_gameType == 1) iTeamColor = pHero->mpTeam;
	if (bGettingOut) return pInterface->CreateVehiclePlayerTeleport(vPos, iTeamColor, pHero);
	return pInterface->CreateVehiclePlayerTeleport(vPos, iTeamColor, 0);
}

JUNK_ASM(func_0044E0E8,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

moby *Lightning_SimpleTwoPoint(void *self, vec4 &vStartPos, vec4 &vEndPos, int iLifeTime, int iNumStrands, bool bContactBothEnds, FXU_CubicLineStatic *pStyle, moby *startMoby, moby *endMoby, int color) __asm__("Lightning_SimpleTwoPoint") GAME_SAVE_GPR128;

GAME_SAVE_GPR128_PRIMER(FXSpawn_SaveGpr128Primer);

GAME_SECTION(Lightning_SimpleTwoPoint) moby *Lightning_SimpleTwoPoint(void *self, vec4 &vStartPos, vec4 &vEndPos, int iLifeTime, int iNumStrands, bool bContactBothEnds, FXU_CubicLineStatic *pStyle, moby *startMoby, moby *endMoby, int color)
{
	M8216_Interface_t *pInterface = (M8216_Interface_t *)MobyGetInterface(0x2018, 0, 0x10);
	if (!pInterface) return 0;
	return pInterface->Lightning_SimpleTwoPoint(vStartPos, vEndPos, iLifeTime, iNumStrands, bContactBothEnds, pStyle, startMoby, endMoby, color);
}

JUNK_ASM(func_0044E1C0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/FXSpawn", FXS_DrawFrozen);

void ShadowVolume_Ice(void *self, moby *pMoby, vec4 kickVel, int primMask, float intensity) __asm__("ShadowVolume_Ice");

GAME_SECTION(ShadowVolume_Ice) void ShadowVolume_Ice(void *self, moby *pMoby, vec4 kickVel, int primMask, float intensity)
{
	BSphere bs;
	int numFreezeEffects;
	vec4 points[32];
	float r;
	vec4 pos;
	vec4 vel;
	PartInstance *pPart;
	int randTex;
	int life;
	int rotSp;
	int i;
	float vol;

	if (intensity > 0.5f) RegisterDrawFunction(pRegistered_PostDraws, FXS_DrawFrozen, pMoby);
	*(s128 *)&bs = *(s128 *)&pMoby->bSphere;
	r = bs.rad * 0.0009765625f;
	vol = r * 4.18878f * r * r;
	numFreezeEffects = (int)((vol + vol) * intensity);
	if (numFreezeEffects > 0x20) numFreezeEffects = 0x20;
	if (numFreezeEffects < 1) numFreezeEffects = 1;
	/* 32 x 4 nops; the asm reads the counter so the decrement stays at the top of the loop, as in retail */
	{
		int delay = 0x1f;
		do {
			delay--;
			__asm__ volatile("nop\n\tnop\n\tnop\n\tnop" : : "r"(delay));
		} while (delay != -1);
	}
	if (MB_GetRandomShadowSurfacePoints(pMoby, points, numFreezeEffects, primMask)) {
		for (i = 0; i < numFreezeEffects; i++) {
			life = MB_randRangeInt(10, 0x28);
			pos = points[i];
			vel.v = 0;
			rotSp = MB_randRangeInt(-2, 4);
			pPart = SpawnPart_085(pos, vel, life, 0x402010, rotSp, 0x20, 0, 21000.0f, 42000.0f, MB_randRange(-2.0f, -4.0f) * 0.00027777778f, 0);
			if (pPart) {
				randTex = MB_randRangeInt(0, 3);
				if (randTex == 0) pPart->tex = *PartClassTexs[0x66];
				else if (randTex == 1) pPart->tex = *PartClassTexs[0x17];
				else if (randTex >= 2) pPart->tex = PartClassTexs[0x61][10];
			}
		}
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/FXSpawn", ShadowVolume_Electric);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/FXSpawn", ShadowVolume_Fire);
