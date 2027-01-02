// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/blob/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd/src/game/ui/hud/loading_screen_build_rules_text.c
 * ProjectRYNO symbols, layouts and section registration. See drawCamera.LICENSE.
 */
#include "common.h"
#include "types.h"
#include "game_section.h"
extern u8 *g_NW_GameSettings;
extern s8 g_LocalGameOptions[];
typedef struct ruleColumns {
	/* 0x000 */ s32 settingsCount;
	/* 0x004 */ char left[6][32];
	/* 0x0c4 */ char right[6][32];
	/* 0x184 */ s32 count;
} ruleColumns_t;
extern ruleColumns_t columns __asm__("D_355C00");
extern char D_220F40[];

char TransitionMP_RulesStr0[8] GAME_GP_DATA = { 0 };
char TransitionMP_RulesStr1[8] GAME_GP_DATA = { 0 };
char TransitionMP_RulesStr2[8] GAME_GP_DATA = { 0 };
char TransitionMP_RulesStr3[8] GAME_GP_DATA = { 0 };
char TransitionMP_RulesStr4[8] GAME_GP_DATA = { 0 };
char TransitionMP_Kills2Win[8] GAME_GP_DATA = { 0 };
char TransitionMP_RulesStr6[8] GAME_GP_DATA = { 0 };
char TransitionMP_RulesStr7[8] GAME_GP_DATA = { 0 };
char TransitionMP_RulesStr8[8] GAME_GP_DATA = { 0 };

extern const char *msg_string(s32 id);
extern char *strcpy(char *, const char *);
extern s32 sprintf(s8 *, s8 *, ...);

