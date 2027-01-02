#include "common.h"
#include "game_section.h"
#include "menucallbacks.h"
#include "../imagebuffer.h"
#include "guber/Hero.h"
#include "guber/GadgetBox.h"
#include "gameglobals.h"
#include "stats.h"
#include "mobyanim_c.h"
extern int gsFrame __asm__("gsFrame");
extern u8 MobyClassLookup[] __asm__("MobyClassLookup");
extern u8 alternateView[] __asm__("D_171DEB");
extern "C" {

	int Bot_GetCurrentHead(int);
	int Bot_GetCurrentPaintjob(int);
	void Moby2dSetWindow(int, int, int, int);
	MobyInstance *Moby2dCreate(int, int, vec4 &);
	void MB_AttachMobyToJoint(MobyInstance *, MobyInstance *, int, int);
	void MobyTransitionSequence(MobyInstance *, MobySeq *, int, float, int);
	void UpdateMobyAnim(void *);
	void AnimEvaluateResolve(MobyInstance *);
	void PostUpdateMoby(void *);
	float FastSin(float);
	void MenuEquipment_SwitchToHead(MobyInstance *, MobyInstance *, int);
	void MenuEquipment_SwitchToPaintJob(MobyInstance *, int);
	void MB_SetMobyTeamTex(MobyInstance *, int);
	int MB_rand(int);
}
extern hudwad hud __asm__("D_001CD480");
extern wadinfo g_wad __asm__("D_001C2040");
extern char emptyText[] __asm__("D_21FA90");
extern "C" {
	void MenuEquipment_SetupPlayerSlots(int);
	int MenuEquipment_GetGadgetDefIcon(int);
	int MenuEquipment_GetGadgetDefPlate(int);
	char *MenuEquipment_GetGadgetDefName(int);
	char *MenuEquipment_GetGadgetDefDescription(int);
	DataSourceImageBuffer *PIB_GetImage(fileblock *, int);
	void GuiSupport_HideCursor(int, int);
	void Create___dupe3(int *, int, int);
	void SetFrame(int *, float, int);
	int GuiMain_GetBaseFrame(int);
}

typedef struct equipmentPlayer {
	/* 0x00 */ int state;
	/* 0x04 */ int cursor;
	/* 0x08 */ int updates;
	/* 0x0c */ DataSourceImageBuffer *images[5];
	/* 0x20 */ MobyInstance *ratchet;
	/* 0x24 */ MobyInstance *body;
	/* 0x28 */ MobyInstance *head;
	/* 0x2c */ u8 unknown[12];
	/* 0x38 */ int armor;
	/* 0x3c */ u8 flag;
	/* 0x40 */ int sequences[4];
	/* 0x50 */ int frames;
	/* 0x54 */ int sequence;
	/* 0x58 */ int sequenceCount;
	/* 0x5c */ int transition;
	/* 0x60 */ u8 repeated;
} equipmentPlayer_t;

extern equipmentPlayer_t players[4] __asm__("D_0030EAA0");
extern int screen __asm__("MenuEquipment_Screen");
extern int gadgetIDs[12] __asm__("D_3D2708");
extern int icons[12] __asm__("D_3D2738");
extern int frames[12] __asm__("D_3D2768");
extern int plates[12] __asm__("D_0030EA70");
extern u32 missionFlags[] __asm__("D_171C14");
extern ArmorLoadDef ArmorLoad __asm__("ArmorLoad");
int botIDsReady __asm__("D_221914") GAME_GP_DATA = 0;
int platesReady __asm__("D_221918") GAME_GP_DATA = 0;

