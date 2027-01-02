// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/moby/moby_attach_to_joint.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

extern void GetMobyJointMatrix(u8 *, s32, s128 *);
extern void PostUpdateMoby(u8 *);
extern void GetMobyAmbientLights(u8 *, s32 *, s32 *, s32 *);
extern void SetMobyAmbientLights(u8 *, s32, s32, s32);
extern void NormalizeColumns(u8 *);
extern void PostUpdateMobyBsphere(u8 *);

static inline void copy3(s128 *d, s128 *s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }

/* Put a held object on a joint of its owner: position and axes, with flags 1, 2 and 4 negating an axis. */
GAME_SECTION(MB_AttachMobyToJoint) void MB_AttachMobyToJoint(u8 *owner, u8 *held, s32 joint, s32 flags)
{
	s128 joint_matrix[4];
	s32 red;
	s32 green;
	s32 blue;

	GetMobyJointMatrix(owner, joint, joint_matrix);
	*(s128 *)(held + 0x10) = joint_matrix[3];
	if (flags & 1) {
		joint_matrix[0] = vu0_scale_xyz(joint_matrix[0], vu0_const_x(0xbf800000));
	}
	if (flags & 2) {
		joint_matrix[1] = vu0_scale_xyz(joint_matrix[1], vu0_const_x(0xbf800000));
	}
	if (flags & 4) {
		joint_matrix[2] = vu0_scale_xyz(joint_matrix[2], vu0_const_x(0xbf800000));
	}
	if (!(*(u16 *)(held + 0x34) & 4)) {
		PostUpdateMoby(held);
	}
	copy3(((s128 *)(held + 0xc0)), joint_matrix); GetMobyAmbientLights(owner, &red, &green, &blue);
	SetMobyAmbientLights(held, red, green, blue);
	NormalizeColumns(held + 0xc0);
	PostUpdateMobyBsphere(held);
	if (*(u16 *)(owner + 0x34) & 1) {
		*(u16 *)(held + 0x34) |= 0x41;
	} else {
		*(u16 *)(held + 0x34) &= ~0x41;
	}
	*(u16 *)(held + 0x34) |= 6;
}
