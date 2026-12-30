// Level image 05, .text piece game/framebuf at 0x0053acb0 (0x1758 bytes).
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
SAME_AS_BOOT(func_0053AD20, func_004393F8);
SAME_AS_BOOT(SetMovieDrawSmallVIFChain, SetMovieDrawSmallVIFChain);
SAME_AS_BOOT(SetupFS_AA_buffer, SetupFS_AA_buffer);
SAME_AS_BOOT(SetBackgroundColor, SetBackgroundColor);
SAME_AS_BOOT(func_0053BA40, func_00438C80);
SAME_AS_BOOT(PutDispBuffer, PutDispBuffer);
SAME_AS_BOOT(PutDrawBufferLarge, PutDrawBufferLarge);
SAME_AS_BOOT(ClearDrawBufferLarge, ClearDrawBufferLarge);
SAME_AS_BOOT(PutDrawBufferSmall, PutDrawBufferSmall);
SHARED(PutDrawBufferAux__FiiiiUi, PutDrawBufferAux__FiiiiUi);
SAME_AS_BOOT(AA_BlurPass, AA_BlurPass);
SAME_AS_BOOT(AA_DisplayPass, AA_DisplayPass);
SHARED(func_0053C1D0, func_004DEEF0);
SHARED(func_0053C380, func_004DF0A0);
SAME_AS_BOOT(func_0053C400, func_004598D8);