extern "C" {
	extern int g_gameType;
	extern int g_gameRules;
	extern int Level;
	extern int mf_activeMissionIndex;
	extern _HeroSave HeroSave;
	Hero *GB_GetLocalHeroFromSlot(int);
	int GetGadgetLevel(GadgetBox *, int);
	bool HasGadget(GadgetBox *, int);
	Bot_Communication *Bot_GetGlobalComm();
	bool Bot_HasAbility(int);
	BotAbility *Bot_GetAbilityDef(u32);
	void GuiMain_SetupReward(ST_MissionRewardData *);
	void LoadBotTextures(int);
	void SwitchArmor(int);
	void Moby2dReset();
	char *msg_string(int);
	int Element(int *, int);
	void GuiSupport_SetCursorTarget___dupe2(int, int, int, bool);
	void GuiSupport_SetFrameTarget___dupe2(int, int, int);
	void GuiSupport_ShowFrames(int, int);
	void GuiSupport_ShowCursors(int, int);
	void GuiSupport_AttachCursor(int, int, int, int, bool);
	void GuiSupport_DetachCursor(int, int, int, bool);
	void PIB_DropImage(DataSourceImageBuffer *);
	void GuiMenu_StartNextScreen(int);
	int GuiMain_GetMenuCommand(int);
	bool GuiMain_CursorPrev(int &, int, bool (*)(int));
	bool GuiMain_CursorNext(int &, int, bool (*)(int));
	void MenuEquipment_HandleInput();
	void MenuEquipment_UpdateEquipmentInfo();
	void MenuEquipment_Update2dMoby();
	void MenuEquipment_Setup2dMoby();
	void MenuEquipment_End2dMoby();
	void MenuEquipment_SystemCancel();
	void MenuEquipment_ClearWidgets();
	void MenuEquipment_CreateWidgets();
	void MenuEquipment_SetupRatchetArmor();
	void MenuEquipment_SetupSlots();
	void MenuEquipment_Select(int);
	void MenuEquipment_Advance(int);
	void MenuEquipment_SwitchToRatchetMoby(bool);
	bool MenuEquipment_HasGadget(int);
	int MenuEquipment_GetGadgetID(int);
	int MenuEquipment_GetSlotGadget(int);
	int MenuEquipment_GetBotGadgetPlate(int);
	int MenuEquipment_GetWrenchIcon();
	int MenuEquipment_GetWrenchPlate();
	char *MenuEquipment_GetWrenchName();
	char *MenuEquipment_GetWrenchDescription();
}

extern "C" {
	void Init___dupe20(GuiState &);
	void Deinit___dupe21(GuiState &);
	void Update___dupe83(GuiState &);
	extern GuiState menuEquipmentState0 __asm__("D_0030E9F0");
	int menuEquipmentState0Ready __asm__("D_221904") GAME_GP_DATA = 0;
	extern GuiState menuEquipmentState1 __asm__("D_0030EA08");
	int menuEquipmentState1Ready __asm__("D_221908") GAME_GP_DATA = 0;
	extern GuiState menuEquipmentState2 __asm__("D_0030EA20");
	int menuEquipmentState2Ready __asm__("D_22190C") GAME_GP_DATA = 0;
	extern GuiState menuEquipmentState3 __asm__("D_0030EA38");
	int menuEquipmentState3Ready __asm__("D_221910") GAME_GP_DATA = 0;
	extern GuiState *menuEquipmentStateTable[4] __asm__("D_21FA80");
}

