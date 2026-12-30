// Level image mp, .text piece game/FXRegistry at 0x004c9508 (0x14c0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(PrepForEffectsRendering, PrepForEffectsRendering);
SAME_AS_BOOT(CleanUpAfterEffectsRendering, CleanUpAfterEffectsRendering);
SAME_AS_BOOT(IsTrackingRegisters, IsTrackingRegisters);
SAME_AS_BOOT(func_004C96D0, func_0044D1B0);
SAME_AS_BOOT(ResetRegisterZBuf, ResetRegisterTex1);
SAME_AS_BOOT(ResetRegisterTex1, ResetRegisterTex1);
SAME_AS_BOOT(SetBlendMode, SetBlendMode);
SAME_AS_BOOT(SetTexture, SetTexture);
SAME_AS_BOOT(SetIconTexture, SetIconTexture);
SAME_AS_BOOT(SetTextureDirect, SetTextureDirect);
SAME_AS_BOOT(SetTextureClamp, SetTextureClamp);
SAME_AS_BOOT(SetFogMode, SetFogMode);
SAME_AS_BOOT(func_004C9E50, func_0044D930);
SAME_AS_BOOT(DrawStrip, DrawStrip);
SAME_AS_BOOT(DrawStrip___dupe2, DrawStrip___dupe2);
SAME_AS_BOOT(DrawQuad___dupe3, DrawQuad___dupe3);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXRegistry", func_004CA068);
SAME_AS_BOOT(DrawQuad___dupe4, DrawQuad___dupe4);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXRegistry", func_004CA3C8);
SAME_AS_BOOT(STScale, STScale);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXRegistry", func_004CA680);
SAME_AS_BOOT(func_004CA6B8, func_0044DE70);
SAME_AS_BOOT(ZAddGSRegister, ZAddGSRegister);
SAME_AS_BOOT(ZUpdateRegisterValue, ZUpdateRegisterValue);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXRegistry", func_004CA898);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/FXRegistry", func_004CA928);
