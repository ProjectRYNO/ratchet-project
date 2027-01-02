#include "common.h"
#include "game_section.h"
#include "menucallbacks.h"

#include "../controls/ctllist.h"
#include "projectgui/imagebuffer.h"
#include "../../gameglobals.h"
#include "../../vendor.h"
#include "../../wad.h"

typedef struct vendorMenu {
	/* 0x0000 */ int state;
	/* 0x0004 */ int flags;
	/* 0x0008 */ int unknown;
	/* 0x000c */ char text[64][16];
	/* 0x040c */ VendorItem items[64];
	/* 0x0d0c */ ctlListItem_t entries[64];
	/* 0x130c */ CtlList list;
	/* 0x1378 */ char boltText[16];
	/* 0x1388 */ int bolts;
	/* 0x138c */ DataSourceImageBuffer *images[5];
	/* 0x13a0 */ u8 botVendor;
	/* 0x13a4 */ int sound;
	/* 0x13a8 */ u8 purchased;
	/* 0x13a9 */ u8 startSound;
	/* 0x13aa */ u8 changeMods;
} vendorMenu_t;

extern vendorMenu_t vendor __asm__("MenuVendor_CommonData");
// Name the sole Panel handle directly so SN reloads its address at each use.
extern HANDLE_ID MenuVendor_Screen __asm__("MenuVendor_Screen");
#define VENDOR_PANEL ((Panel *)&MenuVendor_Screen)
extern _HeroSave HeroSave __asm__("HeroSave");
extern wadinfo g_wad __asm__("D_001C2040");
extern char vendorPrompt[] __asm__("D_30D158");
extern const char promptFormat[] __asm__("D_21FA20");
extern char emptyText[] __asm__("D_21FA18");

extern "C" {
	void GuiSupport_SetCursorTarget(int, int, float, float, float, float, bool);
	void FastMemSet(void *, int, int);
	void MenuVendor_StartMainScreen();
	void MenuVendor_StopMainScreen();
	void MenuVendor_CreateWidgets();
	void MenuVendor_ClearWidgets();
	void MenuVendor_HandleInput();
	void MenuVendor_UpdateItemList();
	void MenuVendor_UpdateItemCB(CtlList *, ctlListItem_t *, int);
	bool MenuVendor_ValidItem(int);
	void MenuVendor_UpdateCurrentItem();
	void MenuVendor_UpdateBolts();
	void sound_KillById(int, void *);
	short sound_CorePlay(u32, u32, void *);
	int sound_Update();
	void GuiSupport_DetachCursor(int, int, int, bool);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	void GuiSupport_SetFrameTarget___dupe2(int, int, int);
	void GuiSupport_ShowFrames(int, int);
	void GuiSupport_ShowCursors(int, int);
	void GuiMenu_StartNextScreen(int);
	void GuiMenu_GoToScreen(int, int);
	void GuiMain_PrintCommaNumber(char *, int, bool);
	int GuiMain_GetMenuCommand(int);
	void PIB_DropImage(DataSourceImageBuffer *);
	DataSourceImageBuffer *PIB_GetImage(fileblock *, int);
	int Vendor_GetAvailableItems(VendorItem *, int, u8, bool);
	bool Vendor_CanPurchaseItem(VendorItem *);
	bool Vendor_PurchaseItem(VendorItem *, int, int);
	void FUN_0049e790(int, char *, void (*)(void *), int, int, bool, float, bool);
	int SlideDelt___dupe2(int &, int, float, int);
	char *msg_string(int);
	int sprintf(char *, const char *, ...);
}

static inline int vendorFocus(CtlList &list)
{
	return list.m_iFocus;
}

static inline int vendorCount(CtlList &list)
{
	return list.m_iCount;
}

static inline ctlListItem_t *vendorEntry(CtlList &list, int index)
{
	if (index < 0)
		index = list.m_iFocus;
	if (index < 0)
		return 0;
	return &list.m_vItems[index];
}

