#include "common.h"
#include "game_section.h"
#include "guber/LocalHero.h"



/* Recovered from the retail boot instructions, using names from the prototype's debug data. */
typedef struct pushedMode {
	/* 0x00 */ int mode;
	/* 0x04 */ int rmc0;
	/* 0x08 */ int rmc1;
} pushedMode_t;
int modeStackIndex __asm__("modeStackIndex") GAME_GP_DATA = 0;
extern pushedMode_t modeStack[8] __asm__("modeStack");
int mode_peek() __asm__("mode_peek");

extern int modePauseModeCoolDown __asm__("D_21F2E0");
void RefreshPauseModeCoolDown(int frames) __asm__("RefreshPauseModeCoolDown");
extern int modeRequestDelayCounter __asm__("modeRequestDelayCounter");
void SetModeChangeRequestDelay(int numberOfFrames) __asm__("SetModeChangeRequestDelay");
extern int pendingGameMode __asm__("pendingGameMode");
extern int gameMode __asm__("gameMode");
bool IsThisGameModePending(int gameMode) __asm__("IsThisGameModePending");

extern int g_gameType __asm__("g_gameType");
extern int g_gameRules __asm__("g_gameRules");
extern int InTheEndOfGameSequence __asm__("InTheEndOfGameSequence");
extern Hero *g_Hero[10] __asm__("g_Hero");
extern unsigned char gModePauseDisabledFlags[] __asm__("D_3D7D70");
int rmc_arg0 __asm__("rmc_arg0") GAME_GP_DATA = 0;
int rmc_arg1 __asm__("rmc_arg1") GAME_GP_DATA = 0;
char *rmc_callback_flag __asm__("rmc_callback_flag") GAME_GP_DATA = 0;
int MCSTATE_GetState() __asm__("MCSTATE_GetState");
int mode_pop(int arg0, int arg1) __asm__("mode_pop");
int mode_requestChange(int newMode, int switchType, int arg0, int arg1, char *callback_flag) __asm__("mode_requestChange");
inline unsigned char isModePauseDisabled(int mode)
{
	unsigned char flag;
	if (mode >= 0) flag = gModePauseDisabledFlags[mode];
	else flag = 0;
	return flag;
}







































GAME_SECTION(RefreshPauseModeCoolDown) void RefreshPauseModeCoolDown(int frames)
{
	modePauseModeCoolDown = frames;
}

JUNK_ASM(func_0047F540,
	"\tsw $2, -0x4000($28)\n"
	"\tnop\n");

GAME_SECTION(SetModeChangeRequestDelay) void SetModeChangeRequestDelay(int numberOfFrames)
{
	modeRequestDelayCounter = numberOfFrames;
}

GAME_SECTION(IsThisGameModePending) bool IsThisGameModePending(int gameMode)
{
	return pendingGameMode == gameMode;
}

GAME_SECTION(mode_requestChange) int mode_requestChange(int newMode, int switchType, int arg0, int arg1, char *callback_flag)
{
	int ret;
	int iHeroLoopIndex;
	Hero *pLoopHero;
	int deadPlayers;
	if (callback_flag) *callback_flag = 0;
	ret = -1;
	if (pendingGameMode == -2) ret = 0;
	if (switchType == 1 && modeStackIndex >= 8) ret = -2;
	if (isModePauseDisabled(newMode)) ret = -3;
	if (g_gameType != 1) {
		deadPlayers = 0;
		for (iHeroLoopIndex = 0, pLoopHero = g_Hero[0]; iHeroLoopIndex < 10; iHeroLoopIndex++, pLoopHero = g_Hero[iHeroLoopIndex]) {
			if (!pLoopHero) continue;
			if (pLoopHero->hitPoints != 0.0f) continue;
			deadPlayers++;
			if (gameMode == 0 && MCSTATE_GetState() == 3) continue;
			if (g_gameType == 0 && g_gameRules == 1 && deadPlayers < 2 && InTheEndOfGameSequence) continue;
			ret = -4;
			break;
		}
	}
	if (ret == 0) {
		if (switchType == 1) {
			int index = modeStackIndex;
			modeStackIndex = index + 1;
			modeStack[index].mode = gameMode;
			modeStack[index].rmc0 = rmc_arg0;
			modeStack[index].rmc1 = rmc_arg1;
		}
		pendingGameMode = newMode;
		rmc_arg0 = arg0;
		rmc_arg1 = arg1;
		rmc_callback_flag = callback_flag;
	}
	return ret;
}

/* Not byte-exact yet: 18 instruction words differ from retail (equivalent select sequence and scheduling only). */
GAME_SECTION(mode_pop) int mode_pop(int arg0, int arg1)
{
	int iHeroLoopIndex;
	Hero *pLoopHero;
	int ret;
	int index;

	index = modeStackIndex;
	register int one __asm__("$8") = 1;
	ret = one;
	if (pendingGameMode == -2 && index != 0) ret = 0;
	for (iHeroLoopIndex = 0, pLoopHero = g_Hero[0]; iHeroLoopIndex < 10; iHeroLoopIndex++, pLoopHero = g_Hero[iHeroLoopIndex]) {
		if (pLoopHero && gameMode != 4 && gameMode != -1 && pLoopHero->hitPoints == 0.0f && gameMode != 3) {
			if (g_gameType != 0 || g_gameRules != one || InTheEndOfGameSequence == 0) ret = -1;
		}
	}
	if (ret == 0) {
		rmc_callback_flag = 0;
		pendingGameMode = modeStack[index - 1].mode;
		rmc_arg0 = arg0;
		rmc_arg1 = arg1;
		modeStackIndex = index - 1;
	}
	return ret;
}

GAME_SECTION(mode_peek) int mode_peek()
{
	if (modeStackIndex != 0) return modeStack[modeStackIndex - 1].mode;
	return -2;
}
