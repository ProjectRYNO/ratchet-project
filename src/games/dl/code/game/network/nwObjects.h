#ifndef NETWORK_NWOBJECTS_H
#define NETWORK_NWOBJECTS_H

#include "types.h"
#include "../vector.h"

// Recovered data layouts from dltypes.txt and the prototype sources.
// Sizes/offsets use the PS2 ABI. See DOCS/types/RECOVERED_TYPES.md.

// dltypes.txt:3244; prototype-layout.
typedef struct { // 0x18c
    /* 0x000 */ short int maxAmmo[20];
    /* 0x028 */ float metersPerSecond[20];
    /* 0x078 */ float shotsPerSecond[20];
    /* 0x0c8 */ float gadgetDamage1[20];
    /* 0x118 */ float gadgetDamage2[20];
    /* 0x168 */ float kBuggyDriverDamage;
    /* 0x16c */ float kBuggyPassengerDamage;
    /* 0x170 */ float M4222_DAMAGE_HP;
    /* 0x174 */ float kMineBomberDamage;
    /* 0x178 */ float M4290_FireDamage;
    /* 0x17c */ int check1;
    /* 0x180 */ int check2;
    /* 0x184 */ int check3;
    /* 0x188 */ int check4;
} tGadgetConstants;

// dltypes.txt:15975; prototype-layout.
typedef struct { // 0x30c
    /* 0x000 */ int kEnableChecksum;
    /* 0x004 */ int kEnableCDChecksum;
    /* 0x008 */ int kEnableChecksumMsgs;
    /* 0x00c */ int kChecksumBlocks[192];
} tChecksumConstants;

// Complete PS2 player layouts from dltypes.txt; retail accesses checked by Guber callers.

typedef struct nwPlayerPadInputMessage { // 0x98, PS2 ABI
	/* 0x00 */ s32 cameraRot[4];
	/* 0x10 */ u16 playerPos[3];
	/* 0x16 */ u8 sequenceNum;
	/* 0x17:0 */ u8 stateAndRotFlag : 1;
	/* 0x17:1 */ u8 playerIndex : 1;
	/* 0x17:2 */ u8 flags : 2;
	/* 0x17:4 */ u8 framesWithButtonDiffs : 4;
	/* 0x18 */ u8 pad_data[128];
} nwPlayerPadInputMessage_t;

typedef struct nwPlayerWarpMessage { // 0x20, PS2 ABI
	/* 0x00 */ char netPlayerIndex;
	/* 0x01 */ char dontKillMeInBaseHack;
	/* 0x02 */ char resetPadRing;
	/* 0x03 */ char playerSeq;
	/* 0x04 */ vec3 playerPos;
	/* 0x10 */ vec3 playerRot;
	/* 0x1c */ s16 state;
	/* 0x1e */ char isResurrecting;
} nwPlayerWarpMessage_t;

typedef struct nwPlayerData { // 0xc0, PS2 ABI
	/* 0x00 */ vec4 vPosition;
	/* 0x10 */ vec3 vRotation;
	/* 0x1c */ s32 timeStamp;
	/* 0x20 */ vec4 vIdealVec;
	/* 0x30 */ s32 idealVecTime;
	/* 0x34 */ s32 accountId;
	/* 0x38 */ u32 UID;
	/* 0x3c */ s32 playerType;
	/* 0x40 */ s32 playerTeam;
	/* 0x44 */ float hitPoints;
	/* 0x48 */ s32 handGadget;
	/* 0x4c */ s32 lastKeepAlive;
	/* 0x50 */ s32 remoteTarget;
	/* 0x54 */ s32 playerIndex;
	/* 0x58 */ s32 cameraElevationSettings[3];
	/* 0x64 */ s32 cameraAzimuthSettings[3];
	/* 0x70 */ s32 cameraRotationSettings[3];
	/* 0x7c */ s32 rank[6];
	/* 0x94 */ unsigned char cGadgetLevel[32];
	/* 0xb4 */ u32 updated;
	/* 0xb8 */ u16 gadgetsWithAmmo;
	/* 0xba */ u16 fpsMode;
	/* 0xbc */ u8 flags;
} nwPlayerData_t;

typedef struct nwPlayerPadInputMessageListElem { // 0xa4, PS2 ABI
	/* 0x00 */ nwPlayerPadInputMessage_t msg;
	/* 0x98 */ struct nwPlayerPadInputMessageListElem *pNext;
	/* 0x9c */ struct nwPlayerPadInputMessageListElem *pPrev;
	/* 0xa0 */ u8 inUse;
} nwPlayerPadInputMessageListElem_t;

