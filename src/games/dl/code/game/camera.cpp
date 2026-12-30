#include "common.h"
#include "game_section.h"
#include "fastfunc.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mobyutil.h"
#include "draw.h"
#include "camera.h"
#include "guber/RemoteHero.h"
#include "path.h"

/* camera function table; its dltypes type is unknown */
struct CamClassDef {
	/* 0x00 */ void *unk00;
	/* 0x04 */ int (*activationCheck)(UpdateCam *pCam, UpdateCam *pCompare);
	/* 0x08 */ void (*setup)(UpdateCam *);
	/* 0x0c */ void (*update)(UpdateCam *);
	/* 0x10 */ void (*exit)(UpdateCam *);
};
extern GAMECAMERA GameCamera[4] __asm__("GameCamera");
extern CamClassDef CamClassDefs[] __asm__("D_003F0F00");
void Camera_UpdateFog(vec4 &) __asm__("Camera_UpdateFog");
void Camera_DestroyReticule(moby *) __asm__("Camera_DestroyReticule");
void HandleCameraUnderWaterOverlay(int) __asm__("HandleCameraUnderWaterOverlay");
void Camera_DeactivateCurrent(int) __asm__("Camera_DeactivateCurrent");
void Camera_CopyLastPolarToQuat(int) __asm__("Camera_CopyLastPolarToQuat");
UpdateCam *Camera_FindCameraOfType(int, int) __asm__("Camera_FindCameraOfType");
void Camera_Exit(UpdateCam *) __asm__("Camera_Exit");
void Camera_runSetupToNewCam(UpdateCam *) __asm__("Camera_runSetupToNewCam");
Hero *GB_GetLocalHeroFromSlot(int) __asm__("GB_GetLocalHeroFromSlot");
void UpdateCameraData(Hero *) __asm__("UpdateCameraData");
void Camera_UpdateHeroInfo(int, bool) __asm__("Camera_UpdateHeroInfo");
void Camera_resetToFollow(int, bool) __asm__("Camera_resetToFollow");
extern MobyInstance *MobyInstances __asm__("MobyInstances");
extern PAD *pPad0 __asm__("pPad0");

extern ViewContext VC __asm__("VC");
float FastSin(float) __asm__("FastSin");
float FastCos(float) __asm__("FastCos");
float FastSubRots(float, float) __asm__("FastSubRots");
float FastAddRots(float, float) __asm__("FastAddRots");
void UpdateViewContext() __asm__("UpdateViewContext");
moby *Spawn_Moby1007(vec4 &, int) __asm__("Spawn_Moby1007");
void DeleteMoby(moby *) __asm__("DeleteMoby");
/* g_nwInfo must be > 8 bytes so it is not treated as small data (lui $3 / lw $2 pattern) */
struct NetInfo {
	/* 0x00 */ int NumLocalPlayers;
	/* 0x04 */ int pad[3];
};
extern NetInfo g_nwInfo __asm__("D_172174");
extern int gFrameHz __asm__("gFrameHz");
void Camera_InitFovSystem(int) __asm__("Camera_InitFovSystem");
void Camera_handleCollWithHero(int, UpdateCam *) __asm__("Camera_handleCollWithHero");
float Cam_InterpAngles(float, float, float *, float, float, float) __asm__("Cam_InterpAngles");
float Cam_InterpValues(float, float, float *, float, float, float) __asm__("Cam_InterpValues");


struct NetInfoFov {
	/* 0x00 */ int unk00[5];
	/* 0x14 */ int NumLocalPlayers;
	/* 0x18 */ int unk18[0x10];
};
extern NetInfoFov g_nwInfoFov __asm__("g_nwInfo");
int FastDecTimer(short &) __asm__("FastDecTimer___dupe2");
float MB_CosineInterpolate(float, float, float) __asm__("MB_CosineInterpolate");
void Camera_UpdateFov(int) __asm__("Camera_UpdateFov");

void Camera_CopyLastQuatToPolar(int) __asm__("Camera_CopyLastQuatToPolar");

void Camera_SetFov(int, float, int, int, float, float, float) __asm__("Camera_SetFov");

void FastMemCopy16(void *, void *, int) __asm__("FastMemCopy16");
void BackupCurrentCam(int) __asm__("BackupCurrentCam");
void ExecuteCamPostUpdFuncs(int) __asm__("ExecuteCamPostUpdFuncs");

/* declared with a small-data size so GCC materializes the address whole (la), as retail does; the array has 4 entries */
extern int CamPostUpdRoutineCntLa[1] __asm__("CamPostUpdRoutineCnt");
int Camera_BlendCamsPosQuat(UpdateCam *, CamBlenderPosQuat *) __asm__("Camera_BlendCamsPosQuat");
int Camera_BlendCamsPolQuat(UpdateCam *, CamBlenderPolarQuat *) __asm__("Camera_BlendCamsPolQuat");
void Camera_BlendCams(UpdateCam *) __asm__("Camera_BlendCams");
/* declared with a small-data size so GCC materializes their addresses whole (la), as retail does; each has 4 entries */
extern float ScreenFade[1] __asm__("ScreenFade");
extern float ScreenFlash[1] __asm__("ScreenFlash");
float Delt(float &, float, float) __asm__("Delt");
int FastDecTimer(int &) __asm__("FastDecTimer");
void Camera_HandleScreenFade(int) __asm__("Camera_HandleScreenFade");
void Camera_HandleScreenFlash(int) __asm__("Camera_HandleScreenFlash");



int Camera_ActivationCheckPriority(int, UpdateCam *, UpdateCam *) __asm__("Camera_ActivationCheckPriority");
void Camera_switchToNewCam(UpdateCam *, bool) __asm__("Camera_switchToNewCam");
int UpdateAllCameras(int) __asm__("UpdateAllCameras");

































void Camera_CopyGameCameraToRenderCamera(int cameraIndex) __asm__("Camera_CopyGameCameraToRenderCamera");

void Camera_Pos2Polar3d(PolarSm &, vec4 &, vec4 &, vec4 &, vec4 &, vec4 &) __asm__("Camera_Pos2Polar3d");
void Camera_InitBlenderPolarHero(int) __asm__("Camera_InitBlenderPolarHero");
void SetFromMat3(quat *pQuat, mtx3 &m) __asm__("SetFromMat3");

static inline vec4 vec4Normal(const vec4 &src, s128 one)
{
	s128 tmp[2];
	vec4 unit;
	vec4 *p = &unit;
	register s128 v __asm__("vf1") = src.v;
	s128 prod;
	register s128 sum __asm__("vf2");
	register s64 len __asm__("$2");
	prod = vecSquareFree(v);
	accSum2(prod);
	sum = accAddZAny(one, prod);
	unit.v = v;
	len = vecBits(sum);
	tmp[0] = sum;
	qInvSqrt(sum);
	if (len) {
		qWait();
		v = p->v;
		v = qScale3Free(v);
		p->v = v;
	} else {
		v = vecZero3Free();
		tmp[1] = v;
		unit.v = v;
	}
	return unit;
}

GAME_SECTION(Camera_InitFovSystem) void Camera_InitFovSystem(int cameraIndex)
{
	GAMECAMERA *gameCam = &GameCamera[cameraIndex];
	gameCam->fov.state = 0;
	gameCam->fov.ideal = 1.1100293f;
	gameCam->fov.actual = 1.1100293f;
	float hTheta = 0.55501467f;
	VC.xratio = FastSin(hTheta) / FastCos(hTheta);
	UpdateViewContext();
	gameCam->fov.gain = 0.005f;
	gameCam->fov.damp = 0.2f;
	gameCam->fov.speed = 0.0f;
	gameCam->fov.limit = 0.0f;
}

GAME_SECTION(Camera_SetFov) void Camera_SetFov(int cameraIndex, float fov, int frames, int type, float gain, float damp, float limit)
{
	GAMECAMERA *gameCam = &GameCamera[cameraIndex];
	switch (type) {
	case 0:
		gameCam->fov.ideal = fov;
		gameCam->fov.state = 1;
		gameCam->fov.changeType = 0;
		break;
	case 1:
	case 2:
		if (frames == 0) {
			gameCam->fov.ideal = fov;
			gameCam->fov.changeType = 0;
		} else {
			gameCam->fov.changeType = type;
			gameCam->fov.init = gameCam->fov.actual;
			gameCam->fov.timer = frames;
			gameCam->fov.timerInv = 1.0f / (float)frames;
		}
		gameCam->fov.state = 1;
		break;
	case 3:
		gameCam->fov.changeType = type;
		gameCam->fov.ideal = fov;
		gameCam->fov.state = 1;
		gameCam->fov.gain = gain;
		gameCam->fov.damp = damp;
		gameCam->fov.limit = limit;
		break;
	}
}

/* fovActual store must not be moved into the bc1f delay slot: volatile store */
GAME_SECTION(Camera_UpdateFov) void Camera_UpdateFov(int cameraIndex)
{
	GAMECAMERA *gameCam = &GameCamera[cameraIndex];
	if (gameCam->fov.state == 1) {
		switch (gameCam->fov.changeType) {
		case 0:
			if (g_nwInfoFov.NumLocalPlayers == 1) gameCam->fov.state = 0;
			gameCam->fov.actual = gameCam->fov.ideal;
			break;
		case 3: {
			float res = Cam_InterpAngles(gameCam->fov.actual, gameCam->fov.ideal, &gameCam->fov.speed, gameCam->fov.gain, gameCam->fov.damp, gameCam->fov.limit);
			float ideal = gameCam->fov.ideal;
			*(volatile float *)&gameCam->fov.actual = res;
			if (__builtin_fabsf(res - ideal) < 0.0001f) {
				if (g_nwInfoFov.NumLocalPlayers != 1) return;
				gameCam->fov.state = 0;
			}
			break;
		}
		case 1: {
			float fac;
			if (FastDecTimer(gameCam->fov.timer)) gameCam->fov.state = 0;
			fac = (float)gameCam->fov.timer * gameCam->fov.timerInv;
			gameCam->fov.actual = gameCam->fov.ideal + (gameCam->fov.init - gameCam->fov.ideal) * fac;
			break;
		}
		case 2:
			if (FastDecTimer(gameCam->fov.timer)) gameCam->fov.state = 0;
			gameCam->fov.actual = MB_CosineInterpolate(gameCam->fov.ideal, gameCam->fov.init, (float)gameCam->fov.timer * gameCam->fov.timerInv);
			break;
		}
		if (g_nwInfoFov.NumLocalPlayers == 1) {
			float hTheta = gameCam->fov.actual * 0.5f;
			VC.xratio = FastSin(hTheta) / FastCos(hTheta);
			UpdateViewContext();
		}
	}
}

