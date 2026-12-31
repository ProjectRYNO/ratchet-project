// Level image 02, .text piece game/FXRegistry at 0x005021e8 (0x14c0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(PrepForEffectsRendering, PrepForEffectsRendering);
SAME_AS_BOOT(CleanUpAfterEffectsRendering, CleanUpAfterEffectsRendering);
SAME_AS_BOOT(IsTrackingRegisters, IsTrackingRegisters);
SAME_AS_BOOT(func_005023B0, func_0044D1B0);
SAME_AS_BOOT(ResetRegisterZBuf, ResetRegisterZBuf);
SAME_AS_BOOT(ResetRegisterTex1, ResetRegisterTex1);
SAME_AS_BOOT(SetBlendMode, SetBlendMode);
SAME_AS_BOOT(SetTexture, SetTexture);
SAME_AS_BOOT(SetIconTexture, SetIconTexture);
SAME_AS_BOOT(SetTextureDirect, SetTextureDirect);
SAME_AS_BOOT(SetTextureClamp, SetTextureClamp);
SAME_AS_BOOT(SetFogMode, SetFogMode);
SAME_AS_BOOT(func_00502B30, func_0044D930);
SAME_AS_BOOT(DrawStrip, DrawStrip);
SAME_AS_BOOT(DrawStrip___dupe2, DrawStrip___dupe2);
SAME_AS_BOOT(DrawQuad___dupe3, DrawQuad___dupe3);
SHARED(func_00502D48, func_004CA068);
SAME_AS_BOOT(DrawQuad___dupe4, DrawQuad___dupe4);
SHARED(func_005030A8, func_004CA3C8);
SAME_AS_BOOT(STScale, STScale);
SHARED(func_00503360, func_004CA680);
SAME_AS_BOOT(func_00503398, func_0044DE70);
SAME_AS_BOOT(ZAddGSRegister, ZAddGSRegister);
SAME_AS_BOOT(ZUpdateRegisterValue, ZUpdateRegisterValue);
SHARED(func_00503578, func_004CA898);
SHARED(func_00503608, func_004CA928);
