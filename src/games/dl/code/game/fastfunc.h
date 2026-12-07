#ifndef FASTFUNC_H
#define FASTFUNC_H

// D24: SN GCC does not emit sqrt.s from sqrtf the way retail does.
static inline float fastSqrt(float f)
{
	float res;
	__asm__("sqrt.s %0, %1" : "=f"(res) : "f"(f));
	return res;
}

#endif
