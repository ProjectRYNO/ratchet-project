// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/gameplay/match_update.c.
 * Local types, symbols and sections.
 * See ../drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

typedef struct pad {
	/* 0x00 */ u8 pad0[0x188];
	/* 0x188 */ u8 f188;
	/* 0x189 */ u8 f189;
} pad_t;

typedef struct link {
	/* 0x00 */ s32 f0;
	/* 0x04 */ u32 f4;
} link_t;

typedef struct player {
	/* 0x00 */ u8 pad0[0x25cc];
	/* 0x25cc */ s32 state;
	/* 0x25d0 */ u8 pad25D0[0x850];
	/* 0x2e20 */ f32 health;
	/* 0x2e24 */ u8 pad2E24[0xcc];
	/* 0x2ef0 */ void *moby;
	/* 0x2ef4 */ u8 pad2EF4[0xc];
	/* 0x2f00 */ pad_t *pad;
	/* 0x2f04 */ u8 pad2F04[0x10];
	/* 0x2f14 */ s32 team;
	/* 0x2f18 */ u8 pad2F18[0x10];
	/* 0x2f28 */ link_t *net_player;
} player_t;

/* A line of the list of the last kills. */
typedef struct line {
	/* 0x00 */ s32 f0;
	/* 0x04 */ s32 f4;
	/* 0x08 */ s32 f8;
	/* 0x0c */ s32 frames_left;
	/* 0x10 */ s32 delay_frames;
} line_t;

/* What everybody has done in the match. */
typedef struct match {
	/* 0x00 */ s32 time_limit_ms;
	/* 0x04 */ s32 start_time;
	/* 0x08 */ s32 state;
	/* 0x0c */ s32 match_team_count;
	/* 0x10 */ s32 winning_team;
	/* 0x14 */ s32 winning_player;
	/* 0x18 */ s32 f18;
	/* 0x1c */ s32 kill_feed_count;
	/* 0x20 */ line_t kill_feed_lines[3];
	/* 0x5c */ u8 pad5C[8];
	/* 0x64 */ s32 end_time;
	/* 0x68 */ s32 f68;
	/* 0x6c */ s32 hero_count;
	/* 0x70 */ s32 present_team_count;
	/* 0x74 */ u8 pad74[0x3a4];
	/* 0x418 */ s16 kills[10];
	/* 0x42c */ s16 deaths[10];
	/* 0x440 */ s16 f440[10];
	/* 0x454 */ u8 pad454[0x78];
	/* 0x4cc */ f32 shown_hill_time[10];
	/* 0x4f4 */ f32 hill_time[10];
	/* 0x51c */ u8 pad51C[0x64];
	/* 0x580 */ s16 node_points[10];
	/* 0x594 */ u8 pad594[0x5c];
	/* 0x5f0 */ u8 f5F0[10];
	/* 0x5fa */ u8 pad5FA[0x52];
	/* 0x64c */ u8 f64C[10];
} match_t;

typedef struct seat {
	/* 0x00 */ u8 name_start;
	/* 0x01 */ u8 pad1[15];
} seat_t;

typedef struct game {
	/* 0x00 */ u8 pad0[0x194];
	/* 0x194 */ u8 f194;
	/* 0x195 */ u8 pad195[0x83];
	/* 0x218 */ s32 time_ms;
	/* 0x21c */ u8 pad21C[0x34];
	/* 0x250 */ u8 f250;
	/* 0x251 */ u8 pad251[7];
	/* 0x258 */ s32 f258;
	/* 0x25c */ u8 pad25C[0x79];
	/* 0x2d5 */ u8 f2D5;
	/* 0x2d6 */ u8 pad2D6[0x52d];
	/* 0x803 */ seat_t bot_names[10];
	/* 0x8a3 */ u8 bot_teams[10];
	/* 0x8ad */ u8 pad8AD[0xd57];
	/* 0x1604 */ s16 f1604;
} game_t;

typedef struct setup {
	/* 0x00 */ u8 pad0[0xfa];
	/* 0xfa */ u8 player_teams[10];
	/* 0x104 */ u8 player_slots[10];
	/* 0x10e */ u8 pad10E[0x9b];
	/* 0x1a9 */ u8 game_mode;
} setup_t;

