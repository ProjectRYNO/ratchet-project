#include "common.h"
#include "game_section.h"

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby9450", M9450_SpawnMoby);

// D21: stranded delay-slot instructions and padding after a return. No incoming references.
JUNK_ASM(func_0042A210,
	"\tsw $3, 0x8($5)\n"
	"\tnop\n"
	"\tsqc2 $vf2, 0xE0($4)\n"
	"\tnop\n"
	"\tdaddu $2, $4, $0\n"
	"\tnop\n");
