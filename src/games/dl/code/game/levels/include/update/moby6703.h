#ifndef LEVELS_INCLUDE_UPDATE_MOBY6703_H
#define LEVELS_INCLUDE_UPDATE_MOBY6703_H

/*
 * mp: moby class 6703 (update at 0x004109b8), the multiplayer pickup pad. Its item is a weapon
 * (classes 0x1aba..0x1ac1), a random weapon (0x1f1e), health (0x1af2) or class 0x1b0b. Its
 * functions are in levels/mp/unknown/0040cfb8.cpp (0x00411408..0x00411f60, 0x00413000).
 * The prototype has no class 6703; the layout is derived from the assembly.
 */

#include "types.h"
#include "mobyutil.h"

typedef struct update6703 {
	/* 0x00 */ char unk_00[0x50];
	/* 0x50 */ float scale;
	/* 0x54 */ char unk_54[0x8c];
	/* 0xe0 */ int respawnTimer;
	/* 0xe4 */ int unk_e4;
	/* 0xe8 */ MobyInstance *pItem;
	/* 0xec */ int weapon;
	/* 0xf0 */ int randomWeapon;
	/* 0xf4 */ int active;
	/* 0xf8 */ int unk_f8;
	/* 0xfc */ int modeMask;
} update6703_t;

#endif
