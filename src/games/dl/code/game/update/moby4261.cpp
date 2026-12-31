#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "update/shotVector.h"
#include "guber/LocalHero.h"
#include "update/moby4244.h"

void GetMobyJointWorld(MobyInstance *pMoby, int joint, vec4 &pos) __asm__("GetMobyJointWorld");

typedef struct update4261 { // 0x70
	/* 0x00 */ vec4 reticulePos;
	/* 0x10 */ vec4 reticuleNorm;
	/* 0x20 */ vec4 vShotDir;
	/* 0x30 */ vec4 vTargetPos;
	/* 0x40 */ int launchTimer;
	/* 0x44 */ int drawReticule;
	/* 0x48 */ int canThrow;
	/* 0x4c */ int throwForbidden;
	/* 0x50 */ int actuatorIdx;
	/* 0x54 */ Hero *pUser;
	/* 0x58 */ float fxRot;
	/* 0x5c */ int cantPlayNoFireSound;
	/* 0x60 */ int pad[1];
} update4261_t;

void M4261_UpdateShotTargeting(MobyInstance *pMoby, tNW_GadgetEventMessage *pEvent) __asm__("M4261_UpdateShotTargeting");
GAME_SECTION(M4261_UpdateShotTargeting)
void M4261_UpdateShotTargeting(MobyInstance *pMoby, tNW_GadgetEventMessage *pEvent)
{
	update4261_t *pVar = (update4261_t *)pMoby->pVar;
	Hero *user = pVar->pUser;
	if (!user || !user->isLocal)
		return;
	LocalHero *player = (LocalHero *)user;
	int frame = player->curPadMsgFrame;
	int seq = player->curPadMsgSequenceNum;
	if (frame == 3)
		seq += 2;
	else
		++seq;
	seq %= 256;
	frame = (frame + 1) % 4;
	pEvent->targetUID = (seq << 8) | frame;
	if (pEvent->gadgetEventType != 8)
		return;
	vec4 origin;
	GetMobyJointWorld(pMoby, 0, origin);
	copyShotXYZ(pEvent->targetDir, pVar->vTargetPos.v);
	copyShotXYZ(pEvent->firingLoc, origin.v);
}
