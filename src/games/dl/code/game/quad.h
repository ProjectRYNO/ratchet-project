#ifndef QUAD_H
#define QUAD_H

#include "vector.h"

struct QuadDef { // 0x90
	/* 0x00 */ vec4 xyzw[4];
	/* 0x40 */ int rgba[4];
	/* 0x50 */ float st[4][2];
	/* 0x70 */ u64 clamp;
	/* 0x78 */ u64 tex0;
	/* 0x80 */ u64 tex1;
	/* 0x88 */ u64 alpha;
};

#endif
