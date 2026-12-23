#include "common.h"
#include "game_section.h"
#include "vendor.h"
#include "gameglobals.h"
#include "guber/LocalHero.h"
#include "guber/GadgetBox.h"

int Vendor_IsCheatOn() __asm__("Vendor_IsCheatOn");
extern unsigned char VendorAvail[] __asm__("aaClearRegs");
extern int g_gameType __asm__("g_gameType");
extern int g_gameRules __asm__("g_gameRules");
int Vendor_IsGadgetAvailableForPurchase(int) __asm__("Vendor_IsGadgetAvailableForPurchase");
extern unsigned char VendorFlags[] __asm__("mcstate_flags");
int IsGameInChallengeMode() __asm__("IsGameInChallengeMode");
int Vendor_IsPostFXModAvailableForPurchase(int) __asm__("Vendor_IsPostFXModAvailableForPurchase");
int Vendor_IsBotUpgradeAvailableForPurchase(int) __asm__("Vendor_IsBotUpgradeAvailableForPurchase");
extern unsigned char WrenchUpgradeLevel __asm__("D_21DAF1");
int Vendor_GetPurchaseableWrenchUpgradeLevel() __asm__("Vendor_GetPurchaseableWrenchUpgradeLevel");


extern _HeroSave HeroSave __asm__("HeroSave");
int ST_GetNumRemainingDifficultyStars() __asm__("ST_GetNumRemainingDifficultyStars");
int Vendor_CanPurchaseItem(VendorItem *) __asm__("Vendor_CanPurchaseItem");
extern LocalHero *MyHero __asm__("MyHero");
Hero *GB_GetLocalHeroFromSlot(s32) __asm__("GB_GetLocalHeroFromSlot");
s16 GetGadgetMaxAmmo(GadgetBox *, s32) __asm__("GetGadgetMaxAmmo");
u64 HasGadget(GadgetBox *box, s32 rootID) __asm__("HasGadget");
bool GadgetHasInfiniteAmmo(s32 rootID) __asm__("GadgetHasInfiniteAmmo");
s32 GetGadgetAmmo(GadgetBox *box, s32 rootID) __asm__("GetGadgetAmmo");
s32 GadgetAmmoAdd(GadgetBox *, s32, s32) __asm__("GadgetAmmoAdd");
void MakeAvailable(GadgetBox *, s32, s32, s32, s32) __asm__("MakeAvailable");
bool RequestGadgetEquip(Hero *, s32) __asm__("RequestGadgetEquip");
void AddToQuickSelect(s32 canvas, s32 rootID, s32 slot) __asm__("AddToQuickSelect");
void UpgradeGadget(GadgetBox *, s32, moby *, char *, s32, bool) __asm__("UpgradeGadget");
void UpgradeGadget(GadgetBox *box, s32 rootID) __asm__("UpgradeGadget___dupe2");
void AddPoolMod(GadgetBox *, modBasicType_e, s32, s32) __asm__("AddPoolMod");
void AddPoolMod(GadgetBox *, modPostFXType_e, s32, s32) __asm__("AddPoolMod___dupe2");
void AddPoolMod(GadgetBox *, modWeaponType_e, s32, s32) __asm__("AddPoolMod___dupe3");
void Bot_GrantAbility(int) __asm__("Bot_GrantAbility");
void Bot_GrantPaintjob(unsigned int, int) __asm__("Bot_GrantPaintjob");
void Bot_GrantHead(unsigned int, int) __asm__("Bot_GrantHead");
void SwitchArmor(int) __asm__("SwitchArmor");
void SwitchArmor2(int) __asm__("SwitchArmor2");
void memcard_Save(int, int) __asm__("memcard_Save");
int Vendor_PurchaseItem(VendorItem *, int, int) __asm__("Vendor_PurchaseItem");













INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/vendor", Vendor_GetAvailableItems);

GAME_SECTION(Vendor_IsCheatOn) int Vendor_IsCheatOn()
{
	return 0;
}

GAME_SECTION(Vendor_CanPurchaseItem) int Vendor_CanPurchaseItem(VendorItem *pItem)
{
	if (!pItem) return 0;
	if (pItem->type == 0xc) return ST_GetNumRemainingDifficultyStars() >= pItem->cost;
	return HeroSave.bolts >= pItem->cost;
}

