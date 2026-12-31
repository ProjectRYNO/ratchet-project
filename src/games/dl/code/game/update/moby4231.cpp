#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "update/shotVector.h"
#include "guber/Hero.h"
#include "guber/Guber.h"
#include "guber/GadgetBox.h"
#include "update/moby4244.h"
#include "gameglobals.h"

s32 GetActivePostFXMod(GadgetBox *box, s32 rootID) __asm__("GetActivePostFXMod");

void GB_AssignLocalPlayerToWeapon(MobyInstance *, Hero **) __asm__("GB_AssignLocalPlayerToWeapon");
extern u32 kInvalidUID;

typedef struct update4231 { // 0x90
	/* 0x00 */ mtx4 shotMtx;
	/* 0x40 */ Hero *pUser;
	/* 0x44 */ u8 cShotRowsCompleted;
	/* 0x45 */ u8 cNumEndColl;
	/* 0x46 */ char level10;
	/* 0x47 */ char cpad[1];
	/* 0x48 */ moby *pShot;
	/* 0x4c */ moby *pTargetInRet;
	/* 0x50 */ int actuatorIdx;
	/* 0x60 */ vec4 remoteFireDir;
	/* 0x70 */ float lensTimerInv;
	/* 0x74 */ float shockwaveTimerInv;
	/* 0x78 */ float shockwaveAng1;
	/* 0x7c */ float shockwaveAng2;
	/* 0x80 */ int flashTimer;
	/* 0x84 */ float flashTimerInv;
	/* 0x88 */ s16 lensTimer;
	/* 0x8a */ s16 shockwaveTimer;
	/* 0x8c */ float lensAngOfs;
} update4231_t;

void M4231_UpdateShotTargeting(MobyInstance *pMoby, tNW_GadgetEventMessage *pEvent) __asm__("M4231_UpdateShotTargeting");
GAME_SECTION(M4231_UpdateShotTargeting)
void M4231_UpdateShotTargeting(MobyInstance *pMoby, tNW_GadgetEventMessage *pEvent)
{
	if (pEvent->gadgetEventType != 8)
		return;
	update4231_t *pVar = (update4231_t *)pMoby->pVar;
	Hero *player = pVar->pUser;
	if (!player) {
		GB_AssignLocalPlayerToWeapon(pMoby, &pVar->pUser);
		player = ((update4231_t *)pMoby->pVar)->pUser;
		if (!player)
			return;
	}
	pEvent->extraData += 10 * GetActivePostFXMod(player->pGadgetBox, 3);
	copyShotXYZ(pEvent->targetDir, player->fireDir.v.v);
	if (bootSettings.FirstPersonModeOn[player->mpIndex] &&
		player->fps.fVars.pTarget && player->fps.fVars.target_blend_fac >= 0.8f)
		pEvent->targetUID = GetUID(player->fps.fVars.pTarget);
	else
		pEvent->targetUID = kInvalidUID;
}
