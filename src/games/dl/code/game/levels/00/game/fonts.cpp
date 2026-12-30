// Level image 00, .text piece game/fonts at 0x005bd4b8 (0x4350 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(FontLoad, FontLoad);
SAME_AS_BOOT(LoadFontToGS, LoadFontToGS);
SAME_AS_BOOT(GetCharacterIndex, GetCharacterIndex);
SAME_AS_BOOT(FontInitialize, FontInitialize);
SAME_AS_BOOT(FontForceInitialize, FontForceInitialize);
SAME_AS_BOOT(FontSet, FontSet);
SAME_AS_BOOT(FontGetCharacterCount, FontGetCharacterCount);
SAME_AS_BOOT(FontGetMaxHeight, FontGetMaxHeight);
SAME_AS_BOOT(FontEnableColors, FontClampScale);
SAME_AS_BOOT(FontStringHeight, FontStringHeight);
SAME_AS_BOOT(FontStringLength, FontStringLength);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", FontStringCopy__FPcT0i);
SAME_AS_BOOT(FontGetClampScale, FontGetClampScale);
SAME_AS_BOOT(FontClampScale, FontClampScale);
SAME_AS_BOOT(FontPrint, FontPrint);
SAME_AS_BOOT(FontPrint___dupe2, FontPrint___dupe2);
SAME_AS_BOOT(FontSetWindow, FontSetWindow);
SAME_AS_BOOT(FontPrintWindow, FontPrintWindow);
SAME_AS_BOOT(FontPrintWindowList, FontPrintWindowList);
SAME_AS_BOOT(GetFontMaxHeight, mode_creditsInit);
SAME_AS_BOOT(EnableFontColors, EnableFontColors);
SAME_AS_BOOT(DisableFontColors, DisableFontColors);
SAME_AS_BOOT(FontLen, FontLen);
SAME_AS_BOOT(func_005C0830, func_00457248);
SAME_AS_BOOT(FontLenScaled, mode_creditsInit);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", func_005C0880);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", func_005C08F0);
SAME_AS_BOOT(FontPrintCenter, FontPrintCenter);
SAME_AS_BOOT(FontPrintCenterSmall, FontPrintCenterSmall);
SAME_AS_BOOT(func_005C0AB8, func_00448340);
SAME_AS_BOOT(FontPrintCenterScaledLarge, FontPrintCenterScaledLarge);
SAME_AS_BOOT(FontPrintRightSmall, FontPrintRightSmall);
SAME_AS_BOOT(FontPrintSmall, FontPrintSmall);
SAME_AS_BOOT(FontPrintScaled, FontPrintScaled);
SAME_AS_BOOT(func_005C0CD0, func_00457680);
SAME_AS_BOOT(SetFontWindow, SetFontWindow);
SAME_AS_BOOT(func_005C0D10, func_004576C0);
SAME_AS_BOOT(FontPrintWindowSmall, FontPrintWindowSmall);
SAME_AS_BOOT(func_005C0DC0, func_00448340);
SAME_AS_BOOT(FontPrintWindowScaledGenericList, FontPrintWindowScaledGenericList);
SAME_AS_BOOT(LoadFontToGs, mode_creditsInit);
SAME_AS_BOOT(func_005C0E20, func_00438C80);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", FontInitializeCharset__Fv);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", FontGetUTF8Character__FPcT0);
SAME_AS_BOOT(FontGetUnicodeCharacter__FPcPi, FontGetUnicodeCharacter);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", FontGetUnicodeCharacter__Fi);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", FontGetInsomniacIndex__Fs);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", FontInsomniacToUnicode__FPcT0);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", FontUnicodeToInsomniac__FPcT0);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", FontUnicodeToUTF8__FPcT0);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", FontUTF8ToUnicode__FPcT0);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", FontInsomniacToUTF8__FPcT0);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", FontUTF8ToInsomniac__FPcT0);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", FontUTF8Convert__FPcPCci);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/fonts", FontInsomniacConvert__FPcPCci);
