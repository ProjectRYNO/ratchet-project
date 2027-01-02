#include "common.h"
#include "game_section.h"
#include "menucallbacks.h"

#include "../controls/ctllist.h"
#include "projectgui/imagebuffer.h"
#include "../../guber/Hero.h"
#include "../../guber/Gadget.h"
#include "../../wad.h"
#include "../../gameglobals.h"
#include "../../guber/GadgetBox.h"

#include "menuweapon.h"

extern weaponMenuPlayer_t players[] __asm__("D_30B7F8");
// Panel contains just its HANDLE_ID on EE. Naming the handles directly
// keeps SN from caching panel addresses across widget calls.
extern HANDLE_ID screen __asm__("MenuWeapon_Screen");
#define WEAPON_SCREEN_PANEL ((Panel *)&screen)
extern HANDLE_ID edit __asm__("MenuWeapon_Edit");
#define WEAPON_EDIT_PANEL ((Panel *)&edit)
extern const weaponMenuIcon_t weapons[] __asm__("D_3D2180");
extern const weaponMenuItem_t buttons[] __asm__("D_3D2340");
extern const weaponMenuItem_t alphas[] __asm__("D_3D2248");
extern const weaponMenuItem_t omegas[] __asm__("D_3D2298");
extern const weaponMenuItem_t pool[] __asm__("D_3D22E0");
extern const int poolLabels[] __asm__("D_3D2320");
extern wadinfo g_wad __asm__("D_001C2040");

extern const char ammoFormat[] __asm__("D_21F9A8");
extern const char numberFormat[] __asm__("D_21F9B0");
extern const char poolMax[] __asm__("D_21F9B8");
extern const weaponMenuItem_t screenAlphas[] __asm__("D_3D21F8");
extern const int shadowItems[] __asm__("D_3D2168");
extern char keyText[] __asm__("D_30B6F8");
extern const char alphaFormat[] __asm__("D_21F9C0");
extern const char keyFormat[] __asm__("D_21F9D0");

extern "C" {
	extern u16 HelpDataMessages[];
	extern int *gNumLocalHeroes GAME_GP_DATA;
	u32 GuiMain_GetPlayerColor(int, int);
	void Help_QueueMenuMessage(int, int);
	int GuiMain_GetMenuCommand(int);
	bool GuiMain_EquipGadget(int, int);
	int FUN_004983e0();
	void func_004C4490();
	void MenuWeapon_SystemCancel();
	bool ActivateMod(GadgetBox *, int, int);
	bool DeactivateBasicMod(GadgetBox *, int, int, int);
	int GetGadgetLevel(GadgetBox *, int);
	modPostFXDef_t *GetModPostFXDefDirectly(int);
	char *msg_string(int);
	int sprintf(char *, const char *, ...);
	void FUN_004c21a0();
	void MenuWeapon_UpdateWeaponInfo();
	void MenuWeapon_UpdatePlate();
	void MenuWeapon_UpdateEditPos();
	void MenuWeapon_UpdatePoolMods();
	void MenuWeapon_UpdateAlphaMods();
	void MenuWeapon_UpdateOmegaMods();
	void MenuWeapon_UpdateKeyText();
	void FUN_004c4208();
	void MenuWeapon_HandleAlphaInput();
	void MenuWeapon_HandleOmegaInput();

	void FastMemSet(void *, int, int);
	void Help_KillMenuMessage();
	void GuiSupport_DetachCursor(int, int, int, bool);
	void GuiSupport_SetCursorTarget___dupe2(int, int, int, bool);
	void GuiSupport_ActivateCursor(int, int, bool);
	void GuiSupport_DeactivateCursor(int, int);
	void GuiSupport_ShowCursor(int, int);
	void GuiSupport_HideCursor(int, int);
	void PIB_DropImage(DataSourceImageBuffer *);
	DataSourceImageBuffer *PIB_GetImage(fileblock *, int);
	void GuiMenu_StartNextScreen(int);
	int GuiMain_GetSlotWeapon(int);
	u32 GuiMain_GetGadgetColor(int, int);
	u32 GuiMain_GetTeamColor(int, int);
	Hero *GB_GetLocalHeroFromSlot(int);
	bool HasGadget(GadgetBox *, int);
	int NumModActive(GadgetBox *, int, int);
	int NumModTotal(GadgetBox *, int);
	int GetActivePostFXMod(GadgetBox *, int);
	bool HasMod(GadgetBox *, int);
	bool GadgetIsModSupported(int, int);
	bool GadgetIsModSupported___dupe2(int, int);
	void ActivateMod___dupe2(GadgetBox *, int, int);
	void DeactivatePostFXMod(GadgetBox *, int, int);
	bool GuiMain_ChangeSelection(int &, int, bool, void (*)(), void (*)(), bool (*)(int));
	void MenuWeapon_ClearWidgets();
	void MenuWeapon_UpdateAlphaList();
	void MenuWeapon_SelectPool();
	bool MenuWeapon_ValidPool(int);
	void FUN_004c41f8();
	u32 MenuWeapon_GetOmegaColor(int);
	u32 GuiMain_GetOmegaColor(int);
	void MenuWeapon_SelectOmega();
	bool MenuWeapon_StartEditAlpha();
	GuiState &GetMenuHelplogState3(int);
	float SlideDelt(float &, float, float, float);
	int NumPoolMod(GadgetBox *, int);
	int GetGadgetAmmo(GadgetBox *, int);
	int GetGadgetMaxAmmo(GadgetBox *, int);
	int GetGadgetPower(GadgetBox *, int);
	float GetGadgetLevelProgress(GadgetBox *, int);
	char *GuiMain_GetGadgetVersionName(int, int, bool, bool, bool);
	void GuiMain_FillTarget(int, int, float, float, bool);
	void GuiSupport_SetCursorTarget(int, int, float, float, float, float, bool);
}

