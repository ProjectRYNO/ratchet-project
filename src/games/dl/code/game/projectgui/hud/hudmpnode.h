#ifndef PROJECTGUI_HUDMPNODE_H
#define PROJECTGUI_HUDMPNODE_H

#include "types.h"

typedef struct hudNode {
	/* 0x00 */ int iShown;
	/* 0x04 */ int iState;
	/* 0x08 */ u8 bUpdate;
	/* 0x0c */ int iDisplayNodes;
	/* 0x10 */ int iNodes;
	/* 0x14 */ void (*fcUpdateNumNodes)(void *);
	/* 0x18 */ u8 bFlip;
} hudNode_t;

typedef struct hudNodeTeam {
	/* 0x00 */ int iTimer;
	/* 0x04 */ float fPulse;
	/* 0x08 */ char zScore[8];
	/* 0x10 */ char zTimer[12];
	/* 0x1c */ int iInProgress;
	/* 0x20 */ int iNew;
	/* 0x24 */ int vUpgrades[3];
	/* 0x30 */ int iNodes;
} hudNodeTeam_t;

typedef struct hudMPTeam {
	/* 0x00 */ int iTeam;
	/* 0x04 */ u8 bLocal;
	/* 0x08 */ int iScore;
} hudMPTeam_t;

#endif
