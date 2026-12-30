#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mathutil.h"
#include "guber/Hero.h"
#include "globals.h"
#include "fastfunc.h"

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

extern float kFpsCameraExtRadius __asm__("kFpsCameraExtRadius");
extern COLLOUTPUT CollOutput __asm__("CollOutput");
extern s128 CollOutputPush __asm__("CollOutputPush");
float CollMovingSphere(vec4 p0, vec4 p1, float radius, int flags, moby *pSkip) __asm__("CollMovingSphere");
int CollLine_Fix(vec4 *start, vec4 *end, int flags, moby *pIgnore, void *pOut) __asm__("CollLine_Fix");
int CollMobysSphere_Fix(vec4 &pos, float radius, int collFlags, moby *pMoby, void *pDamIn) __asm__("CollMobysSphere_Fix");
int CollCameraLine(vec4 *start, vec4 *end) __asm__("CollCameraLine");
float OrganicDelt(float &val, float target, float &speed, float accel, float deccel, float limit) __asm__("OrganicDelt");

#define fpsJoin(xy, zw)                                                                                                     \
	({                                                                                                                      \
		s128 v_;                                                                                                            \
		MMI_OP("pcpyld %0, %1, %2" : "=r"(v_) : "r"(zw), "r"(xy));                                                          \
		v_;                                                                                                                 \
	}) /* xy in the low half, zw in the high half */
#define fpsTurn3(v, x, y, z, acc)                                                                                           \
	({                                                                                                                      \
		s128 r_;                                                                                                            \
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v));                                                    \
		VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v));                                         \
		VU0_OP("vmaddz.xyzw %0, %2, %3z" : "=j"(r_) : "l"(acc), "j"(z), "j"(v));                                            \
		r_;                                                                                                                 \
	}) /* v by the rows x, y and z */
#define fpsSumAcc(v, weight, acc)                                                                                           \
	({                                                                                                                      \
		s128 sum_, v_ = (v), weight_ = (weight);                                                                            \
		VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_));                                                              \
		VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc));                                      \
		sum_;                                                                                                               \
	})
#define fpsPinned(v, weight, acc, vf)                                                                                       \
	({                                                                                                                      \
		register s128 sum_ __asm__("vf1");                                                                                  \
		s128 v_ = (v);                                                                                                      \
		register s128 weight_ __asm__(vf) = (weight);                                                                       \
		VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_));                                                              \
		VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc));                                      \
		sum_;                                                                                                               \
	}) /* x + y + z of v in the x lane */

/* |a.xyz - b.xyz| */
static inline float fpsCameraDistance(s128 a, s128 b, s128 one)
{
	s128 saved[2];
	int acc;
	return vecXFloatVu(vecSqrtXSaved(fpsPinned(vecSquareFree(vecSub3Free(a, b)), one, acc, "vf5"), saved));
}
static inline float fpsLineDistance(s128 a, s128 b, s128 one)
{
	s128 saved[2];
	int acc;
	return vecXFloatVu(vecSqrtXSaved(fpsPinned(vecSquareFree(vecSub3Free(a, b)), one, acc, "vf4"), saved));
}
static inline float fpsHitDistance(s128 a, s128 b, s128 one)
{
	s128 saved[2];
	int acc;
	return vecXFloatVu(vecSqrtXSaved(fpsPinned(vecSquareFree(vecSub3Free(a, b)), one, acc, "vf2"), saved));
}

/* |a.xyz - b.xyz|^2 */

static inline float fpsDistanceSq(s128 a, s128 b, s128 one)
{
	s128 saved[1];
	s128 sum;
	int acc;
	float f;

	sum = fpsSumAcc(vecSquareFree(vecSub3Free(a, b)), one, acc);
	f = vecXFloatVu(sum);
	saved[0] = sum;
	return f;
}

