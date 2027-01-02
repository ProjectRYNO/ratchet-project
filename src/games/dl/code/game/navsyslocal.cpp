#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "navsyslocal.h"
#include "mathfunc_inline.h"
#include "fastfunc.h"


void *MB_GetEffectorVars(moby *pMoby) __asm__("MB_GetEffectorVars");


extern moby *MobyEffectorList[] __asm__("MobyEffectorList");
void FastMemZero16(void *dest, int size) __asm__("FastMemZero16");
moby *NAVL_GetEffectorsOfType(int &effectorCnt, moby **pEffectorList, int listMax, int effectorTypeFlags, vec4 &agentPos, float maxRange, moby **pIgnoreList, int *ignoreClassList) __asm__("NAVL_GetEffectorsOfType");
JUNK_ASM(func_0048F000,
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n");

int NAVL_ProcessEffectors(vec4 &accumulatedPush, vec4 &goalPos, vec4 &myPos, moby **pEffectorList, int nEffectors, float reachedGoalRange, float goalAttractStrength, moby *pIgnoreEffector, bool ThreeDCheck) __asm__("NAVL_ProcessEffectors");

JUNK_ASM(func_0048F430,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(MB_GetEffectorVars) void *MB_GetEffectorVars(moby *pMoby)
{
	if (!pMoby || !pMoby->pVar || !(pMoby->modeBits & 0x20)) return 0;
	return ((SubVars *)pMoby->pVar)->eVars;
}

JUNK_ASM(func_0048F478,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x290\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $2, $0, -0x1\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");
