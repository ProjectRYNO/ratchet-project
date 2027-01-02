// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/save/card_screen_handle_buttons.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "../guiVu.h"

typedef struct memcardButtonsPad {
	/* 0x00 */ u8 pad0[0x1a4];
	/* 0x1a4 */ s32 buttons;
} memcardButtonsPad_t;

typedef struct memcardButtonsCard {
	/* 0x00 */ u8 pad0[0x8];
	/* 0x08 */ s32 state;
	/* 0x0c */ u8 padC[0x4];
	/* 0x10 */ s32 result;
} memcardButtonsCard_t;

extern memcardButtonsPad_t *pPad0;
extern memcardButtonsCard_t D_171948;
extern u8 InFrontEnd;
extern u8 InEndgame;
extern u8 MCSTATE_lastOpLoad;
s32 D_21FB84 GAME_GP_DATA = 0;
extern s32 MCSTATE_GetState(void);
extern void MCSTATE_SetResponse(s32);
extern void MCSTATE_SetCommand(s32, s32, s32, s32);
extern void MCSTATE_ClearCommand(s32);
extern void mode_pop(s32, s32);
extern void MCSTATE_TransToState(s32);
extern void memcard_ResetGame(void);
extern void RestartGame(void);
extern s32 MCSTATE_CommandIsSet(s32);

// Handles the buttons while a memory-card message is shown: for each card
// state it starts the next card step, closes the message or moves on.
GAME_SECTION(MemcardUserBootController) void MemcardUserBootController(void)
{
	s32 b;

	switch (MCSTATE_GetState()) {
	case 3:
		if (pPad0->buttons & 0x40) {
			MCSTATE_SetResponse(3);
			D_21FB84++;
		}
		break;
	case 8:
		b = pPad0->buttons;
		if (b & 0x20) {
			MCSTATE_SetCommand(5, 0, 0, 0);
		} else if (b & 0x10) {
			if (InEndgame) {
				RestartGame();
			} else {
				MCSTATE_SetResponse(2);
				MCSTATE_ClearCommand(1);
				MCSTATE_ClearCommand(3);
				if (!InFrontEnd) {
					mode_pop(6, 0);
				}
			}
		}
		break;
	case 15:
		b = pPad0->buttons;
		if (b & 0x20) {
			break;
		}
		if (!(b & 0x10)) {
			break;
		}
		if (InEndgame) {
			RestartGame();
		} else {
			MCSTATE_ClearCommand(0);
			MCSTATE_SetResponse(2);
			if (!InFrontEnd) {
				D_21FB84++;
			}
		}
		break;
	case 22:
		if (pPad0->buttons & 0x40) {
			MCSTATE_ClearCommand(0);
			MCSTATE_SetResponse(3);
			/* Both arms are the same, but retail still loads InFrontEnd here
			   (into a delay slot). The original arms probably differed only
			   in code compiled out of this build. */
			if (InFrontEnd) {
				D_21FB84++;
			} else {
				D_21FB84++;
			}
		}
		break;
	case 19:
	case 20:
	case 24:
		if (D_171948.state != 2) {
			RestartGame();
		} else {
			s32 v = D_171948.result;

			if (v == 0) {
				MCSTATE_TransToState(11);
			} else if (v == -1) {
				D_171948.result = 0;
				MCSTATE_TransToState(11);
			} else if (v == -2) {
				MCSTATE_TransToState(7);
			} else {
				MCSTATE_TransToState(14);
			}
			D_21FB84++;
		}
		break;
	case 14:
		if (!MCSTATE_lastOpLoad) {
			break;
		}
	case 4:
	case 5:
	case 7:
		if (pPad0->buttons & 0x40) {
			MCSTATE_ClearCommand(0);
			D_21FB84++;
		}
		break;
	case 21:
		if (InFrontEnd && !MCSTATE_lastOpLoad) {
			if (pPad0->buttons & 0x40) {
				memcard_ResetGame();
				MCSTATE_ClearCommand(0);
				RestartGame();
			}
		} else if (InEndgame) {
			if (pPad0->buttons & 0x40) {
				RestartGame();
			}
		} else if (pPad0->buttons & 0x40) {
			MCSTATE_ClearCommand(0);
			D_21FB84++;
		}
		break;
	case 26:
	case 27:
		b = pPad0->buttons;
		if (b & 0x40) {
			memcard_ResetGame();
			MCSTATE_SetResponse(3);
			RestartGame();
		} else if (b & 0x10) {
			MCSTATE_SetResponse(3);
			D_21FB84++;
		}
		break;
	case 6:
		if (InFrontEnd && !MCSTATE_lastOpLoad) {
			if (pPad0->buttons & 0x40) {
				memcard_ResetGame();
				MCSTATE_ClearCommand(0);
				RestartGame();
			}
			if (pPad0->buttons & 0x10) {
				MCSTATE_ClearCommand(0);
				MCSTATE_SetResponse(2);
				D_21FB84++;
			}
		} else if (InFrontEnd) {
			if (pPad0->buttons & 0x40) {
				MCSTATE_ClearCommand(0);
				MCSTATE_SetResponse(2);
				D_21FB84++;
			}
		} else if (InEndgame) {
			if (pPad0->buttons & 0x20) {
				RestartGame();
			}
		} else if (pPad0->buttons & 0x40) {
			MCSTATE_ClearCommand(0);
			MCSTATE_SetResponse(2);
			D_21FB84++;
		}
		break;
	case 1:
	case 11:
	case 18:
		if (!MCSTATE_CommandIsSet(1) && !MCSTATE_CommandIsSet(3)) {
			D_21FB84++;
		}
		break;
	case 30:
		break;
	}
}