/* Fill the two text columns of the settings menu for the current mode. */
GAME_SECTION(TransitionMP_SetupGameRulesText) void TransitionMP_SetupGameRulesText(void)
{
	s32 n = 0;
	s32 on;
	const char *text;
	const char *name;
	char buf[16];

	switch (g_NW_GameSettings[0x1a9]) {
	case 0:
		if (g_LocalGameOptions[0xa] == 0) {
			strcpy(columns.left[n++], msg_string(0x3421));
		}
		if (g_LocalGameOptions[0x23] == 0 && g_LocalGameOptions[0xa] == 0) {
			strcpy(columns.left[n++], msg_string(0x2ee2));
		}
		if (g_LocalGameOptions[0xa] == 0) {
			strcpy(columns.left[n++], msg_string(0x2ea4));
		}
		strcpy(columns.left[n++], msg_string(0x2ea5));
		strcpy(columns.left[n++], msg_string(0x311d));
		strcpy(columns.left[n++], msg_string(0x3120));
		n = 0;
		if (g_LocalGameOptions[0xa] == 0) {
			sprintf(TransitionMP_RulesStr0, D_220F40, g_LocalGameOptions[0x29]);
			strcpy(columns.right[n++], TransitionMP_RulesStr0);
		}
		if (g_LocalGameOptions[0x23] == 0 && g_LocalGameOptions[0xa] == 0) {
			sprintf(TransitionMP_RulesStr1, D_220F40, g_LocalGameOptions[0x1b] * 10);
			strcpy(columns.right[n++], TransitionMP_RulesStr1);
		}
		if (g_LocalGameOptions[0xa] == 0) {
			sprintf(TransitionMP_RulesStr2, D_220F40, g_LocalGameOptions[0x26]);
			strcpy(columns.right[n++], TransitionMP_RulesStr2);
		}
		sprintf(TransitionMP_RulesStr3, D_220F40, g_LocalGameOptions[0x24]);
		strcpy(columns.right[n++], TransitionMP_RulesStr3);
		text = msg_string(g_LocalGameOptions[0x2a] > 0 ? 0x311b : 0x311c);
		strcpy(columns.right[n++], text);
		if (g_LocalGameOptions[0x23] != 0) {
			text = msg_string(0x311e);
		} else if (g_LocalGameOptions[0xa] != 0) {
			text = msg_string(0x311f);
		} else {
			text = msg_string(0x1328);
		}
		strcpy(columns.right[n++], text);
		columns.count = n;
		break;
	case 1:
		strcpy(columns.left[n++], msg_string(0x2ec1));
		strcpy(columns.left[n++], msg_string(0x2ec2));
		strcpy(columns.left[n++], msg_string(0x2ec3));
		on = 0;
		if (g_LocalGameOptions[0x2] > 0 || g_LocalGameOptions[0x0] > 0 || g_LocalGameOptions[0x1] > 0 || g_LocalGameOptions[0x3] > 0) {
			on = 1;
		}
		if (on) {
			strcpy(columns.left[n++], msg_string(0x3121));
		}
		n = 0;
		if (g_LocalGameOptions[0x1a] > 0) {
			sprintf(TransitionMP_RulesStr4, D_220F40, g_LocalGameOptions[0x1a]);
			strcpy(columns.right[n++], TransitionMP_RulesStr4);
		} else {
			strcpy(columns.right[n++], msg_string(0x1328));
		}
		text = msg_string(g_LocalGameOptions[0x37] > 0 ? 0xf3f : 0xf3e);
		strcpy(columns.right[n++], text);
		text = msg_string(g_LocalGameOptions[0x39] > 0 ? 0xf3e : 0xf3f);
		strcpy(columns.right[n++], text);
		if (on) {
			text = msg_string(g_LocalGameOptions[0x3a] != 0 ? 0xf3e : 0xf3f);
			strcpy(columns.right[n++], text);
		}
		columns.count = n;
		break;
	case 2:
		strcpy(columns.left[n++], msg_string(0x2ec4));
		strcpy(columns.left[n++], msg_string(0x3512));
		strcpy(columns.left[n++], msg_string(0x2ec6));
		n = 0;
		if (g_LocalGameOptions[0x19] > 0 && g_LocalGameOptions[0x1e] == 0) {
			sprintf(TransitionMP_Kills2Win, D_220F40, g_LocalGameOptions[0x19]);
			strcpy(columns.right[n++], TransitionMP_Kills2Win);
		} else {
			strcpy(columns.right[n++], msg_string(0x1328));
		}
		strcpy(columns.right[n++], msg_string(g_LocalGameOptions[0x1e] != 0 ? 0xf3e : 0xf3f));
		strcpy(columns.right[n++], msg_string(g_LocalGameOptions[0x22] != 0 ? 0xf3e : 0xf3f));
		columns.count = n;
		break;
	case 3:
		strcpy(columns.left[n++], msg_string(0x2ec9));
		strcpy(columns.left[n++], msg_string(0x2eca));
		strcpy(columns.left[n++], msg_string(0x2ec6));
		strcpy(columns.left[n++], msg_string(0x3122));
		strcpy(columns.left[n++], msg_string(0x3123));
		n = 0;
		if (g_LocalGameOptions[0x1d] > 0) {
			sprintf(TransitionMP_RulesStr6, D_220F40, g_LocalGameOptions[0x1d] * 30);
			strcpy(columns.right[n++], TransitionMP_RulesStr6);
		} else {
			strcpy(columns.right[n++], msg_string(0x1328));
		}
		sprintf(TransitionMP_RulesStr7, D_220F40, ((u8)g_LocalGameOptions[0x2c]));
		strcpy(columns.right[n++], TransitionMP_RulesStr7);
		text = msg_string(g_LocalGameOptions[0x22] > 0 ? 0xf3e : 0xf3f);
		strcpy(columns.right[n++], text);
		text = msg_string(g_LocalGameOptions[0x2d] > 0 ? 0xf3e : 0xf3f);
		strcpy(columns.right[n++], text);
		if (g_LocalGameOptions[0x2e] > 0) {
			sprintf(buf, D_220F40, g_LocalGameOptions[0x2e]);
			strcpy(columns.right[n++], buf);
		} else {
			strcpy(columns.right[n++], msg_string(0xf3f));
		}
		columns.count = n;
		break;
	case 4:
		strcpy(columns.left[n++], msg_string(0x2ec4));
		strcpy(columns.left[n++], msg_string(0x2ecb));
		strcpy(columns.left[n++], msg_string(0x3519));
		n = 0;
		if (g_LocalGameOptions[0x19] > 0) {
			sprintf(TransitionMP_RulesStr8, D_220F40, g_LocalGameOptions[0x19]);
			strcpy(columns.right[n++], TransitionMP_RulesStr8);
		} else {
			strcpy(columns.right[n++], msg_string(0x1328));
		}
		if (g_LocalGameOptions[0x34] != 0) {
			if (g_LocalGameOptions[0x35] != 0) {
				name = msg_string(0x3517);
			} else {
				name = msg_string(0x3518);
			}
		} else {
			name = msg_string(0x3487);
		}
		strcpy(columns.right[n++], name);
		switch (g_LocalGameOptions[0x33]) {
		case 0:
			text = msg_string(0xf3f);
			break;
		case 2:
			text = msg_string(0x3513);
			break;
		case 4:
			text = msg_string(0xf2c);
			break;
		case 6:
			text = msg_string(0x3514);
			break;
		default:
			text = msg_string(0xf3f);
			break;
		}
		strcpy(columns.right[n++], text);
		columns.count = n;
		break;
	default:
		columns.count = n;
		break;
	}
}
