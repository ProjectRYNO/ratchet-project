#include "common.h"
#include "hudmpnode.h"
#include "game_section.h"

struct GuiState;
typedef int nodePanel_t;
typedef void (*nodeCallback_t)(GuiState &);

extern "C" {
	extern const char scoreFormat[] __asm__("D_21F780");
	extern u8 *g_NW_GameOptions;
	bool SetColor(u32, u32);
	bool SetVertexColors(u32, u32, u32, u32, u32);
	bool SetScale(u32, float, float);
	bool SetTexture2(u32, int);
	u32 GuiMain_GetTeamColor(int, int);
	int sprintf(char *, const char *, ...);
	extern const int teamIds[2][7] __asm__("D_3D1AC8");
	int GuiMain_GetScreenMode(int);
	bool Create___dupe3(nodePanel_t *, int, int);
	bool SetDropShadow(u32, bool);
	bool SetCanvasLayer(int, int);
	bool SetText(u32, char *);

	extern hudNode_t node __asm__("HudMPNode_CommonData");
	extern hudNodeTeam_t teams[2] __asm__("D_003095D0");
	extern GuiState nodeState __asm__("D_00309598");
	int nodeReady __asm__("D_221714") GAME_GP_DATA = 0;
	hudMPTeam_t emptyTeam __asm__("D_21F770") GAME_GP_DATA = {};
	extern int *gNumLocalHeroes;
	extern nodePanel_t HudMPNode_Panel;
	extern int nodeIds[10][3] __asm__("D_3D1B00");
	void initNodeState(GuiState *state, nodeCallback_t init, nodeCallback_t deinit,
		nodeCallback_t update, nodeCallback_t enter, nodeCallback_t exit) __asm__("GuiState");
	void CommonInit___dupe2(GuiState &state);
	void CommonDeinit___dupe2(GuiState &state);
	void CommonUpdate___dupe2(GuiState &state);
	void HudMPNode_CreateCommonWidgets();
	void HudMPNode_UpdateNumNodesSplit(void *);
	void HudMPNode_ClearCommonWidgets();
	void HudMPNode_UpdateValues();
	void HudMPNode_UpdateDeltas();
	void HudMPNode_UpdateWidgets();
	void HudMPNode_UpdatePulse();
	void HudMPNode_UpdateNodeCount();
	void FastMemSet(void *dst, int value, int size);
	void ResetState(GuiState &state);
	void StartThread___dupe3(GuiState &state);
	void ExitState(GuiState &state);
	int GetCurrentCanvas();
	bool SetCurrentCanvas___dupe2(int player);
	bool ClearCanvasLayer(int layer);
	void GuiHud_PanelClosed(int player, int panel);
	bool GuiMain_IsMPDirty();
	hudMPTeam_t *GuiMain_GetMPSortedTeam(int index);
	u32 Element(nodePanel_t *panel, int element);
	bool SetVisibility(u32 id, bool value);
	bool GetScale(u32 id, float &x, float &y);
	bool GetPosition(u32 id, float &x, float &y);
	bool SetPosition(u32 id, float x, float y);
	bool GetBoundingRectangle(u32 id, float &left, float &top, float &right, float &bottom);
	bool SetRectLTRB(u32 id, float left, float top, float right, float bottom);
}

extern "C" GAME_SECTION(GetHudMPNodeState) GuiState &GetHudMPNodeState()
{
	if (!nodeReady) {
		initNodeState(&nodeState, CommonInit___dupe2, CommonDeinit___dupe2, CommonUpdate___dupe2, 0, 0);
		register int ready __asm__("$3") = 1;
		nodeReady = ready;
	}
	return nodeState;
}

extern "C" GAME_SECTION(HudMPNode_Init) void HudMPNode_Init()
{
	FastMemSet(&node, 0, sizeof(node));
	FastMemSet(teams, 0, sizeof(teams));
	for (int i = 0; i < 2; ++i) {
		teams[i].iInProgress = -1;
		teams[i].iNew = -1;
	}
	node.iDisplayNodes = -1;
	node.iNodes = -1;
}

extern "C" GAME_SECTION(HudMPNode_Show) void HudMPNode_Show(int player)
{
	if (!node.iShown) {
		int previous = GetCurrentCanvas();
		SetCurrentCanvas___dupe2(4);
		ResetState(GetHudMPNodeState());
		StartThread___dupe3(GetHudMPNodeState());
		SetCurrentCanvas___dupe2(previous);
	}
	node.iShown |= 1 << player;
}

