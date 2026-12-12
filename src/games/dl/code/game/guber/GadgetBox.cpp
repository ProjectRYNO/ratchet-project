#include "common.h"
#include "game_section.h"
#include "GadgetBox.h"
extern s32 g_GadgetLevels[][10];
extern s32 g_BasicModUpgChart[][10];
extern s32 g_PostFXFlags[];
extern GadgetLevelDef g_GadgetLevelDefs[];
extern ModBasicDef g_Mod_Basic_Defs[];
void GUI_AddQuickselectGadget(s32, s32, s32) __asm__("GUI_AddQuickselectGadget");
s32 GadgetAmmoAdd(GadgetBox *, s32, s32) __asm__("GadgetAmmoAdd");
float GetGadgetDamageDirectly(s32, s32, s32, s32) __asm__("GetGadgetDamageDirectly");
s32 GetGadgetPowerDirectly(s32, s32) __asm__("GetGadgetPowerDirectly");
void UpgradeGadget(GadgetBox *, s32, moby *, char *, s32, bool) __asm__("UpgradeGadget");
void M8439_GrindRailAttach(moby *, moby *) __asm__("M8439_GrindRailAttach");
void M8439_GrindRailDetach(moby *) __asm__("M8439_GrindRailDetach");
bool M8439_IsAttached(moby *) __asm__("M8439_IsAttached");
bool IsGadgetCoopOnly(s32 rootID) __asm__("IsGadgetCoopOnly");
bool IsGadgetQuickSelectable(s32 rootID) __asm__("IsGadgetQuickSelectable");
void AddToQuickSelect(s32 canvas, s32 rootID, s32 slot) __asm__("AddToQuickSelect");
s32 GetGadgetLevelID(s32 rootID, s32 level) __asm__("GetGadgetLevelID");
bool IsValidGadgetID(s32 rootID) __asm__("IsValidGadgetID");
s32 GetGadgetLevel(GadgetBox *box, s32 rootID) __asm__("GetGadgetLevel");
s32 GetGadgetNextLevel(GadgetBox *box, s32 rootID) __asm__("GetGadgetNextLevel");
s32 GetGadgetPrevLevel(GadgetBox *box, s32 rootID) __asm__("GetGadgetPrevLevel");
void SetGadgetAmmo(GadgetBox *box, s32 rootID, s32 ammo) __asm__("SetGadgetAmmo");
s32 GetGadgetAmmo(GadgetBox *box, s32 rootID) __asm__("GetGadgetAmmo");
void GadgetAmmoSub(GadgetBox *box, s32 rootID, s32 ammo) __asm__("GadgetAmmoSub");
bool GadgetHasInfiniteAmmo(s32 rootID) __asm__("GadgetHasInfiniteAmmo");
void SetGadgetXP(GadgetBox *box, s32 rootID, s32 xp) __asm__("SetGadgetXP");
s32 GetGadgetXP(GadgetBox *box, s32 rootID) __asm__("GetGadgetXP");
float GetGadgetDamage(GadgetBox *box, s32 rootID, s32 damageType, s32 multiplier) __asm__("GetGadgetDamage");
s32 GetGadgetPower(GadgetBox *box, s32 rootID) __asm__("GetGadgetPower");
float GetGadgetSpeed(s32 rootID) __asm__("GetGadgetSpeed");
GadgetLevelDef & GetGadgetLevelDef(s32 rootID, s32 level) __asm__("GetGadgetLevelDef");
u8 HasGadget(GadgetBox *box, s32 rootID) __asm__("HasGadget");
bool IsGadgetUpgraded(GadgetBox *box, s32 rootID) __asm__("IsGadgetUpgraded");
void UpgradeGadget(GadgetBox *box, s32 rootID) __asm__("UpgradeGadget___dupe2");
s32 NumPoolMod(GadgetBox *box, modBasicType_e modID) __asm__("NumPoolMod");
s32 NumPoolMod(GadgetBox *box, modPostFXType_e modID) __asm__("NumPoolMod___dupe2");
s32 GetActivePostFXMod(GadgetBox *box, s32 rootID) __asm__("GetActivePostFXMod");
s32 GetActiveWeaponMod(GadgetBox *box, s32 rootID) __asm__("GetActiveWeaponMod");
void GrindRailAttach(GadgetBox *box, moby *gun, moby *rail) __asm__("GrindRailAttach");
void GrindRailDetach(GadgetBox *box, moby *rail) __asm__("GrindRailDetach");
bool GrindRailIsAttached(GadgetBox *box, moby *gun) __asm__("GrindRailIsAttached");

