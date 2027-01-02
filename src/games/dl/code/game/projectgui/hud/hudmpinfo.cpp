#include "common.h"
#include "types.h"
#include "game_section.h"

struct GuiState;
typedef void (*hudInfoCallback_t)(GuiState &);

extern "C" {
	extern u32 HudMPInfo_CommonData;
	extern u8 hudInfoPlayers[0xd0] __asm__("D_003093C8");
	extern GuiState *hudInfoStates[4] __asm__("D_21F750");
	void initInfoState(GuiState *state, hudInfoCallback_t init, hudInfoCallback_t deinit,
		hudInfoCallback_t update, hudInfoCallback_t enter, hudInfoCallback_t exit) __asm__("GuiState");
	void Init___dupe9(GuiState &state);
	void Deinit___dupe8(GuiState &state);
	void Update___dupe70(GuiState &state);
	void HudMPInfo_CreateWidgets();
	void HudMPInfo_ClearWidgets();
	void FastMemSet(void *dst, int value, int size);
	void ResetState(GuiState &state);
	void StartThread___dupe3(GuiState &state);
	void ExitState(GuiState &state);
	int GetCurrentCanvas();
	bool SetCurrentCanvas___dupe2(int player);
	bool CreateFrameContainer(u32 id);
	bool SetCanvasLayer(int layer, int id);
	bool ClearCanvasLayer(int layer);
	void GuiHud_PanelClosed(int player, int panel);
	extern GuiState infoState0 __asm__("D_00309368");
	int infoReady0 __asm__("D_2216CC") GAME_GP_DATA = 0;
	extern GuiState infoState1 __asm__("D_00309380");
	int infoReady1 __asm__("D_2216D0") GAME_GP_DATA = 0;
	extern GuiState infoState2 __asm__("D_00309398");
	int infoReady2 __asm__("D_2216D4") GAME_GP_DATA = 0;
	extern GuiState infoState3 __asm__("D_003093B0");
	int infoReady3 __asm__("D_2216D8") GAME_GP_DATA = 0;
}

extern "C" GAME_SECTION(GetHudMPInfoState) GuiState &GetHudMPInfoState(int index)
{
	if (!infoReady0) {
		initInfoState(&infoState0, Init___dupe9, Deinit___dupe8, Update___dupe70, 0, 0);
		register int ready __asm__("$3") = 1;
		infoReady0 = ready;
	}
	if (!infoReady1) {
		initInfoState(&infoState1, Init___dupe9, Deinit___dupe8, Update___dupe70, 0, 0);
		register int ready __asm__("$3") = 1;
		infoReady1 = ready;
	}
	if (!infoReady2) {
		initInfoState(&infoState2, Init___dupe9, Deinit___dupe8, Update___dupe70, 0, 0);
		register int ready __asm__("$3") = 1;
		infoReady2 = ready;
	}
	if (!infoReady3) {
		initInfoState(&infoState3, Init___dupe9, Deinit___dupe8, Update___dupe70, 0, 0);
		register int ready __asm__("$3") = 1;
		infoReady3 = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, hudInfoStates, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(HudMPInfo_Init) void HudMPInfo_Init()
{
	FastMemSet(hudInfoPlayers, 0, sizeof(hudInfoPlayers));
	FastMemSet(&HudMPInfo_CommonData, 0, sizeof(HudMPInfo_CommonData));
}

extern "C" GAME_SECTION(HudMPInfo_Show) void HudMPInfo_Show(int player)
{
	HudMPInfo_CommonData |= (u32)1 << player;
	int previous = GetCurrentCanvas();
	SetCurrentCanvas___dupe2(player);
	ResetState(GetHudMPInfoState(player));
	StartThread___dupe3(GetHudMPInfoState(player));
	SetCurrentCanvas___dupe2(previous);
}

extern "C" GAME_SECTION(HudMPInfo_Hide) void HudMPInfo_Hide(int player)
{
	ExitState(GetHudMPInfoState(player));
	HudMPInfo_CommonData &= ~((u32)1 << player);
}

extern "C" GAME_SECTION(Init___dupe9) void Init___dupe9(GuiState &state)
{
	HudMPInfo_CreateWidgets();
}

extern "C" GAME_SECTION(Deinit___dupe8) void Deinit___dupe8(GuiState &state)
{
	HudMPInfo_ClearWidgets();
	GuiHud_PanelClosed(GetCurrentCanvas(), 0x100);
}

extern "C" GAME_SECTION(Update___dupe70) void Update___dupe70(GuiState &state)
{
}

extern "C" GAME_SECTION(HudMPInfo_CreateWidgets) void HudMPInfo_CreateWidgets()
{
	CreateFrameContainer(0xf0000);
	SetCanvasLayer(23, 0xf0000);
}

extern "C" GAME_SECTION(HudMPInfo_ClearWidgets) void HudMPInfo_ClearWidgets()
{
	ClearCanvasLayer(23);
}
