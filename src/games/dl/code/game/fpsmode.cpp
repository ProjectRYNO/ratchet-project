#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mathutil.h"
#include "guber/Hero.h"

extern MathUtilities MU __asm__("D_222010");
void FPSCam_HandleExtension(FpsCamVars &camera, vec4 pos, vec4 centerPos) __asm__("FPSCam_HandleExtension");
void FPSCam_Reset(FpsCamVars &camera, vec4 &pos, float initial_z_rot, float initial_y_rot) __asm__("FPSCam_Reset");

/* sin(a) in the low word, cos(a) in the second */
static inline s128 fpsSinCos(float a)
{
	register s128 arg __asm__("vf15");
	s128 bits;
	s128 sc;
	FLOAT_BITS_REG(bits, a);
	VU0_OP("qmtc2.ni %1, %0" : "=j"(arg) : "r"(bits));
	VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(sc), "+j"(arg) : "i"(VU0_SIN_COS));
	return sc;
}

float kFpsCameraRadius __asm__("kFpsCameraRadius") GAME_GP_DATA = 0.4f;
void FPSCam_Init(FpsCamVars &camera, vec4 &pos, float initial_z_rot, float initial_y_rot, moby *pExcludeMoby) __asm__("FPSCam_Init");
/* Not byte-exact yet: 152 instruction words differ from retail (FPU register allocation and scheduling of the Euler-matrix build; retail also keeps all three sin/cos pairs on the stack). */
GAME_SECTION(FPSCam_Init) void FPSCam_Init(FpsCamVars &camera, vec4 &pos, float initial_z_rot, float initial_y_rot, moby *pExcludeMoby)
{
	vec4f cam_rot;
	float sincos[2];
	float sx, cx, sy, cy, sz, cz;
	camera.z_speed_current = 0.0f;
	{
		s128 a = fpsSinCos(*(volatile float *)&camera.z_speed_current);
		s128 b = fpsSinCos(initial_y_rot);
		s128 c;
		sx = vecLowFloat(a);
		cx = vecLowFloat(wordsYzxFree(a));
		c = fpsSinCos(initial_z_rot);
		sy = vecLowFloat(b);
		cy = vecLowFloat(wordsYzxFree(b));
		sz = vecLowFloat(c);
		cz = vecLowFloat(wordsYzxFree(c));
	}
	{
		float sxsy = sx * sy;
		float cxsy = cx * sy;
		s128 r0, r1, r2;
		float m10 = cz * sxsy - cx * sz;
		float m11 = cx * cz + sxsy * sz;
		float m20 = cxsy * cz + sx * sz;
		float m21 = -cz * sx + cxsy * sz;
		r1 = wordsJoinLowFree(wordsMergeLowFree(0, cy * sx), wordsMergeLowFree(m11, m10));
		camera.z_speed_max_quick = 0.104719765f;
		camera.z_speed_max_aim = 0.052359883f;
		r2 = wordsJoinLowFree(wordsMergeLowFree(0, cx * cy), wordsMergeLowFree(m21, m20));
		r0 = wordsJoinLowFree(wordsMergeLowFree(0, -sy), wordsMergeLowFree(cy * sz, cy * cz));
		camera.z_accel_quick = 0.0034906587f;
		camera.z_accel_aim = 0.0019392548f;
		camera.y_target_slowness_factor = 0.6f;
		camera.strafe_turn_factor = 0.666f;
		camera.strafe_tilt_factor = 0.85f;
		camera.max_target_angle = 0.34906584f;
		camera.range = 45.0f;
		camera.z_target_slowness_factor_aim = 0.5f;
		camera.y_speed_max = 0.03490659f;
		camera.y_accel = 0.0014544411f;
		camera.pExcludeMoby = pExcludeMoby;
		camera.max_y_rot = 1.4835298f;
		camera.min_y_rot = -1.4835298f;
		camera.z_rot = initial_z_rot;
		camera.y_rot = initial_y_rot;
		camera.y_speed_current = 0.0f;
		camera.snap_hold_time = 0;
		camera.snap_input = 0.0f;
		camera.quick_turn_input_time = 0;
		camera.state = 0;
		camera.cam_slot = 0;
		camera.camSettingsIndex = 0;
		camera.pTarget = 0;
		camera.target_blend_fac = 0.0f;
		camera.target_vel.v = 0;
		cam_rot.x = 0.0f;
		cam_rot.y = initial_y_rot;
		cam_rot.z = initial_z_rot;
		cam_rot.w = 0.0f;
		sincos[0] = sx;
		sincos[1] = cx;
		camera.mtx.m_v1.v = r1;
		camera.mtx.m_v2.v = r2;
		camera.facing_dir.v = r0;
		camera.mtx.m_v0.v = r0;
		sincos[0] = sy;
		sincos[1] = cy;
		sincos[0] = sz;
		sincos[1] = cz;
	}
	camera.pos = pos;
	camera.prevCamPos = pos;
	camera.camRadius = kFpsCameraRadius;
	/* Keep the stack copies retail writes (the rotation and the last sin/cos pair). */
	__asm__ volatile("" : : "m"(cam_rot), "m"(sincos[0]), "m"(sincos[1]));
}

