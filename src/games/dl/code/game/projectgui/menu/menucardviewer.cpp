#include "common.h"
#include "game_section.h"
#include "menucallbacks.h"

#include "projectgui/imagebuffer.h"
#include "../controls/ctllist.h"
#include "../../mobyutil.h"
#include "../../wad.h"

typedef struct cardViewer {
	/* 0x000 */ int state;
	/* 0x004 */ int flags;
	/* 0x008 */ int unknown;
	/* 0x00c */ ctlListItem_t items[9];
	/* 0x0e4 */ CtlList list;
	/* 0x150 */ DataSourceImageBuffer *background;
	/* 0x154 */ DataSourceImageBuffer *overlay;
	/* 0x158 */ DataSourceImageBuffer *portrait;
	/* 0x15c */ u8 reserved;
	/* 0x15d */ u8 reset;
	/* 0x160 */ float speed;
	/* 0x164 */ int unknown164;
} cardViewer_t;

typedef struct viewerCard {
	/* 0x00 */ u8 enabled;
	/* 0x04 */ int id;
	/* 0x08 */ MobyInstance *moby;
	/* 0x0c */ int image;
	/* 0x10 */ char *name;
	/* 0x14 */ char *text1;
	/* 0x18 */ char *text2;
	/* 0x1c */ char *text3;
	/* 0x20 */ char *text4;
} viewerCard_t;

extern cardViewer_t views[1] __asm__("D_322FC8");
extern char cardTitle[48] __asm__("D_322F98");
extern const char titleFormat[] __asm__("D_21FC88");
extern HANDLE_ID MenuCardViewer_Screen __asm__("MenuCardViewer_Screen");
extern viewerCard_t MenuCardViewer_CardList[9] __asm__("MenuCardViewer_CardList");
extern int ST_ActiveExterminatorCard __asm__("ST_ActiveExterminatorCard");
extern int gsFrame __asm__("gsFrame") GAME_GP_DATA;
extern wadinfo g_wad __asm__("D_001C2040");
extern "C" {
	void FastMemSet(void *, int, int);
	void MenuCardViewer_Back();
	void MenuCardViewer_SystemCancel();
	void MenuCardViewer_CreateWidgets();
	void MenuCardViewer_ClearWidgets();
	void MenuCardViewer_HandleInput();
	void MenuCardViewer_UpdateCardList();
	void MenuCardViewer_UpdateCard();
	void MenuCardViewer_SetupCards();
	void MenuCardViewer_ChangeCard(bool);
	void MenuCardViewer_ChangeRotate(int);
	void MenuCardViewer_UpdateRotate();
	void MenuCardViewer_Update2dMoby();
	void MenuCardViewer_Setup2dMoby();
	void MenuCardViewer_Shutdown2dMoby();
	int MenuCardViewer_GetCardFocus();
	void GuiSupport_ShowCursor(int, int);
	void GuiSupport_HideCursor(int, int);
	void GuiSupport_SetFrameTarget___dupe2(int, int, int);
	void GuiSupport_ShowFrames(int, int);
	void GuiMenu_StartNextScreen(int);
	int GuiMain_GetMenuCommand(int);
	void PIB_DropImage(DataSourceImageBuffer *);
	DataSourceImageBuffer *PIB_GetImage(fileblock *, int);
	char *msg_string(int);
	int sprintf(char *, const char *, ...);
	int GuiMain_GetBaseFrame(int);
	MobyInstance *Moby2dCreate(int, int, vec4 &);
	bool ST_CalculateExterminatorCardVisibility(int, int *, int *);
	void Moby2dReset();
	void Moby2dSetWindow(int, int, int, int);
	float FastAddRots(float, float);
	float FastSin(float);
	void UpdateMobyAnim(MobyInstance *);
	void AnimEvaluateResolve(MobyInstance *);
	void PostUpdateMoby(MobyInstance *);
}

// Panel contains just its HANDLE_ID on EE. Naming the handle directly
// keeps SN from caching the screen address across widget calls.
#define CARD_VIEW_PANEL ((Panel *)&MenuCardViewer_Screen)

static inline int cardCount(CtlList &list)
{
	return list.m_iCount;
}

