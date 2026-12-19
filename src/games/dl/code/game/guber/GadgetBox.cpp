#include "common.h"
#include "game_section.h"
#include "GadgetBox.h"
#include "../gameglobals.h"
#include "../mobyutil.h"
#include "../hud.h"
#include "../update/moby4244.h"
#include "../network/nw.h"
#include "../pad.h"
bool GadgetIsModSupported(s32, modPostFXType_e) __asm__("GadgetIsModSupported___dupe2");
void AddPoolMod(GadgetBox *, modBasicType_e, s32, s32) __asm__("AddPoolMod");
bool ActivateMod(GadgetBox *, s32, modPostFXType_e) __asm__("ActivateMod___dupe2");
bool ActivateMod(GadgetBox *, modWeaponType_e) __asm__("ActivateMod___dupe3");
extern nwGameOptions_t *g_NW_GameOptions;
bool GadgetHasAmmo(GadgetBox *, s32) __asm__("GadgetHasAmmo");
bool ActivateMod(GadgetBox *, s32, modBasicType_e) __asm__("ActivateMod");
extern s32 GB_iCanvas01[2];
extern char GB_msg01[128];
extern const char GB_upgradeFormat[], GB_modFormat[];
char *msg_string(s32) __asm__("msg_string");
void GUI_PrintPrompt(s32, char *) __asm__("GUI_PrintPrompt");
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strcpy(char *, const char *);
void GB_QueuePrintMsg(char *, s32, s32) __asm__("GB_QueuePrintMsg");
void GB_QueueGiveModMsg(s16, s32, s32) __asm__("GB_QueueGiveModMsg");
void GB_QueueUpgradeMsg(s32, s32, s32, s32) __asm__("GB_QueueUpgradeMsg");
s32 M4265_GetHoloshieldDuration(s32) __asm__("FUN_004332b0");
float GetGadgetRefireRate(s32) __asm__("GetGadgetRefireRate");
extern GadgetMegaLevelInfo g_GadgetMegaLevelInfos[];
s32 GetLevelUpXP(s32, s32) __asm__("GetLevelUpXP");
float GetGadgetLevelProgress(GadgetBox *, s32) __asm__("GetGadgetLevelProgress");
bool AddGadgetXP(GadgetBox *, s32, s32) __asm__("AddGadgetXP");
bool DeactivateBasicMod(GadgetBox *, s32, modBasicType_e, bool) __asm__("DeactivateBasicMod");
void MakeAvailable(GadgetBox *, s32, s32, s32, s32) __asm__("MakeAvailable");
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
u64 HasGadget(GadgetBox *box, s32 rootID) __asm__("HasGadget");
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
extern tNW_Info g_nwInfo;
extern u32 kInvalidUID;
extern u32 gadgetMessageIds[] __asm__("D_002120F8");
s32 NetSendApplicationMessage(u8, HDME, s32, u32, s32, const void *) __asm__("NetSendApplicationMessage");
bool QueueGadgetEvent(GadgetBox *, u8, PAD *, bool, s32, u8, s16, u8, MobyInstance *, tNW_GadgetEventMessage *)
	__asm__("QueueGadgetEvent___dupe2");
extern s32 g_AmmoModChart[];
s32 NumModActive(GadgetBox *, s32, s32) __asm__("NumModActive");
s16 GetGadgetMaxAmmo(GadgetBox *, s32) __asm__("GetGadgetMaxAmmo");
struct tNW_Player;
bool GadgetBox_ShouldDebrisGadgetsBail(bool, tNW_Player *, GadgetEvent *) __asm__("GadgetBox_ShouldDebrisGadgetsBail");

s32 IsGameInChallengeMode() __asm__("IsGameInChallengeMode");
void SetGadgetLevel(GadgetBox *, s32, s32) __asm__("SetGadgetLevel");
bool GadgetIsModSupported(s32, s32) __asm__("GadgetIsModSupported");
bool DeactivateBasicMods(GadgetBox *, s32, bool) __asm__("DeactivateBasicMods");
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

GAME_SECTION(IsGadgetQuickSelectable) bool IsGadgetQuickSelectable(s32 rootID)
{
	bool ok = false;
	if (rootID == 1) return false;
	s32 type = GadgetBox::GetGadgetDef(rootID, 0).type;
	if (!type) return true;
	return ok;
}

extern char GB_msg02[128];
extern s32 GB_msgTimer01, GB_msgTimer02;
extern s32 firstTimer[1] __asm__("GB_msgTimer01");
extern s32 secondTimer[1] __asm__("GB_msgTimer02");

GAME_SECTION(GB_QueuePrintMsg) void GB_QueuePrintMsg(char *msg, s32 canvas, s32 time)
{
	char *source = msg;
	if (!source || time <= 0 || canvas < 0)
		return;

	char *dest = GB_msg01;
	s32 *timer = &GB_msgTimer01;
	s32 *index = GB_iCanvas01;
	s32 remaining = firstTimer[0];
	if (remaining > 0 && secondTimer[0] > 0)
		return;
	if (firstTimer[0] > 0) {
		timer = &GB_msgTimer02;
		dest = GB_msg02;
		index = &GB_iCanvas01[1];
	}
	*timer = time;
	*index = canvas;
	strcpy(dest, source);
}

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

