// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf14
/* retail vendor was built with VU0 allocation limited to vf0-vf14 (matching retail flags; it moves loop.c's hoist threshold) */
#include "common.h"
#include "game_section.h"
#include "vendor.h"
#include "gameglobals.h"
#include "guber/LocalHero.h"
#include "guber/GadgetBox.h"
#include "mobyutil.h"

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

BotAbility *Bot_GetAbilityDef(unsigned int) __asm__("Bot_GetAbilityDef");
unsigned char Bot_HasAbility(int) __asm__("Bot_HasAbility");
bool Bot_HasPaintjob(unsigned int) __asm__("Bot_HasPaintjob");
bool Bot_HasHead(unsigned int) __asm__("Bot_HasHead");
s32 GetGadgetLevel(GadgetBox *box, s32 rootID) __asm__("GetGadgetLevel");
s32 GetGadgetNextLevel(GadgetBox *box, s32 rootID) __asm__("GetGadgetNextLevel");
bool HasMod(GadgetBox *box, s32 modID) __asm__("HasMod");
modPostFXDef_t &GetModPostFXDefDirectly(s32) __asm__("GetModPostFXDefDirectly");
extern GadgetDef g_GadgetDefs[] __asm__("g_GadgetDefs");
/* the vendor's difficulty-star (skin vendor) rows */
extern const int VendorStarRowCosts[] __asm__("D_3D2D30");
extern const int VendorStarRowNames[] __asm__("D_3D2D70");
extern const int VendorStarRowDescriptions[] __asm__("D_3D2DB0");
extern const int VendorStarRowIds[] __asm__("D_3D2DF0");
/* the bot paintjob and head rows */
extern const int VendorPaintjobNames[] __asm__("D_3D2E30");
extern const int VendorPaintjobDescriptions[] __asm__("D_3D2E60");
extern const int VendorPaintjobCosts[] __asm__("D_3D2E90");
extern int VendorHeadNames[] __asm__("D_3DB1C0");
extern int VendorHeadDescriptions[] __asm__("D_3DB1E0");
extern int VendorHeadCosts[] __asm__("D_3DB200");
/* the ammo and gold weapon rows */
extern int VendorAmmoNames[] __asm__("D_3DB220");
extern int VendorAmmoMaxedNames[] __asm__("D_3DB270");
extern int VendorGoldNames[] __asm__("D_3DB2C0");
extern int VendorGoldUCNames[] __asm__("D_3DB310");
int Vendor_GetAvailableItems(VendorItem *pVI, int arraySize, bool botVendor, bool skinVendor) __asm__("Vendor_GetAvailableItems");

/* whether difficulty star row id has not been bought yet */
static inline int vendorStarRowNew(int id)
{
	return ((HeroSave.purchasedSkins >> id) & 1) == 0;
}

/* whether bot paintjob i is for sale */
static inline int vendorPaintjobForSale(int i)
{
	/* FAKEMATCH (matching retail codegen): every arm sets sale again, so the 0 leaves no code; loop.c counts its insn */
	int sale = 0;

	if (i == 0 || i == 4) {
		sale = 1;
	} else if (i == 1 || i == 5) {
		sale = Vendor_IsGadgetAvailableForPurchase(4);
	} else if (i == 2 || i == 6) {
		sale = Vendor_IsGadgetAvailableForPurchase(9);
	} else if (i == 7) {
		sale = Vendor_IsGadgetAvailableForPurchase(10);
	} else if (i == 3) {
		sale = Vendor_GetPurchaseableWrenchUpgradeLevel() >= 4;
	} else {
		sale = IsGameInChallengeMode();
	}
	return sale;
}

/* whether bot head i is for sale */
static inline int vendorHeadForSale(int i)
{
	if (i == 0) {
		return Vendor_IsGadgetAvailableForPurchase(9);
	} else if (i == 1) {
		return Vendor_IsGadgetAvailableForPurchase(10);
	} else if (i == 2) {
		return Vendor_GetPurchaseableWrenchUpgradeLevel() >= 4;
	} else if (i == 3) {
		return Vendor_IsGadgetAvailableForPurchase(4);
	} else if (i == 4) {
		return 1;
	}
	return 0;
}