JUNK_ASM(func_0043A3C8,
	"\tswc1 $f12, 0x0($2)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(BackupCurrentCam) void BackupCurrentCam(int cameraIndex)
{
	UpdateCam *pBackup = &BackupCam[cameraIndex];
	FastMemCopy16(pBackup, GameCamera[cameraIndex].pCurrentUpdCam, sizeof(UpdateCam));
	CamCtrl *pCtrl = &CamControls[cameraIndex][2];
	FastMemCopy16(pCtrl, CamControls[cameraIndex], sizeof(CamCtrl));
	pBackup->control = pCtrl;
}

GAME_SECTION(ExecuteCamPostUpdFuncs) void ExecuteCamPostUpdFuncs(int cameraIndex)
{
	int i;
	for (i = 0; i < CamPostUpdRoutineCntLa[cameraIndex]; i++) {
		((void (*)(int))CamPostUpdRoutines[cameraIndex][i])(cameraIndex);
	}
	CamPostUpdRoutineCntLa[cameraIndex] = 0;
}

GAME_SECTION(Camera_FindCameraOfType) UpdateCam *Camera_FindCameraOfType(int cameraIndex, int type)
{
	UpdateCam *pCam = UpdateCams[cameraIndex];
	int i;
	for (i = 0; i < 0x30; i++, pCam++) {
		if (pCam->type == type) return pCam;
	}
	return 0;
}

vec4 Cam_InterpVecs(vec4 current, vec4 target, vec4 &speed, float gain, float damp, float limit) __asm__("Cam_InterpVecs");
/* Not byte-exact yet: 126 instruction words differ from retail (retail copies each float to a second GPR before its qmtc2 and schedules the VU ops freely; same clamp sequence). */
GAME_SECTION(Cam_InterpVecs) vec4 Cam_InterpVecs(vec4 current, vec4 target, vec4 &speed, float gain, float damp, float limit)
{
	s128 cur = vecFromBits(current.v);
	s128 diff;
	s128 s;
	s128 t;
	vec4 ret;
	{
		s128 tgt = vecFromBits(target.v);
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(tgt) : "j"(cur));
		diff = vecToGpr(tgt);
	}
	if (g_nwInfo.NumLocalPlayers > 1 && gFrameHz == 1) {
		gain = (gain * 60.0f) / 30.0f;
		if (limit != 0.0f) limit = (limit * 60.0f) / 30.0f;
	}
	{
		s128 d = vecFromBits(diff);
		s128 v;
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(d) : "j"(vecFromBits(gain)));
		v = vecLoad(speed.v);
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(vecFromBits(damp)));
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(d) : "j"(v));
		s = vecLoad(speed.v);
		VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(s) : "j"(d));
		vecStore(speed.v, s);
	}
	/* Clamp each component of speed to +-limit, storing after every step as retail does. */
	if (limit != 0.0f) {
		float lo = -limit;
		t = vecCopy(s); VU0_ASM("vmaxx.x %0, %0, %1x" : "+j"(t) : "j"(vecFromBits(lo))); vecStore(speed.v, t); s = t;
		t = vecCopy(s); VU0_ASM("vminix.x %0, %0, %1x" : "+j"(t) : "j"(vecFromBits(limit))); vecStore(speed.v, t); s = t;
		t = vecCopy(s); VU0_ASM("vmaxx.y %0, %0, %1x" : "+j"(t) : "j"(vecFromBits(lo))); vecStore(speed.v, t); s = t;
		t = vecCopy(s); VU0_ASM("vminix.y %0, %0, %1x" : "+j"(t) : "j"(vecFromBits(limit))); vecStore(speed.v, t); s = t;
		t = vecCopy(s); VU0_ASM("vmaxx.z %0, %0, %1x" : "+j"(t) : "j"(vecFromBits(lo))); vecStore(speed.v, t); s = t;
		t = vecCopy(s); VU0_ASM("vminix.z %0, %0, %1x" : "+j"(t) : "j"(vecFromBits(limit))); vecStore(speed.v, t); s = t;
	}
	/* Then clamp it to the remaining distance on each axis. */
	{
		float ax = fastAbs(vecXFloat(diff));
		float ay = fastAbs(vecYFloat(diff));
		float az = fastAbs(vecZFloat(diff));
		s = vecLoad(speed.v);
		VU0_ASM("vmaxx.x %0, %0, %1x" : "+j"(s) : "j"(vecFromBits(-ax))); vecStore(speed.v, s);
		t = vecCopy(s); VU0_ASM("vminix.x %0, %0, %1x" : "+j"(t) : "j"(vecFromBits(ax))); vecStore(speed.v, t); s = t;
		t = vecCopy(s); VU0_ASM("vmaxx.y %0, %0, %1x" : "+j"(t) : "j"(vecFromBits(-ay))); vecStore(speed.v, t); s = t;
		t = vecCopy(s); VU0_ASM("vminix.y %0, %0, %1x" : "+j"(t) : "j"(vecFromBits(ay))); vecStore(speed.v, t); s = t;
		t = vecCopy(s); VU0_ASM("vmaxx.z %0, %0, %1x" : "+j"(t) : "j"(vecFromBits(-az))); vecStore(speed.v, t); s = t;
		t = vecCopy(s); VU0_ASM("vminix.z %0, %0, %1x" : "+j"(t) : "j"(vecFromBits(az))); vecStore(speed.v, t); s = t;
	}
	VU0_ASM("vadd.xyz %0, %0, %1" : "+j"(cur) : "j"(s));
	ret.v = vecToGpr(cur);
	return ret;
}

GAME_SECTION(Cam_InterpValues) float Cam_InterpValues(float current, float target, float *speed, float gain, float damp, float limit)
{
	float diff = target - current;
	if (g_nwInfo.NumLocalPlayers >= 2 && gFrameHz == 1) {
		gain = gain * 60.0f / 30.0f;
		if (limit != 0.0f) limit = limit * 60.0f / 30.0f;
	}
	{
		float f = *speed + (gain * diff - damp * *speed);
		*speed = f;
		if (limit != 0.0f) *speed = (f <? limit) >? -limit;
	}
	{
		float a = __builtin_fabsf(diff);
		*speed = (*speed <? a) >? -a;
	}
	return current + *speed;
}

JUNK_ASM(func_0043A818,
	"\tqmfc2.ni $2, $vf5\n"
	"\tnop\n");

GAME_SECTION(Cam_InterpAngles) float Cam_InterpAngles(float current, float target, float *speed, float gain, float damp, float limit)
{
	float diff = FastSubRots(target, current);
	{
		float f = *speed + (gain * diff - damp * *speed);
		*speed = f;
		if (limit != 0.0f) *speed = (f <? limit) >? -limit;
	}
	{
		float a = fastAbs(diff);
		float s = *speed;
		*speed = (s <? a) >? -a;
	}
	return FastAddRots(current, *speed);
}

GAME_SECTION(Camera_DeactivateCurrent) void Camera_DeactivateCurrent(int cameraIndex)
{
	GameCamera[cameraIndex].pCurrentUpdCam->activation.deactivate = 1;
	GameCamera[cameraIndex].pCurrentUpdCam->activation.activate = 0;
}

/* fovActual store must not be moved into the bc1f delay slot: volatile store */










GAME_SECTION(Camera_handleCollWithHero) void Camera_handleCollWithHero(int cameraIndex, UpdateCam *pCam)
{
	CameraStatics *pCs = &GameCamera[cameraIndex].camStatics;
	if (pCam->type == 0) {
		if (pCs->pCamColl == 0) {
			pCs->pCamColl = Spawn_Moby1007(GameCamera[cameraIndex].pos, cameraIndex);
		}
	} else {
		moby *pMoby = pCs->pCamColl;
		if (pMoby) {
			DeleteMoby(pMoby);
			pCs->pCamColl = 0;
		}
	}
}

GAME_SECTION(Camera_runSetupToNewCam) void Camera_runSetupToNewCam(UpdateCam *pCam)
{
	void (*func)(UpdateCam *) = CamClassDefs[pCam->funcIdx].setup;
	if (func) func(pCam);
}

void PE_UpdateEnvEffectsForCameraWarp(int iCameraIndex) __asm__("PE_UpdateEnvEffectsForCameraWarp");
/* blender setup inlined in the prototype (its debug data lists three copies of a float bs) */
static inline void camSetPosBlendSpeed(int cameraIndex, float bs)
{
	if (bs > 0.0f) {
		GameCamera[cameraIndex].blender.blendData.posData.reqPosInterpAdd = bs;
		GameCamera[cameraIndex].blender.blendData.posData.reqQuatInterpAdd = bs;
	} else {
		GameCamera[cameraIndex].blender.blendData.posData.reqPosInterpAdd = 0.018f;
		GameCamera[cameraIndex].blender.blendData.posData.reqQuatInterpAdd = 0.018f;
	}
}
static inline void camSetPolarBlendFrames(int cameraIndex, float bs)
{
	if (bs > 0.0f) GameCamera[cameraIndex].blender.blendData.polarData.reqInterpFrames = (int)bs;
	else GameCamera[cameraIndex].blender.blendData.polarData.reqInterpFrames = 0x28;
}
static inline void camSetPosBlendSpeedT(GAMECAMERA *gameCam, int cameraIndex, float bs, int type)
{
	gameCam->blender.reqType = type;
	camSetPosBlendSpeed(cameraIndex, bs);
}
static inline void camSetPolarBlendFramesT(GAMECAMERA *gameCam, int cameraIndex, float bs, int type)
{
	gameCam->blender.reqType = type;
	camSetPolarBlendFrames(cameraIndex, bs);
}

GAME_SECTION(Camera_switchToNewCam) void Camera_switchToNewCam(UpdateCam *pNewCam, bool forceCameraCut)
{
	GAMECAMERA *gameCam;
	UpdateCam *pCurrentUpdCam;
	int cameraIndex;
	int deactFlags;
	cameraShared *pVar;
	int actFlags;
	/* a second copy of the index; retail recomputes &GameCamera[i] from it in the blend branches */
	int blendCamIdx;

	cameraIndex = pNewCam->gameCamIdx;
	blendCamIdx = cameraIndex;
	gameCam = &GameCamera[cameraIndex];
	pCurrentUpdCam = gameCam->pCurrentUpdCam;
	deactFlags = pCurrentUpdCam->activation.deactivate;
	if (forceCameraCut || gameCam->disableBlendTimer > 0) deactFlags = 4;
	actFlags = 0;
	pVar = (cameraShared *)ImportCameras[pNewCam->importCameraIdx].pVar;
	if (pVar) actFlags = pVar->blendTypeIn;
	if (deactFlags == 4) {
		gameCam->blender.state = 0;
		pNewCam->active = 1;
	} else if (deactFlags == 2 || actFlags == 1 || actFlags == 5) {
		if (actFlags == 1) {
			camSetPosBlendSpeedT(gameCam, blendCamIdx, pNewCam->activation.blendSpeed, 0);
		} else if (actFlags == 5) {
			camSetPolarBlendFramesT(gameCam, blendCamIdx, pNewCam->activation.blendSpeed, 2);
		}
		if (gameCam->blender.state == 0) gameCam->blender.state = 1;
		else gameCam->blender.state = 2;
	} else if (pCurrentUpdCam->activation.deactivate == 3 || pCurrentUpdCam->activation.deactivate == 5 || actFlags == 3 || actFlags == 6) {
		pNewCam->pos = pCurrentUpdCam->pos;
		pNewCam->mtx = pCurrentUpdCam->mtx;
		pNewCam->activation.activate = 2;
		if (pCurrentUpdCam->activation.deactivate == 5 || actFlags == 6) {
			camSetPosBlendSpeedT(gameCam, blendCamIdx, pNewCam->activation.blendSpeed, 0);
		}
	} else {
		pNewCam->active = 1;
	}
	pCurrentUpdCam->activation.deactivate = 0;
	pCurrentUpdCam->activation.activate = 0;
	pCurrentUpdCam->active = 0;
	gameCam->pLastUpdCam = pCurrentUpdCam;
	FastMemCopy16(&CamControls[blendCamIdx][1], &CamControls[blendCamIdx][0], sizeof(CamCtrl));
	gameCam->pLastUpdCam->control = &CamControls[blendCamIdx][1];
	gameCam->pCurrentUpdCam = pNewCam;
	pNewCam->control = &CamControls[blendCamIdx][0];
	gameCam->camTimer = 0;
	pCurrentUpdCam = pNewCam;
	Camera_runSetupToNewCam(pCurrentUpdCam);
	BackupCurrentCam(cameraIndex);
	gameCam->pos = pCurrentUpdCam->pos;
	{
		s128 p = pCurrentUpdCam->pos.v;
		vec3 *v = &pCurrentUpdCam->lPos;
		v->x = vecXFloat(p);
		v->y = vecYFloat(p);
		v->z = vecZFloat(p);
	}
	PE_UpdateEnvEffectsForCameraWarp(cameraIndex);
}

extern GrindPath *GrindPaths __asm__("GrindPaths");
int MB_IsPntInCuboid(vec4 &pnt, int cuboid, vec4 *relative) __asm__("MB_IsPntInCuboid");

/* Decides whether pCam may take over from pCompare. Cases 0 and 4 share one result test, and the
   grind camera (type 3) jumps to its "return 1". */
