// Shared level code, .text piece unknown/003c7c80.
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

INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003C7C80); // func_003C7C80.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003C8668); // func_003C8668.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003C8CE0); // func_003C8CE0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003C8D28); // func_003C8D28.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003C9080); // func_003C9080.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003C9108); // func_003C9108.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003C9930); // func_003C9930.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003C9A68); // func_003C9A68.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003C9C18); // func_003C9C18.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003C9CF0); // func_003C9CF0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003C9D20); // func_003C9D20.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003C9D38); // func_003C9D38.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003C9FC8); // func_003C9FC8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CA330); // func_003CA330.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CA498); // func_003CA498.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CA520); // func_003CA520.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CA630); // func_003CA630.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CA6E0); // func_003CA6E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CAD88); // func_003CAD88.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CB138); // func_003CB138.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CB160); // func_003CB160.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CC170); // func_003CC170.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CC228); // func_003CC228.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CC2B0); // func_003CC2B0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CC2F8); // func_003CC2F8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CC3C0); // func_003CC3C0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CC418); // func_003CC418.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CC430); // func_003CC430.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CC478); // func_003CC478.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CC490); // func_003CC490.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003CF4F0); // func_003CF4F0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003D0308); // func_003D0308.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003D0608); // func_003D0608.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003D0668); // func_003D0668.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003D06D8); // func_003D06D8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003D0838); // func_003D0838.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003D0878); // func_003D0878.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003D08C0); // func_003D08C0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003D09F8); // func_003D09F8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003D0A00); // func_003D0A00.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003D0AD0); // func_003D0AD0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003D0B20); // func_003D0B20.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003D0B70); // func_003D0B70.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/unknown/003c7c80", func_01_003D2348); // func_003D2348.s