static inline void clampIndex(s32 &value)
{
	if (value > 31) value = 31;
}


extern GadgetDef g_GadgetDefs[];
extern modPostFXDef_t g_Mod_PostFX_Defs[];
extern modWeaponDef_t g_Mod_Weapon_Defs[];
modPostFXDef_t &GetModPostFXDefDirectly(s32 id) __asm__("GetModPostFXDefDirectly");
modWeaponDef_t &GetModWeaponDefDirectly(s32 id) __asm__("GetModWeaponDefDirectly");

extern s32 g_gameType;
extern s32 g_AmmoModChart[];
s32 NumModActive(GadgetBox *, s32, s32) __asm__("NumModActive");
s16 GetGadgetMaxAmmo(GadgetBox *, s32) __asm__("GetGadgetMaxAmmo");
struct tNW_Player;
bool GadgetBox_ShouldDebrisGadgetsBail(bool, tNW_Player *, GadgetEvent *) __asm__("GadgetBox_ShouldDebrisGadgetsBail");

s32 IsGameInChallengeMode() __asm__("IsGameInChallengeMode");
void SetGadgetLevel(GadgetBox *, s32, s32) __asm__("FUN_00547c90");
bool GadgetIsModSupported(s32, s32) __asm__("GadgetIsModSupported");
bool DeactivateBasicMods(GadgetBox *, s32, bool) __asm__("FUN_0054a580");
void AddPoolMod(GadgetBox *, modPostFXType_e, s32, s32) __asm__("AddPoolMod___dupe2");
void AddPoolMod(GadgetBox *, modWeaponType_e, s32, s32) __asm__("AddPoolMod___dupe3");
s32 FindMaxGadgetLevel(s32 rootID) __asm__("FindMaxGadgetLevel");
s32 NumModTotal(GadgetBox *box, s32 modID) __asm__("NumModTotal");
s32 NumPoolMod(GadgetBox *box, modWeaponType_e modID) __asm__("NumPoolMod___dupe3");
bool RemovePoolMod(GadgetBox *box, modBasicType_e modID) __asm__("RemovePoolMod");
bool RemovePoolMod(GadgetBox *box, modWeaponType_e modID) __asm__("RemovePoolMod___dupe2");
bool DeactivatePostFXMod(GadgetBox *box, s32 rootID, bool repool) __asm__("DeactivatePostFXMod");
bool DeactivateWeaponMod(GadgetBox *box, s32 rootID, bool repool) __asm__("DeactivateWeaponMod");
bool HasMod(GadgetBox *box, s32 modID) __asm__("HasMod");
void RemoveGadget(GadgetBox *box, s32 rootID) __asm__("RemoveGadget");
bool StripMods(GadgetBox *box, bool repool) __asm__("StripMods");
void StripGadgets(GadgetBox *box, bool stripMods, bool repool) __asm__("StripGadgets");


GAME_SECTION(AddToQuickSelect) void AddToQuickSelect(s32 canvas, s32 rootID, s32 slot)
{
	if (IsGadgetQuickSelectable(rootID)) GUI_AddQuickselectGadget(canvas, rootID, slot);
}

GAME_SECTION(IsGadgetCoopOnly) bool IsGadgetCoopOnly(s32 rootID)
{
	if (rootID > 10 && (rootID < 14 || rootID == 16)) return true;
	return false;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", IsGadgetQuickSelectable);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", GB_QueuePrintMsg);

JUNK_ASM(func_00547B90, "\taddiu $29, $29, 0x10\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tdaddu $2, $0, $0\n\tnop\n");

GAME_SECTION(GetGadgetLevelID) s32 GetGadgetLevelID(s32 rootID, s32 level)
{
	if (level < -1 || level > 9) return 0;
	if (level == -1) return rootID;
	return g_GadgetLevels[rootID][level];
}

GAME_SECTION(IsValidGadgetID) bool IsValidGadgetID(s32 rootID)
{
	return rootID > 0 && rootID < 32;
}