/* Reuse the input register pair for the return value to preserve Euler scheduling. */
static inline s128 fpsExtensionSinCos(float angle)
{
	s128 pair;
	register s128 arg __asm__("vf15");
	FLOAT_BITS_REG(pair, angle);
	VU0_OP("qmtc2.ni %1, %0" : "=j"(arg) : "r"(pair));
	VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(arg) : "i"(VU0_SIN_COS));
	return pair;
}

static inline void fpsEulerRows(mtx3 &m, const vec4f &r)
{
	float sc[2];

	float sx, cx, sy, cy, sz, cz, sxsy, cxsy;
	s128 lanes;

	lanes = fpsExtensionSinCos(r.x);
	sc[0] = vecXFloat(lanes);
	sc[1] = vecXFloat(__builtin_prot3w(lanes));
	sx = sc[0];
	cx = sc[1];
	lanes = fpsExtensionSinCos(r.y);
	sc[0] = vecXFloat(lanes);
	sc[1] = vecXFloat(__builtin_prot3w(lanes));
	sy = sc[0];
	cy = sc[1];
	lanes = fpsExtensionSinCos(r.z);
	sc[0] = vecXFloat(lanes);
	sc[1] = vecXFloat(__builtin_prot3w(lanes));
	sz = sc[0];
	cz = sc[1];
	sxsy = sx * sy;
	cxsy = cx * sy;
	m.m_v0.v = fpsJoin(floatsJoinXy(cy * cz, cy * sz), floatsJoinZ0(-sy));
	m.m_v1.v = fpsJoin(floatsJoinXy(cz * sxsy - cx * sz, cx * cz + sxsy * sz), floatsJoinZ0(cy * sx));
	m.m_v2.v = wordsJoinXyZw(floatsJoinXy(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), floatsJoinZ0(cx * cy));
}

/* Normalize the offset and scale it for the collision probe, near point and camera. */
static inline s128 fpsScaleTo(s128 v, float len, s128 one)
{
	s128 saved[1];
	s128 sum;
	register s128 out __asm__("vf3");
	int acc;
	int bits;
	FLOAT_BITS_ORDERED(bits, len);
	VU0_OP("vmove.xyzw %0, %1" : "=j"(out) : "j"(v));
	register s128 scale __asm__("vf2") = vecFromBits(bits);
	register s128 sq __asm__("vf1");
	VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(out));
	sum = fpsPinned(sq, one, acc, "vf4");
	qRsqrt(scale, sum);
	saved[0] = sum;
	if (vecBitsFree(sum)) VU0_ASM("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "=j"(out) : "j"(v));
	else VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(out));
	return out;
}

static inline s128 fpsScaleToNear(s128 v, float len, s128 one)
{
	s128 saved[1];
	s128 sum;
	register s128 out __asm__("vf3");
	int acc;
	VU0_OP("vmove.xyzw %0, %1" : "=j"(out) : "j"(v));
	int bits;
	FLOAT_BITS_ORDERED(bits, len);
	register s128 sq __asm__("vf1");
	VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(out));
	register s128 scale __asm__("vf2") = vecFromBitsFree(bits);
	sum = fpsPinned(sq, one, acc, "vf6");
	qRsqrt(scale, sum);
	saved[0] = sum;
	if (vecBitsFree(sum)) VU0_ASM("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "=j"(out) : "j"(v));
	else VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(out));
	return out;
}

static inline s128 fpsScaleToCamera(s128 v, float len, s128 one)
{
	s128 saved[1];
	s128 sum;
	register s128 out __asm__("vf3");
	int acc;
	int b = floatBits(len);
	register s128 weight __asm__("vf6") = one;
	VU0_ASM("vmove.xyzw %0, %1" : "=j"(out) : "j"(v));
	register s128 lenv __asm__("vf2");
	VU0_ASM("qmtc2.ni %1,%0" : "=j"(lenv) : "r"(b));
	sum = fpsPinned(vecSquareNewFree(out), weight, acc, "vf6");
	qRsqrt(lenv, sum);
	saved[0] = sum;
	if (vecBitsFree(sum)) VU0_ASM("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "=j"(out) : "j"(v));
	else VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(out));
	return out;
}

