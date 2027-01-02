// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/squad_command_find_target.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

typedef struct mobyFindVisibleContextCommandOwner {
	/* 0x00 */ s16 kind;
	/* 0x02 */ u8 pad02[0x66];
	/* 0x68 */ s32 user;
} mobyFindVisibleContextCommandOwner_t;

typedef struct mobyFindVisibleContextCommandMoby {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 state;
	/* 0x21 */ u8 group;
	/* 0x22 */ u8 pad22[0xf];
	/* 0x31 */ u8 f31;
	/* 0x32 */ u8 pad32[0x7a];
	/* 0xac */ mobyFindVisibleContextCommandOwner_t *pvars;
	/* 0xb0 */ u8 padB0[0xc];
	/* 0xbc */ s16 class_id;
	/* 0xbe */ u8 padBE[0x42];
} mobyFindVisibleContextCommandMoby_t;

typedef struct mobyFindVisibleContextCommandCommandRequest {
	/* 0x00 */ u8 pad00[8];
	/* 0x08 */ s16 kind;
	/* 0x0a */ u8 fA;
	/* 0x0b */ u8 padB;
	/* 0x0c */ s32 place;
} mobyFindVisibleContextCommandCommandRequest_t;

typedef struct mobyFindVisibleContextCommandNoticeType {
	/* 0x00 */ s32 texture;
	/* 0x04 */ s32 color;
	/* 0x08 */ u8 f8;
	/* 0x09 */ u8 shared;
	/* 0x0a */ u8 fA;
	/* 0x0b */ u8 padB;
	/* 0x0c */ s32 duration;
	/* 0x10 */ s32 sound_index;
	/* 0x14 */ s32 text_id;
	/* 0x18 */ s16 button;
	/* 0x1a */ s16 rank;
	/* 0x1c */ f32 radius;
} mobyFindVisibleContextCommandNoticeType_t;

typedef struct mobyFindVisibleContextCommandSquadNotice {
	/* 0x00 */ s32 id;
	/* 0x04 */ mobyFindVisibleContextCommandMoby_t *object;
	/* 0x08 */ s32 f8;
	/* 0x0c */ s32 start;
	/* 0x10 */ s32 held;
	/* 0x14 */ s32 place;
} mobyFindVisibleContextCommandSquadNotice_t;

typedef struct mobyFindVisibleContextCommandSquadState {
	/* 0x00 */ u8 pad00[3];
	/* 0x03 */ u8 f3;
	/* 0x04 */ u8 pad04[0x1c];
	/* 0x20 */ s32 f20;
} mobyFindVisibleContextCommandSquadState_t;

typedef struct mobyFindVisibleContextCommandPlayer {
	/* 0x00 */ u8 pad00[0xa0];
	/* 0xa0 */ s128 position;
	/* 0xb0 */ u8 padB0[0x40];
	/* 0xf0 */ s128 eye;
	/* 0x100 */ u8 pad100[0x1c8];
	/* 0x2c8 */ f32 ground_height;
	/* 0x2cc */ u8 pad2CC[4];
	/* 0x2d0 */ f32 f2D0;
	/* 0x2d4 */ u8 pad2D4[0x164];
	/* 0x438 */ u8 f438;
	/* 0x439 */ u8 pad439[0x219b];
	/* 0x25d4 */ s32 state_type;
	/* 0x25d8 */ u8 pad25D8[0x9e0];
	/* 0x2fb8 */ u8 f2FB8;
} mobyFindVisibleContextCommandPlayer_t;

typedef struct mobyFindVisibleContextCommandCamera {
	/* 0x00 */ s128 position;
	/* 0x10 */ u8 pad10[8];
	/* 0x18 */ f32 turn;
	/* 0x1c */ u8 pad1C[0x41c];
	/* 0x438 */ f32 fov;
	/* 0x43c */ u8 pad43C[0x34];
} mobyFindVisibleContextCommandCamera_t;

typedef struct mobyFindVisibleContextCommandHealth {
	/* 0x00 */ u8 pad00[0x26];
	/* 0x26 */ s16 f26;
} mobyFindVisibleContextCommandHealth_t;