extern "C" GAME_SECTION(Deinit___dupe18) void Deinit___dupe18(GuiState &)
{
	Help_KillMenuMessage();
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	data.update = 0;
	GuiSupport_DetachCursor(player, 0, screen, false);
	GuiSupport_DetachCursor(player, 1, screen, false);
	GuiSupport_DetachCursor(player, 2, edit, false);
	GuiSupport_DetachCursor(player, 3, edit, false);
	MenuWeapon_ClearWidgets();
	if (data.plate) {
		PIB_DropImage(data.plate);
		data.plate = 0;
	}
	if (data.header) {
		PIB_DropImage(data.header);
		data.header = 0;
	}
	if (data.footer) {
		PIB_DropImage(data.footer);
		data.footer = 0;
	}
	GuiMenu_StartNextScreen(player);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004C1FA0,
	"\tdaddu $2, $6, $0\n"
	"\tnop\n");

extern "C" GAME_SECTION(Update___dupe79) void Update___dupe79(GuiState &state)
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	switch (data.state) {
	case 0:
		data.state = 1;
		break;
	case 1:
		FUN_004c4208();
		break;
	case 2:
		MenuWeapon_HandleAlphaInput();
		break;
	case 3:
		MenuWeapon_HandleOmegaInput();
		break;
	case 4:
		ExitState(&state);
		break;
	}
	if (data.state == 1) {
		if (!data.button) {
			GuiSupport_HideCursor(player, 2);
			GuiSupport_DeactivateCursor(player, 1);
			GuiSupport_ActivateCursor(player, 0, true);
		} else {
			GuiSupport_HideCursor(player, 2);
			GuiSupport_DeactivateCursor(player, 0);
			GuiSupport_ActivateCursor(player, 1, true);
		}
	} else {
		GuiSupport_DeactivateCursor(player, 0);
		GuiSupport_DeactivateCursor(player, 1);
	}
	if (data.update & 0x1)
		FUN_004c21a0();
	if (data.update & 0x2)
		MenuWeapon_UpdateWeaponInfo();
	if (data.update & 0x10)
		MenuWeapon_UpdateAlphaMods();
	if (data.update & 0x40)
		MenuWeapon_UpdateOmegaMods();
	if (data.update & 0x20)
		MenuWeapon_UpdatePoolMods();
	if (data.update & 0x4)
		MenuWeapon_UpdatePlate();
	if (data.update & 0x8)
		MenuWeapon_UpdateEditPos();
	if (data.update & 0x80)
		MenuWeapon_UpdateKeyText();
}

extern "C" GAME_SECTION(FUN_004c21a0) void FUN_004c21a0()
{
	weaponMenuPlayer_t &data = players[GetCurrentCanvas()];
	data.update |= 0x76;
	data.update &= ~1;
}

extern "C" GAME_SECTION(MenuWeapon_UpdateWeaponInfo) void MenuWeapon_UpdateWeaponInfo()
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	int gadget = GuiMain_GetSlotWeapon(data.weapon);
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	sprintf(data.ammo, ammoFormat, GetGadgetAmmo(hero->pGadgetBox, gadget), GetGadgetMaxAmmo(hero->pGadgetBox, gadget));
	sprintf(data.level, numberFormat, GetGadgetLevel(hero->pGadgetBox, gadget) + 1);
	if (gadget == 8) {
		SetText(Panel_Element(WEAPON_SCREEN_PANEL, 72), msg_string(0x34b2));
		sprintf(data.damage, numberFormat, GetGadgetPower(hero->pGadgetBox, gadget));
	} else {
		SetText(Panel_Element(WEAPON_SCREEN_PANEL, 72), msg_string(0x239f));
		sprintf(data.damage, numberFormat, GetGadgetPower(hero->pGadgetBox, gadget));
	}
	SetText(Panel_Element(WEAPON_SCREEN_PANEL, 63), GuiMain_GetGadgetVersionName(player, gadget, true, true, true));
	SetText(Panel_Element(WEAPON_EDIT_PANEL, 83), msg_string(GadgetBox::GetGadgetDef(gadget, 0).description));
	u32 left = GuiMain_GetTeamColor(1, 2);
	u32 right = GuiMain_GetTeamColor(1, 0);
	SetVertexColors(Panel_Element(WEAPON_SCREEN_PANEL, 69), left, right, left, right);
	GuiMain_FillTarget(Panel_Element(WEAPON_SCREEN_PANEL, 67), Panel_Element(WEAPON_SCREEN_PANEL, 69), GetGadgetLevelProgress(hero->pGadgetBox, gadget), 0.004f, false);
	data.update &= ~2;
}

extern "C" GAME_SECTION(MenuWeapon_UpdatePlate) void MenuWeapon_UpdatePlate()
{
	int player = GetCurrentCanvas();
	GB_GetLocalHeroFromSlot(player);
	weaponMenuPlayer_t &data = players[player];
	GadgetDef &def = GadgetBox::GetGadgetDef(GuiMain_GetSlotWeapon(data.weapon), 0);
	fileblock *plate = &g_wad.hud.weapon_plates_large[def.plateID];
	if (data.plate) {
		PIB_DropImage(data.plate);
		data.plate = 0;
	}
	data.plate = PIB_GetImage(plate, -1);
	SetRectangleDataSource(Panel_Element(WEAPON_SCREEN_PANEL, 29), *data.plate);
	data.update &= ~4;
}

extern "C" GAME_SECTION(MenuWeapon_UpdateEditPos) void MenuWeapon_UpdateEditPos()
{
	weaponMenuPlayer_t &data = players[GetCurrentCanvas()];
	if (SlideDelt(data.editPos, data.button * -0.22596154f, 0.2f, 0.01f))
		SetPosition(edit, 0.5f, data.editPos + 0.5f);
	else
		data.update &= ~8;
}

