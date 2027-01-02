#ifndef UPDATE_MOBY5025_H
#define UPDATE_MOBY5025_H

#include "mobyutil.h"

typedef struct update5025 { // 0xa0
	/* 0x00 */ float initDistortScale;
	/* 0x04 */ float endDistortScale;
	/* 0x08 */ float flashInvTimer;
	/* 0x0c */ float exploScale;
	/* 0x10 */ s16 explodeTimer;
	/* 0x12 */ s16 initTime;
	/* 0x14 */ s16 flashTimer;
	/* 0x16 */ s16 bGroundRing;
	/* 0x18 */ s16 bDistort;
	/* 0x1a */ s16 bScreenFlash1;
	/* 0x1c */ s16 bShell;
	/* 0x1e */ s16 bScreenFlash2;
	/* 0x20 */ int numMoonRock;
	/* 0x24 */ int numSliver;
	/* 0x28 */ int numMoltenRock;
	/* 0x2c */ int numCloud;
	/* 0x30 */ s16 numPlumes;
	/* 0x32 */ s16 numLines;
	/* 0x34 */ s16 padA;
	/* 0x36 */ s16 bDirtyRing;
	/* 0x38 */ moby *pPlatform;
	/* 0x3c */ s16 bRandomRing;
	/* 0x3e */ s16 elecTimer;
	/* 0x40 */ int colorCenterCore1;
	/* 0x44 */ int colorCenterCore2;
	/* 0x48 */ int colorMoonRock;
	/* 0x4c */ int colorMoonRockGlow;
	/* 0x50 */ int colorSliver;
	/* 0x54 */ int colorMoltenRock;
	/* 0x58 */ int colorCloud;
	/* 0x5c */ int colorShell;
	/* 0x60 */ int colorRing;
	/* 0x64 */ int damageFlags;
	/* 0x68 */ float damageRadius;
	/* 0x6c */ float damageHp;
	/* 0x70 */ moby *pDamager;
	/* 0x74 */ moby *pDamageIgnore;
	/* 0x78 */ int padB[2];
	/* 0x80 */ vec4 groundRingNormal;
	/* 0x90 */ vec4 randomRingNormal;
} update5025_t;

#endif
