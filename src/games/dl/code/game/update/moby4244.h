#ifndef UPDATE_MOBY4244_H
#define UPDATE_MOBY4244_H

#include "../vector.h"

// dltypes.txt:6124; ghidra-layout.
typedef struct { // 0x18
    /* 0x00 */ float maxYaw;
    /* 0x04 */ float maxElv;
    /* 0x08 */ float maxRange;
    /* 0x0c */ float scaleElv;
    /* 0x10 */ float scaleAng;
    /* 0x14 */ float blendFactorLimit;
} Weapon_ThirdPerson;

struct tNW_GadgetEventMessage { // 0x28
	/* 0x00 */ short gadgetId;
	/* 0x02 */ unsigned char playerIndex;
	/* 0x03 */ unsigned char gadgetEventType;
	/* 0x04 */ unsigned char extraData;
	/* 0x08 */ int activeTime;
	/* 0x0c */ unsigned int targetUID;
	/* 0x10 */ vec3 firingLoc;
	/* 0x1c */ vec3 targetDir;
};

#endif
