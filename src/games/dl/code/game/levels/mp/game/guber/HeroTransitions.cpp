// Level image mp, .text piece game/guber/HeroTransitions at 0x00606588 (0x98c0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(LookmodeTransition, LookmodeTransition);
SAME_AS_BOOT(Transitions, Transitions);
SAME_AS_BOOT(TryFlailAttack, TryFlailAttack);
SAME_AS_BOOT(GadgetTransitions, GadgetTransitions);
SAME_AS_BOOT(SwimSurfTransition, SwimSurfTransition);
SAME_AS_BOOT(UnderwaterTransitions, UnderwaterTransitions);
SAME_AS_BOOT(func_0060E208, func_00438C80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/HeroTransitions", ReNewMe__9LocalHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/HeroTransitions", Update__9LocalHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/HeroTransitions", UpdateGadgetEvents__9LocalHeroi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/HeroTransitions", GetVehicleMoby__9LocalHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/HeroTransitions", GetPlayerInput__9LocalHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/HeroTransitions", UpdateCameraRing__9LocalHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/HeroTransitions", UpdateBehaviorCameraPosRot__9LocalHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/HeroTransitions", UpdateCoopSpawnPoint__9LocalHero);
