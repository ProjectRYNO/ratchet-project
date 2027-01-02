// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5 -fno-cse-follow-jumps -fno-cse-skip-blocks
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/animation/anim_apply_joint_modifiers.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootPackedJointPose {
	/* 0x00 */ s128 turn;
	/* 0x10 */ f32 move_x;
	/* 0x14 */ f32 move_y;
	/* 0x18 */ f32 move_z;
	/* 0x1c */ s32 f1C;
	/* 0x20 */ f32 scale_x;
	/* 0x24 */ f32 scale_y;
	/* 0x28 */ f32 scale_z;
	/* 0x2c */ s32 f2C;
} bootPackedJointPose_t;

typedef struct bootJointModifier {
	/* 0x00 */ u8 pad0[3];
	/* 0x03 */ u8 blend_mode;
	/* 0x04 */ bootPackedJointPose_t *pose;
	/* 0x08 */ struct bootJointModifier *next;
	/* 0x0c */ f32 weight;
	/* 0x10 */ s128 turn;
	/* 0x20 */ s128 move;
	/* 0x30 */ s128 scale;
} bootJointModifier_t;

extern s128 QuatLerp(s128, s128, f32);
extern void FastMulQuats(s128 *, s128 *, s128 *);

static inline s128 turned(s128 a, s128 b)
{
	s128 *first = &a;
	s128 *second = &b;
	s128 product;

	FastMulQuats(&product, first, second);
	return product;
}

/* Walks a list of nodes and rewrites the packed pose of each: a turn, a place and a scale, unpacked from their fixed-point
 * ranges. With f3 set the pose is blended with the node's own by fC, else the node's own pose is applied on top of it.
 * The result is packed again. */
GAME_SECTION(ProcessManipulators) void ProcessManipulators(bootJointModifier_t *node)
{
	while (node != NULL) {
		s128 ownTurn = node->turn;
		s128 ownMove = node->move;
		s128 ownScale = node->scale;
		s128 turn = vu0_scale_lit4(node->pose->turn, 4.656613e-10f);
		s128 move = vu0_scale_lit4(*(s128 *)&node->pose->move_x, 3.7252903e-09f);
		s128 scale = vu0_scale_lit4(*(s128 *)&node->pose->scale_x, 1.5258789e-05f);
		s128 newTurn = turn;
		s128 newMove = move;
		s128 newScale = scale;
		s128 outTurn, outMove, outScale;

		if (node->blend_mode) {
			s128 part;
			s32 acc;

			outTurn = QuatLerp(newTurn, ownTurn, node->weight);
			part = vu0_load_x(node->weight);
			outMove = vu0_lerp_acc(newMove, ownMove, part, acc);
			outScale = vu0_lerp_acc(newScale, ownScale, part, acc);
		} else {
			outTurn = turned(ownTurn, turn);
			outMove = vu0_mul(ownMove, move);
			outScale = vu0_sum(ownScale, scale);
		}

		newTurn = outTurn;
		newMove = outMove;
		newScale = outScale;
		node->pose->turn = vu0_scale(newTurn, vu0_lit_x(2147483648.0f));
		newMove = vu0_scale(newMove, vu0_lit_x(268435456.0f));
		node->pose->move_x = vec_x(newMove);
		node->pose->move_y = vec_y(newMove);
		node->pose->move_z = vec_z(newMove);
		newScale = vu0_scale(newScale, vu0_lit_x(65536.0f));
		node->pose->scale_x = vec_x(newScale);
		node->pose->scale_y = vec_y(newScale);
		node->pose->scale_z = vec_z(newScale);
		node = node->next;
	}
}
