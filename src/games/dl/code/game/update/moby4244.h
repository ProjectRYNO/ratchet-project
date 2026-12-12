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

struct Hero;
struct MobyInstance;

typedef struct update4244 { // 0x70
	/* 0x00 */ vec4 barrelPosTop;
	/* 0x10 */ vec4 fireDir;
	/* 0x20 */ vec4 vAimPos;
	/* 0x30 */ vec4 targetPos;
	/* 0x40 */ s16 elecTimer;
	/* 0x42 */ s16 M4244_ButtonTimer;
	/* 0x44 */ s32 actuatorIdx;
	/* 0x48 */ Hero *pUser;
	/* 0x4c */ u32 targetUid;
	/* 0x50 */ s32 M4244_PointLight;
	/* 0x54 */ s16 M4244_FireFromTopBarrel;
	/* 0x56 */ s16 M4244_OutAmmoFirstTime;
	/* 0x58 */ float M4244_ScopeAng1;
	/* 0x5c */ s32 offButtonTimer;
	/* 0x60 */ MobyInstance *pTarget;
	/* 0x64 */ MobyInstance *pOtherGun;
	/* 0x68 */ u8 cIsMainGun;
	/* 0x69 */ char cpad[3];
	/* 0x6c */ s32 ipad[1];
} update4244_t;
#endif
