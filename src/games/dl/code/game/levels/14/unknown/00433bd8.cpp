// Level image 14, .text piece unknown/00433bd8 at 0x00433bd8 (0x49d0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SHARED(UpdateMoby_7257__FP12MobyInstance, UpdateMoby_7257__FP12MobyInstance);
SHARED(func_004348F8, func_0041B270);
SAME_AS_BOOT(func_00434AC8, M7326_Init);
SAME_AS_BOOT(func_00434F10, M7326_SetColorsByType);
SAME_AS_BOOT(func_00435030, M7326_SpawnSmoke);
SAME_AS_BOOT(func_00435310, M7326_SmokeCluster);
SAME_AS_BOOT(func_004354E8, M7326_CollisionRockEffect);
SAME_AS_BOOT(func_004357E0, M7326_ConcreteEffectByPos);
SAME_AS_BOOT(UpdateMoby_7326__FP12MobyInstance, UpdateMoby_7326);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/unknown/00433bd8", func_00435E58);
SHARED(func_00435E78, func_0041C7F0);
SAME_AS_BOOT(func_00435FE0, func_00459750);
SHARED(func_00435FE8, func_0041C960);
SHARED(func_00436100, func_0041CA78);
SHARED(func_004361C0, func_0041CB38);
SHARED(func_00436578, func_0041CEF0);
INCLUDE_ASM("build/levels/14/asm/nonmatchings/unknown/00433bd8", func_00436778);
SHARED(func_00436798, func_0048E758);
SHARED(func_00436B20, func_0048EAE0);
SHARED(func_004374F8, func_0048F4B8);
SHARED(func_00437778, func_0048F738);
SHARED(func_004377F0, func_0048F7B0);
SHARED(func_004379F0, func_0048F9B0);
SHARED(func_004381B0, func_00490170);
SAME_AS_BOOT(func_00438298, M9532_DamageSphere);
SAME_AS_BOOT(func_00438380, M8076_Init);
SAME_AS_BOOT(func_00438588, mode_creditsInit);
