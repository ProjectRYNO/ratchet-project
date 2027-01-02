#include "common.h"
#include "types.h"
#include "game_section.h"
#include "pad.h"

typedef int (*memcardCallback_t)();

typedef struct cardState {
	/* 0x00 */ int reserved[2];
	/* 0x08 */ int command;
	/* 0x0c */ int data;
	/* 0x10 */ int result;
} cardState_t;

extern "C" {
	int cardCommand __asm__("D_21FB80") GAME_GP_DATA = 0;
	int cardStep __asm__("D_21FB84") GAME_GP_DATA = 0;
	int saveDelay __asm__("D_21FB8C") GAME_GP_DATA = 0;
	int loadDelay __asm__("D_21FB90") GAME_GP_DATA = 0;
	extern void (*formatCanceled)() __asm__("D_2219EC");
	extern u8 MCSTATE_lastOpLoad;
	extern u8 InFrontEnd;
	extern u8 InEndgame;
	extern PAD *pPad0;
	extern cardState_t D_171948;
	void MCSTATE_SetResponse(int);
	void MCSTATE_ClearCommand(int);
	void MCSTATE_TransToState(int);
	int MCSTATE_CommandIsSet(int);
	void RestartGame();
	void memcard_ResetGame();
	extern char D_21FB98[];
	extern char D_21FBA0[];
	extern char D_3D2B28[];
	extern char D_3D2B40[];
	extern char PIBs[];
	extern int Scrn[];
	int sprintf(char *, const char *, ...);
	char *msg_string(int);
	void FontPrint(float, float, u64, char *, int, float, float, int, bool, u64, float, float);
	int mode_pop(int arg0, int arg1);
	int mode_requestChange(int mode, int type, int arg0, int arg1, char *callback);
	void SetFrontEndState(int value);
	int MCSTATE_GetState();
	int MCSTATE_SetCommand(int command, int data, memcardCallback_t pre, memcardCallback_t post);
	int memcard_SaveNet();
	int memcard_LoadNet();
	void MemcardUserBootView();
	void MemcardUserBootController();
	void exit_state();
}

extern "C" GAME_SECTION(mpMemcardModeInit) void mpMemcardModeInit(int command)
{
	cardCommand = command;
	cardStep = 0;
}

extern "C" GAME_SECTION(mpMemcardAnsweredFormatCanceled) void mpMemcardAnsweredFormatCanceled()
{
	switch (cardStep) {
	case 0:
		if (formatCanceled) {
			formatCanceled();
			formatCanceled = 0;
		}
		mode_pop(0, 0);
		++cardStep;
		break;
	case 1:
		cardStep = 2;
		break;
	case 2:
		exit_state();
		break;
	}
}

extern "C" GAME_SECTION(mpMemcardCheckSave) void mpMemcardCheckSave()
{
	switch (cardStep) {
	case 0:
		MCSTATE_SetCommand(6, 0, 0, 0);
		MCSTATE_lastOpLoad = 1;
		// Fall through.
	case 1:
		mode_requestChange(4, 1, 1, 0, 0);
		++cardStep;
		break;
	case 2:
		exit_state();
		break;
	}
}

extern "C" GAME_SECTION(mpMemcardSave) void mpMemcardSave()
{
	switch (cardStep) {
	case 0:
		MCSTATE_SetCommand(1, 0, memcard_SaveNet, 0);
		// Fall through.
	case 1:
		mode_requestChange(4, 1, 1, 0, 0);
		++cardStep;
		break;
	case 2:
		exit_state();
		break;
	}
}

extern "C" GAME_SECTION(mpMemcardForcedSave) void mpMemcardForcedSave()
{
	switch (cardStep) {
	case 0:
		MCSTATE_SetCommand(2, 0, memcard_SaveNet, 0);
		// Fall through.
	case 1:
		mode_requestChange(4, 1, 1, 0, 0);
		++cardStep;
		break;
	case 2:
		exit_state();
		break;
	}
}

static inline int tickCardDelay(int &delay)
{
	return delay > 0 ? --delay : delay;
}

extern "C" GAME_SECTION(mpMemcardBootSave) void mpMemcardBootSave()
{
	switch (cardStep) {
	case 0:
		MCSTATE_SetCommand(1, 0, 0, 0);
		MemcardUserBootView();
		saveDelay = 30;
		++cardStep;
		break;
	case 1:
		MemcardUserBootView();
		saveDelay = tickCardDelay(saveDelay);
		if (!saveDelay)
			MemcardUserBootController();
		break;
	case 2:
		if (MCSTATE_GetState() == 1 || MCSTATE_GetState() == 18)
			SetFrontEndState(1);
		exit_state();
		break;
	}
}

extern "C" GAME_SECTION(mpMemcardLoad) void mpMemcardLoad()
{
	switch (cardStep) {
	case 0:
		MCSTATE_SetCommand(3, 0, memcard_LoadNet, 0);
		// Fall through.
	case 1:
		mode_requestChange(4, 1, 1, 0, 0);
		++cardStep;
		break;
	case 2:
		exit_state();
		break;
	}
}