GAME_SECTION(SetGadgetLevel) void SetGadgetLevel(GadgetBox *box, s32 rootID, s32 level)
{
	IsGameInChallengeMode();
	if (level == -1) {
		SetGadgetXP(box, rootID, 0);
		box->gadgets[rootID].level = level;
		return;
	}

	s32 maxLevel = FindMaxGadgetLevel(rootID);
	if (maxLevel < level)
		level = maxLevel;
	if (GetGadgetLevel(box, rootID) != level) {
		if (level > 0)
			SetGadgetXP(box, rootID, GetLevelUpXP(rootID, level - 1));
		else
			SetGadgetXP(box, rootID, 0);
	}
	box->gadgets[rootID].level = level;
}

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

GAME_SECTION(GadgetHasAmmo) bool GadgetHasAmmo(GadgetBox *box, s32 rootID)
{
	if (!GadgetBox::GetGadgetDef(rootID, 0).maxAmmo) return true;
	return GetGadgetAmmo(box, rootID) > 0 || (g_gameType == 1 && g_NW_GameOptions->gameFlags[0x20]);
}

GAME_SECTION(GadgetAmmoAdd) s32 GadgetAmmoAdd(GadgetBox *box, s32 rootID, s32 ammo)
{
	s32 maxAmmo = GetGadgetMaxAmmo(box, rootID);
	if (!maxAmmo) return 0;
	s32 currentAmmo = GetGadgetAmmo(box, rootID);
	s32 newAmmo = currentAmmo + ammo;
	if (newAmmo > maxAmmo) newAmmo = maxAmmo;
	SetGadgetAmmo(box, rootID, newAmmo);
	s32 left = currentAmmo - maxAmmo;
	if (left > 0) SetGadgetAmmo(box, rootID, maxAmmo);
	else left = 0;
	return left;
}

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

GAME_SECTION(GetLevelUpXP) s32 GetLevelUpXP(s32 rootID, s32 level)
{
	GadgetLevelDef def = GetGadgetLevelDef(rootID, level <? 8);
	s32 xp = def.levelUpExperience;
	if (IsGameInChallengeMode() && level >= 9) {
		s32 n = level - 8;
		s32 sum = n * (n + 1) / 2;
		// Retail loads the increment as a float despite the prototype's integer field.
		float delta = *(float *)&g_GadgetMegaLevelInfos[rootID].levelUpExperience;
		s32 base = g_GadgetMegaLevelInfos[rootID].levelUpExperienceBase;
		xp += base * n + (s32)(delta * sum);
	}
	return xp;
}

GAME_SECTION(AddGadgetXP) bool AddGadgetXP(GadgetBox *box, s32 rootID, s32 iXP)
{
	clampIndex(rootID);
	if (rootID < 0) rootID = 0;
	if (GetGadgetLevel(box, rootID) < 0 || !GadgetBox::GetGadgetDef(rootID, 0).isWeapon) return false;
	s32 curLevel = GetGadgetLevel(box, rootID);
	if (curLevel == 98 || curLevel == 9) return false;
	s32 iNewXP = GetGadgetXP(box, rootID) + iXP;
	SetGadgetXP(box, rootID, iNewXP);
	return iNewXP >= GetLevelUpXP(rootID, curLevel);
}

GAME_SECTION(GetGadgetLevelProgress) float GetGadgetLevelProgress(GadgetBox *box, s32 rootID)
{
	if (!rootID) return 0.0f;
	clampIndex(rootID);
	if (rootID < 0) rootID = 0;
	if (!GadgetBox::GetGadgetDef(rootID, 0).isWeapon) return 0.0f;
	s32 curLevel = GetGadgetLevel(box, rootID);
	s32 prevLevel = GetGadgetPrevLevel(box, rootID);
	if (curLevel == FindMaxGadgetLevel(rootID) || curLevel == 9) return 1.0f;
	s32 iLower = curLevel == 0 ? 0 : GetLevelUpXP(rootID, prevLevel);
	s32 iUpper = GetLevelUpXP(rootID, curLevel) - iLower;
	s32 iCurXP = GetGadgetXP(box, rootID) - iLower;
	return (float)iCurXP / (float)iUpper;
}

GAME_SECTION(GetGadgetDamageDirectly) float GetGadgetDamageDirectly(s32 rootID, s32 level, s32 gDamageType, s32 multiplier)
{
	if (g_gameType == 1) {
		if (!gDamageType) gDamageType = 2;
		else if (gDamageType == 1) gDamageType = 3;
	}
	float fDamage = GetGadgetLevelDef(rootID, level).gadgetDamage[gDamageType] * multiplier;
	if (IsGameInChallengeMode() && level >= 10) {
		fDamage += (level - 9) * g_GadgetMegaLevelInfos[rootID].damageIncrement;
	}
	return fDamage;
}

GAME_SECTION(GetGadgetDamage) float GetGadgetDamage(GadgetBox *box, s32 rootID, s32 damageType, s32 multiplier)
{
	return GetGadgetDamageDirectly(rootID, GetGadgetLevel(box, rootID), damageType, multiplier);
}

GAME_SECTION(GetGadgetPowerDirectly) s32 GetGadgetPowerDirectly(s32 rootID, s32 level)
{
	if (rootID == 8) return M4265_GetHoloshieldDuration(level);
	return (s32)(GetGadgetDamageDirectly(rootID, level, 0, 1) * 10.0f);
}

GAME_SECTION(GetGadgetPower) s32 GetGadgetPower(GadgetBox *box, s32 rootID)
{
	return GetGadgetPowerDirectly(rootID, GetGadgetLevel(box, rootID));
}

