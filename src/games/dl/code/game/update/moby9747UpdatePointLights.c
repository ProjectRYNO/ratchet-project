// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf8
// SPDX-License-Identifier: GPL-3.0-only
// License text in ../drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/weapons/multi_launcher_update_flare_light.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "updateVector.h"

typedef struct {
	/* 0x00 */ u8 pad00[0xe0];
	/* 0xe0 */ s128 up;
} FlareJoint;

typedef struct {
	/* 0x00 */ u8 pad00[0x5c0];
	/* 0x5c0 */ s128 position;
	/* 0x5d0 */ u8 pad5D0[0x2660 - 0x5d0];
	/* 0x2660 */ u8 f2660;
	/* 0x2661 */ u8 pad2661[0x2ef0 - 0x2661];
	/* 0x2ef0 */ FlareJoint *f2EF0;
} FlareOwnerHero;

typedef struct {
	/* 0x00 */ u8 pad00[0x88];
	/* 0x88 */ FlareOwnerHero *owner;
	/* 0x8c */ u8 pad8C[0x98 - 0x8c];
	/* 0x98 */ s16 light;
	/* 0x9a */ s16 timer;
} FlareVars;

typedef struct {
	/* 0x00 */ u8 pad00[0x54];
	/* 0x54 */ u8 state;
	/* 0x55 */ u8 pad55[0xac - 0x55];
	/* 0xac */ FlareVars *vars;
	/* 0xb0 */ u8 padB0[0xd0 - 0xb0];
	/* 0xd0 */ s128 fD0;
} FlareMoby;

typedef struct {
	/* 0x00 */ s128 color;
	/* 0x10 */ s128 pos;
} FlareLight;

extern FlareLight PointLights[];
extern void GetMobyJointWorld(void *, s32, s128 *);
extern s32 CreatePointLight(const void *position, f32 x, f32 y, f32 z, f32 w, f32 size);
extern void DeletePointLight(s32);
extern s32 FastDecTimer___dupe2(s16 *);

/* The channels of the flare's colour at a share of its brightness. */
static inline void tint(f32 amount, f32 unit, f32 *red, f32 *blue, f32 *green)
{
	*red = amount * unit;
	*blue = amount * 0.8f * unit;
	*green = amount * 0.5f * unit;
}

/* Keeps the flare's light at its owner while the timer runs, fading it in the last frames, and frees the light afterwards. */
GAME_SECTION(M9747_UpdatePointLights) void M9747_UpdatePointLights(FlareMoby *self)
{
	FlareVars *vars = self->vars;
	s128 pos;
	s128 offset;
	f32 red;
	f32 green;
	f32 blue;

	if (vars->owner == 0) {
		return;
	}
	if (self->state != 2 && vars->timer > 0) {
		if (vars->timer >= 13) {
			tint(15 - vars->timer, 0.33333334f, &red, &blue, &green);
		} else {
			tint(vars->timer, 0.083333336f, &red, &blue, &green);
		}
		if (vars->owner->f2660) {
			offset = self->fD0;
			offset = vu0_scale_lit(offset, -1.0f);
			GetMobyJointWorld(self, 0, &pos);
		} else {
			offset = vars->owner->position;
			GetMobyJointWorld(self, 0, &pos);
		}
		pos = vu0_add_xyz(pos, offset);
		pos = vu0_add_xyz(pos, vu0_scale_lit(vars->owner->f2EF0->up, 0.3f));
		if (vars->light == -1) {
			vars->light = CreatePointLight(&pos, 8.0f, 0.0f, red, blue, green);
		} else {
			s128 color = vu0_join(vu0_quad_floats(red, blue), vu0_z_and_zero(green));
			FlareLight *light = &PointLights[vars->light];
			s128 at = pos;
			light->pos = at;
			at = vu0_set_w(at, vu0_w_const(0x4100));
			light->pos = at;
			light->color = vu0_set_xyz(light->color, color);
		}
		FastDecTimer___dupe2(&vars->timer);
	} else if (vars->light != -1) {
		DeletePointLight(vars->light);
		vars->light = -1;
		vars->timer = 0;
	}
	if (self->state == 2) {
		if (vars->light != -1) {
			DeletePointLight(vars->light);
		}
		vars->light = -1;
		vars->timer = 0;
	}
}