struct tNW_Player { // 0xad0, PS2 ABI
	/* 0x000 */ s32 netClientIndex;
	/* 0x004 */ nwPlayerData_t *pNetPlayerData;
	/* 0x008 */ s16 bLocal;
	/* 0x00a */ s16 bSpawned;
	/* 0x00c */ s16 bGiveMeTheDasBoot;
	/* 0x00e */ s16 bCallbackCalled;
	/* 0x010 */ s32 latency;
	/* 0x014 */ u32 flags;
	/* 0x018 */ char accountName[32];
	/* 0x038 */ nwPlayerWarpMessage_t warpMessage;
	/* 0x058 */ nwPlayerPadInputMessageListElem_t padMessageElems[16];
	/* 0xa98 */ unsigned char padMessageCurDecodePos;
	/* 0xa99 */ unsigned char activePadFrame;
	/* 0xa9c */ s32 lastActiveSeqNum;
	/* 0xaa0 */ s32 numBufferedPadMessageElems;
	/* 0xaa4 */ s32 receivedActivePadMsgFrame;
	/* 0xaa8 */ unsigned char pullBack;
	/* 0xaa9 */ signed char jitterThrottleFrames;
	/* 0xaaa */ unsigned char numConseqSkips;
	/* 0xaac */ nwPlayerPadInputMessageListElem_t *pActivePadMsg;
	/* 0xab0 */ nwPlayerPadInputMessageListElem_t *pPadMsgListTail;
	/* 0xab4 */ u8 padFrame[20];
	/* 0xac8 */ s32 homeBaseIndex;
	/* 0xacc */ s32 homeNodeIndex;
};

// Recovered network object/message types from dltypes.txt.
typedef struct { // 0x10
    /* 0x0 */ unsigned int MinUpdateInterval;
    /* 0x4 */ int ErrorThresholdType;
    /* 0x8 */ union {
        /* 0x8 */ float ErrorThresholdMagnitude;
        /* 0x8 */ int (*pfThresholdCallback)(void);
    } ThresholdData;
    /* 0xc */ char TransportFlags;
} NetTypeBroadcastSchedule;

typedef struct { // 0x44
    /* 0x00 */ unsigned char StructureIndex;
    /* 0x01 */ unsigned char FilterType;
    /* 0x02 */ unsigned char LifespanType;
    /* 0x03 */ unsigned char LatencyCritical;
    /* 0x04 */ int OwnerClientIndex;
    /* 0x08 */ int CreatorClientIndex;
    /* 0x0c */ char Name[16];
    /* 0x1c */ char *CurrentObjectData;
    /* 0x20 */ char *LastGlobalObjectDataUpdate;
    /* 0x24 */ unsigned int HiFieldChangeSet;
    /* 0x28 */ unsigned int LoFieldChangeSet;
    /* 0x2c */ unsigned int TimeOfExpiration;
    /* 0x30 */ unsigned int MaxUpdateInterval;
    /* 0x34 */ unsigned int TimeOfLastGlobalUpdate;
    /* 0x38 */ unsigned int *TimeOfLastClientUpdate;
    /* 0x3c */ unsigned int *TimeOfLastClientFieldUpdate;
    /* 0x40 */ void *LocalUserData;
} NetTypeObject;

typedef struct { // 0x58
    /* 0x00 */ int numPlayers;
    /* 0x04 */ int accountID;
    /* 0x08 */ int partyID;
    /* 0x0c */ int extraPartySlots;
    /* 0x10 */ int rank[6];
    /* 0x28 */ short int team[2];
    /* 0x2c */ union { short int skin[2]; unsigned char skinBytes[2][2]; }; // byte view used by the join handler
    /* 0x30 */ char name[2][16];
    /* 0x50 */ char clanTag[8];
} tNW_ClientJoinMessage;

typedef struct { // 0x20
    /* 0x00 */ int playerIndex;
    /* 0x04 */ unsigned char team;
    /* 0x05 */ unsigned char skin;
    /* 0x06 */ unsigned char state;
    /* 0x07 */ char name[16];
    /* 0x17 */ char clanTag[8];
} tNW_PlayerSetupMessage;

typedef struct { // 0xf8
    /* 0x00 */ int status;
    /* 0x04 */ unsigned char joiningClient;
    /* 0x05 */ char name[10][16];
    /* 0xa5 */ char clanTag[10][8];
} tNW_JoinResponseMessage;

typedef struct { // 0x10
    /* 0x0 */ int gameRules;
    /* 0x4 */ int gameType;
    /* 0x8 */ int gameTimeEnd;
    /* 0xc */ int playerNamesOn;
} mpGameInitSettings;


#endif