extern "C" GAME_SECTION(HudMPNode_Hide) void HudMPNode_Hide(int player)
{
	node.iShown &= ~(1 << player);
	if (!node.iShown)
		node.iState = 2;
	else
		GuiHud_PanelClosed(player, 0x40);
}

extern "C" GAME_SECTION(CommonInit___dupe2) void CommonInit___dupe2(GuiState &state)
{
	HudMPNode_CreateCommonWidgets();
	node.iState = 1;
	node.bUpdate = true;
	node.iDisplayNodes = -1;
	if (node.iNodes >= 0) {
		node.iDisplayNodes = node.iNodes;
		HudMPNode_UpdateNodeCount();
	}
}

extern "C" GAME_SECTION(CommonDeinit___dupe2) void CommonDeinit___dupe2(GuiState &state)
{
	HudMPNode_ClearCommonWidgets();
	for (int i = 0; i < *gNumLocalHeroes; ++i)
		GuiHud_PanelClosed(i, 0x40);
}

extern "C" GAME_SECTION(CommonUpdate___dupe2) void CommonUpdate___dupe2(GuiState &state)
{
	switch (node.iState) {
	case 0:
		break;
	case 1:
		node.iState = 0;
		break;
	case 2:
		ExitState(state);
		break;
	}
	HudMPNode_UpdateValues();
	if (node.bUpdate)
		HudMPNode_UpdateDeltas();
	HudMPNode_UpdatePulse();
}

extern "C" GAME_SECTION(HudMPNode_UpdateValues) void HudMPNode_UpdateValues()
{
	if (node.iDisplayNodes != node.iNodes) {
		HudMPNode_ClearCommonWidgets();
		HudMPNode_CreateCommonWidgets();
		node.iDisplayNodes = node.iNodes;
		HudMPNode_UpdateNodeCount();
		node.bUpdate = true;
	}
	if (GuiMain_IsMPDirty())
		node.bUpdate = true;
}

extern "C" GAME_SECTION(HudMPNode_UpdateDeltas) void HudMPNode_UpdateDeltas()
{
	HudMPNode_UpdateWidgets();
	node.bUpdate = false;
}

extern "C" GAME_SECTION(HudMPNode_GetOrderedTeams) void HudMPNode_GetOrderedTeams(hudMPTeam_t **first, hudMPTeam_t **second)
{
	*first = GuiMain_GetMPSortedTeam(0);
	*second = GuiMain_GetMPSortedTeam(1);
	if (!*second)
		*second = &emptyTeam;
	if (((*second)->bLocal && !(*first)->bLocal) ||
		((*first)->bLocal && (*second)->bLocal && (*second)->iTeam < (*first)->iTeam)) {
		hudMPTeam_t *temp = *first;
		*first = *second;
		*second = temp;
	}
}

extern "C" GAME_SECTION(HudMPNode_UpdateWidgets) void HudMPNode_UpdateWidgets()
{
	hudMPTeam_t *order[2];
	HudMPNode_GetOrderedTeams(&order[0], &order[1]);
	int i = 0;
	register u32 base __asm__("$20");
	register u32 dark __asm__("$19");
	u32 light;
	int limit;
	base = GuiMain_GetTeamColor(order[0]->iTeam, 0);
	dark = GuiMain_GetTeamColor(order[0]->iTeam, 2);
	light = GuiMain_GetTeamColor(order[0]->iTeam, 1);
	limit = teams[0].iNodes;
	SetVertexColors(Element(&HudMPNode_Panel, teamIds[0][1]), dark, base, base, light);
	for (; i < limit; ++i) {
		SetVertexColors(Element(&HudMPNode_Panel, nodeIds[i][2]), light, base, base, dark);
		SetColor(Element(&HudMPNode_Panel, nodeIds[i][1]), dark);
	}
	base = GuiMain_GetTeamColor(10, 0);
	dark = GuiMain_GetTeamColor(10, 2);
	light = GuiMain_GetTeamColor(10, 1);
	limit = node.iDisplayNodes - teams[1].iNodes;
	for (; i < limit; ++i) {
		SetVertexColors(Element(&HudMPNode_Panel, nodeIds[i][2]), light, base, base, dark);
		SetColor(Element(&HudMPNode_Panel, nodeIds[i][1]), dark);
	}
	base = GuiMain_GetTeamColor(order[1]->iTeam, 0);
	dark = GuiMain_GetTeamColor(order[1]->iTeam, 2);
	light = GuiMain_GetTeamColor(order[1]->iTeam, 1);
	limit = node.iDisplayNodes;
	SetVertexColors(Element(&HudMPNode_Panel, teamIds[1][1]), dark, base, base, light);
	for (; i < limit; ++i) {
		SetVertexColors(Element(&HudMPNode_Panel, nodeIds[i][2]), light, base, base, dark);
		SetColor(Element(&HudMPNode_Panel, nodeIds[i][1]), dark);
	}
	for (i = 0; i < 2; ++i) {
		if (order[i]->iScore >= 1000)
			SetScale(Element(&HudMPNode_Panel, teamIds[i][2]), 0.8f, 0.8f);
		sprintf(teams[i].zScore, scoreFormat, order[i]->iScore);
		u32 handle = Element(&HudMPNode_Panel, teamIds[i][0]);
		register u8 visible __asm__("$2") = order[i]->bLocal && !g_NW_GameOptions[10];
		SetVisibility(handle, visible);
		for (int j = 0; j < 3; ++j) {
			if (teams[i].vUpgrades[j])
				SetTexture2(Element(&HudMPNode_Panel, teamIds[i][4 + j]), teams[i].vUpgrades[j]);
			else
				SetTexture2(Element(&HudMPNode_Panel, teamIds[i][4 + j]), 0x754b);
		}
	}
}

