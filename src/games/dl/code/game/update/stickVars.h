#ifndef UPDATE_STICK_VARS_H
#define UPDATE_STICK_VARS_H

#include "../mobyutil.h"

typedef struct stickVars {
	/* 0x00 */ vec4 jointSpacePos;
	/* 0x10 */ vec4 hitNormal;
	/* 0x20 */ vec4 vel;
	/* 0x30 */ moby *pTarget;
	/* 0x34 */ moby *pTarget2;
	/* 0x38 */ s16 jointIdx;
	/* 0x3a */ s16 sTimer01;
	/* 0x3c */ s16 sTimer02;
	/* 0x3e */ s8 volumeIdx;
	/* 0x3f */ u8 effectTimer;
} stickVars_t;

#endif
