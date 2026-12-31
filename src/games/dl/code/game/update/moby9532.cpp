// GAME_EXTRA_FLAGS: -mno-split-addresses -mvu0-use-vf0-vf5
#include "sphereDamage.h"

void M9532_DamageSphere(moby *pMoby, sphereInit_t *pst) __asm__("M9532_DamageSphere");
GAME_SECTION(M9532_DamageSphere)
void M9532_DamageSphere(moby *pMoby, sphereInit_t *pst)
{
	applySphereDamage(pMoby, pst);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby9532", M9532_Init);

JUNK_ASM(func_00430300,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby9532", SpawnMoby_9532);

JUNK_ASM(func_00430888,
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x120\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xa0\n"
	"\tnop\n"
	"\tsh $3, 0x10($6)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xd0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x110\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n");
