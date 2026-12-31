#include "common.h"
#include "game_section.h"

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby167", _167_DrawMesh);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby167", _167_CreatePartFx);

// D21: stranded delay-slot instructions and padding after a return. No incoming references.
JUNK_ASM(func_00426A28,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby167", UpdateMoby_167);