GAME_SECTION(Vendor_GetAvailableItems) int Vendor_GetAvailableItems(VendorItem *pVI, int arraySize, bool botVendor, bool skinVendor)
{
	GadgetBox *pBox = MyHero->pGadgetBox;
	int count = 0;
	int first;
	VendorItem *pItem = pVI;

	if (skinVendor) {
		int i;
		int j;

		pItem->type = 12;
		pItem->id = VendorStarRowIds[0];
		pItem->cost = 0;
		pItem->description = VendorStarRowDescriptions[pItem->id];
		pItem->uc_name = -1;
		pItem->name = VendorStarRowNames[pItem->id];
		pItem->icon = -1;
		pItem->image = -1;
		pItem->affordable = 1;
		pItem++;
		count++;
		if (count >= arraySize) {
			return 1;
		}
		for (i = 0; i < 4; i++) {
			if (IsGameInChallengeMode() || HeroSave.progressionArmorLevel >= i + 1 || ((HeroSave.purchasedSkins >> (i + 1)) & 1) || Vendor_IsCheatOn()) {
				pItem->type = 12;
				pItem->id = VendorStarRowIds[i + 1];
				pItem->cost = 0;
				pItem->description = VendorStarRowDescriptions[pItem->id];
				pItem->uc_name = -1;
				pItem->name = VendorStarRowNames[pItem->id];
				pItem->icon = -1;
				pItem->image = -1;
				pItem->affordable = 1;
				pItem++;
				count++;
				if (count >= arraySize) {
					return count;
				}
			}
		}
		for (j = 0; j < 11; j++) {
			pItem->type = 12;
			pItem->id = VendorStarRowIds[j + 5];
			pItem->cost = vendorStarRowNew(pItem->id) && !Vendor_IsCheatOn() ? VendorStarRowCosts[j + 5] : 0;
			pItem->description = VendorStarRowDescriptions[j + 5];
			pItem->uc_name = -1;
			pItem->name = VendorStarRowNames[j + 5];
			pItem->icon = -1;
			pItem->image = -1;
			pItem->affordable = ST_GetNumRemainingDifficultyStars() >= pItem->cost;
			pItem++;
			count++;
			if (count >= arraySize) {
				return count;
			}
		}
		return count;
	}
	first = 1;
	if (botVendor) {
		int i;

		if (count + 1 >= arraySize) {
			return 0;
		}
		for (i = 1; i < 10; i++) {
			if (!Bot_HasAbility(i) && Vendor_IsBotUpgradeAvailableForPurchase(i) && Bot_GetAbilityDef(i)->price > 0) {
				BotAbility *pAbility;

				if (first) {
					first = 0;
					pItem->type = 0;
					pItem->id = 8;
					pItem->name = 12501;
					pItem++;
					count++;
				}
				pAbility = Bot_GetAbilityDef(i);
				pItem->type = 8;
				pItem->id = i;
				pItem->cost = pAbility->price;
				pItem->description = pAbility->tagDesc;
				pItem->uc_name = pAbility->tagUCName;
				pItem->name = pAbility->tagName;
				pItem->icon = pAbility->iconIndex;
				pItem->image = pAbility->imageIndex;
				pItem->affordable = HeroSave.bolts >= pItem->cost;
				pItem++;
				count++;
				if (count >= arraySize) {
					return count;
				}
			}
		}
		first = 1;
		if (count + 1 >= arraySize) {
			return count;
		}
		for (i = 10; i < 17; i++) {
			if (!Bot_HasAbility(i) && Vendor_IsBotUpgradeAvailableForPurchase(i) && Bot_GetAbilityDef(i)->price > 0 && (i == 10 || Bot_HasAbility(i - 1))) {
				BotAbility *pAbility;

				if (first) {
					first = 0;
					pItem->type = 0;
					pItem->id = 9;
					pItem->name = 12505;
					pItem++;
					count++;
				}
				pAbility = Bot_GetAbilityDef(i);
				pItem->type = 9;
				pItem->id = i;
				pItem->cost = pAbility->price;
				pItem->description = pAbility->tagDesc;
				pItem->uc_name = pAbility->tagUCName;
				pItem->name = pAbility->tagName;
				pItem->icon = pAbility->iconIndex;
				pItem->image = pAbility->imageIndex;
				pItem->affordable = HeroSave.bolts >= pItem->cost;
				pItem++;
				count++;
				if (count >= arraySize) {
					return count;
				}
			}
		}
		first = 1;
		if (count + 1 >= arraySize) {
			return count;
		}
		for (i = 0; i < 11; i++) {
			if (vendorPaintjobForSale(i)) {
				if (first) {
					first = 0;
					pItem->type = 0;
					pItem->id = 10;
					pItem->name = 12506;
					pItem++;
					count++;
				}
				pItem->type = 10;
				pItem->id = i;
				pItem->cost = Bot_HasPaintjob(i) ? 0 : VendorPaintjobCosts[i];
				pItem->description = VendorPaintjobDescriptions[i];
				pItem->name = pItem->uc_name = VendorPaintjobNames[i];
				pItem->icon = -1;
				pItem->image = -1;
				pItem->affordable = HeroSave.bolts >= pItem->cost;
				pItem++;
				count++;
				if (count >= arraySize) {
					return count;
				}
			}
		}
		first = 1;
		if (count + 1 >= arraySize) {
			return count;
		}
		for (i = 0; i < 8; i++) {
			if (vendorHeadForSale(i)) {
				if (first) {
					first = 0;
					pItem->type = 0;
					pItem->id = 11;
					pItem->name = 12507;
					pItem++;
					count++;
				}
				pItem->type = 11;
				pItem->id = i;
				pItem->cost = Bot_HasHead(i) ? 0 : VendorHeadCosts[i];
				pItem->description = VendorHeadDescriptions[i];
				pItem->uc_name = VendorHeadNames[i];
				pItem->name = VendorHeadNames[i];
				pItem->icon = -1;
				pItem->image = -1;
				pItem->affordable = HeroSave.bolts >= pItem->cost;
				pItem++;
				count++;
				if (count >= arraySize) {
					return count;
				}
			}
		}
		return count;
	} else {
		int total;
		VendorItem *pAll;
		int i;
		int j;

		if (count + 2 >= arraySize) {
			return 0;
		}
		total = 0;
		pAll = 0;
		for (i = 0; i < 20; i++) {
			if (HasGadget(pBox, i) && !GadgetHasInfiniteAmmo(i) && GetGadgetAmmo(pBox, i) < GetGadgetMaxAmmo(pBox, i)) {
				int need;
				int image;

				if (first) {
					first = 0;
					pItem->type = 0;
					pItem->id = 1;
					pItem->name = 12500;
					pItem++;
					count++;
					pAll = pItem;
					pItem->type = 1;
					pItem->id = -1;
					pItem->description = 4954;
					pItem->name = 3056;
					pItem->uc_name = 3056;
					pItem->icon = 30091;
					pItem->image = -1;
					pItem++;
					count++;
				}
				need = GetGadgetMaxAmmo(pBox, i) - GetGadgetAmmo(pBox, i);
				image = -1;
				switch (i) {
				case 2:
					image = 39;
					break;
				case 3:
					image = 43;
					break;
				case 7:
					image = 36;
					break;
				case 6:
					image = 40;
					break;
				case 8:
					image = 37;
					break;
				case 9:
					image = 41;
					break;
				case 5:
					image = 44;
					break;
				case 15:
					image = 38;
					break;
				case 4:
					image = 42;
					break;
				case 10:
					image = 35;
					break;
				}
				pItem->type = 1;
				pItem->id = i;
				pItem->cost = need * g_GadgetDefs[i].gadgetPrices.ammo_price;
				pItem->description = 0;
				pItem->name = GetGadgetLevel(pBox, i) >= 9 ? VendorAmmoMaxedNames[i] : VendorAmmoNames[i];
				pItem->uc_name = g_GadgetDefs[i].uppercaseTag;
				pItem->icon = g_GadgetDefs[i].icon;
				pItem->image = image;
				pItem->affordable = HeroSave.bolts >= pItem->cost;
				total += pItem->cost;
				pItem++;
				count++;
				if (count >= arraySize) {
					return count;
				}
			}
		}
		if (pAll != 0) {
			pAll->description = 0;
			pAll->image = 45;
			pAll->cost = total;
			pAll->affordable = HeroSave.bolts >= pAll->cost;
		}
		first = 1;
		if (count + 1 >= arraySize) {
			return count;
		}
		for (i = 0; i < 20; i++) {
			if (!HasGadget(pBox, i) && g_GadgetDefs[i].gadgetPrices.purchase_price && Vendor_IsGadgetAvailableForPurchase(i)) {
				if (first) {
					first = 0;
					pItem->type = 0;
					pItem->id = 2;
					pItem->name = 12501;
					pItem++;
					count++;
				}
				pItem->type = 2;
				pItem->id = i;
				pItem->cost = g_GadgetDefs[i].gadgetPrices.purchase_price;
				pItem->description = g_GadgetDefs[i].description;
				pItem->uc_name = g_GadgetDefs[i].uppercaseTag;
				pItem->name = g_GadgetDefs[i].quickSelectTag;
				pItem->icon = g_GadgetDefs[i].icon;
				pItem->image = g_GadgetDefs[i].plateID;
				pItem->affordable = HeroSave.bolts >= pItem->cost;
				pItem++;
				count++;
				if (count >= arraySize) {
					return count;
				}
			}
		}
		if (IsGameInChallengeMode()) {
			for (i = 0; i < 20; i++) {
				if (HasGadget(pBox, i) && g_GadgetDefs[i].gadgetPrices.gold_price && GetGadgetLevel(pBox, i) == 9) {
					if (first) {
						first = 0;
						pItem->type = 0;
						pItem->id = 3;
						pItem->name = 13207;
						pItem++;
						count++;
					}
					pItem->type = 3;
					pItem->id = i;
					pItem->cost = g_GadgetDefs[i].gadgetPrices.gold_price;
					pItem->description = g_GadgetDefs[i].description;
					pItem->uc_name = VendorGoldUCNames[i];
					pItem->name = VendorGoldNames[i];
					pItem->icon = g_GadgetDefs[i].icon;
					pItem->image = g_GadgetDefs[i].upgPlateID;
					pItem->affordable = HeroSave.bolts >= pItem->cost;
					pItem++;
					count++;
					if (count >= arraySize) {
						return count;
					}
				}
			}
		}
		if (count + 1 >= arraySize) {
			return count;
		}
		if (GetGadgetLevel(pBox, 1) < Vendor_GetPurchaseableWrenchUpgradeLevel()) {
			GadgetDef wrench;
			int level;
			int price;
			int description;

			pItem->type = 0;
			pItem->id = 7;
			pItem->name = 12504;
			pItem++;
			count++;
			level = GetGadgetNextLevel(pBox, 1);
			wrench = GadgetBox::GetGadgetDef(1, 0);
			price = wrench.gadgetPrices.purchase_price;
			description = 13233;
			switch (level) {
			case 1:
				price = 16000;
				description = 13234;
				break;
			case 2:
				price = 24000;
				description = 13235;
				break;
			case 3:
				price = 32000;
				description = 13236;
				break;
			case 4:
				price = 40000;
				description = 13237;
				break;
			case 5:
				price = 60000;
				description = 13238;
				break;
			case 6:
				price = 75000;
				description = 13239;
				break;
			case 7:
				price = 100000;
				description = 13240;
				break;
			}
			pItem->type = 7;
			pItem->id = 1;
			pItem->cost = price;
			pItem->description = description;
			pItem->name = 1124;
			pItem->uc_name = 1124;
			pItem->icon = wrench.icon;
			pItem->image = 29;
			pItem->affordable = HeroSave.bolts >= pItem->cost;
			pItem++;
			count++;
			if (count >= arraySize) {
				return count;
			}
		}
		first = 1;
		if (count + 1 >= arraySize) {
			return count;
		}
		if (IsGameInChallengeMode()) {
			for (i = 0; i < 9; i++) {
				ModBasicDef mod = GadgetBox::GetModBasicDefDirectly(i);

				if (mod.modPrices.purchase_price) {
					if (first) {
						first = 0;
						pItem->type = 0;
						pItem->id = 4;
						pItem->name = 12502;
						pItem++;
						count++;
					}
					pItem->type = 4;
					pItem->id = i;
					pItem->cost = mod.modPrices.purchase_price;
					pItem->description = mod.description;
					pItem->name = mod.sModTag;
					pItem->uc_name = mod.sUCNameTag;
					pItem->icon = mod.icon;
					pItem->image = mod.plateID;
					pItem->affordable = HeroSave.bolts >= pItem->cost;
					pItem++;
					count++;
					if (count >= arraySize) {
						return count;
					}
				}
			}
		}
		first = 1;
		if (count + 1 >= arraySize) {
			return count;
		}
		for (j = 0; j < 9; j++) {
			modPostFXDef_t mod = GetModPostFXDefDirectly(j);

			if (mod.modPrices.purchase_price && Vendor_IsPostFXModAvailableForPurchase(j) && !HasMod(pBox, j)) {
				if (first) {
					first = 0;
					pItem->type = 0;
					pItem->id = 5;
					pItem->name = 12503;
					pItem++;
					count++;
				}
				pItem->type = 5;
				pItem->id = j;
				pItem->cost = mod.modPrices.purchase_price;
				pItem->description = mod.description;
				pItem->name = mod.sModTag;
				pItem->icon = mod.icon;
				pItem->image = mod.plateId;
				pItem->affordable = HeroSave.bolts >= pItem->cost;
				pItem++;
				count++;
				if (count >= arraySize) {
					return count;
				}
			}
		}
	}
	return count;
}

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
