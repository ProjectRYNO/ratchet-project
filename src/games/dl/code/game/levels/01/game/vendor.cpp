// Level image 01, .text piece game/vendor at 0x00631ce8 (0x1490 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(Vendor_GetAvailableItems, Vendor_GetAvailableItems);
SAME_AS_BOOT(Vendor_IsCheatOn, GetCurrentFrameRate);
SAME_AS_BOOT(Vendor_CanPurchaseItem, Vendor_CanPurchaseItem);
SAME_AS_BOOT(Vendor_PurchaseItem, Vendor_PurchaseItem);
SHARED(Vendor_MakePostFXModAvailableForPurchase__Fi, Vendor_MakePostFXModAvailableForPurchase__Fi);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/vendor", Vendor_MakeGadgetAvailableForPurchase__Fi);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/vendor", Vendor_MakeMegaGadgetAvailableForPurchase__Fi);
SHARED(Vendor_MakeBotUpgradeAvailableForPurchase__Fi, Vendor_MakeBotUpgradeAvailableForPurchase__Fi);
SAME_AS_BOOT(Vendor_MakeWrenchUpgradeAvailableForPurchase__Fi, FontClampScale);
SAME_AS_BOOT(Vendor_IsGadgetAvailableForPurchase, Vendor_IsGadgetAvailableForPurchase);
SAME_AS_BOOT(func_006330F8, func_004E73D0);
SAME_AS_BOOT(Vendor_IsPostFXModAvailableForPurchase, Vendor_IsPostFXModAvailableForPurchase);
SAME_AS_BOOT(Vendor_IsBotUpgradeAvailableForPurchase, Vendor_IsBotUpgradeAvailableForPurchase);
SAME_AS_BOOT(Vendor_GetPurchaseableWrenchUpgradeLevel, FontGetClampScale);
