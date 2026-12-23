#ifndef CAMERA_H
#define CAMERA_H

#include "vector.h"
#include "mobyutil.h"

typedef struct { // 0x14
	/* 0x00 */ float azimuth;
	/* 0x04 */ float elevation;
	/* 0x08 */ float radius;
	/* 0x0c */ float rotY;
	/* 0x10 */ float rotZ;
} Polar;

typedef struct { // 0xc
	/* 0x0 */ float azimuth;
	/* 0x4 */ float elevation;
	/* 0x8 */ float radius;
} PolarSm;

typedef struct { // 0x10
	/* 0x0 */ float strength;
	/* 0x4 */ float adjust;
	/* 0x8 */ int time;
	/* 0xc */ int div;
} CameraShake;

struct CameraControlActivation { // 0x10
	/* 0x0 */ int activationType;
	/* 0x4 */ float blendSpeed;
	/* 0x8 */ unsigned char priority;
	/* 0x9 */ unsigned char activate;
	/* 0xa */ short deactivate;
	/* 0xc */ short repCam;
	/* 0xe */ short orgCam;
};

struct UpdateCam { // 0xb0
	/* 0x00 */ mtx3 mtx;
	/* 0x30 */ vec4 pos;
	/* 0x40 */ vec4f rot;
	/* 0x50 */ Polar pol;
	/* 0x64 */ vec3 lPos;
	/* 0x70 */ void *control;
	/* 0x74 */ CameraControlActivation activation;
	/* 0x84 */ short importCameraIdx;
	/* 0x86 */ short type;
	/* 0x88 */ unsigned char subType;
	/* 0x89 */ unsigned char bumped;
	/* 0x8a */ short bumpOff;
	/* 0x8c */ short funcIdx;
	/* 0x8e */ short active;
	/* 0x90 */ float fov;
	/* 0x94 */ int gameCamIdx;
	/* 0x98 */ float prevExternalMoveZ;
	/* 0x9c */ int pad[2];
};

struct SUB_RETICULE { // 0x40
	/* 0x00 */ vec4 targetPos;
	/* 0x10 */ float scale;
	/* 0x14 */ int rgba;
	/* 0x18 */ int fxTex;
	/* 0x1c */ float rotAmt;
	/* 0x20 */ moby *pMoby;
	/* 0x24 */ unsigned char type;
	/* 0x25 */ unsigned char cameraIndex;
	/* 0x26 */ short segments;
	/* 0x28 */ float segment_rot;
	/* 0x2c */ int draw_style;
	/* 0x30 */ float retX;
	/* 0x34 */ float retY;
	/* 0x38 */ float retWidth;
	/* 0x3c */ float retHeight;
};

struct RETICULE { // 0x390
	/* 0x000 */ SUB_RETICULE instance[14];
	/* 0x380 */ int numActive;
	/* 0x384 */ int pad[3];
};

struct CAMERA { // 0x1d0
	/* 0x000 */ mtx4 rMtx;
	/* 0x040 */ mtx4 fMtx;
	/* 0x080 */ mtx4 nfMtx;
	/* 0x0c0 */ mtx4 hMtx;
	/* 0x100 */ mtx4 hsMtx;
	/* 0x140 */ vec4 pos;
	/* 0x150 */ vec4f rot;
	/* 0x160 */ mtx3 uMtx;
	/* 0x190 */ mtx4 uvMtx;
};

struct ImportCamera { // 0x20
	/* 0x00 */ vec3 pos;
	/* 0x0c */ int type;
	/* 0x10 */ vec3 rot;
	/* 0x1c */ void *pVar;
};

struct cameraShared { // 0x20
	/* 0x00 */ float leadStrength;
	/* 0x04 */ void *pCam;
	/* 0x08 */ spherelink sphereVolume;
	/* 0x0c */ int cuboidVolume;
	/* 0x10 */ cylinderlink cylinderVolume;
	/* 0x14 */ int pathLink;
	/* 0x18 */ float focusHeight;
	/* 0x1c */ unsigned char priority;
	/* 0x1d */ unsigned char blendTypeIn;
	/* 0x1e */ unsigned char blendTypeOut;
	/* 0x1f */ unsigned char activationType;
};

typedef int grindlink;

struct camera3 { // 0x40
	/* 0x00 */ cameraShared s;
	/* 0x20 */ int camPath;
	/* 0x24 */ grindlink indexPath;
	/* 0x28 */ int camRefPath;
	/* 0x2c */ int indexRefPath;
	/* 0x30 */ int followType;
	/* 0x34 */ short inited;
	/* 0x36 */ short dir;
	/* 0x38 */ float closestOfs;
	/* 0x3c */ char grindZip;
	/* 0x3d */ char pad[3];
};

union CamCtrl { // 0x280
	/* 0x000 */ unsigned char data[640];
};

/* retail render camera at the Camera label: position, rotation and camera matrix lead the 0xc0-byte object */
struct RenderCameraView {
	/* 0x00 */ vec4 pos;
	/* 0x10 */ vec4 rot;
	/* 0x20 */ mtx3 uMtx;
};
extern RenderCameraView Camera __asm__("Camera");

extern vec4 GameCameraPos[4] __asm__("GameCameraPos");
extern RETICULE Reticule __asm__("Reticule");
extern UpdateCam BackupCam[4] __asm__("BackupCam");
extern UpdateCam UpdateCams[4][48] __asm__("UpdateCams");
extern void *CamPostUpdRoutines[4][16] __asm__("CamPostUpdRoutines");
extern int CamPostUpdRoutineCnt[4] __asm__("CamPostUpdRoutineCnt");
extern CamCtrl CamControls[4][3] __asm__("CamControls");
extern ImportCamera *ImportCameras __asm__("ImportCameras");
extern unsigned char UpdateCamsUsed[4][48] __asm__("UpdateCamsUsed");
extern moby *g_CameraIgnoreMobys[16] __asm__("g_CameraIgnoreMobys");

#endif
