#include "common.h"
#include "game_section.h"
#include "vector.h"
#include "guber/Hero.h"


typedef struct M10080_Interface {
	/* 0x00 */ int (*CreateVehiclePlayerTeleport)(vec4 vPos, int iTeamColor, Hero *pHero);
} M10080_Interface_t;
struct FXU_CubicLineStatic;
typedef struct M8216_Interface {
	/* 0x00 */ moby *(*Lightning_SimpleTwoPoint)(vec4 &vStartPos, vec4 &vEndPos, int iLifeTime, int iNumStrands, bool bContactBothEnds, FXU_CubicLineStatic *pStyle, moby *startMoby, moby *endMoby, int color);
} M8216_Interface_t;
M10080_Interface_t *MobyGetInterface(int, int, int) __asm__("MobyGetInterface___dupe2");
extern int g_gameType __asm__("g_gameType");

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/FXSpawn", ShadowVolume_Ice);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/FXSpawn", ShadowVolume_Electric);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/FXSpawn", ShadowVolume_Fire);