// HudMPNode_UpdatePulse is in hudmpnodePulse.cpp.

extern "C" GAME_SECTION(HudMPNode_UpdateNodeCount) void HudMPNode_UpdateNodeCount()
{
	for (int i = 0; i < 10; ++i)
		SetVisibility(Element(&HudMPNode_Panel, nodeIds[i][0]), i < node.iDisplayNodes);
	node.fcUpdateNumNodes(0);
}

extern "C" GAME_SECTION(HudMPNode_UpdateNumNodesFull) void HudMPNode_UpdateNumNodesFull(void *pArg)
{
	float sx, sy, x, y;
	float left, top, right, bottom;

	GetScale(Element(&HudMPNode_Panel, 3), sx, sy);
	float height = node.iNodes * sy;
	GetPosition(Element(&HudMPNode_Panel, 34), x, y);
	SetPosition(Element(&HudMPNode_Panel, 34), x, y + height);
	GetBoundingRectangle(Element(&HudMPNode_Panel, 2), left, top, right, bottom);
	SetRectLTRB(Element(&HudMPNode_Panel, 2), left, top, right, bottom + height);
}

// HudMPNode_UpdateNumNodesSplit is in hudmpnodeSplit.cpp.

extern "C" GAME_SECTION(HudMPNode_CreateCommonWidgets) void HudMPNode_CreateCommonWidgets()
{
	register void (*update)(void *) __asm__("$2");
	switch (GuiMain_GetScreenMode(0)) {
	case 0:
	case 2:
		Create___dupe3(&HudMPNode_Panel, 19, -1);
		update = HudMPNode_UpdateNumNodesFull;
		node.fcUpdateNumNodes = update;
		break;
	case 1:
	case 3:
	case 4:
		Create___dupe3(&HudMPNode_Panel, 20, -1);
		update = HudMPNode_UpdateNumNodesSplit;
		node.fcUpdateNumNodes = update;
		break;
	}
	for (int i = 0; i < 3; ++i) {
		SetDropShadow(Element(&HudMPNode_Panel, teamIds[0][4 + i]), true);
		SetDropShadow(Element(&HudMPNode_Panel, teamIds[1][4 + i]), true);
	}
	SetCanvasLayer(5, HudMPNode_Panel);
	SetText(Element(&HudMPNode_Panel, teamIds[0][2]), teams[0].zScore);
	SetText(Element(&HudMPNode_Panel, teamIds[0][3]), teams[0].zTimer);
	SetText(Element(&HudMPNode_Panel, teamIds[1][2]), teams[1].zScore);
	SetText(Element(&HudMPNode_Panel, teamIds[1][3]), teams[1].zTimer);
}

extern "C" GAME_SECTION(HudMPNode_ClearCommonWidgets) void HudMPNode_ClearCommonWidgets()
{
	ClearCanvasLayer(5);
}

extern "C" GAME_SECTION(HudMPNode_SetNodeCount) void HudMPNode_SetNodeCount(int count)
{
	if (node.iNodes != count) {
		node.iNodes = count;
		node.bUpdate = true;
	}
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004B0EE8,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddu $2, $2, $5\n"
	"\tnop\n");
