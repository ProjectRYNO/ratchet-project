// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/moby_debris_piece_update.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "chunkVu.h"
#include "chunkState.h"

extern void CS_MovePivot(chunkMoby_t *);
extern void CS_MoveFree(chunkMoby_t *);
extern s32 CS_DoCollision(chunkMoby_t *);
extern void CS_AddRotationVel(chunkMoby_t *, s128 *, s128 *);
extern s128 MB_FindGravity(s128, s32);
extern s32 CS_ReflectVector(chunkVars_t *, chunkRow_t *, s128 *, f32, f32);
extern int CS_AttachPivot(chunkMoby_t *, s32, s128 *);
extern s32 sound_MobyPlay(s32, s32, chunkMoby_t *);
extern void sound_SetOffset(s16, const s128 *);
extern chunkRow_t CollOutputNormal;

/* Sets a vector to another one scaled to length 1; a zero vector stays zero. */
static inline void set_unit(chunkRow_t *out, const chunkRow_t *v)
{
	chunkRow_t r;

	r.q = v->q;
	vu0_normalize(&r.q);
	*out = r;
}

/* Moves a piece that has touched the ground less than three times and plays its sound; returns 1 when it is done. */
GAME_SECTION(CS_BlockType_Move) s32 CS_BlockType_Move(chunkMoby_t *moby)
{
	chunkVars_t *vars = moby->vars;
	s128 side;
	chunkRow_t ground;
	s32 hit, sound;

	if (vars->count >= 3) {
		return 1;
	}
	if (vars->count != 0) {
		CS_MovePivot(moby);
	} else {
		CS_MoveFree(moby);
	}
	hit = CS_DoCollision(moby);
	if (hit != -1) {
		set_unit(&CollOutputNormal, &CollOutputNormal);
		sound = -1;
		side = vu0_cross_xyz(CollOutputNormal.q, vars->velocity.q, CollOutputNormal.q);
		CS_AddRotationVel(moby, &vars->spin.q, &side);
		ground.q = MB_FindGravity(moby->position, 1);
		if (CS_ReflectVector(vars, &CollOutputNormal, &ground.q, vars->bounceDamp, vars->bounceDrag) == 0) {
			if (vars->sound != 0xff && vars->count == 0) {
				sound = sound_MobyPlay(vars->sound, 0, moby);
			}
			CS_AttachPivot(moby, hit, &ground.q);
		} else if (vars->sound != 0xff) {
			sound = sound_MobyPlay(vars->sound, 0, moby);
		}
		if (sound != -1) {
			sound_SetOffset(sound, &vars->center.q);
		}
	}
	return 0;
}
