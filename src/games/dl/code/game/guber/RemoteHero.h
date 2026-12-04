#ifndef GUBER_REMOTEHERO_H
#define GUBER_REMOTEHERO_H

#include "Hero.h"

struct CamBlenderPolarQuat { // 0x70
	/* 0x00 */ PolarSm orgPol;
	/* 0x0c */ int interpFrames;
	/* 0x10 */ float interpMaxInv;
	/* 0x14 */ int reqInterpFrames;
	/* 0x20 */ vec4 fwd;
	/* 0x30 */ vec4 up;
	/* 0x40 */ quat orgQuat;
	/* 0x50 */ vec4 pos;
	/* 0x60 */ quat q;
};

struct CamBlenderPosQuat { // 0x60
	/* 0x00 */ float quatInterpFac;
	/* 0x04 */ float quatInterpAdd;
	/* 0x08 */ float reqQuatInterpAdd;
	/* 0x0c */ float reqQuatInterpInit;
	/* 0x10 */ float posInterpFac;
	/* 0x14 */ float posInterpAdd;
	/* 0x18 */ float reqPosInterpAdd;
	/* 0x1c */ float reqPosInterpInit;
	/* 0x20 */ quat orgQuat;
	/* 0x30 */ vec4 orgPos;
	/* 0x40 */ vec4 pos;
	/* 0x50 */ quat q;
};

struct CamBlenderData { // 0xd0
	/* 0x00 */ CamBlenderPosQuat posData;
	/* 0x60 */ CamBlenderPolarQuat polarData;
};

struct CamBlender { // 0xe0
	/* 0x00 */ short state;
	/* 0x02 */ unsigned char type;
	/* 0x03 */ unsigned char reqType;
	/* 0x10 */ CamBlenderData blendData;
};

struct CameraExternal { // 0x10
	/* 0x0 */ vec4 move;
};

struct CameraFov { // 0x30
	/* 0x00 */ float speed;
	/* 0x04 */ float ideal;
	/* 0x08 */ float actual;
	/* 0x0c */ float gain;
	/* 0x10 */ float damp;
	/* 0x14 */ float limit;
	/* 0x18 */ unsigned char changeType;
	/* 0x19 */ unsigned char state;
	/* 0x1a */ short timer;
	/* 0x1c */ float timerInv;
	/* 0x20 */ float init;
	/* 0x24 */ float pad[3];
};

struct CameraHeroData { // 0x160
	/* 0x000 */ mtx4 mtx;
	/* 0x040 */ vec4 pos;
	/* 0x050 */ vec4f rot;
	/* 0x060 */ vec4 cg;
	/* 0x070 */ vec4 moveActualFromExternal;
	/* 0x080 */ vec4 groundGravity;
	/* 0x090 */ vec4 jumpGravity;
	/* 0x0a0 */ vec4 sphereCenter;
	/* 0x0b0 */ mtx3 fpsCamMtx;
	/* 0x0e0 */ vec4 fpsCamPos;
	/* 0x0f0 */ MobyInstance *pMoby;
	/* 0x0f4 */ MobyInstance *vehicleMoby;
	/* 0x0f8 */ MobyInstance *groundMoby;
	/* 0x0fc */ int desiredCam;
	/* 0x100 */ int state;
	/* 0x104 */ int stateType;
	/* 0x108 */ int previousState;
	/* 0x10c */ float moveSpeed;
	/* 0x110 */ float moveSpeed2D;
	/* 0x114 */ float groundDist;
	/* 0x118 */ float groundWaterHeight;
	/* 0x11c */ int groundOnGood;
	/* 0x120 */ short groundOffAny;
	/* 0x122 */ short groundOffGood;
	/* 0x124 */ short groundMagnetic;
	/* 0x126 */ short lockOnStrafing;
	/* 0x128 */ short jumpFramesToLand;
	/* 0x12a */ unsigned char jumpDescend;
	/* 0x12b */ unsigned char critterMode;
	/* 0x12c */ unsigned char multiplayer;
	/* 0x12d */ unsigned char fpsActive;
	/* 0x12e */ unsigned char hotSpotLava;
	/* 0x12f */ unsigned char hotSpotDeathSand;
	/* 0x130 */ unsigned char hotSpotQuickSand;
	/* 0x131 */ unsigned char hotSpotIceWater;
	/* 0x132 */ unsigned char hotSpotWater;
	/* 0x133 */ unsigned char aiFollowingMe;
	/* 0x134 */ PAD *pPad;
	/* 0x138 */ MobyInstance *pSwingTargetMoby;
	/* 0x13c */ float swingForwardAng;
	/* 0x140 */ float swingIdealRadius;
	/* 0x144 */ int timersLedgeCamAdj;
	/* 0x148 */ float ledgeWallAngZ;
	/* 0x14c */ int EOPtime;
	/* 0x150 */ Path *pPath;
	/* 0x154 */ int pad[3];
};

