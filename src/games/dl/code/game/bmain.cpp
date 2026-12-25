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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/bmain", startlevel);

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
