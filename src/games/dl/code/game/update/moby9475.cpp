#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "update/reticuleVars.h"

extern "C" {
moby *CreateMoby(int, int);
void MB_setState(moby *, int, int);

GAME_SECTION(SpawnMoby_9475) moby *SpawnMoby_9475(moby *pParent)
{
	moby *pMoby = CreateMoby(9475, sizeof(update9475_t));
	if (!pMoby)
		return 0;
	if (!pParent || pParent->state == 0xfe || pParent->state == 0xfd)
		return 0;

	pMoby->updateDist = 255;
	pMoby->drawDist = 255;
	update9475_t *pVar = (update9475_t *)pMoby->pVar;
	pMoby->pos = pParent->pos;
	pMoby->pParent = pParent;
	pVar->iReticuleNormTimer = 0;
	MB_setState(pMoby, 0, -1);
	return pMoby;
}
}
