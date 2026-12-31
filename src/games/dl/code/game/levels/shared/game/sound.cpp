// Shared level code, .text piece game/sound.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", sound_UpdateSplitScreen__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", sound_IsMobySoundPlayingById__FUiP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", sound_AmbientPlay__FUiUiP13SoundInstancei);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", func_0058FC10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", func_0058FC48);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", func_0058FC80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", func_0058FCF8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", func_0058FDA8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", lineEmitterUpdate__FP11lineEmitter);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/sound", func_01_00627548); // func_00627548.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/sound", func_01_006279D0); // func_006279D0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/sound", func_01_00627A98); // func_00627A98.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/sound", func_01_00627AB8); // func_00627AB8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/sound", func_01_00627B10); // func_00627B10.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/sound", func_01_00627B78); // func_00627B78.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/sound", func_01_00627BD8); // func_00627BD8.s
