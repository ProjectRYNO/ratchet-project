// Level image 00, .text piece game/guber/HeroTransitions at 0x006e10f0 (0x98c0 bytes).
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
SAME_AS_BOOT(func_006E8D70, func_00438C80);
SHARED(ReNewMe__9LocalHero, ReNewMe__9LocalHero);
SHARED(func_006E8DC8, Update__9LocalHero);
SHARED(func_006E9E28, UpdateGadgetEvents__9LocalHeroi);
SHARED(func_006EA508, GetVehicleMoby__9LocalHero);
SHARED(func_006EA528, GetPlayerInput__9LocalHero);
SHARED(func_006EA5B8, UpdateCameraRing__9LocalHero);
SHARED(func_006EA670, UpdateBehaviorCameraPosRot__9LocalHero);
SHARED(func_006EA978, UpdateCoopSpawnPoint__9LocalHero);
