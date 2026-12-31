// Shared level code, .text piece game/update/moby8244.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042E2E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042E398);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042E438);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042E668);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042E888);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00430640);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_004306A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00430E60);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00430ED0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_004310B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00431320);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00431470);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00431640);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00431748);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00431960);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00431CA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00431D48);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00432098);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00432198);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00432828);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00432B68);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00432D50);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00432E28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00433218);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", UpdateMoby_8454__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00434430);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00434598);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_004348D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00434968);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00434AB8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00434F20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00435448);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00436248);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00436388);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_004368E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_004369D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00436AA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00436BC8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00436D90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00436FB0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_004370B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00437298);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00437388);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00437838);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00437908);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00437958);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00437998);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00437B58);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00437E28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00437F50);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00439CE0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00439FB0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043C110);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043C228);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043C390);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043C478);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043C580);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043C600);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043C620);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043C648);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043C6A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043C6E0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043C718);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043C770);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043CA40);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043CA80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043CF68);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043D0F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043D120);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043D178);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043D1A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043D248);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043D328);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043D6C0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043D708);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", UpdateMoby_9396__FP12MobyInstance);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", Sticky_FX);
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E07D8); // func_003E07D8.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E0A60); // func_003E0A60.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E0C90); // func_003E0C90.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E0D00); // func_003E0D00.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E0DB0); // func_003E0DB0.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E0E88); // func_003E0E88.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E17D0); // func_003E17D0.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E2020); // func_003E2020.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E2060); // func_003E2060.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E20D0); // func_003E20D0.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E2100); // func_003E2100.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E2130); // func_003E2130.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E21A0); // func_003E21A0.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E2210); // func_003E2210.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E2420); // func_003E2420.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E25E0); // func_003E25E0.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E26A8); // func_003E26A8.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E2818); // func_003E2818.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E2938); // func_003E2938.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E2988); // func_003E2988.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/update/moby8244", func_10_003E29A8); // func_003E29A8.s
