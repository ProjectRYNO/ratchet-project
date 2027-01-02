// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf10
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/gameplay/match_finish.c.
 * Local types, symbols and sections.
 * See ../drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

/* The rules of the running match. */
typedef struct rules {
	/* 0x00 */ u8 pad0[0xa];
	/* 0x0a */ s8 fA;
	/* 0x0b */ u8 padB[0xe];
	/* 0x19 */ s8 kill_limit;
	/* 0x1a */ s8 f1A;
	/* 0x1b */ s8 node_point_limit;
	/* 0x1c */ u8 f1C;
	/* 0x1d */ s8 hill_time_limit;
	/* 0x1e */ s8 is_last_one_alive;
	/* 0x1f */ u8 pad1F[3];
	/* 0x22 */ s8 has_teams;
	/* 0x23 */ s8 f23;
	/* 0x24 */ u8 pad24[0xe];
	/* 0x32 */ s8 is_juggernaut;
} rules_t;

/* Who takes part in the match. */
typedef struct setup {
	/* 0x00 */ u8 player_names[10][16];
	/* 0xa0 */ u8 padA0[0x5a];
	/* 0xfa */ u8 player_teams[10];
	/* 0x104 */ u8 player_slots[10];
	/* 0x10e */ u8 pad10E[0x66];
	/* 0x174 */ s32 f174[10];
	/* 0x19c */ u8 pad19C[0xd];
	/* 0x1a9 */ u8 game_mode;
	/* 0x1aa */ u8 level;
} setup_t;

typedef struct totals {
	/* 0x00 */ u8 pad0[0x80];
	/* 0x80 */ s32 f80;
	/* 0x84 */ u8 pad84[0x7c];
	/* 0x100 */ f32 f100;
	/* 0x104 */ f32 f104;
} totals_t;

/* The counters of the running match. */
typedef struct counts {
	/* 0x00 */ s32 time_limit_ms;
	/* 0x04 */ s32 start_time;
	/* 0x08 */ s32 state;
	/* 0x0c */ s32 match_team_count;
	/* 0x10 */ s32 winning_team;
	/* 0x14 */ s32 winning_player;
	/* 0x18 */ u8 pad18[0x48];
	/* 0x60 */ s32 end_reason;
	/* 0x64 */ s32 end_time;
	/* 0x68 */ u8 pad68[4];
	/* 0x6c */ s32 hero_count;
	/* 0x70 */ u8 pad70[0x38];
	/* 0xa8 */ s16 weapon_kills[10][9];
	/* 0x15c */ s16 weapon_deaths[10][9];
	/* 0x210 */ u8 pad210[0x1b8];
	/* 0x3c8 */ s16 f3C8[40];
	/* 0x418 */ s16 kills[10];
	/* 0x42c */ s16 deaths[10];
	/* 0x440 */ s16 f440[10];
	/* 0x454 */ s16 f454[10];
	/* 0x468 */ s16 f468[10];
	/* 0x47c */ s16 f47C[10];
	/* 0x490 */ u8 f490[10];
	/* 0x49a */ u8 f49A[10];
	/* 0x4a4 */ u8 f4A4[10];
	/* 0x4ae */ u8 f4AE[10];
	/* 0x4b8 */ u8 f4B8[10];
	/* 0x4c2 */ u8 f4C2[10];
	/* 0x4cc */ f32 shown_hill_time[10];
	/* 0x4f4 */ f32 hill_time[10];
	/* 0x51c */ f32 juggernaut_time[10];
	/* 0x544 */ s16 f544[10];
	/* 0x558 */ s16 f558[10];
	/* 0x56c */ u8 pad56C[0x14];
	/* 0x580 */ s16 node_points[10];
	/* 0x594 */ u8 pad594[0x5c];
	/* 0x5f0 */ u8 f5F0[10];
	/* 0x5fa */ u8 pad5FA[0x52];
	/* 0x64c */ u8 f64C[10];
	/* 0x656 */ u8 pad656[2];
	/* 0x658 */ totals_t *node_table;
	/* 0x65c */ s32 f65C;
} counts_t;

typedef struct team {
	/* 0x00 */ s32 member_slots[20];
	/* 0x50 */ s32 member_count;
	/* 0x54 */ u8 pad54[0xc];
	/* 0x60 */ s32 node_points;
} team_t;

