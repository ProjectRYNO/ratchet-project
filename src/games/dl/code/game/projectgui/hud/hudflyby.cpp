#include "common.h"
#include "game_section.h"
#include "ige/core/core.h"
#include "ige/facadeapi/facadeApi.h"
#include "guber/LevelBox.h"
#include "wad.h"

struct flybyStorage {
	/* 0x00 */ u8 boss[0x38];
	/* 0x38 */ GuiState state;
};
extern flybyStorage flyby __asm__("HudBoss_CommonData");
int flybyReady __asm__("D_221764") GAME_GP_DATA = 0;
extern u8 shown __asm__("HudFlyby_Shown");
extern int screen __asm__("HudFlyby_Screen");
extern DataSource *pIcon __asm__("pIcon");
extern wadinfo g_wad __asm__("D_001C2040");
extern u8 SettingsWide[] __asm__("D_171DEB");
extern int Level __asm__("Level");
extern int mf_activeMissionIndex __asm__("mf_activeMissionIndex");
void createScreen(int *, int, int) __asm__("Create___dupe3");
HANDLE_ID element(int *, int) __asm__("Element");
extern "C" {
void Init___dupe13(GuiState &);
void Deinit___dupe12(GuiState &);
void Update___dupe74(GuiState &);
void HudFlyby_CreateWidgets();
void HudFlyby_ClearWidgets();
DataSource *PIB_GetImage(fileblock *, int);
void PIB_DropImage(DataSource *);
char *msg_string(int);
}

extern "C" GAME_SECTION(GetHudFlybyState) GuiState &GetHudFlybyState()
{
	if (!flybyReady) {
		GuiState_GuiState(&flyby.state, Init___dupe13, Deinit___dupe12, Update___dupe74, 0, 0);
		flybyReady = 1;
	}
	return flyby.state;
}

extern "C" GAME_SECTION(HudFlyby_Show) void HudFlyby_Show(void)
{
	if (!shown) {
		int iTmp = GetCurrentCanvas();
		SetCurrentCanvas(4);
		ResetState(&GetHudFlybyState());
		StartThread(GetHudFlybyState());
		SetCurrentCanvas(iTmp);
	}
	shown++;
}

extern "C" GAME_SECTION(HudFlyby_Hide) void HudFlyby_Hide(void)
{
	if (--shown == 0) {
		int iTmp = GetCurrentCanvas();
		SetCurrentCanvas(4);
		ExitState(&GetHudFlybyState());
		SetCurrentCanvas(iTmp);
	}
}

extern "C" GAME_SECTION(Init___dupe13) void Init___dupe13(GuiState &rThis)
{
	HudFlyby_CreateWidgets();
	pIcon = PIB_GetImage(&g_wad.hud.hud_flythru, -1);
	SetTexture(element(&screen, 21), 1);
	SetRectangleDataSource(element(&screen, 21), *pIcon);
	SetPosX(element(&screen, 1), -0.5f);
	SetPosX(element(&screen, 11), 1.5f);
	if (*SettingsWide) {
		SetPosY(element(&screen, 1), 0.405f);
		SetPosY(element(&screen, 11), 0.61f);
	}
}

extern "C" GAME_SECTION(Deinit___dupe12) void Deinit___dupe12(GuiState &rThis)
{
	HudFlyby_ClearWidgets();
	if (pIcon) {
		PIB_DropImage(pIcon);
		pIcon = 0;
	}
}

extern "C" GAME_SECTION(Update___dupe74) void Update___dupe74(GuiState &rThis)
{
	HANDLE_ID id = element(&screen, 1);
	if (GetPosX(id) < 0.5f)
		SetPosX(id, GetPosX(id) + 0.02f);
	id = element(&screen, 11);
	if (GetPosX(id) > 0.5f)
		SetPosX(id, GetPosX(id) - 0.02f);
}

extern "C" GAME_SECTION(HudFlyby_CreateWidgets) void HudFlyby_CreateWidgets(void)
{
	createScreen(&screen, 26, -1);
	SetCanvasLayer(13, screen);
	if (Level == 1 || Level == 21) {
		int idx = mf_activeMissionIndex;
		int tag = 0;
		if (idx == 13)
			tag = 0x363d;
		else if (idx == 17)
			tag = 0x363e;
		else if (idx == 21)
			tag = 0x363f;
		else if (idx == 28)
			tag = 0x3640;
		SetText(element(&screen, 4), msg_string(tag));
		SetVisibility(element(&screen, 10), false);
	} else {
		levelDef_t *level = GetLevelDef(ConvertLevelIndex(Level));
		if (level->first_mission == GetCurrentMissionIndex()) {
			SetText(element(&screen, 4), msg_string(level->name_tag));
			SetVisibility(element(&screen, 10), false);
		} else {
			MissionDef *pMission = GetCurrentMissionDef();
			SetText(element(&screen, 4), msg_string(pMission->name_tag));
			SetText(element(&screen, 10), msg_string(pMission->obj_tag));
			SetVisibility(element(&screen, 10), true);
		}
	}
}

extern "C" GAME_SECTION(HudFlyby_ClearWidgets) void HudFlyby_ClearWidgets(void)
{
	ClearCanvasLayer(13);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004B5990,
	"\taddu $2, $2, $5\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tsb $2, -0x4000($28)\n"
	"\tnop\n");