GAME_SECTION(Vendor_PurchaseItem) int Vendor_PurchaseItem(VendorItem *pVI, int heroSlot, int param)
{
	Hero *pHero;
	GadgetBox *pBox;
	int i;
	if (!Vendor_CanPurchaseItem(pVI)) return 0;
	if (pVI->type == 0xc) {
		int cost = pVI->cost;
		HeroSave.spentDiffStars += cost;
	} else {
		HeroSave.bolts -= pVI->cost;
	}
	pHero = MyHero;
	if (heroSlot >= 0) pHero = GB_GetLocalHeroFromSlot(heroSlot);
	pBox = MyHero->pGadgetBox;
	if (pHero) pBox = pHero->pGadgetBox;
	switch (pVI->type) {
	case 1:
		if (pVI->id < 0) {
			for (i = 0; i < 0x14; i++) {
				short maxAmmo = GetGadgetMaxAmmo(pBox, i);
				if (HasGadget(pBox, i) && !GadgetHasInfiniteAmmo(i) && GetGadgetAmmo(pBox, i) < maxAmmo) {
					GadgetAmmoAdd(pBox, i, maxAmmo - GetGadgetAmmo(pBox, i));
				}
			}
		} else {
			short maxAmmo = GetGadgetMaxAmmo(pBox, pVI->id);
			GadgetAmmoAdd(pBox, pVI->id, maxAmmo - GetGadgetAmmo(pBox, pVI->id));
		}
		break;
	case 2:
		MakeAvailable(pBox, pVI->id, 0, 1, 1);
		if (pHero) {
			RequestGadgetEquip(pHero, pVI->id);
			AddToQuickSelect(heroSlot, pVI->id, -1);
		}
		if (pVI->id == 0x10) Bot_GrantAbility(8);
		break;
	case 3:
		UpgradeGadget(pBox, pVI->id, 0, 0, 0, false);
		if (pHero) RequestGadgetEquip(pHero, pVI->id);
		break;
	case 4:
		AddPoolMod(pBox, (modBasicType_e)pVI->id, -1, 0);
		break;
	case 5:
		AddPoolMod(pBox, (modPostFXType_e)pVI->id, -1, 0);
		break;
	case 6:
		AddPoolMod(pBox, (modWeaponType_e)pVI->id, -1, 0);
		break;
	case 7:
		UpgradeGadget(pBox, 1);
		break;
	case 8:
	case 9:
		Bot_GrantAbility(pVI->id);
		if (pVI->id == 8 && pBox) MakeAvailable(pBox, 0x10, 0, 1, 0);
		break;
	case 10:
		Bot_GrantPaintjob(pVI->id, 3);
		break;
	case 11:
		Bot_GrantHead(pVI->id, 3);
		break;
	case 12:
		HeroSave.purchasedSkins |= 1 << pVI->id;
		if (param == 0) {
			HeroSave.ArmorLevel = pVI->id;
			SwitchArmor(pVI->id);
		} else if (param == 1) {
			HeroSave.ArmorLevel2 = pVI->id;
			SwitchArmor2(pVI->id);
		}
		break;
	}
	memcard_Save(0, -1);
	return 1;
}


JUNK_ASM(func_004E7378,
	"\tsb $3, 0x0($4)\n"
	"\tnop\n"
	"\tsb $3, 0x0($4)\n"
	"\tnop\n");

GAME_SECTION(Vendor_IsGadgetAvailableForPurchase) int Vendor_IsGadgetAvailableForPurchase(int gadgetId)
{
	if (gadgetId == 0x10 && (g_gameType || g_gameRules != 1)) return 0;
	return (VendorAvail + 0x3b18)[gadgetId] != 0;
}

JUNK_ASM(func_004E73D0,
	"\txori $2, $2, 0x1\n"
	"\tnop\n");

GAME_SECTION(Vendor_IsPostFXModAvailableForPurchase) int Vendor_IsPostFXModAvailableForPurchase(int modId)
{
	int ret = 0;
	if ((VendorFlags + 4)[modId] || IsGameInChallengeMode()) ret = 1;
	return ret;
}

GAME_SECTION(Vendor_IsBotUpgradeAvailableForPurchase) int Vendor_IsBotUpgradeAvailableForPurchase(int upgradeId)
{
	return (VendorAvail + 0x3b30)[upgradeId] != 0;
}

GAME_SECTION(Vendor_GetPurchaseableWrenchUpgradeLevel) int Vendor_GetPurchaseableWrenchUpgradeLevel()
{
	return WrenchUpgradeLevel;
}
