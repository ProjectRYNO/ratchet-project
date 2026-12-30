// Level image 08, .text piece game/framebuf at 0x005176e8 (0x1758 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(SetVideoMode, SetVideoMode);
SAME_AS_BOOT(func_00517758, func_004393F8);
SAME_AS_BOOT(SetMovieDrawSmallVIFChain, SetMovieDrawSmallVIFChain);
SAME_AS_BOOT(SetupFS_AA_buffer, SetupFS_AA_buffer);
SAME_AS_BOOT(SetBackgroundColor, SetBackgroundColor);
SAME_AS_BOOT(func_00518478, func_00438C80);
SAME_AS_BOOT(PutDispBuffer, PutDispBuffer);
SAME_AS_BOOT(PutDrawBufferLarge, PutDrawBufferLarge);
SAME_AS_BOOT(ClearDrawBufferLarge, ClearDrawBufferLarge);
SAME_AS_BOOT(PutDrawBufferSmall, PutDrawBufferSmall);
SHARED(PutDrawBufferAux__FiiiiUi, PutDrawBufferAux__FiiiiUi);
SAME_AS_BOOT(AA_BlurPass, AA_BlurPass);
SAME_AS_BOOT(AA_DisplayPass, AA_DisplayPass);
SHARED(func_00518C08, func_004DEEF0);
SHARED(func_00518DB8, func_004DF0A0);
SAME_AS_BOOT(func_00518E38, func_004598D8);
