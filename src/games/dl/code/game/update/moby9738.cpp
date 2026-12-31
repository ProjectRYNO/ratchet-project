#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "mobyfunc.h"

moby *shieldMoby __asm__("D_21EA20") GAME_GP_DATA = 0;

extern "C" GAME_SECTION(M9738_SetShieldColl) void M9738_SetShieldColl(bool on)
{
	register moby *shield __asm__("$5") = shieldMoby;
	if (!shield || shield->state == 0xfe || shield->state == 0xfd || shield->oClass != 0x2748)
		return;
	if (on)
		shield->collData = (int *)shield->pClass->collision;
	else
		shield->collData = 0;
}

JUNK_ASM(func_00436C10, "\tsw $3, 0($6)\n\tnop\n");