JUNK_ASM(func_00548548, "\tlw $2, 0xa38($3)\n\tnop\n");

GAME_SECTION(GetGadgetRefireRate) float GetGadgetRefireRate(s32 rootID)
{
	float shotsPerSec = GadgetBox::GetGadgetDef(rootID, 0).shotsPerSec1;
	if (g_gameType == 1) {
		switch (rootID) {
		case 9: shotsPerSec = GadgetBox::GetGadgetDef(7, 0).shotsPerSec1; break;
		case 3: shotsPerSec = 1.5f; break;
		case 2: shotsPerSec = 8.5f; break;
		}
	}
	return 1.0f / shotsPerSec;
}

// SN GCC computes incoming stack offsets using the preceding function's register precision.
// Keep the leaf GetGadgetSpeed adjacent to QueueGadgetEvent. The first attribute is skipped.
#define GADGET_EVENT_PRECISION \
	__attribute__((register_precision($16, 128), register_precision($16, 128), register_precision($17, 128), \
		register_precision($18, 128), register_precision($19, 128), register_precision($20, 128), \
		register_precision($21, 128), register_precision($22, 128)))

GADGET_EVENT_PRECISION
GAME_SECTION(GetGadgetSpeed) float GetGadgetSpeed(s32 rootID)
{
	return GadgetBox::GetGadgetDef(rootID, 0).metersPerSec1 * (1.0f / 60.0f);
}

static inline s32 duplicateEventIndex(GadgetBox *box, GadgetEvent *event)
{
	register s32 i __asm__("$6") = 0;
	register s32 result __asm__("$2");
	register s32 unusedType __asm__("$8") = 255;
	GadgetBox *cursor = box;
	for (; i < 32; ++i) {
		if (cursor->gadgetEventSlots[0].cGadgetType != unusedType &&
			cursor->gadgetEventSlots[0].iActiveTime > 0 &&
			cursor->gadgetEventSlots[0].cPlayerIndex == event->cPlayerIndex &&
			((volatile GadgetBox *)cursor)->gadgetEventSlots[0].gadgetID == event->gadgetID &&
			cursor->gadgetEventSlots[0].gadgetEventType == event->gadgetEventType) {
			result = i;
			goto matched;
		}
		cursor = (GadgetBox *)((u8 *)cursor + sizeof(GadgetEvent));
	}
	result = 0;
matched:
	return result;
}

GADGET_EVENT_PRECISION
GAME_SECTION(QueueGadgetEvent___dupe2) bool QueueGadgetEvent(GadgetBox *box, u8 cGadgetEventType, PAD *pPad,
	bool bIsLocal, s32 iActiveTime, u8 cPlayerIndex, s16 rootID, u8 cGadgetType, MobyInstance *pGadgetMoby,
	tNW_GadgetEventMessage *netMsg)
{
	GadgetEvent newGadgetEvent;
	if (box->cNumGadgetEvents >= 32) goto fail;
	if (iActiveTime == -1)
		iActiveTime = g_nwInfo.NetFrameTime + (s32)(pPad->lagFrames * 16.666666f);
	newGadgetEvent.iActiveTime = iActiveTime;
	newGadgetEvent.gadgetID = rootID;
	newGadgetEvent.cGadgetType = cGadgetType;
	newGadgetEvent.gadgetEventType = cGadgetEventType;
	newGadgetEvent.cPlayerIndex = cPlayerIndex;
	newGadgetEvent.pNextGadgetEvent = 0;
	if (g_gameType != 1) {
		s32 index = duplicateEventIndex(box, &newGadgetEvent);
		if (index) return false;
	}

	for (s32 i = 0; i < 32; ++i) {
		if (box->gadgetEventSlots[i].cGadgetType != 255) continue;
		GadgetEvent *pNewGadgetEvent = &box->gadgetEventSlots[i];
		s32 activeTime = ((volatile GadgetEvent *)&newGadgetEvent)->iActiveTime;
		register u8 gadgetID __asm__("$3") = newGadgetEvent.gadgetID;
		register u8 playerIndex __asm__("$2") = ((volatile GadgetEvent *)&newGadgetEvent)->cPlayerIndex;
		u8 type = newGadgetEvent.cGadgetType;
		u8 eventType = newGadgetEvent.gadgetEventType;
		((volatile GadgetEvent *)pNewGadgetEvent)->gadgetID = gadgetID;
		((volatile GadgetEvent *)pNewGadgetEvent)->cPlayerIndex = playerIndex;
		pNewGadgetEvent->cGadgetType = type;
		pNewGadgetEvent->iActiveTime = activeTime;
		pNewGadgetEvent->gadgetEventType = eventType;
		pNewGadgetEvent->pNextGadgetEvent = 0;
		if (bIsLocal) {
			tNW_GadgetEventMessage gadgetEventMessage;
			s32 code = gadgetID;
			register u32 target __asm__("$3") = kInvalidUID;
			gadgetEventMessage.activeTime = activeTime;
			gadgetEventMessage.targetUID = target;
			gadgetEventMessage.gadgetId = code;
			gadgetEventMessage.gadgetEventType = eventType;
			gadgetEventMessage.playerIndex = cPlayerIndex;
			gadgetEventMessage.extraData = GetGadgetLevel(box, pNewGadgetEvent->gadgetID);
			GadgetDef gadgetDef = GadgetBox::GetGadgetDef(pNewGadgetEvent->gadgetID, 0);
			if (gadgetDef.gadgetTargetFunc && pGadgetMoby && gadgetDef.mobyClass == pGadgetMoby->oClass) {
				((void (*)(MobyInstance *, tNW_GadgetEventMessage *))gadgetDef.gadgetTargetFunc)(
					pGadgetMoby, &gadgetEventMessage);
				pNewGadgetEvent->iActiveTime = gadgetEventMessage.activeTime;
			}
			pNewGadgetEvent->gadgetEventMsg = gadgetEventMessage;
			if (pNewGadgetEvent->iActiveTime != -1) {
				if (!g_nwInfo.onlyLocalPlayers)
					NetSendApplicationMessage((u8)g_nwInfo.m_RussiaHouseTransportFlagHack, g_nwInfo.MyConnectionIndex,
						-1, gadgetMessageIds[14], sizeof(gadgetEventMessage), &gadgetEventMessage);
			} else {
				pNewGadgetEvent->iActiveTime = g_nwInfo.NetFrameTime;
				pNewGadgetEvent->gadgetEventMsg.activeTime = g_nwInfo.NetFrameTime;
			}
		} else if (netMsg) {
			pNewGadgetEvent->gadgetEventMsg = *netMsg;
		}

		GadgetEvent *pGadgetTail = box->pNextGadgetEvent;
		while (pGadgetTail && pGadgetTail->pNextGadgetEvent &&
			pGadgetTail->pNextGadgetEvent->iActiveTime < pNewGadgetEvent->iActiveTime)
			pGadgetTail = pGadgetTail->pNextGadgetEvent;
		if (!pGadgetTail) {
			box->pNextGadgetEvent = pNewGadgetEvent;
			pNewGadgetEvent->pNextGadgetEvent = 0;
		} else {
			pNewGadgetEvent->pNextGadgetEvent = pGadgetTail->pNextGadgetEvent;
			pGadgetTail->pNextGadgetEvent = pNewGadgetEvent;
		}
		++box->cNumGadgetEvents;
		return true;
	}
fail:
	return false;
}
#undef GADGET_EVENT_PRECISION

