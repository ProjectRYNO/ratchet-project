// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/00484098.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "moveVector.h"

typedef struct motionEntry {
	/* 0x00 */ u32 f0;
	/* 0x04 */ u8 f4;
	/* 0x05 */ u8 pad5;
	/* 0x06 */ u8 f6;
	/* 0x07 */ u8 f7;
	/* 0x08 */ s32 f8;
	/* 0x0c */ f32 fC;
	/* 0x10 */ f32 f10;
} motionEntry_t;

typedef struct motionSeq {
	/* 0x00 */ u8 pad0[4];
	/* 0x04 */ motionEntry_t *f4;
} motionSeq_t;

typedef struct motionAnim {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ motionSeq_t *f18;
} motionAnim_t;

typedef struct motionClass {
	/* 0x00 */ u8 pad0[0xc];
	/* 0x0c */ u8 count;
	/* 0x0d */ u8 padD[0x48 - 0xd];
	/* 0x48 */ motionAnim_t *anims[1];
} motionClass_t;

typedef struct motionMoby {
	/* 0x00 */ u8 pad0[0x24];
	/* 0x24 */ motionClass_t *cls;
	/* 0x28 */ u8 pad28[0x34 - 0x28];
	/* 0x34 */ u16 mode_flags;
	/* 0x36 */ u8 pad36[0x54 - 0x36];
	/* 0x54 */ u8 current;
	/* 0x55 */ u8 pad55[0xf8 - 0x55];
	/* 0xf8 */ f32 yaw;
} motionMoby_t;

typedef struct motionState {
	/* 0x00 */ s32 f0;
	/* 0x04 */ s32 f4;
	/* 0x08 */ s32 f8;
	/* 0x0c */ u8 padC[0x18 - 0xc];
	/* 0x18 */ s32 f18;
	/* 0x1c */ s32 f1C;
	/* 0x20 */ s16 f20;
	/* 0x22 */ s16 f22;
	/* 0x24 */ f32 f24;
	/* 0x28 */ f32 f28;
	/* 0x2c */ u8 pad2C[4];
	/* 0x30 */ u8 f30;
	/* 0x31 */ u8 pad31[3];
	/* 0x34 */ u8 f34;
	/* 0x35 */ u8 pad35[0x40 - 0x35];
	/* 0x40 */ s32 f40;
	/* 0x44 */ s32 f44;
	/* 0x48 */ u8 pad48[0x5c - 0x48];
	/* 0x5c */ s32 f5C;
	/* 0x60 */ s32 f60;
	/* 0x64 */ u8 pad64[0xb8 - 0x64];
	/* 0xb8 */ s32 fB8;
	/* 0xbc */ s32 fBC;
	/* 0xc0 */ u8 padC0[0xd0 - 0xc0];
	/* 0xd0 */ f32 fD0;
	/* 0xd4 */ f32 fD4;
	/* 0xd8 */ u8 padD8[4];
	/* 0xdc */ s32 fDC;
	/* 0xe0 */ u8 padE0[0xf8 - 0xe0];
	/* 0xf8 */ s32 fF8;
	/* 0xfc */ s32 fFC;
	/* 0x100 */ u8 pad100[4];
	/* 0x104 */ f32 f104;
	/* 0x108 */ s16 f108;
	/* 0x10a */ u8 pad10A[0x120 - 0x10a];
	/* 0x120 */ u128 f120;
	/* 0x130 */ u128 f130;
	/* 0x140 */ u128 f140;
	/* 0x150 */ u128 f150;
	/* 0x160 */ u8 pad160[0x1a0 - 0x160];
	/* 0x1a0 */ u64 f1A0;
	/* 0x1a8 */ u64 f1A8;
} motionState_t;

extern motionState_t *MB_GetMoveVars_2(motionMoby_t *);
extern void MB_snapAnim(motionMoby_t *, s32, f32);

/* Sets the object's default state values, fixes up each animation's sound entry once and collects the entry flags; returns 0 if the object has no state. */
GAME_SECTION(MB_MoveSystemInit) s32 MB_MoveSystemInit(motionMoby_t *moby)
{
	motionState_t *s;
	motionEntry_t *e;
	s32 i;
	f32 height;

	s = MB_GetMoveVars_2(moby);
	if (s == NULL) {
		return 0;
	}
	moby->mode_flags |= 0x100;
	s->f8 = 0x3f;
	s->f30 = 1;
	s->f0 = 0x3278;
	s->f4 = 0x800;
	s->f104 = 1.0f;
	s->fDC = 0;
	s->fBC = 0;
	s->fB8 = 0;
	s->f5C = 0;
	s->f60 = -1;
	s->f20 = 0;
	s->f22 = 0;
	s->f108 = 0;
	height = moby->yaw;
	s->fD4 = height;
	s->fD0 = height;
	s->f1A0 = -1;
	s->f34 = 0xa;
	s->f1A8 = -1;
	s->fFC = -1;
	s->f18 = 0x395b;
	s->f1C = 0x2003;
	s->f28 = 1.0471976f;
	s->f24 = 20.0f;
	s->f40 = 0;
	s->f44 = 0;
	s->fF8 = 0;
	{ register s128 zero __asm__("$0"); s->f130 = zero; }
	{ register s128 zero __asm__("$0"); s->f120 = zero; }
	{ register s128 zero __asm__("$0"); s->f150 = zero; }
	{ register s128 zero __asm__("$0"); s->f140 = zero; }
	for (i = 0; i < moby->cls->count; i++) {
		e = moby->cls->anims[i]->f18->f4;
		if (e != NULL) {
			if (moby->cls->anims[moby->current]->f18->f4 == NULL) {
				MB_snapAnim(moby, i, 0.0f);
			}
			if (!(e->f8 & (1 << 31))) {
				e->f8 |= (1 << 31);
				e->f10 = e->f10 / 60.0f;
				e->fC = fastAbs(e->fC / 60.0f);
			}
			if ((e->f0 & 0xff0000ff) == 0x01000000) {
				s->f4 |= 0x10000;
			}
			if (e->f4 == 1) {
				s->f4 |= 1;
			} else if ((u8)(e->f4 - 2) < 2) {
				s->f4 |= 2;
			}
			if (e->f6 == 2) {
				s->f4 |= 0x2000;
			} else if (e->f6 == 3) {
				s->f4 |= 0x4000;
			} else if (e->f6 == 4) {
				s->f4 |= 0x8000;
			}
		}
	}
	return 1;
}