/* What the result screens show. */
typedef struct results {
	/* 0x00 */ s32 f0;
	/* 0x04 */ s32 level;
	/* 0x08 */ s32 game_mode;
	/* 0x0c */ s32 fC;
	/* 0x10 */ s32 duration_ms;
	/* 0x14 */ s32 end_reason;
	/* 0x18 */ s32 has_teams;
	/* 0x1c */ s32 winning_team;
	/* 0x20 */ s32 winning_player;
	/* 0x24 */ s32 f24;
	/* 0x28 */ team_t team_rosters[10];
	/* 0x410 */ u8 player_names[10][16];
	/* 0x4b0 */ s32 f4B0[10];
	/* 0x4d8 */ s32 f4D8[10];
	/* 0x500 */ s32 f500[10];
	/* 0x528 */ s16 weapon_kills[10][9];
	/* 0x5dc */ s16 weapon_deaths[10][9];
	/* 0x690 */ s16 f690[10];
	/* 0x6a4 */ s16 kills[10];
	/* 0x6b8 */ s16 deaths[10];
	/* 0x6cc */ s16 f6CC[10];
	/* 0x6e0 */ s16 f6E0[10];
	/* 0x6f4 */ s16 f6F4[10];
	/* 0x708 */ s16 f708[10];
	/* 0x71c */ u8 f71C[10];
	/* 0x726 */ u8 f726[10];
	/* 0x730 */ u8 f730[10];
	/* 0x73a */ u8 f73A[10];
	/* 0x744 */ u8 f744[10];
	/* 0x74e */ u8 f74E[10];
	/* 0x758 */ f32 hill_times[10];
	/* 0x780 */ f32 juggernaut_times[10];
	/* 0x7a8 */ f32 f7A8;
	/* 0x7ac */ f32 f7AC;
	/* 0x7b0 */ u8 pad7B0[0x10];
	/* 0x7c0 */ s32 scores[10];
	/* 0x7e8 */ u8 pad7E8[0x28];
	/* 0x810 */ s32 f810[10];
	/* 0x838 */ s32 f838[10];
	/* 0x860 */ s16 f860[10];
	/* 0x874 */ s16 f874[10];
} results_t;

typedef struct pad {
	/* 0x00 */ u8 pad0[0x188];
	/* 0x188 */ u8 f188;
	/* 0x189 */ u8 f189;
} pad_t;

typedef struct holder {
	/* 0x00 */ s32 f0;
	/* 0x04 */ s32 f4;
} holder_t;

typedef struct player {
	/* 0x00 */ u8 pad0[0x41e];
	/* 0x41e */ s16 explode_timer;
	/* 0x420 */ u8 pad420[0x21ac];
	/* 0x25cc */ s32 state;
	/* 0x25d0 */ u8 pad25D0[0x9d];
	/* 0x266d */ u8 is_local;
	/* 0x266e */ u8 pad266E[0x7b2];
	/* 0x2e20 */ f32 health;
	/* 0x2e24 */ u8 pad2E24[0xcc];
	/* 0x2ef0 */ s32 moby;
	/* 0x2ef4 */ u8 pad2EF4[0xc];
	/* 0x2f00 */ pad_t *pad;
	/* 0x2f04 */ u8 pad2F04[0xc];
	/* 0x2f10 */ s32 player_index;
	/* 0x2f14 */ s32 team;
	/* 0x2f18 */ u8 pad2F18[0x10];
	/* 0x2f28 */ holder_t *net_player;
} player_t;

/* The slots that computer players took over. */
typedef struct session {
	/* 0x00 */ u8 pad0[0x218];
	/* 0x218 */ s32 time_ms;
	/* 0x21c */ u8 pad21C[0x5e7];
	/* 0x803 */ u8 bot_names[10][16];
	/* 0x8a3 */ u8 bot_teams[10];
	/* 0x8ad */ u8 pad8AD[3];
	/* 0x8b0 */ s32 f8B0[10];
} session_t;

extern results_t mpGameOverData;
extern counts_t g_GameControllerData;
extern session_t g_nwInfo;
extern player_t *g_Hero[];
extern setup_t *g_NW_GameSettings;
extern rules_t *g_NW_GameOptions;
extern s32 pRegistered_FontDraws;