GAME_SECTION(FindMaxGadgetLevel) s32 FindMaxGadgetLevel(s32 rootID)
{
	if (IsGameInChallengeMode()) return 98;
	for (s32 i = 0; i < 10; ++i) {
		if (!g_GadgetLevels[rootID][i]) return i - 1;
		if (i == 9) return 9;
	}
	return -1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", FUN_00547c90);

GAME_SECTION(GetGadgetLevel) s32 GetGadgetLevel(GadgetBox *box, s32 rootID)
{
	return box->gadgets[rootID].level;
}

GAME_SECTION(GetGadgetNextLevel) s32 GetGadgetNextLevel(GadgetBox *box, s32 rootID)
{
	s32 level = GetGadgetLevel(box, rootID);
	s32 next = level + 1;
	bool valid = next < 10;
	if (valid) level = next;
	return level;
}

GAME_SECTION(GetGadgetPrevLevel) s32 GetGadgetPrevLevel(GadgetBox *box, s32 rootID)
{
	s32 level = GetGadgetLevel(box, rootID);
	s32 prev = level - 1;
	return prev >= 0 ? prev : level;
}

GAME_SECTION(SetGadgetAmmo) void SetGadgetAmmo(GadgetBox *box, s32 rootID, s32 ammo)
{
	clampIndex(rootID);
	if (rootID < 0) rootID = 0;
	if (ammo < 0) ammo = 0;
	box->gadgets[rootID].sAmmo = ammo;
}

GAME_SECTION(GetGadgetAmmo) s32 GetGadgetAmmo(GadgetBox *box, s32 rootID)
{
	clampIndex(rootID);
	if (rootID < 0) rootID = 0;
	return box->gadgets[rootID].sAmmo;
}

GAME_SECTION(GetGadgetMaxAmmo) s16 GetGadgetMaxAmmo(GadgetBox *box, s32 rootID)
{
	s32 maxAmmoBase = GadgetBox::GetGadgetDef(rootID, 0).maxAmmo;
	if (g_gameType == 1) maxAmmoBase = GadgetBox::GetGadgetDef(rootID, 0).mpMaxAmmo;
	s32 ammoMods = NumModActive(box, rootID, 2);
	return maxAmmoBase + ammoMods * g_AmmoModChart[rootID];
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", GadgetHasAmmo);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", GadgetAmmoAdd);

GAME_SECTION(GadgetAmmoSub) void GadgetAmmoSub(GadgetBox *box, s32 rootID, s32 ammo)
{
	GadgetAmmoAdd(box, rootID, -ammo);
}

GAME_SECTION(GadgetHasInfiniteAmmo) bool GadgetHasInfiniteAmmo(s32 rootID)
{
	return GadgetBox::GetGadgetDef(rootID, 0).maxAmmo <= 0;
}

GAME_SECTION(SetGadgetXP) void SetGadgetXP(GadgetBox *box, s32 rootID, s32 xp)
{
	clampIndex(rootID);
	if (rootID < 0) rootID = 0;
	if (xp < 0) xp = 0;
	box->gadgets[rootID].sXP = xp;
}

GAME_SECTION(GetGadgetXP) s32 GetGadgetXP(GadgetBox *box, s32 rootID)
{
	clampIndex(rootID);
	if (rootID < 0) rootID = 0;
	return box->gadgets[rootID].sXP;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", FUN_005480a8);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", AddGadgetXP);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", GetGadgetLevelProgress);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", GetGadgetDamageDirectly);

