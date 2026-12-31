// Level image 00, .text piece game/ige/frames/WidgetText at 0x006a6798 (0x7e0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetId___dupe6, GetId___dupe6);
SAME_AS_BOOT(CopyFrom___dupe7, CopyFrom___dupe7);
SAME_AS_BOOT(WidgetText, WidgetText);
SAME_AS_BOOT(SetWidgetTextControlFlags, SetWidgetTextControlFlags);
SAME_AS_BOOT(GetWidgetTextControlFlags, GetWidgetTextControlFlags);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/ige/frames/WidgetText", func_006A6928);
SAME_AS_BOOT(ManageActionEvents___dupe4, ManageActionEvents___dupe4);
SAME_AS_BOOT(Render___dupe5, Render___dupe5);
SAME_AS_BOOT(func_006A6CD8, FUN_0050e7e0);
SAME_AS_BOOT(func_006A6EE0, Update___dupe106);
SAME_AS_BOOT(IsATypeOf6, IsATypeOf6);
SAME_AS_BOOT(func_006A6F40, _KeyFramerBehavior2f);
SAME_AS_BOOT(func_006A6F70, func_0050EA78);
