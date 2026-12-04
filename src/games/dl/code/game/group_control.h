#ifndef GROUP_CONTROL_H
#define GROUP_CONTROL_H

#include "vector.h"

typedef struct { // 0x20
	/* 0x00 */ float frontAttackApeture;
	/* 0x04 */ float trackingRatio;
	/* 0x08 */ float shotError;
	/* 0x0c */ int timeLastAttacked;
	/* 0x10 */ short int timeRefraction;
	/* 0x12 */ unsigned char allowedByState;
	/* 0x13 */ unsigned char hasMutex;
	/* 0x14 */ unsigned char pad[12];
} GC_EnemyAttackInformation;

struct Cuboid { // 0x80
	/* 0x00 */ mtx3 matrix;
	/* 0x30 */ vec4 pos;
	/* 0x40 */ mtx3 imatrix;
	/* 0x70 */ vec4f rot;
};

#endif
