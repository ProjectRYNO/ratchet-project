#include "common.h"
#include "game_section.h"
#include "../mobyutil.h"

extern "C" {
void M8299_Attach(moby *, moby *, int);
void M8299_Unattach(moby *);
bool M8299_IsAttached(moby *);
void MB_setState(moby *, int, int);

GAME_SECTION(M8439_GrindRailAttach) void M8439_GrindRailAttach(moby *pMoby, moby *pRail)
{
	if (pRail) {
		M8299_Attach(pRail, pMoby, 0);
		MB_setState(pMoby, 2, -1);
	}
}

GAME_SECTION(M8439_GrindRailDetach) void M8439_GrindRailDetach(moby *pRail)
{
	if (pRail)
		M8299_Unattach(pRail);
}

GAME_SECTION(M8439_IsAttached) bool M8439_IsAttached(moby *pRail)
{
	if (!pRail)
		return false;
	return M8299_IsAttached(pRail);
}
}
