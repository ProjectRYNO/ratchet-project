// Level image 10, .text piece game/credits at 0x00501e50 (0x2bc8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(_mode_creditsInit, _mode_creditsInit);
SAME_AS_BOOT(_mode_creditsUnInit, _mode_creditsUnInit);
SAME_AS_BOOT(setArrayContents, setArrayContents);
SHARED(getSumUpToN__FPii, getSumUpToN__FPii);
SAME_AS_BOOT(_credits_update, _credits_update);
SHARED(_credits_draw__Fv, _credits_draw__Fv);
SAME_AS_BOOT(Credit_AddSequence, Credit_AddSequence);
SHARED(func_005036A0, func_004BEA80);
SHARED(func_00503B90, func_004BEF70);
SHARED(func_00503BD8, func_004BEFB8);
SHARED(func_00503C00, func_10_00503C00);
SHARED(func_00503F48, func_004BF328);
SHARED(func_005041E0, func_004BF5C0);
SHARED(func_005043C0, func_004BF7A0);
SAME_AS_BOOT(Credit_InitializeMessagePool, Credit_InitializeMessagePool);
SAME_AS_BOOT(Credit_PageForLine, Credit_PageForLine);
SAME_AS_BOOT(Credit_SequenceTrigger, Credit_SequenceTrigger);
SAME_AS_BOOT(Credit_AdvancePage, Credit_AdvancePage);
SAME_AS_BOOT(Credit_SeekNextLines, Credit_SeekNextLines);
SHARED(func_005046C8, func_004BFAA8);
SHARED(func_005046F0, func_004BFAD0);
SAME_AS_BOOT(func_005048C0, InitForCheats);
SHARED(func_005048C8, func_004BFCA8);
SAME_AS_BOOT(func_00504A10, func_00459750);
