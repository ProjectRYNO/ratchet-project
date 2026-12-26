#ifndef GUI_H
#define GUI_H

#include "graphicObjects.h"

typedef float PARAMETRIC_TIME;

enum eInterpolationType {
	LINEAR = 0,
	SLERP = 1,
	DISCRETE = 2
};

struct GuiBehavior {
	/* 0x0 */ unsigned char mAlive;
	unsigned char pad[3];
	/* 0x4 */ void *__vtable;
};

struct iBehavior : GuiBehavior {
};

struct KeyFrameDataNode {
	/* 0x00 */ KeyFrameDataNode *pNextKeyFrameDataNode;
	/* 0x04 */ KeyFrameDataNode *pPrevKeyFrameDataNode;
	/* 0x08 */ PARAMETRIC_TIME keyTime;
	/* 0x0c */ float x;
	/* 0x10 */ float y;
	/* 0x14 */ float z;
	/* 0x18 */ float w;
};

struct KeyFramerData {
	/* 0x00 */ KeyFramerData *pNextKeyFramerData;
	/* 0x04 */ KeyFramerData *pFirstKeyFramerData;
	/* 0x08 */ unsigned int mUniqueId;
	/* 0x0c */ KeyFrameDataNode *mpFirstKeyFrameDataNode;
	/* 0x10 */ unsigned int mNumberOfKeys;
	/* 0x14 */ eInterpolationType InterpolationType;
};

struct KeyFrameDataParser : iBehavior {
	/* 0x08 */ KeyFramerData *mKeyFrameData;
	/* 0x0c */ PARAMETRIC_TIME mInitialParametricTime;
};

struct ConstantBlockSizeMemoryManager {
	/* 0x00 */ unsigned char *mpStaticBlock;
	/* 0x04 */ unsigned int mHeapSize;
	/* 0x08 */ unsigned int mAllocSize;
	/* 0x0c */ unsigned int mUsed;
	/* 0x10 */ unsigned int mCurrentlyAllocated;
	/* 0x14 */ void **mFreeList;
};

struct TestKeyFramer : iBehavior {
	/* 0x08 */ int mTime;
	/* 0x0c */ int mLength;
	/* 0x10 */ int mTimeDirection;
};

struct HermiteTimeEnvelope : iBehavior {
	/* 0x08 */ float mM0;
	/* 0x0c */ float mM1;
};

struct SimpleKeyFramer : iBehavior {
	/* 0x08 */ float data[4][2];
	/* 0x28 */ Channel4f *mTimeChannel;
	/* 0x2c */ ConstantBlockSizeMemoryManager *mpChannelPoolManager;
};

struct iInterpolator3f {
	/* 0x0 */ void *__vtable;
};

struct LinearInterpolator3f : iInterpolator3f {
};

struct LinearColorInterpolator3f : iInterpolator3f {
};

#endif
