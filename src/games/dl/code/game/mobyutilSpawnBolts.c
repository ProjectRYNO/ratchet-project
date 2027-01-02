// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/gameplay/bolt_drops_spawn.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct mobySpawnBoltsBoltDropKind {
	/* 0x00 */ s32 size;
	/* 0x04 */ s16 type;
	/* 0x06 */ s16 pad;
} mobySpawnBoltsBoltDropKind_t;

extern mobySpawnBoltsBoltDropKind_t SpawnBoltInfo[];
void M9450_SpawnMoby(s32, s32, s128);

/* Splits an amount into drops of the listed sizes and returns what is left. */
GAME_SECTION(MB_SpawnBolts) s32 MB_SpawnBolts(s128 *velocity, s32 amount, s32 count)
{
	s128 v = *velocity;
	s32 i = 0;

	v = vu0_scale_xyz(v, vu0_const_x(0x3a800000));
	while (count != 0 && amount > 0 && i < 10) {
		s32 size = SpawnBoltInfo[i].size;

		if (size < amount || (amount == size && count == 1 && i != 9)) {
			amount -= size;
			M9450_SpawnMoby(size, SpawnBoltInfo[i].type, v);
			count--;
		} else {
			i++;
		}
	}
	{
		s32 type = SpawnBoltInfo[9].type;
		s32 size = SpawnBoltInfo[9].size;

		while (count != 0) {
			M9450_SpawnMoby(size, type, v);
			amount -= size;
			count--;
		}
	}
	return amount;
}