extern "C" GAME_SECTION(GetMenuEquipmentState) GuiState &GetMenuEquipmentState(int index)
{
	if (!menuEquipmentState0Ready) {
		initScreenState(&menuEquipmentState0, Init___dupe20, Deinit___dupe21, Update___dupe83, 0, 0);
		register int ready __asm__("$3") = 1;
		menuEquipmentState0Ready = ready;
	}
	if (!menuEquipmentState1Ready) {
		initScreenState(&menuEquipmentState1, Init___dupe20, Deinit___dupe21, Update___dupe83, 0, 0);
		register int ready __asm__("$3") = 1;
		menuEquipmentState1Ready = ready;
	}
	if (!menuEquipmentState2Ready) {
		initScreenState(&menuEquipmentState2, Init___dupe20, Deinit___dupe21, Update___dupe83, 0, 0);
		register int ready __asm__("$3") = 1;
		menuEquipmentState2Ready = ready;
	}
	if (!menuEquipmentState3Ready) {
		initScreenState(&menuEquipmentState3, Init___dupe20, Deinit___dupe21, Update___dupe83, 0, 0);
		register int ready __asm__("$3") = 1;
		menuEquipmentState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, menuEquipmentStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(MenuEquipment_Init) void MenuEquipment_Init()
{
	FastMemSet(players, 0, sizeof(players));
}

extern "C" GAME_SECTION(MenuEquipment_Start) void MenuEquipment_Start(int player)
{
	int old = GetCurrentCanvas();
	SetCurrentCanvas(player);
	ResetState(GetMenuEquipmentState(player));
	StartThread___dupe3(GetMenuEquipmentState(player));
	SetCurrentCanvas(old);
	GuiMain_PlaySound(5);
	MenuEquipment_Setup2dMoby();
}

extern "C" GAME_SECTION(MenuEquipment_Stop) void MenuEquipment_Stop(int player)
{
	players[player].state = 2;
	GuiMain_PlaySound(6);
	MenuEquipment_End2dMoby();
}

extern "C" GAME_SECTION(Init___dupe20) void Init___dupe20(GuiState &)
{
	int player = GetCurrentCanvas();
	equipmentPlayer_t &data = players[player];
	data.state = 1;
	data.cursor = -1;
	MenuEquipment_CreateWidgets();
	MenuEquipment_SetupRatchetArmor();
	MenuEquipment_SetupSlots();
	GuiSupport_SetFrameTarget___dupe2(player, 0, Element(&screen, 34));
	GuiSupport_ShowFrames(player, 1);
	int container = screen;
	GuiSupport_AttachCursor(player, 0, container, Element(&screen, 34), false);
	if (data.cursor >= 0)
		GuiSupport_ShowCursors(player, 1);
	MenuEquipment_Select(data.cursor);
	data.updates = 1;
}

extern "C" GAME_SECTION(MenuEquipment_SetupSlots) void MenuEquipment_SetupSlots()
{
	int player = GetCurrentCanvas();
	equipmentPlayer_t &data = players[player];
	if (!g_gameType && g_gameRules == 1) {
		SetTexture(Element(&screen, 53), 1);
		data.images[4] = PIB_GetImage(&g_wad.hud.equip_plate, -1);
		SetRectangleDataSource(Element(&screen, 53), *data.images[4]);
		SetVisibility(Element(&screen, 53), true);
	} else {
		SetVisibility(Element(&screen, 53), false);
	}
	for (int i = 0; i < 8; ++i) {
		if (MenuEquipment_HasGadget(i)) {
			SetVisibility(Element(&screen, icons[i]), true);
			if (!g_gameType && g_gameRules == 1 && i < 4) {
				SetColor(Element(&screen, icons[i]), 0x80404040);
				SetTexture(Element(&screen, icons[i]), 0x754b);
			} else {
				if (data.cursor < 0)
					data.cursor = i;
				SetColor(Element(&screen, icons[i]), 0x80808080);
				SetTexture(Element(&screen, icons[i]), MenuEquipment_GetGadgetDefIcon(i));
			}
		} else {
			SetVisibility(Element(&screen, icons[i]), false);
		}
	}
	if (data.cursor < 0)
		data.cursor = 8;
	MenuEquipment_SetupPlayerSlots(player);
}

extern "C" GAME_SECTION(MenuEquipment_SetupPlayerSlots) void MenuEquipment_SetupPlayerSlots(int player)
{
	equipmentPlayer_t &data = players[player];
	ST_MissionRewardData reward;
	reward.iType = ST_RWRD_ARMOR;
	reward.iSubType = data.armor;
	GuiMain_SetupReward(&reward);
	SetColor(Element(&screen, icons[8]), 0x80808080);
	SetTexture(Element(&screen, icons[8]), reward.iIcon);
	SetVisibility(Element(&screen, icons[8]), true);
	SetColor(Element(&screen, icons[9]), 0x80808080);
	SetTexture(Element(&screen, icons[9]), MenuEquipment_GetWrenchIcon());
	SetVisibility(Element(&screen, icons[9]), true);
	Hero *hero = GB_GetLocalHeroFromSlot(player);
	if (HasGadget(hero->pGadgetBox, 17)) {
		SetColor(Element(&screen, icons[10]), 0x80808080);
		SetTexture(Element(&screen, icons[10]), GadgetBox::GetGadgetDef(17, 0).icon);
		SetVisibility(Element(&screen, icons[10]), true);
	} else {
		SetVisibility(Element(&screen, icons[10]), false);
	}
	if (HasGadget(hero->pGadgetBox, 18)) {
		SetColor(Element(&screen, 51), 0x80808080);
		SetTexture(Element(&screen, 51), GadgetBox::GetGadgetDef(18, 0).icon);
		SetVisibility(Element(&screen, 51), true);
	} else {
		SetVisibility(Element(&screen, icons[11]), false);
	}
}

extern "C" GAME_SECTION(Deinit___dupe21) void Deinit___dupe21(GuiState &)
{
	int player = GetCurrentCanvas();
	equipmentPlayer_t &data = players[player];
	data.updates = 0;
	GuiSupport_DetachCursor(player, 0, screen, false);
	MenuEquipment_ClearWidgets();
	if (data.images[1]) {
		PIB_DropImage(data.images[1]);
		data.images[1] = 0;
	}
	if (data.images[0]) {
		PIB_DropImage(data.images[0]);
		data.images[0] = 0;
	}
	if (data.images[2]) {
		PIB_DropImage(data.images[2]);
		data.images[2] = 0;
	}
	if (data.images[3]) {
		PIB_DropImage(data.images[3]);
		data.images[3] = 0;
	}
	if (data.images[4]) {
		PIB_DropImage(data.images[4]);
		data.images[4] = 0;
	}
	GuiMenu_StartNextScreen(player);
}

extern "C" GAME_SECTION(Update___dupe83) void Update___dupe83(GuiState &state)
{
	equipmentPlayer_t &data = players[GetCurrentCanvas()];
	switch (data.state) {
	case 1:
		data.state = 0;
		break;
	case 2:
		ExitState(&state);
		break;
	case 0:
		MenuEquipment_HandleInput();
		break;
	}
	if (data.updates & 1)
		MenuEquipment_UpdateEquipmentInfo();
	MenuEquipment_Update2dMoby();
}

extern "C" GAME_SECTION(MenuEquipment_UpdateEquipmentInfo) void MenuEquipment_UpdateEquipmentInfo()
{
	equipmentPlayer_t &data = players[GetCurrentCanvas()];
	if (data.cursor >= 0) {
		SetText(Element(&screen, 37), MenuEquipment_GetGadgetDefName(data.cursor));
		SetText(Element(&screen, 38), MenuEquipment_GetGadgetDefDescription(data.cursor));
		fileblock *image = &g_wad.hud.equip_large[MenuEquipment_GetGadgetDefPlate(data.cursor)];
		if (data.images[0]) {
			PIB_DropImage(data.images[0]);
			data.images[0] = 0;
		}
		data.images[0] = PIB_GetImage(image, -1);
		SetRectangleDataSource(Element(&screen, 15), *data.images[0]);
		data.updates &= ~1;
	}
}

extern "C" GAME_SECTION(MenuEquipment_Valid) bool MenuEquipment_Valid(int slot)
{
	if (!g_gameType && g_gameRules == 1 && slot < 4)
		return false;
	return MenuEquipment_HasGadget(slot);
}

extern "C" GAME_SECTION(MenuEquipment_Deselect) void MenuEquipment_Deselect(int slot)
{
	SetColor(Element(&screen, icons[slot]), 0x80808080);
}

extern "C" GAME_SECTION(MenuEquipment_Select) void MenuEquipment_Select(int slot)
{
	bool ratchet = true;
	if (g_gameType || g_gameRules != 1)
		ratchet = slot >= 8;
	MenuEquipment_SwitchToRatchetMoby(ratchet);
	int player = GetCurrentCanvas();
	GuiSupport_SetCursorTarget___dupe2(player, 0, Element(&screen, frames[slot]), false);
	SetColor(Element(&screen, icons[slot]), 0x80d0d0d0);
}

extern "C" GAME_SECTION(MenuEquipment_ToggleGadget) void MenuEquipment_ToggleGadget()
{
	GetCurrentCanvas();
}

extern "C" GAME_SECTION(MenuEquipment_HandleInput) void MenuEquipment_HandleInput()
{
	int player = GetCurrentCanvas();
	switch (GuiMain_GetMenuCommand(6)) {
	case 1: MenuEquipment_ToggleGadget(); break;
	case 2: GuiMenu_PopScreen(player); break;
	case 7: MenuEquipment_Advance(2); break;
	case 8: MenuEquipment_Advance(3); break;
	case 5: MenuEquipment_Advance(0); break;
	case 6: MenuEquipment_Advance(1); break;
	case 13: MenuEquipment_SystemCancel(); break;
	}
}

extern "C" GAME_SECTION(MenuEquipment_Advance) void MenuEquipment_Advance(int direction)
{
	equipmentPlayer_t &data = players[GetCurrentCanvas()];
	if (data.cursor >= 0) {
		MenuEquipment_Deselect(data.cursor);
		bool changed;
		switch (direction) {
		case 0:
			--data.cursor;
			changed = GuiMain_CursorPrev(data.cursor, 12, MenuEquipment_Valid);
			break;
		case 1:
			++data.cursor;
			changed = GuiMain_CursorNext(data.cursor, 12, MenuEquipment_Valid);
			break;
		case 3:
			changed = GuiMain_CursorNext(data.cursor, 12, MenuEquipment_Valid);
			break;
		case 2:
			changed = GuiMain_CursorPrev(data.cursor, 12, MenuEquipment_Valid);
			break;
		default: changed = false; break;
		}
		if (changed) {
			MenuEquipment_Select(data.cursor);
			GuiMain_PlaySound(15);
			data.updates |= 1;
		}
	}
}

extern "C" GAME_SECTION(MenuEquipment_SystemCancel) void MenuEquipment_SystemCancel()
{
	GuiMain_SetMainMenuSoundFlag();
	GuiMenu_CloseMenu(GetCurrentCanvas(), -1);
}

extern "C" GAME_SECTION(MenuEquipment_CreateWidgets) void MenuEquipment_CreateWidgets()
{
	int player = GetCurrentCanvas();
	equipmentPlayer_t &data = players[player];
	Create___dupe3(&screen, 34, -1);
	SetCanvasLayer(15, screen);
	SetFrame(&screen, GuiMain_GetBaseFrame(player), -1);
	SetText(Element(&screen, 36), msg_string(0x2350));
	SetText(Element(&screen, 35), msg_string(0x237a));
	SetTextAreaAutoScrollControl(Element(&screen, 38), true, true, true, false, false, false, false, 0);
	SetDropShadow(Element(&screen, 38), true);
	SetTextAreaScrollSpeeds(Element(&screen, 38), 0.00031f, 180, 10);
	for (int i = 0; i < 12; ++i)
		SetDropShadow(Element(&screen, icons[i]), true);
	SetTexture(Element(&screen, 16), 1);
	data.images[1] = PIB_GetImage(&g_wad.hud.equip_large[23], -1);
	SetRectangleDataSource(Element(&screen, 16), *data.images[1]);
	SetTexture(Element(&screen, 15), 1);
	if (data.cursor < 0) {
		data.images[0] = PIB_GetImage(&g_wad.hud.equip_large[0], -1);
		SetRectangleDataSource(Element(&screen, 15), *data.images[0]);
		GuiSupport_HideCursor(player, 0);
		SetText(Element(&screen, 37), emptyText);
		SetText(Element(&screen, 38), emptyText);
	}
	data.images[2] = PIB_GetImage(&hud.gui_plates[5], -1);
	SetTexture(Element(&screen, 1), 1);
	SetRectangleDataSource(Element(&screen, 1), *data.images[2]);
	data.images[3] = PIB_GetImage(&hud.gui_plates[4], -1);
	SetTexture(Element(&screen, 14), 1);
	SetRectangleDataSource(Element(&screen, 14), *data.images[3]);
}

extern "C" GAME_SECTION(MenuEquipment_ClearWidgets) void MenuEquipment_ClearWidgets()
{
	ClearCanvasLayer(15);
}

extern "C" GAME_SECTION(MenuEquipment_HasGadget) bool MenuEquipment_HasGadget(int slot)
{
	if (slot == 8 || slot == 9)
		return true;
	if (slot < 8) {
		if (!g_gameType && g_gameRules == 1) {
			Hero *hero = GB_GetLocalHeroFromSlot(GetCurrentCanvas());
			return HasGadget(hero->pGadgetBox, MenuEquipment_GetGadgetID(slot));
		}
		Bot_Communication *comm = Bot_GetGlobalComm();
		if (comm && !comm->pBot[0])
			return false;
		if (Level == 1 && !mf_activeMissionIndex && !(missionFlags[0] & 0x10000000))
			return false;
		return Bot_HasAbility(MenuEquipment_GetSlotGadget(slot));
	}
	Hero *hero = GB_GetLocalHeroFromSlot(GetCurrentCanvas());
	return HasGadget(hero->pGadgetBox, MenuEquipment_GetSlotGadget(slot));
}

extern "C" GAME_SECTION(MenuEquipment_GetGadgetDefIcon) int MenuEquipment_GetGadgetDefIcon(int slot)
{
	equipmentPlayer_t &data = players[GetCurrentCanvas()];
	if (slot == 8) {
		ST_MissionRewardData reward;
		reward.iType = ST_RWRD_ARMOR;
		reward.iSubType = data.armor;
		GuiMain_SetupReward(&reward);
		return reward.iIcon;
	}
	if (slot == 9)
		return MenuEquipment_GetWrenchIcon();
	if ((g_gameType || g_gameRules != 1) && slot < 8)
		return Bot_GetAbilityDef(MenuEquipment_GetSlotGadget(slot))->iconIndex;
	return GadgetBox::GetGadgetDef(MenuEquipment_GetGadgetID(slot), 0).icon;
}

extern "C" GAME_SECTION(MenuEquipment_GetWrenchIcon) int MenuEquipment_GetWrenchIcon()
{
	int icon = 0x75a9;
	Hero *hero = GB_GetLocalHeroFromSlot(GetCurrentCanvas());
	switch (GetGadgetLevel(hero->pGadgetBox, 1)) {
	case 0: break;
	case 1: icon = 0x75aa; break;
	case 2: icon = 0x75ab; break;
	case 3: icon = 0x75ad; break;
	}
	return icon;
}

extern "C" GAME_SECTION(MenuEquipment_GetGadgetDefDescription) char *MenuEquipment_GetGadgetDefDescription(int slot)
{
	equipmentPlayer_t &data = players[GetCurrentCanvas()];
	if (slot == 8) {
		int tags[] = { 0x32a8, 0x32a9, 0x32aa, 0x32ab, 0x32ac, 0x32ac };
		return msg_string(tags[data.armor]);
	}
	if (slot == 9)
		return MenuEquipment_GetWrenchDescription();
	if (g_gameType || g_gameRules != 1) {
		if (slot < 8)
			return msg_string(Bot_GetAbilityDef(MenuEquipment_GetSlotGadget(slot))->tagDesc);
		return msg_string(GadgetBox::GetGadgetDef(MenuEquipment_GetSlotGadget(slot), 0).description);
	}
	return msg_string(GadgetBox::GetGadgetDef(MenuEquipment_GetGadgetID(slot), 0).description);
}

extern "C" GAME_SECTION(MenuEquipment_GetWrenchDescription) char *MenuEquipment_GetWrenchDescription()
{
	Hero *hero = GB_GetLocalHeroFromSlot(GetCurrentCanvas());
	char *text = msg_string(-1);
	switch (GetGadgetLevel(hero->pGadgetBox, 1)) {
	case 0: text = msg_string(0x33b1); break;
	case 1: text = msg_string(0x33b2); break;
	case 2: text = msg_string(0x33b3); break;
	case 3: text = msg_string(0x33b4); break;
	default: text = msg_string(0x33b5); break;
	}
	return text;
}

extern "C" GAME_SECTION(MenuEquipment_GetGadgetDefName) char *MenuEquipment_GetGadgetDefName(int slot)
{
	equipmentPlayer_t &data = players[GetCurrentCanvas()];
	if (slot == 8) {
		ST_MissionRewardData reward;
		reward.iType = ST_RWRD_ARMOR;
		reward.iSubType = data.armor;
		GuiMain_SetupReward(&reward);
		return msg_string(reward.iName);
	}
	if (slot == 9)
		return MenuEquipment_GetWrenchName();
	if (g_gameType || g_gameRules != 1) {
		if (slot < 8)
			return msg_string(Bot_GetAbilityDef(MenuEquipment_GetSlotGadget(slot))->tagName);
		return msg_string(GadgetBox::GetGadgetDef(MenuEquipment_GetSlotGadget(slot), 0).quickSelectTag);
	}
	return msg_string(GadgetBox::GetGadgetDef(MenuEquipment_GetGadgetID(slot), 0).quickSelectTag);
}

extern "C" GAME_SECTION(MenuEquipment_GetWrenchName) char *MenuEquipment_GetWrenchName()
{
	Hero *hero = GB_GetLocalHeroFromSlot(GetCurrentCanvas());
	char *text = msg_string(-1);
	switch (GetGadgetLevel(hero->pGadgetBox, 1)) {
	case 0: text = msg_string(0x33a9); break;
	case 1: text = msg_string(0x33aa); break;
	case 2: text = msg_string(0x33ab); break;
	case 3: text = msg_string(0x33ac); break;
	default: text = msg_string(0x33ad); break;
	}
	return text;
}

extern "C" GAME_SECTION(MenuEquipment_GetGadgetDefPlate) int MenuEquipment_GetGadgetDefPlate(int slot)
{
	return MenuEquipment_GetBotGadgetPlate(slot);
}

extern "C" GAME_SECTION(MenuEquipment_GetSlotGadget) int MenuEquipment_GetSlotGadget(int slot)
{
	if (slot < 8) {
		int ability = 4;
		if (Bot_HasAbility(5))
			ability = 5;
		// Retained array and its compiler-generated initialization guard.
		static int ids[8] __asm__("__game_static_D_0030EA50_D_221914") = {1, 2, 3, ability, 6, 7, 8, 9};
		return ids[slot];
	}
	return MenuEquipment_GetGadgetID(slot);
}

extern "C" GAME_SECTION(MenuEquipment_GetArmorType) int MenuEquipment_GetArmorType(int armor)
{
	int plate = 10;
	switch (armor) {
	case 0: plate = 9; break;
	case 1: plate = 5; break;
	case 2: plate = 6; break;
	case 3: plate = 7; break;
	case 4: plate = 8; break;
	}
	return plate;
}

extern "C" GAME_SECTION(MenuEquipment_GetBotGadgetPlate) int MenuEquipment_GetBotGadgetPlate(int slot)
{
	equipmentPlayer_t &data = players[GetCurrentCanvas()];
	if (slot == 8)
		return MenuEquipment_GetArmorType(data.armor);
	if (slot == 9)
		return MenuEquipment_GetWrenchPlate();
	int plate = 11;
	if (Bot_HasAbility(5)) plate = 12;
	if (!platesReady) {
		register int end __asm__("$2") = 15;
		plates[0] = 16;
		plates[1] = 17;
		plates[2] = 14;
		plates[3] = plate;
		plates[4] = 1;
		plates[5] = 3;
		plates[6] = 4;
		plates[7] = 2;
		plates[8] = 9;
		plates[9] = 18;
		plates[10] = 13;
		plates[11] = end;
		platesReady = 1;
	}
	return plates[slot];
}

extern "C" GAME_SECTION(MenuEquipment_GetWrenchPlate) int MenuEquipment_GetWrenchPlate()
{
	return 18;
}

extern "C" GAME_SECTION(MenuEquipment_GetGadgetID) int MenuEquipment_GetGadgetID(int slot)
{
	if (slot == 8 || slot == 9)
		return -1;
	return gadgetIDs[slot];
}

extern "C" GAME_SECTION(MenuEquipment_SetupRatchetArmor) void MenuEquipment_SetupRatchetArmor()
{
	equipmentPlayer_t &data = players[GetCurrentCanvas()];
	data.armor = HeroSave.progressionArmorLevel;
	data.flag = false;
}

extern "C" GAME_SECTION(MenuEquipment_Setup2dMoby) void MenuEquipment_Setup2dMoby()
{
	equipmentPlayer_t &data = players[GetCurrentCanvas()];
	data.sequences[0] = 0;
	data.sequences[1] = 1;
	data.sequences[2] = 2;
	data.sequence = 0;
	data.sequenceCount = 3;
	data.transition = 10;
	data.repeated = 0;
	Moby2dReset();
	Moby2dSetWindow(27, 178, 50, 363);
	data.ratchet = 0;
	data.body = 0;
	data.head = 0;
	if (MobyClassLookup[0x23f7] != 0xff) {
		vec4 pos;
		register s128 xy __asm__("$2");
		register s128 zw __asm__("$7");
		register int x __asm__("$3");
		register int y __asm__("$4");
		register int z __asm__("$5");
		register int w __asm__("$6");
		WORDS_CONST_PAIR(xy, x, y, 0xc0000000, 0);
		WORDS_CONST_PAIR(zw, z, w, 0xbf19999a, 0);
		pos.v = WORDS_JOIN_XY_ZW(xy, zw);
		register int alternate __asm__("$4") = alternateView[0];
		if (alternate) {
			WORDS_CONST_PAIR(xy, x, y, 0xc0400000, 0);
			pos.v = WORDS_JOIN_XY_ZW(xy, zw);
		}
		data.ratchet = Moby2dCreate(0, 0x23f7, pos);
		int seq = data.sequences[data.sequence];
		MobyTransitionSequence(data.ratchet, data.ratchet->pClass->seqs[seq], seq, 0.0f, 0);
		data.frames = data.ratchet->pClass->seqs[seq]->frameCnt;
		data.ratchet->bangles |= 0x1003;
		MB_SetMobyTeamTex(data.ratchet, 1);
		UpdateMobyAnim(data.ratchet);
		AnimEvaluateResolve(data.ratchet);
		PostUpdateMoby(data.ratchet);
	}
	if (MobyClassLookup[0x268b] != 0xff) {
		vec4 pos;
		register s128 xy __asm__("$2");
		register s128 zw __asm__("$7");
		register int x __asm__("$3");
		register int y __asm__("$4");
		register int z __asm__("$5");
		register int w __asm__("$6");
		WORDS_CONST_PAIR(xy, x, y, 0xc0400000, 0);
		WORDS_CONST_PAIR(zw, z, w, 0xbf4ccccd, 0);
		register vec4 *ptr __asm__("$6") = &pos;
		pos.v = WORDS_JOIN_XY_ZW(xy, zw);
		register int alternate __asm__("$4") = alternateView[0];
		if (alternate) {
			WORDS_CONST_PAIR(xy, x, y, 0xc0500000, 0);
			pos.v = WORDS_JOIN_XY_ZW(xy, zw);
		}
		data.body = Moby2dCreate(1, 0x268b, *ptr);
		MobyTransitionSequence(data.body, data.body->pClass->seqs[8], 8, 0.0f, 0);
		MenuEquipment_SwitchToPaintJob(data.body, Bot_GetCurrentPaintjob(0));
		if (!g_gameType && g_gameRules == 1)
			data.body->alpha = 0;
		else
			data.body->alpha = 0x80;
		if (MobyClassLookup[0x271d] != 0xff) {
			vec4 headPos;
			s128 zero = wordsZeroPair();
			headPos.v = WORDS_JOIN_XY_ZW(zero, zero);
			data.head = Moby2dCreate(2, 0x271d, headPos);
			MB_AttachMobyToJoint(data.body, data.head, 5, 0);
			if (!g_gameType && g_gameRules == 1)
				data.head->alpha = 0;
			else
				data.head->alpha = 0x80;
		} else {
			if (data.ratchet)
				data.ratchet->alpha = 0x80;
			data.body->alpha = 0;
		}
		MenuEquipment_SwitchToHead(data.body, data.head, Bot_GetCurrentHead(0));
		UpdateMobyAnim(data.body);
		AnimEvaluateResolve(data.body);
		PostUpdateMoby(data.body);
	}
}

extern "C" GAME_SECTION(MenuEquipment_Update2dMoby) void MenuEquipment_Update2dMoby()
{
	equipmentPlayer_t &data = players[GetCurrentCanvas()];
	MobyInstance *body = data.body;
	MobyInstance *head = data.head;
	MobyInstance *ratchet = data.ratchet;
	u32 brightness = (int)(FastSin(((gsFrame & 63) - 32) * 0.098174773f) * 32.0f + 96.0f);
	float angle = FastSin(((gsFrame & 511) - 256) * 0.0122718463f) * 0.5f;
	if (ratchet) {
		ratchet->glow_rgba = (brightness << 24) | (brightness << 16) | (brightness << 8) | 0x80;
		ratchet->rot.z = angle;
		if (data.flag) {
			SwitchArmor(data.armor);
			data.flag = 0;
		}
		if ((int)ratchet->animSeqT + 1 >= data.frames - data.transition) {
			int next = MB_rand(data.sequenceCount);
			if (next == data.sequence) {
				if (!data.repeated)
					data.repeated = 1;
				else {
					do {
						next = MB_rand(data.sequenceCount);
					} while (next == data.sequence);
					data.repeated = 0;
				}
			}
			data.sequence = next;
			data.frames = ratchet->pClass->seqs[next]->frameCnt;
			int seq = data.sequences[next];
			MobyTransitionSequence(ratchet, ratchet->pClass->seqs[seq], seq, 0.0f, data.transition);
		}
		UpdateMobyAnim(ratchet);
		AnimEvaluateResolve(ratchet);
		PostUpdateMoby(ratchet);
	}
	if (body && head) {
		int color = (brightness << 24) | (brightness << 16) | (brightness << 8) | 0x80;
		body->glow_rgba = color;
		body->rot.z = angle;
		UpdateMobyAnim(body);
		AnimEvaluateResolve(body);
		PostUpdateMoby(body);
		head->glow_rgba = color;
		head->rot.z = angle;
		MB_AttachMobyToJoint(body, head, 5, 0);
		UpdateMobyAnim(head);
		AnimEvaluateResolve(head);
		PostUpdateMoby(head);
	}
}

extern "C" GAME_SECTION(MenuEquipment_End2dMoby) void MenuEquipment_End2dMoby()
{
	SwitchArmor(HeroSave.ArmorLevel);
	Moby2dReset();
}

extern "C" GAME_SECTION(MenuEquipment_SwitchToRatchetMoby) void MenuEquipment_SwitchToRatchetMoby(bool ratchet)
{
	equipmentPlayer_t &data = players[GetCurrentCanvas()];
	if (data.body && data.head && data.ratchet) {
		if (ratchet) {
			data.body->alpha = 0;
			data.head->alpha = 0;
			data.ratchet->alpha = 128;
		} else {
			data.body->alpha = 128;
			data.head->alpha = 128;
			data.ratchet->alpha = 0;
		}
	}
}

extern "C" GAME_SECTION(MenuEquipment_SwitchToHead) void MenuEquipment_SwitchToHead(MobyInstance *body, MobyInstance *head, int index)
{
	if ((u32)index < 5 || !head) {
		body->bangles = 1 << index;
		if (head)
			head->bangles = 0;
	} else {
		index -= 5;
		if ((u32)index < 3) {
			body->bangles = 0;
			head->bangles = 1 << index;
		}
	}
}

extern "C" GAME_SECTION(MenuEquipment_SwitchToPaintJob) void MenuEquipment_SwitchToPaintJob(MobyInstance *, int index)
{
	if (ArmorLoad.bot_tex_index != index)
		LoadBotTextures(index);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004CD730,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddu $2, $2, $5\n"
	"\tnop\n");
