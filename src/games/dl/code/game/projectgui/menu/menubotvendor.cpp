#include "common.h"
#include "game_section.h"
#include "menucallbacks.h"
#include "../controls/ctllist.h"
#include "../../gameglobals.h"
#include "../../mobyutil.h"
#include "../../mobyfunc.h"
#include "../../vendor.h"

extern char guiText[] __asm__("PIBs");
extern char vendorFormat[] __asm__("D_21FBC0");
extern char emptyText[] __asm__("D_21FBB8");
extern "C" void GuiSupport_SetCursorTarget(int, int, float, float, float, float, int);
extern int gsFrame __asm__("gsFrame");
extern "C" {
	void MenuBotVendor_UpdateBolts();
	void MenuBotVendor_HandleInput();
	void MenuBotVendor_UpdateCurrentItem();
	void MenuBotVendor_UpdateItemList();
	void MenuBotVendor_CreateWidgets();
	void Moby2dSetWindow(int, int, int, int);
	MobyInstance *Moby2dCreate(int, int, vec4 &);
	void MB_AttachMobyToJoint(MobyInstance *, MobyInstance *, int, int);
	void MobyTransitionSequence(MobyInstance *, MobySeq *, int, float, int);
	int Bot_GetCurrentHead(int);
	int Bot_GetCurrentPaintjob(int);
	void UpdateMobyAnim(void *);
	void AnimEvaluateResolve(MobyInstance *);
	void PostUpdateMoby(void *);
	float FastSin(float);
	int sprintf(char *, const char *, ...);
	int Element(int *, int);
	void Create___dupe3(int *, int, int);
}

struct DataSourceImageBuffer : DataSource {};
extern wadinfo g_wad __asm__("D_001C2040");
extern "C" {
	void MenuBotVendor_UpdateItemCB(CtlList *, ctlListItem_t *, int);
	bool MenuBotVendor_ValidItem(int);
	void GuiSupport_SetFrameTarget___dupe2(int, int, int);
	void GuiSupport_ShowFrames(int, int);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	DataSourceImageBuffer *PIB_GetImage(fileblock *, int);
}

typedef struct vendorData {
	/* 0x0000 */ int screenState;
	/* 0x0004 */ int updates;
	/* 0x0008 */ u8 unknown08[4];
	/* 0x000c */ char prices[64][16];
	/* 0x040c */ VendorItem stock[64];
	/* 0x0d0c */ ctlListItem_t items[64];
	/* 0x130c */ CtlList list;
	/* 0x1378 */ char bolts[16];
	/* 0x1388 */ int numBolts;
	/* 0x138c */ DataSourceImageBuffer *images[5];
	/* 0x13a0 */ u8 unknown[12];
	/* 0x13ac */ int boltSound;
	/* 0x13b0 */ u8 purchased;
	/* 0x13b1 */ u8 startSound;
	/* 0x13b2 */ u8 tail[2];
} vendorData_t;

extern vendorData_t vendor __asm__("MenuBotVendor_CommonData");
extern ArmorLoadDef ArmorLoad __asm__("ArmorLoad");
extern int screen __asm__("MenuBotVendor_Screen");
int botHead __asm__("D_21FBB4") GAME_GP_DATA = 0;
int botPaint __asm__("D_21FBB0") GAME_GP_DATA = 0;
extern "C" {
	extern _HeroSave HeroSave;
	int Vendor_GetAvailableItems(VendorItem *, int, bool, bool);
	int Vendor_PurchaseItem(VendorItem *, int, int);
	int Vendor_CanPurchaseItem(VendorItem *);
	void GuiMain_PrintCommaNumber(char *, int, bool);
	int SlideDelt___dupe2(int &, int, float, int);
	void GuiSupport_ShowCursors(int, int);
	char *msg_string(int);
	void FUN_0049e790(int, char *, void (*)(void *), int, int, bool, float, bool);
	void MenuBotVendor_SwitchToHead(MobyInstance *, MobyInstance *, int);
	void MenuBotVendor_SwitchToPaintjob(MobyInstance *, int);
	void MenuBotVendor_ClearWidgets();
	void MenuBotVendor_Select();
	void MenuBotVendor_SystemCancel();
	void MenuBotVendor_Back();
	void GuiSupport_DetachCursor(int, int, int, bool);
	void GuiMenu_StartNextScreen(int);
	void PIB_DropImage(DataSourceImageBuffer *);
	void Moby2dReset();
	MobyInstance *Moby2dGetPtr(int);
	void sound_KillById(int, MobyInstance *);
	short sound_CorePlay(u32, u32, void *);
	int sound_Update();
	void LoadBotTextures(int);
	bool Bot_HasHead(u32);
	bool Bot_HasPaintjob(u32);
	int GuiMain_GetMenuCommand(int);
}