/* Not byte-exact yet: 77 instruction words differ from retail (FPU scheduling and register allocation of the Euler-matrix build only). */
GAME_SECTION(FPSCam_Reset) void FPSCam_Reset(FpsCamVars &camera, vec4 &pos, float initial_z_rot, float initial_y_rot)
{
	volatile vec4f cam_rot;
	volatile float sincos[2];
	float sx, cx, sy, cy, sz, cz;
	camera.z_speed_current = 0.0f;
	camera.target_vel.v = 0;
	camera.z_rot = initial_z_rot;
	camera.y_rot = initial_y_rot;
	{
		s128 a = fpsSinCos(*(volatile float *)&camera.z_speed_current);
		s128 b;
		s128 c;
		camera.y_speed_current = 0.0f;
		b = fpsSinCos(initial_y_rot);
		sx = vecLowFloat(a);
		cx = vecLowFloat(wordsYzxFree(a));
		c = fpsSinCos(initial_z_rot);
		sy = vecLowFloat(b);
		cy = vecLowFloat(wordsYzxFree(b));
		sz = vecLowFloat(c);
		cz = vecLowFloat(wordsYzxFree(c));
	}
	camera.state = 0;
	camera.pTarget = 0;
	camera.target_blend_fac = 0.0f;
	sincos[0] = sx;
	sincos[1] = cx;
	sincos[0] = sy;
	sincos[1] = cy;
	cam_rot.x = 0.0f;
	{
		float sxsy = sx * sy;
		float cxsy = cx * sy;
		s128 r0, r1, r2;
		float m10 = cz * sxsy - cx * sz;
		float m11 = cx * cz + sxsy * sz;
		float m20 = cxsy * cz + sx * sz;
		float m21 = -cz * sx + cxsy * sz;
		r2 = wordsJoinLowFree(wordsMergeLowFree(0, cx * cy), wordsMergeLowFree(m21, m20));
		camera.mtx.m_v2.v = r2;
		r0 = wordsJoinLowFree(wordsMergeLowFree(0, -sy), wordsMergeLowFree(cy * sz, cy * cz));
		r1 = wordsJoinLowFree(wordsMergeLowFree(0, cy * sx), wordsMergeLowFree(m11, m10));
		camera.mtx.m_v0.v = r0;
		camera.mtx.m_v1.v = r1;
	}
	cam_rot.y = initial_y_rot;
	camera.pos = pos;
	cam_rot.z = initial_z_rot;
	camera.prevCamPos = pos;
	cam_rot.w = 0.0f;
	sincos[0] = sz;
	sincos[1] = cz;
	FPSCam_HandleExtension(camera, pos, pos);
	camera.y_rot = (camera.y_rot <? camera.max_y_rot) >? camera.min_y_rot;
	camera.facing_dir.v = MU.GetVectorSphere(1.0f, camera.z_rot, -camera.y_rot);
}

JUNK_ASM(func_00457ED8,
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xd0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/fpsmode", FPSCam_HandleExtension);