extern "C" GAME_SECTION(MenuWeapon_UpdateAlphaList) void MenuWeapon_UpdateAlphaList()
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	int gadget = GuiMain_GetSlotWeapon(data.weapon);
	int count = 0;
	for (int mod = 1; mod <= 8; ++mod) {
		int active = NumModActive(hero->pGadgetBox, gadget, mod);
		for (; active > 0; --active)
			data.alphas[count++] = mod;
	}
	while (count <= (GetGadgetLevel(hero->pGadgetBox, gadget) <? 9))
		data.alphas[count++] = 0;
	while (count < 10)
		data.alphas[count++] = -1;
	data.update |= 0x10;
}

extern "C" GAME_SECTION(MenuWeapon_UpdatePoolMods) void MenuWeapon_UpdatePoolMods()
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	int gadget = GuiMain_GetSlotWeapon(data.weapon);
	for (int i = 0; i < 8; ++i) {
		int total = NumModTotal(hero->pGadgetBox, i + 1);
		int count = NumPoolMod(hero->pGadgetBox, i + 1);
		if (total > 0) {
			if (GadgetIsModSupported(gadget, i + 1)) {
				if (data.state == 2 && data.pool == i) {
					SetColor(Panel_Element(WEAPON_EDIT_PANEL, pool[i].icon), 0x80d0d0d0);
					SetColor(Panel_Element(WEAPON_EDIT_PANEL, poolLabels[i]), 0x80d0d0d0);
				} else {
					SetColor(Panel_Element(WEAPON_EDIT_PANEL, pool[i].icon), 0x80808080);
					SetColor(Panel_Element(WEAPON_EDIT_PANEL, poolLabels[i]), 0x80808080);
				}
			} else {
				SetColor(Panel_Element(WEAPON_EDIT_PANEL, pool[i].icon), 0x80404040);
				SetColor(Panel_Element(WEAPON_EDIT_PANEL, poolLabels[i]), 0x80404040);
			}
			if (count >= 100)
				sprintf(data.poolText[i], poolMax);
			else
				sprintf(data.poolText[i], numberFormat, count);
		}
	}
	data.update &= ~0x20;
}

extern "C" GAME_SECTION(MenuWeapon_UpdateAlphaMods) void MenuWeapon_UpdateAlphaMods()
{
	weaponMenuPlayer_t &data = players[GetCurrentCanvas()];
	for (int i = 0; i < 10; ++i) {
		int mod = data.alphas[i];
		SetVisibility(Panel_Element(WEAPON_SCREEN_PANEL, screenAlphas[i].icon), data.alphas[i] != 0);
		SetVisibility(Panel_Element(WEAPON_EDIT_PANEL, alphas[i].icon), data.alphas[i] != 0);
		if (mod <= 0) {
			SetTexture(Panel_Element(WEAPON_SCREEN_PANEL, screenAlphas[i].icon), 0x754b);
			SetColor(Panel_Element(WEAPON_SCREEN_PANEL, screenAlphas[i].icon), 0x80404040);
			SetTexture(Panel_Element(WEAPON_EDIT_PANEL, alphas[i].icon), 0x754b);
			SetColor(Panel_Element(WEAPON_EDIT_PANEL, alphas[i].icon), 0x80404040);
		} else {
			SetTexture(Panel_Element(WEAPON_SCREEN_PANEL, screenAlphas[i].icon), GadgetBox::GetModBasicDefDirectly(mod).icon);
			SetTexture(Panel_Element(WEAPON_EDIT_PANEL, alphas[i].icon), GadgetBox::GetModBasicDefDirectly(mod).icon);
			SetColor(Panel_Element(WEAPON_SCREEN_PANEL, screenAlphas[i].icon), 0x80808080);
			if (data.state == 2 && data.pool == mod - 1)
				SetColor(Panel_Element(WEAPON_EDIT_PANEL, alphas[i].icon), 0x80d0d0d0);
			else
				SetColor(Panel_Element(WEAPON_EDIT_PANEL, alphas[i].icon), 0x80808080);
		}
	}
	data.update &= ~0x10;
}

extern "C" GAME_SECTION(MenuWeapon_UpdateOmegaMods) void MenuWeapon_UpdateOmegaMods()
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	int gadget = GuiMain_GetSlotWeapon(data.weapon);
	for (int i = 0; i < 9; ++i)
		SetColor(Panel_Element(WEAPON_EDIT_PANEL, omegas[i].icon), MenuWeapon_GetOmegaColor(i));
	int mod = GetActivePostFXMod(hero->pGadgetBox, gadget);
	if (mod) {
		u32 color = GuiMain_GetOmegaColor(mod);
		SetVisibility(Panel_Element(WEAPON_SCREEN_PANEL, weapons[data.weapon].mod), true);
		SetColor(Panel_Element(WEAPON_SCREEN_PANEL, weapons[data.weapon].mod), color);
		SetVisibility(Panel_Element(WEAPON_SCREEN_PANEL, 88), true);
		SetTexture(Panel_Element(WEAPON_SCREEN_PANEL, 88), GetModPostFXDefDirectly(mod)->icon);
		SetColor(Panel_Element(WEAPON_SCREEN_PANEL, 88), color);
	} else {
		SetVisibility(Panel_Element(WEAPON_SCREEN_PANEL, weapons[data.weapon].mod), false);
		SetVisibility(Panel_Element(WEAPON_SCREEN_PANEL, 88), false);
	}
	data.update &= ~0x40;
}

extern "C" GAME_SECTION(MenuWeapon_UpdateKeyText) void MenuWeapon_UpdateKeyText()
{
	weaponMenuPlayer_t &data = players[GetCurrentCanvas()];
	SetText(Panel_Element(WEAPON_SCREEN_PANEL, 65), keyText);
	if (data.state == 2)
		sprintf(keyText, alphaFormat, msg_string(0x30d1), msg_string(0x30d2), msg_string(0x2350));
	else
		sprintf(keyText, keyFormat, msg_string(0x234f), msg_string(0x2350));
}

