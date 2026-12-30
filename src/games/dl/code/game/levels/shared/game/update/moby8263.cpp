// Shared level code, .text piece game/update/moby8263.
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Shared level code". Each function here is in two or more level images (and not in
// boot); their level sources list it as SHARED(name, shared_name). Decompile it here,
// once: every image links the compiled function. INCLUDE_ASM points at the split of the
// first image that has it (mp, then 00, 01, ...); a trailing comment names the .s file
// when the shared name was qualified. Write C with GAME_SECTION(shared_name), that exact
// name, and check it with that image's level-check, then every image that lists it.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby8263", func_02_003F2698); // func_003F2698.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby8263", func_02_003F26D8); // func_003F26D8.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby8263", func_02_003F2C68); // func_003F2C68.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby8263", func_02_003F2EF8); // func_003F2EF8.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby8263", func_02_003F5290); // func_003F5290.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby8263", func_02_003F6FD0); // func_003F6FD0.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby8263", func_02_003F7CC0); // func_003F7CC0.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby8263", func_02_003FB7D0); // func_003FB7D0.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby8263", func_02_003FBBB8); // func_003FBBB8.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby8263", func_02_003FBDA0); // func_003FBDA0.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby8263", func_02_003FC198); // func_003FC198.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby8263", func_02_004032A0); // func_004032A0.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby8263", func_02_00403690); // func_00403690.s
INCLUDE_ASM("build/levels/02/asm/nonmatchings/game/update/moby8263", func_02_00405428); // func_00405428.s
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/update/moby8263", func_04_003ED580); // func_003ED580.s
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/update/moby8263", func_04_003F5E60); // func_003F5E60.s
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/update/moby8263", func_04_00408230); // func_00408230.s
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/update/moby8263", func_08_003EBD18); // func_003EBD18.s
INCLUDE_ASM("build/levels/11/asm/nonmatchings/game/update/moby8263", func_11_003E5D00); // func_003E5D00.s