typedef struct mobyFindVisibleContextCommandHook {
	/* 0x00 */ u8 pad00[0x24];
	/* 0x24 */ void (*f24)(mobyFindVisibleContextCommandMoby_t *, s128 *);
} mobyFindVisibleContextCommandHook_t;

typedef struct mobyFindVisibleContextCommandChoice {
	/* 0x00 */ s32 kind;
	/* 0x04 */ mobyFindVisibleContextCommandMoby_t *moby;
} mobyFindVisibleContextCommandChoice_t;

typedef struct mobyFindVisibleContextCommandPoint {
	/* 0x00 */ s128 q;
} mobyFindVisibleContextCommandPoint_t;

typedef union mobyFindVisibleContextCommandFlag {
	/* 0x00 */ u8 set;
} mobyFindVisibleContextCommandFlag_t;

extern mobyFindVisibleContextCommandSquadState_t *Bot_GetGlobalComm(void);
extern void MB_InitializeCommandCache(void);
extern void MB_HeroOnlyCollOn(void);
extern void MB_HeroOnlyCollOff(void);
extern s32 Help_QueueMessageOnce(s32, s32, s32);
extern mobyFindVisibleContextCommandCommandRequest_t *MB_GetCommandVars(mobyFindVisibleContextCommandMoby_t *);
extern mobyFindVisibleContextCommandHealth_t *MB_getTargetVars(mobyFindVisibleContextCommandMoby_t *);
extern s32 Bot_HasCommandAbility(s32);
extern f32 FastArcTan(f32, f32);
extern f32 FastDiffRots(f32, f32);
extern mobyFindVisibleContextCommandHook_t *MobyGetInterface___dupe2(s32, s32, s32);
extern s32 CollLine_Fix(s128 *, s128 *, s32, void *, s32);

extern s32 Level;
extern mobyFindVisibleContextCommandPlayer_t *MyHero;
extern s32 mf_activeMissionIndex;
extern s32 ZeroVec[2];
extern mobyFindVisibleContextCommandMoby_t *MobyInstances;
extern s32 MobyGroupCnt;
extern mobyFindVisibleContextCommandCamera_t GameCamera[];
extern mobyFindVisibleContextCommandMoby_t *CollOutput[];
extern s16 *MobyGroupData[];
extern mobyFindVisibleContextCommandNoticeType_t CMD_CommandData[];
extern mobyFindVisibleContextCommandSquadNotice_t D_3D86A0[];
extern mobyFindVisibleContextCommandMoby_t *_CMD_CommandCache[];
s32 _CMD_CommandCacheSize = 0;

/* The squared distance of two points on the ground. */
static inline f32 flat_distance2(s128 a, s128 b)
{
	s128 sum[1];
	s128 way = vu0_sub_xyz(a, b);

	sum[0] = vu0_sum_xy(vu0_mul(way, way));
	return vu0_read_x(sum[0]);
}

/* The length of a vector. */
static inline f32 length_of(s128 way)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(way, way), vu0_ones()), saved));
}

/* Whether a message of this kind is already shown for the moby. */
static inline s32 is_shown(mobyFindVisibleContextCommandCommandRequest_t *request, mobyFindVisibleContextCommandNoticeType_t *info, mobyFindVisibleContextCommandMoby_t *moby)
{
	s32 shown = 0;
	s32 i;

	for (i = 0; i < 8; i++) {
		if (D_3D86A0[i].id == request->kind && info->shared && D_3D86A0[i].object == moby) {
			shown = 1;
		}
	}
	return shown;
}

/* Whether the player stands too far above the moby. */
static inline u8 is_below(mobyFindVisibleContextCommandPlayer_t *player, mobyFindVisibleContextCommandMoby_t *moby, mobyFindVisibleContextCommandCommandRequest_t *request, mobyFindVisibleContextCommandNoticeType_t *info)
{
	mobyFindVisibleContextCommandFlag_t below;

	below.set = 0;
	if (vu0_lane_z(player->position) - vu0_lane_z(moby->position) > info->radius * 0.125f
		&& !(Level == 13 && request->kind == 4) && player->state_type != 9) {
		below.set = 1;
	}
	return below.set;
}