GAME_SECTION(GadgetBox_ShouldDebrisGadgetsBail) bool GadgetBox_ShouldDebrisGadgetsBail(bool isLocal, tNW_Player *player, GadgetEvent *event)
{
	return false;
}

void FastMemCopy(void *, const void *, s32) __asm__("FastMemCopy");
s32 PeekGadgetEvent(GadgetBox *, u8, bool, bool, tNW_Player *, s32, GadgetEvent *) __asm__("PeekGadgetEvent___dupe2");

GAME_SECTION(PeekGadgetEvent___dupe2) s32 PeekGadgetEvent(GadgetBox *box, u8 gadgetType, bool firedOnly,
	bool local, tNW_Player *player, s32 rootID, GadgetEvent *out)
{
	s32 result;
	GadgetEvent *first = box->pNextGadgetEvent;
	s32 type = (u8)gadgetType;
	GadgetEvent *event;
	if (!first)
		goto fail;

	event = first;
	register GadgetEvent *test __asm__("$16");
	while ((test = event)) {
		if (event->cGadgetType == type && (!firedOnly || (event->gadgetEventType & 0xc)))
			break;
		event = event->pNextGadgetEvent;
	}
	if (!event)
		goto fail;
	{
		register s32 active __asm__("$3") = g_nwInfo.NetFrameTime >= event->iActiveTime;
		if (!active)
			return 0;
	}
	if (GadgetBox_ShouldDebrisGadgetsBail(local, player, event))
		return 0;
	if (rootID != event->gadgetID) {
fail:
		result = 0;
		goto exit;
	}
	if (out) {
		FastMemCopy(out, event, sizeof(GadgetEvent));
		out->cGadgetType = type;
	}
	result = event->gadgetEventType;
exit:
	return result;
}

s32 GetGadgetEvent(GadgetBox *, u8, u8, bool, bool, tNW_Player *, s32, GadgetEvent *) __asm__("GetGadgetEvent___dupe2");

static inline void unlinkGadgetEvent(GadgetBox *box, GadgetEvent *prev, GadgetEvent *event)
{
	if (prev)
		prev->pNextGadgetEvent = event->pNextGadgetEvent;
	else
		box->pNextGadgetEvent = event->pNextGadgetEvent;
	--box->cNumGadgetEvents;
	event->cGadgetType = 0xff;
}