/* Not byte-exact yet: 4 instruction words differ in the saved hit position register and near-point load order. */
GAME_SECTION(FPSCam_HandleExtension) void FPSCam_HandleExtension(FpsCamVars &camera, vec4 input, vec4 centerPos)
{
	Hero *pHero = (Hero *)camera.pHero;
	vec4 p1 = input;
	vec4 desiredPos = input;
	float max_extension = ({
		s128 saved[2];
		s128 v = vecLoadFree(camera.ext_pos_ofs.v);
		s128 sq = vecSquareFree(v);
		s128 one = vecOneFree();
		int fAcc;
		VU0_OP("vadday.x ACC,%1,%1y" : "=l"(fAcc) : "j"(sq));
		VU0_OP("vmaddz.x %0,%0,%1z" : "+j"(one) : "j"(sq), "l"(fAcc));
		s128 root;
		int q;
		saved[0] = one;
		VU0_OP("vsqrt Q, %1x" : "=h"(q) : "j"(one));
		VU0_OP("vwaitq" : : "h"(q));
		VU0_OP("vaddq.x %0, vf0, Q" : "=j"(root) : "h"(q));
		saved[1] = root;
		vecXFloatVu(root);
	});

	mtx3 ext_mtx;

	float res;
	vec4 coll_check;
	int acc;

	res = max_extension;
	if (pHero->fps.camHeroOfs < 1.15f) {
		if (fastAbs(fpsDistanceSq(p1.v, centerPos.v, vecOneFree())) > 0.01f) {
			float t = CollMovingSphere(centerPos, p1, kFpsCameraRadius, 0x10004, camera.pExcludeMoby);
			if (t < 1.0f && (CollOutput.pMoby == 0 || t > 0.0f)) p1 = CollOutput.push;
		}
	}
	if (max_extension == 0.0f) {
		camera.pos = p1;
		return;
	}
	if (camera.flags & 4) {
		camera.flags &= ~4;
		OrganicDelt(camera.ext_extension, 0.0f, camera.ext_entension_speed, 0.022222223f, 0.044444446f, 1.3333334f);
	} else {
		coll_check.v = ({
			s128 v_ = camera.ext_pos_ofs.v;
			register s128 r_ __asm__("vf4");
			register s128 x __asm__("vf1") = camera.mtx.m_v0.v;
			register s128 y __asm__("vf2") = camera.mtx.m_v1.v;
			VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v_));
			VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v_));
			VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(camera.mtx.m_v2.v), "j"(v_));
			VU0_OP("vmaddw.xyzw %0, vf0, %2w" : "=&j"(r_) : "l"(acc), "j"(v_));
			r_;
		});
		coll_check.v = fpsScaleTo(vecCopyFree(coll_check.v), max_extension + 0.5f, vecOneFree());
		{
			register s128 ext __asm__("vf3") = coll_check.v;
			register s128 src __asm__("vf5") = desiredPos.v;
			VU0_OP("vadd.xyz %0, %0, %1" : "+j"(ext) : "j"(src));
			coll_check.v = ext;
		}
		if (CollLine_Fix(&p1, &coll_check, 4, camera.pExcludeMoby, 0)) {
			vec4 hit = CollOutput.ip;
			moby *pMoby = CollOutput.pMoby;
			if (pMoby && pMoby->oClass != 0xd54 && pMoby->oClass != 0x268b && pMoby->oClass != 0x2667 &&
				CollMobysSphere_Fix(camera.pos, 0.51f, 0, camera.pExcludeMoby, 0)) {
				res = fpsHitDistance(desiredPos.v, hit.v, vecOneFree()) - 0.5f;
			} else if (CollLine_Fix(&p1, &coll_check, 2, camera.pExcludeMoby, 0) &&
					   (CollOutput.pMoby == 0 || CollOutput.pMoby->oClass != 0x2667)) {
				res = fpsLineDistance(vecLoadFree(desiredPos.v), CollOutput.ip.v, vecOneFree()) - 0.5f;
			}
			if (res < 0.0f) {
				camera.pos = p1;
				return;
			}
		}
		if (CollCameraLine(&p1, &coll_check)) {
			res = fpsCameraDistance(vecLoadFree(desiredPos.v), vecLoadFree(CollOutput.ip.v), vecOneFree()) - 0.5f;
			if (res < 0.0f) {
				camera.pos = p1;
				return;
			}
		}
		if (res < camera.ext_extension) {
			camera.ext_extension = res;
			camera.ext_entension_speed = 0.0f;
		} else if (camera.ext_extension < res) {
			camera.ext_entension_speed = camera.ext_entension_speed >? 0.0f;
			OrganicDelt(camera.ext_extension, res, camera.ext_entension_speed, 0.0055555557f, 0.0055555557f, 0.33333334f);
		}
	}
	{

		s128 near;
		camera.pos.v = ({
			register s128 v_ __asm__("vf3") = camera.ext_pos_ofs.v;
			s128 r_;
			VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(camera.mtx.m_v0.v), "j"(v_));
			VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(camera.mtx.m_v1.v), "j"(v_));
			VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(camera.mtx.m_v2.v), "j"(v_));
			VU0_OP("vmaddw.xyzw %0, vf0, %2w" : "=&j"(r_) : "l"(acc), "j"(v_));
			r_;
		});
		s128 first = fpsScaleToNear(vecCopyFree(camera.pos.v), camera.ext_extension - 1.0f, vecOneFree());
		register s128 second __asm__("vf4") = camera.pos.v;
		near = vecCopy(first);
		s128 scaled = fpsScaleToCamera(second, camera.ext_extension, vecOneFree());
		register s128 dest __asm__("vf1") = desiredPos.v;
		register int id __asm__("$2") = 0xd;
		register s128 pos __asm__("vf2");
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(pos) : "j"(scaled));
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(pos) : "j"(dest));
		camera.pos.v = pos;
		register s128 near2 __asm__("vf5") = near;
		VU0_OP("vadd.xyz %0,%0,%1" : "+j"(near2) : "j"(p1.v));
		near = near2;
		register s128 start __asm__("vf1") = near;
		if (pHero->gadgets[0].id == id) {
			if (((u8 *)pHero->gadgets[0].pMoby->pVar)[0x12] &&
				CollMovingSphere(({
									 vec4 inp;
									 register s128 bits __asm__("$4");
									 VU0_OP("qmfc2.ni %0,%1" : "=r"(bits) : "j"(start));
									 inp.v = bits;
									 inp;
								 }),
								 camera.pos, kFpsCameraExtRadius, 0x20004, camera.pExcludeMoby) < 1.0f)
				camera.pos.v = CollOutputPush;
		}
	}
	{
		s128 m0 = camera.mtx.m_v0.v;
		s128 m1 = camera.mtx.m_v1.v;
		s128 m2 = camera.mtx.m_v2.v;
		fpsEulerRows(ext_mtx, camera.ext_rot_ofs);
		s128 axis0 = ext_mtx.m_v0.v;
		camera.mtx.m_v0.v = fpsTurn3(axis0, m0, m1, m2, acc);
		s128 axis1 = ext_mtx.m_v1.v;
		camera.mtx.m_v1.v = ({
			register s128 r_ __asm__("vf3");
			VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m0), "j"(axis1));
			VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m1), "j"(axis1));
			VU0_OP("vmaddz.xyzw %0, %2, %3z" : "=j"(r_) : "l"(acc), "j"(m2), "j"(axis1));
			r_;
		});
		s128 axis2 = ext_mtx.m_v2.v;
		camera.mtx.m_v2.v = fpsTurn3(axis2, m0, m1, m2, acc);
	}
}

#undef fpsJoin
#undef fpsTurn3
#undef fpsSumAcc
#undef fpsPinned
