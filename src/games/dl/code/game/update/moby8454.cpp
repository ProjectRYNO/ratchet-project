#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "update/shotVector.h"
#include "guber/Hero.h"
#include "guber/GadgetBox.h"
#include "update/moby4244.h"

s32 GetActivePostFXMod(GadgetBox *box, s32 rootID) __asm__("GetActivePostFXMod");

struct M8454_WhipParameters;

/* Prototype update8454 prefix through the owning hero. */
typedef struct update8454 {
	/* 0x000 */ vec4 WhipVerts[24];
	/* 0x180 */ vec4 WhipVertsPrev[24];
	/* 0x300 */ vec4 collisionCenter;
	/* 0x310 */ vec4 vLastCollPos;
	/* 0x320 */ M8454_WhipParameters *CurrentWhipTypeSource;
	/* 0x324 */ M8454_WhipParameters *CurrentWhipTypeTarget;
	/* 0x328 */ char attachJoint;
	/* 0x329 */ char doneShake;
	/* 0x32a */ char doShockWaveDamage;
	/* 0x32b */ char numHits;
	/* 0x32c */ float damage;
	/* 0x330 */ float scrollX;
	/* 0x334 */ int soundChannel;
	/* 0x338 */ float groundZ;
	/* 0x33c */ moby *myBall;
	/* 0x340 */ float ballScale;
	/* 0x344 */ Hero *pUser;
} update8454_t;

extern "C" GAME_SECTION(M8454_UpdateShotTargeting)
void M8454_UpdateShotTargeting(MobyInstance *pMoby, tNW_GadgetEventMessage *pEvent)
{
	if (pEvent->gadgetEventType != 8)
		return;

	update8454_t *pVar = (update8454_t *)pMoby->pVar;
	copyShotXYZ(pEvent->firingLoc, pMoby->pos.v);
	copyShotXYZ(pEvent->targetDir, pMoby->pos.v);
	pEvent->extraData += 10 * GetActivePostFXMod(pVar->pUser->pGadgetBox, 15);
}