GAME_SECTION(GetGadgetEvent___dupe2) s32 GetGadgetEvent(GadgetBox *box, u8 gadgetType, u8 playerIndex,
	bool firedOnly, bool local, tNW_Player *player, s32 rootID, GadgetEvent *out)
{
	s32 result;
	GadgetEvent *first = box->pNextGadgetEvent;
	s32 type = gadgetType;
	s32 index = playerIndex;
	GadgetEvent *event, *prev;
	if (!first)
		goto fail;
	event = first;
	prev = 0;
	register GadgetEvent *test __asm__("$16");
	while ((test = event)) {
		if (event->cGadgetType != type)
			goto advance;
		{
			register s32 id __asm__("$2") = ((volatile GadgetEvent *)event)->gadgetID;
			if (id == rootID) {
				if (!firedOnly || (event->gadgetEventType & 0xc))
					break;
				goto advance;
			}
		}
		if (event->cGadgetType == type && event->gadgetID != rootID &&
			event->iActiveTime < g_nwInfo.NetFrameTime - 150) {
			unlinkGadgetEvent(box, prev, event);
		} else {
advance:
			prev = event;
		}
		event = event->pNextGadgetEvent;
	}
	if (!event)
		goto fail;
	{
		register s32 active __asm__("$3") = g_nwInfo.NetFrameTime >= event->iActiveTime;
		if (!active)
			return 0;
	}
	if (GadgetBox_ShouldDebrisGadgetsBail(local, player, event))
		return 0;
	if (event->cPlayerIndex != index) {
		result = 0;
		goto exit;
	}
	unlinkGadgetEvent(box, prev, event);
	if (event->gadgetEventType == 8) {
		s32 id = event->gadgetID;
		GadgetAmmoSub(box, id, 1);
		if (g_gameType == 1 && !local) {
			u8 level = event->gadgetEventMsg.extraData % 10;
			if (level < 10)
				SetGadgetLevel(box, id, level);
		}
	}
	if (rootID != event->gadgetID) {
fail:
		result = 0;
		goto exit;
	}
	if (out) {
		FastMemCopy(out, event, sizeof(GadgetEvent));
		out->cGadgetType = type;
	}
	result = event->gadgetEventType;
exit:
	return result;
}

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

GAME_SECTION(GetGadgetLevelDef) GadgetLevelDef &GetGadgetLevelDef(s32 rootID, s32 level)
{
	if (level > 9) {
		level = 9;
		return g_GadgetLevelDefs[GetGadgetLevelID(rootID, level)];
	}
	return g_GadgetLevelDefs[GetGadgetLevelID(rootID, level)];
}

GAME_SECTION(HasGadget) u64 HasGadget(GadgetBox *box, s32 rootID)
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

GAME_SECTION(MakeAvailable) void MakeAvailable(GadgetBox *box, s32 rootID, s32 level, s32 giveMaxAmmo, s32 giveMod)
{
	if (HasGadget(box, rootID)) return;
	SetGadgetLevel(box, rootID, level);
	GadgetDef &gadgetDef = GadgetBox::GetGadgetDef(rootID, 0);
	modBasicType_e defaultBasicMod = (modBasicType_e)GadgetBox::GetDefaultBasicMod(rootID, 0);
	if (g_gameType != 1 && !level && !NumModActive(box, rootID, defaultBasicMod)) {
		if (!giveMod && NumPoolMod(box, defaultBasicMod)) ActivateMod(box, rootID, defaultBasicMod);
		else AddPoolMod(box, defaultBasicMod, -1, rootID);
	}
	if (gadgetDef.isWeapon && (!GetGadgetAmmo(box, rootID) || giveMaxAmmo)) {
		SetGadgetAmmo(box, rootID, GetGadgetMaxAmmo(box, rootID));
	}
}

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

GAME_SECTION(GB_QueueUpgradeMsg) void GB_QueueUpgradeMsg(s32 id, s32 canvas, s32 time, s32 level)
{
	char msg[128];
	if (time <= 0 || id <= 0 || canvas < 0 || level < 0) return;
	s32 tag = id == 2 ? 0x25a5 : 0x2557;
	sprintf(msg, GB_upgradeFormat, msg_string(GadgetBox::GetGadgetDef(id, 0).quickSelectTag), msg_string(tag), level + 1);
	GB_QueuePrintMsg(msg, canvas, time);
}

extern s32 g_gameRules;
extern hudGlobals Hud;
extern s32 mf_missionStatus;
s32 pendingScreenMode GAME_GP_DATA = 0;
void SpawnMoby_9454(MobyInstance *, char *) __asm__("SpawnMoby_9454");
void WPN_SetUpgradeGadgetMode(s32, s32) __asm__("WPN_SetUpgradeGadgetMode");
void BangelizeWeapons(MobyInstance *, s32, s32) __asm__("BangelizeWeapons");

GAME_SECTION(UpgradeGadget) void UpgradeGadget(GadgetBox *box, s32 id, MobyInstance *moby,
	char *lock, s32 canvas, bool scene)
{
	s32 current = GetGadgetLevel(box, id);
	s32 next = current + 1;
	if (current == FindMaxGadgetLevel(id))
		return;
	s32 xp = GetLevelUpXP(id, current);
	SetGadgetLevel(box, id, next);
	if (next == 0)
		SetGadgetXP(box, id, 0);
	else if (xp >= 0)
		SetGadgetXP(box, id, GetGadgetXP(box, id) >? xp);

	if (next >= 10 && (next + 1) % 10)
		scene = false;
	if ((g_gameType != 0 || g_gameRules != 1) && scene && id >= 2 && !mf_missionStatus) {
		Hud.noDraw = 1;
		pendingScreenMode = 0;
		WPN_SetUpgradeGadgetMode(id, current);
		Hud.noDraw = 0;
		if (moby) {
			if (id == 2 && moby->oClass == 0x1094 && lock) {
				MobyInstance *other = ((update4244_t *)moby->pVar)->pOtherGun;
				if (other) SpawnMoby_9454(other, lock);
			}
			if (lock) SpawnMoby_9454(moby, lock);
		}
	} else if (moby) {
		if (id == 2 && moby->oClass == 0x1094 && lock) {
			MobyInstance *other = ((update4244_t *)moby->pVar)->pOtherGun;
			if (other) SpawnMoby_9454(other, lock);
		}
		GB_QueueUpgradeMsg(id, canvas, 200, next);
		if (lock) SpawnMoby_9454(moby, lock);
	}

	if (next < 10) {
		modBasicType_e mod = (modBasicType_e)GadgetBox::GetDefaultBasicMod(id, next);
		s32 target = -1;
		if (g_gameType == 0 && g_gameRules == 1)
			target = canvas;
		AddPoolMod(box, mod, target, id);
	}
	s32 limit = (s32)(GetGadgetMaxAmmo(box, id) * 0.34f);
	if (GadgetBox::GetGadgetDef(id, 0).isWeapon)
		SetGadgetAmmo(box, id, limit >? GetGadgetAmmo(box, id));
	if (moby) {
		BangelizeWeapons(moby, id, GetGadgetLevel(box, id));
		if (id == 2 && moby->oClass == 0x1094) {
			update4244_t *gun = (update4244_t *)moby->pVar;
			if (gun->pOtherGun)
				BangelizeWeapons(gun->pOtherGun, id, GetGadgetLevel(box, id));
		}
	}
}