extern "C" GAME_SECTION(mpMemcardBootLoad) void mpMemcardBootLoad()
{
	switch (cardStep) {
	case 0:
		MCSTATE_SetCommand(3, 0, memcard_LoadNet, 0);
		MemcardUserBootView();
		loadDelay = 30;
		++cardStep;
		break;
	case 1:
		MemcardUserBootView();
		loadDelay = tickCardDelay(loadDelay);
		if (!loadDelay)
			MemcardUserBootController();
		break;
	case 2:
		exit_state();
		break;
	}
}

extern "C" GAME_SECTION(mpMemcardCreateSave) void mpMemcardCreateSave()
{
	switch (cardStep) {
	case 0:
		cardStep = 1;
		break;
	case 1:
		cardStep = 2;
		break;
	case 2:
		exit_state();
		break;
	}
}

extern "C" GAME_SECTION(mpUpdateModeMemcard) void mpUpdateModeMemcard()
{
	switch (cardCommand) {
	case 1:
		mpMemcardForcedSave();
		break;
	case 2:
		mpMemcardSave();
		break;
	case 3:
		mpMemcardLoad();
		break;
	case 7:
		mpMemcardBootSave();
		break;
	case 8:
		mpMemcardBootLoad();
		break;
	case 5:
		mpMemcardCreateSave();
		break;
	case 4:
		mpMemcardCheckSave();
		break;
	case 6:
		mpMemcardAnsweredFormatCanceled();
		break;
	case 0:
	default:
		mode_pop(0, 0);
		break;
	}
}

extern "C" GAME_SECTION(exit_state) void exit_state()
{
	cardCommand = 0;
}

extern "C" GAME_SECTION(MemcardUserBootView) void MemcardUserBootView()
{
	bool draw = true;
	char *left = 0;
	char *right = 0;
	char *text = D_21FB98;
	switch (MCSTATE_GetState()) {
	case 8:
		left = msg_string(0x8e3);
		right = msg_string(0x8df);
		text = msg_string(0x1a3);
		break;
	case 14:
		if (MCSTATE_lastOpLoad) {
			text = msg_string(0x195);
			left = msg_string(0x11e8);
			break;
		}
		// Fall through.
	case 15:
		left = msg_string(0x8e3);
		right = msg_string(0x8df);
		text = msg_string(0x19f);
		break;
	case 12:
	case 13:
		text = msg_string(0x1af);
		break;
	case 9:
	case 10:
		text = msg_string(0x1ad);
		break;
	case 16:
	case 17:
		text = msg_string(0x1ae);
		break;
	case 25:
	case 29:
		text = msg_string(0x1ab);
		break;
	case 23:
	case 30:
		text = msg_string(0x1ac);
		break;
	case 19:
		text = msg_string(0x1b0);
		left = msg_string(0x2f12);
		break;
	case 20:
		text = msg_string(0x1b2);
		left = msg_string(0x2f12);
		break;
	case 3:
		text = msg_string(0x194);
		break;
	case 21:
		if (MCSTATE_lastOpLoad) {
			text = msg_string(0x195);
			left = msg_string(0x11e8);
		} else if (InFrontEnd) {
			sprintf(PIBs + 0x38, D_21FBA0, D_3D2B28, 1, 1, msg_string(0x19a));
			text = PIBs + 0x38;
			left = msg_string(0x8e2);
			right = msg_string(0x8df);
		} else {
			text = msg_string(0x198);
			left = msg_string(0x11e8);
		}
		break;
	case 24:
		text = msg_string(0x1b2);
		left = msg_string(0x2f12);
		break;
	case 22:
		text = msg_string(0x1b1);
		left = msg_string(0x2f12);
		break;
	case 27:
		left = msg_string(0x8e2);
		right = msg_string(0x8df);
		sprintf(PIBs + 0x38, D_21FBA0, D_3D2B40, 1, 1, msg_string(0x11e8));
		text = PIBs + 0x38;
		break;
	case 26:
		left = msg_string(0x8e2);
		right = msg_string(0x8df);
		text = msg_string(0x1a5);
		break;
	case 4:
	case 5:
	case 6:
		if (InFrontEnd && !MCSTATE_lastOpLoad) {
			left = msg_string(0x8e2);
			right = msg_string(0x8df);
			text = msg_string(0x19b);
		} else if (InEndgame) {
			left = msg_string(0x8e2);
			text = msg_string(0x19b);
		} else {
			if (MCSTATE_lastOpLoad)
				text = msg_string(0x195);
			else
				text = msg_string(0x19d);
			left = msg_string(0x11e8);
		}
		break;
	case 7:
		text = msg_string(0x195);
		left = msg_string(0x11e8);
		break;
	default:
		draw = false;
		break;
	}
	if (draw) {
		if (text)
			FontPrint(Scrn[2], Scrn[3], 0x80d6cbbe, text, -1, 1.0f, 1.0f, 1, false, 0x80000000, 0, 0);
		if (left)
			FontPrint(Scrn[2] - 100, Scrn[3] + 70, 0x80d6cbbe, left, -1, 1.0f, 1.0f, 1, false, 0x80000000, 0, 0);
		if (right)
			FontPrint(Scrn[2] + 100, Scrn[3] + 70, 0x80d6cbbe, right, -1, 1.0f, 1.0f, 1, false, 0x80000000, 0, 0);
	}
}

