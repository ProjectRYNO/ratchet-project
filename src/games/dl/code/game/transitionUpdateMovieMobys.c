// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/system/transition_scene_mobys_update.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "effectsCommonVector.h"

typedef union transitionUpdateMovieMobysVector {
	/* 0x00 */ s128 q;
	/* 0x00 */ f32 f[4];
} transitionUpdateMovieMobysVector_t;

typedef struct transitionUpdateMovieMobysMoby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ s8 state;
	/* 0x21 */ u8 pad21[0x11];
	/* 0x32 */ s16 range;
	/* 0x34 */ u16 flags;
	/* 0x36 */ u8 pad36[0xe];
	/* 0x44 */ f32 blend;
	/* 0x48 */ u8 pad48[0xe];
	/* 0x56 */ u8 bounds_anim_id;
	/* 0x57 */ u8 pad57[0xd];
	/* 0x64 */ u8 f64;
	/* 0x65 */ u8 pad65[0x43];
	/* 0xa8 */ void (*update)(struct transitionUpdateMovieMobysMoby *);
	/* 0xac */ s128 *keys;
	/* 0xb0 */ u8 padB0[0xc];
	/* 0xbc */ s16 classId;
} transitionUpdateMovieMobysMoby_t;

typedef struct transitionUpdateMovieMobysScene {
	/* 0x00 */ u8 pad0[0x78];
	/* 0x78 */ s32 frame;
	/* 0x7c */ u8 pad7C[8];
	/* 0x84 */ s16 count;
	/* 0x86 */ u8 pad86[0x16a];
	/* 0x1f0 */ transitionUpdateMovieMobysMoby_t *moby[1];
} transitionUpdateMovieMobysScene_t;

extern transitionUpdateMovieMobysScene_t Scene;
extern void AnimEvaluateResolve(transitionUpdateMovieMobysMoby_t *);
extern void PostUpdateMoby(transitionUpdateMovieMobysMoby_t *);
extern void Transition_UpdateClankEffects(transitionUpdateMovieMobysMoby_t *);

/* The point between two keys. */
static inline s128 blend(const s128 *keys, f32 t)
{
	return vu0_add_xyz(vu0_scale_xyz(keys[0], vu0_float_x(1.0f - t)), vu0_scale_xyz(keys[1], vu0_float_x(t)));
}

static inline void add(s128 *place, s128 offset)
{
	*place = vu0_add_xyz(*place, offset);
}

/* Moves every object of a scene to its place in the current frame, between two of its keys, and draws it. */
GAME_SECTION(Transition_UpdateMovieMobys) void Transition_UpdateMovieMobys(void)
{
	s32 i;

	for (i = 0; i < Scene.count; i++) {
		transitionUpdateMovieMobysMoby_t *moby = Scene.moby[i];
		s32 key;

		moby->blend = (f32)Scene.frame * 0.5f;
		AnimEvaluateResolve(moby);
		key = Scene.frame >> 1;
		moby->position = blend(&moby->keys[key], moby->blend - (f32)key);
		if (moby->classId == 0x2567) {
			transitionUpdateMovieMobysVector_t offset;

			offset.q = 0;
			offset.f[0] = -4.0f;
			offset.f[1] = 4.0f;
			offset.f[2] = 8.0f;
			add(&moby->position, offset.q);
		}
		moby->f64 = 0xff;
		moby->range = 0x1ff;
		if (moby->state >= 0 && moby->update != NULL && !(moby->flags & 2)) {
			moby->update(moby);
		}
		moby->bounds_anim_id = 0xff;
		PostUpdateMoby(moby);
		if (moby->classId == 10) {
			Transition_UpdateClankEffects(moby);
		}
	}
}
