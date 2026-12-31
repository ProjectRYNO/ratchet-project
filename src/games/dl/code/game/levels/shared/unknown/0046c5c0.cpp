// Shared level code, .text piece unknown/0046c5c0.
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

INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046DFC0); // func_0046DFC0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046E0E8); // func_0046E0E8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046E1C8); // func_0046E1C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046E2C8); // func_0046E2C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046E348); // func_0046E348.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046E7D8); // func_0046E7D8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", UpdateMoby_9458__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046EB00); // func_0046EB00.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046EBF0); // func_0046EBF0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046EC68); // func_0046EC68.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046ECC0); // func_0046ECC0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046EEF8); // func_0046EEF8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046F698); // func_0046F698.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046F738); // func_0046F738.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046F7E8); // func_0046F7E8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046F848); // func_0046F848.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046F8D0); // func_0046F8D0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046FB70); // func_0046FB70.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046FC98); // func_0046FC98.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0046FEE0); // func_0046FEE0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00470028); // func_00470028.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_004700E0); // func_004700E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00470450); // func_00470450.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00470528); // func_00470528.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00470630); // func_00470630.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00470810); // func_00470810.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00470858); // func_00470858.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00471320); // func_00471320.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_004734A0); // func_004734A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_004735D0); // func_004735D0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_004737A0); // func_004737A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00473958); // func_00473958.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00473B28); // func_00473B28.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", UpdateMoby_9738__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00474530); // func_00474530.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00474558); // func_00474558.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00474688); // func_00474688.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00474820); // func_00474820.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_004749D8); // func_004749D8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00474C80); // func_00474C80.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00474E58); // func_00474E58.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00474E70); // func_00474E70.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00475AC0); // func_00475AC0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00478730); // func_00478730.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_004787D0); // func_004787D0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_004787E8); // func_004787E8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00478F88); // func_00478F88.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00479178); // func_00479178.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00479570); // func_00479570.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_004795E8); // func_004795E8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00479660); // func_00479660.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_004796B0); // func_004796B0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_004796B8); // func_004796B8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_00479938); // func_00479938.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", UpdateMoby_9923__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047AEC8); // func_0047AEC8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047B140); // func_0047B140.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047B168); // func_0047B168.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047B2F0); // func_0047B2F0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047B450); // func_0047B450.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047B6E0); // func_0047B6E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047B8C0); // func_0047B8C0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047B980); // func_0047B980.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047BF18); // func_0047BF18.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047C448); // func_0047C448.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047C6B8); // func_0047C6B8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047CD20); // func_0047CD20.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047CD30); // func_0047CD30.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047D2E0); // func_0047D2E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047D5C8); // func_0047D5C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047D6D8); // func_0047D6D8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047D780); // func_0047D780.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047D7E0); // func_0047D7E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047DE90); // func_0047DE90.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/0046c5c0", func_01_0047E1B8); // func_0047E1B8.s
