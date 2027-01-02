#include "common.h"
#include "game_section.h"
#include "menucallbacks.h"

#include "../controls/ctllist.h"
#include "projectgui/imagebuffer.h"
#include "../../gameglobals.h"
#include "../../vendor.h"
#include "../../wad.h"

extern wadinfo g_wad __asm__("D_001C2040");

#include "../../mobyutil.h"
#include "../../mathfunc_inline.h"
#include "../../mobyanim_c.h"
#include "../../mobyfunc.h"

typedef struct skinMenu {
	/* 0x0000 */ int state;
	/* 0x0004 */ int flags;
	/* 0x0008 */ int unknown;
	/* 0x000c */ char text[64][16];
	/* 0x040c */ VendorItem items[64];
	/* 0x0d0c */ ctlListItem_t entries[64];
	/* 0x130c */ CtlList list;
	/* 0x1378 */ char starText[16];
	/* 0x1388 */ int stars;
	/* 0x138c */ DataSourceImageBuffer *images[5];
	/* 0x13a0 */ int player;
	/* 0x13a4 */ u8 switching;
	/* 0x13a5 */ u8 ready;
	/* 0x13a8 */ union {
		/* 0x13a8 */ volatile int stepBits;
		/* 0x13a8 */ float step;
	};
	/* 0x13ac */ int switchDuration;
	/* 0x13b0 */ int switchFrame;
	/* 0x13b4 */ int armor[2];
	/* 0x13bc */ u8 purchased;
	/* 0x13bd */ u8 startSound;
	/* 0x13c0 */ int sequences[4];
	/* 0x13d0 */ int frames;
	/* 0x13d4 */ int current;
	/* 0x13d8 */ int count;
	/* 0x13dc */ int blend;
	/* 0x13e0 */ u8 repeated;
} skinMenu_t;

extern skinMenu_t skin __asm__("MenuSkinScreen_CommonData");
// Name the sole Panel handle directly so SN reloads its address at each use.
extern HANDLE_ID MenuSkinScreen_Screen __asm__("MenuSkinScreen_Screen");
#define SKIN_PANEL ((Panel *)&MenuSkinScreen_Screen)
extern _HeroSave HeroSave __asm__("HeroSave");
extern char skinPrompt[] __asm__("D_321B18");
extern const char coopFormat[] __asm__("D_21FC70");
extern const char promptFormat[] __asm__("D_21FC80");
extern char emptyText[] __asm__("D_21FC68");