static inline ctlListItem_t *vendorEntry(CtlList *list, int i = -1)
{
	if (i < 0)
		i = list->m_iFocus;
	if (i < 0)
		return 0;
	return list->m_vItems + i;
}

extern "C" {
	void Init___dupe27(GuiState &);
	void Deinit___dupe28(GuiState &);
	void Update___dupe91(GuiState &);
	extern GuiState menuBotVendorState __asm__("D_0031B970");
	int menuBotVendorStateReady __asm__("D_2219F4") GAME_GP_DATA = 0;
}

extern "C" GAME_SECTION(GetMenuBotVendorState) GuiState &GetMenuBotVendorState()
{
	if (!menuBotVendorStateReady) {
		initScreenState(&menuBotVendorState, Init___dupe27, Deinit___dupe28, Update___dupe91, 0, 0);
		register int ready __asm__("$3") = 1;
		menuBotVendorStateReady = ready;
	}
	return menuBotVendorState;
}

extern "C" GAME_SECTION(MenuBotVendor_Init) void MenuBotVendor_Init()
{
	FastMemSet(&vendor, 0, sizeof(vendor));
}

extern "C" GAME_SECTION(MenuBotVendor_Start) void MenuBotVendor_Start()
{
	int canvas = GetCurrentCanvas();
	SetCurrentCanvas(0);
	ResetState(GetMenuBotVendorState());
	StartThread___dupe3(GetMenuBotVendorState());
	SetCurrentCanvas(canvas);
	vendor.startSound = true;
	vendor.purchased = false;
	GuiMain_PlaySound(5);
	Moby2dReset();
	Moby2dSetWindow(25, 197, 50, 363);
	vec4 bodyPos, headPos;
	s128 xy, zw;
	int x, y, z, w;
	WORDS_CONST_PAIR(xy, x, y, 0xc0000000, 0);
	WORDS_CONST_PAIR(zw, z, w, 0xbf4ccccd, 0);
	bodyPos.v = WORDS_JOIN_XY_ZW(xy, zw);
	MobyInstance *body = Moby2dCreate(0, 0x268b, bodyPos);
	s128 zero = wordsZeroPair();
	headPos.v = WORDS_JOIN_XY_ZW(zero, zero);
	MobyInstance *head = Moby2dCreate(1, 0x271d, headPos);
	MB_AttachMobyToJoint(body, head, 5, 0);
	MobyTransitionSequence(body, body->pClass->seqs[8], 8, 0.0f, 0);
	botHead = Bot_GetCurrentHead(0);
	botPaint = Bot_GetCurrentPaintjob(0);
	MenuBotVendor_SwitchToHead(body, head, botHead);
	MenuBotVendor_SwitchToPaintjob(body, botPaint);
	UpdateMobyAnim(body);
	AnimEvaluateResolve(body);
	PostUpdateMoby(head);
	UpdateMobyAnim(head);
	AnimEvaluateResolve(head);
	PostUpdateMoby(head);
}