static inline ctlListItem_t *cardItem(CtlList &list, int index)
{
	if (index < 0)
		index = list.m_iFocus;
	if (index < 0)
		return 0;
	return &list.m_vItems[index];
}

extern "C" {
	void Init___dupe34(GuiState &);
	void Deinit___dupe35(GuiState &);
	void Update___dupe97(GuiState &);
	extern GuiState menuCardViewerState __asm__("D_00322F80");
	int menuCardViewerStateReady __asm__("D_221B84") GAME_GP_DATA = 0;
}

extern "C" GAME_SECTION(GetMenuCardViewerState) GuiState &GetMenuCardViewerState()
{
	if (!menuCardViewerStateReady) {
		initScreenState(&menuCardViewerState, Init___dupe34, Deinit___dupe35, Update___dupe97, 0, 0);
		register int ready __asm__("$3") = 1;
		menuCardViewerStateReady = ready;
	}
	return menuCardViewerState;
}

extern "C" GAME_SECTION(MenuCardViewer_Init) void MenuCardViewer_Init()
{
	FastMemSet(views, 0, sizeof(views));
}

extern "C" GAME_SECTION(MenuCardViewer_Start) void MenuCardViewer_Start(int)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas(0);
	ResetState(GetMenuCardViewerState());
	StartThread___dupe3(GetMenuCardViewerState());
	SetCurrentCanvas(previous);
	GuiMain_PlaySound(5);
	MenuCardViewer_Setup2dMoby();
}

extern "C" GAME_SECTION(MenuCardViewer_Stop) void MenuCardViewer_Stop(int player)
{
	views[player].state = 1;
	GuiMain_PlaySound(6);
	MenuCardViewer_Shutdown2dMoby();
}

extern "C" GAME_SECTION(Init___dupe34) void Init___dupe34(GuiState &)
{
	int player = GetCurrentCanvas();
	cardViewer_t &view = views[player];
	MenuCardViewer_CreateWidgets();
	view.state = 0;
	view.list.Create(view.items, 9, 0, 0, 0);
	view.speed = 3.14159265f / 128.0f;
	GuiSupport_HideCursor(player, 0);
	GuiSupport_SetFrameTarget___dupe2(player, 0, Panel_Element(CARD_VIEW_PANEL, 18));
	GuiSupport_ShowFrames(player, 1);
	view.list.Clear();
	view.flags = 7;
}

extern "C" GAME_SECTION(Deinit___dupe35) void Deinit___dupe35(GuiState &)
{
	cardViewer_t &view = views[GetCurrentCanvas()];
	view.flags = 0;
	MenuCardViewer_ClearWidgets();
	GuiSupport_ShowCursor(GetCurrentCanvas(), 0);
	GuiMenu_StartNextScreen(0);
}

extern "C" GAME_SECTION(Update___dupe97) void Update___dupe97(GuiState &state)
{
	cardViewer_t &view = views[GetCurrentCanvas()];
	switch (view.state) {
	case 0:
		view.state = 2;
		break;
	case 2:
		MenuCardViewer_HandleInput();
		break;
	case 1:
		ExitState(&state);
		break;
	}
	if (view.flags & 1)
		MenuCardViewer_UpdateCardList();
	if (view.flags & 2)
		MenuCardViewer_UpdateCard();
	MenuCardViewer_UpdateRotate();
	MenuCardViewer_Update2dMoby();
}

extern "C" GAME_SECTION(MenuCardViewer_HandleInput) void MenuCardViewer_HandleInput()
{
	bool previous = false;
	switch (GuiMain_GetMenuCommand(6)) {
	case 7:
		previous = true;
		// Fall through.
	case 8:
		MenuCardViewer_ChangeCard(previous);
		break;
	case 5:
		MenuCardViewer_ChangeRotate(2);
		break;
	case 6:
		MenuCardViewer_ChangeRotate(1);
		break;
	case 1:
		MenuCardViewer_ChangeRotate(3);
		break;
	case 3:
		MenuCardViewer_ChangeRotate(4);
		break;
	case 2:
		MenuCardViewer_Back();
		break;
	case 13:
		MenuCardViewer_SystemCancel();
		break;
	}
}

extern "C" GAME_SECTION(MenuCardViewer_Back) void MenuCardViewer_Back()
{
	GuiMenu_PopScreen(0);
}

