#ifndef LEVELS_INCLUDE_UPDATE_MOBY9456_H
#define LEVELS_INCLUDE_UPDATE_MOBY9456_H

/*
 * mp: the moby whose update is at 0x0043fb90 (class 9456 in the image's class table), a
 * multiplayer capture node: capture runs from -1 to 1 between two teams (team 10 is none). Its
 * functions are in levels/mp/unknown/0043fb90.cpp. Boot's class 9456 (code/game/update/moby9456.cpp)
 * has a different pvar, so this one is named mpCaptureNode_t. Layout derived from the assembly.
 */

#include "types.h"
#include "mobyutil.h"
#include "guber/GuberEvent.h"
#include "guber/Hero.h"
#include "guber/GameController.h"
#include "network/nw.h"

typedef struct mpCaptureNode {
	/* 0x00 */ float capture;
	/* 0x04 */ int team;
	/* 0x08 */ int target;
	/* 0x0c */ int unk_0c;
	/* 0x10 */ int unk_10;
	/* 0x14 */ char unk_14[0x8];
	/* 0x1c */ float sentCapture;
	/* 0x20 */ char unk_20[0x8];
	/* 0x28 */ float rate;
	/* 0x2c */ float unk_2c;
	/* 0x30 */ int owner;
	/* 0x34 */ int effect;
	/* 0x38 */ int unk_38;
	/* 0x3c */ float unk_3c;
} mpCaptureNode_t;

typedef struct mpTeamColors { // 0x8
	/* 0x00 */ int color0;
	/* 0x04 */ int color1;
} mpTeamColors_t;

guberEvent_t *CreateEvent(MobyInstance *, s32, s32, s32) __asm__("CreateEvent__9GuberMobyP12MobyInstanceiii");
s32 FastTweenColor(s32 c0, s32 c1, float t) __asm__("FastTweenColor");
void func_0050E2B0(MobyInstance *pMoby, void *pEffect, s32 color0, s32 color1, float speed) __asm__("func_0050E2B0");

extern s32 g_gameType __asm__("g_gameType");
extern nwGameOptions_t *g_NW_GameOptions __asm__("g_NW_GameOptions");
extern GameData g_GameControllerData __asm__("g_GameControllerData");
extern mpTeamColors_t m9456TeamColors[] __asm__("D_3980C8");
extern char m9456SyncData[] __asm__("D_385F68");

#endif
