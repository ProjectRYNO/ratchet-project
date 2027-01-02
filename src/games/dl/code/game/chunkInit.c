// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/debris_moby_init_vars.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "chunkVu.h"
#include "chunkState.h"

extern s32 GetMobyCornVerts(chunkMoby_t *, void *, void *, s32);
extern void GetMobyBangleVolume(chunkMoby_t *, s32, void *);
extern s128 MB_GetLocalSpaceVector(chunkMoby_t *, s128, s32);

/* Sets up a debris moby's variables: velocity, spin, gravity, lifetime, bounce sound, mode and pivot. */
GAME_SECTION(CS_InitChunk) void CS_InitChunk(chunkMoby_t *moby, s32 mode, s32 index, s128 *velocity, s128 *spin, f32 gravity, s32 sound, s32 life, s32 extra)
{
	chunkVars_t *pvars = moby->vars;
	s128 center;
	s128 v;
	s128 off;
	gravity *= 0.00027777778f;
	moby->collision = 0;
	moby->flags |= 0x100;
	pvars->velocity.q = *velocity;
	pvars->spin.q = *spin;
	pvars->bounceDamp = 0.45f;
	pvars->bounceDrag = 0.033333335f;
	pvars->spinDamp = 0.5f;
	pvars->spinDrag = 0.0130899706f;
	pvars->gravity = gravity;
	pvars->rotGravity = 0.0017453293f;
	pvars->timer = life;
	pvars->sound = sound;
	pvars->flags = extra;
	pvars->kind = mode;
	pvars->pointCount = 0;
	pvars->count = 0;
	pvars->points = 0;
	switch (mode) {
	case 0:
		pvars->center.q = vu0_scale_xyz(moby->bounds.q, vu0_const_x(0x3a800000));
		{
			union { /* 0x00 */ f32 value; /* 0x00 */ u32 bits; } w;
			w.value = moby->bounds.a.w * 0.0009765625f;
			pvars->center.q = vu0_set_w(pvars->center.q, vu0_upper((u64)w.bits << 32));
		}
		off = moby->position;
		v = pvars->center.q;
		v = vu0_sub_xyz(v, off);
		pvars->center.q = v;
		pvars->center.q = MB_GetLocalSpaceVector(moby, v, 0);
		break;
	case 2:
		pvars->bangle = index;
		moby->bangles = ((u32)1 << index) | 0x8000;
		pvars->pointCount = GetMobyCornVerts(moby, &pvars->center, pvars->points, index);
		off = moby->position;
		v = pvars->center.q;
		v = vu0_sub_xyz(v, off);
		pvars->center.q = v;
		pvars->center.q = MB_GetLocalSpaceVector(moby, v, 0);
		break;
	case 3:
		pvars->center.q = vu0_scale_xyz(moby->bounds.q, vu0_const_x(0x3a800000));
		{
			union { /* 0x00 */ f32 value; /* 0x00 */ u32 bits; } w;
			w.value = moby->bounds.a.w * 0.0009765625f;
			pvars->center.q = vu0_set_w(pvars->center.q, vu0_upper((u64)w.bits << 32));
		}
		off = moby->position;
		v = pvars->center.q;
		v = vu0_sub_xyz(v, off);
		pvars->center.q = v;
		pvars->center.q = MB_GetLocalSpaceVector(moby, v, 0);
		break;
	case 1:
		pvars->bangle = index;
		moby->bangles = ((u32)1 << index) | 0x8000;
		GetMobyBangleVolume(moby, index, &center);
		off = moby->position;
		v = center;
		v = vu0_sub_xyz(v, off);
		pvars->center.q = v;
		pvars->center.q = MB_GetLocalSpaceVector(moby, v, 0);
		break;
	}
}