extern "C" GAME_SECTION(MenuWeapon_GetWeaponColor) u32 MenuWeapon_GetWeaponColor(int slot, bool)
{
	return GuiMain_GetGadgetColor(GetCurrentCanvas(), GuiMain_GetSlotWeapon(slot));
}

extern "C" GAME_SECTION(MenuWeapon_ValidWeapon) bool MenuWeapon_ValidWeapon(int slot)
{
	Hero *hero = GB_GetLocalHeroFromSlot(GetCurrentCanvas());
	return HasGadget(hero->pGadgetBox, GuiMain_GetSlotWeapon(slot));
}

extern "C" GAME_SECTION(MenuWeapon_DeselectWeapon) void MenuWeapon_DeselectWeapon()
{
	int index = players[GetCurrentCanvas()].weapon;
	SetColor(Panel_Element(WEAPON_SCREEN_PANEL, weapons[index].icon), MenuWeapon_GetWeaponColor(index, false));
}

extern "C" GAME_SECTION(MenuWeapon_SelectWeapon) void MenuWeapon_SelectWeapon()
{
	int index = players[GetCurrentCanvas()].weapon;
	SetColor(Panel_Element(WEAPON_SCREEN_PANEL, weapons[index].icon), MenuWeapon_GetWeaponColor(index, true));
	GuiSupport_SetCursorTarget___dupe2(GetCurrentCanvas(), 0, Panel_Element(WEAPON_SCREEN_PANEL, weapons[index].target), false);
}

extern "C" GAME_SECTION(FUN_004c30b8) void FUN_004c30b8(bool prev)
{
	weaponMenuPlayer_t &data = players[GetCurrentCanvas()];
	if (GuiMain_ChangeSelection(data.weapon, 10, prev, MenuWeapon_DeselectWeapon, MenuWeapon_SelectWeapon, MenuWeapon_ValidWeapon)) {
		GuiMain_PlaySound(15);
		MenuWeapon_UpdateAlphaList();
		data.update |= 1;
	}
}

extern "C" GAME_SECTION(MenuWeapon_DeselectButton) void MenuWeapon_DeselectButton()
{
	int index = players[GetCurrentCanvas()].button;
	SetColor(Panel_Element(WEAPON_SCREEN_PANEL, buttons[index].icon), 0x80808080);
}

extern "C" GAME_SECTION(MenuWeapon_SelectButton) void MenuWeapon_SelectButton()
{
	int index = players[GetCurrentCanvas()].button;
	SetColor(Panel_Element(WEAPON_SCREEN_PANEL, buttons[index].icon), 0x80d0d0d0);
	GuiSupport_SetCursorTarget___dupe2(GetCurrentCanvas(), 1, Panel_Element(WEAPON_SCREEN_PANEL, buttons[index].target), false);
}

extern "C" GAME_SECTION(MenuWeapon_ChangeButton) void MenuWeapon_ChangeButton(bool prev)
{
	weaponMenuPlayer_t &data = players[GetCurrentCanvas()];
	if (GuiMain_ChangeSelection(data.button, 3, prev, MenuWeapon_DeselectButton, MenuWeapon_SelectButton, 0)) {
		GuiMain_PlaySound(0);
		ResetTextAreaScroll(Panel_Element(WEAPON_EDIT_PANEL, 83));
		ResetTextAreaScroll(Panel_Element(WEAPON_EDIT_PANEL, 80));
		ResetTextAreaScroll(Panel_Element(WEAPON_EDIT_PANEL, 81));
		data.update |= 8;
	}
}

extern "C" GAME_SECTION(MenuWeapon_ValidPool) bool MenuWeapon_ValidPool(int index)
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	int gadget = GuiMain_GetSlotWeapon(data.weapon);
	register u8 valid __asm__("$2") = (data.inPool || NumModActive(hero->pGadgetBox, gadget, index + 1)) &&
		NumModTotal(hero->pGadgetBox, index + 1) && GadgetIsModSupported(gadget, index + 1);
	return valid;
}

extern "C" GAME_SECTION(MenuWeapon_DeselectPool) void MenuWeapon_DeselectPool()
{
	weaponMenuPlayer_t &data = players[GetCurrentCanvas()];
	SetColor(Panel_Element(WEAPON_EDIT_PANEL, pool[data.pool].icon), 0x80808080);
	SetColor(Panel_Element(WEAPON_EDIT_PANEL, poolLabels[data.pool]), 0x80808080);
	for (int i = 0; i < 10; ++i) {
		if (data.alphas[i] == data.pool + 1)
			SetColor(Panel_Element(WEAPON_EDIT_PANEL, alphas[i].icon), 0x80808080);
	}
}

extern "C" GAME_SECTION(MenuWeapon_SelectPool) void MenuWeapon_SelectPool()
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	int first = 10;
	int last = -1;
	SetColor(Panel_Element(WEAPON_EDIT_PANEL, pool[data.pool].icon), 0x80d0d0d0);
	SetColor(Panel_Element(WEAPON_EDIT_PANEL, poolLabels[data.pool]), 0x80d0d0d0);
	GuiSupport_SetCursorTarget___dupe2(player, 3, Panel_Element(WEAPON_EDIT_PANEL, pool[data.pool].target), false);
	GuiSupport_ShowCursor(player, 3);
	for (int i = 0; i < 10; ++i) {
		if (data.alphas[i] == data.pool + 1) {
			SetColor(Panel_Element(WEAPON_EDIT_PANEL, alphas[i].icon), 0x80d0d0d0);
			if (i < first)
				first = i;
			if (i > last)
				last = i;
		}
	}
	if (first <= last) {
		float x, y, x2, w, h;
		GetPosition(Panel_Element(WEAPON_EDIT_PANEL, alphas[first].icon), x, y);
		GetPosition(Panel_Element(WEAPON_EDIT_PANEL, alphas[last].icon), x2, y);
		GetScale(Panel_Element(WEAPON_EDIT_PANEL, alphas[first].icon), w, h);
		w += x2 - x;
		x = (x2 + x) * 0.5f;
		w += 0.01171875f;
		h += 0.014423077f;
		GuiSupport_SetCursorTarget(player, 2, x, y, w, h, false);
		GuiSupport_ShowCursor(player, 2);
	} else {
		GuiSupport_HideCursor(player, 2);
	}
	SetText(Panel_Element(WEAPON_EDIT_PANEL, 80), msg_string(GadgetBox::GetModBasicDefDirectly(data.pool + 1).description));
}

