#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "draw.h"
#include "globals.h"
#include "gameglobals.h"
#include "help.h"
#include "fonts.h"
#include "memcard.h"
#include "pad.h"
#include "wad.h"
#include "iopload.h"
#include "sound.h"
#include "fs.h"
#include "guber/Hero.h"

int bootTimeOutCounter __asm__("D_21E1E8") GAME_GP_DATA = 0;
void Boot_ResetTimeOutCounter() __asm__("Boot_ResetTimeOutCounter");
int GetCurrentFrameRate() __asm__("GetCurrentFrameRate");
void InitForCheats() __asm__("InitForCheats");
void LevelTScene_VoxShuttle_UpdateFX() __asm__("LevelTScene_VoxShuttle_UpdateFX");
void LevelTScene_VoxShuttle_UpdateMonitors() __asm__("LevelTScene_VoxShuttle_UpdateMonitors");
void UpdateSceneMonitors() __asm__("UpdateSceneMonitors");
void mode_lobbyInit() __asm__("mode_lobbyInit");
void mode_lobbyUnInit() __asm__("mode_lobbyUnInit");
void _mode_creditsInit() __asm__("_mode_creditsInit");
void mode_creditsInit() __asm__("mode_creditsInit");
void _mode_creditsUnInit() __asm__("_mode_creditsUnInit");
void mode_creditsUnInit() __asm__("mode_creditsUnInit");
struct BootMemoryMap;
extern MEMSLOTS MemSlots __asm__("D_0023AB00");
BootMemoryMap *bmmRet __asm__("bmmRet") GAME_GP_DATA = 0;
int bmmRetGuard __asm__("bmmRetGuard") GAME_GP_DATA = 0;
BootMemoryMap *GetBootMemoryMap() __asm__("GetBootMemoryMap");

extern SceneDef Scene __asm__("Scene");
extern void *pRegistered_PostDraws __asm__("pRegistered_PostDraws");
void RegisterDrawFunction(void *&, void (*)(moby *), MobyInstance *) __asm__("RegisterDrawFunction");
void Level_PostTransitionFX(moby *) __asm__("Level_PostTransitionFX");
void Level_TransitionFX(bool) __asm__("Level_TransitionFX");
void *GetBootPlate(int) __asm__("GetBootPlate");


struct LangOffset {
	/* 0x00 */ int offset;
	/* 0x04 */ int size;
};
extern HelpDef Help __asm__("Help");
extern HelpMsg *HelpMsgs __asm__("HelpMsgs");
LangOffset *helpLangTable __asm__("D_21E1CC") GAME_GP_DATA = 0;
char *helpDecompBuffer __asm__("D_21E1C8") GAME_GP_DATA = 0;
int FastDecompress(char *, char *) __asm__("FastDecompress");
void SetLanguage(unsigned short language) __asm__("SetLanguage");

GAME_SECTION(LevelTScene_VoxShuttle_UpdateMonitors) void LevelTScene_VoxShuttle_UpdateMonitors()
{
}

GAME_SECTION(LevelTScene_VoxShuttle_UpdateFX) void LevelTScene_VoxShuttle_UpdateFX()
{
}

GAME_SECTION(UpdateSceneMonitors) void UpdateSceneMonitors()
{
}

