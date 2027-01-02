// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/gameplay/moby_damage_queue_hit.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct mobyCollDamageMobyDirectdupe2Moby {
	/* 0x00 */ u8 pad0[0x2c];
	/* 0x2c */ u8 slot;
} mobyCollDamageMobyDirectdupe2Moby_t;

typedef struct mobyCollDamageMobyDirectdupe2QueuedDamage {
	/* 0x00 */ s128 position;
	/* 0x10 */ s128 push;
	/* 0x20 */ s32 attacker;
	/* 0x24 */ s32 flags;
	/* 0x28 */ u8 b28;
	/* 0x29 */ u8 pad29[3];
	/* 0x2c */ f32 damage;
	/* 0x30 */ s32 has_push;
	/* 0x34 */ f32 original;
	/* 0x38 */ s32 w38;
	/* 0x3c */ mobyCollDamageMobyDirectdupe2Moby_t *victim;
} mobyCollDamageMobyDirectdupe2QueuedDamage_t;

typedef struct mobyCollDamageMobyDirectdupe2Result {
	/* 0x00 */ u8 pad0[0x14];
	/* 0x14 */ s32 next;
} mobyCollDamageMobyDirectdupe2Result_t;

extern mobyCollDamageMobyDirectdupe2Result_t CollOutput;
extern mobyCollDamageMobyDirectdupe2QueuedDamage_t CollDamage[64];

/* The length of the push, kept with the sum it came from. */
static inline f32 push_length(s128 push)
{
	s128 saved[2];
	return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(push), vu0_ones()), saved));
}

/* Queues a damage entry for the moby, merging with its pending one when the new hit is weaker. */
GAME_SECTION(CollDamageMobyDirect___dupe2) void CollDamageMobyDirect___dupe2(mobyCollDamageMobyDirectdupe2Moby_t *moby, s32 attacker, s32 hitFlags, s128 position, s128 push, f32 damage)
{
	s32 slot = CollOutput.next;
	s32 flags = 0;
	mobyCollDamageMobyDirectdupe2QueuedDamage_t *pending;

	if (moby->slot != 0xff) {
		pending = &CollDamage[moby->slot];
		if (pending->victim == moby) {
			if (damage < pending->damage) {
				pending->flags |= hitFlags;
				return;
			}
			flags = pending->flags;
		}
	}
	CollDamage[slot].flags = hitFlags | flags;
	CollDamage[slot].attacker = attacker;
	CollDamage[slot].b28 = 0;
	CollDamage[slot].victim = moby;
	CollDamage[slot].original = CollDamage[slot].damage = damage;
	CollDamage[slot].w38 = 0;
	if (push_length(push) > 0.0001f) {
		CollDamage[slot].has_push = 1;
	} else {
		CollDamage[slot].has_push = 0;
	}
	CollDamage[slot].position = position;
	CollDamage[slot].push = push;
	moby->slot = slot;
	CollOutput.next = (slot + 1) & 63;
}