GAME_SECTION(Camera_ActivationCheckPriority) int Camera_ActivationCheckPriority(int cameraIndex, UpdateCam *pCam, UpdateCam *pCompare)
{
	CameraControlActivation *pAct = &pCam->activation;
	int (*pf)(UpdateCam *, UpdateCam *);
	cameraShared *pShared;
	GAMECAMERA *pGameCam;
	ImportCamera *pImp;
	camera3 *pVar;
	Path *pPath;
	int ret, res, type, eopTime;
	if (pCam->activation.priority == 0) return 0;
	pf = CamClassDefs[pCam->funcIdx].activationCheck;
	if (pf) {
		ret = pf(pCam, pCompare);
		if (ret == -1) return 0;
		if (ret == 1) return 1;
	}
	switch (pAct->activationType) {
	case 1:
	case 2:
		if (!pAct->activate) return 0;
	case 0:
		if (pCompare == 0 || pCompare->activation.deactivate != 0) return 1;
		res = pAct->priority > pCompare->activation.priority;
		goto check;
	case 4:
		pShared = (cameraShared *)ImportCameras[pCam->importCameraIdx].pVar;
		if (pCompare != 0 && pCompare->activation.deactivate == 0 && !(pAct->priority > pCompare->activation.priority)) return 0;
		res = MB_IsPntInCuboid(GameCamera[cameraIndex].camHeroData.pos, pShared->cuboidVolume, 0);
	check:
		if (!res) break;
	ret1:
		return 1;
	case 7:
		pGameCam = &GameCamera[cameraIndex];
		type = pCam->type;
		if (type != pGameCam->camHeroData.desiredCam) return 0;
		if (pCompare->activation.deactivate == 0 && !(pAct->priority > pCompare->activation.priority)) return 0;
		if (type != 3) goto ret1;
		pImp = &ImportCameras[pCam->importCameraIdx];
		pVar = (camera3 *)pImp->pVar;
		eopTime = pGameCam->camHeroData.EOPtime;
		pPath = pGameCam->camHeroData.pPath;
		if (pVar->indexPath >= 0) {
			if (pPath != GrindPaths[pVar->indexPath].pPath) return 0;
			if (eopTime != 0) return 0;
		}
		goto ret1;
	}
	return 0;
}

GAME_SECTION(Camera_Exit) void Camera_Exit(UpdateCam *pCam)
{
	void (*func)(UpdateCam *) = CamClassDefs[pCam->funcIdx].exit;
	if (func) func(pCam);
}

GAME_SECTION(UpdateAllCameras) int UpdateAllCameras(int cameraIndex)
{
	void (*pf)(UpdateCam *);
	int newCam = 0;
	UpdateCam *pNew = GameCamera[cameraIndex].pCurrentUpdCam;
	int i;
	Camera_Exit(pNew);
	for (i = 0; i < 48; i++) {
		unsigned char used = UpdateCamsUsed[cameraIndex][i];
		UpdateCam *pCam = &UpdateCams[cameraIndex][i];
		if (used && pCam != pNew && Camera_ActivationCheckPriority(cameraIndex, pCam, pNew)) {
			pNew = pCam;
			newCam = 1;
		}
	}
	UpdateCam *pCurr = pNew;
	if (newCam) Camera_switchToNewCam(pCurr, false);
	pf = CamClassDefs[pCurr->funcIdx].update;
	Camera_handleCollWithHero(cameraIndex, pCurr);
	if (pf) pf(pCurr);
	{
		s128 p = pCurr->pos.v;
		s128 t;
		float x;
		/* y lives in $f2 in retail, alongside x and z */
		register float y __asm__("$f2");
		float z;
		vec3 *v;
		__asm__("pextuw %0, $0, %1" : "=r"(t) : "r"(p));
		v = &pCurr->lPos;
		__asm__ __volatile__("mtc1 %1, %0" : "=f"(z) : "r"(t));
		__asm__ __volatile__("mtc1 %1, %0
	nop" : "=f"(x) : "r"(p));
		v->x = x;
		__asm__ __volatile__("prot3w %0, %1" : "=r"(t) : "r"(p));
		__asm__ __volatile__("mtc1 %1, %0" : "=f"(y) : "r"(t));
		v->y = y;
		v->z = z;
	}
	ExecuteCamPostUpdFuncs(cameraIndex);
	return -1;
}

float FastArcSin(float) __asm__("FastArcSin");

/* x = a.xyz . b.xyz. */
static inline s128 polDot3(s128 a, s128 b, s128 one)
{
	s128 t;
	VU0_OP("vmul.xyzw %0, %1, %2\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %3, %0z" : "=&j"(t) : "j"(a), "j"(b), "j"(one));
	return t;
}

/* sqrt(v.x) as a float. */
static inline float polSqrt(s128 v)
{
	qSqrt(v);
	return vecXFloat(vecToGprFree(qWaitRead()));
}

/* v.xyz normalized, or zeroed when v has no length. */
static inline s128 polNormalize(s128 v, s128 one)
{
	s128 sq = polDot3(v, v, one);
	qInvSqrt(sq);
	if (vecBits(sq)) {
		qWait();
		v = qScale3Free(v);
	} else {
		v = vecZero3Free();
	}
	return v;
}

/* Angle between unit dir and v (of length len, 0.0001 when zero), signed by sideDir . v. */
static inline float polAngle(s128 dir, s128 v, s128 side, s128 one)
{
	float dot = vecXFloat(vecToGprFree(polDot3(dir, v, one)));
	float len = polSqrt(polDot3(v, v, one));
	float ang;
	if (len == 0.0f)
		len = 0.0001f;
	ang = 1.5707964f - FastArcSin(dot / len);
	if (vecXFloat(vecToGprFree(polDot3(side, polNormalize(v, one), one))) < 0.0f)
		ang = -ang;
	return ang;
}

/* Polar coordinates of pos about center in the camera frame fwd/side/up: azimuth about up, elevation off the rotated forward, radius. */
/* Not byte-exact yet: 257 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(Camera_Pos2Polar3d) void Camera_Pos2Polar3d(PolarSm &pol, vec4 &pos, vec4 &center, vec4 &fwd, vec4 &side, vec4 &up)
{
	s128 one = vecOneFree();
	s128 d = vecSub3(pos.v, center.v);
	s128 u = up.v;
	s128 h;
	s128 sq;
	s128 q;
	s128 f;
	s128 t;
	s128 sc;
	s128 zero;
	float azim;
	float elev;

	sq = polDot3(u, u, one);
	qRsqrt(polDot3(d, u, one), sq);
	if (vecBits(sq)) {
		qWait();
		u = qScale3Free(u);
	} else {
		u = vecZero3Free();
	}
	h = vecSub3(d, u);
	azim = polAngle(fwd.v, h, side.v, one);
	pol.azimuth = azim;
	q = polNormalize(up.v, one);
	f = fwd.v;
	VU0_OP("vsub.xyzw %0, vf0, vf0" : "=j"(zero));
	sc = vecSinCos(vecFromBits(floatBits(azim * 0.5f)));
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(q) : "j"(sc));
	VU0_OP("vsuby.w %0, %1, %2y" : "+j"(q) : "j"(zero), "j"(sc));
	VU0_OP("vmulx.xyzw %0, %0, %1x" : "+j"(q) : "j"(vecFromBitsFree(0x3fb504f3)));
	VU0_OP("vopmula.xyz ACC, %1, %2\n\tvmsubaw.xyz ACC, %2, %1w\n\tvopmsub.xyz %0, %2, %1" : "=&j"(t) : "j"(q), "j"(f));
	VU0_OP("vopmula.xyz ACC, %1, %2\n\tvmaddaw.xyz ACC, %0, vf0w\n\tvopmsub.xyz %0, %2, %1" : "+j"(f) : "j"(q), "j"(t));
	elev = -polAngle(f, d, up.v, one);
	pol.elevation = elev;
	pol.radius = polSqrt(polDot3(d, d, one));
}

GAME_SECTION(Camera_InitBlenderPolarHero) void Camera_InitBlenderPolarHero(int cameraIndex)
{
	GAMECAMERA *gameCam = &GameCamera[cameraIndex];
	CameraHeroData *pHero = &gameCam->camHeroData;
	CamBlender *pBlend = &gameCam->blender;
	vec4 fwd;
	vec4 side;
	vec4 up;
	register s128 one __asm__("vf2");
	s128 ones;

	one = vecOneFree();
	ones = one;
	fwd = vec4Normal(pHero->pMoby->rMtx.m_v0, one);
	side = vec4Normal(pHero->pMoby->rMtx.m_v1, ones);
	up = vec4Normal(pHero->pMoby->rMtx.m_v2, ones);
	vec4 *pFwd = &fwd;
	vec4 *pUp = &up;
	pBlend->blendData.polarData.fwd = *pFwd;
	pBlend->blendData.polarData.up = *pUp;
	Camera_Pos2Polar3d(pBlend->blendData.polarData.orgPol, pBlend->blendData.polarData.pos, pHero->pos, fwd, side, up);
	pBlend->blendData.polarData.orgQuat = pBlend->blendData.polarData.q;
}

GAME_SECTION(Camera_CopyLastQuatToPolar) void Camera_CopyLastQuatToPolar(int cameraIndex)
{
	CamBlender *pBlender = &GameCamera[cameraIndex].blender;
	if (pBlender->type == 0) {
		s128 pos = pBlender->blendData.posData.pos.v;
		pBlender->blendData.polarData.pos.v = pos;
		if (pBlender->reqType == 2) {
			s128 m = GameCamera[cameraIndex].camHeroData.moveActualFromExternal.v;
			m = vecAdd3(m, pos);
			pBlender->blendData.polarData.pos.v = m;
		}
		pBlender->blendData.polarData.q = pBlender->blendData.posData.q;
	}
}

GAME_SECTION(Camera_CopyLastPolarToQuat) void Camera_CopyLastPolarToQuat(int cameraIndex)
{
	CamBlender *pBlender = &GameCamera[cameraIndex].blender;
	if (pBlender->type) {
		pBlender->blendData.posData.pos = pBlender->blendData.polarData.pos;
		pBlender->blendData.posData.q = pBlender->blendData.polarData.q;
	}
}

void Camera_InitBlender(UpdateCam *pLast) __asm__("Camera_InitBlender");
GAME_SECTION(Camera_InitBlender) void Camera_InitBlender(UpdateCam *pLast)
{
	int cameraIndex = pLast->gameCamIdx;
	GAMECAMERA *gameCam = &GameCamera[cameraIndex];
	CamBlender *pBlend = &gameCam->blender;
	s128 tmp[2];
	vec4 unit0;
	vec4 unit1;
	vec4 unit2;
	vec4 fwd;
	vec4 side;
	vec4 up;

	if (pBlend->state == 1) {
		if (pBlend->reqType == 0) {
			gameCam->blender.blendData.posData.pos = pLast->pos;
			SetFromMat3(&pBlend->blendData.posData.q, pLast->mtx);
		} else if (pBlend->reqType == 2) {
			gameCam->blender.blendData.polarData.pos = pLast->pos;
			SetFromMat3(&pBlend->blendData.polarData.q, pLast->mtx);
			Camera_InitBlenderPolarHero(cameraIndex);
		} else {
			s128 ones;
			vec4 *p0;
			vec4 *p1;
			vec4 *p2;
			{
				s128 v = gameCam->camHeroData.pMoby->rMtx.m_v0.v;
				register s128 prod __asm__("vf3");
				register s128 sum __asm__("vf2");
				s64 len;
				p0 = &unit0;
				sum = vecOneFree();
				ones = sum;
				prod = vecSquareFree(v);
				accSum2(prod);
				sum = accAddZ(sum, prod);
				unit0.v = v;
				VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(sum));
				tmp[0] = sum;
				qInvSqrt(sum);
				if (len) {
					s128 unit;
					qWait();
					unit = p0->v;
					unit = qScale3Free(unit);
					p0->v = unit;
				} else {
					s128 zero;
					zero = vecZero3();
					tmp[1] = zero;
					unit0.v = zero;
				}
			}
			fwd = unit0;
			{
				s128 v = gameCam->camHeroData.pMoby->rMtx.m_v1.v;
				s128 prod;
				register s128 sum __asm__("vf2");
				s64 len;
				p1 = &unit1;
				prod = vecSquare(v);
				accSum2(prod);
				sum = accAddZAny(ones, prod);
				unit1.v = v;
				VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(sum));
				tmp[0] = sum;
				qInvSqrt(sum);
				if (len) {
					s128 unit;
					qWait();
					unit = p1->v;
					unit = qScale3(unit);
					p1->v = unit;
				} else {
					s128 zero;
					zero = vecZero3Free();
					tmp[1] = zero;
					unit1.v = zero;
				}
			}
			side = unit1;
			{
				register s128 v __asm__("vf1") = gameCam->camHeroData.pMoby->rMtx.m_v2.v;
				s128 prod;
				register s128 sum __asm__("vf2");
				s64 len;
				p2 = &unit2;
				prod = vecSquareFree(v);
				accSum2(prod);
				sum = accAddZAny(ones, prod);
				unit2.v = v;
				VU0_ASM("qmfc2.ni %0, %1" : "=r"(len) : "j"(sum));
				tmp[0] = sum;
				qInvSqrt(sum);
				if (len) {
					s128 unit;
					qWait();
					unit = p2->v;
					unit = qScale3Free(unit);
					p2->v = unit;
				} else {
					register s128 zero __asm__("vf1");
					zero = vecClear3Free(zero);
					tmp[1] = zero;
					unit2.v = zero;
				}
			}
			up = unit2;
			Camera_Pos2Polar3d(pBlend->blendData.polarData.orgPol, pLast->pos, gameCam->pCurrentUpdCam->pos, fwd, side, up);
			SetFromMat3(&pBlend->blendData.polarData.orgQuat, pLast->mtx);
			pBlend->blendData.polarData.q = pBlend->blendData.polarData.orgQuat;
		}
	} else if (pBlend->reqType == 2) {
		Camera_CopyLastQuatToPolar(cameraIndex);
		Camera_InitBlenderPolarHero(cameraIndex);
	} else if (pBlend->reqType == 1) {
		Camera_CopyLastQuatToPolar(cameraIndex);
		gameCam->blender.blendData.polarData.orgQuat = gameCam->blender.blendData.polarData.q;
	} else if (pBlend->reqType == 0) {
		Camera_CopyLastPolarToQuat(cameraIndex);
	}
	pBlend->state = 3;
	pBlend->type = pBlend->reqType;
	if (pBlend->type == 0) {
		CamBlenderPosQuat *pPos = &pBlend->blendData.posData;
		pPos->posInterpFac = pPos->reqPosInterpInit;
		pPos->posInterpAdd = pPos->reqPosInterpAdd;
		pPos->reqPosInterpInit = 0.0f;
		pBlend->blendData.posData.orgPos = pBlend->blendData.posData.pos;
		pPos->quatInterpFac = pPos->reqQuatInterpInit;
		pPos->reqQuatInterpInit = 0.0f;
		pPos->quatInterpAdd = pPos->reqQuatInterpAdd;
		pBlend->blendData.posData.orgQuat = pBlend->blendData.posData.q;
	} else {
		CamBlenderPolarQuat *pPol = &pBlend->blendData.polarData;
		pPol->reqInterpFrames++;
		pPol->interpFrames = pPol->reqInterpFrames;
		pPol->interpMaxInv = 1.0f / (float)pPol->interpFrames;
	}
}

quat QuatSlerp(quat, quat, float) __asm__("QuatSlerp");

/* Not byte-exact yet: 23 instruction words differ from retail (scheduling of the position blend block and the return-value move only). */
GAME_SECTION(Camera_BlendCamsPosQuat) int Camera_BlendCamsPosQuat(UpdateCam *pCurr, CamBlenderPosQuat *pBlend)
{
	mtx4 mat;
	quat targQuat;
	float zero, one;
	if (pBlend->posInterpFac == 1.0f && pBlend->quatInterpFac == 1.0f) return 1;
	one = 1.0f;
	zero = 0.0f;
	{
		float f = MB_CosineInterpolate(zero, one, pBlend->posInterpFac);
		register s128 org __asm__("vf2") = pBlend->orgPos.v;
		register s128 fac __asm__("vf3");
		register s128 p __asm__("vf1");
		s128 acc;
		register long zero0 __asm__("$0");
		register s32 raw __asm__("$3") = floatBits(f);
		register long bits __asm__("$3") = raw + zero0;
		VU0_OP("qmtc2.ni %1, %0" : "=j"(fac) : "r"(bits));
		/* address loads/stores through registers so GCC keeps GameCamera+0x1c0 as the base, as retail does */
		VU0_OP("lqc2 %0, 0x0(%1)" : "=j"(p) : "r"((char *)GameCamera + 0x1c0 + pCurr->gameCamIdx * 0x470));
		p = vecAdd3(p, org);
		pBlend->orgPos.v = p;
		VU0_OP("vaddax.xyz ACC, %1, $vf0x\n\tvmsubax.xyz ACC, %1, %2x" : "=j"(acc) : "j"(p), "j"(fac));
		register s128 cur __asm__("vf2") = pCurr->pos.v;
		VU0_OP("vmaddx.xyz %0, %2, %3x" : "=j"(p) : "0"(p), "j"(cur), "j"(fac), "j"(acc));
		pBlend->pos.v = p;
		VU0_OP("sqc2 %0, 0x0(%1)" : : "j"(p), "r"(&GameCamera[pCurr->gameCamIdx]) : "memory");
	}
	SetFromMat3(&targQuat, pCurr->mtx);
	{
		float f = MB_CosineInterpolate(zero, one, pBlend->quatInterpFac);
		quat q = QuatSlerp(pBlend->orgQuat, targQuat, f);
		register s128 q15 __asm__("vf15");
		register s128 qv __asm__("vf1");
		register s128 r0 __asm__("vf27");
		register s128 r1 __asm__("vf28");
		register s128 r2 __asm__("vf29");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(qv) : "r"(q.q));
		pBlend->q.q = qv;
		VU0_OP("vmove.xyzw %0, %1" : "=j"(q15) : "j"(qv));
		VU0_OP("sqc2 $vf0, %0" : "=m"(mat.m_v3) : "j"(q15));
		VU0_OP("vcallms %3\n\tvnop" : "=j"(r0), "=j"(r1), "=j"(r2) : "i"(VU0_QUAT_TO_MATRIX), "j"(q15), "m"(mat.m_v3));
		mat.m_v1.v = r1;
		mat.m_v2.v = r2;
		mat.m_v0.v = r0;
		{
			volatile s128 *gc = (volatile s128 *)&GameCamera[pCurr->gameCamIdx].uMtx;
			gc[0] = r0;
			gc[1] = ((volatile s128 *)&mat.m_v1)[0];
			gc[2] = ((volatile s128 *)&mat.m_v2)[0];
		}
	}
	pBlend->posInterpFac = (pBlend->posInterpFac + pBlend->posInterpAdd) <? one;
	pBlend->quatInterpFac = (pBlend->quatInterpFac + pBlend->quatInterpAdd) <? one;
	return 0;
}



