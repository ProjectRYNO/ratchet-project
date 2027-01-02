// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/moby_debris_ball_update.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "chunkVu.h"
#include "chunkState.h"

extern void CS_MoveFree_Sphere(chunkMoby_t *);
extern s32 CS_DoCollision_Sphere(chunkMoby_t *);
extern void CS_AddRotationVel(chunkMoby_t *, s128 *, s128 *);
extern s128 MB_FindGravity(s128, s32);
extern f32 Delt(f32 *, f32, f32);
extern s128 VecReflect3(s128, s128);
extern s128 QuatSlerp(s128, s128, f32);
extern s32 sound_MobyPlay(s32, s32, chunkMoby_t *);
extern void sound_SetOffset(s32, const s128 *);
extern chunkRow_t CollOutputNormal;

/* Sets a vector to another one scaled to length 1; a zero vector stays zero. */
static inline void set_unit(chunkRow_t *out, const chunkRow_t *v)
{
	chunkRow_t r;

	r.q = v->q;
	vu0_normalize(&r.q);
	*out = r;
}

/* The dot product of two vectors. */
static inline f32 dot(s128 a, s128 b)
{
	s128 saved[1];
	s32 acc;

	saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
	return vu0_read_x(saved[0]);
}

/* The length of a vector in the x lane. */
static inline s128 length_xyz(s128 v)
{
	s128 saved[2];
	s128 product = vu0_square(v);
	s32 acc;

	product = vu0_sum_acc(product, vu0_ones(), acc);
	return vu0_sqrt_into(product, saved, product);
}

/* Moves a ball that touches the ground: it bounces, slows down and rolls. */
GAME_SECTION(CS_SphereType_Move) s32 CS_SphereType_Move(chunkMoby_t *moby)
{
	chunkVars_t *vars = moby->vars;

	CS_MoveFree_Sphere(moby);
	if (CS_DoCollision_Sphere(moby)) {
		s128 side, ground, up;

		set_unit(&CollOutputNormal, &CollOutputNormal);
		side = vu0_cross_xyz(CollOutputNormal.q, vars->velocity.q, CollOutputNormal.q);
		CS_AddRotationVel(moby, &vars->spin.q, &side);
		ground = MB_FindGravity(moby->position, 1);
		up = CollOutputNormal.q;
		if (0.7f < dot(ground, up)) {
			f32 fall = dot(vars->velocity.q, up);
			f32 bounce = fall * 0.5f;
			s128 push;

			if (fabs_asm(bounce) < 0.033333335f) {
				bounce = 0.0f;
			}
			push = vu0_resize_at(&up, fall + bounce);
			vars->velocity.q = vu0_sub_xyz(vars->velocity.q, push);
			if (bounce == 0.0f) {
				f32 speed;
				s128 axis, spin, roll;
				s32 acc;

				vu0_store_x(&speed, length_xyz(vars->velocity.q));
				Delt(&speed, 0.033333335f, 0.0019444445f);
				axis = vu0_resize_at(&vars->velocity.q, speed);
				vars->velocity.q = axis;
				vu0_cross_to(spin, CollOutputNormal.q, axis);
				axis = spin;
				vu0_square_self(spin);
				{
					f32 sine = sqrt_asm(vec_x(vu0_to_quad(vu0_sum4_own(spin, acc)))) * -0.5f / vu0_load_f(&vars->center.a.w);
					s128 w = vu0_w_float(sqrt_asm(1.0f - sine * sine));

					vu0_resize4_to(roll, axis, sine, acc);
					roll = vu0_set_w(roll, vu0_w_float(vec_w_r(w)));
				}
				vars->spin.q = QuatSlerp(vars->spin.q, roll, 0.1f);
			}
			if (0.033333335f <= fabs_asm(fall)) {
				s32 sound = -1;

				if (vars->sound != 0xff) {
					sound = sound_MobyPlay(vars->sound, 0, moby);
				}
				if (sound != -1) {
					sound_SetOffset(sound, &vars->center.q);
				}
			}
		} else {
			vars->velocity.q = VecReflect3(vars->velocity.q, CollOutputNormal.q);
		}
	}
	return 0;
}