extern void *memset(void *, s32, u32);
extern char *strcpy(char *, const char *);
extern void actuator_dbgstopwave(pad_t *);
extern void actuator_killWave(s32, pad_t *);
extern void RegisterDrawFunction(void *, void (*)(), s32);
extern void Help_Reset(void);
extern void Help_Kill(void);
extern void UpdatePad(pad_t *);
extern player_t *GB_GetLocalHeroFromSlot(s32);
extern s32 GetJuggSafeTeam(player_t *);
extern s32 GB_VehicleIsHeroInDeadVehicle(player_t *);
extern void GB_DisplayGameOverMsg();
extern s32 GB_GetPlayerScore(s32);
extern void GB_EndGameStatsAdjust(void);

static inline s32 is_known(u32 mode)
{
	return mode == 1 || mode == 2 || mode == 3;
}

/* Whether a player holds something. */
typedef struct holds {
	/* 0x00 */ u8 on;
} holds_t;

static inline u8 is_set(s32 value)
{
	s32 on = value != 0;

	return (u8)on;
}

/* Adds a player to a team's list. */
static inline void add_member(results_t *results, s32 team, s32 slot)
{
	results->team_rosters[team].member_slots[results->team_rosters[team].member_count] = slot;
	results->team_rosters[team].member_count++;
}

/* Ends the match for the given reason: fills the table of the result screens from the counters of the match, works
 * out the winning team or player by the rules in force, and hands the players who lost 180 frames of waiting. */
