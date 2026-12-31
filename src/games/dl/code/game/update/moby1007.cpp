#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mobyutil.h"

extern "C" moby *CreateMoby(int, int);
extern "C" GAME_SECTION(Spawn_Moby1007)
moby *Spawn_Moby1007(vec4 &pos, int cameraIndex)
{
	moby *pMoby = CreateMoby(1007, 0x80);
	if (pMoby) {
		pMoby->updateDist = 0xff;
		pMoby->modeBits |= 0x41;
		s128 p = pos.v;
		int out = 0;
		float x = vecXFloat(p);
		if (x < 2.0f || x > 1021.0f) out = 1;
		else {
			float y = vecYFloat(p);
			if (y < 2.0f || y > 1021.0f) out = 1;
			else {
				float z = vecZFloat(p);
				if (z < 2.0f || z > 1021.0f) out = 1;
			}
		}
		if ((u8)out) {
			/* Fall back to (10, 10, 10, 0) outside the playable bounds. */
			register int a __asm__("$4"), b __asm__("$5");
			register int c __asm__("$6"), d __asm__("$7");
			register s128 xy __asm__("$3"), zw __asm__("$2");
			WORDS_CONST_PAIR(xy, a, b, 0x41200000, 0x41200000);
			WORDS_CONST_PAIR(zw, c, d, 0x41200000, 0);
			pMoby->pos.v = wordsJoinXyZw(xy, zw);
		} else
			pMoby->pos.v = pos.v;
		pMoby->subState = cameraIndex;
	}
	return pMoby;
}