extern "C" GAME_SECTION(MenuWeapon_ChangePool) void MenuWeapon_ChangePool(bool prev)
{
	weaponMenuPlayer_t &data = players[GetCurrentCanvas()];
	if (GuiMain_ChangeSelection(data.pool, 8, prev, MenuWeapon_DeselectPool, MenuWeapon_SelectPool, MenuWeapon_ValidPool))
		GuiMain_PlaySound(21);
	else
		GuiMain_PlaySound(4);
}

extern "C" GAME_SECTION(MenuWeapon_GetOmegaColor) u32 MenuWeapon_GetOmegaColor(int mod)
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	int gadget = GuiMain_GetSlotWeapon(data.weapon);
	if (GetActivePostFXMod(hero->pGadgetBox, gadget) == mod)
		return GuiMain_GetTeamColor(4, 3);
	if (!mod || (HasMod(hero->pGadgetBox, mod) && GadgetIsModSupported___dupe2(gadget, mod)))
		return 0x80808080;
	return 0x80404040;
}

extern "C" GAME_SECTION(MenuWeapon_ValidOmega) bool MenuWeapon_ValidOmega(int mod)
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	int gadget = GuiMain_GetSlotWeapon(data.weapon);
	bool valid = false;
	if (!mod || (HasMod(hero->pGadgetBox, mod) && GadgetIsModSupported___dupe2(gadget, mod)))
		valid = true;
	return valid;
}

extern "C" GAME_SECTION(MenuWeapon_DeselectOmega) void MenuWeapon_DeselectOmega()
{
	weaponMenuPlayer_t &data = players[GetCurrentCanvas()];
	SetColor(Panel_Element(WEAPON_EDIT_PANEL, omegas[data.omega].icon), MenuWeapon_GetOmegaColor(data.omega));
}

extern "C" GAME_SECTION(MenuWeapon_SelectOmega) void MenuWeapon_SelectOmega()
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	GuiSupport_SetCursorTarget___dupe2(player, 2, Panel_Element(WEAPON_EDIT_PANEL, omegas[data.omega].target), false);
	SetColor(Panel_Element(WEAPON_EDIT_PANEL, omegas[data.omega].icon), 0x80d0d0d0);
	if (data.omega > 0)
		SetText(Panel_Element(WEAPON_EDIT_PANEL, 81), msg_string(GetModPostFXDefDirectly(data.omega)->description));
	else
		SetText(Panel_Element(WEAPON_EDIT_PANEL, 81), msg_string(0x34b6));
}

extern "C" GAME_SECTION(MenuWeapon_ChangeOmega) void MenuWeapon_ChangeOmega(bool prev)
{
	weaponMenuPlayer_t &data = players[GetCurrentCanvas()];
	GuiMain_ChangeSelection(data.omega, 9, prev, MenuWeapon_DeselectOmega, MenuWeapon_SelectOmega, MenuWeapon_ValidOmega);
	GuiMain_PlaySound(21);
}

extern "C" GAME_SECTION(MenuWeapon_EquipOmega) void MenuWeapon_EquipOmega()
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	int gadget = GuiMain_GetSlotWeapon(data.weapon);
	if (GetActivePostFXMod(hero->pGadgetBox, gadget) != data.omega) {
		if (data.omega)
			ActivateMod___dupe2(hero->pGadgetBox, gadget, data.omega);
		else
			DeactivatePostFXMod(hero->pGadgetBox, gadget, 1);
		GuiMain_PlaySound(22);
		data.update |= 0x40;
	}
}

extern "C" GAME_SECTION(MenuWeapon_StartEditOmega) void MenuWeapon_StartEditOmega()
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	int gadget = GuiMain_GetSlotWeapon(data.weapon);
	data.omega = GetActivePostFXMod(hero->pGadgetBox, gadget);
	GuiMain_PlaySound(19);
	MenuWeapon_SelectOmega();
	GuiSupport_ActivateCursor(player, 2, true);
	GuiSupport_ShowCursor(player, 2);
	data.state = 3;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004C3CD8,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

extern "C" GAME_SECTION(MenuWeapon_StartEditAlpha) bool MenuWeapon_StartEditAlpha()
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	int gadget = GuiMain_GetSlotWeapon(data.weapon);
	bool found = false;
	data.pool = -1;
	data.inPool = true;
	for (int i = 0; i < 8; ++i) {
		if (NumModTotal(hero->pGadgetBox, i + 1) > 0 && GadgetIsModSupported(gadget, i + 1)) {
			data.pool = i;
			break;
		}
	}
	if (data.pool >= 0) {
		data.state = 2;
		found = true;
	}
	if (found) {
		GuiMain_PlaySound(19);
		if (data.inPool) {
			GuiSupport_ActivateCursor(player, 3, true);
			GuiSupport_DeactivateCursor(player, 2);
		} else {
			GuiSupport_ActivateCursor(player, 2, true);
			GuiSupport_DeactivateCursor(player, 3);
		}
		MenuWeapon_SelectPool();
	} else {
		GuiMain_PlaySound(4);
	}
	return found;
}

extern "C" GAME_SECTION(MenuWeapon_StartEdit) void MenuWeapon_StartEdit()
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	switch (data.button) {
	case 1:
		MenuWeapon_StartEditOmega();
		break;
	case 2:
		MenuWeapon_StartEditAlpha();
		break;
	}
	if (data.state != 1) {
		data.update |= 0x80;
		GuiSupport_DeactivateCursor(player, 0);
		GuiSupport_DeactivateCursor(player, 1);
	}
}

