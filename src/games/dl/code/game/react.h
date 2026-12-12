#ifndef REACT_H
#define REACT_H

#include "types.h"
#include "mobyutil.h"

typedef struct reactVars { // 0x80
	/* 0x00 */ s32 flags;
	/* 0x04 */ s32 lastReactFrame;
	/* 0x08 */ moby *pInfectionMoby;
	/* 0x0c */ float acidDamage;
	/* 0x10 */ char eternalDeathCount;
	/* 0x11 */ char doHotSpotChecks;
	/* 0x12 */ char unchainable;
	/* 0x13 */ char isShielded;
	/* 0x14 */ char state;
	/* 0x15 */ char deathState;
	/* 0x16 */ char deathEffectState;
	/* 0x17 */ char deathStateType;
	/* 0x18 */ s8 knockbackRes;
	/* 0x19 */ char padC;
	/* 0x1a */ char padD;
	/* 0x1b */ char padE;
	/* 0x1c */ char padF;
	/* 0x1d */ char padG;
	/* 0x1e */ char padH;
	/* 0x1f */ char padI;
	/* 0x20 */ float minorReactPercentage;
	/* 0x24 */ float majorReactPercentage;
	/* 0x28 */ float deathHeight;
	/* 0x2c */ float bounceDamp;
	/* 0x30 */ s32 deadlyHotSpots;
	/* 0x34 */ float curUpGravity;
	/* 0x38 */ float curDownGravity;
	/* 0x3c */ float shieldDamageReduction;
	/* 0x40 */ float damageReductionSameOClass;
	/* 0x44 */ s32 deathCorn;
	/* 0x48 */ s32 deathType;
	/* 0x4c */ s16 deathSound;
	/* 0x4e */ s16 deathSound2;
	/* 0x50 */ float peakFrame;
	/* 0x54 */ float landFrame;
	/* 0x58 */ float drag;
	/* 0x5c */ u16 effectStates;
	/* 0x5e */ u16 effectPrimMask;
	/* 0x60 */ u16 effectTimers[16];
} reactVars_t;

#endif
