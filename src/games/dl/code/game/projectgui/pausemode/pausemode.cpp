#include "common.h"
#include "types.h"
#include "game_section.h"
#include "projectgui/screenstate.h"
#include "guber/LocalHero.h"

typedef struct pauseModeData {
	/* 0x00 */ int m_pause_type;
	/* 0x04 */ char *pHeap0;
	/* 0x08 */ char *pHeap1;
	/* 0x0c */ char *pGenericBuffer[4];
	/* 0x1c */ char *pHudBanks;
	/* 0x20 */ char *pCapture;
	/* 0x24 */ char *pPibs0;
	/* 0x28 */ char *pPibs1;
	/* 0x2c */ u8 cachedCanvasLayersVisibility[35];
	/* 0x4f */ u8 reentering;
	/* 0x50 */ u8 redoPauseMap;
	/* 0x54 */ int exitRequest;
	/* 0x58 */ int pendingLevel;
	/* 0x5c */ int saveLoadCommand;
	/* 0x60 */ int gsBaseOriginal;
	/* 0x64 */ int saveScreenGrabForMovie;
} pauseModeData_t;

typedef struct pauseImageBuffer {
	/* 0x00 */ char *data;
	/* 0x04 */ int type;
} pauseImageBuffer_t;

struct StreamInterface {};

typedef struct pauseMobyInterface {
	/* 0x00 */ void (*unknown0)();
	/* 0x04 */ void (*unknown4)();
	/* 0x08 */ bool (*active)();
	/* 0x0c */ void (*unknownC)();
	/* 0x10 */ bool (*keepPaused)();
} pauseMobyInterface_t;

typedef struct pauseLevelInterface {
	/* 0x00 */ void (*otherMethods[5])();
	/* 0x14 */ bool (*isSwitchingMissions)();
} pauseLevelInterface_t;
extern "C" {
	void RestartGame();
	int mode_pop(int arg0, int arg1);
	int mode_requestChange(int mode, int type, int arg0, int arg1, char *callback);
	void SwitchToLevel(int level, bool save, int mission);
	extern int gameMode;
	extern int pendingGameMode;
	extern pauseLevelInterface_t *mf_levelControllerInterface;
	extern u8 SuspendGameTimer;
	extern int gsFrame;
	extern int GSbase;
	extern char *pauseHeaps[] __asm__("D_0023AB00");
	extern int vu1_bufSize;
	extern int EngScratchPadSize;
	extern int ShadowScratchPadSize;
	extern int Scrn[];
	extern int GSmem[];
	void VU1_syncChain(int sync);
	int sceGsSyncV(int mode);
	void VU1_initChain();
	void StashGSMem(void *ram, int gsStart, int size);
	void Help_KillMenuMessage();
	void VU1_setBufSizeByLevel();
	pauseMobyInterface_t *MobyGetInterface___dupe2(int oClass, int request, int size);
	bool SwitchingLevels();
	void snd_ContinueAllSoundsInGroup(int group);
	void UnPauseAll(StreamInterface *stream, u32 synchronous);
	void music_Unpause();
	int sound_Update();
	void InitPadRing(PAD *pad);
	void SetPmMemory(char *p);
	extern StreamInterface StreamSys;
	extern pauseModeData_t pauseData __asm__("D_3D9BE0");
	extern pauseImageBuffer_t PIBs[7];
	extern GuiState pauseEntryState __asm__("D_0031B720");
	int pauseEntryReady __asm__("D_2219E8") GAME_GP_DATA = 0;
	u8 playSelectSound __asm__("D_21FB2C") GAME_GP_DATA = 0;
	u8 exitFromElsewhere __asm__("D_21FB2D") GAME_GP_DATA = 0;
	u32 hudBitsMask __asm__("D_21FB30") GAME_GP_DATA = 0;
	int repeatTimer[4] __asm__("D_21FB38") GAME_GP_DATA = {};
	int previousBits[4] __asm__("D_21FB48") GAME_GP_DATA = {};
	extern int *gNumLocalHeroes;
	extern PAD *pPad0;
	LocalHero *GB_GetLocalHeroFromSlot(int player);
	void Init___dupe26(GuiState &state);
	void Update___dupe90(GuiState &state);
	void DeInit(GuiState &state);
	void PreRender(GuiState &state);
	GuiState &GetPauseModeEntryState();
	void SetEngineState(GuiState *state, int engineState);
	void ResetState(GuiState &state);
	void StartThread___dupe3(GuiState &state);
	void ExitState(GuiState &state);
	int GetCurrentCanvas();
	bool SetCurrentCanvas___dupe2(int player);
	void MODELEVEL_HandleOcclusionExceptions();
	void snd_PauseAllSoundsInGroup(int group);
	int GuiMenu_GetScreen(int player);
	void music_Pause(int speech);
	void PauseAll(StreamInterface *stream, u32 synchronous);
	int snd_FlushSoundCommands();
	short sound_CorePlay(u32 sound, u32 flags, MobyInstance *moby);
	void ClearPadInput(PAD &pad);
	void FastMemSet(void *dst, int value, int size);
	void InitPauseMode();
	void Pause_PreRender();
	void PIB_reset(int mode);
}

