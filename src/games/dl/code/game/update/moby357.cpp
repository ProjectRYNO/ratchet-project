#include "common.h"
#include "game_section.h"

#include "mobyutil.h"

extern "C" {
extern moby *WPN_TrackMoby;
extern int Level;
extern float cpu_usage;
void M357_UpdateTracking(moby *, moby *);
int CS_UpdateChunk(moby *);
int MB_rand(int);
void MB_setState(moby *, int, int);
void DeleteMoby(moby *);

GAME_SECTION(UpdateMoby_357) void UpdateMoby_357(moby *pMoby)
{
	if (WPN_TrackMoby)
		M357_UpdateTracking(pMoby, WPN_TrackMoby);

	moby *parent = (moby *)pMoby->pParent;
	if (parent) {
		if (parent->state == 0xfe)
			pMoby->pParent = 0;
		else if (parent->state == 0xfd)
			pMoby->pParent = 0;
		else if (parent->updateDist < pMoby->updateDist)
			pMoby->pParent = 0;
	}

	switch (pMoby->state) {
	case 0:
		// Retail advances twice outside these two levels.
		CS_UpdateChunk(pMoby);
		if (Level != 0x256b && Level != 0x256c &&
			(CS_UpdateChunk(pMoby) || (cpu_usage > 0.95f && !MB_rand(10)))) {
			MB_setState(pMoby, 1, -1);
			pMoby->modeBits |= 0x2800;
		}
		break;
	case 1:
		CS_UpdateChunk(pMoby);
		if (pMoby->alpha < 2)
			DeleteMoby(pMoby);
		else
			pMoby->alpha -= 2;
		break;
	}
}
}

// D21: stranded delay-slot instructions and padding after a return. No incoming references.
JUNK_ASM(func_00414620,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby357", M357_UpdateTracking);
