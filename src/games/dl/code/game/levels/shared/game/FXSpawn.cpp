// Shared level code, .text piece game/FXSpawn.
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Shared level code". Each function here is in two or more level images (and not in
// boot); their level sources list it as SHARED(name, shared_name). Decompile it here,
// once: every image links the compiled function. INCLUDE_ASM points at the split of the
// first image that has it (mp, then 00, 01, ...); a trailing comment names the .s file
// when the shared name was qualified. Write C with GAME_SECTION and the shared name, exact
// to the letter, and check it with that image's level-check, then every image that lists it.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CAA50);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CAAC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CAC28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CC4E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CC6A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CC978);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", DrawShell__16FXUtilsInterfaceR4mtx415FX_TEXTURE_ENUMfii15FX_BlendModes_e);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CDB98);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CEE38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CF130);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXSpawn", func_004CF438);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/FXSpawn", func_01_00552B30); // func_00552B30.s