extern "C" GAME_SECTION(MenuCardViewer_SystemCancel) void MenuCardViewer_SystemCancel()
{
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuCardViewer_CreateWidgets) void MenuCardViewer_CreateWidgets()
{
	int player = GetCurrentCanvas();
	cardViewer_t *view = &views[player];
	Panel_Create(CARD_VIEW_PANEL, 57, -1);
	SetCanvasLayer(15, MenuCardViewer_Screen);
	Panel_SetFrame(CARD_VIEW_PANEL, GuiMain_GetBaseFrame(player), -1);
	sprintf(cardTitle, titleFormat, msg_string(0x3265), msg_string(0x2350));
	SetText(Panel_Element(CARD_VIEW_PANEL, 6), msg_string(0x2350));
	SetColor(Panel_Element(CARD_VIEW_PANEL, 6), 0x80808080);
	SetText(Panel_Element(CARD_VIEW_PANEL, 5), msg_string(0x3273));
	SetColor(Panel_Element(CARD_VIEW_PANEL, 5), 0x80808080);
	SetText(Panel_Element(CARD_VIEW_PANEL, 11), msg_string(0x3240));
	SetText(Panel_Element(CARD_VIEW_PANEL, 15), msg_string(0x3241));
	SetText(Panel_Element(CARD_VIEW_PANEL, 13), msg_string(0x3242));
	SetText(Panel_Element(CARD_VIEW_PANEL, 14), msg_string(0x3243));
	view->overlay = PIB_GetImage(&g_wad.hud.gui_plates[4], -1);
	SetTexture(Panel_Element(CARD_VIEW_PANEL, 3), 1);
	SetRectangleDataSource(Panel_Element(CARD_VIEW_PANEL, 3), *view->overlay);
	view->background = PIB_GetImage(&g_wad.hud.gui_plates[5], -1);
	SetTexture(Panel_Element(CARD_VIEW_PANEL, 1), 1);
	SetRectangleDataSource(Panel_Element(CARD_VIEW_PANEL, 1), *view->background);
	SetTexture(Panel_Element(CARD_VIEW_PANEL, 4), 1);
}

extern "C" GAME_SECTION(MenuCardViewer_ClearWidgets) void MenuCardViewer_ClearWidgets()
{
	cardViewer_t &view = views[GetCurrentCanvas()];
	ClearCanvasLayer(15);
	if (view.portrait) {
		PIB_DropImage(view.portrait);
		view.portrait = 0;
	}
	if (view.overlay) {
		PIB_DropImage(view.overlay);
		view.overlay = 0;
	}
	if (view.background) {
		PIB_DropImage(view.background);
		view.background = 0;
	}
}

extern "C" GAME_SECTION(MenuCardViewer_UpdateCardList) void MenuCardViewer_UpdateCardList()
{
	cardViewer_t &view = views[GetCurrentCanvas()];
	MenuCardViewer_SetupCards();
	view.list.Clear();
	for (int i = 0; i < 9; ++i) {
		if (MenuCardViewer_CardList[i].enabled)
			view.list.Insert(&MenuCardViewer_CardList[i], -1);
	}
	if (cardCount(view.list) > 0)
		view.list.SetFocus(MenuCardViewer_GetCardFocus());
	view.flags |= 2;
	view.flags &= ~1;
}

