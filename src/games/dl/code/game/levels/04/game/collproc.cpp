// Level image 04, .text piece game/collproc at 0x004f0eb0 (0x53e0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(CollLine_Fix, CollLine_Fix);
SAME_AS_BOOT(CollSphere_Fix, CollSphere_Fix);
SHARED(func_004F2CE8, func_004B9C88);
SAME_AS_BOOT(CollMobysLine_Fix, CollMobysLine_Fix);
SAME_AS_BOOT(CollMobysSphere_Fix, CollMobysSphere_Fix);
SHARED(CollHeroLine, CollHeroLine);
SAME_AS_BOOT(CollHeroSphere, CollHeroSphere);
SAME_AS_BOOT(CollCameraLine, CollCameraLine);
SAME_AS_BOOT(CollCameraSphere, CollCameraSphere);
SAME_AS_BOOT(CollLineList, CollLineList);
SAME_AS_BOOT(CollLineTriListOfs, CollLineTriListOfs);
SAME_AS_BOOT(CollMovingSphereVsTri, CollMovingSphereVsTri);
SAME_AS_BOOT(CollHotspot, CollHotspot);
SAME_AS_BOOT(CollSoundSurface, CollSoundSurface);