// Case 22 in retail reads InFrontEnd in the branch delay slot. Loading cardStep
// at the destination immediately overwrites that byte. Here the delay slot
// loads cardStep directly and the branch joins at the same increment.
/* Not byte-exact yet: 2 instruction words differ (99.2%, branch and delay slot). */
extern "C" GAME_SECTION(MemcardUserBootController) void MemcardUserBootController()
{
	switch (MCSTATE_GetState()) {
	case 3:
		if (pPad0->bitsOn & 0x40) {
			MCSTATE_SetResponse(3);
			++cardStep;
		}
		break;
	case 8:
		if (pPad0->bitsOn & 0x20) {
			MCSTATE_SetCommand(5, 0, 0, 0);
		} else if (pPad0->bitsOn & 0x10) {
			if (InEndgame) {
				RestartGame();
			} else {
				MCSTATE_SetResponse(2);
				MCSTATE_ClearCommand(1);
				MCSTATE_ClearCommand(3);
				if (!InFrontEnd)
					mode_pop(6, 0);
			}
		}
		break;
	case 15:
		if (pPad0->bitsOn & 0x20)
			break;
		if (pPad0->bitsOn & 0x10) {
			if (InEndgame) {
				RestartGame();
			} else {
				MCSTATE_ClearCommand(0);
				MCSTATE_SetResponse(2);
				if (!InFrontEnd)
					++cardStep;
			}
		}
		break;
	case 22:
		if (pPad0->bitsOn & 0x40) {
			MCSTATE_ClearCommand(0);
			MCSTATE_SetResponse(3);
			++cardStep;
		}
		break;
	case 19:
	case 20:
	case 24:
		if (D_171948.command != 2) {
			RestartGame();
		} else {
			if (!D_171948.result) {
				MCSTATE_TransToState(11);
			} else if (D_171948.result == -1) {
				D_171948.result = 0;
				MCSTATE_TransToState(11);
			} else if (D_171948.result == -2) {
				MCSTATE_TransToState(7);
			} else {
				MCSTATE_TransToState(14);
			}
			++cardStep;
		}
		break;
	case 14:
		if (!MCSTATE_lastOpLoad)
			break;
		// Fall through.
	case 4:
	case 5:
	case 7:
		if (pPad0->bitsOn & 0x40) {
			MCSTATE_ClearCommand(0);
			++cardStep;
		}
		break;
	case 21:
		if (InFrontEnd && !MCSTATE_lastOpLoad) {
			if (pPad0->bitsOn & 0x40) {
				memcard_ResetGame();
				MCSTATE_ClearCommand(0);
				RestartGame();
			}
		} else if (InEndgame) {
			if (pPad0->bitsOn & 0x40)
				RestartGame();
		} else if (pPad0->bitsOn & 0x40) {
			MCSTATE_ClearCommand(0);
			++cardStep;
		}
		break;
	case 26:
	case 27:
		if (pPad0->bitsOn & 0x40) {
			memcard_ResetGame();
			MCSTATE_SetResponse(3);
			RestartGame();
		} else if (pPad0->bitsOn & 0x10) {
			MCSTATE_SetResponse(3);
			++cardStep;
		}
		break;
	case 6:
		if (InFrontEnd) {
			if (!MCSTATE_lastOpLoad) {
				if (pPad0->bitsOn & 0x40) {
					memcard_ResetGame();
					MCSTATE_ClearCommand(0);
					RestartGame();
				}
				if (pPad0->bitsOn & 0x10) {
					MCSTATE_ClearCommand(0);
					MCSTATE_SetResponse(2);
					++cardStep;
				}
			} else if (pPad0->bitsOn & 0x40) {
				MCSTATE_ClearCommand(0);
				MCSTATE_SetResponse(2);
				++cardStep;
			}
		} else if (InEndgame) {
			if (pPad0->bitsOn & 0x20)
				RestartGame();
		} else if (pPad0->bitsOn & 0x40) {
			MCSTATE_ClearCommand(0);
			MCSTATE_SetResponse(2);
			++cardStep;
		}
		break;
	case 1:
	case 11:
	case 18:
		if (!MCSTATE_CommandIsSet(1) && !MCSTATE_CommandIsSet(3))
			++cardStep;
		break;
	case 30:
		break;
	}
}
