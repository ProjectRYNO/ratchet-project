#ifndef LEVELS_PROJECTGUI_HUD_HUDMPNODE_H
#define LEVELS_PROJECTGUI_HUD_HUDMPNODE_H

/*
 * Node-capture HUD state of the multiplayer image (prototype projectgui/hud/hudmpnode.cpp).
 * The layouts are the prototype's, confirmed by the offsets the mp code uses.
 */

#include "types.h"
#include "projectgui/guimain.h"

typedef void (*CommandCB_f)(void);

typedef struct HudMPNode_CommonData_s { // 0x1c
	/* 0x00 */ int iShown;
	/* 0x04 */ int iState;
	/* 0x08 */ u8 bUpdate; /* bool in the prototype; this compiler makes bool 4 bytes */
	/* 0x0c */ int iDisplayNodes;
	/* 0x10 */ int iNodes;
	/* 0x14 */ CommandCB_f fcUpdateNumNodes;
	/* 0x18 */ u8 bFlip;
} HudMPNode_CommonData_s;

typedef struct HudMPNode_TeamData_s { // 0x34
	/* 0x00 */ int iTimer;
	/* 0x04 */ float fPulse;
	/* 0x08 */ char zScore[8];
	/* 0x10 */ char zTimer[12];
	/* 0x1c */ int iInProgress;
	/* 0x20 */ int iNew;
	/* 0x24 */ int vUpgrades[3];
	/* 0x30 */ int iNodes;
} HudMPNode_TeamData_s;

extern HudMPNode_CommonData_s HudMPNode_CommonData __asm__("D_310170");
extern HudMPNode_TeamData_s HudMPNode_TeamData[2] __asm__("D_310190");

void HudMPNode_GetOrderedTeams(MPTeamData_s **pp1, MPTeamData_s **pp2) __asm__("HudMPNode_GetOrderedTeams");

#endif