typedef struct rules {
	/* 0x00 */ u8 pad0[0xa];
	/* 0x0a */ u8 fA;
	/* 0x0b */ u8 padB[0xe];
	/* 0x19 */ u8 kill_limit;
	/* 0x1a */ u8 f1A;
	/* 0x1b */ u8 node_point_limit;
	/* 0x1c */ u8 f1C;
	/* 0x1d */ u8 hill_time_limit;
	/* 0x1e */ s8 is_last_one_alive;
	/* 0x1f */ u8 pad1F[3];
	/* 0x22 */ u8 has_teams;
	/* 0x23 */ u8 f23;
	/* 0x24 */ s8 f24;
	/* 0x25 */ u8 pad25[0xd];
	/* 0x32 */ u8 is_juggernaut;
} rules_t;

typedef struct flag {
	/* 0x00 */ u8 v;
} flag_t;

typedef struct text {
	/* 0x00 */ char f0[0x30];
} text_t;

extern s32 *gNumLocalHeroes;
extern s32 gNumLocalHeroesInLastGame;
extern s32 nwLobbyInitIntoScreen;
extern setup_t *g_NW_GameSettings;
extern rules_t *g_NW_GameOptions;
extern s32 g_newlevel;
extern s32 screenMode;
extern s32 g_gameType;
extern s32 sNumDroppedPlayerMsgs;
extern s32 pRegistered_FontDraws;
extern player_t *g_Hero[];
extern match_t g_GameControllerData;
extern game_t g_nwInfo;
extern text_t sDroppedPlayerMsg[];
extern s32 sDroppedPlayerFrames[];

u8 g_bBailOut GAME_GP_DATA = 0;

extern char *strcpy(char *, const char *);
extern void actuator_dbgstopwave(pad_t *);
extern void actuator_killWave(s32, pad_t *);
extern void RegisterDrawFunction(void *, void (*)(void *), void *);
extern void FastMemSet(void *, s32, s32);
extern void SwitchToLevel(s32, s32, s32);
extern void ControllerSettingsToLobbyStorage(void);
extern s32 Help_QueueMessageOnce(s16, s16, s32);
extern void UpdatePad(pad_t *);
extern player_t *GB_GetLocalHeroFromSlot(s32);
extern s32 GB_VehicleIsHeroInDeadVehicle(player_t *);
extern s32 GetTeamCount(void);
extern void GB_SendGameStateCallback(s32);
extern void GB_DisplayFragMess(void *);
extern void GB_DisplayGameOverMsg(void *);
extern void GB_DisplayDroppedPlayerMsg(void *);
extern void GB_UpdateJuggernaut(void);
extern void GB_CheckForCheaters(void);
extern void GB_GetNumStartPlayersAndTeams(void);
extern void GB_GameControllerSessionMasterEndGame(s32);
extern void GB_StartGameStatsAdjust(void);
extern void GB_UpdateNodesOwnedList(void);
extern void GB_UpdatePlayerHillTimeList(void);
extern void GB_UpdateNodeLockDown(void);
extern void GB_SetupMPHud(void);
extern void GB_UpdateMPHud(void);

/* Tells whether a player is in a state in which he takes no part, alive or not. */
#define IS_OUT(player)                                                                                   \
	((player)->health <= 0.0f || (player)->state == 0x39 || (player)->state == 0x68 ||                    \
	 (player)->state == 0x6a || (player)->state == 0x76 || (player)->state == 0x7a ||                    \
	 (player)->state == 0x7b || (player)->state == 0x7e || (player)->state == 0x7f ||                    \
	 (player)->state == 0x94 || (player)->state == 0x99 || GB_VehicleIsHeroInDeadVehicle(player))

/* Tells whether somebody plays a player. */
static inline u8 is_present(player_t *player)
{
	s32 gone = 0x9b;
	flag_t present;

	present.v = 0;
	if (player->state != gone && player->net_player != NULL) {
		present.v = player->net_player->f4 != 0;
	}
	return present.v;
}

/* A switch of the rules. */
static inline s32 is_on(s8 value)
{
	return value;
}