GAME_SECTION(Camera_BlendCams) void Camera_BlendCams(UpdateCam *pCurr)
{
	CamBlender *pBlend = &GameCamera[pCurr->gameCamIdx].blender;
	int done;
	if (pBlend->type == 0) done = Camera_BlendCamsPosQuat(pCurr, &pBlend->blendData.posData);
	else done = Camera_BlendCamsPolQuat(pCurr, &pBlend->blendData.polarData);
	if (done) {
		GAMECAMERA *gameCam = &GameCamera[pCurr->gameCamIdx];
		gameCam->uMtx.m_v0.v = pCurr->mtx.m_v0.v;
		gameCam->uMtx.m_v1.v = pCurr->mtx.m_v1.v;
		gameCam->uMtx.m_v2.v = pCurr->mtx.m_v2.v;
		gameCam->pos.v = pCurr->pos.v;
		pBlend->state = 0;
		pBlend->type = 0;
	}
}

float FastWrapRot(float) __asm__("FastWrapRot");
extern float CAM_SHAKE_TILT_SPEED __asm__("CAM_SHAKE_TILT_SPEED");

/* v.xyz scaled to length len, or zeroed when v.xyz has no length. */
static inline s128 shakeScaleTo(s128 v, float len)
{
	s128 one = vecOneFree();
	s128 sq;
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %2, %0z" : "=&j"(sq) : "j"(v), "j"(one));
	qRsqrt(vecFromBits(floatBits(len)), sq);
	if (vecBits(sq)) {
		qWait();
		v = qScale3Free(v);
	} else {
		v = vecZero3Free();
	}
	return v;
}

void HandleCameraShake(int, CameraShake *, int) __asm__("HandleCameraShake");

/* Runs one shake timer of camera cameraIndex: type 0 bobs along uMtx row 2, type 1 along row 0, type 2 tilts about row 0. */
/* Not byte-exact yet: 193 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(HandleCameraShake) void HandleCameraShake(int cameraIndex, CameraShake *pShake, int type)
{
	GAMECAMERA *gameCam = &GameCamera[cameraIndex];
	float fTime;
	float ratio;

	if (gameCam->pCurrentUpdCam && gameCam->pCurrentUpdCam->type == 6) {
		pShake->div = 0;
		pShake->time = 0;
		return;
	}
	if (pShake->time == 0) {
		pShake->div = 0;
		return;
	}
	if (pShake->div < pShake->time)
		pShake->div = pShake->time;
	FastDecTimer(pShake->time);
	fTime = (float)pShake->time;
	ratio = fTime / (float)pShake->div;
	if (type == 0 || type == 1) {
		float c = FastCos(FastWrapRot(fTime + fTime));
		float adjust = pShake->strength * c * ratio * ratio;
		s128 row;
		pShake->adjust = adjust;
		if (type == 0)
			row = gameCam->uMtx.m_v2.v;
		else
			row = gameCam->uMtx.m_v0.v;
		row = shakeScaleTo(row, adjust);
		gameCam->pos.v = vecAdd3(gameCam->pos.v, row);
	} else if (type == 2) {
		float elapsed = (float)(pShake->div - pShake->time) / 60.0f;
		float speed = CAM_SHAKE_TILT_SPEED * 0.017453292f;
		float cube = ratio * ratio * ratio;
		float ramp = (elapsed * 6.0f) <? 1.0f;
		float s = FastSin(FastWrapRot(elapsed * speed - speed * 10.0f));
		float adjust = pShake->strength * s * cube * ramp;
		s128 axis = gameCam->uMtx.m_v0.v;
		s128 one = vecOneFree();
		s128 sq;
		s128 q;
		register s128 q15 __asm__("vf15");
		register s128 r0 __asm__("vf27");
		register s128 r1 __asm__("vf28");
		register s128 r2 __asm__("vf29");
		s128 row;
		pShake->adjust = adjust;
		VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddaz.x ACC, %2, %0z\n\tvmaddw.x %0, %2, %0w" : "=&j"(sq) : "j"(axis), "j"(one));
		qRsqrt(vecFromBits(floatBits(adjust)), sq);
		q = vecFromBits(0);
		if (vecBits(sq)) {
			qWait();
			VU0_OP("vmulq.xyzw %0, %1, Q" : "=j"(q) : "j"(axis));
		}
		VU0_OP("vmulx.w %0, vf0, %1x" : "+j"(q) : "j"(vecFromBits(floatBits(fastSqrt(1.0f - adjust * adjust)))));
		q15 = q;
		VU0_OP("vcallms %3\n\tvnop" : "=j"(r0), "=j"(r1), "=j"(r2) : "i"(VU0_QUAT_TO_MATRIX), "j"(q15));
		row = gameCam->uMtx.m_v0.v;
		accMulX(r0, row);
		accMaddY(r1, row);
		gameCam->uMtx.m_v0.v = accMaddZEnd(r2, row);
		row = gameCam->uMtx.m_v1.v;
		accMulX(r0, row);
		accMaddY(r1, row);
		gameCam->uMtx.m_v1.v = accMaddZEnd(r2, row);
		row = gameCam->uMtx.m_v2.v;
		accMulX(r0, row);
		accMaddY(r1, row);
		gameCam->uMtx.m_v2.v = accMaddZEnd(r2, row);
	}
}

extern float D_21EA58 __asm__("D_21EA58");
extern float D_21EA54 __asm__("D_21EA54");
extern float CAM_USER_HEROUP_FPS_GAIN __asm__("CAM_USER_HEROUP_FPS_GAIN");

/* x = a.xyz . b.xyz. */
static inline s128 heroDot3(s128 a, s128 b, s128 one)
{
	s128 t;
	VU0_OP("vmul.xyzw %0, %1, %2\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %3, %0z" : "=&j"(t) : "j"(a), "j"(b), "j"(one));
	return t;
}

/* v.xyz scaled to length num.x, or zeroed when v has no length. */
static inline s128 heroScaleTo(s128 v, s128 num, s128 one)
{
	s128 sq = heroDot3(v, v, one);
	qRsqrt(num, sq);
	if (vecBits(sq)) {
		qWait();
		v = qScale3Free(v);
	} else {
		v = vecZero3Free();
	}
	return v;
}

/* sqrt(v.x) as a float. */
static inline float heroSqrt(s128 v)
{
	qSqrt(v);
	return vecXFloat(vecToGprFree(qWaitRead()));
}

/* Refreshes the camera's view of its hero: smoothed up vector, movement split into up and planar parts, the
   jump-filtered position and the recent z rotations. reset snaps the up vector instead of easing it. */