GAME_SECTION(UpgradeGadget___dupe2) void UpgradeGadget(GadgetBox *box, s32 rootID)
{
	UpgradeGadget(box, rootID, 0, 0, 0, true);
}

void MPUpgradeGadget(GadgetBox *, s32, MobyInstance *) __asm__("MPUpgradeGadget");

GAME_SECTION(MPUpgradeGadget) void MPUpgradeGadget(GadgetBox *box, s32 id, MobyInstance *moby)
{
	if (GetGadgetLevel(box, id) > 0)
		return;
	GadgetDef current = GadgetBox::GetGadgetDef(id, 0);
	SetGadgetLevel(box, id, 1);
	GadgetDef upgraded = GadgetBox::GetGadgetDef(id, 0);
	switch (id) {
	case 1: break;
	case 2:
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_SPEED, -1, id);
		AddPoolMod(box, MOD_BSC_SPEED, -1, id);
		break;
	case 3:
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_SPEED, -1, id);
		AddPoolMod(box, MOD_BSC_SPEED, -1, id);
		break;
	case 4:
		AddPoolMod(box, MOD_BSC_AREA, -1, id);
		AddPoolMod(box, MOD_BSC_AREA, -1, id);
		break;
	case 5:
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_SPEED, -1, id);
		AddPoolMod(box, MOD_BSC_SPEED, -1, id);
		AddPoolMod(box, MOD_BSC_SPEED, -1, id);
		break;
	case 6:
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_AREA, -1, id);
		AddPoolMod(box, MOD_BSC_AREA, -1, id);
		break;
	case 7:
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_SPEED, -1, id);
		AddPoolMod(box, MOD_BSC_AREA, -1, id);
		AddPoolMod(box, MOD_BSC_AREA, -1, id);
		break;
	case 15:
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		break;
	case 8:
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		AddPoolMod(box, MOD_BSC_AMMO, -1, id);
		break;
	}
	if (upgraded.isWeapon)
		SetGadgetAmmo(box, id, GetGadgetMaxAmmo(box, id));
	if (moby) {
		BangelizeWeapons(moby, id, GetGadgetLevel(box, id));
		if (id == 2 && moby->oClass == 0x1094) {
			update4244_t *gun = (update4244_t *)moby->pVar;
			if (gun->pOtherGun)
				BangelizeWeapons(gun->pOtherGun, id, GetGadgetLevel(box, id));
		}
	}
}

bool WPN_IsUpgradeMoby(MobyInstance *) __asm__("WPN_IsUpgradeMoby");

GAME_SECTION(BangelizeWeapons) void BangelizeWeapons(MobyInstance *moby, s32 id, s32 level)
{
	GadgetDef *def = &GadgetBox::GetGadgetDef(id, 0);
	s32 maxLevel = 9;
	if (g_gameType == 1)
		maxLevel = 1;
	if (id == 15) {
		if (moby->oClass != 0x2106)
			return;
		if (WPN_IsUpgradeMoby(moby))
			return;
		// dltypes.txt update8454::myBall, also loaded at +0x33c in retail.
		MobyInstance *ball = *(MobyInstance **)((u8 *)moby->pVar + 0x33c);
		if (!ball || ball->state == 0xfe || ball->state == 0xfd || ball->oClass != 0x210b)
			return;
		moby = ball;
	}

	moby->bangles = 0;
	switch (id) {
	case 2:
		if (level < maxLevel) moby->bangles = 0;
		else moby->bangles = 1;
		break;
	case 3:
		if (level < maxLevel) moby->bangles = 3;
		else moby->bangles = 12;
		break;
	case 6:
		if (level < maxLevel) moby->bangles = 0;
		else moby->bangles = 12;
		break;
	case 7:
		if (level < maxLevel) moby->bangles = 4;
		else moby->bangles = 6;
		break;
	case 4:
		if (level < maxLevel) moby->bangles = 3;
		else moby->bangles = 12;
		break;
	case 8:
		if (level < maxLevel) moby->bangles = 1;
		else moby->bangles = 12;
		break;
	case 5:
		if (level < maxLevel) moby->bangles = 1;
		else moby->bangles = 2;
		break;
	case 15:
		if (level >= maxLevel) moby->bangles = 24;
		else if (g_gameType == 1) moby->bangles = 7;
		else moby->bangles = 3;
		break;
	case 9:
		if (moby->oClass == 0x24f2) {
			if (level >= maxLevel) moby->bangles = 1;
			else moby->bangles = 0;
		} else if (moby->oClass == def->ammoClass) {
			if (level >= maxLevel) moby->bangles = 7;
			else moby->bangles = 6;
		}
		break;
	}
}