extern "C" GAME_SECTION(MenuWeapon_StopEdit) void MenuWeapon_StopEdit()
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	GuiSupport_ActivateCursor(player, 0, true);
	GuiSupport_ActivateCursor(player, 1, true);
	GuiSupport_HideCursor(player, 2);
	GuiSupport_HideCursor(player, 3);
	switch (data.button) {
	case 1:
		MenuWeapon_DeselectOmega();
		SetText(Panel_Element(WEAPON_EDIT_PANEL, 81), msg_string(0x304f));
		break;
	case 2:
		MenuWeapon_DeselectPool();
		SetText(Panel_Element(WEAPON_EDIT_PANEL, 80), msg_string(0x304e));
		break;
	}
	GuiMain_PlaySound(8);
	data.state = 1;
	data.update |= 0x80;
}

extern "C" GAME_SECTION(MenuWeapon_AddAlpha) void MenuWeapon_AddAlpha()
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	int gadget = GuiMain_GetSlotWeapon(data.weapon);
	bool added = false;
	if (ActivateMod(hero->pGadgetBox, gadget, data.pool + 1)) {
		added = true;
		MenuWeapon_UpdateAlphaList();
	}
	if (added) {
		GuiMain_PlaySound(20);
		MenuWeapon_SelectPool();
		data.update |= 0x32;
	} else {
		GuiMain_PlaySound(4);
	}
}

extern "C" GAME_SECTION(MenuWeapon_RemoveAlpha) void MenuWeapon_RemoveAlpha()
{
	int player = GetCurrentCanvas();
	weaponMenuPlayer_t &data = players[player];
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	int gadget = GuiMain_GetSlotWeapon(data.weapon);
	int pool = data.pool;
	if (DeactivateBasicMod(hero->pGadgetBox, gadget, pool + 1, 1)) {
		MenuWeapon_UpdateAlphaList();
		if (!data.inPool) {
			if (data.alphas[0] <= 0) {
				data.inPool = true;
				GuiSupport_ActivateCursor(player, 3, true);
				GuiSupport_DeactivateCursor(player, 2);
			} else if (NumModActive(hero->pGadgetBox, gadget, pool + 1) <= 0) {
				pool = data.alphas[0] - 1;
			}
		}
		MenuWeapon_DeselectPool();
		data.pool = pool;
		MenuWeapon_SelectPool();
		GuiMain_PlaySound(20);
		data.update |= 0x32;
	}
}