/* Not byte-exact yet: 223 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(Camera_UpdateHeroInfo) void Camera_UpdateHeroInfo(int cameraIndex, bool reset)
{
	GAMECAMERA *gameCam = &GameCamera[cameraIndex];
	CameraHeroData *hd = &gameCam->camHeroData;
	CameraStatics *cs = &gameCam->camStatics;
	s128 one = vecOneFree();
	s128 up;
	s128 move;
	s128 moveUp;
	float dot;
	float len;
	int i;

	up = heroScaleTo(hd->groundGravity.v, vecFromBits(floatBits(-1.0f)), one);
	cs->heroUpLast = cs->heroUpActual;
	cs->heroUpActual.v = up;
	if (reset) {
		cs->heroUp.v = up;
		cs->heroUpSpeed.v = 0;
	} else {
		float gain;
		float damp;
		vec4 tmp;
		if (vecXFloat(vecToGprFree(heroDot3(cs->heroUp.v, up, one))) < -0.98f)
			VU0_OP("vaddx.xyz %0, %0, %1x" : "+j"(up) : "j"(vecFromBits(floatBits(0.2f))));
		gain = D_21EA58;
		damp = D_21EA54;
		if (gameCam->pCurrentUpdCam->type == 0x20) {
			damp = CAM_USER_HEROUP_FPS_GAIN;
			gain = damp;
		}
		tmp.v = up;
		cs->heroUp = Cam_InterpVecs(cs->heroUp, tmp, cs->heroUpSpeed, gain, damp, 0.0f);
		cs->heroUp.v = heroScaleTo(cs->heroUp.v, vecFromBits(floatBits(1.0f)), one);
	}
	move = vecSub3(hd->pos.v, cs->heroLastPos.v);
	cs->heroMoveVec.v = move;
	cs->heroSpeed = heroSqrt(heroDot3(move, move, one));
	dot = vecXFloat(vecToGprFree(heroDot3(move, up, one)));
	cs->heroSpeedUp = dot;
	moveUp = heroScaleTo(up, vecFromBits(floatBits(dot)), one);
	cs->heroMoveVecUp.v = moveUp;
	move = vecSub3(move, moveUp);
	cs->heroMoveVec2D.v = move;
	len = heroSqrt(heroDot3(move, move, one));
	cs->heroSpeed2D = len;
	cs->heroMoveVec2D.v = vecScale3(move, vecFromBits(floatBits(1.0f / len)));
	cs->heroLastPos = hd->pos;
	if (hd->desiredCam == 0x50 || hd->state == 0x11) {
		vec4f &p = *(vec4f *)&hd->pos;
		float z = Cam_InterpValues(cs->heroNoJump.z, p.z, &cs->heroLastZSpeed, 0.0075f, 0.175f, 0.0f);
		cs->heroNoJump.x = p.x;
		cs->heroNoJump.y = p.y;
		cs->heroNoJump.z = z;
		cs->heroLastZ = p.z;
	} else {
		vec4f &p = *(vec4f *)&hd->pos;
		cs->heroNoJump.x = p.x;
		cs->heroNoJump.y = p.y;
	}
	for (i = 0; i < 4; i++)
		cs->heroLastRotZ[i] = cs->heroLastRotZ[i + 1];
	cs->heroLastRotZ[i] = hd->rot.z;
}

GAME_SECTION(HandleCameraUnderWaterOverlay) void HandleCameraUnderWaterOverlay(int cameraIndex)
{
	GameCamera[cameraIndex].CamUnderWater = 0;
}

extern int Level __asm__("Level");
extern int CAMERA_COLL_FLAGS[4] __asm__("CAMERA_COLL_FLAGS");
extern int CAMERA_COLL_SPHERE_FLAGS[4] __asm__("CAMERA_COLL_SPHERE_FLAGS");
extern int CAMERA_COLL_BUMP_FLAGS[4] __asm__("CAMERA_COLL_BUMP_FLAGS");

/* Retail tests these through byte-sized flags (andi 0xff). */
static inline u8 camFloatLess(float a, float b)
{
	return a < b;
}

static inline u8 camInLevel6Box(s128 p)
{
	float x = vecXFloat(p);
	u8 res = 0;
	if (x > 485.7f && x < 570.7f) {
		float y = vecYFloat(p);
		if (y > 250.0f) res = y < 334.5f;
	}
	return res;
}

void Cam_HandleHotspots(int cameraIndex) __asm__("Cam_HandleHotspots");
/* Not byte-exact yet: 80 instruction words differ from retail (register allocation of the flag-array addresses, and the water-height flag skips its andi 0xff). */
GAME_SECTION(Cam_HandleHotspots) void Cam_HandleHotspots(int cameraIndex)
{
	GAMECAMERA *gameCam = &GameCamera[cameraIndex];
	CameraHeroData *camHeroData = &gameCam->camHeroData;
	CameraStatics *pCs = &gameCam->camStatics;
	int flags;
	/* Retail keeps the full sphere-flag array address in a register. */
	int *sphereFlags = CAMERA_COLL_SPHERE_FLAGS;

	sphereFlags[cameraIndex] = 0x1004;
	if ((unsigned int)(camHeroData->stateType - 0x11) < 2 || camHeroData->state == 0x72) {
		sphereFlags[cameraIndex] = 0x1024;
	}
	if (camHeroData->stateType != 0x11 && camFloatLess(camHeroData->groundWaterHeight, ((vec4f *)&gameCam->pos)->z)) {
		sphereFlags[cameraIndex] = 0x1004;
	}
	if (Level == 6) {
		if (camInLevel6Box(camHeroData->pos.v)) sphereFlags[cameraIndex] = 0x1024;
	}
	flags = sphereFlags[cameraIndex];
	sphereFlags[cameraIndex] = flags | 0x80;
	CAMERA_COLL_BUMP_FLAGS[cameraIndex] = flags;
	CAMERA_COLL_FLAGS[cameraIndex] = 0x10a4;
	if (camHeroData->hotSpotLava) {
		pCs->hotspot = 0x100;
		CAMERA_COLL_FLAGS[cameraIndex] = 0x11a4;
	} else if (camHeroData->hotSpotDeathSand) {
		pCs->hotspot = 0xb00;
		CAMERA_COLL_FLAGS[cameraIndex] = 0x1ba4;
	} else if (camHeroData->hotSpotQuickSand) {
		pCs->hotspot = 0x300;
		CAMERA_COLL_FLAGS[cameraIndex] = 0x13a4;
	} else if (camHeroData->hotSpotIceWater) {
		pCs->hotspot = 0xd00;
		CAMERA_COLL_FLAGS[cameraIndex] = 0x1da4;
	} else if (camHeroData->hotSpotWater) {
		CAMERA_COLL_FLAGS[cameraIndex] = 0x10a4;
		pCs->hotspot = 0;
	} else {
		CAMERA_COLL_FLAGS[cameraIndex] = pCs->hotspot | 0x10a4;
	}
}

GAME_SECTION(Camera_HandleScreenFade) void Camera_HandleScreenFade(int cameraIndex)
{
	CameraStatics *camStat = &GameCamera[cameraIndex].camStatics;
	if (camStat->fadeSpeed != 0.0f) {
		Delt(ScreenFade[cameraIndex], camStat->fadeIdeal, camStat->fadeSpeed);
		if (ScreenFade[cameraIndex] == camStat->fadeIdeal) {
			if (FastDecTimer(camStat->fadeTimer) == 1) camStat->fadeIdeal = 0.0f;
		}
		if (camStat->fadeIdeal <= 0.0f && ScreenFade[cameraIndex] <= 0.0f) camStat->fadeSpeed = 0.0f;
	}
}

GAME_SECTION(Camera_HandleScreenFlash) void Camera_HandleScreenFlash(int cameraIndex)
{
	CameraStatics *camStat = &GameCamera[cameraIndex].camStatics;
	if (camStat->flashInSpeed != 0.0f) {
		if (camStat->flashIdeal != 0.0f) Delt(ScreenFlash[cameraIndex], camStat->flashIdeal, camStat->flashInSpeed);
		else Delt(ScreenFlash[cameraIndex], camStat->flashIdeal, camStat->flashOutSpeed);
		if (ScreenFlash[cameraIndex] == camStat->flashIdeal) {
			if (FastDecTimer(camStat->flashTimer) == 1) camStat->flashIdeal = 0.0f;
		}
		if (camStat->flashIdeal <= 0.0f && ScreenFlash[cameraIndex] <= 0.0f) camStat->flashInSpeed = 0.0f;
	}
}

GAME_SECTION(Camera_CopyGameCameraToRenderCamera) void Camera_CopyGameCameraToRenderCamera(int cameraIndex)
{
	GAMECAMERA *pcam;
	float hTheta;
	float ax, ay, az, bx, by, bz, cx, cy, cz;

	if (g_nwInfo.NumLocalPlayers >= 2) {
		if (GameCamera[cameraIndex].fov.state == 1) {
			hTheta = GameCamera[cameraIndex].fov.actual * 0.5f;
			VC.xratio = FastSin(hTheta) / FastCos(hTheta);
		} else {
			VC.xratio = 0.62f;
		}
	}
	pcam = &GameCamera[cameraIndex];
	ax = ((float *)&pcam->uMtx.m_v1)[0];
	ay = ((float *)&pcam->uMtx.m_v1)[1];
	az = ((float *)&pcam->uMtx.m_v1)[2];
	bx = ((float *)&pcam->uMtx.m_v2)[0];
	by = ((float *)&pcam->uMtx.m_v2)[1];
	bz = ((float *)&pcam->uMtx.m_v2)[2];
	cx = ((float *)&pcam->uMtx.m_v0)[0];
	cy = ((float *)&pcam->uMtx.m_v0)[1];
	cz = ((float *)&pcam->uMtx.m_v0)[2];
	((float *)&pcam->bsMtx.m_v0)[0] = -ax;
	((float *)&pcam->bsMtx.m_v1)[0] = -ay;
	((float *)&pcam->bsMtx.m_v2)[0] = -az;
	((float *)&pcam->bsMtx.m_v0)[1] = -bx;
	((float *)&pcam->bsMtx.m_v1)[1] = -by;
	((float *)&pcam->bsMtx.m_v2)[1] = -bz;
	((float *)&pcam->bsMtx.m_v0)[2] = cx;
	((float *)&pcam->bsMtx.m_v1)[2] = cy;
	((float *)&pcam->bsMtx.m_v2)[2] = cz;
	pcam->bsMtx.m_v3 = pcam->pos;
	Camera.pos = GameCamera[cameraIndex].pos;
	Camera.rot = *(vec4 *)&GameCamera[cameraIndex].rot;
	FastMemCopy16(&Camera.uMtx, &GameCamera[cameraIndex].uMtx, sizeof(mtx3));
}

extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");
extern int *gNumLocalBots __asm__("gNumLocalBots");
extern int screenMode __asm__("screenMode");
void Cam_HandleHotspots(int) __asm__("Cam_HandleHotspots");
void DecomposeMtx4ToAng(mtx3 &, vec4f &) __asm__("DecomposeMtx4ToAng");
void UpdateCamera() __asm__("UpdateCamera");
/* Not byte-exact yet: 3 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(UpdateCamera) void UpdateCamera()
{
	int *ignorance_coll_array[16];
	int i;
	{
		int j = 0;
		register int **pa __asm__("$4") = ignorance_coll_array;
		moby **pp = g_CameraIgnoreMobys;
		do {
			moby *pMoby = *pp;
			if (pMoby) {
				if (pMoby->state == 0xfe)
					*pp = 0;
				else if (pMoby->state == 0xfd)
					*pp = 0;
				else {
					*pa = pMoby->collData;
					pMoby->collData = 0;
				}
			}
			pa++;
			pp++;
		} while (++j < 16);
	}
	for (i = 0; i < *gNumLocalHeroes + *gNumLocalBots; i++) {
		GAMECAMERA *gameCam = &GameCamera[i];
		CameraHeroData *camHeroData = &gameCam->camHeroData;
		if (camHeroData && camHeroData->pMoby) {
			UpdateCam *pCurrCam;
			if (camHeroData->state == 0x31 && camHeroData->vehicleMoby)
				camHeroData->vehicleMoby->collData = 0;
			gameCam->camTimer++;
			Camera_HandleScreenFade(i);
			Camera_HandleScreenFlash(i);
			Cam_HandleHotspots(i);
			Camera_UpdateHeroInfo(i, false);
			UpdateAllCameras(i);
			pCurrCam = gameCam->pCurrentUpdCam;
			if (gameCam->disableBlendTimer > 0)
				gameCam->blender.state = 0;
			if ((unsigned short)(gameCam->blender.state - 1) < 2)
				Camera_InitBlender(gameCam->pLastUpdCam);
			if (gameCam->blender.state == 3) {
				Camera_BlendCams(pCurrCam);
			} else {
				gameCam->pos = pCurrCam->pos;
				gameCam->uMtx = pCurrCam->mtx;
			}
			DecomposeMtx4ToAng(gameCam->uMtx, gameCam->rot);
			HandleCameraShake(i, &gameCam->shake, 0);
			HandleCameraShake(i, &gameCam->shakeFwd, 1);
			HandleCameraShake(i, &gameCam->shakeTilt, 2);
			HandleCameraUnderWaterOverlay(i);
			Camera_UpdateFog(gameCam->pos);
			Camera_UpdateFov(i);
			gameCam->external.move.v = 0;
			if (camHeroData->state == 0x31 && camHeroData->vehicleMoby)
				camHeroData->vehicleMoby->collData = (int *)camHeroData->vehicleMoby->pClass->collision;
			GameCameraPos[i] = gameCam->pos;
			FastDecTimer(gameCam->disableBlendTimer);
		}
	}
	if (screenMode == 0)
		Camera_CopyGameCameraToRenderCamera(0);
	for (int k = 0; k < 16; k++) {
		moby *pMoby = g_CameraIgnoreMobys[k];
		if (pMoby)
			pMoby->collData = ignorance_coll_array[k];
	}
}

GAME_SECTION(Camera_resetToFollow) void Camera_resetToFollow(int cameraIndex, bool resetTimer)
{
	GAMECAMERA *gameCam = &GameCamera[cameraIndex];
	Hero *pLocalHero = GB_GetLocalHeroFromSlot(cameraIndex);
	if (pLocalHero->camera) {
		UpdateCameraData(pLocalHero);
	} else {
		gameCam->camHeroData.pMoby = MobyInstances;
		gameCam->camHeroData.pPad = pPad0;
	}
	if (gameCam->pCurrentUpdCam) {
		gameCam->pCurrentUpdCam->active = 0;
		gameCam->pCurrentUpdCam->activation.activate = 0;
		gameCam->pCurrentUpdCam->activation.deactivate = 0;
	}
	gameCam->pCurrentUpdCam = Camera_FindCameraOfType(cameraIndex, 0);
	gameCam->pCurrentUpdCam->gameCamIdx = cameraIndex;
	gameCam->pCurrentUpdCam->active = 1;
	gameCam->pCurrentUpdCam->control = CamControls[cameraIndex];
	gameCam->pCurrentUpdCam->activation.activate = 0;
	gameCam->blender.state = 0;
	Camera_UpdateHeroInfo(cameraIndex, true);
	if (resetTimer)
		gameCam->camTimer = 0;
	Camera_runSetupToNewCam(gameCam->pCurrentUpdCam);
	BackupCurrentCam(cameraIndex);
	{
		UpdateCam *pCam = gameCam->pCurrentUpdCam;
		s128 p = pCam->pos.v;
		vec3 *v = &pCam->lPos;
		gameCam->pos.v = p;
		v->x = vecXFloat(p);
		v->y = vecYFloat(p);
		v->z = vecZFloat(p);
	}
	{
		s128 p = gameCam->camHeroData.pos.v;
		vec3 *v = &gameCam->camStatics.heroNoJump;
		v->x = vecXFloat(p);
		v->y = vecYFloat(p);
		v->z = vecZFloat(p);
	}
	Camera_InitFovSystem(cameraIndex);
}

JUNK_ASM(func_0043D8E8,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tsw $0, 0x4($2)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xf0\n"
	"\tnop\n");

GAME_SECTION(Camera_DestroyReticule) void Camera_DestroyReticule(moby *pMoby)
{
	Reticule.numActive = 0;
}

JUNK_ASM(func_0043D930,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

GAME_SECTION(Camera_UpdateFog) void Camera_UpdateFog(vec4 &pos)
{
}

extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");
Hero *GB_GetLocalHeroFromSlot(int) __asm__("GB_GetLocalHeroFromSlot");
void Camera_StartShake(float, int, vec4, float, float, int) __asm__("Camera_StartShake");
/* Not byte-exact yet: 32 instruction words differ from retail (register allocation, scheduling and branch layout only). */
GAME_SECTION(Camera_StartShake) void Camera_StartShake(float strength, int time, vec4 pos, float fullRad, float noRad, int type)
{
	int i;
	s128 ones;
	for (i = 0; i < *gNumLocalHeroes; i++) {
		GAMECAMERA *pCam = GB_GetLocalHeroFromSlot(i)->camera;
		ones = vecOneFree();
		if (pCam) {
			s128 tmp[1];
			float distSq;
			float actualStrength;
			float noRadSq;
			float fullRadSq;
			CameraShake *pShake;
			s128 d;
			d = vecSub3(pCam->pos.v, pos.v);
			d = vecSquareSelf(d);
			accSum2(d);
			d = accAddZSelf(d, ones);
			noRadSq = noRad * noRad;
			actualStrength = strength;
			tmp[0] = d;
			distSq = vecXFloat(d);
			if (distSq > noRadSq) continue;
			fullRadSq = fullRad * fullRad;
			if (distSq > fullRadSq) actualStrength *= (noRadSq - distSq) / (noRadSq - fullRadSq);
			switch (type) {
			case 1:
				pShake = &pCam->shakeFwd;
				break;
			case 2:
				pShake = &pCam->shakeTilt;
				break;
			case 0:
			default:
				pShake = &pCam->shake;
				break;
			}
			pShake->strength = actualStrength;
			pShake->time = time;
		}
	}
}

JUNK_ASM(func_0043DA90,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\tori $2, $2, 0x1\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $2, $0, 0x1\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

/* v rotated by the quaternion q. */
static inline s128 camRotate(s128 v, s128 q, s128 k)
{
	s128 t;
	VU0_OP("vmulx.xyzw %0, %0, %1x" : "+j"(q) : "j"(k));
	int acc;
	VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(q), "j"(v));
	VU0_OP("vmsubaw.xyz ACC,%1,%2w" : "+l"(acc) : "j"(v), "j"(q));
	VU0_OP("vopmsub.xyz %0,%1,%2" : "=j"(t) : "j"(v), "j"(q), "l"(acc));
	VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(q), "j"(t));
	VU0_OP("vmaddaw.xyz ACC,%1,vf0w" : "+l"(acc) : "j"(v));
	VU0_OP("vopmsub.xyz %0,%1,%2" : "+j"(v) : "j"(t), "j"(q), "l"(acc));
	return v;
}

static inline s128 vecSinCosFree(s128 angle)
{
	register s128 arg __asm__("vf15") = angle;
	s128 res;
	VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(res), "+j"(arg) : "i"(VU0_SIN_COS));
	return res;
}

