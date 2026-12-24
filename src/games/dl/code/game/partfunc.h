#ifndef PARTFUNC_H
#define PARTFUNC_H

#include "vector.h"

struct PartInstance { // 0x40
	/* 0x00 */ u8 i_class;
	/* 0x01 */ u8 type;
	/* 0x02 */ u8 tex;
	/* 0x03 */ u8 gs_alpha;
	/* 0x04 */ int rgba;
	/* 0x08 */ u8 rot;
	/* 0x09 */ u8 draw_dist;
	/* 0x0a */ short timer;
	/* 0x0c */ float scale;
	/* 0x10 */ vec4 pos;
	/* 0x20 */ int update[8];
};

extern u8 *PartClassTexs[150] __asm__("PartClassTexs");

#endif
