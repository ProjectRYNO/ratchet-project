#ifndef PROJECTGUI_HUDBOT_H
#define PROJECTGUI_HUDBOT_H

#include "types.h"

struct MobyInstance;

// Retail adds a word at 0x0c to the prototype's 0x60-byte player record.
typedef struct botHudPlayer {
	/* 0x00 */ int iState;
	/* 0x04 */ float fOpen;
	/* 0x08 */ float fNameLerp;
	/* 0x0c */ int unknown;
	/* 0x10 */ int iUpdate;
	/* 0x14 */ float fLimitPulse;
	/* 0x18 */ float fFlashPulse[4];
	/* 0x28 */ int iFlashTime[4];
	/* 0x38 */ float fAttnPulse[4];
	/* 0x48 */ int iAttnTime[4];
	/* 0x58 */ int iFillMode;
	/* 0x5c */ float fLimit;
	/* 0x60 */ float fAlpha;
} botHudPlayer_t;

typedef struct botHudCommand {
	/* 0x00 */ int type;
	/* 0x04 */ MobyInstance *target;
	/* 0x08 */ u8 unknown;
} botHudCommand_t;
extern botHudPlayer_t players[] __asm__("D_003092A0");
extern botHudCommand_t commands[] __asm__("BotHud_Commands");
extern int screen __asm__("HudBot_Screen");

#endif
