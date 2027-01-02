#ifndef PROJECTGUI_GUIMAIN_H
#define PROJECTGUI_GUIMAIN_H
#include "types.h"

// Recovered data layouts from dltypes.txt and the prototype sources.
// Sizes/offsets use the PS2 ABI. See DOCS/types/RECOVERED_TYPES.md.

#ifndef __cplusplus
#include <stdbool.h>
#endif

// dltypes.txt:13829; ghidra-layout.
typedef struct { // 0xc
    /* 0x0 */ int iTeam;
    /* 0x4 */ u8 bLocal;
    /* 0x8 */ int iScore;
} MPTeamData_s;


// Prototype dltypes.txt:13859. Retail loads the lock as one byte.
typedef struct guiPlayerData {
	/* 0x00 */ int iState;
	/* 0x04 */ int iNextState;
	/* 0x08 */ int iModeBits;
	/* 0x0c */ int iScreenMode;
	/* 0x10 */ int iBaseFrame;
	/* 0x14 */ int iNoInput;
	/* 0x18 */ int iNoInputException;
	/* 0x1c */ u8 bGadgetLock;
	/* 0x20 */ float fOffsX;
	/* 0x24 */ float fOffsY;
	/* 0x28 */ int iPushedCount;
	/* 0x2c */ int vPushedStates[10];
} guiPlayerData_t;

// Prototype dltypes.txt:13874. EE pointers are four bytes.
typedef struct mpData {
	/* 0x00 */ u8 bDirty;
	/* 0x04 */ int iTeams;
	/* 0x08 */ int iLocalTeams;
	/* 0x0c */ MPTeamData_s vTeams[10];
	/* 0x84 */ MPTeamData_s *vSortedTeams[10];
	/* 0xac */ MPTeamData_s *vLocalTeams[4];
	/* 0xbc */ int iMaxScore;
	/* 0xc0 */ int iTime;
} mpData_t;

#endif