GAME_SECTION(GB_QueueGiveModMsg) void GB_QueueGiveModMsg(s16 tag, s32 canvas, s32 time)
{
	char msg[128];
	if (time > 0 && tag > 0 && canvas >= 0) {
		sprintf(msg, GB_modFormat, msg_string(0x2558), msg_string(tag));
		GB_QueuePrintMsg(msg, canvas, time);
	}
	GUI_PrintPrompt(GB_iCanvas01[0], GB_msg01);
}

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

GAME_SECTION(HasMod) bool HasMod(GadgetBox *box, s32 modID)
{
	if ((u32)(modID - 1) >= 8) return false;
	if (NumPoolMod(box, (modPostFXType_e)modID)) return true;
	for (s32 i = 1; i < 20; ++i)
		if (GetActivePostFXMod(box, i) == modID) return true;
	return false;
}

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

GAME_SECTION(AddPoolMod) void AddPoolMod(GadgetBox *box, modBasicType_e modID, s32 iCanvasID, s32 activateRootID)
{
	if ((u32)(modID - 1) >= 8) return;
	++box->modBasic[modID - 1];
	if (iCanvasID >= 0) GB_QueueGiveModMsg(GadgetBox::GetModBasicDefDirectly(modID).sModTag, iCanvasID, 200);
	if (activateRootID >= 2) ActivateMod(box, activateRootID, modID);
}

extern s32 Level;
extern u32 TotalPlayTime;
extern HelpDatum HelpDataMessages[];
bool Help_QueueMessage(s16, s16, s16, void *, float, float, float, float) __asm__("Help_QueueMessage");