extern "C" GAME_SECTION(FUN_004c41f8) void FUN_004c41f8()
{
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004C4200,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

extern "C" GAME_SECTION(FUN_004c4208) void FUN_004c4208()
{
	if (HelpDataMessages[0x4e0c / 2]) {
		Help_QueueMenuMessage(0x2fad, 0x682);
		Help_QueueMenuMessage(0x2fae, 0x683);
	} else {
		Help_QueueMenuMessage(0x2fa3, 0x678);
		Help_QueueMenuMessage(0x2fa4, 0x679);
		Help_QueueMenuMessage(0x2fa5, 0x67a);
		Help_QueueMenuMessage(0x2fa6, 0x67b);
		Help_QueueMenuMessage(0x2fa7, 0x67c);
	}
	weaponMenuPlayer_t &data = players[GetCurrentCanvas()];
	switch (GuiMain_GetMenuCommand(6)) {
	case 1:
		if (!data.button) {
			int player = FUN_004983e0();
			if (GuiMain_EquipGadget(player, GuiMain_GetSlotWeapon(data.weapon))) {
				float x, y, unused;
				GetBoundingRectangle(Panel_Element(WEAPON_SCREEN_PANEL, weapons[data.weapon].icon), x, y, unused, unused);
				SetPosition(Panel_Element(WEAPON_SCREEN_PANEL, 220 + player), x, y);
				SetVisibility(Panel_Element(WEAPON_SCREEN_PANEL, 220 + player), true);
				for (int i = 0; i < 10; ++i)
					SetColor(Panel_Element(WEAPON_SCREEN_PANEL, weapons[i].icon), MenuWeapon_GetWeaponColor(i, i == data.weapon));
				GuiMain_PlaySound(33);
			} else {
				GuiMain_PlaySound(4);
			}
		} else {
			MenuWeapon_StartEdit();
		}
		break;
	case 2:
		func_004C4490();
		break;
	case 5:
		MenuWeapon_ChangeButton(true);
		break;
	case 6:
		MenuWeapon_ChangeButton(false);
		break;
	case 7:
		if (data.button)
			GuiMain_PlaySound(4);
		else
			FUN_004c30b8(true);
		break;
	case 8:
		if (data.button)
			MenuWeapon_StartEdit();
		else
			FUN_004c30b8(false);
		break;
	case 9:
	case 10:
		FUN_004c30b8(true);
		break;
	case 11:
	case 12:
		FUN_004c30b8(false);
		break;
	case 13:
		MenuWeapon_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(func_004C4490) void func_004C4490()
{
	GuiMenu_PopScreen(GetCurrentCanvas());
}

extern "C" GAME_SECTION(MenuWeapon_SystemCancel) void MenuWeapon_SystemCancel()
{
	GuiMain_SetMainMenuSoundFlag();
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuWeapon_HandleAlphaInput) void MenuWeapon_HandleAlphaInput()
{
	if (HelpDataMessages[0x4e0c / 2]) {
		Help_QueueMenuMessage(0x2faf, 0x684);
		Help_QueueMenuMessage(0x2fb0, 0x685);
		Help_QueueMenuMessage(0x2fb1, 0x686);
	}
	weaponMenuPlayer_t &data = players[GetCurrentCanvas()];
	int first = 0;
	int last = 7;
	switch (GuiMain_GetMenuCommand(6)) {
	case 13:
		MenuWeapon_SystemCancel();
		break;
	case 1:
		MenuWeapon_AddAlpha();
		break;
	case 3:
		MenuWeapon_RemoveAlpha();
		break;
	case 4:
		FUN_004c41f8();
		break;
	case 7:
		while (first < 8 && !MenuWeapon_ValidPool(first))
			++first;
		if (first < data.pool)
			MenuWeapon_ChangePool(true);
		else
			MenuWeapon_StopEdit();
		break;
	case 2:
		MenuWeapon_StopEdit();
		break;
	case 8:
		while (last >= 0 && !MenuWeapon_ValidPool(last))
			--last;
		if (last > data.pool)
			MenuWeapon_ChangePool(false);
		else
			GuiMain_PlaySound(4);
		break;
	case 9:
	case 10:
		FUN_004c30b8(true);
		MenuWeapon_StartEditAlpha();
		break;
	case 11:
	case 12:
		FUN_004c30b8(false);
		MenuWeapon_StartEditAlpha();
		break;
	}
}

extern "C" GAME_SECTION(MenuWeapon_HandleOmegaInput) void MenuWeapon_HandleOmegaInput()
{
	if (HelpDataMessages[0x4dc4 / 2]) {
		Help_QueueMenuMessage(0x2fa8, 0x67d);
		Help_QueueMenuMessage(0x2fa9, 0x67e);
		Help_QueueMenuMessage(0x2faa, 0x67f);
		Help_QueueMenuMessage(0x2966, 0x2dd);
	}
	weaponMenuPlayer_t &data = players[GetCurrentCanvas()];
	int first = 0;
	int last = 9;
	switch (GuiMain_GetMenuCommand(6)) {
	case 13:
		MenuWeapon_SystemCancel();
		break;
	case 1:
		MenuWeapon_EquipOmega();
		MenuWeapon_StopEdit();
		break;
	case 2:
		MenuWeapon_StopEdit();
		break;
	case 7:
		while (first < 9 && !MenuWeapon_ValidOmega(first))
			++first;
		if (first < data.omega)
			MenuWeapon_ChangeOmega(true);
		else
			MenuWeapon_StopEdit();
		break;
	case 8:
		while (last >= 0 && !MenuWeapon_ValidOmega(last))
			--last;
		if (last > data.omega)
			MenuWeapon_ChangeOmega(false);
		else
			GuiMain_PlaySound(4);
		break;
	case 9:
	case 10:
		FUN_004c30b8(true);
		MenuWeapon_StartEditOmega();
		break;
	case 11:
	case 12:
		FUN_004c30b8(false);
		MenuWeapon_StartEditOmega();
		break;
	}
}

extern "C" GAME_SECTION(MenuWeapon_CreateWidgets) void MenuWeapon_CreateWidgets()
{
	weaponMenuPlayer_t &data = players[GetCurrentCanvas()];
	Panel_Create(WEAPON_SCREEN_PANEL, 31, -1);
	SetCanvasLayer(15, screen);
	CreateFrameContainer(Panel_Element(WEAPON_SCREEN_PANEL, -1));
	HANDLE_ID frame = screen;
	AddFrameToContainer(frame, Panel_Element(WEAPON_SCREEN_PANEL, -1));
	GuiMain_FillTarget(Panel_Element(WEAPON_SCREEN_PANEL, 76), Panel_Element(WEAPON_SCREEN_PANEL, -1), 1.0f, 0.0f, false);
	SetFrameContainerControlFlags(Panel_Element(WEAPON_SCREEN_PANEL, -1), 1, true);
	Panel_Create(WEAPON_EDIT_PANEL, 32, -1);
	AddFrameToContainer(Panel_Element(WEAPON_SCREEN_PANEL, -1), edit);
	SetText(Panel_Element(WEAPON_SCREEN_PANEL, 60), msg_string(0x3050));
	SetText(Panel_Element(WEAPON_SCREEN_PANEL, 61), msg_string(0x3051));
	SetText(Panel_Element(WEAPON_SCREEN_PANEL, 62), msg_string(0x3052));
	GameSettings &settings = bootSettings;
	if (*(const u8 *)&settings.Language == 2) {
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 74), 0.87f, 0.87f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 72), 0.87f, 0.87f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 71), 0.87f, 0.87f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 66), 0.87f, 0.87f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 75), 0.87f, 0.87f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 73), 0.87f, 0.87f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 70), 0.87f, 0.87f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 60), 1.0f, 1.0f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 61), 1.0f, 1.0f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 62), 1.0f, 1.0f);
		SetScale(Panel_Element(WEAPON_EDIT_PANEL, 79), 0.98f, 0.98f);
	}
	if (*(const u8 *)&settings.Language == 3) {
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 74), 0.95f, 0.95f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 72), 0.95f, 0.95f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 71), 0.95f, 0.95f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 66), 0.95f, 0.95f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 75), 0.95f, 0.95f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 73), 0.95f, 0.95f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 70), 0.95f, 0.95f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 60), 1.0f, 1.0f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 61), 1.0f, 1.0f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 62), 1.0f, 1.0f);
	}
	if (*(const u8 *)&settings.Language == 4) {
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 74), 0.95f, 0.95f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 72), 0.95f, 0.95f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 71), 0.95f, 0.95f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 66), 0.95f, 0.95f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 75), 0.95f, 0.95f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 73), 0.95f, 0.95f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 70), 0.95f, 0.95f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 60), 1.0f, 1.0f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 61), 1.0f, 1.0f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 62), 1.0f, 1.0f);
		SetScale(Panel_Element(WEAPON_EDIT_PANEL, 79), 0.88f, 0.88f);
	}
	if (*(const u8 *)&settings.Language == 5) {
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 74), 0.9f, 0.9f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 72), 0.9f, 0.9f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 71), 0.9f, 0.9f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 66), 0.9f, 0.9f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 75), 0.9f, 0.9f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 73), 0.9f, 0.9f);
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, 70), 0.9f, 0.9f);
		SetScale(Panel_Element(WEAPON_EDIT_PANEL, 79), 0.85f, 0.85f);
	}
	for (int i = 0; i < *gNumLocalHeroes; ++i) {
		int id = 220 + i;
		Create_WidgetRectangle(Panel_Element(WEAPON_SCREEN_PANEL, id));
		SetScale(Panel_Element(WEAPON_SCREEN_PANEL, id), 0.04f, 0.0533332f);
		SetColor(Panel_Element(WEAPON_SCREEN_PANEL, id), GuiMain_GetPlayerColor(i, 0));
		SetTexture(Panel_Element(WEAPON_SCREEN_PANEL, id), 0x7581);
		frame = screen;
		AddFrameToContainer(frame, Panel_Element(WEAPON_SCREEN_PANEL, id));
	}
	SetText(Panel_Element(WEAPON_EDIT_PANEL, 79), msg_string(0x3053));
	SetText(Panel_Element(WEAPON_SCREEN_PANEL, 72), msg_string(0x239f));
	SetText(Panel_Element(WEAPON_SCREEN_PANEL, 74), msg_string(0x239e));
	SetText(Panel_Element(WEAPON_SCREEN_PANEL, 71), msg_string(0x3054));
	SetText(Panel_Element(WEAPON_SCREEN_PANEL, 66), msg_string(0x3055));
	SetText(Panel_Element(WEAPON_SCREEN_PANEL, 64), msg_string(0x239c));
	SetText(Panel_Element(WEAPON_SCREEN_PANEL, 75), data.ammo);
	SetText(Panel_Element(WEAPON_SCREEN_PANEL, 73), data.damage);
	SetText(Panel_Element(WEAPON_SCREEN_PANEL, 70), data.level);
	SetTextAreaAutoScrollControl(Panel_Element(WEAPON_EDIT_PANEL, 83), true, true, true, false, false, false, false, 0);
	SetDropShadow(Panel_Element(WEAPON_EDIT_PANEL, 83), true);
	SetTextAreaScrollSpeeds(Panel_Element(WEAPON_EDIT_PANEL, 83), 0.00031f, 180, 10);
	SetText(Panel_Element(WEAPON_EDIT_PANEL, 81), msg_string(0x304f));
	SetTextAreaAutoScrollControl(Panel_Element(WEAPON_EDIT_PANEL, 81), true, true, true, false, false, false, false, 0);
	SetDropShadow(Panel_Element(WEAPON_EDIT_PANEL, 81), true);
	SetTextAreaScrollSpeeds(Panel_Element(WEAPON_EDIT_PANEL, 81), 0.00031f, 180, 10);
	SetText(Panel_Element(WEAPON_EDIT_PANEL, 80), msg_string(0x304e));
	SetTextAreaAutoScrollControl(Panel_Element(WEAPON_EDIT_PANEL, 80), true, true, true, false, false, true, false, 0);
	SetWidgetTextAreaControlFlags(Panel_Element(WEAPON_EDIT_PANEL, 80), 0x400, true);
	SetWidgetTextAreaAlignment(Panel_Element(WEAPON_EDIT_PANEL, 80), (eX_WINDOWTEXT_ALIGNMENT)0, (eY_WINDOWTEXT_ALIGNMENT)1);
	SetDropShadow(Panel_Element(WEAPON_EDIT_PANEL, 80), true);
	SetTextAreaScrollSpeeds(Panel_Element(WEAPON_EDIT_PANEL, 80), 0.001f, 180, 20);
	for (int i = 0; i < 10; ++i) {
		SetDropShadow(Panel_Element(WEAPON_SCREEN_PANEL, weapons[i].icon), true);
		SetColor(Panel_Element(WEAPON_SCREEN_PANEL, weapons[i].icon), MenuWeapon_GetWeaponColor(i, false));
	}
	for (int i = 0; i < 10; ++i) {
		SetDropShadow(Panel_Element(WEAPON_SCREEN_PANEL, screenAlphas[i].icon), true);
		SetDropShadow(Panel_Element(WEAPON_EDIT_PANEL, alphas[i].icon), true);
	}
	for (int i = 0; i < 8; ++i) {
		SetText(Panel_Element(WEAPON_EDIT_PANEL, poolLabels[i]), data.poolText[i]);
		SetDropShadow(Panel_Element(WEAPON_EDIT_PANEL, pool[i].icon), true);
		SetDropShadow(Panel_Element(WEAPON_EDIT_PANEL, omegas[i + 1].icon), true);
	}
	for (int i = 0; i < 6; ++i)
		SetDropShadow(Panel_Element(WEAPON_EDIT_PANEL, shadowItems[i]), true);
}

extern "C" GAME_SECTION(MenuWeapon_ClearWidgets) void MenuWeapon_ClearWidgets()
{
	ClearCanvasLayer(15);
}

extern "C" GAME_SECTION(MenuWeapon_Init) void MenuWeapon_Init()
{
	FastMemSet(players, 0, sizeof(players[0]));
}

extern "C" GAME_SECTION(MenuWeapon_Start) void MenuWeapon_Start(int player)
{
	int old = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuHelplogState3(player));
	StartThread___dupe3(GetMenuHelplogState3(player));
	SetCurrentCanvas(old);
	GuiMain_PlaySound(5);
}

extern "C" GAME_SECTION(MenuWeapon_Stop) void MenuWeapon_Stop(int player)
{
	players[player].state = 4;
	GuiMain_PlaySound(6);
}

extern "C" GAME_SECTION(MenuWeapon_SetGadgetLock) void MenuWeapon_SetGadgetLock(int, bool)
{
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004C5660,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddu $2, $2, $5\n"
	"\tnop\n");

#undef WEAPON_SCREEN_PANEL

#undef WEAPON_EDIT_PANEL