void GB_GameControllerEndGame(s32 reason, s32 end_time) __asm__("FUN_00544548");
GAME_SECTION(FUN_00544548) void GB_GameControllerEndGame(s32 reason, s32 end_time)
{
	const void *cell;
	s32 ta;
	s32 ma;
	s32 mb;
	s32 i;
	s32 j;
	s32 k0;
	s32 k1;
	s32 k2;
	s32 k3;
	s32 k4;
	s32 k5;
	s32 k6;
	s32 m;
	s32 t;
	u32 mode;
	player_t *player;
	player_t *last;

	g_GameControllerData.state = 2;
	g_GameControllerData.end_time = end_time;
	g_GameControllerData.end_reason = reason;
	GB_EndGameStatsAdjust();
	memset(&mpGameOverData, 0, sizeof(mpGameOverData));
	mpGameOverData.f0 = 5;
	mpGameOverData.game_mode = g_NW_GameSettings->game_mode;
	mpGameOverData.level = g_NW_GameSettings->level;
	mpGameOverData.has_teams = g_NW_GameOptions->has_teams;
	if (g_NW_GameSettings->game_mode == 0) {
		mpGameOverData.fC = g_NW_GameOptions->f23 != 0 || g_NW_GameOptions->fA != 0;
	}
	mpGameOverData.end_reason = reason;
	mode = g_NW_GameSettings->game_mode;
	if (g_GameControllerData.node_table->f80 == 0) {
		mpGameOverData.f7A8 = g_GameControllerData.node_table->f100;
		mpGameOverData.f7AC = g_GameControllerData.node_table->f104;
	} else {
		mpGameOverData.f7AC = g_GameControllerData.node_table->f100;
		mpGameOverData.f7A8 = g_GameControllerData.node_table->f104;
	}
	if (g_GameControllerData.f65C != 0) {
		mpGameOverData.f24 = g_NW_GameOptions->f1A;
	}
	for (i = 0; i < 10; i++) {
		if (g_NW_GameSettings != 0 && is_set(g_NW_GameSettings->player_names[i][0])) {
			mpGameOverData.f810[i] = g_NW_GameSettings->f174[i];
			strcpy(mpGameOverData.player_names[i], g_NW_GameSettings->player_names[i]);
		} else {
			mpGameOverData.f810[i] = -1;
			mpGameOverData.player_names[i][0] = 0;
		}
		if (is_set(mpGameOverData.has_teams) && is_known(mode) && g_Hero[i] == 0 &&
			is_set(g_nwInfo.bot_names[i][0])) {
			u32 team;

			mpGameOverData.f810[i] = g_nwInfo.f8B0[i];
			strcpy(mpGameOverData.player_names[i], g_nwInfo.bot_names[i]);
			/* FAKEMATCH: cell is one variable for this place and for the winner's team below. Set in two blocks, it gets its register from
			 * global-alloc; with a pointer of its own local-alloc gives it $v0 before the team, which the disc has in $v0. */
			cell = &g_nwInfo.bot_teams[i];
			team = *(const u8 *)cell;
			mpGameOverData.f500[i] = team;
			add_member(&mpGameOverData, team, i);
			mpGameOverData.f4D8[i] = 1;
		}
		mpGameOverData.f4B0[i] = 0;
		player = g_Hero[i];
		if (player != 0) {
			if (is_set(player->is_local)) {
				mpGameOverData.f4B0[i] = 1;
				if (player->pad != 0) {
					actuator_killWave(0, player->pad);
					player->pad->f188 = 0;
					player->pad->f189 = 0;
					UpdatePad(player->pad);
				}
				actuator_dbgstopwave(player->pad);
			}
			mpGameOverData.f500[i] = GetJuggSafeTeam(g_Hero[i]);
			mpGameOverData.team_rosters[g_Hero[i]->team].member_slots[mpGameOverData.team_rosters[g_Hero[i]->team].member_count] = i;
			mpGameOverData.team_rosters[g_Hero[i]->team].member_count++;
		} else if (is_set((u8)g_NW_GameOptions->is_juggernaut)) {
			mpGameOverData.f500[i] = i;
		}
		for (j = 0; j < 9; j++) {
			mpGameOverData.weapon_kills[i][j] = g_GameControllerData.weapon_kills[i][j];
			mpGameOverData.weapon_deaths[i][j] = g_GameControllerData.weapon_deaths[i][j];
		}
		mpGameOverData.f690[i] = g_GameControllerData.f3C8[i];
		mpGameOverData.kills[i] = g_GameControllerData.kills[i];
		mpGameOverData.deaths[i] = g_GameControllerData.deaths[i];
		mpGameOverData.f6CC[i] = g_GameControllerData.f440[i];
		mpGameOverData.f6E0[i] = g_GameControllerData.f454[i];
		mpGameOverData.f6F4[i] = g_GameControllerData.f468[i];
		mpGameOverData.f708[i] = g_GameControllerData.f47C[i];
		mpGameOverData.f71C[i] = g_GameControllerData.f490[i];
		mpGameOverData.f726[i] = g_GameControllerData.f49A[i];
		mpGameOverData.f730[i] = g_GameControllerData.f4A4[i];
		mpGameOverData.f73A[i] = g_GameControllerData.f4AE[i];
		mpGameOverData.f744[i] = g_GameControllerData.f4B8[i];
		mpGameOverData.f74E[i] = g_GameControllerData.f4C2[i];
		mpGameOverData.hill_times[i] = g_GameControllerData.shown_hill_time[i];
		mpGameOverData.juggernaut_times[i] = g_GameControllerData.juggernaut_time[i];
		mpGameOverData.f838[i] = g_GameControllerData.f64C[i];
		mpGameOverData.f860[i] = g_GameControllerData.f544[i];
		mpGameOverData.f874[i] = g_GameControllerData.f558[i];
		if (i < 10) {
			mpGameOverData.team_rosters[i].node_points = g_GameControllerData.node_points[i];
		}
	}
	mpGameOverData.duration_ms = g_nwInfo.time_ms - g_GameControllerData.start_time;
	if (g_GameControllerData.time_limit_ms != -1) {
		mpGameOverData.duration_ms = g_GameControllerData.time_limit_ms < mpGameOverData.duration_ms ? g_GameControllerData.time_limit_ms : mpGameOverData.duration_ms;
	}
	for (k0 = 0; k0 < 10; k0++) {
		mpGameOverData.scores[k0] = GB_GetPlayerScore(k0);
		if (mpGameOverData.game_mode == 4 && g_Hero[k0] != 0) {
			mpGameOverData.f500[k0] = GetJuggSafeTeam(g_Hero[k0]);
		}
	}
	switch (reason) {
	case 1:
	case 10:
		mpGameOverData.winning_team = -1;
		mpGameOverData.winning_player = -1;
		if (g_NW_GameOptions->kill_limit != 0 || g_NW_GameOptions->is_last_one_alive != 0 || mode == 2 || mode == 4) {
			if (g_NW_GameOptions->is_last_one_alive != 0) {
				s32 best = -1;
				s32 tie = 0;
				s32 alive = 0;

				for (k1 = 0; k1 < 10; k1++) {
					s32 slot = g_NW_GameSettings->player_slots[k1];

					if (slot != 0xff && g_Hero[k1] != 0) {
						holds_t held;

						held.on = 0;
						if (g_Hero[k1]->state != 0x9b && g_Hero[k1]->net_player != 0) {
							held.on = g_Hero[k1]->net_player->f4 != 0;
						}
						if (held.on) {
							alive++;
							if (g_Hero[k1]->health > 0.0f && !(g_Hero[k1]->health <= 0.0f) &&
								g_Hero[k1]->state != 0x39 &&
								g_Hero[k1]->state != 0x68 &&
								g_Hero[k1]->state != 0x6a &&
								g_Hero[k1]->state != 0x76 &&
								g_Hero[k1]->state != 0x7a &&
								g_Hero[k1]->state != 0x7b &&
								g_Hero[k1]->state != 0x7e &&
								g_Hero[k1]->state != 0x7f &&
								g_Hero[k1]->state != 0x94 &&
								g_Hero[k1]->state != 0x99 &&
								GB_VehicleIsHeroInDeadVehicle(g_Hero[k1]) == 0) {
								if (best != -1) {
									best = -1;
									tie = 1;
									break;
								}
								best = k1;
								tie = 0;
							}
						}
					}
				}
				if (tie == 0) {
					mpGameOverData.winning_player = best;
				} else {
					mpGameOverData.winning_player = -1;
					if (g_GameControllerData.hero_count >= 2 && alive < 2) {
						g_GameControllerData.end_reason = 1;
					} else {
						g_GameControllerData.end_reason = 8;
					}
				}
			} else if (g_NW_GameOptions->has_teams != 0 && g_NW_GameOptions->is_juggernaut == 0) {
				s32 best = -1;
				s32 best1 = -1000;
				s32 best2 = -1000;
				s32 tie = 0;

				for (ta = 0; ta < 10; ta++) {
					s32 sum1 = 0;
					s32 sum2 = 0;

					for (ma = 0; ma < 10; ma++) {
						if ((g_NW_GameSettings->player_slots[ma] != 0xff && g_NW_GameSettings->player_teams[ma] == ta) ||
							(g_nwInfo.bot_names[ma][0] != 0 && g_nwInfo.bot_teams[ma] == ta)) {
							sum1 += mpGameOverData.kills[ma] - mpGameOverData.f6CC[ma];
							sum2 += mpGameOverData.deaths[ma];
						}
					}
					if (best1 < sum1 || (sum1 == best1 && sum2 < best2)) {
						best1 = sum1;
						best2 = sum2;
						best = ta;
						tie = 0;
					} else if (sum1 == best1 && sum2 == best2) {
						tie = 1;
					}
				}
				if (tie == 0) {
					mpGameOverData.winning_team = best;
				} else {
					mpGameOverData.winning_team = -1;
					g_GameControllerData.end_reason = 2;
				}
			} else {
				s32 best = -1;
				s32 best1 = -1000;
				s32 tie = 0;

				for (m = 0; m < 10; m++) {
					if (g_NW_GameSettings->player_slots[m] != 0xff) {
						s32 score = mpGameOverData.kills[m] - mpGameOverData.f6CC[m];

						if (best1 < score) {
							best1 = score;
							best = m;
							tie = 0;
						} else if (score == best1) {
							if (mpGameOverData.deaths[m] < mpGameOverData.deaths[best]) {
								best1 = score;
								best = m;
								tie = 0;
							} else if (mpGameOverData.deaths[m] == mpGameOverData.deaths[best]) {
								tie = 1;
							}
						}
					}
				}
				if (tie == 0) {
					if (g_NW_GameOptions->is_juggernaut == 0) {
						mpGameOverData.winning_team = *(const s32 *)(cell = &mpGameOverData.f500[best]);
					}
					mpGameOverData.winning_player = best;
				} else {
					mpGameOverData.winning_team = -1;
					mpGameOverData.winning_player = -1;
					g_GameControllerData.end_reason = 2;
				}
			}
		} else if (g_NW_GameOptions->f1A != 0 || mode == 1) {
			s32 most = 0;
			s32 best = -1;
			s32 tie = 0;

			for (k2 = 0; k2 < 10; k2++) {
				if (most < g_GameControllerData.f64C[k2]) {
					most = g_GameControllerData.f64C[k2];
					best = k2;
					tie = 0;
				} else if (g_GameControllerData.f64C[k2] == most) {
					best = -1;
					tie = 1;
				}
			}
			if (tie == 0) {
				mpGameOverData.winning_team = best;
			} else {
				mpGameOverData.winning_team = -1;
				g_GameControllerData.end_reason = 5;
			}
		} else if (g_NW_GameOptions->node_point_limit != 0 || g_NW_GameOptions->f1C != 0 || mode == 0) {
			if (g_NW_GameOptions->f1C != 0) {
				s32 most = 0;
				s32 best = -1;
				s32 tie = 0;

				for (k3 = 0; k3 < g_GameControllerData.match_team_count; k3++) {
					if (most < g_GameControllerData.f5F0[k3]) {
						most = g_GameControllerData.f5F0[k3];
						best = k3;
						tie = 0;
					} else if (g_GameControllerData.f5F0[k3] == most) {
						best = -1;
						tie = 1;
					}
				}
				if (tie == 0) {
					mpGameOverData.winning_team = best;
				} else {
					mpGameOverData.winning_team = -1;
					g_GameControllerData.end_reason = 6;
				}
			} else {
				s32 most = 0;
				s32 best = -1;
				s32 tie = 0;

				for (k4 = 0; k4 < g_GameControllerData.match_team_count; k4++) {
					if (most < g_GameControllerData.node_points[k4]) {
						most = g_GameControllerData.node_points[k4];
						best = k4;
						tie = 0;
					} else if (g_GameControllerData.node_points[k4] == most) {
						best = -1;
						tie = 1;
					}
				}
				if (tie == 0) {
					mpGameOverData.winning_team = best;
				} else {
					mpGameOverData.winning_team = -1;
					g_GameControllerData.end_reason = 4;
				}
			}
		} else if (g_NW_GameOptions->hill_time_limit != 0 || mode == 3) {
			if (g_NW_GameOptions->has_teams != 0) {
				s32 most = 0;
				s32 best = -1;
				s32 tie = 0;

				for (t = 0; t < 10; t++) {
					s32 sum = 0;

					for (mb = 0; mb < 10; mb++) {
						if ((g_NW_GameSettings->player_slots[mb] != 0xff && g_NW_GameSettings->player_teams[mb] == t) ||
							(g_nwInfo.bot_names[mb][0] != 0 && g_nwInfo.bot_teams[mb] == t)) {
							sum += (s32)g_GameControllerData.hill_time[mb];
						}
					}
					if (most < sum) {
						most = sum;
						best = t;
						tie = 0;
					} else if (sum == most) {
						best = -1;
						tie = 1;
					}
				}
				if (tie == 0) {
					mpGameOverData.winning_team = best;
				} else {
					mpGameOverData.winning_team = -1;
					g_GameControllerData.end_reason = 7;
				}
			} else {
				s32 most = 0;
				s32 best = -1;
				s32 tie = 0;

				for (k5 = 0; k5 < 10; k5++) {
					if (g_NW_GameSettings->player_slots[k5] != 0xff && g_Hero[k5] != 0) {
						s32 score = g_GameControllerData.hill_time[k5];

						if (most < score) {
							most = score;
							best = k5;
							tie = 0;
						} else if (score == most) {
							best = -1;
							tie = 1;
						}
					}
				}
				if (tie == 0) {
					mpGameOverData.winning_player = best;
				} else {
					mpGameOverData.winning_player = -1;
					g_GameControllerData.end_reason = 7;
				}
			}
		}
		mpGameOverData.end_reason = g_GameControllerData.end_reason;
		break;
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
		do {
			mpGameOverData.winning_team = g_GameControllerData.winning_team;
			mpGameOverData.winning_player = g_GameControllerData.winning_player;
		} while (0);
		break;
	}
	RegisterDrawFunction(&pRegistered_FontDraws, GB_DisplayGameOverMsg, GB_GetLocalHeroFromSlot(0)->moby);
	for (k6 = 0, last = g_Hero[0]; k6 < 10; k6++, last = g_Hero[k6]) {
		if (last != 0) {
			if (mpGameOverData.winning_player != -1) {
				if (last->player_index != mpGameOverData.winning_player) {
					last->explode_timer = 180;
				}
			} else if (mpGameOverData.winning_team != -1 && last->team != mpGameOverData.winning_team) {
				last->explode_timer = 180;
			}
		}
	}
	Help_Kill();
	Help_Reset();
}