extern "C" GAME_SECTION(MenuBotVendor_Stop) void MenuBotVendor_Stop()
{
	MobyInstance *body = Moby2dGetPtr(0);
	MobyInstance *head = Moby2dGetPtr(1);
	if (body && head) {
		MenuBotVendor_SwitchToHead(body, head, botHead);
		MenuBotVendor_SwitchToPaintjob(body, botPaint);
	}
	vendor.screenState = 1;
	GuiMain_PlaySound(6);
	sound_KillById(30, 0);
	Moby2dReset();
}

extern "C" GAME_SECTION(Init___dupe27) void Init___dupe27(GuiState &)
{
	vendor.screenState = 0;
	MenuBotVendor_CreateWidgets();
	CtlList *list = &vendor.list;
	list->Create(vendor.items, 64, MenuBotVendor_UpdateItemCB, 46, 1);
	list->SetValidator(MenuBotVendor_ValidItem);
	list->SetTarget(Element(&screen, 15), false);
	list->SetShown(true);
	AddFrameToContainer(screen, list->m_iHandle);
	GuiSupport_SetFrameTarget___dupe2(0, 0, Element(&screen, 16));
	GuiSupport_ShowFrames(0, 1);
	int container = screen;
	GuiSupport_AttachCursor(0, 0, container, Element(&screen, 16), false);
	vendor.numBolts = HeroSave.bolts;
	GuiMain_PrintCommaNumber(vendor.bolts, vendor.numBolts, 0);
	vendor.images[0] = PIB_GetImage(&g_wad.hud.gui_plates[5], -1);
	SetTexture(Element(&screen, 2), 1);
	SetRectangleDataSource(Element(&screen, 2), *vendor.images[0]);
	vendor.images[1] = PIB_GetImage(&g_wad.hud.gui_plates[4], -1);
	SetTexture(Element(&screen, 1), 1);
	SetRectangleDataSource(Element(&screen, 1), *vendor.images[1]);
	vendor.images[2] = PIB_GetImage(&g_wad.hud.equip_large[23], -1);
	SetTexture(Element(&screen, 9), 1);
	SetRectangleDataSource(Element(&screen, 9), *vendor.images[2]);
	vendor.updates = 7;
}

extern "C" GAME_SECTION(Deinit___dupe28) void Deinit___dupe28(GuiState &)
{
	GuiSupport_DetachCursor(0, 0, screen, false);
	MenuBotVendor_ClearWidgets();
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
	if (vendor.images[4]) {
		PIB_DropImage(vendor.images[4]);
		vendor.images[4] = 0;
	}
	GuiMenu_StartNextScreen(0);
}

extern "C" GAME_SECTION(Update___dupe91) void Update___dupe91(GuiState &state)
{
	switch (vendor.screenState) {
	case 0:
		vendor.screenState = 2;
		break;
	case 2:
		MenuBotVendor_HandleInput();
		break;
	case 1:
		ExitState(&state);
		break;
	}
	if (vendor.updates & 1)
		MenuBotVendor_UpdateItemList();
	vendor.list.Update();
	if (vendor.updates & 2)
		MenuBotVendor_UpdateCurrentItem();
	if (vendor.updates & 4)
		MenuBotVendor_UpdateBolts();
	MobyInstance *body = Moby2dGetPtr(0);
	MobyInstance *head = Moby2dGetPtr(1);
	if (body && head) {
		u32 brightness = (int)(FastSin(((gsFrame & 63) - 32) * 0.098174773f) * 32.0f + 96.0f);
		int color = (brightness << 24) | (brightness << 16) | (brightness << 8) | 0x80;
		body->glow_rgba = color;
		body->rot.z = FastSin(((*(volatile int *)&gsFrame & 511) - 256) * 0.0122718463f) * 0.5f;
		UpdateMobyAnim(body);
		AnimEvaluateResolve(body);
		PostUpdateMoby(body);
		head->glow_rgba = color;
		head->rot.z = FastSin(((*(volatile int *)&gsFrame & 511) - 256) * 0.0122718463f) * 0.5f;
		UpdateMobyAnim(head);
		AnimEvaluateResolve(head);
		PostUpdateMoby(head);
		MB_AttachMobyToJoint(body, head, 5, 0);
	}
}

