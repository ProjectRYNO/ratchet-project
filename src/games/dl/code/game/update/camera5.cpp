// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6
#include "common.h"
#include "game_section.h"

#include "camera.h"
#include "guber/RemoteHero.h"
#include "update/fxuEuler.h"
extern GAMECAMERA GameCamera[4] __asm__("GameCamera");
void Camera_DeactivateCurrent(int) __asm__("Camera_DeactivateCurrent");

static inline void exitRows(mtx4 &mat, const vec4f &r)
{
	float sc[2];
	float sx, cx, sy, cy, sz, cz, sxsy, cxsy;
	int vf15;
	s128 lx, ly, lz;
	FXU_SIN_COS(lx, r.x, vf15);
	FXU_SIN_COS(ly, r.y, vf15);
	FXU_SIN_COS(lz, r.z, vf15);
	sc[0] = vecLowFloat(lx);
	sc[1] = vecLowFloat(__builtin_prot3w(lx));
	sx = sc[0];
	cx = sc[1];
	sc[0] = vecLowFloat(ly);
	sc[1] = vecLowFloat(__builtin_prot3w(ly));
	sy = sc[0];
	cy = sc[1];
	sc[0] = vecLowFloat(lz);
	sc[1] = vecLowFloat(__builtin_prot3w(lz));
	sz = sc[0];
	cz = sc[1];
	sxsy = sx * sy;
	cxsy = cx * sy;
	VU0_OP("sqc2 vf0, %0" : "=m"(mat.m_v3.v));
	mat.m_v0.v = wordsJoinXyZw(floatsJoinXy(cy * cz, cy * sz), floatsJoinZ0(-sy));
	mat.m_v1.v = wordsJoinXyZw(floatsJoinXy(cz * sxsy - cx * sz, cx * cz + sxsy * sz), floatsJoinZ0(cy * sx));
	mat.m_v2.v = wordsJoinXyZw(floatsJoinXy(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), floatsJoinZ0(cx * cy));
}

static inline s128 exitResize(s128 v, float length)
{
	s128 saved[2];
	s128 one = vecOneFree();
	int bitsLength;
	FLOAT_BITS_REG(bitsLength, length);
	s128 scale = vecFromBitsFree(bitsLength);
	s128 r = v;
	s128 prod = vecSquareFree(r);
	/* Track ACC through the slot that receives the squared length. */
	VU0_OP("vadday.x ACC, %1, %1y" : "=m"(saved[0]) : "j"(prod));
	s128 sum;
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(one), "j"(prod), "m"(saved[0]));
	int q;
	VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(sum)) {
		VU0_ASM("vwaitq" : : "h"(q));
		r = qScale3Free(v);
	} else {
		r = vecClear3Free(r);
	}
	return r;
}

extern "C" GAME_SECTION(Camera_DeactivateMobyDrivenCam) void Camera_DeactivateMobyDrivenCam(int cameraIndex, int exitFlags)
{
	mtx4 mat;
	GAMECAMERA *gameCam = &GameCamera[cameraIndex];
	UpdateCam *pCam = gameCam->pCurrentUpdCam;
	if (pCam->type != 5)
		return;
	Camera_DeactivateCurrent(cameraIndex);
	switch (exitFlags) {
	case 0: {
		exitRows(mat, gameCam->camHeroData.rot);
		pCam->mtx.m_v0 = mat.m_v0;
		pCam->mtx.m_v1 = mat.m_v1;
		pCam->mtx.m_v2 = mat.m_v2;
		s128 back = exitResize(mat.m_v0.v, -1.0f);
		s128 up = exitResize(mat.m_v2.v, 1.2f);
		pCam->pos.v = vecAdd3Free(gameCam->camHeroData.pos.v, up);
		pCam->pos.v = vecAdd3Free(pCam->pos.v, back);
		gameCam->pCurrentUpdCam->bumpOff = 1;
		break;
	}
	case 1:
		pCam->activation.deactivate = 3;
		break;
	case 2:
		gameCam->blender.reqType = 0;
		pCam->activation.deactivate = 2;
		GameCamera[cameraIndex].blender.blendData.posData.reqPosInterpAdd = 0.018f;
		GameCamera[cameraIndex].blender.blendData.posData.reqQuatInterpAdd = 0.018f;
		break;
	case 3:
		pCam->activation.deactivate = 4;
		break;
	case 4:
		gameCam->blender.reqType = 0;
		pCam->activation.deactivate = 5;
		GameCamera[cameraIndex].blender.blendData.posData.reqPosInterpAdd = 0.018f;
		GameCamera[cameraIndex].blender.blendData.posData.reqQuatInterpAdd = 0.018f;
		break;
	}
}

// D21: stranded delay-slot instructions and padding after a return. No incoming references.
JUNK_ASM(func_00420CE0,
	"\tsb $5, 0x88($3)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");
