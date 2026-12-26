#include "common.h"
#include "game_section.h"

extern char D_3D31A0[] __asm__("D_3D31A0");
extern char D_3D31B8[] __asm__("D_3D31B8");
void __assert(char *, int, char *) __asm__("__assert");

float Hermite1f(float t, float p0, float m0, float m1, float p1) __asm__("Hermite1f");
GAME_SECTION(Hermite1f) float Hermite1f(float t, float p0, float m0, float m1, float p1)
{
	float t2;
	float t3;

	if (!(0.0f <= t && t <= 1.0f)) {
		__assert(D_3D31A0, 0x24, D_3D31B8);
	}
	t2 = t * t;
	t3 = t2 * t;
	p0 *= (t3 + t3) - t2 * 3.0f + 1.0f;
	m0 *= (t3 - (t2 + t2)) + t;
	m1 *= t3 - t2;
	p1 *= -(t3 + t3) + t2 * 3.0f;
	return p0 + m0 + m1 + p1;
}