extern "C" GAME_SECTION(MenuBotVendor_UpdateItemCB) void MenuBotVendor_UpdateItemCB(CtlList *list, ctlListItem_t *entry, int index)
{
	VendorItem *item = (VendorItem *)entry->pData;
	SetVisibility(Panel_Element(&entry->pnlItem, 6), !item->type);
	SetVisibility(Panel_Element(&entry->pnlItem, 2), item->type != 0);
	if (!item->type) {
		SetText(Panel_Element(&entry->pnlItem, 7), msg_string(item->name));
	} else {
		SetTexture(Panel_Element(&entry->pnlItem, 4), 30004);
		SetText(Panel_Element(&entry->pnlItem, 3), msg_string(item->name));
		if (!item->cost) {
			SetText(Panel_Element(&entry->pnlItem, 5), msg_string(0x30dc));
		} else {
			GuiMain_PrintCommaNumber(vendor.prices[index], item->cost, 0);
			SetText(Panel_Element(&entry->pnlItem, 5), vendor.prices[index]);
		}
		if (item->affordable) {
			SetColor(Panel_Element(&entry->pnlItem, 4), 0x80808080);
			SetColor(Panel_Element(&entry->pnlItem, 3), 0x80808080);
			if (!item->cost)
				SetColor(Panel_Element(&entry->pnlItem, 5), 0x8040d0d0);
			else
				SetColor(Panel_Element(&entry->pnlItem, 5), 0x80d0d0d0);
		} else {
			SetColor(Panel_Element(&entry->pnlItem, 4), 0x80404040);
			SetColor(Panel_Element(&entry->pnlItem, 3), 0x80404040);
			SetColor(Panel_Element(&entry->pnlItem, 5), 0x80404080);
		}
		if (list->m_iFocus == index) {
			SetColor(Panel_Element(&entry->pnlItem, 4), 0x80d0d0d0);
			SetColor(Panel_Element(&entry->pnlItem, 3), 0x80d0d0d0);
		}
		switch (item->type) {
		case 11:
			if (item->id == botHead) {
				SetColor(Panel_Element(&entry->pnlItem, 4), 0x8040d0d0);
				SetColor(Panel_Element(&entry->pnlItem, 3), 0x8040d0d0);
			}
			break;
		case 10:
			if (item->id == botPaint) {
				SetColor(Panel_Element(&entry->pnlItem, 4), 0x8040d0d0);
				SetColor(Panel_Element(&entry->pnlItem, 3), 0x8040d0d0);
			}
			break;
		}
	}
}

extern "C" GAME_SECTION(MenuBotVendor_UpdateItemList) void MenuBotVendor_UpdateItemList()
{
	CtlList *list = &vendor.list;
	int focus = list->m_iFocus;
	list->Clear();
	int count = Vendor_GetAvailableItems(vendor.stock, 64, true, false);
	if (count > 0) {
		for (int i = 0; i < count; ++i)
			vendor.list.Insert(&vendor.stock[i], -1);
		focus = focus <? (count - 1);
		vendor.list.SetFocus(focus >? 0);
		GuiSupport_ShowCursors(0, 1);
	} else {
		GuiSupport_ShowCursors(0, 0);
	}
	vendor.updates &= ~1;
	vendor.updates |= 2;
}