extern "C" {
	void Moby2dSetWindow(int, int, int, int);
	MobyInstance *Moby2dCreate(int, int, vec4 &);
	void MB_SetMobyTeamTex(MobyInstance *, int);
	void SwitchMobyToCoOpArmor(MobyInstance *);
	void GuiSupport_SetFrameTarget___dupe2(int, int, HANDLE_ID);
	void GuiSupport_ShowFrames(int, int);
	void GuiSupport_AttachCursor(int, int, HANDLE_ID, HANDLE_ID, bool);
	DataSourceImageBuffer *PIB_GetImage(fileblock *, int);
	void GuiSupport_SetCursorTarget(int, int, float, float, float, float, bool);
	void FastMemSet(void *, int, int);
	void MenuSkinScreen_Setup2dMoby();
	void MenuSkinScreen_Update2dMoby();
	void MenuSkinScreen_UpdateMobySwitch();
	void MenuSkinScreen_Select();
	void MenuSkinScreen_HandleMobyScaling(int);
	void MenuSkinScreen_SystemCancel();
	int ST_GetNumDifficultyStars();
	int ST_GetNumRemainingDifficultyStars();
	void MenuSkinScreen_SwitchArmor(int);
	void SwitchArmor(int);
	void SwitchArmor2(int);
	void Moby2dReset();
	MobyInstance *Moby2dGetPtr(int);
	float FastSin(float);
	int MB_rand(int);
	void MobyTransitionSequence(MobyInstance *, MobySeq *, int, float, int);
	void UpdateMobyAnim(MobyInstance *);
	void AnimEvaluateResolve(MobyInstance *);
	void PostUpdateMoby(MobyInstance *);
	extern int gsFrame;
	int sprintf(char *, const char *, ...);
	extern int g_gameType;
	extern int g_gameRules;
	void MenuSkinScreen_CreateWidgets();
	void MenuSkinScreen_ClearWidgets();
	void MenuSkinScreen_HandleInput();
	void MenuSkinScreen_UpdateItemList();
	void MenuSkinScreen_UpdateItemCB(CtlList *, ctlListItem_t *, int);
	bool MenuSkinScreen_ValidItem(int);
	void MenuSkinScreen_UpdateCurrentItem();
	void MenuSkinScreen_UpdateStars();
	void sound_KillById(int, void *);
	short sound_CorePlay(u32, u32, void *);
	int sound_Update();
	void GuiSupport_DetachCursor(int, int, int, bool);
	void GuiSupport_ShowCursors(int, int);
	void GuiMenu_StartNextScreen(int);
	void GuiMain_PrintCommaNumber(char *, int, bool);
	int GuiMain_GetMenuCommand(int);
	void PIB_DropImage(DataSourceImageBuffer *);
	int Vendor_GetAvailableItems(VendorItem *, int, u8, bool);
	bool Vendor_CanPurchaseItem(VendorItem *);
	bool Vendor_PurchaseItem(VendorItem *, int, int);
	void FUN_0049e790(int, char *, void (*)(void *), int, int, bool, float, bool);
	int SlideDelt___dupe2(int &, int, float, int);
	char *msg_string(int);
}

static inline int skinFocus(CtlList &list)
{
	return list.m_iFocus;
}

static inline int skinCount(CtlList &list)
{
	return list.m_iCount;
}

static inline ctlListItem_t *skinEntry(CtlList &list, int index)
{
	if (index < 0)
		index = list.m_iFocus;
	if (index < 0)
		return 0;
	return &list.m_vItems[index];
}

extern "C" {
	void Init___dupe33(GuiState &);
	void Deinit___dupe34(GuiState &);
	void Update___dupe96(GuiState &);
	extern GuiState menuSkinScreenState___dupe2 __asm__("D_00321B00");
	int menuSkinScreenState___dupe2Ready __asm__("D_221B74") GAME_GP_DATA = 0;
}

extern "C" GAME_SECTION(GetMenuSkinScreenState___dupe2) GuiState &GetMenuSkinScreenState___dupe2()
{
	if (!menuSkinScreenState___dupe2Ready) {
		initScreenState(&menuSkinScreenState___dupe2, Init___dupe33, Deinit___dupe34, Update___dupe96, 0, 0);
		register int ready __asm__("$3") = 1;
		menuSkinScreenState___dupe2Ready = ready;
	}
	return menuSkinScreenState___dupe2;
}

extern "C" GAME_SECTION(MenuSkinScreen_Init) void MenuSkinScreen_Init()
{
	FastMemSet(&skin, 0, sizeof(skin));
}

extern "C" GAME_SECTION(MenuSkinScreen_Start) void MenuSkinScreen_Start(int)
{
	int canvas = GetCurrentCanvas();
	SetCurrentCanvas(0);
	ResetState(GetMenuSkinScreenState___dupe2());
	StartThread___dupe3(GetMenuSkinScreenState___dupe2());
	SetCurrentCanvas(canvas);
	GuiMain_PlaySound(5);
	MenuSkinScreen_Setup2dMoby();
}

