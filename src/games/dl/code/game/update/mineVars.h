#ifndef UPDATE_MINE_VARS_H
#define UPDATE_MINE_VARS_H

#include "stickVars.h"

struct FXU_CubicPoint {
	/* 0x00 */ int iCoreRGBA;
	/* 0x04 */ int iGlowRGBA;
	/* 0x08 */ u8 bFadeEnd;
	/* 0x09 */ unsigned char style;
	/* 0x0a */ unsigned char count;
	/* 0x0b */ unsigned char bDisabled;
	/* 0x0c */ int iNumSkipPoints;
	/* 0x10 */ vec4 pos;
	/* 0x20 */ vec4 vTangent;
	/* 0x30 */ vec4 vTangentOccQuat;
};

typedef struct update4249 {
	/* 0x00 */ stickVars_t stickVars;
	/* 0x40 */ vec4 vel;
	/* 0x50 */ vec4 reticulePos;
	/* 0x60 */ vec4 reticuleNormal;
	/* 0x70 */ int lastTargetMsgTime;
	/* 0x74 */ int randSeed;
	/* 0x78 */ float angVelX;
	/* 0x7c */ float angVelY;
	/* 0x80 */ short timer;
	/* 0x82 */ short reticuleFlags;
	/* 0x84 */ float speed;
	/* 0x88 */ int group;
	/* 0x8c */ moby *pGround;
	/* 0x90 */ float fGlowOsc;
	/* 0x94 */ u8 inWater;
	/* 0x95 */ u8 bomber;
	/* 0x96 */ short hopState;
	/* 0x98 */ moby *pTarget;
	/* 0x9c */ short trackingTimer;
	/* 0x9e */ short hop_timer;
	/* 0xa0 */ int spawnTime;
	/* 0xa4 */ float swingAng1;
	/* 0xa8 */ float swingAng2;
	/* 0xac */ int soundChannel;
	/* 0xb0 */ float bobAmp;
	/* 0xb4 */ float bobAng;
	/* 0xb8 */ u32 landTime;
	/* 0xbc */ int hotSpot;
	/* 0xc0 */ short pUserIdx;
	/* 0xc2 */ short mineId;
	/* 0xc4 */ bool expanded;
	/* 0xc5 */ bool smallExplode;
	/* 0xc6 */ short postFXflags;
	/* 0xc8 */ int ipad[3];
	/* 0xd4 */ float fPrimaryDamage;
	/* 0xd8 */ float fSecondaryDamage;
	/* 0xdc */ int fQuadTimer;
	/* 0xe0 */ int damageFlags;
	/* 0xf0 */ Manipulator blobManip[2];
	/* 0x170 */ FXU_CubicPoint mineArcEndPoints[2];
	/* 0x1f0 */ u8 mineArcTimer;
	/* 0x1f4 */ moby *pMineArcMoby;
	/* 0x1f8 */ int original_glow_rgba;
	/* 0x1fc */ int level10;
	/* 0x200 */ int step;
	/* 0x204 */ int pad[13];
} update4249_t;

typedef struct mineList {
	/* 0x00 */ short indices[64];
} mineList_t;

#endif
