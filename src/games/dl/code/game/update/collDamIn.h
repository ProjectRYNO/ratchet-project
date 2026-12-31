#ifndef UPDATE_COLL_DAM_IN_H
#define UPDATE_COLL_DAM_IN_H

#include "../mobyutil.h"

/* Prototype COLL_DAM_IN, 0x30 bytes on EE. */
typedef struct collDamIn {
	/* 0x00 */ vec4 momentum;
	/* 0x10 */ moby *pMoby;
	/* 0x14 */ int damageFlags;
	/* 0x18 */ u8 damageClass;
	/* 0x19 */ u8 damageStrength;
	/* 0x1a */ u16 damageIndex;
	/* 0x1c */ float damageHp;
	/* 0x20 */ int flags;
	/* 0x24 */ float damageHeroHp;
	/* 0x28 */ int shotUID;
	/* 0x2c */ int pad[1];
} collDamIn_t;

#endif