extern "C" GAME_SECTION(MenuCardViewer_SetupCards) void MenuCardViewer_SetupCards()
{
	register int thirdImage __asm__("$21") = 2;
	MenuCardViewer_CardList[0].id = 0x26fa;
	MenuCardViewer_CardList[0].name = msg_string(0x3247);
	MenuCardViewer_CardList[0].text3 = msg_string(0x3259);
	MenuCardViewer_CardList[0].text4 = msg_string(0x325f);
	MenuCardViewer_CardList[0].text1 = msg_string(0x324d);
	MenuCardViewer_CardList[0].text2 = msg_string(0x3253);
	MenuCardViewer_CardList[0].image = 4;
	MenuCardViewer_CardList[1].id = 0x26fb;
	MenuCardViewer_CardList[1].name = msg_string(0x3246);
	MenuCardViewer_CardList[1].text3 = msg_string(0x3258);
	MenuCardViewer_CardList[1].text4 = msg_string(0x325e);
	MenuCardViewer_CardList[1].text1 = msg_string(0x324c);
	MenuCardViewer_CardList[1].text2 = msg_string(0x3252);
	MenuCardViewer_CardList[1].image = 3;
	MenuCardViewer_CardList[2].id = 0x26fc;
	MenuCardViewer_CardList[2].name = msg_string(0x3245);
	MenuCardViewer_CardList[2].text3 = msg_string(0x3257);
	MenuCardViewer_CardList[2].text4 = msg_string(0x325d);
	MenuCardViewer_CardList[2].text1 = msg_string(0x324b);
	MenuCardViewer_CardList[2].text2 = msg_string(0x3251);
	MenuCardViewer_CardList[2].image = thirdImage;
	register int lastCard __asm__("$21") = 5;
	MenuCardViewer_CardList[3].id = 0x26fd;
	MenuCardViewer_CardList[3].name = msg_string(0x3244);
	MenuCardViewer_CardList[3].text3 = msg_string(0x3256);
	MenuCardViewer_CardList[3].text4 = msg_string(0x325c);
	MenuCardViewer_CardList[3].text1 = msg_string(0x324a);
	MenuCardViewer_CardList[3].text2 = msg_string(0x3250);
	MenuCardViewer_CardList[3].image = 1;
	MenuCardViewer_CardList[4].id = 0x26fe;
	MenuCardViewer_CardList[4].name = msg_string(0x3249);
	MenuCardViewer_CardList[4].text3 = msg_string(0x325b);
	MenuCardViewer_CardList[4].text4 = msg_string(0x3261);
	MenuCardViewer_CardList[4].text1 = msg_string(0x324f);
	MenuCardViewer_CardList[4].text2 = msg_string(0x3255);
	MenuCardViewer_CardList[4].image = 6;
	MenuCardViewer_CardList[5].id = 0x2716;
	MenuCardViewer_CardList[5].name = msg_string(0x3248);
	MenuCardViewer_CardList[5].text3 = msg_string(0x325a);
	MenuCardViewer_CardList[5].text4 = msg_string(0x3260);
	MenuCardViewer_CardList[5].text1 = msg_string(0x324e);
	MenuCardViewer_CardList[5].text2 = msg_string(0x3254);
	MenuCardViewer_CardList[5].image = lastCard;
	vec4 position;
	s128 xy, zw;
	int x, y, z, w;
	WORDS_CONST_PAIR(xy, x, y, 0xbf933333, 0x3ccccccd);
	WORDS_CONST_PAIR(zw, z, w, 0x3c23d70a, 0);
	position.v = wordsJoinXyZw(xy, zw);
	for (int i = 0; i <= lastCard; ++i) {
		viewerCard_t &card = MenuCardViewer_CardList[i];
		int id = card.id;
		MobyInstance *moby = Moby2dCreate(i, id, position);
		if (moby) {
			card.moby = moby;
			moby->alpha = 0;
		}
		int acquired = card.enabled;
		int checked = 0;
		card.enabled = ST_CalculateExterminatorCardVisibility(id, &acquired, &checked);
	}
}

extern "C" GAME_SECTION(MenuCardViewer_ChangeCard) void MenuCardViewer_ChangeCard(bool prev)
{
	cardViewer_t &view = views[GetCurrentCanvas()];
	if (cardCount(view.list) > 0) {
		if (prev)
			view.list.FocusPrev();
		else
			view.list.FocusNext();
		GuiMain_PlaySound(0);
		view.flags |= 2;
	}
}