/* Lets go of the pads of all local players. */
static inline void release_pads(void)
{
	s32 i;

	for (i = 0; i < *gNumLocalHeroes; i++) {
		player_t *player = GB_GetLocalHeroFromSlot(i);

		if (player != NULL) {
			if (player->pad != NULL) {
				actuator_killWave(0, player->pad);
				player->pad->f188 = 0;
				player->pad->f189 = 0;
				UpdatePad(player->pad);
			}
			actuator_dbgstopwave(player->pad);
		}
	}
}

/* Draws the list of the last kills and lets its lines grow old. */
static inline void update_lines(void)
{
	if (g_GameControllerData.kill_feed_count != 0 && g_NW_GameSettings != NULL) {
		s32 i;

		RegisterDrawFunction(&pRegistered_FontDraws, GB_DisplayFragMess, NULL);
		for (i = 0; i < 3; i++) {
			if (g_GameControllerData.kill_feed_lines[i].delay_frames != 0) {
				g_GameControllerData.kill_feed_lines[i].delay_frames--;
			} else if (g_GameControllerData.kill_feed_lines[i].frames_left != 0) {
				if (--g_GameControllerData.kill_feed_lines[i].frames_left == 0) {
					g_GameControllerData.kill_feed_count--;
				}
			}
		}
	}
}

