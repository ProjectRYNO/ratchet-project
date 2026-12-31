#include "common.h"
#include "game_section.h"
#include "../mobyutil.h"

struct GrindPath;

/* Prototype update8299 prefix through the joint attachment. */
typedef struct update8299 {
	/* 0x00 */ SubVars sVars;
	/* 0x50 */ CommandVars cVars;
	/* 0x64 */ int grindPath;
	/* 0x68 */ int target;
	/* 0x6c */ GrindPath *pGrindPath;
	/* 0x70 */ moby *pAttachMoby;
	/* 0x74 */ int attachJoint;
} update8299_t;

extern "C" {
GAME_SECTION(M8299_Attach) void M8299_Attach(moby *pMoby, moby *pAttach, int joint)
{
	update8299_t *pVar = (update8299_t *)pMoby->pVar;
	pVar->pAttachMoby = pAttach;
	pVar->attachJoint = joint;
	pMoby->updateDist = 0xff;
}

GAME_SECTION(M8299_Unattach) void M8299_Unattach(moby *pMoby)
{
	update8299_t *pVar = (update8299_t *)pMoby->pVar;
	pVar->pAttachMoby = 0;
	pVar->attachJoint = 0;
	pMoby->updateDist = 0xff;
}

GAME_SECTION(M8299_IsAttached) bool M8299_IsAttached(moby *pMoby)
{
	update8299_t *pVar = (update8299_t *)pMoby->pVar;
	return pVar->pAttachMoby != 0;
}
}