extern "C" GAME_SECTION(Init___dupe33) void Init___dupe33(GuiState &)
{
	skin.state = 0;
	skin.ready = true;
	skin.armor[0] = HeroSave.ArmorLevel;
	skin.player = 0;
	skin.purchased = false;
	if (!g_gameType && g_gameRules == 1)
		skin.armor[1] = HeroSave.ArmorLevel2;
	MenuSkinScreen_CreateWidgets();
	CtlList &list = skin.list;
	list.Create(skin.entries, 64, MenuSkinScreen_UpdateItemCB, 46, 1);
	list.SetValidator(MenuSkinScreen_ValidItem);
	list.SetTarget(Panel_Element(SKIN_PANEL, 15), false);
	list.SetShown(true);
	AddFrameToContainer(MenuSkinScreen_Screen, list.m_iHandle);
	GuiSupport_SetFrameTarget___dupe2(0, 0, Panel_Element(SKIN_PANEL, 16));
	GuiSupport_ShowFrames(0, 1);
	HANDLE_ID frame = MenuSkinScreen_Screen;
	GuiSupport_AttachCursor(0, 0, frame, Panel_Element(SKIN_PANEL, 16), false);
	skin.starText[0] = '0';
	skin.stars = 0;
	skin.starText[1] = 0;
	skin.images[0] = PIB_GetImage(&g_wad.hud.gui_plates[5], -1);
	SetTexture(Panel_Element(SKIN_PANEL, 2), 1);
	SetRectangleDataSource(Panel_Element(SKIN_PANEL, 2), *skin.images[0]);
	skin.images[1] = PIB_GetImage(&g_wad.hud.gui_plates[4], -1);
	SetTexture(Panel_Element(SKIN_PANEL, 1), 1);
	SetRectangleDataSource(Panel_Element(SKIN_PANEL, 1), *skin.images[1]);
	skin.images[2] = PIB_GetImage(&g_wad.hud.equip_large[23], -1);
	SetTexture(Panel_Element(SKIN_PANEL, 9), 1);
	SetRectangleDataSource(Panel_Element(SKIN_PANEL, 9), *skin.images[2]);
	skin.images[4] = PIB_GetImage(&g_wad.hud.gui_plates[19], -1);
	SetTexture(Panel_Element(SKIN_PANEL, 10), 1);
	SetRectangleDataSource(Panel_Element(SKIN_PANEL, 10), *skin.images[4]);
	skin.flags = 7;
}

extern "C" GAME_SECTION(Deinit___dupe34) void Deinit___dupe34(GuiState &)
{
	GuiSupport_DetachCursor(0, 0, MenuSkinScreen_Screen, false);
	MenuSkinScreen_ClearWidgets();
	if (skin.images[0]) {
		PIB_DropImage(skin.images[0]);
		skin.images[0] = 0;
	}
	if (skin.images[1]) {
		PIB_DropImage(skin.images[1]);
		skin.images[1] = 0;
	}
	if (skin.images[2]) {
		PIB_DropImage(skin.images[2]);
		skin.images[2] = 0;
	}
	if (skin.images[4]) {
		PIB_DropImage(skin.images[4]);
		skin.images[4] = 0;
	}
	GuiMenu_StartNextScreen(0);
}

extern "C" GAME_SECTION(Update___dupe96) void Update___dupe96(GuiState &state)
{
	switch (skin.state) {
	case 0:
		skin.state = 2;
		break;
	case 2:
		MenuSkinScreen_HandleInput();
		break;
	case 1:
		ExitState(&state);
		break;
	}
	if (skin.flags & 1)
		MenuSkinScreen_UpdateItemList();
	skin.list.Update();
	if (skin.flags & 2)
		MenuSkinScreen_UpdateCurrentItem();
	if (skin.flags & 4)
		MenuSkinScreen_UpdateStars();
	MenuSkinScreen_Update2dMoby();
	if (skin.switching)
		MenuSkinScreen_UpdateMobySwitch();
}

