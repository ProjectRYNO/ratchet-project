// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/effects/afterimage_update.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct mobyUpdateMotionBlurAfterimageMoby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 mode;
	/* 0x21 */ u8 pad21[2];
	/* 0x23 */ u8 life;
	/* 0x24 */ u8 pad24[0x1c];
	/* 0x40 */ u32 f40;
	/* 0x44 */ f32 f44;
	/* 0x48 */ u8 pad48[0xc];
	/* 0x54 */ u8 f54;
	/* 0x55 */ u8 pad55[0x1f];
	/* 0x74 */ u16 flags;
	/* 0x76 */ u8 pad76[0x4a];
	/* 0xc0 */ s128 transform[3];
	/* 0xf0 */ s128 fF0;
} mobyUpdateMotionBlurAfterimageMoby_t;

typedef struct mobyUpdateMotionBlurHistory {
	/* 0x00 */ s128 positions[8];
	/* 0x80 */ s128 vectors[8];
	/* 0x100 */ u8 pad100[0x10];
	/* 0x110 */ s32 delays[4];
	/* 0x120 */ mobyUpdateMotionBlurAfterimageMoby_t *copies[4];
	/* 0x130 */ f32 factors[4];
	/* 0x140 */ s16 head;
	/* 0x142 */ s16 length;
	/* 0x144 */ mobyUpdateMotionBlurAfterimageMoby_t *original;
	/* 0x148 */ s32 count;
	/* 0x14c */ s32 active;
} mobyUpdateMotionBlurHistory_t;

extern void DeleteMotionBlur(mobyUpdateMotionBlurHistory_t *);
extern void PostUpdateMoby(mobyUpdateMotionBlurAfterimageMoby_t *);

/* Records the trail object's position and angles, places each copy its delay behind, and ends
   the trail when the object is gone or every copy has faded out. */
GAME_SECTION(UpdateMotionBlur) void UpdateMotionBlur(mobyUpdateMotionBlurHistory_t *history, s32 ticks)
{
	mobyUpdateMotionBlurAfterimageMoby_t *copy;
	s32 i, empty;
	if (!history->active) return;
	if (!history->original || history->original->mode == 0xfe || history->original->mode == 0xfd) {
		DeleteMotionBlur(history);
		return;
	}
	*(s128 *)((history->head << 4) + (u32)history) = history->original->position;
	((s128 *)history)[history->head + 8] = history->original->fF0;
	history->head = (history->head + 1) % 8;
	history->length++;
	history->length = history->length > 8 ? 8 : history->length;
	for (i = 0; i < history->count; i++) {
		s32 length = history->length;
		s32 delay = history->delays[i];
		if (length >= delay) {
			s32 slot;
			s128 pos;
			f32 factor;
			copy = history->copies[i];
			slot = (history->head - delay + 8) % 8;
			copy->f40 = history->original->f40;
			copy->f54 = history->original->f54;
			copy->f44 = history->original->f44;
			pos = *(s128 *)((slot << 4) + (u32)history);
			copy->position = pos;
			copy->fF0 = ((s128 *)history)[slot + 8];
			factor = history->factors[i];
			if (factor != 0.0f) {
				s128 delta = vu0_sub_xyz(pos, history->original->position);
				delta = vu0_scale_xyz(delta, vu0_float_x(factor));
				pos = vu0_add_xyz(pos, delta);
				copy->position = pos;
			}
			PostUpdateMoby(copy);
			{
				mobyUpdateMotionBlurAfterimageMoby_t *original = history->original;
				if (original->flags & 0x8000) {
					copy->transform[0] = original->transform[0];
					copy->transform[1] = original->transform[1];
					copy->transform[2] = original->transform[2];
				}
			}
		}
	}
	if (!ticks) return;
	empty = 1;
	for (i = 0; i < history->count; i++) {
		mobyUpdateMotionBlurAfterimageMoby_t *item = history->copies[i];
		if (item) {
			s32 amount = item->life;
			if (amount > ticks) amount = ticks;
			item->life -= amount;
			if (item->life) empty = 0;
		}
	}
	if (empty) DeleteMotionBlur(history);
}
