#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "update/shotVector.h"
#include "guber/Hero.h"
#include "guber/Guber.h"
#include "guber/GadgetBox.h"
#include "update/moby4244.h"

s32 GetActivePostFXMod(GadgetBox *box, s32 rootID) __asm__("GetActivePostFXMod");

extern u32 kInvalidUID;

typedef struct update4234 { // 0x50
	/* 0x00 */ vec4 reticulePos;
	/* 0x10 */ vec4 reticuleNorm;
	/* 0x20 */ vec4 projectedVel;
	/* 0x30 */ float refireTimer;
	/* 0x34 */ int drawReticule;
	/* 0x38 */ float glowOsc;
	/* 0x3c */ int actuatorIdx;
	/* 0x40 */ Hero *pUser;
	/* 0x44 */ moby *pTarget;
	/* 0x48 */ moby *pGrenade;
	/* 0x4c */ char cpad[1];
} update4234_t;

void M4234_UpdateShotTargeting(MobyInstance *pMoby, tNW_GadgetEventMessage *pEvent) __asm__("M4234_UpdateShotTargeting");
GAME_SECTION(M4234_UpdateShotTargeting)
void M4234_UpdateShotTargeting(MobyInstance *pMoby, tNW_GadgetEventMessage *pEvent)
{
	if (pEvent->gadgetEventType != 8)
		return;
	update4234_t *pVar = (update4234_t *)pMoby->pVar;
	Hero *player = pVar->pUser;
	copyShotXYZ(pEvent->targetDir, pVar->projectedVel.v);
	pEvent->extraData += 10 * GetActivePostFXMod(player->pGadgetBox, 7);
	if (pVar->pTarget) {
		pEvent->targetUID = GetUID(pVar->pTarget);
	} else {
		if (pVar->pUser && pVar->pUser->ground.magnetic)
			pEvent->playerIndex |= 0x80;
		pEvent->targetUID = kInvalidUID;
	}
	copyShotXYZ(pEvent->firingLoc, pVar->reticulePos.v);
	pEvent->firingLoc.z -= 0.2f;
}