extern "C" GAME_SECTION(MenuSkinScreen_UpdateItemCB) void MenuSkinScreen_UpdateItemCB(CtlList *list, ctlListItem_t *entry, int index)
{
	VendorItem *item = (VendorItem *)entry->pData;
	SetVisibility(Panel_Element(&entry->pnlItem, 6), !item->type);
	SetVisibility(Panel_Element(&entry->pnlItem, 2), item->type != 0);
	if (!item->type) {
		SetText(Panel_Element(&entry->pnlItem, 7), msg_string(item->name));
		return;
	}
	SetTexture(Panel_Element(&entry->pnlItem, 4), 0x7546);
	if (ST_GetNumDifficultyStars() >= item->cost)
		SetText(Panel_Element(&entry->pnlItem, 3), msg_string(item->name));
	else
		SetText(Panel_Element(&entry->pnlItem, 3), msg_string(0x16f));
	if (!item->cost) {
		SetText(Panel_Element(&entry->pnlItem, 5), msg_string(0x30dc));
	} else {
		GuiMain_PrintCommaNumber(skin.text[index], item->cost, false);
		SetText(Panel_Element(&entry->pnlItem, 5), skin.text[index]);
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
	if (skinFocus(*list) == index) {
		SetColor(Panel_Element(&entry->pnlItem, 4), 0x80d0d0d0);
		SetColor(Panel_Element(&entry->pnlItem, 3), 0x80d0d0d0);
	}
	if (item->name == 0x30eb && !skin.player && ST_GetNumDifficultyStars() >= item->cost)
		SetColor(Panel_Element(&entry->pnlItem, 3), 0x807b00c9);
}

extern "C" GAME_SECTION(MenuSkinScreen_UpdateItemList) void MenuSkinScreen_UpdateItemList()
{
	int focus = skinFocus(skin.list);
	skin.list.Clear();
	int count = Vendor_GetAvailableItems(skin.items, 64, false, true);
	if (count > 0) {
		for (int i = 0; i < count; ++i) {
			if (skin.items[i].name == 0x30eb && (g_gameType || g_gameRules != 1))
				continue;
			skin.list.Insert(&skin.items[i], -1);
		}
		if (focus > count - 1)
			focus = count - 1;
		if (focus < 0)
			focus = 0;
		skin.list.SetFocus(focus);
		GuiSupport_ShowCursors(0, 1);
	} else {
		GuiSupport_ShowCursors(0, 0);
	}
	skin.flags &= ~1;
	skin.flags |= 2;
}

extern "C" GAME_SECTION(MenuSkinScreen_UpdateCurrentItem) void MenuSkinScreen_UpdateCurrentItem()
{
	if (skinCount(skin.list)) {
		VendorItem *item = (VendorItem *)skinEntry(skin.list, -1)->pData;
		if (ST_GetNumDifficultyStars() >= item->cost) {
			SetText(Panel_Element(SKIN_PANEL, 23), msg_string(item->description));
			SetText(Panel_Element(SKIN_PANEL, 18), msg_string(item->name));
		} else {
			SetText(Panel_Element(SKIN_PANEL, 23), msg_string(0x16f));
			SetText(Panel_Element(SKIN_PANEL, 18), msg_string(0x16f));
		}
		float x, y, w, h;
		skin.list.GetFocusRect(x, y, w, h);
		GuiSupport_SetCursorTarget(0, 0, x, y, w, h, false);
		if (!g_gameType && g_gameRules == 1) {
			if (!skin.player)
				SwitchArmor(item->id);
			else
				SwitchArmor2(item->id);
		} else {
			SwitchArmor(item->id);
		}
		MenuSkinScreen_HandleMobyScaling(item->id);
	} else {
		SetText(Panel_Element(SKIN_PANEL, 18), msg_string(0x2f29));
		SetText(Panel_Element(SKIN_PANEL, 23), emptyText);
	}
	skin.flags &= ~2;
}

extern "C" GAME_SECTION(MenuSkinScreen_UpdateStars) void MenuSkinScreen_UpdateStars()
{
	if (skin.startSound) {
		skin.startSound = false;
		sound_CorePlay(30, 4, 0);
		sound_Update();
	}
	if (SlideDelt___dupe2(skin.stars, ST_GetNumRemainingDifficultyStars(), 0.1f, 1)) {
		GuiMain_PrintCommaNumber(skin.starText, skin.stars, false);
	} else {
		sound_KillById(30, 0);
		if (skin.purchased) {
			GuiMain_PlaySound(32);
			skin.purchased = false;
		}
		skin.flags &= ~4;
	}
}

extern "C" GAME_SECTION(MenuSkinScreen_SkinAlreadyPurchased) bool MenuSkinScreen_SkinAlreadyPurchased(int index)
{
	if (index == 0 || index == 5)
		return true;
	if (HeroSave.progressionArmorLevel >= index || (index < 5 && HeroSave.Completes))
		return true;
	return (HeroSave.purchasedSkins >> index) & 1;
}

extern "C" GAME_SECTION(MenuSkinScreen_ConfirmPurchaseCB) void MenuSkinScreen_ConfirmPurchaseCB(void *arg)
{
	if (arg) {
		VendorItem *item = (VendorItem *)skinEntry(skin.list, -1)->pData;
		if (!MenuSkinScreen_SkinAlreadyPurchased(item->id)) {
			skin.startSound = true;
			skin.purchased = true;
		}
		Vendor_PurchaseItem(item, 0, skin.player);
		skin.flags |= 5;
		int *armor;
		if (!g_gameType && g_gameRules == 1 && skin.player == 1)
			armor = &skin.armor[1];
		else
			armor = &skin.armor[0];
		if (item->id != *armor) {
			*armor = item->id;
			if (item->cost > 0)
				GuiMain_PlaySound(33);
			else
				GuiMain_PlaySound(22);
		} else {
			GuiMain_PlaySound(4);
		}
	}
}

extern "C" GAME_SECTION(MenuSkinScreen_Select) void MenuSkinScreen_Select()
{
	if (skinCount(skin.list)) {
		VendorItem *item = (VendorItem *)skinEntry(skin.list, -1)->pData;
		bool valid = true;
		if (!g_gameType && g_gameRules == 1 && item->name == 0x30eb && !skin.player)
			valid = false;
		if (valid) {
			if (Vendor_CanPurchaseItem(item)) {
				if (item->cost <= 0)
					MenuSkinScreen_ConfirmPurchaseCB((void *)1);
				else
					FUN_0049e790(4, msg_string(0x8d0), MenuSkinScreen_ConfirmPurchaseCB, 3, 0, false, -1.0f, false);
			} else {
				GuiMain_PlaySound(4);
			}
		} else {
			GuiMain_PlaySound(4);
		}
	}
}

extern "C" GAME_SECTION(MenuSkinScreen_Back) void MenuSkinScreen_Back()
{
	GuiMenu_PopScreen(0);
}

extern "C" GAME_SECTION(MenuSkinScreen_ValidItem) bool MenuSkinScreen_ValidItem(int index)
{
	VendorItem *item = (VendorItem *)skinEntry(skin.list, index)->pData;
	return item->type && ST_GetNumDifficultyStars() >= item->cost;
}

extern "C" GAME_SECTION(MenuSkinScreen_ChangeItem) void MenuSkinScreen_ChangeItem(bool prev)
{
	if (skinCount(skin.list) > 1) {
		int focus = skinFocus(skin.list);
		if (prev)
			skin.list.FocusPrev();
		else
			skin.list.FocusNext();
		if (focus == skinFocus(skin.list))
			GuiMain_PlaySound(4);
		else
			GuiMain_PlaySound(0);
		skin.flags |= 2;
	} else {
		GuiMain_PlaySound(4);
	}
}

extern "C" GAME_SECTION(MenuSkinScreen_HandleInput) void MenuSkinScreen_HandleInput()
{
	bool prev = false;
	switch (GuiMain_GetMenuCommand(6)) {
	case 1:
		MenuSkinScreen_Select();
		break;
	case 2:
		MenuSkinScreen_Back();
		break;
	case 5:
		prev = true;
	case 6:
		MenuSkinScreen_ChangeItem(prev);
		break;
	case 13:
		MenuSkinScreen_SystemCancel();
		break;
	case 9:
		MenuSkinScreen_SwitchArmor(0);
		break;
	case 11:
		MenuSkinScreen_SwitchArmor(1);
		break;
	}
}

extern "C" GAME_SECTION(MenuSkinScreen_SystemCancel) void MenuSkinScreen_SystemCancel()
{
	GuiMain_SetMainMenuSoundFlag();
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuSkinScreen_CreateWidgets) void MenuSkinScreen_CreateWidgets()
{
	Panel_Create(SKIN_PANEL, 45, -1);
	SetCanvasLayer(15, MenuSkinScreen_Screen);
	SetText(Panel_Element(SKIN_PANEL, 21), msg_string(0x139e));
	SetText(Panel_Element(SKIN_PANEL, 19), skin.starText);
	if (!g_gameType && g_gameRules == 1)
		sprintf(skinPrompt, coopFormat, msg_string(0x3468), msg_string(0x234f), msg_string(0x2350));
	else
		sprintf(skinPrompt, promptFormat, msg_string(0x234f), msg_string(0x2350));
	SetText(Panel_Element(SKIN_PANEL, 20), skinPrompt);
	SetTexture(Panel_Element(SKIN_PANEL, 17), 0x7546);
	SetTextAreaAutoScrollControl(Panel_Element(SKIN_PANEL, 23), true, true, true, false, false, false, false, 0);
	SetDropShadow(Panel_Element(SKIN_PANEL, 23), true);
	SetTextAreaScrollSpeeds(Panel_Element(SKIN_PANEL, 23), 0.00031f, 180, 10);
	if (!g_gameType && g_gameRules == 1) {
		SetText(Panel_Element(SKIN_PANEL, 24), msg_string(0x301a));
		SetVisibility(Panel_Element(SKIN_PANEL, 24), true);
	}
}

extern "C" GAME_SECTION(MenuSkinScreen_ClearWidgets) void MenuSkinScreen_ClearWidgets()
{
	ClearCanvasLayer(15);
}

extern "C" GAME_SECTION(MenuSkinScreen_SwitchArmor) void MenuSkinScreen_SwitchArmor(int player)
{
	skinMenu_t &menu = skin;
	if (!g_gameType && g_gameRules == 1) {
		if (!menu.ready)
			return;
		if (menu.player != player) {
			menu.player = player;
			menu.flags |= 3;
			menu.switching = true;
			menu.ready = false;
			GuiMain_PlaySound(8);
		} else {
			GuiMain_PlaySound(4);
		}
	}
}

extern "C" GAME_SECTION(MenuSkinScreen_HandleMobyScaling) void MenuSkinScreen_HandleMobyScaling(int index)
{
	MobyInstance *moby = Moby2dGetPtr(0);
	float largeX = -2.2f;
	float normalX = -2.0f;
	float normalZ = -0.6f;
	if (*(const u8 *)&bootSettings.Wide) {
		largeX = -3.0f;
		normalX = -2.6f;
		normalZ = -0.65f;
	}
	if (index == 12) {
		s128 x = wordsFromFloat(largeX);
		s128 z = WORDS_CONST_FLOAT_X(-0.7f);
		moby->pos.v = vecSetXFree(moby->pos.v, x);
		*(volatile s128 *)&moby->pos.v = vecSetZFree(moby->pos.v, z);
		if (!g_gameType && g_gameRules == 1) {
			MobyInstance *other = Moby2dGetPtr(1);
			other->pos.v = vecSetXFree(other->pos.v, x);
			*(volatile s128 *)&other->pos.v = vecSetZFree(other->pos.v, z);
		}
	} else {
		s128 x = wordsFromFloat(normalX);
		s128 z = wordsFromFloat(normalZ);
		moby->pos.v = vecSetXFree(moby->pos.v, x);
		*(volatile s128 *)&moby->pos.v = vecSetZFree(moby->pos.v, z);
		if (!g_gameType && g_gameRules == 1) {
			MobyInstance *other = Moby2dGetPtr(1);
			other->pos.v = vecSetXFree(other->pos.v, x);
			*(volatile s128 *)&other->pos.v = vecSetZFree(other->pos.v, z);
		}
	}
}

static inline s128 skinSubY(s128 pos, s128 step)
{
	VU0_OP("vsubx.y %0, %0, %1x" : "+j"(pos) : "j"(step));
	return pos;
}

extern "C" GAME_SECTION(MenuSkinScreen_UpdateMobySwitch) void MenuSkinScreen_UpdateMobySwitch()
{
	skinMenu_t &menu = skin;
	MobyInstance *first = Moby2dGetPtr(0);
	MobyInstance *second = Moby2dGetPtr(1);
	if (menu.player) {
		first->pos.v = skinSubY(vecLoadFree(first->pos.v), vecFromBitsFree(menu.stepBits));
		second->pos.v = skinSubY(second->pos.v, vecFromBitsFree(menu.stepBits));
		SetText(Panel_Element(SKIN_PANEL, 24), msg_string(0x301b));
	} else {
		first->pos.v = vecAddYFree(vecLoadFree(first->pos.v), vecFromBitsFree(menu.stepBits));
		second->pos.v = vecAddYFree(second->pos.v, vecFromBitsFree(menu.stepBits));
		SetText(Panel_Element(SKIN_PANEL, 24), msg_string(0x301a));
	}
	if (menu.switchFrame == menu.switchDuration / 2) {
		if (menu.player) {
			first->alpha = 0;
			second->alpha = 0x80;
		} else {
			first->alpha = 0x80;
			second->alpha = 0;
		}
	}
	if (++menu.switchFrame == menu.switchDuration) {
		menu.switching = false;
		menu.ready = true;
		menu.switchFrame = 0;
	}
}

// D29: 160/162 words. The independent Wide load and XY/ZW pack trade places.
/* Not byte-exact yet: 2 instruction words differ. */
extern "C" GAME_SECTION(MenuSkinScreen_Setup2dMoby) void MenuSkinScreen_Setup2dMoby()
{
	skinMenu_t &menu = skin;
	menu.sequences[0] = 0;
	menu.sequences[1] = 1;
	menu.sequences[2] = 2;
	menu.count = 3;
	menu.blend = 10;
	menu.current = 0;
	menu.repeated = false;
	Moby2dReset();
	Moby2dSetWindow(25, 197, 50, 363);
	vec4 pos;
	s128 zw;
	register s128 xy __asm__("$2");
	int lo, hi;
	register int zLo __asm__("$2");
	register int zHi __asm__("$4");
	WORDS_CONST_PAIR(zw, zLo, zHi, 0xbf19999a, 0);
	GameSettings &settings = bootSettings;
	WORDS_CONST_PAIR(xy, lo, hi, 0xc0000000, 0);
	pos.v = wordsJoinXyZw(xy, zw);
	if (*(const u8 *)&settings.Wide) {
		s128 wideZW, xy;
		register int wideLo __asm__("$6");
		register int wideHi __asm__("$7");
		WORDS_CONST_PAIR(xy, lo, hi, 0xc0266666, 0);
		WORDS_CONST_PAIR(wideZW, wideLo, wideHi, 0xbf266666, 0);
		pos.v = wordsJoinXyZw(xy, wideZW);
	}
	MobyInstance *moby = Moby2dCreate(0, 0x23f7, pos);
	int seq = menu.sequences[menu.current];
	MobyTransitionSequence(moby, moby->pClass->seqs[seq], seq, 0.0f, 0);
	menu.frames = moby->pClass->seqs[seq]->frameCnt;
	moby->alpha = 0x80;
	moby->bangles |= 0x1003;
	MB_SetMobyTeamTex(moby, 1);
	UpdateMobyAnim(moby);
	AnimEvaluateResolve(moby);
	PostUpdateMoby(moby);
	if (!g_gameType && g_gameRules == 1) {
		vec4 second;
		register s128 normalX __asm__("$3") = WORDS_CONST_FLOAT_X(-2.0f);
		register vec4 *position __asm__("$8") = &second;
		register s128 y __asm__("$6") = WORDS_CONST_FLOAT_X(1.0f);
		register s128 normalXY __asm__("$2");
		MMI_ASM("pextlw %0, %1, %2" : "=r"(normalXY) : "r"(y), "r"(normalX));
		position->v = WORDS_JOIN_XY_ZW(normalXY, zw);
		if (*(const u8 *)&settings.Wide) {
			register s128 wideZW __asm__("$2");
			register s128 wideXY __asm__("$3");
			register int wideLo __asm__("$6");
			register int wideHi __asm__("$7");
			register s128 wideX __asm__("$2") = WORDS_CONST_FLOAT_X(-2.6f);
			MMI_OP("pextlw %0, %1, %2" : "=r"(wideXY) : "r"(y), "r"(wideX));
			WORDS_CONST_PAIR(wideZW, wideLo, wideHi, 0xbf266666, 0);
			position->v = WORDS_JOIN_XY_ZW(wideXY, wideZW);
		}
		moby = Moby2dCreate(1, 0x23f7, *position);
		SwitchMobyToCoOpArmor(moby);
		SwitchArmor2(HeroSave.ArmorLevel);
		moby->bangles |= 0x1003;
		MobyTransitionSequence(moby, moby->pClass->seqs[menu.current], menu.current, 0.0f, 0);
		MB_SetMobyTeamTex(moby, 0);
		moby->alpha = 0;
		UpdateMobyAnim(moby);
		AnimEvaluateResolve(moby);
		PostUpdateMoby(moby);
		menu.switchDuration = 10;
		menu.step = 0.1f;
	}
}

extern "C" GAME_SECTION(MenuSkinScreen_Stop) void MenuSkinScreen_Stop(int)
{
	skin.state = 1;
	GuiMain_PlaySound(6);
	sound_KillById(30, 0);
	SwitchArmor(skin.armor[0]);
	if (!g_gameType && g_gameRules == 1)
		SwitchArmor2(skin.armor[1]);
	Moby2dReset();
}

extern "C" GAME_SECTION(MenuSkinScreen_Update2dMoby) void MenuSkinScreen_Update2dMoby()
{
	skinMenu_t &menu = skin;
	bool changed = false;
	MobyInstance *moby = Moby2dGetPtr(0);
	if (moby) {
		u32 c = (int)(FastSin(((gsFrame & 63) - 32) * 0.09817477f) * 32.0f + 96.0f);
		volatile int &glow = moby->glow_rgba;
		glow = (c << 24) | (c << 16) | (c << 8) | 0x80;
		moby->rot.z = FastSin(((gsFrame & 511) - 256) * 0.0122718463f) * 0.5f;
		if ((int)moby->animSeqT + 1 >= menu.frames - menu.blend) {
			int index = MB_rand(menu.count);
			if (index == menu.current) {
				if (!menu.repeated) {
					menu.repeated = true;
				} else {
					do {
						index = MB_rand(menu.count);
					} while (index == menu.current);
					menu.repeated = false;
				}
			}
			menu.current = index;
			menu.frames = moby->pClass->seqs[index]->frameCnt;
			int seq = menu.sequences[index];
			MobyTransitionSequence(moby, moby->pClass->seqs[seq], seq, 0.0f, menu.blend);
			changed = true;
		}
		UpdateMobyAnim(moby);
		AnimEvaluateResolve(moby);
		PostUpdateMoby(moby);
	}
	moby = Moby2dGetPtr(1);
	if (moby) {
		u32 c = (int)(FastSin(((gsFrame & 63) - 32) * 0.09817477f) * 32.0f + 96.0f);
		volatile int &glow = moby->glow_rgba;
		glow = (c << 24) | (c << 16) | (c << 8) | 0x80;
		moby->rot.z = FastSin(((gsFrame & 511) - 256) * 0.0122718463f) * 0.5f;
		if (changed) {
			int seq = menu.sequences[menu.current];
			MobyTransitionSequence(moby, moby->pClass->seqs[seq], seq, 0.0f, menu.blend);
		}
		UpdateMobyAnim(moby);
		AnimEvaluateResolve(moby);
		PostUpdateMoby(moby);
	}
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004DBA88,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddu $2, $2, $5\n"
	"\tnop\n");

#undef SKIN_PANEL
