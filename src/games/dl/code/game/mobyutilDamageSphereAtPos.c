// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/gameplay/moby_damage_sphere.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct mobyDamageSphereAtPosObject {
	/* 0x00 */ u8 p0[0x34];
	/* 0x34 */ u16 flags;
	/* 0x36 */ u8 p36[0x86];
	/* 0xbc */ u16 id;
	/* 0xbe */ u8 pBE[2];
	/* 0xc0 */ s128 facing;
	/* 0xd0 */ u8 pD0[0x28];
	/* 0xf8 */ f32 yaw;
} mobyDamageSphereAtPosObject_t;

typedef struct mobyDamageSphereAtPosDamage {
	/* 0x00 */ u8 p0[0x18];
	/* 0x18 */ u8 first;
	/* 0x19 */ u8 second;
	/* 0x1a */ u16 id;
	/* 0x1c */ u8 p1C[0x14];
} mobyDamageSphereAtPosDamage_t;

extern void SetCollDamIn(mobyDamageSphereAtPosDamage_t *, mobyDamageSphereAtPosObject_t *, s32, f32, s128);
extern s32 CollMobysSphere_Fix(s128 *, f32, s32, mobyDamageSphereAtPosObject_t *, mobyDamageSphereAtPosDamage_t *);

/* Damages everything within radius of a position, pushing it along the object's facing (mode flag
   0x100) or yaw, and returns the collision result. */
GAME_SECTION(DamageSphereAtPos) s32 DamageSphereAtPos(mobyDamageSphereAtPosObject_t *object, s128 position, s32 flags, f32 radius, f32 damage, f32 strength,
				  s32 first, s32 second, s32 mask)
{
	s128 push;
	s32 vf15;

	if (object->flags & 0x100) {
		push = vu0_add_xyz(vu0_resize_at(&object->facing, 0.25f), object->facing);
	} else {
		f32 pair[2];

		vu0_sin_cos(object->yaw, pair, vf15);
		push = vu0_set_xyz(push, vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
		push = vu0_set_z(push, vu0_const_x(0x3f800000));
	}
	push = vu0_scale_xyz(push, vu0_float_x(strength));
	push = vu0_set_w(push, vu0_w_bits(0x45afdf66));
	{
		mobyDamageSphereAtPosDamage_t info;

		SetCollDamIn(&info, object, flags, damage, push);
		info.first = first;
		info.second = second;
		info.id = object->id;
		return CollMobysSphere_Fix(&position, radius, mask, object, &info);
	}
}