/* The square of a number. */
static inline f32 square(f32 x)
{
	return x * x;
}

/* The square of the way from which the moby can be used. */
static inline f32 reach_of(mobyFindVisibleContextCommandNoticeType_t *info, mobyFindVisibleContextCommandMoby_t *moby, mobyFindVisibleContextCommandMoby_t *current)
{
	if (moby == current) {
		return square(info->radius + 2.0f);
	}
	return square(info->radius);
}

/* Whether a lies more than two units above b. */
static inline s32 is_above(s128 b, s128 a)
{
	return vec_z(a) - 2.0f > vec_z(b);
}

/* Whether the way from the player to a is longer than the way to b. */
static inline s32 is_farther(mobyFindVisibleContextCommandPlayer_t *player, s128 a, s128 b)
{
	return flat_distance2(player->position, a) > flat_distance2(player->position, b);
}

/* Whether the moby is nearer to the player than the given distance. */
static inline s32 is_nearer(mobyFindVisibleContextCommandMoby_t *moby, mobyFindVisibleContextCommandPlayer_t *player, f32 distance)
{
	return flat_distance2(moby->position, player->position) < distance;
}

/* Moves a point up by two units. */
static inline void raise(s128 *point)
{
	*point = vu0_add_z(*point, vu0_lit_x(2.0f));
}

/* Chooses the moby whose action the given button starts: the one of the highest rank, then the
   nearest. Returns 0 if there is none. */
