// Level image mp, .text piece game/collproc at 0x004b7e50 (0x53e0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(CollLine_Fix, CollLine_Fix);
SAME_AS_BOOT(CollSphere_Fix, CollSphere_Fix);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/collproc", func_004B9C88);
SAME_AS_BOOT(CollMobysLine_Fix, CollMobysLine_Fix);
SAME_AS_BOOT(CollMobysSphere_Fix, CollMobysSphere_Fix);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/collproc", CollHeroLine);
SAME_AS_BOOT(CollHeroSphere, CollHeroSphere);
SAME_AS_BOOT(CollCameraLine, CollCameraLine);
SAME_AS_BOOT(CollCameraSphere, CollCameraSphere);
SAME_AS_BOOT(CollLineList, CollLineList);
SAME_AS_BOOT(CollLineTriListOfs, CollLineTriListOfs);
SAME_AS_BOOT(CollMovingSphereVsTri, CollMovingSphereVsTri);
SAME_AS_BOOT(CollHotspot, CollHotspot);
SAME_AS_BOOT(CollSoundSurface, CollSoundSurface);