/* Updates the match: the messages, the time, and every rule by which somebody can win it. */
void GB_UpdateGameController(void) __asm__("FUN_00542168");
GAME_SECTION(FUN_00542168) void GB_UpdateGameController(void)
{
	if (g_GameControllerData.end_time != 0) {
		s32 i;

		for (i = 0; i < *gNumLocalHeroes; i++) {
			player_t *player = GB_GetLocalHeroFromSlot(i);

			if (player != NULL) {
				if (player->pad != NULL) {
					actuator_killWave(0, player->pad);
					player->pad->f188 = 0;
					player->pad->f189 = 0;
					UpdatePad(player->pad);
				}
				actuator_dbgstopwave(player->pad);
			}
			/* FAKEMATCH: a statement that does nothing. Its loop note stands in front of the end label of the loop, so the
			 * compiler aligns that label to 8 bytes, as on the disc. */
			do { } while (0);
		}
		RegisterDrawFunction(&pRegistered_FontDraws, GB_DisplayGameOverMsg, GB_GetLocalHeroFromSlot(0)->moby);
		update_lines();
		GB_UpdatePlayerHillTimeList();
		GB_UpdateMPHud();
		if (g_nwInfo.time_ms - g_GameControllerData.end_time < 5000) {
			return;
		}
		if (g_newlevel != 0) {
			return;
		}
		if (g_nwInfo.f2D5 != 0) {
			if (g_nwInfo.f258 != 0) {
				nwLobbyInitIntoScreen = 1;
			} else {
				nwLobbyInitIntoScreen = 4;
			}
		} else {
			nwLobbyInitIntoScreen = 5;
		}
		ControllerSettingsToLobbyStorage();
		screenMode = 0;
		release_pads();
		gNumLocalHeroesInLastGame = *gNumLocalHeroes;
		 *gNumLocalHeroes = 1;
		SwitchToLevel(0, 1, -1);
		return;
	}
	if (sNumDroppedPlayerMsgs != 0) {
		s32 i;

		for (i = 0; i < sNumDroppedPlayerMsgs; i++) {
			if (--sDroppedPlayerFrames[i] == 0) {
				sNumDroppedPlayerMsgs--;
				if (i < sNumDroppedPlayerMsgs) {
					sDroppedPlayerFrames[i] = sDroppedPlayerFrames[sNumDroppedPlayerMsgs];
					strcpy((char *)&sDroppedPlayerMsg[i], (const char *)&sDroppedPlayerMsg[sNumDroppedPlayerMsgs]);
				}
			}
		}
		RegisterDrawFunction(&pRegistered_FontDraws, GB_DisplayDroppedPlayerMsg, NULL);
	}
	g_GameControllerData.match_team_count = GetTeamCount();
	if (is_on(g_NW_GameOptions->fA)) {
		g_GameControllerData.f68 = g_GameControllerData.match_team_count;
	}
	if (g_GameControllerData.hero_count == 0 || g_GameControllerData.present_team_count == 0) {
		GB_GetNumStartPlayersAndTeams();
		GB_SetupMPHud();
	}
	if (g_NW_GameSettings != NULL) {
		switch (g_NW_GameSettings->game_mode) {
			case 0:
			if (g_NW_GameOptions->fA == 0 && g_NW_GameOptions->f23 == 0) {
				Help_QueueMessageOnce(0x2f58, 0x639, 2);
			}
			break;
			case 1:
			Help_QueueMessageOnce(0x2f73, 0x654, 2);
			break;
			case 2:
			Help_QueueMessageOnce(0x2f77, 0x658, 2);
			break;
			case 3:
			Help_QueueMessageOnce(0x2f6b, 0x64c, 2);
			break;
			case 4:
			Help_QueueMessageOnce(0x2f6d, 0x64e, 2);
			break;
		}
	}
	if (g_GameControllerData.start_time == -1) {
		g_GameControllerData.start_time = g_nwInfo.time_ms;
		g_GameControllerData.state = 1;
		if (g_nwInfo.f250) {
			GB_SendGameStateCallback(-1);
		}
	}
	if (g_gameType == 1 && g_nwInfo.time_ms - g_GameControllerData.start_time > 1000) {
		if (g_NW_GameOptions->is_juggernaut) {
			GB_UpdateJuggernaut();
		}
		GB_CheckForCheaters();
	}
	if (g_bBailOut || (g_GameControllerData.time_limit_ms != -1 && g_nwInfo.time_ms - g_GameControllerData.start_time >= g_GameControllerData.time_limit_ms)) {
		GB_GameControllerSessionMasterEndGame(1);
	}
	{
		s32 time = g_nwInfo.time_ms - g_GameControllerData.start_time;

		if (g_nwInfo.f194 == 0 && time > 0 && time > g_nwInfo.f1604 * 1000) {
			GB_StartGameStatsAdjust();
		}
	}
	if (g_nwInfo.f250 && g_GameControllerData.end_time == 0) {
		if (g_nwInfo.f258 == 0 && g_nwInfo.time_ms > 30000) {
			if (is_on(g_NW_GameOptions->has_teams)) {
				if (g_GameControllerData.present_team_count >= 2) {
					s32 counts[10];
					s32 teams = 0;
					s32 last = -1;
					s32 i;

					FastMemSet(counts, 0, sizeof(counts));
					for (i = 0; i < 10; i++) {
						if (g_NW_GameSettings->player_slots[i] != 0xff && g_Hero[i] != NULL && is_present(g_Hero[i])) {
							s32 team = g_Hero[i]->team;

							if ((u32)team < 10) {
								if (counts[team] == 0) {
									last = team;
									teams++;
								}
								counts[team]++;
							}
						}
					}
					if (teams == 1 && last != -1) {
						g_GameControllerData.winning_team = last;
						GB_GameControllerSessionMasterEndGame(9);
					}
				}
			} else if (g_GameControllerData.hero_count >= 2) {
				s32 players = 0;
				s32 last = -1;
				s32 i;

				for (i = 0; i < 10; i++) {
					if (g_NW_GameSettings->player_slots[i] != 0xff && g_Hero[i] != NULL && is_present(g_Hero[i])) {
						players++;
						last = i;
					}
				}
				if (players == 1 && last != -1) {
					g_GameControllerData.winning_player = last;
					GB_GameControllerSessionMasterEndGame(9);
				}
			}
		}
		{
			s32 tie = 0;
			s32 best = -1;
			s32 limit = g_NW_GameOptions->node_point_limit * 10;
			if (limit > 0) {
				s32 i;

				for (i = 0; i < g_GameControllerData.match_team_count; i++) {
					if (g_GameControllerData.node_points[i] >= limit) {
						if (best == -1 && tie == 0) {
							best = i;
						} else {
							best = -1;
							tie = 1;
						}
					}
				}
				if (best != -1 || tie == 1) {
					g_GameControllerData.winning_team = best;
					GB_GameControllerSessionMasterEndGame(4);
				}
			}
		}
		if (g_NW_GameOptions->f1A) {
			s32 tie = 0;
			s32 best = -1;
			s32 i;

			for (i = 0; i < 10; i++) {
				if (g_GameControllerData.f64C[i] >= (u32)is_on(g_NW_GameOptions->f1A)) {
					if (best == -1) {
						if (tie == 0) {
							best = i;
						} else {
							best = -1;
							tie = 1;
						}
					} else {
						best = -1;
						tie = 1;
					}
				}
			}
			if (best != -1 || tie == 1) {
				g_GameControllerData.winning_team = best;
				GB_GameControllerSessionMasterEndGame(5);
			}
		}
		if (g_NW_GameOptions->f1C) {
			s32 best = -1;
			s32 tie = 0;
			s32 i;

			for (i = 0; i < g_GameControllerData.match_team_count; i++) {
				s32 most = g_GameControllerData.f68;

				if (!(most & 1)) {
					most--;
					most = most > -1 ? most : 0;
				}
				if (g_GameControllerData.f5F0[i] > most / 2) {
					if (best == -1 && tie == 0) {
						best = i;
					} else {
						best = -1;
						tie = 1;
					}
				}
			}
			if (best != -1 || tie == 1) {
				g_GameControllerData.winning_team = best;
				GB_GameControllerSessionMasterEndGame(6);
			}
		}
		if (g_NW_GameOptions->kill_limit) {
			s32 teams = is_on(g_NW_GameOptions->has_teams);
			s32 tie = 0;
			s32 team = -1;
			s32 best = -1;
			s32 sum;
			s32 i;

			i = 0;
			/* FAKEMATCH: a test that leaves no code, as the one below: it ends the block of i = 0, so that gcse
			 * puts the load of `g_NW_GameSettings` behind it. */
			if (teams) {
				sum = g_NW_GameOptions->f1A;
			}
			/* The disc reads f22 again on every pass and moves nothing out of this loop: a goto loop, which loop.c
			 * does not see. The do-while gives its references their weight when registers are given out. */
			do {
next:
				if (teams && !is_on(g_NW_GameOptions->is_juggernaut)) {
					s32 j;

					/* The do-while gives sum one reference more when registers are given out. */
					do {
						sum = 0;
					} while (0);
					/* FAKEMATCH: a test that leaves no code: flow drops the dead load, jump2 the branch. While insns
					 * are scheduled it ends the block of sum = 0, which so stays in front of the addresses that
					 * loop.c moves out of the loop. */
					if (g_NW_GameOptions != NULL) {
						teams = g_NW_GameSettings->game_mode;
					}

					for (j = 0; j < 10; j++) {
						if ((g_NW_GameSettings->player_slots[j] != 0xff && g_NW_GameSettings->player_teams[j] == i) ||
							(g_nwInfo.bot_names[j].name_start && g_nwInfo.bot_teams[j] == i)) {
							sum += g_GameControllerData.kills[j] - g_GameControllerData.f440[j];
						}
					}
					if (sum >= (s8)g_NW_GameOptions->kill_limit) {
						if (team == -1 && tie == 0) {
							team = i;
						} else {
							team = -1;
							tie = 1;
						}
					}
				} else if (g_NW_GameSettings->player_slots[i] != 0xff) {
					player_t *player = g_Hero[i];

					if (player != NULL && g_GameControllerData.kills[i] - g_GameControllerData.f440[i] >= (s8)g_NW_GameOptions->kill_limit) {
						if (best == -1 && tie == 0) {
							if (!is_on(g_NW_GameOptions->is_juggernaut)) {
								team = player->team;
							}
							best = i;
						} else {
							team = -1;
							best = -1;
							tie = 1;
						}
					}
				}
				i++;
			} while (0);
			if (i < 10) {
				teams = is_on(g_NW_GameOptions->has_teams);
				goto next;
			}

			if (team != -1 || best != -1 || tie == 1) {
				g_GameControllerData.winning_team = team;
				g_GameControllerData.winning_player = best;
				GB_GameControllerSessionMasterEndGame(2);
			}
		}
		if (g_NW_GameOptions->hill_time_limit) {
			f32 limit = g_NW_GameOptions->hill_time_limit * 30.0f;

			if (is_on(g_NW_GameOptions->has_teams)) {
				s32 tie = 0;
				s32 best = -1;
				s32 other_tie = 0;
				s32 other = -1;
				s32 i;

				for (i = 0; i < 10; i++) {
					f32 first = 0.0f;
					f32 second = 0.0f;
					s32 j;

					for (j = 0; j < 10; j++) {
						if ((g_NW_GameSettings->player_slots[j] != 0xff && g_NW_GameSettings->player_teams[j] == i) ||
							(g_nwInfo.bot_names[j].name_start && g_nwInfo.bot_teams[j] == i)) {
							first += g_GameControllerData.shown_hill_time[j];
							second += g_GameControllerData.hill_time[j];
						}
					}
					if (first >= limit) {
						if (best == -1 && tie == 0) {
							best = i;
						} else {
							best = -1;
							tie = 1;
						}
					}
					if (second >= limit) {
						if (other == -1 && other_tie == 0) {
							other = i;
						} else {
							other = -1;
							other_tie = 1;
						}
					}
				}
				if ((best != -1 && other_tie == 0) || tie == 1) {
					g_GameControllerData.winning_team = best;
					GB_GameControllerSessionMasterEndGame(7);
				}
			} else {
				s32 tie = 0;
				s32 team = -1;
				s32 best = -1;
				s32 other_tie = 0;
				s32 other = -1;
				s32 i;

				for (i = 0; i < 10; i++) {
					if (g_NW_GameSettings->player_slots[i] != 0xff && g_Hero[i] != NULL) {
						if (g_GameControllerData.shown_hill_time[i] >= limit) {
							if (best == -1 && tie == 0) {
								team = g_Hero[i]->team;
								best = i;
							} else {
								team = -1;
								best = -1;
								tie = 1;
							}
						}
						if (g_GameControllerData.hill_time[i] >= limit) {
							if (other == -1 && other_tie == 0) {
								other = i;
							} else {
								other = -1;
								other_tie = 1;
							}
						}
					}
				}
				if ((best != -1 && other_tie == 0) || tie == 1) {
					g_GameControllerData.winning_team = team;
					g_GameControllerData.winning_player = best;
					GB_GameControllerSessionMasterEndGame(7);
				}
			}
		}
		if (g_NW_GameOptions->is_last_one_alive || g_NW_GameOptions->f24 < 0) {
			s32 team = -1;
			s32 last = -1;
			s32 alive = 0;
			s32 total = 0;
			s32 teams = 0;
			s32 i;

			for (i = 0; i < 10; i++) {
				s32 nobody = 0xff;

				if (g_NW_GameSettings->player_slots[i] != nobody && g_Hero[i] != NULL && is_present(g_Hero[i])) {
					player_t *player = g_Hero[i];
					total++;
					if (player->health > 0.0f && !IS_OUT(player)) {
						last = i;
						alive++;
						if (team == -1) {
							teams++;
							team = g_Hero[i]->team;
						} else if (team != g_Hero[i]->team) {
							teams++;
						} else {
							last = -1;
						}
					}
				}
			}
			if (is_on(g_NW_GameOptions->has_teams) && teams < 2) {
				if ((g_GameControllerData.present_team_count >= 2 || teams == 0) && (g_GameControllerData.hero_count < 2 || total >= 2)) {
					g_GameControllerData.winning_team = team;
					GB_GameControllerSessionMasterEndGame(8);
				}
			} else if (!g_NW_GameOptions->has_teams && alive < 2) {
				if ((g_GameControllerData.hero_count >= 2 || alive == 0) && (g_GameControllerData.hero_count < 2 || total >= 2)) {
					g_GameControllerData.winning_player = last;
					GB_GameControllerSessionMasterEndGame(8);
				}
			}
		}
	}
	update_lines();
	GB_UpdateMPHud();
	GB_UpdateNodesOwnedList();
	GB_UpdatePlayerHillTimeList();
	GB_UpdateNodeLockDown();
}
