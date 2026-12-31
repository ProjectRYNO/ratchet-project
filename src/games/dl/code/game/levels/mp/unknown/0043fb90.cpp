// Level image mp, .text piece unknown/0043fb90 at 0x0043fb90 (0x2240 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(UpdateMoby_9456__FP12MobyInstance, UpdateMoby_9456__FP12MobyInstance);
SHARED(func_00440348, func_00440348);
SHARED(func_00440608, func_00440608);
SAME_AS_BOOT(func_00440A18, SpawnMoby_9475);
SHARED(UpdateMoby_9475__FP12MobyInstance, UpdateMoby_9475__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_00440B38);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_00440C50);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_00440CB8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_00440D00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_00440D90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_00440E00);
SAME_AS_BOOT(func_00440E98, InitForCheats);
SAME_AS_BOOT(func_00440EA0, InitForCheats);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_00440EA8);
SAME_AS_BOOT(func_00440F10, CS_BallsType_Move);
SAME_AS_BOOT(func_00440F18, GetCurrentFrameRate);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_00440F20);
SAME_AS_BOOT(func_00440F38, InitForCheats);
SAME_AS_BOOT(func_00440F40, GetCurrentFrameRate);
SAME_AS_BOOT(func_00440F48, InitForCheats);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_00440F50);
SAME_AS_BOOT(func_00440F78, InitForCheats);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_00440F80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_00441068);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_004412A0);
SAME_AS_BOOT(func_00441510, mode_creditsInit);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_00441530);
SAME_AS_BOOT(func_00441A98, M9532_DamageSphere);
SAME_AS_BOOT(func_00441B80, M9532_Init);
SAME_AS_BOOT(func_00441DB0, mode_creditsInit);
