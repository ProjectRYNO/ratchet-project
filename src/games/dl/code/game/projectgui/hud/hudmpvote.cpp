#include "common.h"
#include "types.h"
#include "game_section.h"

typedef struct hudVotePlayer {
	/* 0x00 */ int iState;
	/* 0x04 */ int iUpdate;
	/* 0x08 */ char *vText[4];
	/* 0x18 */ int vIcons[4];
} hudVotePlayer_t;

struct GuiState;
typedef void (*hudVoteCallback_t)(GuiState &);

extern "C" {
	extern u32 HudMPVote_CommonData;
	extern hudVotePlayer_t hudVotePlayers[4] __asm__("D_003094F8");
	extern GuiState *hudVoteStates[4] __asm__("D_21F760");
	void initVoteState(GuiState *state, hudVoteCallback_t init, hudVoteCallback_t deinit,
		hudVoteCallback_t update, hudVoteCallback_t enter, hudVoteCallback_t exit) __asm__("GuiState");
	void Init___dupe10(GuiState &state);
	void Deinit___dupe9(GuiState &state);
	void Update___dupe71(GuiState &state);
	void HudMPVote_CreateWidgets();
	void HudMPVote_ClearWidgets();
	void FastMemSet(void *dst, int value, int size);
	void ResetState(GuiState &state);
	void StartThread___dupe3(GuiState &state);
	void ExitState(GuiState &state);
	int GetCurrentCanvas();
	bool SetCurrentCanvas___dupe2(int player);
	void HudMPVote_UpdateOptions();
	extern int HudMPVote_Screen;
	void Create___dupe3(int *panel, int screen, int canvas);
	bool SetCanvasLayer(int layer, int id);
	bool ClearCanvasLayer(int layer);
	void GuiHud_PanelClosed(int player, int panel);
	extern GuiState voteState0 __asm__("D_00309498");
	int voteReady0 __asm__("D_2216EC") GAME_GP_DATA = 0;
	extern GuiState voteState1 __asm__("D_003094B0");
	int voteReady1 __asm__("D_2216F0") GAME_GP_DATA = 0;
	extern GuiState voteState2 __asm__("D_003094C8");
	int voteReady2 __asm__("D_2216F4") GAME_GP_DATA = 0;
	extern GuiState voteState3 __asm__("D_003094E0");
	int voteReady3 __asm__("D_2216F8") GAME_GP_DATA = 0;
}

extern "C" GAME_SECTION(GetHudMPVoteState) GuiState &GetHudMPVoteState(int index)
{
	if (!voteReady0) {
		initVoteState(&voteState0, Init___dupe10, Deinit___dupe9, Update___dupe71, 0, 0);
		register int ready __asm__("$3") = 1;
		voteReady0 = ready;
	}
	if (!voteReady1) {
		initVoteState(&voteState1, Init___dupe10, Deinit___dupe9, Update___dupe71, 0, 0);
		register int ready __asm__("$3") = 1;
		voteReady1 = ready;
	}
	if (!voteReady2) {
		initVoteState(&voteState2, Init___dupe10, Deinit___dupe9, Update___dupe71, 0, 0);
		register int ready __asm__("$3") = 1;
		voteReady2 = ready;
	}
	if (!voteReady3) {
		initVoteState(&voteState3, Init___dupe10, Deinit___dupe9, Update___dupe71, 0, 0);
		register int ready __asm__("$3") = 1;
		voteReady3 = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, hudVoteStates, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(HudMPVote_Init) void HudMPVote_Init()
{
	FastMemSet(hudVotePlayers, 0, sizeof(hudVotePlayers));
	FastMemSet(&HudMPVote_CommonData, 0, sizeof(HudMPVote_CommonData));
}

extern "C" GAME_SECTION(HudMPVote_Show) void HudMPVote_Show(int player)
{
	HudMPVote_CommonData |= (u32)1 << player;
	int previous = GetCurrentCanvas();
	SetCurrentCanvas___dupe2(player);
	ResetState(GetHudMPVoteState(player));
	StartThread___dupe3(GetHudMPVoteState(player));
	SetCurrentCanvas___dupe2(previous);
}

extern "C" GAME_SECTION(HudMPVote_Hide) void HudMPVote_Hide(int player)
{
	hudVotePlayers[player].iState = 2;
	HudMPVote_CommonData &= ~((u32)1 << player);
}

extern "C" GAME_SECTION(Init___dupe10) void Init___dupe10(GuiState &state)
{
	hudVotePlayer_t *data = &hudVotePlayers[GetCurrentCanvas()];
	HudMPVote_CreateWidgets();
	data->iState = 1;
	data->iUpdate = 1;
}

extern "C" GAME_SECTION(Deinit___dupe9) void Deinit___dupe9(GuiState &state)
{
	int player = GetCurrentCanvas();
	hudVotePlayer_t *data = &hudVotePlayers[player];
	HudMPVote_ClearWidgets();
	data->iUpdate = 0;
	GuiHud_PanelClosed(player, 0x80);
}

extern "C" GAME_SECTION(Update___dupe71) void Update___dupe71(GuiState &state)
{
	hudVotePlayer_t *data = &hudVotePlayers[GetCurrentCanvas()];
	switch (data->iState) {
	case 0:
		break;
	case 1:
		data->iState = 0;
		break;
	case 2:
		ExitState(state);
		break;
	}
	if (data->iUpdate & 1)
		HudMPVote_UpdateOptions();
}

extern "C" GAME_SECTION(HudMPVote_UpdateOptions) void HudMPVote_UpdateOptions()
{
	hudVotePlayer_t *data = &hudVotePlayers[GetCurrentCanvas()];
	data->iUpdate &= ~1;
}

extern "C" GAME_SECTION(HudMPVote_CreateWidgets) void HudMPVote_CreateWidgets()
{
	Create___dupe3(&HudMPVote_Screen, 24, -1);
	SetCanvasLayer(6, HudMPVote_Screen);
}

extern "C" GAME_SECTION(HudMPVote_ClearWidgets) void HudMPVote_ClearWidgets()
{
	ClearCanvasLayer(6);
}
