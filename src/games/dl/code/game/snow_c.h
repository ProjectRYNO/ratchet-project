#ifndef SNOW_C_H
#define SNOW_C_H

#include "vector.h"

struct SnowCube { // 0x20
	/* 0x00 */ vec4 seed;
	/* 0x10 */ SnowCube *p_next;
	/* 0x14 */ u16 vis[2];
	/* 0x18 */ u16 num_particles;
	/* 0x1a */ signed char ipos[3];
	/* 0x1d */ u8 pad[3];
};

struct SnowData { // 0x3f30
	/* 0x0000 */ mtx4 rotation[2];
	/* 0x0080 */ mtx4 hMtx[2];
	/* 0x0100 */ vec4 view_pos[2];
	/* 0x0120 */ vec4 origin;
	/* 0x0130 */ vec4 nearby_origin;
	/* 0x0140 */ vec4 velocity;
	/* 0x0150 */ vec4 frustum;
	/* 0x0160 */ vec4 spline_seed;
	/* 0x0170 */ float spline_t[2];
	/* 0x0178 */ int time[2];
	/* 0x0180 */ SnowCube cubes[490];
	/* 0x3ec0 */ SnowCube *p_head;
	/* 0x3ec4 */ SnowCube *p_garbage;
	/* 0x3ec8 */ float cube_size;
	/* 0x3ecc */ float grid_size;
	/* 0x3ed0 */ float cube_size_recip;
	/* 0x3ed4 */ float grid_size_recip;
	/* 0x3ed8 */ float spline_tension_parameter;
	/* 0x3edc */ u32 GSloc;
	/* 0x3ee0 */ u16 expanded_view_bits;
	/* 0x3ee2 */ u16 reduced_guard_bits;
	/* 0x3ef0 */ vec4 user_plane;
	/* 0x3f00 */ vec4 RGBA;
	/* 0x3f10 */ float motion_fade;
	/* 0x3f14 */ float flake_radius;
	/* 0x3f18 */ float rate;
	/* 0x3f1c */ float descent_speed;
	/* 0x3f20 */ float flurry_amplitude;
	/* 0x3f24 */ float flurry_period;
};

extern u32 SnowTexture[64] __asm__("SnowTexture");
extern SnowData snow __asm__("snow");

void InitSnowParticles() __asm__("InitSnowParticles");

#endif
