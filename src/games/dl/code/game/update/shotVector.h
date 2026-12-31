#ifndef UPDATE_SHOT_VECTOR_H
#define UPDATE_SHOT_VECTOR_H

#include "../vector.h"
#include "../mathfunc_inline.h"

static inline void copyShotXYZ(vec3 &dest, s128 value)
{
	dest.x = vecXFloat(value);
	dest.y = vecYFloat(value);
	dest.z = vecZFloat(value);
}

#endif
