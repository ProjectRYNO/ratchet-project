// Level image 07, .text piece game/guber/HeroTransitions at 0x00639d50 (0x98c0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(LookmodeTransition, LookmodeTransition);
SAME_AS_BOOT(Transitions, Transitions);
SAME_AS_BOOT(TryFlailAttack, TryFlailAttack);
SAME_AS_BOOT(GadgetTransitions, GadgetTransitions);
SAME_AS_BOOT(SwimSurfTransition, SwimSurfTransition);
SAME_AS_BOOT(UnderwaterTransitions, UnderwaterTransitions);
SAME_AS_BOOT(func_006419D0, func_00438C80);
SHARED(ReNewMe__9LocalHero, ReNewMe__9LocalHero);
SHARED(func_00641A28, Update__9LocalHero);
SHARED(func_00642A88, UpdateGadgetEvents__9LocalHeroi);
SHARED(func_00643168, GetVehicleMoby__9LocalHero);
SHARED(func_00643188, GetPlayerInput__9LocalHero);
SHARED(func_00643218, UpdateCameraRing__9LocalHero);
SHARED(func_006432D0, UpdateBehaviorCameraPosRot__9LocalHero);
SHARED(func_006435D8, UpdateCoopSpawnPoint__9LocalHero);