extern "C" GAME_SECTION(Pause_ClearExitFromElsewhere) void Pause_ClearExitFromElsewhere()
{
	exitFromElsewhere = 0;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D3038,
	"\tsw $4, 0x54($2)\n"
	"\tnop\n"
	"\tsltiu $2, $2, 0x1\n"
	"\tnop\n"
	"\tlw $2, 0x0($3)\n"
	"\tnop\n"
	"\taddiu $2, $0, -0x1\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(Mode_PauseInit) void Mode_PauseInit(int pauseType)
{
	MODELEVEL_HandleOcclusionExceptions();
	snd_PauseAllSoundsInGroup(0xcd);
	if (GuiMenu_GetScreen(0) != 24)
		music_Pause(0);
	PauseAll(&StreamSys, 1);
	snd_FlushSoundCommands();
	if (!pauseData.reentering)
		pauseData.m_pause_type = pauseType;
	int previous = GetCurrentCanvas();
	SetCurrentCanvas___dupe2(4);
	ResetState(GetPauseModeEntryState());
	StartThread___dupe3(GetPauseModeEntryState());
	SetCurrentCanvas___dupe2(previous);
	if (playSelectSound) {
		playSelectSound = 0;
		sound_CorePlay(0xffffffff, 0, 0);
	}
	if (pPad0)
		ClearPadInput(*pPad0);
}

extern "C" GAME_SECTION(Pause_InitGenericBuffers) void Pause_InitGenericBuffers()
{
	for (int i = 0; i < 4; ++i)
		FastMemSet(pauseData.pGenericBuffer[i], 0, 0x800);
}

extern "C" GAME_SECTION(AllocateGenericBuffersOnInit) void AllocateGenericBuffersOnInit()
{
	for (int i = 0; i < 4; ++i) {
		pauseData.pGenericBuffer[i] = pauseData.pHeap1;
		pauseData.pHeap1 += 0x800;
	}
	Pause_InitGenericBuffers();
}

extern "C" GAME_SECTION(InitPauseMode) void InitPauseMode()
{
	if (!pauseData.reentering || pauseData.redoPauseMap) {
		VU1_syncChain(1);
		sceGsSyncV(0);
		++gsFrame;
		pauseData.gsBaseOriginal = GSbase;
		pauseData.pHeap0 = pauseHeaps[3] + 0x30000;
		pauseData.pHeap1 = pauseHeaps[4] + 0x30000;
		vu1_bufSize = 0x30000;
		AllocateGenericBuffersOnInit();

		pauseData.pHeap0 += 0xc000;
		pauseData.pHeap1 += 0xc000;
		pauseData.pHudBanks = pauseData.pHeap0;
		pauseData.pCapture = pauseData.pHeap1;
		pauseData.pHeap0 += 0x30000;
		pauseData.pHeap1 += 0xe0000;
		pauseData.pPibs0 = pauseData.pHeap0;
		pauseData.pPibs1 = pauseData.pHeap1;
		pauseData.pHeap0 += 0xd6400;
		pauseData.pHeap1 += 0x61c00;
		PIB_reset(1);

		EngScratchPadSize = 0x2000;
		ShadowScratchPadSize = 0x1000;
		VU1_initChain();
		StashGSMem(pauseData.pCapture, GSmem[1], Scrn[1] << 11);
	}
	pauseData.reentering = false;
	pauseData.redoPauseMap = false;
	pauseData.exitRequest = 0;
}

extern "C" GAME_SECTION(Init___dupe26) void Init___dupe26(GuiState &state)
{
	InitPauseMode();
	SetEngineState(&state, 1);
}

extern "C" GAME_SECTION(Update___dupe90) void Update___dupe90(GuiState &state)
{
	ExitState(state);
}

extern "C" GAME_SECTION(DeInit) void DeInit(GuiState &state)
{
}

extern "C" GAME_SECTION(Pause_PreRender) void Pause_PreRender()
{
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D3398,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(PreRender) void PreRender(GuiState &state)
{
	Pause_PreRender();
}

extern "C" GAME_SECTION(Mode_PauseUnInit) void Mode_PauseUnInit()
{
	Help_KillMenuMessage();
	VU1_setBufSizeByLevel();
	pauseData.pPibs0 = 0;
	pauseData.pPibs1 = 0;
	pauseData.pHudBanks = 0;
	if (!pauseData.reentering)
		pauseData.pCapture = 0;

	bool keepPaused = false;
	pauseMobyInterface_t *iface = MobyGetInterface___dupe2(0x208a, 0, sizeof(pauseMobyInterface_t));
	if (iface && iface->keepPaused && iface->active && iface->active())
		keepPaused = iface->keepPaused();
	if (!mf_levelControllerInterface->isSwitchingMissions() && !SwitchingLevels() &&
		!keepPaused && pendingGameMode != 5 && gameMode != 5) {
		snd_ContinueAllSoundsInGroup(0xcd);
		UnPauseAll(&StreamSys, 1);
		music_Unpause();
	}
	snd_FlushSoundCommands();
	sound_Update();
	InitPadRing(0);
	SuspendGameTimer = 0;
	SetPmMemory(0);
	if (!pendingGameMode)
		sound_CorePlay(0xffffffff, 0, 0);
	Pause_ClearExitFromElsewhere();
}

extern "C" GAME_SECTION(Update_HudBitsRepeat) void Update_HudBitsRepeat()
{
	for (int i = 0; i < *gNumLocalHeroes; ++i) {
		PAD *pad = GB_GetLocalHeroFromSlot(i)->pPad;
		if (pad) {
			if (previousBits[i] == pad->hudBits && previousBits[i]) {
				if (--repeatTimer[i] <= 0) {
					repeatTimer[i] = 5;
					pad->hudBitsOn = pad->hudBits & hudBitsMask;
				}
			} else {
				repeatTimer[i] = 20;
			}
			previousBits[i] = pad->hudBits;
		}
	}
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D3618,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(ProcessPauseExitRequest) void ProcessPauseExitRequest()
{
	switch (pauseData.exitRequest) {
	case 0:
	case 2:
	case 4:
		break;
	case 5:
		RestartGame();
		mode_pop(0, 0);
		break;
	case 3:
		mode_requestChange(4, 1, 10, 0, 0);
		break;
	case 1:
		SwitchToLevel(pauseData.pendingLevel, false, -1);
		mode_pop(0, 0);
		break;
	case 6:
		mode_pop(0, 0);
		break;
	}
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D36D0,
	"\tsw $0, 0x54($2)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(GetPauseModeEntryState) GuiState &GetPauseModeEntryState()
{
	if (!pauseEntryReady) {
		initScreenState(&pauseEntryState, Init___dupe26, DeInit, Update___dupe90, PreRender, 0);
		pauseEntryReady = 1;
	}
	return pauseEntryState;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D3740,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(PIB_reset) void PIB_reset(int mode)
{
	char *heap0 = pauseData.pPibs0;
	char *heap1 = pauseData.pPibs1;
	int small0, large0, large1;
	if (!mode) {
		small0 = 1;
		large0 = 0;
		large1 = 0;
	} else {
		small0 = 3;
		large0 = 2;
		large1 = 1;
	}

	int i = 0;
	int end = small0;
	for (; i < end; ++i) {
		PIBs[i].data = heap0;
		PIBs[i].type = 0;
		heap0 += 0x12c00;
	}
	++end;
	for (; i < end; ++i) {
		PIBs[i].data = heap1;
		PIBs[i].type = 0;
		heap1 += 0x12c00;
	}
	end += large0;
	for (; i < end; ++i) {
		PIBs[i].data = heap0;
		PIBs[i].type = 1;
		heap0 += 0x4f000;
	}
	end += large1;
	for (; i < end; ++i) {
		PIBs[i].data = heap1;
		PIBs[i].type = 1;
		heap1 += 0x4f000;
	}
	for (; i < 7; ++i) {
		PIBs[i].type = 0;
		PIBs[i].data = 0;
	}
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004D38D0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $2, $0, 0x1\n"
	"\tnop\n"
	"\taddiu $2, $0, 0x1\n"
	"\tnop\n"
	"\tswc1 $f0, -0x4000($28)\n"
	"\tnop\n");
