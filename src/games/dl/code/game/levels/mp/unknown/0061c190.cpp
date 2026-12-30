// Level image mp, .text piece unknown/0061c190 at 0x0061c190 (0x120 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetMoby__4Team, GetCurrentFrameRate);
SAME_AS_BOOT(InitInstance__7Powerup, InitForCheats);
SAME_AS_BOOT(Update__7Powerup, InitForCheats);
SAME_AS_BOOT(GetMoby__7Powerup, GetCurrentFrameRate);
SHARED(SetupNetMoby__9GuberMobyP12MobyInstanceib, SetupNetMoby__9GuberMobyP12MobyInstanceib);
SHARED(CreateFromPlaced__9GuberMobyP12MobyInstanceib, CreateFromPlaced__9GuberMobyP12MobyInstanceib);
