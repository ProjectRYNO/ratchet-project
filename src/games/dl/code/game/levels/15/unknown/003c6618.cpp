// Level image 15, .text piece unknown/003c6618 at 0x003c6618 (0x5300 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(UpdateMoby_775__FP12MobyInstance, UpdateMoby_775__FP12MobyInstance);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/003c6618", func_003C68C0);
SHARED(func_003C68D0, func_01_003D5238);
SHARED(func_003C6958, func_01_003D52C0);
SHARED(func_003C7B88, func_01_003D64F0);
SHARED(func_003C7E70, func_01_003D67D8);
SHARED(func_003C7F00, func_01_003D6868);
SHARED(func_003C7FB8, func_01_003D6920);
SHARED(func_003C8150, func_01_003D6AB8);
SHARED(func_003C82F0, func_01_003D6C58);
SHARED(func_003C8380, func_01_003D6CE8);
SHARED(func_003C83B8, func_01_003D6D20);
SHARED(func_003C84B8, func_01_003D6E20);
SHARED(func_003C8538, func_01_003D6EA0);
SHARED(func_003C86A0, func_01_003D7008);
SHARED(func_003C8730, func_01_003D7098);
SHARED(func_003C88E8, func_01_003D7250);
SHARED(func_003C8A88, func_01_003D73F0);
SHARED(func_003C8C08, func_01_003D7570);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/003c6618", func_003C8EE0);
SHARED(func_003C8EF0, func_01_003D7858);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/003c6618", func_003C8F18);
SAME_AS_BOOT(func_003C8F28, InitForCheats);
SAME_AS_BOOT(func_003C8F30, mode_creditsInit);
SAME_AS_BOOT(func_003C8F50, mode_creditsInit);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/003c6618", func_003C8F70);
SHARED(func_003C9960, func_01_003C8668);
SHARED(func_003C9FD8, func_01_003C8CE0);
SHARED(func_003CA020, func_01_003C8D28);
SHARED(func_003CA378, func_11_003C5068);
SAME_AS_BOOT(func_003CA558, Spawn_Moby6736);
SHARED(UpdateMoby_6736__FP12MobyInstance, UpdateMoby_6736__FP12MobyInstance);
SHARED(func_003CAB70, func_01_003C9080);
SHARED(func_003CABF8, func_01_003C9108);
SHARED(func_003CB420, func_01_003C9930);
SHARED(func_003CB558, func_01_003C9A68);
SHARED(func_003CB708, func_01_003C9C18);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/003c6618", func_003CB798);
INCLUDE_ASM("build/levels/15/asm/nonmatchings/unknown/003c6618", func_003CB7C8);
SAME_AS_BOOT(func_003CB7D8, InitForCheats);
SHARED(func_003CB7E0, func_01_003C9CF0);
SHARED(func_003CB810, func_01_003C9D20);
SAME_AS_BOOT(func_003CB820, GetCurrentFrameRate);
SHARED(func_003CB828, func_003C3A48);
