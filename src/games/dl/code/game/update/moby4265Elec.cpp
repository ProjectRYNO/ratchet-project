// GAME_EXTRA_FLAGS: -fno-sched-interblock
#include "common.h"
#include "game_section.h"
#include "mathfunc_inline.h"
#include "mobyutil.h"
#include "partfunc.h"

extern "C" {
void MB_randSphere(vec4 &, float, float);
int MB_rand(int);
int MB_randRangeInt(int, int);
PartInstance *SpawnPart_127(vec4 &, vec4 &, int, int, int, int, float, float, float, int);
int M4265_GetStripVerts(moby *, vec4 *);

GAME_SECTION(M4265_SpawnElecPart)
void M4265_SpawnElecPart(moby *pMoby)
{
	register int color __asm__("$17") = 0x804020;
	vec4 *pVerts = (vec4 *)0x70000000;
	int count = M4265_GetStripVerts(pMoby, pVerts);
	for (int i = 0; i < 3; ++i) {
		vec4 pos, vel;
		MB_randSphere(pos, 0.0f, 0.2f);
		int k = MB_rand(count);
		pos.v = vecAdd3Free(pos.v, pVerts[k].v);
		vecStoreZero(vel.v);
		int timer = MB_randRangeInt(1, 2);
		PartInstance *part = SpawnPart_127(pos, vel, timer, MB_rand(10),
			color | 0x7f000000, color, 63000.004f, 105000.0f, 0.0f, 0);
		if (part) {
			part->gs_alpha = 72;
			part->tex = PartClassTexs[104][MB_rand(4)];
		}
	}
}
}
