#ifndef UPDATE_RETICULE_VARS_H
#define UPDATE_RETICULE_VARS_H

#include "../vector.h"

typedef struct update9475 {
	/* 0x000 */ vec4 pvReticuleNorms[15];
	/* 0x0f0 */ vec4 vReticulePos;
	/* 0x100 */ vec4 vReticuleNorm;
	/* 0x110 */ int iReticuleNormTimer;
	/* 0x114 */ int ipad[3];
} update9475_t;

#endif