extern "C" GAME_SECTION(MenuCardViewer_UpdateCard) void MenuCardViewer_UpdateCard()
{
	cardViewer_t &view = views[GetCurrentCanvas()];
	if (cardCount(view.list) > 0) {
		viewerCard_t *card = (viewerCard_t *)cardItem(view.list, -1)->pData;
		SetText(Panel_Element(CARD_VIEW_PANEL, 9), card->name);
		SetText(Panel_Element(CARD_VIEW_PANEL, 16), card->text1);
		SetText(Panel_Element(CARD_VIEW_PANEL, 12), card->text2);
		SetText(Panel_Element(CARD_VIEW_PANEL, 17), card->text3);
		SetText(Panel_Element(CARD_VIEW_PANEL, 10), card->text4);
		if (view.portrait) {
			PIB_DropImage(view.portrait);
			view.portrait = 0;
		}
		view.portrait = PIB_GetImage(&g_wad.hud.character_cards[card->image], -1);
		SetRectangleDataSource(Panel_Element(CARD_VIEW_PANEL, 4), *view.portrait);
		for (int i = 0; i < 6; ++i) {
			MobyInstance *moby = MenuCardViewer_CardList[i].moby;
			moby->alpha = 0;
			UpdateMobyAnim(moby);
			AnimEvaluateResolve(moby);
			PostUpdateMoby(moby);
		}
		card->moby->alpha = 0x80;
		UpdateMobyAnim(card->moby);
		AnimEvaluateResolve(card->moby);
		PostUpdateMoby(card->moby);
	}
	view.flags &= ~2;
}

extern "C" GAME_SECTION(MenuCardViewer_GetCardFocus) int MenuCardViewer_GetCardFocus()
{
	cardViewer_t &view = views[GetCurrentCanvas()];
	int id = ST_ActiveExterminatorCard;
	for (int i = 0; i < cardCount(view.list); ++i) {
		viewerCard_t *card = (viewerCard_t *)cardItem(view.list, i)->pData;
		if (card->id == id)
			return i;
	}
	return 0;
}

extern "C" GAME_SECTION(MenuCardViewer_Setup2dMoby) void MenuCardViewer_Setup2dMoby()
{
	Moby2dReset();
	Moby2dSetWindow(29, 260, 30, 290);
}

extern "C" GAME_SECTION(MenuCardViewer_Update2dMoby) void MenuCardViewer_Update2dMoby()
{
	cardViewer_t &view = views[GetCurrentCanvas()];
	if (!cardCount(view.list))
		return;
	viewerCard_t *card = (viewerCard_t *)cardItem(view.list, -1)->pData;
	if (!card)
		return;
	MobyInstance *moby = card->moby;
	if (moby) {
		u32 value = (int)(FastSin(((gsFrame & 63) - 32) * (3.14159265f / 32.0f)) * 32.0f + 96.0f);
		moby->glow_rgba = (value << 24) | (value << 16) | (value << 8) | 0x80;
		UpdateMobyAnim(moby);
		AnimEvaluateResolve(moby);
		PostUpdateMoby(moby);
	}
}

extern "C" GAME_SECTION(MenuCardViewer_ChangeRotate) void MenuCardViewer_ChangeRotate(int action)
{
	cardViewer_t &view = views[GetCurrentCanvas()];
	float limit = 3.14159265f / 32.0f;
	float step = 3.14159265f / 128.0f;
	switch (action) {
	case 1:
		view.speed += step;
		if (view.speed > limit)
			view.speed = limit;
		break;
	case 2:
		view.speed -= step;
		if (view.speed < -limit)
			view.speed = -limit;
		break;
	case 3:
		view.speed = 0.0f;
		break;
	case 4:
		view.reset = true;
		view.speed = 0.0f;
		for (int i = 0; i < 6; ++i) {
			MobyInstance *moby = MenuCardViewer_CardList[i].moby;
			if (moby) {
				moby->rot.z = 0.0f;
				UpdateMobyAnim(moby);
				AnimEvaluateResolve(moby);
				PostUpdateMoby(moby);
			}
		}
		break;
	}
}

extern "C" GAME_SECTION(MenuCardViewer_UpdateRotate) void MenuCardViewer_UpdateRotate()
{
	cardViewer_t &view = views[GetCurrentCanvas()];
	for (int i = 0; i < 6; ++i) {
		MobyInstance *moby = MenuCardViewer_CardList[i].moby;
		if (moby) {
			moby->rot.z = FastAddRots(moby->rot.z, view.speed);
			UpdateMobyAnim(moby);
			AnimEvaluateResolve(moby);
			PostUpdateMoby(moby);
		}
	}
}

extern "C" GAME_SECTION(MenuCardViewer_Shutdown2dMoby) void MenuCardViewer_Shutdown2dMoby()
{
	Moby2dReset();
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004DCBA0,
	"\taddu $2, $2, $5\n"
	"\tnop\n");

#undef CARD_VIEW_PANEL