/* Blend position in polar coordinates and update the camera quaternion. */
/* Not byte-exact yet: 14 instruction words differ from retail. */
GAME_SECTION(Camera_BlendCamsPolQuat) int Camera_BlendCamsPolQuat(UpdateCam *pCurr, CamBlenderPolarQuat *pBlend)
{
	GAMECAMERA *gameCam;
	CameraHeroData *camHeroData;
	float fac;
	PolarSm targetPol;
	vec4 fwd;
	vec4 up;
	vec4 side;
	vec4 center;
	float orgSub;
	vec4 vec2cam;
	register float ang __asm__("$f4");
	vec4 res;

	float rotationAngle;
	s128 fullRot;
	float rotDirUp;
	float one1;
	s128 zero;
	s128 one;
	register s128 sqrt2Hi __asm__("$16");

	if (pBlend->interpFrames <= 0)
		return 1;
	gameCam = &GameCamera[pCurr->gameCamIdx];
	one1 = 1.0f;
	fac = one1 / MB_CosineInterpolate(one1, (float)pBlend->reqInterpFrames,
									  (float)pBlend->interpFrames * pBlend->interpMaxInv);
	camHeroData = &gameCam->camHeroData;
	/* Use the stored camera basis for polar blends, otherwise use the hero axes. */
	if (gameCam->blender.type == 2) {
		register s128 f __asm__("vf1") = pBlend->fwd.v;
		s128 u = pBlend->up.v;
		int acc;
		vec4 *pCenter = &center;
		vec4 *pFwd = &fwd;
		vec4 *pUp = &up;
		*pCenter = gameCam->camHeroData.pos;
		VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(u), "j"(f));
		pFwd->v = f;
		VU0_OP("vopmsub.xyz %0, %0, %1" : "+j"(f) : "j"(u), "l"(acc));
		side.v = f;
		pUp->v = u;
		Camera_Pos2Polar3d(targetPol, pCurr->pos, center, fwd, side, up);
		one = vecOneFree();
	} else {
		register s128 initialOne __asm__("vf2");
		center = pCurr->pos;
		initialOne = vecOneFree();
		one = initialOne;
		{
			s128 tmp[2];
			vec4 unit;
			vec4 *p = &unit;
			register s128 v __asm__("vf1") = vecLoadFree(camHeroData->pMoby->rMtx.m_v0.v);
			s128 prod;

			s64 len;
			prod = vecSquareFree(v);

			initialOne = vecSum3(initialOne, prod);
			unit.v = v;
			len = vecBits(initialOne);
			tmp[0] = initialOne;
			qInvSqrt(initialOne);
			if (len) {
				qWait();
				v = p->v;
				v = qScale3Free(v);
				p->v = v;
			} else {
				v = vecZero3Free();
				tmp[1] = v;
				unit.v = v;
			}
			fwd = unit;
		}
		{
			s128 tmp[2];
			vec4 unit;
			vec4 *p = &unit;
			register s128 src __asm__("vf1") = camHeroData->pMoby->rMtx.m_v2.v;
			s128 sum;
			sum = vecLengthSq3(src, one);
			unit.v = src;
			int len = vecBits(sum);
			tmp[0] = sum;
			qInvSqrt(sum);
			if (len) {
				qWait();
				src = p->v;
				src = qScale3Free(src);
				p->v = src;
			} else {
				src = vecZero3Free();
				tmp[1] = src;
				unit.v = src;
			}
			up = unit;
		}
		targetPol.azimuth = 3.1415927f;
		targetPol.radius = 0.0f;
		targetPol.elevation = 0.0f;
	}
	/* Interpolate the polar coordinates before rotating the offset back into world space. */
	orgSub = FastSubRots(targetPol.azimuth, pBlend->orgPol.azimuth);
	pBlend->orgPol.azimuth = FastAddRots(pBlend->orgPol.azimuth, orgSub * fac);
	float elev =
		FastAddRots(pBlend->orgPol.elevation, FastSubRots(targetPol.elevation, pBlend->orgPol.elevation) * fac);
	register vec4 *base __asm__("$5");
	vec4 *next;
	s128 upOriginal;
	s128 ray;
	{
		/* Keep the current radius read ahead of the target, as in the retail interpolation. */
		float radius = *(volatile float *)&pBlend->orgPol.radius;
		float end = *(volatile float *)&targetPol.radius;
		float delta = end - radius;
		pBlend->orgPol.elevation = elev;
		s128 tmp[1];
		s128 v = fwd.v;
		s128 c = vecCopy(v);
		delta *= fac;
		s128 sq = vecSquare(c);
		register s128 u __asm__("vf5") = one;
		int ac;
		VU0_ASM("vadday.x ACC,%1,%1y" : "=l"(ac) : "j"(sq));
		VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(sq) : "j"(u), "l"(ac));
		radius += delta;
		vecStore(tmp[0], sq);
		int raw = floatBits(radius);
		int bits = vecBits(sq);
		/* Keep the transfer and reciprocal square root together to avoid a second nop. */
		s128 x; VU0_ASM("qmtc2.ni %1, %0" : "=j"(x) : "r"(raw)); VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(x), "j"(sq));
		pBlend->orgPol.radius = radius;
		if (bits) {
			qWait();
			c = vecCopyFree(v);
			c = qScale3Free(c);
		} else {
			VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(c));
		}
		upOriginal = up.v;
		ray = c;
		base = &vec2cam;
		base->v = c;
	}
	{
		s128 v;
		quat q;
		register quat *pq __asm__("$4");
		float az;
		vec4 unit;
		{
			s128 tmp[2];
			register vec4 *p __asm__("$3");
			register s128 src __asm__("vf1") = upOriginal;
			s128 sum = vecSquareFree(src);
			int atok;
			VU0_ASM("vadday.x ACC,%1,%1y" : "=l"(atok) : "j"(sum));
			register s128 argOne __asm__("vf6") = one;
			VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(sum) : "j"(argOne), "l"(atok));
			next = base;
			az = pBlend->orgPol.azimuth;
			v = vecCopy(ray);
			int len = vecBitsFree(sum);
			pq = &q;
			p = &unit;
			vecStore(unit.v, src);
			qInvSqrt(sum);
			tmp[0] = sum;
			if (len) {
				qWait();
				src = p->v;
				src = qScale3Free(src);
				p->v = src;
			} else {
				src = vecZero3Free();
				tmp[1] = src;
				unit.v = src;
			}
		}
		s128 u = unit.v;
		s128 k = vecFromBitsFree(0x3fb504f3);
		float half = az * 0.5f;
		int xb;
		FLOAT_BITS_REG(xb, half);
		register s128 z0 __asm__("vf4");
		VU0_OP("vsub.xyzw %0, vf0, vf0" : "=j"(z0));
		zero = z0;
		s128 sc = vecSinCosFree(vecFromBitsFree(xb));
		u = vecScale3Free(u, sc);
		VU0_OP("vsuby.w %0,%1,%2y" : "+j"(u) : "j"(z0), "j"(sc));
		pq->q = u;
		base->v = camRotate(v, q.q, k);
	}
	/* The half-angle rotations use the bit pattern 0x3fb504f3 for sqrt(2). */
	sqrt2Hi = WORDS_CONST_X(0x3fb50000);
	{
		register s128 upv __asm__("vf3") = vecLoad(up.v);
		register s128 v __asm__("vf1") = vecLoad(vec2cam.v);
		vec4 *sptr = &side;
		int token;
		VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(token) : "j"(upv), "j"(v));
		VU0_OP("vopmsub.xyz %0,%0,%1" : "+j"(v) : "j"(upv), "l"(token));
		s128 tmp[2];
		s128 sum = vecSquareFree(v);
		int accum;
		VU0_OP("vadday.x ACC,%1,%1y" : "=l"(accum) : "j"(sum));
		side.v = v;
		register s128 unitOne __asm__("vf1") = one;
		VU0_OP("vmaddz.x %0,%1,%0z" : "+j"(sum) : "j"(unitOne), "l"(accum));
		int len = vecBits(sum);
		tmp[0] = sum;
		qInvSqrt(sum);
		if (len) {
			qWait();
			v = vecLoadFree(sptr->v);
			v = qScale3Free(v);
			sptr->v = v;
		} else {
			v = vecZero3Free();
			tmp[1] = v;
			side.v = v;
		}
	}
	{
		s128 saved1;
		s128 top;
		s128 saved2;
		s128 upper;
		{
			vec4 *pv = next;
			quat q;
			quat *pq = &q;
			float el;
			vec4 unit;
			s128 axis7;
			{
				s128 tmp[2];

				s128 v = side.v;
				s128 prod;
				register s128 sum __asm__("vf2");
				s64 len;
				prod = vecSquareFree(v);
				register s128 unitOne __asm__("vf3") = one;
				int accum;
				VU0_OP("vadday.x ACC,%1,%1y" : "=l"(accum) : "j"(prod));
				el = pBlend->orgPol.elevation;
				VU0_ASM("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(unitOne), "j"(prod), "l"(accum));
				axis7 = vecLoad(vec2cam.v);
				vec4 *p = &unit;
				len = vecBits(sum);
				vecStore(unit.v, v);
				qInvSqrt(sum);
				tmp[0] = sum;
				if (len) {
					qWait();
					v = p->v;
					v = qScale3Free(v);
					p->v = v;
				} else {
					v = vecZero3Free();
					tmp[1] = v;
					unit.v = v;
				}
			}
			register s128 z0 __asm__("vf4") = zero;
			s128 k;
			int h = 0x3fb504f3;
			k = vecFromBitsFree(h);
			s128 u = unit.v;
			register float half __asm__("$f0") = el * 0.5f;
			register int bit __asm__("$2");
			FLOAT_BITS_REG(bit, half);
			s128 sc = vecSinCosFree(vecFromBitsFree(bit));
			u = vecScale3Free(u, sc);
			VU0_OP("vsuby.w %0,%1,%2y" : "+j"(u) : "j"(z0), "j"(sc));
			pq->q = u;
			s128 rot = q.q;
			s128 t;
			int ac;
			VU0_ASM("vmulx.xyzw %0,%0,%1x" : "+j"(rot) : "j"(k));
			s128 fwd8 = fwd.v;
			VU0_ASM("vopmula.xyz ACC,%1,%2" : "=l"(ac) : "j"(rot), "j"(axis7));
			float rad = targetPol.radius;
			VU0_ASM("vmsubaw.xyz ACC,%1,%2w" : "+l"(ac) : "j"(axis7), "j"(rot));
			s128 ctr = center.v;
			VU0_ASM("vopmsub.xyz %0,%1,%2" : "=j"(t) : "j"(axis7), "j"(rot), "l"(ac));
			s128 c = vecCopy(fwd8);
			VU0_ASM("vopmula.xyz ACC,%1,%2" : "=l"(ac) : "j"(rot), "j"(t));
			s128 m;
			m = vecSquareFree(c);
			VU0_ASM("vmaddaw.xyz ACC,%1,vf0w" : "+l"(ac) : "j"(axis7));
			int xb;
			FLOAT_BITS_REG(xb, rad);
			VU0_ASM("vopmsub.xyz %0,%1,%2" : "+j"(axis7) : "j"(t), "j"(rot), "l"(ac));
			register s128 x __asm__("vf5") = vecFromBits(xb);
			pv->v = axis7;
			s128 tmp[1];
			s128 sq;
			VU0_ASM("vadday.x ACC,%1,%1y" : "=l"(ac) : "j"(m));
			VU0_ASM("vmaddz.x %0,%1,%2z" : "=j"(sq) : "j"(one), "j"(m), "l"(ac));
			s128 vo = vec2cam.v;
			qRsqrt(x, sq);
			ctr = vecAdd3Free(ctr, vo);
			int bits = vecBits(sq);
			pBlend->pos.v = ctr;
			tmp[0] = sq;
			if (bits) {
				qWait();
				c = vecCopyFree(fwd8);
				c = qScale3Free(c);
			} else {
				VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(c));
			}
			top = up.v;
			saved1 = c;
		}
		{
			vec4 *pv = next;
			quat q;
			quat *pq = &q;
			register float el __asm__("$f1");
			vec4 unit;
			s128 v;
			{
				vec4 *ptr;
				s128 tmp[2];
				register s128 sum __asm__("vf2") = vecSquareFree(top);
				int acc;
				VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(sum));
				register s128 o __asm__("vf3") = one;
				v = vecCopy(saved1);
				VU0_OP("vmaddz.x %0,%1,%0z" : "+j"(sum) : "j"(o), "l"(acc));
				vec2cam.v = saved1;
				el = targetPol.azimuth;
				int len = vecBits(sum);
				ptr = &unit;
				unit.v = top;
				qInvSqrt(sum);
				tmp[0] = sum;
				if (len) {
					qWait();
					top = ptr->v;
					top = qScale3Free(top);
					ptr->v = top;
				} else {
					top = vecZero3Free();
					tmp[1] = top;
					unit.v = top;
				}
			}
			register s128 z0 __asm__("vf3") = zero;
			s128 k;
			register int h __asm__("$3") = 0x3fb504f3;
			VU0_OP("qmtc2.ni %1,%0" : "=j"(k) : "r"(h));
			s128 u = unit.v;
			register float half __asm__("$f0") = el * 0.5f;
			int bit;
			FLOAT_BITS_REG(bit, half);
			s128 sc = vecSinCosFree(vecFromBitsFree(bit));
			u = vecScale3Free(u, sc);
			VU0_OP("vsuby.w %0,%1,%2y" : "+j"(u) : "j"(z0), "j"(sc));
			pq->q = u;
			upper = up.v;
			saved2 = camRotate(v, q.q, k);
			vecStore(pv->v, saved2);
		}
		{
			vec4 *p = &side;
			s128 upv = upper;
			s128 v = vec2cam.v;
			int token;
			VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(token) : "j"(upv), "j"(v));
			VU0_OP("vopmsub.xyz %0,%0,%1" : "+j"(v) : "j"(upv), "l"(token));
			s128 tmp[2];
			register s128 sum __asm__("vf2") = vecSquareFree(v);
			int accum;
			VU0_OP("vadday.x ACC,%1,%1y" : "=l"(accum) : "j"(sum));
			p->v = v;
			register s128 unitOne __asm__("vf4") = one;
			VU0_OP("vmaddz.x %0,%1,%0z" : "+j"(sum) : "j"(unitOne), "l"(accum));
			int len = vecBits(sum);
			tmp[0] = sum;
			qInvSqrt(sum);
			if (len) {
				qWait();
				v = vecLoadFree(p->v);
				v = qScale3Free(v);
				p->v = v;
			} else {
				v = vecZero3Free();
				side.v = v;
				vecStore(tmp[1], v);
			}
		}
		vec4 vec;
		vec4 *dest;
		register s128 m0 __asm__("vf3");
		register s128 q15 __asm__("vf15");
		{
			vec4 *pv = next;
			quat q;
			register quat *pq __asm__("$4") = &q;
			float el;
			vec4 unit;
			s128 fifth;
			{
				s128 tmp[2];

				s128 v = side.v;

				register s128 sum __asm__("vf2");
				s64 len;
				sum = vecSquareFree(v);
				register s128 unitOne __asm__("vf6") = one;
				int accum;
				VU0_OP("vadday.x ACC,%1,%1y" : "=l"(accum) : "j"(sum));
				el = targetPol.elevation;
				VU0_ASM("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(unitOne), "j"(sum), "l"(accum));
				fifth = vecLoad(vec2cam.v);
				vec4 *p = &unit;
				len = vecBits(sum);
				vecStore(unit.v, v);
				qInvSqrt(sum);
				tmp[0] = sum;
				if (len) {
					qWait();
					v = p->v;
					v = qScale3Free(v);
					p->v = v;
				} else {
					v = vecZero3Free();
					tmp[1] = v;
					unit.v = v;
				}
			}
			s128 v = fifth;
			register float half __asm__("$f0") = el * 0.5f;
			register int raw __asm__("$2") = 0x3fb504f3;
			register s128 u __asm__("vf3") = unit.v;
			s128 k;
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(k) : "r"(raw));
			register int bit __asm__("$3");
			FLOAT_BITS_REG(bit, half);
			gameCam->pos = pBlend->pos;
			register s128 scTemp __asm__("$5") = vecSinCos(vecFromBitsFree(bit));
			s128 sc;
			VU0_OP("qmtc2.ni %1,%0" : "=j"(sc) : "r"(scTemp));
			dest = &vec;
			register s128 z0 __asm__("vf2") = zero;
			VU0_OP("vmulx.xyz %0,%0,%1x" : "+j"(u) : "j"(sc));
			VU0_ASM("vsuby.w %0,%1,%2y" : "+j"(u) : "j"(z0), "j"(sc));
			register s128 src __asm__("vf2") = vecLoadFree(pBlend->orgQuat.q);
			pq->q = u;
			q15 = src;
			m0 = pCurr->mtx.m_v0.v;
			v = camRotate(v, q.q, k);
			vecStore(pv->v, v);
		}
		mtx3 lastMtx;
		float dot;

		{

			register s128 r0 __asm__("vf27");
			register s128 r1 __asm__("vf28");
			register s128 r2 __asm__("vf29");

			s128 t;

			VU0_ASM("vcallms %3\n\tvnop" : "=j"(r0), "=j"(r1), "=j"(r2) : "i"(VU0_QUAT_TO_MATRIX), "j"(q15));

			s128 one4;
			{
				s128 tmp[1];
				register s128 prod __asm__("vf1");
				int token;
				VU0_ASM("vmul.xyzw %0,%1,%2" : "=j"(prod) : "j"(r2), "j"(m0));
				t = vecCopyFree(r2);
				VU0_ASM("vadday.x ACC,%1,%1y" : "=l"(token) : "j"(prod));
				lastMtx.m_v0.v = r0;
				one4 = one;
				VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(prod) : "j"(one4), "l"(token));
				vecStore(lastMtx.m_v1.v, r1);
				tmp[0] = prod;
				dot = vecXFloatVu(prod);
			}
			lastMtx.m_v2.v = r2;

			s128 x = vecFromBitsFree(wordsFromFloat(dot));
			t = vecScale3Free(t, x);
			m0 = vecSub3Free(m0, t);
			{
				s128 v;
				s128 tmp[2];
				s128 sum;
				int len;
				sum = vecSquareFree(m0);
				vecStore(vec.v, m0);
				int ac;
				VU0_OP("vadday.x ACC,%1,%1y" : "=l"(ac) : "j"(sum));
				VU0_OP("vmaddz.x %0,%1,%0z" : "+j"(sum) : "j"(one4), "l"(ac));
				len = vecBits(sum);
				tmp[0] = sum;
				qInvSqrt(sum);
				if (len) {
					qWait();
					v = dest->v;
					v = qScale3Free(v);
					dest->v = v;
				} else {
					v = vecZero3Free();
					tmp[1] = v;
					vec.v = v;
				}
			}
		}
		float arc;
		{
			s128 tmp[1];
			s128 v = vecLoadFree(vec.v);
			s128 l = vecLoadFree(lastMtx.m_v0.v);
			l = vecMul4Free(l, v);
			s128 z = one;
			int tok;
			VU0_OP("vadday.x ACC,%1,%1y" : "=l"(tok) : "j"(l));
			VU0_OP("vmaddz.x %0,%1,%0z" : "+j"(l) : "j"(z), "l"(tok));
			s128 product = l;
			tmp[0] = product;
			arc = FastArcSin(vecXFloatVu(product));
		}
		{
			s128 tmp[1];
			s128 l = vecLoad(vec.v);
			s128 v = vecLoad(lastMtx.m_v1.v);
			l = vecMul4Free(l, v);
			s128 z = one;
			float half = 1.5707964f;
			int tok;
			VU0_OP("vadday.x ACC,%1,%1y" : "=l"(tok) : "j"(l));
			VU0_OP("vmaddz.x %0,%1,%0z" : "+j"(l) : "j"(z), "l"(tok));
			s128 product = l;
			tmp[0] = product;
			ang = half - arc;
			if (vecXFloatVu(product) < 0.0f)
				ang = -ang;
		}
		if (fastAbs(orgSub) > 1.5707964f) {
			if ((orgSub >= 0.0f && ang < 0.0f) || (orgSub < 0.0f && ang >= 0.0f)) {
				if (ang < 0.0f)
					ang += 6.2831855f;
				else
					ang -= 6.2831855f;
			}
		}
		register s128 uu __asm__("vf6");
		s128 sideRot;
		{
			register s128 side __asm__("vf5");
			/* Turn the previous camera basis towards the new view direction. */
			rotationAngle = ang * fac;
			if (fastAbs(rotationAngle) < 1e-05f) {
				res = lastMtx.m_v0;
				side = lastMtx.m_v1.v;
			} else {
				register s128 q __asm__("vf1") = lastMtx.m_v2.v;
				register s128 rz __asm__("vf5") = zero;
				register s128 k __asm__("vf2") = vecFromBitsFree(0x3fb504f3);
				s128 trigBits = vecSinCosFree(vecFromBitsFree(floatBits(rotationAngle * 0.5f)));
				register s128 sc __asm__("vf4");
				sc = trigBits;
				q = vecScale3Free(q, sc);
				VU0_OP("vsuby.w %0,%1,%2y" : "+j"(q) : "j"(rz), "j"(sc));
				{
					s128 q2;
					VU0_OP("vmulx.xyzw %0, %1, %2x" : "=j"(q2) : "j"(q), "j"(k));
					s128 v = lastMtx.m_v0.v;
					s128 t;
					int token;
					register int raw __asm__("$2") = 0x3fb504f3;
					s128 sk;
					VU0_OP("qmtc2 %1,%0" : "=j"(sk) : "r"(raw));
					s128 xside = lastMtx.m_v1.v;
					VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(token) : "j"(q2), "j"(v));
					VU0_OP("vmulx.xyzw %0,%0,%1x" : "+j"(q) : "j"(sk));
					VU0_OP("vmsubaw.xyz ACC,%1,%2w" : "+l"(token) : "j"(v), "j"(q2));
					VU0_OP("vopmsub.xyz %0,%1,%2" : "=j"(t) : "j"(v), "j"(q2), "l"(token));
					VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(token) : "j"(q2), "j"(t));
					VU0_OP("vmaddaw.xyz ACC,%1,vf0w" : "+l"(token) : "j"(v));
					VU0_OP("vopmsub.xyz %0,%1,%2" : "+j"(v) : "j"(t), "j"(q2), "l"(token));
					VU0_ASM("vopmula.xyz ACC,%1,%2" : "=l"(token) : "j"(q), "j"(xside));
					vecStore(res.v, v);
					s128 t2;
					VU0_OP("vmsubaw.xyz ACC,%1,%2w" : "+l"(token) : "j"(xside), "j"(q));
					VU0_OP("vopmsub.xyz %0,%1,%2" : "=j"(t2) : "j"(xside), "j"(q), "l"(token));
					VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(token) : "j"(q), "j"(t2));
					VU0_OP("vmaddaw.xyz ACC,%1,vf0w" : "+l"(token) : "j"(xside));
					VU0_OP("vopmsub.xyz %0,%1,%2" : "+j"(xside) : "j"(t2), "j"(q), "l"(token));
					side = xside;
				}
			}
			if (fastAbs(ang) < 1e-05f) {
				fullRot = lastMtx.m_v0.v;
			} else {
				s128 vx = lastMtx.m_v0.v;
				s128 axis = lastMtx.m_v2.v;
				s128 scale = vecFromBitsFree(0x3fb504f3);
				s128 zz = zero;
				register float halfVal __asm__("$f0") = ang * 0.5f;
				int halfBits;
				FLOAT_BITS_REG(halfBits, halfVal);
				register s128 angleArg __asm__("vf15") = vecFromBitsFree(halfBits);
				register s128 trigBits __asm__("$3");
				VU0_OP("vcallms %2\n\tqmfc2.i %0,%1" : "=r"(trigBits), "+j"(angleArg) : "i"(VU0_SIN_COS));
				s128 trig;
				trig = trigBits;
				s128 rot = axis;
				rot = vecScale3Free(rot, trig);
				VU0_OP("vsuby.w %0,%1,%2y" : "+j"(rot) : "j"(zz), "j"(trig));
				fullRot = camRotate(vx, rot, scale);
			}
			s128 f0;
			f0 = pCurr->mtx.m_v0.v;
			s128 f1 = fullRot;
			s128 sq;
			VU0_ASM("vmul.xyzw %0,%1,%2" : "=j"(sq) : "j"(f1), "j"(f0));
			register s128 uu __asm__("vf3") = one;
			int token;
			VU0_ASM("vadday.x ACC,%1,%1y" : "=l"(token) : "j"(sq));
			sideRot = side;
			VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(sq) : "j"(uu), "l"(token));
			s128 tmp[1];
			tmp[0] = sq;
			dot = FastArcSin(vecXFloatVu(sq));
		}
		register float initH __asm__("$f1") = 1.5707964f;
		register s128 sum __asm__("vf1");
		register s128 axis __asm__("vf5");
		register float delta __asm__("$f4") = initH - dot;
		{
			s128 f0 = pCurr->mtx.m_v2.v;
			register s128 f1 __asm__("vf4") = fullRot;
			register s128 sq __asm__("vf1");
			VU0_OP("vmul.xyzw %0,%1,%2" : "=j"(sq) : "j"(f1), "j"(f0));
			uu = one;
			int token;
			VU0_OP("vadday.x ACC,%1,%1y" : "=l"(token) : "j"(sq));
			VU0_OP("vmaddz.x %0,%1,%0z" : "+j"(sq) : "j"(uu), "l"(token));
			s128 tmp[1];
			tmp[0] = sq;
			axis = sideRot;
			rotDirUp = vecXFloatVu(sq);
			float origin = 0.0f;
			if (rotDirUp >= origin)
				rotDirUp = 1.0f;
			else
				rotDirUp = -1.0f;
		}
		{
			VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(sum) : "j"(axis));
			s128 old;
			register vec4 *pv __asm__("$5");
			quat q;
			register quat *pq __asm__("$4");
			vec4 unit;
			float turn = delta * rotDirUp;
			{
				vec4 *p;
				s128 v;
				s128 tmp[2];

				int len;
				int token;
				VU0_ASM("vadday.x ACC,%1,%1y" : "=l"(token) : "j"(sum));
				VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(sum) : "j"(uu), "l"(token));
				pv = &res;
				old = vecLoadFree(res.v);
				turn *= fac;
				len = vecBits(sum);

				pq = &q;
				p = &unit;
				vecStore(unit.v, axis);
				qInvSqrt(sum);
				tmp[0] = sum;
				if (len) {
					qWait();
					v = p->v;
					v = qScale3Free(v);
					p->v = v;
				} else {
					v = vecZero3Free();
					unit.v = v;
					vecStore(tmp[1], v);
				}
			}
			s128 un = unit.v;
			s128 k = vecFromBitsFree((long)sqrt2Hi + 0x4f3);
			s128 z0 = zero;
			float halfTurn = turn * 0.5f;
			int halfBits;
			FLOAT_BITS_REG(halfBits, halfTurn);
			vec4 n0;
			vec4 *nptr = &n0;
			s128 trig = vecSinCosFree(vecFromBitsFree(halfBits));
			un = vecScale3Free(un, trig);
			VU0_OP("vsuby.w %0,%1,%2y" : "+j"(un) : "j"(z0), "j"(trig));
			pq->q = un;
			pv->v = camRotate(old, q.q, k);
			{
				s128 tmp[2];

				s128 v = res.v;
				s128 prod;
				register s128 sum __asm__("vf2");
				s64 len;
				prod = vecSquare(v);
				register s128 unit6 __asm__("vf6") = one;
				int token;
				VU0_ASM("vadday.x ACC,%1,%1y" : "=l"(token) : "j"(prod));
				VU0_ASM("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(unit6), "j"(prod), "l"(token));
				n0.v = v;
				len = vecBits(sum);
				tmp[0] = sum;
				qInvSqrt(sum);
				if (len) {
					qWait();
					v = nptr->v;
					v = qScale3Free(v);
					nptr->v = v;
				} else {
					VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(v));
					tmp[1] = v;
					n0.v = v;
				}
			}
			register s128 s __asm__("vf3");
			register s128 rv __asm__("vf1") = vecLoadFree(res.v);
			s128 g = vecLoadFree(camHeroData->groundGravity.v);
			int acc;
			VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(g), "j"(rv));
			float neg = -1.0f;
			s = vecCopyFree(rv);
			int xb;
			FLOAT_BITS_ORDERED(xb, neg);
			VU0_ASM("vopmsub.xyz %0,%1,%2" : "+j"(s) : "j"(rv), "j"(g), "l"(acc));
			{
				s128 tmp[1];
				s128 sq;
				register s128 uu __asm__("vf5") = one;
				VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(s));
				s128 x = vecFromBits(xb);
				VU0_ASM("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(sq));
				s128 ct = vecCopy(s);
				VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(sq) : "j"(uu), "l"(acc));
				vec4 row0 = n0;
				qRsqrt(x, sq);
				int bits = vecBits(sq);
				tmp[0] = sq;
				s128 c;
				if (bits) {
					qWait();
					c = vecCopy(ct);
					c = qScale3Free(c);
				} else {
					c = vecCopy(s);
					VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(c));
				}
				s = vecCopyFree(c);
				gameCam->uMtx.m_v0 = row0;
			}
			mtx3 *m = &gameCam->uMtx;
			__typeof__(&pBlend->q) dest = &pBlend->q;
			s128 vv = res.v;
			VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(vv), "j"(s));
			m->m_v1.v = s;
			VU0_OP("vopmsub.xyz %0,%0,%1" : "+j"(s) : "j"(vv), "l"(acc));
			m->m_v2.v = s;
			/* Store the orientation for the next blend frame. */
			SetFromMat3(dest, *m);
		}
		pBlend->orgQuat = pBlend->q;
		FastDecTimer(pBlend->interpFrames);
	}
	return 0;
}