extern "C" GAME_SECTION(MenuBotVendor_UpdateCurrentItem) void MenuBotVendor_UpdateCurrentItem()
{
	CtlList *list = &vendor.list;
	if (list->m_iCount) {
		VendorItem *item = (VendorItem *)vendorEntry(&vendor.list)->pData;
		SetText(Element(&screen, 23), msg_string(item->description));
		SetText(Element(&screen, 18), msg_string(item->name));
		float x, y, w, h;
		vendor.list.GetFocusRect(x, y, w, h);
		GuiSupport_SetCursorTarget(0, 0, x, y, w, h, false);
		MobyInstance *body = Moby2dGetPtr(0);
		MobyInstance *head = Moby2dGetPtr(1);
		if (body && head) {
			item = (VendorItem *)vendorEntry(&vendor.list)->pData;
			switch (item->type) {
			case 11:
				MenuBotVendor_SwitchToHead(body, head, item->id);
				MenuBotVendor_SwitchToPaintjob(body, Bot_GetCurrentPaintjob(0));
				break;
			case 10:
				MenuBotVendor_SwitchToHead(body, head, Bot_GetCurrentHead(0));
				MenuBotVendor_SwitchToPaintjob(body, item->id);
				break;
			default:
				MenuBotVendor_SwitchToHead(body, head, Bot_GetCurrentHead(0));
				MenuBotVendor_SwitchToPaintjob(body, Bot_GetCurrentPaintjob(0));
				break;
			}
			UpdateMobyAnim(body);
			AnimEvaluateResolve(body);
			PostUpdateMoby(body);
			UpdateMobyAnim(head);
			AnimEvaluateResolve(head);
			PostUpdateMoby(head);
		}
	} else {
		SetText(Element(&screen, 18), msg_string(0x2f29));
		SetText(Element(&screen, 23), emptyText);
		SetVisibility(Element(&screen, 23), false);
	}
	vendor.updates &= ~2;
}

extern "C" GAME_SECTION(MenuBotVendor_UpdateBolts) void MenuBotVendor_UpdateBolts()
{
	if (vendor.startSound) {
		vendor.startSound = 0;
		vendor.boltSound = sound_CorePlay(30, 4, 0);
		sound_Update();
	}
	if (SlideDelt___dupe2(vendor.numBolts, HeroSave.bolts, 0.1f, 1)) {
		GuiMain_PrintCommaNumber(vendor.bolts, vendor.numBolts, 0);
	} else {
		sound_KillById(30, 0);
		if (vendor.purchased) {
			GuiMain_PlaySound(32);
			vendor.purchased = false;
		}
		vendor.updates &= ~4;
	}
}

extern "C" GAME_SECTION(MenuBotVendor_BotItemAlreadyPurchased) bool MenuBotVendor_BotItemAlreadyPurchased(VendorItem *item)
{
	bool bought = false;
	switch (item->type) {
	case 11:
		if (item->id == 4) bought = true;
		else bought = Bot_HasHead(item->id);
		break;
	case 10:
		if (!item->id) bought = true;
		else bought = Bot_HasPaintjob(item->id);
		break;
	}
	return bought;
}

extern "C" GAME_SECTION(MenuBotVendor_ConfirmPurchaseCB) void MenuBotVendor_ConfirmPurchaseCB(void *ok)
{
	if (ok) {
		CtlList *list = &vendor.list;
		ctlListItem_t *entry = vendorEntry(list);
		VendorItem *item = (VendorItem *)entry->pData;
		if (!MenuBotVendor_BotItemAlreadyPurchased(item)) {
			vendor.startSound = true;
			vendor.purchased = true;
		}
		Vendor_PurchaseItem(item, 0, 0);
		vendor.updates |= 5;
		if (item->type == 10 || item->type == 11) {
			int current = item->type == 11 ? botHead : botPaint;
			if (current != item->id) {
				if (item->type == 11)
					botHead = item->id;
				else if (item->type == 10)
					botPaint = item->id;
				if (item->cost > 0)
					GuiMain_PlaySound(33);
				else
					GuiMain_PlaySound(22);
			} else {
				GuiMain_PlaySound(4);
			}
		} else if (item->type == 8) {
			GuiMain_PlaySound(58);
		} else if (item->type == 9) {
			GuiMain_PlaySound(57);
		}
	}
}

