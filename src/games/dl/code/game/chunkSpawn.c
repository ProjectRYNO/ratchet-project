// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2 @stackargs
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/moby_spawn_debris.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "chunkVu.h"
#include "chunkState.h"

#include "stack_args.h"
#include "stack_args_front.h"
extern void GetMobyBangleStats(chunkMoby_t *, s32 *, s32 *);
extern s32 MobyCornExists(chunkMoby_t *, s32);
extern chunkMoby_t *CreateMoby(s32, s32);
extern void MB_SpawnInit(chunkMoby_t *, chunkMoby_t *);
extern void PostUpdateMobyBsphere(chunkMoby_t *);
extern f32 FastSin(f32);
extern void MB_randVector(s128 *, f32, f32);
extern void CS_InitChunk(chunkMoby_t *, s32, s32, s128 *, s128 *, f32, s32, s32, s32);
extern void UpdateMoby_357(void);
extern u8 MobyClassLookup[];
extern chunkClass_t *MobyClassPtrs[];
extern s32 MobyJointCacheNumAvailableJoints;

static inline void euler_rows(chunkMoby_t *moby)
{
	f32 *angle = &moby->rot.a.x;
	f32 sc[2];
	s32 vf15;
	f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
	s128 lanes;

	lanes = vu0_call_c60(angle[0], vf15);
	sc[0] = vec_x(lanes);
	sc[1] = vec_x(__builtin_prot3w(lanes));
	sx = sc[0];
	cx = sc[1];
	lanes = vu0_call_c60(angle[1], vf15);
	sc[0] = vec_x(lanes);
	sc[1] = vec_x(__builtin_prot3w(lanes));
	sy = sc[0];
	cy = sc[1];
	lanes = vu0_call_c60(angle[2], vf15);
	sc[0] = vec_x(lanes);
	sc[1] = vec_x(__builtin_prot3w(lanes));
	sz = sc[0];
	cz = sc[1];
	sxsy = sx * sy;
	cxsy = cx * sy;
	moby->rows[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
	moby->rows[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
	moby->rows[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

chunkMoby_t *CS_SpawnChunk(chunkMoby_t *parent, s32 kind, s32 classId, s32 part, s128 pos, const s128 *rot, s128 velocity, u8 sound, f32 spinSpeed, f32 gravity, s32 life, s32 unused, s32 size, s32 extra) STACK_ARGS;

/* Spawn a piece of debris that breaks off parent: it takes the parent's lights, size and draw flags, stands at pos with
   the angles rot and gets a random turn of spin_speed degrees a second. Kinds 1 and 2 give no piece when the parent's
   class lacks that part, except for class 0xcdb. */
GAME_SECTION(CS_SpawnChunk) chunkMoby_t *CS_SpawnChunk(chunkMoby_t *parent, s32 kind, s32 class_id, s32 part, s128 pos, const s128 *rot, s128 velocity, u8 sound, f32 spin_speed, f32 gravity, s32 life, s32 unused, s32 size, s32 extra)
{
	chunkVector_t held;
	s32 parts, shown;
	s128 spin;
	chunkMoby_t *moby;
	f32 sine;
	chunkVector_t *angles = &held;

	held.q = *rot;
	if (class_id != 0xcdb && (u32)(kind - 1) < 2) {
		GetMobyBangleStats(parent, &parts, &shown);
		if (((parts >> part) ^ 1) & 1) {
			return 0;
		}
		if (kind == 2 && MobyCornExists(parent, part) == 0) {
			return 0;
		}
	}
	moby = 0;
	if (MobyClassPtrs[MobyClassLookup[class_id]]->jointCount < MobyJointCacheNumAvailableJoints) {
		moby = CreateMoby(class_id, size);
	}
	if (moby != 0) {
		MB_SpawnInit(moby, parent);
		moby->position = pos;
		moby->updateDist = 0xff;
		moby->rot = *angles;
		euler_rows(moby);
		if (parent != 0) {
			moby->scale = moby->cls->scale * (parent->scale / parent->cls->scale);
		}
		PostUpdateMobyBsphere(moby);
		{
			u32 flags = moby->flags & 0xabdb;

			moby->flags = flags | 0x140;
			if (parent != 0) {
				if (parent->flags & 0x800) {
					moby->flags = flags | 0x940;
				}
				if (parent->mode & 0x8000) {
					moby->mode = (moby->mode | 0x8000) & 0x87ff;
					moby->mode |= parent->mode & 0x7800;
				}
			}
		}
		moby->collision = 0;
		moby->vars->owner = parent;
		sine = FastSin(spin_speed * 0.017453292f * 0.016666668f * 0.5f);
		MB_randVector(&spin, sine, sine);
		spin = vu0_set_w(spin, vu0_w_float(sqrt_asm(1.0f - sine * sine)));
		if (kind == 1) {
			if (parent != 0) {
				moby->animId = parent->animId;
				moby->anim = moby->cls->anims[moby->animId];
			}
			moby->animTime = 0;
			moby->animSpeed = 0;
			moby->animScale = 0;
		}
		CS_InitChunk(moby, kind, part, &velocity, &spin, gravity, sound, life, extra);
		moby->update = UpdateMoby_357;
		moby->flags &= 0xfffd;
	}
	return moby;
}