GAME_SECTION(AddPoolMod___dupe2) void AddPoolMod(GadgetBox *box, modPostFXType_e modID, s32 iCanvasID, s32 activateRootID)
{
	if ((u32)(modID - 1) >= 8)
		return;

	box->modPostFX |= g_PostFXFlags[modID];
	if (((volatile s32 &)g_gameType) != 1 && !HelpDataMessages[0].timesUsed) {
		HelpDatum *data = &HelpDataMessages[0];
		++data->timesUsed;
		if (TotalPlayTime > data->lastTime)
			data->lastTime = TotalPlayTime;
		data->level_die = data->level_die | (1 << ((Level - 1) % 20)) | 0x80000000;
		Help_QueueMessage(0x2578, 0, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
	}
	if (iCanvasID >= 0)
		GB_QueueGiveModMsg(GetModPostFXDefDirectly(modID).sModTag, iCanvasID, 200);
	if (activateRootID >= 2)
		ActivateMod(box, activateRootID, modID);
}

GAME_SECTION(AddPoolMod___dupe3) void AddPoolMod(GadgetBox *box, modWeaponType_e modID, s32 iCanvasID, s32 activateRootID)
{
	if ((u32)(modID - 1) >= 6) return;
	s32 rootID = (u8)GetModWeaponDefDirectly(modID).supportedRootID;
	u8 *cursor = (u8 *)box + rootID * sizeof(GadgetEntry);
	const u32 offset = (u32)&((GadgetBox *)0)->gadgets[0].modWeapon;
	for (s32 i = 0; i < 2; ++i, cursor += sizeof(ModWeaponEntry)) {
		if (!cursor[offset]) {
			cursor[offset] = modID;
			if (iCanvasID >= 0) GB_QueueGiveModMsg(GetModWeaponDefDirectly(modID).sModTag, iCanvasID, 200);
			if (activateRootID >= 2) ActivateMod(box, modID);
			return;
		}
	}
}

GAME_SECTION(RemovePoolMod) bool RemovePoolMod(GadgetBox *box, modBasicType_e modID)
{
	if ((u32)(modID - 1) >= 8 || !NumPoolMod(box, (modBasicType_e)modID)) return false;
	--box->modBasic[modID - 1];
	return true;
}

JUNK_ASM(func_0054A030, "\taddiu $29, $29, 0x20\n\tnop\n");

GAME_SECTION(RemovePoolMod___dupe2) bool RemovePoolMod(GadgetBox *box, modWeaponType_e modID)
{
	if ((u32)(modID - 1) >= 6 || !NumPoolMod(box, modID)) return false;
	s32 rootID = (u8)GetModWeaponDefDirectly(modID).rootID;
	u8 *cursor = (u8 *)box + rootID * sizeof(GadgetEntry);
	const u32 offset = (u32)&((GadgetBox *)0)->gadgets[0].modWeapon;
	for (s32 i = 1; i >= 0; --i, cursor += sizeof(ModWeaponEntry)) {
		if (cursor[offset] == modID) cursor[offset] = 0;
	}
	return true;
}

GAME_SECTION(GadgetIsModSupported) bool GadgetIsModSupported(s32 rootID, s32 modID)
{
	ModBasicDef def = GadgetBox::GetModBasicDefDirectly(modID);
	for (s32 i = 0; i < 10; ++i) {
		if (def.supportedRootID[i] == rootID) return true;
	}
	return false;
}

GAME_SECTION(GadgetIsModSupported___dupe2) bool GadgetIsModSupported(s32 rootID, modPostFXType_e modID)
{
	modPostFXDef_t def = GetModPostFXDefDirectly(modID);
	for (s32 i = 0; i < 10; ++i) {
		if ((u8)def.supportedRootID[i] == rootID) return true;
	}
	return false;
}

JUNK_ASM(func_0054A260, "\taddiu $29, $29, 0x40\n\tnop\n");

GAME_SECTION(GetDefaultBasicMod) s32 GadgetBox::GetDefaultBasicMod(int rootID, int level)
{
	return g_BasicModUpgChart[rootID][level];
}

GAME_SECTION(ActivateMod) bool ActivateMod(GadgetBox *box, s32 rootID, modBasicType_e modID)
{
	if ((u32)(modID - 1) >= 8 || !NumPoolMod(box, modID))
		return false;

	s32 slots = GetGadgetLevel(box, rootID) + 1;
	if (g_gameType == 1)
		slots = 10;

	s32 i = 0;
	if (slots > 0) {
		s32 offset = rootID * sizeof(GadgetEntry);
		u8 *base = (u8 *)box->gadgets[0].modActiveBasic;
		u8 *cursor = (u8 *)(offset + (s32)box);
		ModBasicEntry *mods = (ModBasicEntry *)(offset + (s32)base);
		do {
			if (!(u8)mods->ID) {
				*(u8 *)&((GadgetBox *)cursor)->gadgets[0].modActiveBasic[0].ID = modID;
				RemovePoolMod(box, modID);
				return true;
			}
			++i;
			++mods;
			cursor += sizeof(ModBasicEntry);
		} while (i < slots && i < 10);
	}
	return false;
}

GAME_SECTION(ActivateMod___dupe2) bool ActivateMod(GadgetBox *box, s32 rootID, modPostFXType_e modID)
{
	if ((u32)(modID - 1) >= 8) return false;
	DeactivatePostFXMod(box, rootID, true);
	if (NumPoolMod(box, modID) || !modID) {
		*(u8 *)&box->gadgets[rootID].modActivePostFX.ID = modID;
		return true;
	}
	return false;
}

GAME_SECTION(ActivateMod___dupe3) bool ActivateMod(GadgetBox *box, modWeaponType_e modID)
{
	if ((u32)(modID - 1) >= 6) return false;
	s32 rootID = (u8)GetModWeaponDefDirectly(modID).rootID;
	DeactivateWeaponMod(box, rootID, true);
	if (NumPoolMod(box, modID) || !modID) {
		*(u8 *)&box->gadgets[rootID].modActiveWeapon.ID = modID;
		RemovePoolMod(box, modID);
		return true;
	}
	return false;
}

GAME_SECTION(DeactivateBasicMod) bool DeactivateBasicMod(GadgetBox *box, s32 rootID, modBasicType_e modID, bool repool)
{
	if ((u32)(modID - 1) >= 8) return false;
	u8 *cursor = (u8 *)box + rootID * sizeof(GadgetEntry);
	const u32 offset = (u32)&((GadgetBox *)0)->gadgets[0].modActiveBasic;
	for (s32 i = 0; i < 10; ++i, cursor += sizeof(ModBasicEntry)) {
		if (cursor[offset] == modID) {
			cursor[offset] = 0;
			if (repool) AddPoolMod(box, modID, -1, 0);
			if (modID == 2) {
				s32 maxAmmo = GetGadgetMaxAmmo(box, rootID);
				if (GetGadgetAmmo(box, rootID) > maxAmmo) SetGadgetAmmo(box, rootID, maxAmmo);
			}
			return true;
		}
	}
	return false;
}

GAME_SECTION(DeactivateBasicMods) bool DeactivateBasicMods(GadgetBox *box, s32 rootID, bool repool)
{
	bool changed = false;
	u8 *cursor = (u8 *)box + rootID * sizeof(GadgetEntry);
	const u32 offset = (u32)&((GadgetBox *)0)->gadgets[0].modActiveBasic;
	for (s32 i = 0; i < 10; ++i, cursor += sizeof(ModBasicEntry)) {
		s32 modID = cursor[offset];
		if (modID > 0) {
			cursor[offset] = 0;
			if (repool) AddPoolMod(box, (modBasicType_e)modID, -1, 0);
			changed = true;
		}
	}
	return changed;
}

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

void Init(GadgetBox *) __asm__("Init___dupe38");
void FastMemZero(void *, s32) __asm__("FastMemZero");

GAME_SECTION(Init___dupe38) void Init(GadgetBox *box)
{
	box->cNumGadgetEvents = 0;
	box->modPostFX = 0;
	box->pNextGadgetEvent = 0;
	FastMemZero(box->gadgetEventSlots, sizeof(box->gadgetEventSlots));
	FastMemZero(box->gadgets, sizeof(box->gadgets));
	for (s32 i = 31; i >= 0; --i)
		box->gadgetEventSlots[i].cGadgetType = 0xff;

	register u8 *down __asm__("$2") = box->bButtonDown;
	s16 *up = box->sButtonUpFrames;
	s32 level = -1;
	for (s32 count = 31; count >= 0; --count)
		box->gadgets[count].level = level;

	u8 *buttons = down;
	s16 *frames = up;
	s32 k = 0;
	for (; k < 10; ++k, ++frames) {
		buttons[k] = 0;
		*frames = 0;
	}
	box->initialized = 1;
}
