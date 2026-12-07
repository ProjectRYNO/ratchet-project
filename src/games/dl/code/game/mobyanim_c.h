#ifndef MOBYANIM_C_H
#define MOBYANIM_C_H

#include "vector.h"

struct MobyAnimInfo;
struct MobyInstance;

struct MobySeq { // 0x20
	/* 0x00 */ BSphere bSphere;
	/* 0x10 */ unsigned char frameCnt;
	/* 0x11 */ signed char sound;
	/* 0x12 */ unsigned char trigsCnt;
	/* 0x13 */ unsigned char pad;
	/* 0x14 */ short *trigs;
	/* 0x18 */ MobyAnimInfo *animInfo;
	/* 0x1c */ void *frameData;
};

struct JointCacheEntry { // 0x8
	/* 0x00 */ MobyInstance *pMoby;
	/* 0x04 */ unsigned short jointIndex;
	/* 0x06 */ unsigned char jointCnt;
	/* 0x07 */ unsigned char deleted;
};

#endif
