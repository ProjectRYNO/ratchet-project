#include "common.h"
#include "game_section.h"

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/camera5", Camera_DeactivateMobyDrivenCam);

// D21: stranded delay-slot instructions and padding after a return. No incoming references.
JUNK_ASM(func_00420CE0,
	"\tsb $5, 0x88($3)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");