struct CameraStatics { // 0xf0
	/* 0x00 */ vec3 heroNoJump;
	/* 0x0c */ float heroLastZ;
	/* 0x10 */ float heroLastZSpeed;
	/* 0x20 */ vec4 heroUp;
	/* 0x30 */ vec4 heroUpActual;
	/* 0x40 */ vec4 heroUpLast;
	/* 0x50 */ vec4 heroUpSpeed;
	/* 0x60 */ vec4 heroLastPos;
	/* 0x70 */ vec4 heroMoveVec;
	/* 0x80 */ vec4 heroMoveVec2D;
	/* 0x90 */ vec4 heroMoveVecUp;
	/* 0xa0 */ float heroSpeed;
	/* 0xa4 */ float heroSpeed2D;
	/* 0xa8 */ float heroSpeedUp;
	/* 0xac */ float heroLastRotZ[5];
	/* 0xc0 */ int hotspot;
	/* 0xc4 */ moby *pCamColl;
	/* 0xc8 */ float fadeSpeed;
	/* 0xcc */ float fadeIdeal;
	/* 0xd0 */ int fadeTimer;
	/* 0xd4 */ float flashInSpeed;
	/* 0xd8 */ float flashOutSpeed;
	/* 0xdc */ float flashIdeal;
	/* 0xe0 */ int flashTimer;
	/* 0xe4 */ moby *boss;
	/* 0xe8 */ int bossTimer;
};

struct CameraWidget { // 0x14
	/* 0x00 */ UpdateCam *pCam;
	/* 0x04 */ moby *semaphore;
	/* 0x08 */ float closest;
	/* 0x0c */ float interp;
	/* 0x10 */ void *preFunc;
};

struct GAMECAMERA { // 0x470
	/* 0x000 */ vec4 pos;
	/* 0x010 */ vec4f rot;
	/* 0x020 */ CameraShake shake;
	/* 0x030 */ CameraShake shakeFwd;
	/* 0x040 */ CameraShake shakeTilt;
	/* 0x050 */ UpdateCam *pCurrentUpdCam;
	/* 0x054 */ UpdateCam *pLastUpdCam;
	/* 0x060 */ CameraStatics camStatics;
	/* 0x150 */ CameraHeroData camHeroData;
	/* 0x2b0 */ CamBlender blender;
	/* 0x390 */ mtx3 uMtx;
	/* 0x3c0 */ mtx4 bsMtx;
	/* 0x400 */ CameraWidget widget;
	/* 0x420 */ CameraExternal external;
	/* 0x430 */ CameraFov fov;
	/* 0x460 */ int CamUnderWater;
	/* 0x464 */ int camTimer;
	/* 0x468 */ int disableBlendTimer;
};

struct RemoteHero : Hero { // 0x3ab0
	/* 0x2fe0 */ GAMECAMERA DummyCamera;
	/* 0x3450 */ PAD RemotePad;
	/* 0x3a10 */ unsigned char completedEnoughUpdates;
	/* 0x3a11 */ unsigned char rotOutOfSyncLastUpdate;
	/* 0x3a12 */ unsigned char padFrameChunksReceived;
	/* 0x3a13 */ unsigned char posOutOfSyncLastUpdate;
	/* 0x3a14 */ unsigned char stateAtSyncFrame;
	/* 0x3a20 */ vec4 receivedSyncPos;
	/* 0x3a30 */ vec4 posAtSyncFrame;
	/* 0x3a40 */ vec4 syncPosDifference;
	/* 0x3a50 */ vec4f receivedSyncRot;
	/* 0x3a60 */ vec4f rotAtSyncFrame;
	/* 0x3a70 */ float interpVel;
	/* 0x3a74 */ float syncRotDifference;
	/* 0x3a78 */ int flags;
	/* 0x3a7c */ int sequenceIdOfSyncData;
	/* 0x3a80 */ int receivedState;
	/* 0x3a90 */ vec4 remoteCorrectionVel;
	/* 0x3aa0 */ float remoteCorrectionRotVel;
	/* 0x3aa4 */ unsigned char syncFrameOffset;
};

#endif