extern "C" {
	void FUN_004c8428(GuiState &);
	void FUN_004c86a0(GuiState &);
	void Update___dupe81(GuiState &);
	extern GuiState menuVendorState __asm__("D_0030D140");
	int menuVendorStateReady __asm__("D_2218D4") GAME_GP_DATA = 0;
}

extern "C" GAME_SECTION(GetMenuVendorState) GuiState &GetMenuVendorState()
{
	if (!menuVendorStateReady) {
		initScreenState(&menuVendorState, FUN_004c8428, FUN_004c86a0, Update___dupe81, 0, 0);
		register int ready __asm__("$3") = 1;
		menuVendorStateReady = ready;
	}
	return menuVendorState;
}

extern "C" GAME_SECTION(MenuVendor_Init) void MenuVendor_Init()
{
	FastMemSet(&vendor, 0, sizeof(vendor));
}

extern "C" GAME_SECTION(MenuVendor_StartWeapon) void MenuVendor_StartWeapon(int)
{
	vendor.botVendor = false;
	vendor.startSound = true;
	vendor.purchased = false;
	MenuVendor_StartMainScreen();
	GuiMain_PlaySound(5);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004C8388,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(MenuVendor_Stop) void MenuVendor_Stop(int)
{
	MenuVendor_StopMainScreen();
	GuiMain_PlaySound(6);
	sound_KillById(30, 0);
}

extern "C" GAME_SECTION(MenuVendor_StartMainScreen) void MenuVendor_StartMainScreen()
{
	int canvas = GetCurrentCanvas();
	SetCurrentCanvas(0);
	ResetState(GetMenuVendorState());
	StartThread___dupe3(GetMenuVendorState());
	SetCurrentCanvas(canvas);
}

extern "C" GAME_SECTION(MenuVendor_StopMainScreen) void MenuVendor_StopMainScreen()
{
	vendor.state = 1;
}

static inline HANDLE_ID vendorHandle(CtlList *list)
{
	return list->m_iHandle;
}

extern "C" GAME_SECTION(FUN_004c8428) void FUN_004c8428(GuiState &)
{
	vendor.state = 0;
	MenuVendor_CreateWidgets();
	SetTexture(Panel_Element(VENDOR_PANEL, 4), 1);
	vendor.list.Create(vendor.entries, 64, MenuVendor_UpdateItemCB, 44, 1);
	vendor.list.SetValidator(MenuVendor_ValidItem);
	vendor.list.SetTarget(Panel_Element(VENDOR_PANEL, 15), false);
	vendor.list.SetShown(true);
	AddFrameToContainer(MenuVendor_Screen, vendorHandle(&vendor.list));
	GuiSupport_SetFrameTarget___dupe2(0, 0, Panel_Element(VENDOR_PANEL, 16));
	GuiSupport_ShowFrames(0, 1);
	HANDLE_ID frame = MenuVendor_Screen;
	GuiSupport_AttachCursor(0, 0, frame, Panel_Element(VENDOR_PANEL, 16), false);
	vendor.bolts = HeroSave.bolts;
	GuiMain_PrintCommaNumber(vendor.boltText, vendor.bolts, false);
	fileblock *plate = &g_wad.hud.gui_plates[5];
	vendor.images[1] = PIB_GetImage(plate, -1);
	SetTexture(Panel_Element(VENDOR_PANEL, 2), 1);
	SetRectangleDataSource(Panel_Element(VENDOR_PANEL, 2), *vendor.images[1]);
	vendor.images[2] = PIB_GetImage(plate - 1, -1);
	SetTexture(Panel_Element(VENDOR_PANEL, 1), 1);
	SetRectangleDataSource(Panel_Element(VENDOR_PANEL, 1), *vendor.images[2]);
	vendor.images[3] = PIB_GetImage(plate + 14, -1);
	SetTexture(Panel_Element(VENDOR_PANEL, 10), 1);
	SetRectangleDataSource(Panel_Element(VENDOR_PANEL, 10), *vendor.images[3]);
	vendor.images[4] = PIB_GetImage(plate + 14, -1);
	SetTexture(Panel_Element(VENDOR_PANEL, 9), 1);
	SetRectangleDataSource(Panel_Element(VENDOR_PANEL, 9), *vendor.images[4]);
	vendor.changeMods = false;
	vendor.flags = 7;
}

extern "C" GAME_SECTION(FUN_004c86a0) void FUN_004c86a0(GuiState &)
{
	GuiSupport_DetachCursor(0, 0, MenuVendor_Screen, false);
	MenuVendor_ClearWidgets();
	if (vendor.images[0]) {
		PIB_DropImage(vendor.images[0]);
		vendor.images[0] = 0;
	}
	if (vendor.images[1]) {
		PIB_DropImage(vendor.images[1]);
		vendor.images[1] = 0;
	}
	if (vendor.images[2]) {
		PIB_DropImage(vendor.images[2]);
		vendor.images[2] = 0;
	}
	if (vendor.images[3]) {
		PIB_DropImage(vendor.images[3]);
		vendor.images[3] = 0;
	}
	if (vendor.images[4]) {
		PIB_DropImage(vendor.images[4]);
		vendor.images[4] = 0;
	}
	GuiMenu_StartNextScreen(0);
}

extern "C" GAME_SECTION(Update___dupe81) void Update___dupe81(GuiState &state)
{
	switch (vendor.state) {
	case 0:
		vendor.state = 2;
		break;
	case 2:
		MenuVendor_HandleInput();
		break;
	case 1:
		ExitState(&state);
		break;
	}
	if (vendor.flags & 1)
		MenuVendor_UpdateItemList();
	vendor.list.Update();
	if (vendor.flags & 2)
		MenuVendor_UpdateCurrentItem();
	if (vendor.flags & 4)
		MenuVendor_UpdateBolts();
}

extern "C" GAME_SECTION(MenuVendor_UpdateItemCB) void MenuVendor_UpdateItemCB(CtlList *list, ctlListItem_t *entry, int index)
{
	VendorItem *item = (VendorItem *)entry->pData;
	SetVisibility(Panel_Element(&entry->pnlItem, 7), !item->type);
	SetVisibility(Panel_Element(&entry->pnlItem, 2), item->type != 0);
	if (!item->type) {
		SetText(Panel_Element(&entry->pnlItem, 8), msg_string(item->name));
		return;
	}
	SetTexture(Panel_Element(&entry->pnlItem, 5), 0x7534);
	SetText(Panel_Element(&entry->pnlItem, 3), msg_string(item->name));
	if (item->icon > 0) {
		SetVisibility(Panel_Element(&entry->pnlItem, 4), true);
		SetTexture(Panel_Element(&entry->pnlItem, 4), item->icon);
	} else {
		SetVisibility(Panel_Element(&entry->pnlItem, 4), false);
	}
	if (!item->cost) {
		SetText(Panel_Element(&entry->pnlItem, 6), msg_string(0x30dc));
	} else {
		GuiMain_PrintCommaNumber(vendor.text[index], item->cost, false);
		SetText(Panel_Element(&entry->pnlItem, 6), vendor.text[index]);
	}
	if (item->affordable) {
		SetColor(Panel_Element(&entry->pnlItem, 5), 0x80808080);
		SetColor(Panel_Element(&entry->pnlItem, 4), 0x80808080);
		SetColor(Panel_Element(&entry->pnlItem, 3), 0x80808080);
		if (!item->cost)
			SetColor(Panel_Element(&entry->pnlItem, 6), 0x8040d0d0);
		else
			SetColor(Panel_Element(&entry->pnlItem, 6), 0x80d0d0d0);
	} else {
		SetColor(Panel_Element(&entry->pnlItem, 5), 0x80404040);
		SetColor(Panel_Element(&entry->pnlItem, 4), 0x80404040);
		SetColor(Panel_Element(&entry->pnlItem, 3), 0x80404040);
		SetColor(Panel_Element(&entry->pnlItem, 6), 0x80404080);
	}
	if (vendorFocus(*list) == index) {
		SetColor(Panel_Element(&entry->pnlItem, 5), 0x80d0d0d0);
		SetColor(Panel_Element(&entry->pnlItem, 3), 0x80d0d0d0);
		SetColor(Panel_Element(&entry->pnlItem, 4), 0x80d0d0d0);
	}
}

extern "C" GAME_SECTION(MenuVendor_UpdateItemList) void MenuVendor_UpdateItemList()
{
	int focus = vendorFocus(vendor.list);
	vendor.list.Clear();
	int count = Vendor_GetAvailableItems(vendor.items, 64, vendor.botVendor, false);
	if (count > 0) {
		for (int i = 0; i < count; ++i)
			vendor.list.Insert(&vendor.items[i], -1);
		if (focus > count - 1)
			focus = count - 1;
		if (focus < 0)
			focus = 0;
		vendor.list.SetFocus(focus);
		GuiSupport_ShowCursors(0, 1);
	} else {
		GuiSupport_ShowCursors(0, 0);
	}
	vendor.flags &= ~1;
	vendor.flags |= 2;
}

extern "C" GAME_SECTION(MenuVendor_UpdateCurrentItem) void MenuVendor_UpdateCurrentItem()
{
	if (vendorCount(vendor.list)) {
		VendorItem *item = (VendorItem *)vendorEntry(vendor.list, -1)->pData;
		if (item->description) {
			SetVisibility(Panel_Element(VENDOR_PANEL, 23), true);
			SetVisibility(Panel_Element(VENDOR_PANEL, 22), true);
			SetText(Panel_Element(VENDOR_PANEL, 23), msg_string(item->description));
		} else {
			SetVisibility(Panel_Element(VENDOR_PANEL, 23), false);
			SetVisibility(Panel_Element(VENDOR_PANEL, 22), false);
		}
		SetText(Panel_Element(VENDOR_PANEL, 18), msg_string(item->name));
		float x, y, w, h;
		vendor.list.GetFocusRect(x, y, w, h);
		GuiSupport_SetCursorTarget(0, 0, x, y, w, h, false);
		if (vendor.images[0]) {
			PIB_DropImage(vendor.images[0]);
			vendor.images[0] = 0;
		}
		vendor.images[0] = PIB_GetImage(&g_wad.hud.vendor_plates[item->image], -1);
		SetRectangleDataSource(Panel_Element(VENDOR_PANEL, 4), *vendor.images[0]);
	} else {
		SetText(Panel_Element(VENDOR_PANEL, 18), msg_string(0x2f29));
		SetText(Panel_Element(VENDOR_PANEL, 23), emptyText);
		if (vendor.images[0]) {
			PIB_DropImage(vendor.images[0]);
			vendor.images[0] = 0;
		}
		vendor.images[0] = PIB_GetImage(&g_wad.hud.vendor_plates[27], -1);
		SetRectangleDataSource(Panel_Element(VENDOR_PANEL, 4), *vendor.images[0]);
	}
	vendor.flags &= ~2;
}

extern "C" GAME_SECTION(MenuVendor_UpdateBolts) void MenuVendor_UpdateBolts()
{
	if (vendor.startSound) {
		vendor.startSound = false;
		vendor.sound = sound_CorePlay(30, 4, 0);
		sound_Update();
	}
	if (SlideDelt___dupe2(vendor.bolts, HeroSave.bolts, 0.1f, 1)) {
		GuiMain_PrintCommaNumber(vendor.boltText, vendor.bolts, false);
	} else {
		sound_KillById(30, 0);
		if (vendor.purchased)
			GuiMain_PlaySound(32);
		vendor.flags &= ~4;
	}
}

extern "C" GAME_SECTION(MenuVendor_ConfirmPurchaseCB) void MenuVendor_ConfirmPurchaseCB(void *arg)
{
	if (arg) {
		VendorItem *item = (VendorItem *)vendorEntry(vendor.list, -1)->pData;
		Vendor_PurchaseItem(item, -1, 0);
		vendor.startSound = true;
		vendor.purchased = true;
		vendor.flags |= 5;
		if (item->type == 1)
			GuiMain_PlaySound(56);
		else if (item->type == 2)
			GuiMain_PlaySound(58);
		else
			GuiMain_PlaySound(33);
		if (item->type == 4 || item->type == 5)
			vendor.changeMods = true;
	}
}

extern "C" GAME_SECTION(MenuVendor_Select) void MenuVendor_Select()
{
	if (vendorCount(vendor.list)) {
		VendorItem *item = (VendorItem *)vendorEntry(vendor.list, -1)->pData;
		if (Vendor_CanPurchaseItem(item)) {
			if (item->cost <= 0 || item->type == 1)
				MenuVendor_ConfirmPurchaseCB((void *)1);
			else
				FUN_0049e790(GetCurrentCanvas(), msg_string(0x8d0), MenuVendor_ConfirmPurchaseCB, 3, 0, false, -1.0f, false);
		} else {
			GuiMain_PlaySound(4);
		}
	}
}

extern "C" GAME_SECTION(MenuVendor_ChangeModsCB) void MenuVendor_ChangeModsCB(void *arg)
{
	if (arg)
		GuiMenu_GoToScreen(0, 4);
	else
		GuiMenu_PopScreen(0);
}

extern "C" GAME_SECTION(MenuVendor_Back) void MenuVendor_Back()
{
	if (vendor.changeMods)
		FUN_0049e790(0, msg_string(0x3515), MenuVendor_ChangeModsCB, 3, 0, false, -1.0f, false);
	else
		GuiMenu_PopScreen(0);
}

extern "C" GAME_SECTION(MenuVendor_ValidItem) bool MenuVendor_ValidItem(int index)
{
	VendorItem *item = (VendorItem *)vendorEntry(vendor.list, index)->pData;
	return item->type != 0;
}

extern "C" GAME_SECTION(MenuVendor_ChangeItem) void MenuVendor_ChangeItem(bool prev)
{
	if (vendorCount(vendor.list) > 1) {
		if (prev)
			vendor.list.FocusPrev();
		else
			vendor.list.FocusNext();
		vendor.flags |= 2;
		GuiMain_PlaySound(0);
	} else {
		GuiMain_PlaySound(4);
	}
}

extern "C" GAME_SECTION(MenuVendor_HandleInput) void MenuVendor_HandleInput()
{
	bool prev = false;
	switch (GuiMain_GetMenuCommand(6)) {
	case 1:
		MenuVendor_Select();
		break;
	case 2:
	case 13:
		MenuVendor_Back();
		break;
	case 5:
		prev = true;
		// Fall through.
	case 6:
		MenuVendor_ChangeItem(prev);
		break;
	}
}

extern "C" GAME_SECTION(MenuVendor_CreateWidgets) void MenuVendor_CreateWidgets()
{
	Panel_Create(VENDOR_PANEL, 43, -1);
	SetCanvasLayer(15, MenuVendor_Screen);
	SetText(Panel_Element(VENDOR_PANEL, 21), msg_string(0x2f2a));
	SetText(Panel_Element(VENDOR_PANEL, 19), vendor.boltText);
	sprintf(vendorPrompt, promptFormat, msg_string(0x234f), msg_string(0x2350));
	SetText(Panel_Element(VENDOR_PANEL, 20), vendorPrompt);
	SetTexture(Panel_Element(VENDOR_PANEL, 17), 0x7534);
	SetTextAreaAutoScrollControl(Panel_Element(VENDOR_PANEL, 23), true, true, true, false, false, false, false, 0);
	SetDropShadow(Panel_Element(VENDOR_PANEL, 23), true);
	SetTextAreaScrollSpeeds(Panel_Element(VENDOR_PANEL, 23), 0.00031f, 180, 10);
}

extern "C" GAME_SECTION(MenuVendor_ClearWidgets) void MenuVendor_ClearWidgets()
{
	ClearCanvasLayer(15);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004C94E8,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddu $2, $2, $5\n"
	"\tnop\n");

#undef VENDOR_PANEL