GAME_SECTION(MB_FindVisibleContextCommand) s32 MB_FindVisibleContextCommand(mobyFindVisibleContextCommandChoice_t *choice, s32 button, mobyFindVisibleContextCommandMoby_t *current)
{
	mobyFindVisibleContextCommandSquadState_t *state = Bot_GetGlobalComm();
	s32 rank = 0;
	s32 found = 0;
	s32 i;

	MB_InitializeCommandCache();
	MB_HeroOnlyCollOn();
	choice->kind = 0;
	choice->moby = 0;
	if (button == CMD_CommandData[12].button && MyHero->f2FB8 && state->f20 > 0) {
		found = 1;
		Help_QueueMessageOnce(0x293c, 0x2b3, 2);
		choice->moby = 0;
		choice->kind = 12;
		rank = CMD_CommandData[12].rank;
	}
	if (button == CMD_CommandData[1].button && state->f3) {
		choice->moby = 0;
		choice->kind = 1;
		found = 1;
		rank = CMD_CommandData[1].rank;
	}
	for (i = 0; i < _CMD_CommandCacheSize; i++) {
		mobyFindVisibleContextCommandMoby_t *moby = _CMD_CommandCache[i];
		mobyFindVisibleContextCommandCommandRequest_t *request = MB_GetCommandVars(moby);
		mobyFindVisibleContextCommandNoticeType_t *info = CMD_CommandData;
		mobyFindVisibleContextCommandHealth_t *health;
		f32 reach, distance;
		mobyFindVisibleContextCommandPlayer_t *player;

		if (request != 0) {
			info = &CMD_CommandData[request->kind];
		}
		health = MB_getTargetVars(moby);
		if (moby == 0 || moby->state == 0xfe || moby->state == 0xfd) {
			continue;
		}
		if (request == 0 || !request->fA || request->kind == 0) {
			continue;
		}
		if (info->button != button || info->rank < rank) {
			continue;
		}
		if (!state->f3 && request->kind != 9) {
			continue;
		}
		if (!info->fA || is_shown(request, info, moby)) {
			continue;
		}
		if (request->kind == 4 && (health == 0 || health->f26 > 0)) {
			continue;
		}
		player = MyHero;
		if ((u8)is_below(player, moby, request, info) || !Bot_HasCommandAbility(request->kind)) {
			continue;
		}
		reach = reach_of(info, moby, current);
		if (request->kind == 2 && Level == 2) {
			reach = 676.0f;
		} else if (request->kind == 10 && Level == 2 && mf_activeMissionIndex == 1) {
			reach = 676.0f;
		} else if (request->kind == 4 && Level == 6 && mf_activeMissionIndex == 1 && MyHero->state_type == 9) {
			reach = 2304.0f;
		} else if (request->kind == 4 && moby->class_id == 0x2408) {
			reach = 400.0f;
		}
		player = MyHero;
		distance = flat_distance2(player->position, moby->position);
		if (distance > reach) {
			continue;
		}
		if (distance > 100.0f && request->kind != 11 && request->kind != 9) {
			f32 view = GameCamera[0].fov * (moby == current ? 0.7125f : 0.475f);

			if (FastDiffRots(FastArcTan(vec_x(moby->position) - vec_x(GameCamera[0].position),
											vec_y(moby->position) - vec_y(GameCamera[0].position)),
							  GameCamera[0].turn) > view) {
				continue;
			}
		}
		if (request->kind == 6) {
			s128 at = MyHero->position;

			player = MyHero;
			if ((u8)is_above(at, moby->position)) {
				continue;
			}
			if (moby->pvars != 0 && (u8)is_farther(player, moby->position,
												  MobyInstances[moby->pvars->user].position)) {
				continue;
			}
		}
		if (request->kind == 5 && (Level == 8 || Level == 28)) {
			mobyFindVisibleContextCommandHook_t *hook = MobyGetInterface___dupe2(moby->class_id, 12, 0x28);
			s128 place;

			if (hook != 0) {
				s128 sum[1];
				s128 other_place, middle;
				s16 *id;
				s32 count = 0;

				hook->f24(moby, &place);
				middle = *(s128 *)ZeroVec;
				for (id = MobyGroupData[moby->group]; moby->group != 0xff && moby->group <= MobyGroupCnt && id != 0
					 && (id[-1] >= 0 || id == MobyGroupData[moby->group]); id++) {
					mobyFindVisibleContextCommandMoby_t *other = &MobyInstances[*id & 0x7fff];

					if (other == 0) {
						break;
					}
					hook = MobyGetInterface___dupe2(other->class_id, 12, 0x28);
					if (hook != 0) {
						hook->f24(other, &other_place);
						if (length_of(vu0_sub_xyz(place, other_place)) < 0.1f) {
							count++;
							middle = vu0_add_xyz(middle, other->position);
						}
					}
				}
				middle = vu0_scale_xyz(middle, vu0_float_x(1.0f / count));
				sum[0] = vu0_sum_lo_xyz(vu0_mul(vu0_sub_xyz(MyHero->position, middle),
												vu0_sub_xyz(place, middle)), vu0_ones());
				if (vu0_read_x(sum[0]) < 0.0f) {
					continue;
				}
			}
		}
		if (request->kind == 10) {
			mobyFindVisibleContextCommandPoint_t eye, end;
			s128 way;

			if (MyHero->state_type != 9) {
				if (MyHero->f438 || MyHero->f2D0 > 0.87266463f) {
					continue;
				}
				if (fastAbs(MyHero->ground_height - vu0_lane_z(moby->position)) > 4.0f) {
					continue;
				}
			}
			player = MyHero;
			eye.q = player->eye;
			raise(&eye.q);
			end.q = moby->position;
			raise(&end.q);
			end.q = vu0_sub_xyz(end.q, eye.q);
			way = vu0_resize_at(&end.q, length_of(end.q) - 4.0f);
			end.q = vu0_add_xyz(eye.q, way);
			if (CollLine_Fix(&eye.q, &end.q, 0, 0, 0) && (CollOutput[6] == 0 || CollOutput[6]->class_id != 0x268b)) {
				continue;
			}
		}
		if (info->rank == rank) {
			if ((!moby->f31 && !choice->moby->f31) || (moby->f31 && choice->moby->f31)) {
				if ((u8)is_nearer(choice->moby, MyHero, distance)) {
					continue;
				}
			} else if (!moby->f31) {
				continue;
			}
		}
		rank = info->rank;
		choice->kind = request->kind;
		choice->moby = moby;
		found = 1;
	}
	MB_HeroOnlyCollOff();
	return found;
}
