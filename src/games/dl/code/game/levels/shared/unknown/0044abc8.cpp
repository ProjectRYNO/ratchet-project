// Shared level code, .text piece unknown/0044abc8.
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

INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", UpdateMoby_8439__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0044CE38); // func_0044CE38.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_004522F8); // func_004522F8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00452670); // func_00452670.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00452698); // func_00452698.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_004528E0); // func_004528E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00457260); // func_00457260.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00458FA0); // func_00458FA0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_004592F0); // func_004592F0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_004595D0); // func_004595D0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00459870); // func_00459870.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00459978); // func_00459978.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00459A60); // func_00459A60.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00459BE0); // func_00459BE0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00459C38); // func_00459C38.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045A280); // func_0045A280.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045A2D0); // func_0045A2D0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045A3A0); // func_0045A3A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045A430); // func_0045A430.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045A4B8); // func_0045A4B8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045A518); // func_0045A518.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045A690); // func_0045A690.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045A838); // func_0045A838.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045A9A8); // func_0045A9A8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045AB20); // func_0045AB20.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045AC80); // func_0045AC80.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045AD58); // func_0045AD58.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B028); // func_0045B028.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B068); // func_0045B068.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B0D0); // func_0045B0D0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B1E0); // func_0045B1E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B258); // func_0045B258.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B2F8); // func_0045B2F8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B358); // func_0045B358.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B378); // func_0045B378.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B3A0); // func_0045B3A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B400); // func_0045B400.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B578); // func_0045B578.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B5F8); // func_0045B5F8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B648); // func_0045B648.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B6A0); // func_0045B6A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045B890); // func_0045B890.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045BA88); // func_0045BA88.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045BB30); // func_0045BB30.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045BC08); // func_0045BC08.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045BCC0); // func_0045BCC0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045BE60); // func_0045BE60.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045BEE0); // func_0045BEE0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045BF60); // func_0045BF60.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045C038); // func_0045C038.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045C078); // func_0045C078.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045C0A0); // func_0045C0A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045C0C8); // func_0045C0C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045C0F0); // func_0045C0F0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045C138); // func_0045C138.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045C1E0); // func_0045C1E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045C2A0); // func_0045C2A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045C378); // func_0045C378.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045C458); // func_0045C458.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045C4F8); // func_0045C4F8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045C960); // func_0045C960.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045D538); // func_0045D538.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_0045D658); // func_0045D658.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00465BF8); // func_00465BF8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00465C60); // func_00465C60.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00465C98); // func_00465C98.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00465D20); // func_00465D20.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_004674E0); // func_004674E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_004687B8); // func_004687B8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00468A38); // func_00468A38.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00468BB0); // func_00468BB0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00468CC0); // func_00468CC0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00468DA8); // func_00468DA8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00468E98); // func_00468E98.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00468EC0); // func_00468EC0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00468F08); // func_00468F08.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00468F58); // func_00468F58.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00468FB0); // func_00468FB0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_004690D8); // func_004690D8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00469250); // func_00469250.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00469288); // func_00469288.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00469338); // func_00469338.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_004693B0); // func_004693B0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00469420); // func_00469420.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_004695E8); // func_004695E8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00469638); // func_00469638.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_004696B0); // func_004696B0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00469778); // func_00469778.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_004697A0); // func_004697A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_004697C8); // func_004697C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_004698D8); // func_004698D8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00469A08); // func_00469A08.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00469A80); // func_00469A80.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00469AF8); // func_00469AF8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", func_01_00469D18); // func_00469D18.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0044abc8", UpdateMoby_9450__FP12MobyInstance);