GAME_SECTION(GetGadgetDamage) float GetGadgetDamage(GadgetBox *box, s32 rootID, s32 damageType, s32 multiplier)
{
	return GetGadgetDamageDirectly(rootID, GetGadgetLevel(box, rootID), damageType, multiplier);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", GetGadgetPowerDirectly);

GAME_SECTION(GetGadgetPower) s32 GetGadgetPower(GadgetBox *box, s32 rootID)
{
	return GetGadgetPowerDirectly(rootID, GetGadgetLevel(box, rootID));
}

JUNK_ASM(func_00548548, "\tlw $2, 0xa38($3)\n\tnop\n");

GAME_SECTION(GetGadgetSpeed) float GetGadgetSpeed(s32 rootID)
{
	return GadgetBox::GetGadgetDef(rootID, 0).metersPerSec1 * (1.0f / 60.0f);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", GetGadgetRefireRate);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", FUN_00548620);

GAME_SECTION(GadgetBox_ShouldDebrisGadgetsBail) bool GadgetBox_ShouldDebrisGadgetsBail(bool isLocal, tNW_Player *player, GadgetEvent *event)
{
	return false;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", PeekGadgetEvent___dupe2);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", FUN_00548b00);

JUNK_ASM(func_00548D20, "\tdaddu $2, $4, $0\n\tnop\n");

GAME_SECTION(GetGadgetDef) GadgetDef &GadgetBox::GetGadgetDef(int gadgetID, int gadgetType)
{
	switch (gadgetType) {
	case 0:
	case 1:
	case 2:
		return g_GadgetDefs[gadgetID];
	default:
		return g_GadgetDefs[gadgetID];
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", GetGadgetLevelDef);

GAME_SECTION(HasGadget) u8 HasGadget(GadgetBox *box, s32 rootID)
{
	clampIndex(rootID);
	if (rootID < 0) rootID = 0;
	u64 value = (u8)box->gadgets[rootID].level;
	value ^= 0x80;
	return value >> 7;
}

GAME_SECTION(IsGadgetUpgraded) bool IsGadgetUpgraded(GadgetBox *box, s32 rootID)
{
	return GetGadgetLevel(box, rootID) > 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", FUN_00548df8);

GAME_SECTION(RemoveGadget) void RemoveGadget(GadgetBox *box, s32 rootID)
{
	if (rootID && HasGadget(box, rootID)) {
		if (GadgetBox::GetGadgetDef(rootID, 0).isWeapon && GetGadgetAmmo(box, rootID) > 0) SetGadgetAmmo(box, rootID, 0);
		SetGadgetXP(box, rootID, 0);
		SetGadgetLevel(box, rootID, -1);
	}
}

GAME_SECTION(StripGadgets) void StripGadgets(GadgetBox *box, bool stripMods, bool repool)
{
	StripMods(box, repool);
	for (s32 rootID = 1; rootID < 20; ++rootID) RemoveGadget(box, rootID);
}

JUNK_ASM(func_00549030, "\taddiu $29, $29, 0xe0\n\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", GB_QueueUpgradeMsg);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", UpgradeGadget);

GAME_SECTION(UpgradeGadget___dupe2) void UpgradeGadget(GadgetBox *box, s32 rootID)
{
	UpgradeGadget(box, rootID, 0, 0, 0, true);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", MPUpgradeGadget);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", BangelizeWeapons);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", GB_QueueGiveModMsg);

GAME_SECTION(GetModBasicDefDirectly) ModBasicDef & GadgetBox::GetModBasicDefDirectly(int modID)
{
	return g_Mod_Basic_Defs[modID];
}

GAME_SECTION(GetModPostFXDefDirectly) modPostFXDef_t &GetModPostFXDefDirectly(s32 id)
{
	return g_Mod_PostFX_Defs[id];
}

GAME_SECTION(GetModWeaponDefDirectly) modWeaponDef_t &GetModWeaponDefDirectly(s32 id)
{
	return g_Mod_Weapon_Defs[id];
}

JUNK_ASM(func_00549B30, "\taddiu $29, $29, 0x10\n\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", HasMod);

GAME_SECTION(NumPoolMod) s32 NumPoolMod(GadgetBox *box, modBasicType_e modID)
{
	if ((u32)(modID - 1) >= 8) return 0;
	return box->modBasic[modID - 1];
}

GAME_SECTION(NumPoolMod___dupe2) s32 NumPoolMod(GadgetBox *box, modPostFXType_e modID)
{
	if ((u32)(modID - 1) >= 8) return 0;
	return (box->modPostFX & g_PostFXFlags[modID]) != 0;
}

GAME_SECTION(NumPoolMod___dupe3) s32 NumPoolMod(GadgetBox *box, modWeaponType_e modID)
{
	if ((u32)(modID - 1) >= 6) return 0;
	s32 rootID = (u8)GetModWeaponDefDirectly(modID).rootID;
	for (s32 i = 0; i < 2; ++i) {
		if ((u8)box->gadgets[rootID].modWeapon[i].ID == modID) return 1;
	}
	return 0;
}

GAME_SECTION(NumModTotal) s32 NumModTotal(GadgetBox *box, s32 modID)
{
	s32 count = NumPoolMod(box, (modBasicType_e)modID);
	for (s32 rootID = 2; rootID < 20; ++rootID) {
		if (GadgetIsModSupported(rootID, modID)) count += NumModActive(box, rootID, modID);
	}
	return count;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", AddPoolMod);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", AddPoolMod___dupe2);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", AddPoolMod___dupe3);

GAME_SECTION(RemovePoolMod) bool RemovePoolMod(GadgetBox *box, modBasicType_e modID)
{
	if ((u32)(modID - 1) >= 8 || !NumPoolMod(box, (modBasicType_e)modID)) return false;
	--box->modBasic[modID - 1];
	return true;
}

JUNK_ASM(func_0054A030, "\taddiu $29, $29, 0x20\n\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", RemovePoolMod___dupe2);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", GadgetIsModSupported);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", GadgetIsModSupported___dupe2);

JUNK_ASM(func_0054A260, "\taddiu $29, $29, 0x40\n\tnop\n");

GAME_SECTION(GetDefaultBasicMod) s32 GadgetBox::GetDefaultBasicMod(int rootID, int level)
{
	return g_BasicModUpgChart[rootID][level];
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", ActivateMod);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", ActivateMod___dupe2);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", ActivateMod___dupe3);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", FUN_0054a4a0);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", FUN_0054a580);

GAME_SECTION(DeactivatePostFXMod) bool DeactivatePostFXMod(GadgetBox *box, s32 rootID, bool repool)
{
	s32 modID = GetActivePostFXMod(box, rootID);
	if ((u32)(modID - 1) >= 8) return false;
	*(u8 *)&box->gadgets[rootID].modActivePostFX.ID = 0;
	if (repool) AddPoolMod(box, (modPostFXType_e)modID, -1, 0);
	return true;
}

GAME_SECTION(DeactivateWeaponMod) bool DeactivateWeaponMod(GadgetBox *box, s32 rootID, bool repool)
{
	s32 modID = GetActiveWeaponMod(box, rootID);
	if ((u32)(modID - 1) >= 6) return false;
	*(u8 *)&box->gadgets[rootID].modActiveWeapon.ID = 0;
	if (repool) AddPoolMod(box, (modWeaponType_e)modID, -1, 0);
	return true;
}

GAME_SECTION(StripMods) bool StripMods(GadgetBox *box, bool repool)
{
	for (s32 rootID = 1; rootID < 20; ++rootID) {
		DeactivateBasicMods(box, rootID, repool);
		DeactivatePostFXMod(box, rootID, repool);
		DeactivateWeaponMod(box, rootID, repool);
	}
	return true;
}

GAME_SECTION(NumModActive) s32 NumModActive(GadgetBox *box, s32 rootID, s32 modID)
{
	if ((u32)(modID - 1) >= 8) return 0;
	s32 count = 0;
	for (s32 i = 0; i < 10; ++i) {
		if ((u8)box->gadgets[rootID].modActiveBasic[i].ID == modID) ++count;
	}
	return count;
}

GAME_SECTION(GetActivePostFXMod) s32 GetActivePostFXMod(GadgetBox *box, s32 rootID)
{
	clampIndex(rootID);
	if (rootID < 0) rootID = 0;
	return (u8)box->gadgets[rootID].modActivePostFX.ID;
}

GAME_SECTION(GetActiveWeaponMod) s32 GetActiveWeaponMod(GadgetBox *box, s32 rootID)
{
	GetActivePostFXMod(box, rootID);
	return (u8)box->gadgets[rootID].modActiveWeapon.ID;
}

GAME_SECTION(GrindRailAttach) void GrindRailAttach(GadgetBox *box, moby *gun, moby *rail)
{
	M8439_GrindRailAttach(gun, rail);
}

GAME_SECTION(GrindRailDetach) void GrindRailDetach(GadgetBox *box, moby *rail)
{
	M8439_GrindRailDetach(rail);
}

GAME_SECTION(GrindRailIsAttached) bool GrindRailIsAttached(GadgetBox *box, moby *gun)
{
	return M8439_IsAttached(gun);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GadgetBox", Init___dupe38);
