#ifndef UPDATE_VECTOR_RADIUS_H
#define UPDATE_VECTOR_RADIUS_H

#include "game_vu0.h"

static inline s128 vectorRadius(u16 high)
{
	u32 bits;
	u64 zw;
	s128 v;
	MMI_OP("lui %0, %2\n\tdsll32 %1, %0, 0" : "=r"(bits), "=r"(zw) : "i"((u32)high));
	MMI_OP("pcpyld %0, %1, $0" : "=r"(v) : "r"(zw));
	return v;
}

#endif