GAME_SECTION(InitForCheats) void InitForCheats()
{
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/bmain", Level_PostTransitionFX);

GAME_SECTION(Level_TransitionFX) void Level_TransitionFX(bool b)
{
	RegisterDrawFunction(pRegistered_PostDraws, Level_PostTransitionFX, Scene.actors[0]);
}

GAME_SECTION(SetLanguage) void SetLanguage(unsigned short language)
{
	char *src = 0;
	int i;
	LangOffset *table = helpLangTable;
	if (!table || !helpDecompBuffer) return;
	bootSettings.Language = language;
	switch ((unsigned char)bootSettings.Language) {
	case 0:
	case 1:
		src = (char *)table + table[0].offset;
		break;
	case 2:
		src = (char *)table + table[1].offset;
		break;
	case 3:
		src = (char *)table + table[2].offset;
		break;
	case 4:
		src = (char *)table + table[3].offset;
		break;
	case 5:
		src = (char *)table + table[4].offset;
		break;
	}
	FastDecompress(src, helpDecompBuffer);
	HelpMsgs = (HelpMsg *)helpDecompBuffer;
	Help.num_message = *(unsigned int *)HelpMsgs >> 4;
	for (i = 0; i < Help.num_message; i++) *(int *)&HelpMsgs[i].text += (int)HelpMsgs;
}

GAME_SECTION(GetCurrentFrameRate) int GetCurrentFrameRate()
{
	return 0;
}

GAME_SECTION(mode_creditsInit) void mode_creditsInit()
{
	_mode_creditsInit();
}

GAME_SECTION(mode_creditsUnInit) void mode_creditsUnInit()
{
	_mode_creditsUnInit();
}

GAME_SECTION(mode_lobbyUnInit) void mode_lobbyUnInit()
{
}

GAME_SECTION(mode_lobbyInit) void mode_lobbyInit()
{
}

JUNK_ASM(func_00437E20,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

GAME_SECTION(GetBootMemoryMap) BootMemoryMap *GetBootMemoryMap()
{
	if (bmmRetGuard == 0) {
		bmmRetGuard = 1;
		bmmRet = (BootMemoryMap *)((char *)MemSlots.level_base + 0x900000);
	}
	return bmmRet;
}

GAME_SECTION(GetBootPlate) void *GetBootPlate(int iPlate)
{
	return (char *)GetBootMemoryMap() + iPlate * 0xd0800;
}

JUNK_ASM(func_00437EA8,
	"\tsw $4, -0x4000($28)\n"
	"\tnop\n");

void FontSet(int) __asm__("FontSet");
void SetFontWindow(FontWindow *window, int win_top, int win_bot, int win_left, int win_right, int text_x, int text_y, int line_spacing, int flags) __asm__("SetFontWindow");
void FontPrintWindow(FontWindow *, unsigned long, char *, int, float, float, unsigned long) __asm__("FontPrintWindow");
char *msg_string(int) __asm__("msg_string");
extern "C" int sprintf(char *, const char *, ...);
void QueueMovie(MovieQueue *, int) __asm__("QueueMovie");
int PlayNextQueuedMovie(MovieQueue *) __asm__("PlayNextQueuedMovie");
void UpdateBoot() __asm__("UpdateBoot");
extern memcard_globals g_memcard __asm__("D_171948");
extern MovieQueue gMovieQueue __asm__("gMovieQueue");
extern GameSettings Settings __asm__("bootSettings");
extern PAD *pPad0 __asm__("pPad0");
int in_boot_state __asm__("in_boot_state") GAME_GP_DATA = 0;
extern int g_easyAbort __asm__("g_easyAbort");
int boot_state __asm__("D_21E1F0") GAME_GP_DATA = 0;
int state_timer __asm__("D_21E1F4") GAME_GP_DATA = 0;
int bootAbort __asm__("D_21E30C") GAME_GP_DATA = 0;
float bootTextSize __asm__("D_21E318") GAME_GP_DATA = 1.0f;
extern char bootTextFormat[] __asm__("D_21E310");
extern char misc_text_buffer[] __asm__("misc_text_buffer");
extern char g_load_specific_modules __asm__("g_load_specific_modules");
extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");
extern unsigned char InFrontEnd __asm__("InFrontEnd");
extern int g_SkipBootIntro __asm__("g_SkipBootIntro");
void *irxwadBuffer __asm__("D_21E1D0") GAME_GP_DATA = 0;
void *irxwadCompressed __asm__("D_21E1D4") GAME_GP_DATA = 0;
extern wadinfo g_wad __asm__("D_001C2040");
extern Hero *g_Hero[10] __asm__("g_Hero");
extern music_Globals Music __asm__("Music");
extern int pendingGameMode __asm__("pendingGameMode");
extern int gameMode __asm__("gameMode");
extern int lastGameMode __asm__("lastGameMode");
extern int gameModeTimer __asm__("gameModeTimer");
extern int gsFrame __asm__("gsFrame");
extern int CoreSoundCnt __asm__("CoreSoundCnt");
extern SoundDef *LevelSounds __asm__("LevelSounds");
extern SoundDef fake_level_sounds[] __asm__("fake_level_sounds");
/* the first two words of dltypes LEVELLOAD (state, level_data); retail names level_data LevelLoad */
extern void *LevelLoadState[2] __asm__("LevelLoadState");
extern int nwLobbyInitIntoScreen __asm__("nwLobbyInitIntoScreen");
extern void *g_PatchData __asm__("g_PatchData");
extern int g_newlevel __asm__("g_newlevel");
extern PAD *pPad1 __asm__("pPad1");
int g_bmainMenuTimeout __asm__("g_bmainMenuTimeout") GAME_GP_DATA = 0;
extern unsigned long frm_clock_time __asm__("frm_clock_time");
extern long bootDmaChain[] __asm__("D_1170D0");
extern int GSloc __asm__("GSloc");
extern GSMEM GSmem __asm__("GSmem");
int bootPlateIndex __asm__("D_21E2E4") GAME_GP_DATA = 0;
int bootPlateFade __asm__("D_21E2E8") GAME_GP_DATA = 0;
extern float NtscPalFrameTimeInSecondsFloat __asm__("NtscPalFrameTimeInSecondsFloat");
extern float gs_usage __asm__("gs_usage");
extern SoundGlobals Sound __asm__("Sound");
extern int g_newlevelnum __asm__("g_newlevelnum");

void startlevel() __asm__("startlevel");
void InitOnce() __asm__("InitOnce");
void InitNoNetHeap() __asm__("InitNoNetHeap");
void DeinitNoNetHeap() __asm__("DeinitNoNetHeap");
void SetBackgroundColor(int r, int g, int b) __asm__("SetBackgroundColor");
void PutDrawBufferLarge() __asm__("PutDrawBufferLarge");
void PutDrawBufferSmall() __asm__("PutDrawBufferSmall");
void ClearDrawBufferLarge(int) __asm__("ClearDrawBufferLarge");
void ResetGsRegisters() __asm__("ResetGsRegisters");
void ResetGsRegistersPr() __asm__("ResetGsRegistersPr");
extern "C" int sceGsSyncV(int) __asm__("sceGsSyncV");
void PutDispBuffer() __asm__("PutDispBuffer");
int music_Sync(int) __asm__("music_Sync");
void music_LoadBankFromEE(void *data, int slot) __asm__("music_LoadBankFromEE");
void music_Update() __asm__("music_Update");
void LoadHudBanks() __asm__("LoadHudBanks");
void mode_doChange() __asm__("mode_doChange");
void Ige_InitOnce() __asm__("Ige_InitOnce");
int Ige_Init() __asm__("Ige_Init");
void Ige_Update() __asm__("Ige_Update");
void Ige_UpdateCanvas(int) __asm__("Ige_UpdateCanvas");
void Ige_RenderEnginePreDraws() __asm__("Ige_RenderEnginePreDraws");
void Ige_RenderCanvas(int) __asm__("Ige_RenderCanvas");
void Ige_RenderEnginePostDraws() __asm__("Ige_RenderEnginePostDraws");
int SetCurrentCanvas(int) __asm__("SetCurrentCanvas___dupe2");
int GuiMenu_GetScreen(int) __asm__("GuiMenu_GetScreen");
void GUI_GoToState(int, int) __asm__("GUI_GoToState");
void UnloadSinglePlayerIOPModules() __asm__("UnloadSinglePlayerIOPModules");
void UnloadMultiPlayerIOPModules() __asm__("UnloadMultiPlayerIOPModules");
void UninitializeCoreIOPModules() __asm__("UninitializeCoreIOPModules");
void InitializeCoreIOPModules() __asm__("InitializeCoreIOPModules");
void LoadMultiPlayerIOPModules(void *irx_data) __asm__("LoadMultiPlayerIOPModules");
void LoadSinglePlayerIOPModules(void *irx_data) __asm__("LoadSinglePlayerIOPModules");
void wad_GetSectors(int sector, int count, void *buf) __asm__("wad_GetSectors");
void SwitchToLevel(int, int, int) __asm__("SwitchToLevel");
void FastMemZero(void *, int) __asm__("FastMemZero");
void SetVideoMode() __asm__("SetVideoMode");
void SetupFS_AA_buffer(int, int, int, int, int, int) __asm__("SetupFS_AA_buffer");
void VU0_loadMicroProgram(long *) __asm__("VU0_loadMicroProgram");
void VU1_sendChain() __asm__("VU1_sendChain");
void VU1_swapChain() __asm__("VU1_swapChain");
void VU1_syncChain(int) __asm__("VU1_syncChain");
void AA_DisplayPass(int) __asm__("AA_DisplayPass");
void UpdatePads() __asm__("UpdatePad___dupe2");
unsigned long UploadGSMemLinear(void *ram, int gs_loc, int width, int height) __asm__("UploadGSMemLinear");
void DrawRectOverlay(int, int, int, int, unsigned long) __asm__("DrawRectOverlay");
void DrawIOPInfo() __asm__("DrawIOPInfo");
void SetupGifPaging(int) __asm__("SetupGifPaging");
void DoGifPaging() __asm__("DoGifPaging");
void UpdateModeMovie(void *, unsigned int, void *, unsigned int, void *, unsigned int) __asm__("UpdateModeMovie");
void sound_Update() __asm__("sound_Update");
void memcard_Update() __asm__("memcard_Update");
void UpdateMCState() __asm__("UpdateMCState");
void snd_UnloadBank(unsigned int) __asm__("snd_UnloadBank");
void DoSpaceTransition() __asm__("DoSpaceTransition");

#define BOOT_RCNT1_COUNT (*(volatile unsigned int *)0x10000800)

GAME_SECTION(startlevel) void startlevel()
{
	int iHeroLoopIndex;
	Hero *pLoopHero;
	int real_NTSCProgressive;
	bootwad *bootwad_addr;
	void *comp_addr;
	int game_mode_stash;

	g_load_specific_modules = 0;
	*gNumLocalHeroes = 1;
	InFrontEnd = 1;
	*gNumLocalHeroes = 1;
	if (g_SkipBootIntro == 1) boot_state = 7;
	real_NTSCProgressive = progressiveScan;
	progressiveScan = 0;
	in_boot_state = 1;
	InitOnce();
	InitNoNetHeap();
	helpDecompBuffer = (char *)MemSlots.level_base;
	helpLangTable = (LangOffset *)(helpDecompBuffer + 0x400000);
	irxwadBuffer = (char *)helpLangTable + 0x300000;
	irxwadCompressed = (char *)irxwadBuffer + 0x100000;
	Fs::Sync(1);
	Fs::Load(0, (unsigned int)helpLangTable, g_wad.misc.bootwad.offset + g_wad.misc.sector, g_wad.misc.bootwad.length, 0, 0, 0);
	SetBackgroundColor(0, 0, 0);
	PutDrawBufferLarge();
	ClearDrawBufferLarge(0);
	ResetGsRegisters();
	for (iHeroLoopIndex = 0, pLoopHero = g_Hero[0]; iHeroLoopIndex < 10; iHeroLoopIndex++, pLoopHero = g_Hero[iHeroLoopIndex]) {
		if (pLoopHero) pLoopHero->hitPoints = 1.0f;
	}
	Music.off = 0;
	pendingGameMode = -2;
	gameMode = 0;
	lastGameMode = 0;
	gameModeTimer = 0;
	gsFrame = 0;
	sceGsSyncV(0);
	PutDispBuffer();
	gsFrame = 0;
	sceGsSyncV(0);
	PutDispBuffer();
	music_Sync(1);
	bootwad_addr = (bootwad *)helpLangTable;
	FastDecompress((char *)bootwad_addr + bootwad_addr->sram.offset, (char *)MemSlots.level_base);
	music_LoadBankFromEE(MemSlots.level_base, 0);
	CoreSoundCnt = 0x52;
	LevelSounds = fake_level_sounds;
	{
		int i;
		for (i = 0; i < 4; i++) {
			FastDecompress((char *)bootwad_addr + bootwad_addr->boot_plates[i].offset, (char *)GetBootPlate(i));
		}
	}
	{
		int ib;
		for (ib = 0; ib < 6; ib++) {
			bootwad_addr->hudwad_c[ib].offset -= 8;
		}
	}
	LevelLoadState[1] = &bootwad_addr->french;
	LoadHudBanks();
	SetLanguage((unsigned char)Settings.Language);
	mode_doChange();
	Ige_InitOnce();
	Ige_Init();
	GUI_GoToState(0, 2);
	UnloadSinglePlayerIOPModules();
	UnloadMultiPlayerIOPModules();
	UninitializeCoreIOPModules();
	InitializeCoreIOPModules();
	comp_addr = irxwadCompressed;
	wad_GetSectors(g_wad.misc.irx.offset + g_wad.misc.sector, g_wad.misc.irx.length, comp_addr);
	FastDecompress((char *)comp_addr, (char *)irxwadBuffer);
	if (nwLobbyInitIntoScreen == 2) {
		*gNumLocalHeroes = 1;
		SwitchToLevel(0, 1, -1);
		UnloadSinglePlayerIOPModules();
		LoadMultiPlayerIOPModules(irxwadBuffer);
	}
	if (g_PatchData) FastMemZero(g_PatchData, 0x10000);
	progressiveScan = real_NTSCProgressive;
	if (real_NTSCProgressive == 1) {
		SetVideoMode();
		SetupFS_AA_buffer(0x200, 0x1a0, 0x280, 0x1c0, 0, 0);
	}
	while (!g_newlevel) {
		if (pPad0->bits || pPad1->bits) g_bmainMenuTimeout = 0;
		frm_clock_time += BOOT_RCNT1_COUNT;
		BOOT_RCNT1_COUNT = 0;
		VU0_loadMicroProgram(bootDmaChain);
		VU1_sendChain();
		VU1_swapChain();
		PutDrawBufferSmall();
		AA_DisplayPass(1);
		PutDrawBufferLarge();
		ClearDrawBufferLarge(0);
		game_mode_stash = gameMode;
		GSloc = GSmem.perm_bank;
		switch (game_mode_stash) {
		case -1:
		case 0:
			if (in_boot_state) {
				UpdatePads();
				UpdateBoot();
				break;
			}
			UploadGSMemLinear((char *)GetBootPlate(bootPlateIndex) + 0x10, GSmem.draw, 0x200, 0x1a0);
			DrawRectOverlay(0, 0x1a0, 0, 0x200, bootPlateFade);
			UpdatePads();
			if (bootPlateFade) bootPlateFade -= 0x1000000;
			DrawIOPInfo();
			SetupGifPaging(0);
			DrawIOPInfo();
			SetCurrentCanvas(0);
			DrawIOPInfo();
			Ige_Update();
			DrawIOPInfo();
			Ige_UpdateCanvas(0);
			DrawIOPInfo();
			Ige_RenderEnginePreDraws();
			DrawIOPInfo();
			Ige_RenderCanvas(0);
			DrawIOPInfo();
			Ige_RenderEnginePostDraws();
			DrawIOPInfo();
			DoGifPaging();
			DrawIOPInfo();
			if (GuiMenu_GetScreen(0) == 0x20) {
				if (++g_bmainMenuTimeout > 7200) {
					gMovieQueue.intro = 1;
					g_easyAbort = 0;
					if (Settings.Wide & 0xff) QueueMovie(&gMovieQueue, 0x17);
					else QueueMovie(&gMovieQueue, 0x18);
					PlayNextQueuedMovie(&gMovieQueue);
					g_bmainMenuTimeout = 0;
				}
			}
			break;
		case 1:
			UpdateModeMovie(0, 0, 0, 0, 0, 0);
			break;
		case 3:
		case 4:
		case 16:
			UpdatePads();
			music_Sync(0);
			music_Update();
			break;
		}
		gameModeTimer++;
		sound_Update();
		Fs::Update(NtscPalFrameTimeInSecondsFloat);
		memcard_Update();
		UpdateMCState();
		VU1_syncChain(1);
		gs_usage = (float)BOOT_RCNT1_COUNT / (Settings.PalMode != 1 ? Settings.PalMode / 2 * 9600.0f + 9600.0f : 11520.0f);
		ResetGsRegistersPr();
		mode_doChange();
		if (gameMode != game_mode_stash) gameModeTimer = 0;
		gsFrame++;
		sceGsSyncV(0);
	}
	{
		int i;
		for (i = 0; i < 0x84; i++) {
			if (Sound.handles[i]) {
				snd_UnloadBank(Sound.handles[i]);
				Sound.handles[i] = 0;
			}
		}
	}
	UninitializeCoreIOPModules();
	if ((unsigned int)(g_newlevelnum - 0x29) < 0xf || (unsigned int)(g_newlevelnum - 0x3d) < 0xf || g_newlevelnum == 0) LoadMultiPlayerIOPModules(irxwadBuffer);
	else LoadSinglePlayerIOPModules(irxwadBuffer);
	DoSpaceTransition();
	DeinitNoNetHeap();
}


/* Boot memory card checks are done: drop the change flag and queue the default memcard stage. */
static inline void bootMemcardDone()
{
	g_memcard.memcards[0].changed = 0;
	if (g_memcard.nextstage < 0) {
		g_memcard.nextslot = 0;
		g_memcard.nextstage = 7;
	}
}

/* Not byte-exact yet: 281 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(UpdateBoot) void UpdateBoot()
{
	FontWindow window;
	int fade;
	int rgba;
	int next;

	if (state_timer < 0x96)
		fade = (state_timer - 0xf) * 0xe0 / 0x3c;
	else
		fade = (0x11d - state_timer) * 0xe0 / 0x3c;
	state_timer++;
	if (fade < 0)
		fade = 0;
	if (fade > 0xe0)
		fade = 0xe0;
	rgba = fade | (fade << 16 | (fade << 8 | 0x80000000));
	FontSet(1);
	switch (boot_state) {
	case 0:
		in_boot_state = 1;
		if (g_memcard.stage == 2 && g_memcard.nextstage < 0)
			break;
		boot_state = 1;
		break;
	case 1:
	case 2:
	case 3:
		in_boot_state = 1;
		if (g_memcard.stage == 2 && g_memcard.nextstage < 0) {
			if (g_memcard.memcards[0].type == 2 && (!g_memcard.memcards[0].format || g_memcard.memcards[0].saveslot >= -1 || g_memcard.memcards[0].free >= 400)) {
				bootMemcardDone();
				state_timer = 0;
				boot_state = 4;
			} else {
				if (g_memcard.memcards[0].type != 2)
					boot_state = g_memcard.stage;
				else if (g_memcard.memcards[0].saveslot != -4)
					boot_state = 3;
				bootMemcardDone();
			}
		}
		if (state_timer > 0x5a && (pPad0->bitsOn & 0xffff0fff)) {
			bootMemcardDone();
			state_timer = 0;
			boot_state = 4;
		}
		if (boot_state == 2) {
			FontSet(0);
			sprintf(misc_text_buffer, bootTextFormat, msg_string(0x19d), msg_string(0x24f));
		} else if (boot_state == 3) {
			FontSet(0);
			sprintf(misc_text_buffer, bootTextFormat, msg_string(0x198), msg_string(0x24f));
		} else {
			break;
		}
		SetFontWindow(&window, 0, 0x1e0, 0x2c, 0x1d4, 0x100, 200, 0x10, 3);
		FontPrintWindow(&window, 0x80b0b0b0, misc_text_buffer, -1, 1.0f, 1.0f, 0x80000000);
		break;
	case 4:
		in_boot_state = 1;
		FontSet(0);
		SetFontWindow(&window, 0, 0x1e0, 0x2c, 0x1d4, 0x100, 0x168, 0x10, 3);
		FontPrintWindow(&window, rgba, msg_string(0x242), -1, 1.0f, 1.0f, 0x80000000);
		FontSet(2);
		SetFontWindow(&window, 0, 0x1e0, 0xc, 500, 0x100, 200, 0x10, 3);
		FontPrintWindow(&window, rgba, msg_string(0x1827), -1, bootTextSize, bootTextSize, 0x80000000);
		FontSet(0);
		if (g_memcard.memcards[0].saveslot == -1 && (pPad0->bitsOn & 0xffff0fff))
			bootAbort = 1;
		if (state_timer < 0x12d)
			break;
		next = bootAbort ? 8 : 6;
	setState:
		state_timer = 0;
		boot_state = next;
		break;
	case 6:
		in_boot_state = 1;
		FontSet(2);
		SetFontWindow(&window, 0, 0x1e0, 0x20, 0x1e0, 0x100, 200, 0x15, 3);
		FontPrintWindow(&window, rgba, msg_string(0x1b75), -1, 1.0f, 1.0f, 0x80000000);
		FontSet(0);
		if (g_memcard.memcards[0].saveslot == -1 && (pPad0->bitsOn & 0xffff0fff)) {
			state_timer = 0;
			boot_state = 7;
			in_boot_state = 0;
			break;
		}
		if (state_timer < 0x12d)
			break;
		if (g_memcard.memcards[0].saveslot == -1)
			g_easyAbort = 0;
		else
			g_easyAbort = 0x80;
		gMovieQueue.intro = 1;
		if (Settings.Wide)
			QueueMovie(&gMovieQueue, 0x17);
		else
			QueueMovie(&gMovieQueue, 0x18);
		PlayNextQueuedMovie(&gMovieQueue);
		state_timer = 0;
		boot_state = 7;
		in_boot_state = 0;
		break;
	case 7:
		next = 8;
		goto setState;
	case 8:
		in_boot_state = 0;
		if (g_memcard.stage == 2 && g_memcard.nextstage < 0) {
			g_memcard.nextslot = 0;
			g_memcard.nextstage = 0x18;
		}
		break;
	}
}

JUNK_ASM(func_00438C80,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(Boot_ResetTimeOutCounter) void Boot_ResetTimeOutCounter()
{
	bootTimeOutCounter = 0;
}