extern "C" GAME_SECTION(MenuBotVendor_Select) void MenuBotVendor_Select()
{
	CtlList *list = &vendor.list;
	if (list->m_iCount) {
		ctlListItem_t *entry = vendorEntry(list);
		VendorItem *item = (VendorItem *)entry->pData;
		if (Vendor_CanPurchaseItem(item)) {
			if (item->cost <= 0)
				MenuBotVendor_ConfirmPurchaseCB((void *)1);
			else
				FUN_0049e790(4, msg_string(0x8d0), MenuBotVendor_ConfirmPurchaseCB, 3, 0, false, -1.0f, false);
		} else {
			GuiMain_PlaySound(4);
		}
	}
}

extern "C" GAME_SECTION(MenuBotVendor_Back) void MenuBotVendor_Back()
{
	GuiMenu_PopScreen(0);
}

extern "C" GAME_SECTION(MenuBotVendor_ValidItem) bool MenuBotVendor_ValidItem(int i)
{
	CtlList *list = &vendor.list;
	ctlListItem_t *item;
	if (i < 0 && (i = list->m_iFocus) < 0)
		item = 0;
	else
		item = list->m_vItems + i;
	return ((VendorItem *)item->pData)->type != 0;
}

extern "C" GAME_SECTION(MenuBotVendor_ChangeItem) void MenuBotVendor_ChangeItem(int prev)
{
	CtlList *list = &vendor.list;
	if (list->m_iCount > 1) {
		if (prev)
			list->FocusPrev();
		else
			list->FocusNext();
		vendor.updates |= 2;
		sound_CorePlay(0, 0, 0);
		sound_Update();
	}
}

extern "C" GAME_SECTION(MenuBotVendor_HandleInput) void MenuBotVendor_HandleInput()
{
	bool prev = false;
	switch (GuiMain_GetMenuCommand(6)) {
	case 1:
		MenuBotVendor_Select();
		break;
	case 2:
		MenuBotVendor_Back();
		break;
	case 5:
		prev = true;
	case 6:
		MenuBotVendor_ChangeItem(prev);
		break;
	case 13:
		MenuBotVendor_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuBotVendor_SystemCancel) void MenuBotVendor_SystemCancel()
{
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuBotVendor_CreateWidgets) void MenuBotVendor_CreateWidgets()
{
	Create___dupe3(&screen, 45, -1);
	SetCanvasLayer(15, screen);
	SetText(Element(&screen, 21), msg_string(0x2f2a));
	SetText(Element(&screen, 19), vendor.bolts);
	sprintf(guiText + 0x250, vendorFormat, msg_string(0x234f), msg_string(0x2350));
	SetText(Element(&screen, 20), guiText + 0x250);
	SetTexture(Element(&screen, 17), 30004);
	SetTextAreaAutoScrollControl(Element(&screen, 23), true, true, true, false, false, false, false, 0);
	SetDropShadow(Element(&screen, 23), true);
	SetTextAreaScrollSpeeds(Element(&screen, 23), 0.00031f, 180, 10);
}

extern "C" GAME_SECTION(MenuBotVendor_ClearWidgets) void MenuBotVendor_ClearWidgets()
{
	ClearCanvasLayer(15);
}

extern "C" GAME_SECTION(MenuBotVendor_SwitchToHead) void MenuBotVendor_SwitchToHead(MobyInstance *body, MobyInstance *head, int index)
{
	if ((u32)index < 5) {
		body->bangles = 1 << index;
		head->bangles = 0;
	} else {
		index -= 5;
		if ((u32)index < 3) {
			body->bangles = 0;
			head->bangles = 1 << index;
		}
	}
}

extern "C" GAME_SECTION(MenuBotVendor_SwitchToPaintjob) void MenuBotVendor_SwitchToPaintjob(MobyInstance *, int index)
{
	if (ArmorLoad.bot_tex_index != index)
		LoadBotTextures(index);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D5C20,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddu $2, $2, $5\n"
	"\tnop\n");
