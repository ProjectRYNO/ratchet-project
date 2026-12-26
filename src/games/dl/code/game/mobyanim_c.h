#ifndef MOBYANIM_C_H
#define MOBYANIM_C_H

#include "vector.h"

struct MoveAnimData;
struct MobyInstance;

struct MobyReactAnim { // 0x20
	/* 0x00 */ unsigned char animType;
	/* 0x01 */ unsigned char startFrame;
	/* 0x02 */ unsigned char endFrame;
	/* 0x03 */ unsigned char cpad;
	/* 0x04 */ float drag_mps;
	/* 0x08 */ float xySpeed_mps;
	/* 0x0c */ float zSpeed_mps;
	/* 0x10 */ float upGrav_mps;
	/* 0x14 */ float downGrav_mps;
	/* 0x18 */ float peakFrame;
	/* 0x1c */ float landFrame;
};

struct MobyAnimInfo { // 0x8
	/* 0x0 */ MobyReactAnim *reactData;
	/* 0x4 */ MoveAnimData *auxData;
};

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

struct MobyAnimLayer { // 0x20; existing external type name retained
	/* 0x00 */ MobySeq *animSeq;
	/* 0x04 */ float animSeqT;
	/* 0x08 */ float animSpeed;
	/* 0x0c */ s16 animIScale;
	/* 0x0e */ s16 poseCacheEntryIndex;
	/* 0x10 */ MobyAnimLayer *nextLayer;
	/* 0x14 */ u8 animSeqId;
	/* 0x15 */ u8 animFlags;
	/* 0x16 */ u8 animJointIndexA;
	/* 0x17 */ u8 animJointIndexB;
	/* 0x18 */ float blendWeight;
	/* 0x1c */ float blendFade;
};

struct JointCacheEntry { // 0x8
	/* 0x00 */ MobyInstance *pMoby;
	/* 0x04 */ unsigned short jointIndex;
	/* 0x06 */ unsigned char jointCnt;
	/* 0x07 */ unsigned char deleted;
};

#endif
