#ifndef PATH_H
#define PATH_H

#include "vector.h"

struct Path { // 0x10
	/* 0x00 */ int nNodes;
	/* 0x04 */ int bPathNormalized;
	/* 0x08 */ char pad[8];
	/* 0x10 */ vec4 nodes[0];
};

struct GrindPath { // 0x20
	/* 0x00 */ vec4 boundSphere;
	/* 0x10 */ Path *pPath;
	/* 0x14 */ int wrap;
	/* 0x18 */ int inactive;
	/* 0x1c */ int pad;
};

#endif
