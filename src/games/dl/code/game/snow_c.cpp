#include "common.h"
#include "game_section.h"
#include "draw.h"
#include "camera.h"
#include "snow_c.h"
#include "game_vu0.h"

extern ViewContext VC __asm__("VC");
extern CAMERA CameraState __asm__("D_229A80");
extern int worldUpdateTime[1] __asm__("worldUpdateTime");
/* the snow's draw state, cleared at each init */
extern unsigned char snowDrawState[0x40] __asm__("D_26EFF0");
extern "C" int rand();
void FastMemSet(void *, int, int) __asm__("FastMemSet");
#define ispPairConst(loWord, hiWord) ({ u64 pair_; int hi_, lo_; __asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1" : "=r"(hi_), "=r"(lo_), "=r"(pair_) : "i"(hiWord), "i"(loWord)); pair_; })
static inline s128 ispPack(u64 xy, u64 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
	return v;
}
static inline s128 ispScale(s128 a, s128 b)
{
	s128 result;
	__asm__("vmulx.xyzw %0, %1, %2x" : "=j"(result) : "j"(a), "j"(b));
	return result;
}
static inline s128 ispScaleXyz(s128 v, s128 scale)
{
	__asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
}
/* the x lane of a second vector added to all four lanes */
static inline s128 ispAddToAll(s128 v, s128 x)
{
	s128 sum;
	__asm__("vaddx.xyzw %0, %1, %2x" : "=j"(sum) : "j"(v), "j"(x));
	return sum;
}
/* four random numbers from 1 to 2 */
static inline s128 ispRandomVector()
{
	s128 least, range;
	float x, y, z, w;

	range = WORDS_CONST_X(0x30000000);
	least = WORDS_CONST_X(0x3f800000);
	x = rand();
	y = rand();
	z = rand();
	w = rand();
	return ispAddToAll(ispScale(wordsJoinXyZwOrZero(floatsJoinXy(x, y), floatsJoinXy(z, w)), range), least);
}
/* Sets up the snow: links all the cubes in one list at random seeds and fills in the default settings. */
GAME_SECTION(InitSnowParticles) void InitSnowParticles()
{
	ViewContext *vc;
	SnowCube *cube = snow.cubes;
	s128 unit, eye;
	int i;
	float one;

	for (i = 0; i < 490; i++, cube++) {
		cube->seed.v = ispRandomVector();
		cube->vis[1] = 0xffff;
		cube->vis[0] = 0xffff;
		cube->p_next = &cube[1];
	}
	cube--;
	cube->p_next = 0;
	snow.expanded_view_bits = 0x103f;
	snow.p_head = 0;
	snow.p_garbage = snow.cubes;
	vc = &VC;
	snow.frustum.v = wordsJoinXyZwOrZero(FLOATS_LOAD_PAIR(vc->xratio, vc->yratio), FLOATS_LOAD_PAIR(vc->D, 10000.0f));
	snow.cube_size = 3500.0f;
	snow.cube_size_recip = 1.0f / 3500.0f;
	snow.grid_size = 28000.0f;
	snow.grid_size_recip = 1.0f / 28000.0f;
	snow.reduced_guard_bits = 0x2fc0;
	unit = ispPack(ispPairConst(0, 0), ispPairConst(0, 0x3f800000));
	snow.origin.v = unit;
	one = 1.0f;
	snow.spline_seed.v = ispRandomVector();
	snow.spline_t[1] = 0.0f;
	snow.hMtx[1] = CameraState.hMtx;
	snow.rotation[1] = CameraState.rMtx;
	eye = CameraState.pos.v;
	eye = ispScaleXyz(eye, WORDS_CONST_X(0x44800000));
	snow.view_pos[1].v = eye;
	snow.time[1] = worldUpdateTime[0];
	snow.user_plane.v = unit;
	snow.spline_tension_parameter = one;
	if (snow.rate == snow.spline_t[1]) {
		snow.RGBA.v = ispPack(ispPairConst(0x43480000, 0x43480000), ispPairConst(0x43480000, 0x42480000));
		snow.motion_fade = one;
		snow.flake_radius = 400.0f;
		snow.descent_speed = 1500.0f;
		snow.flurry_amplitude = 1000.0f;
		snow.flurry_period = 0.5f;
	}
	FastMemSet(snowDrawState, 0, 0x40);
}
