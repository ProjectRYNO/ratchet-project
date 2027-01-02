// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in ../drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/vehicles/vehicle_update_single_rider.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "updateVector.h"

typedef union {
	/* 0x00 */ s128 q;
	/* 0x00 */ struct {
		/* 0x00 */ f32 x;
		/* 0x04 */ f32 y;
		/* 0x08 */ f32 z;
		/* 0x0c */ f32 w;
	} v;
} Point;

typedef struct {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s32 collision;
	/* 0x14 */ u8 pad14[0x10];
	/* 0x24 */ f32 scale;
	/* 0x28 */ u8 pad28[0x1c];
	/* 0x44 */ u16 moby_flags;
	/* 0x46 */ u8 kind;
} Class;

typedef struct Vars Vars;

typedef struct Moby {
	/* 0x00 */ u8 pad0[0xc];
	/* 0x0c */ f32 bounding_radius;
	/* 0x10 */ Point f10;
	/* 0x20 */ u8 state;
	/* 0x21 */ u8 pad21[3];
	/* 0x24 */ Class *class_data;
	/* 0x28 */ u8 pad28[4];
	/* 0x2c */ u8 hit_slot;
	/* 0x2d */ u8 pad2D[7];
	/* 0x34 */ u16 mode_flags;
	/* 0x36 */ u8 pad36[0x34];
	/* 0x6a */ u16 state_frames;
	/* 0x6c */ u8 pad6C[4];
	/* 0x70 */ f32 scale;
	/* 0x74 */ u8 pad74[0x24];
	/* 0x98 */ s32 collision;
	/* 0x9c */ u8 pad9C[0x10];
	/* 0xac */ Vars *pvars;
	/* 0xb0 */ u8 padB0[0xc];
	/* 0xbc */ s16 class_id;
	/* 0xbe */ u8 fBE;
	/* 0xbf */ u8 padBF[0x31];
	/* 0xf0 */ s128 fF0;
} Moby;

typedef struct {
	/* 0x00 */ f32 f0;
	/* 0x04 */ s32 f4;
	/* 0x08 */ u8 pad8[0x54];
	/* 0x5c */ Moby *f5C;
	/* 0x60 */ u8 pad60[0x70];
	/* 0xd0 */ f32 fD0;
	/* 0xd4 */ f32 fD4;
	/* 0xd8 */ f32 fD8;
	/* 0xdc */ f32 fDC;
	/* 0xe0 */ u8 padE0[0x40];
	/* 0x120 */ s128 f120;
} Motion;

typedef struct {
	/* 0x00 */ f32 f0;
	/* 0x04 */ u8 pad4[0x14];
	/* 0x18 */ s32 f18;
	/* 0x1c */ u8 pad1C[8];
	/* 0x24 */ s16 f24;
	/* 0x26 */ u8 pad26[0x20];
	/* 0x46 */ u8 f46;
} Target;

struct Vars {
	/* 0x00 */ u8 pad0[0x50];
	/* 0x50 */ f32 health;
	/* 0x54 */ u8 pad54[0x26];
	/* 0x7a */ s16 f7A;
	/* 0x7c */ u8 pad7C[0x1a];
	/* 0x96 */ u8 f96;
	/* 0x97 */ u8 pad97[0x61];
	/* 0xf8 */ s32 fF8;
	/* 0xfc */ u8 padFC[0xb4];
	/* 0x1b0 */ f32 f1B0;
	/* 0x1b4 */ f32 f1B4;
	/* 0x1b8 */ u8 pad1B8[0xc];
	/* 0x1c4 */ f32 f1C4;
	/* 0x1c8 */ s32 f1C8;
	/* 0x1cc */ u8 pad1CC[0x34];
	/* 0x200 */ s128 f200;
	/* 0x210 */ u8 pad210[0x90];
	/* 0x2a0 */ Moby *f2A0;
	/* 0x2a4 */ s32 f2A4;
	/* 0x2a8 */ f32 f2A8;
	/* 0x2ac */ f32 f2AC;
	/* 0x2b0 */ s32 release_request;
	/* 0x2b4 */ s32 rider_index;
	/* 0x2b8 */ s32 sound_handle;
	/* 0x2bc */ s32 f2BC;
	/* 0x2c0 */ Moby *target;
	/* 0x2c4 */ u8 pad2C4[0xc];
	/* 0x2d0 */ s128 f2D0;
};

typedef struct {
	/* 0x00 */ u8 pad0[0x1a4];
	/* 0x1a4 */ s32 f1A4;
} Pad;

typedef struct Rider Rider;

typedef struct {
	/* 0x00 */ u8 pad0[0x3c];
	/* 0x3c */ void (*set_state)(Rider *, s32, s32, s32, s32);
	/* 0x40 */ u8 pad40[0xc];
	/* 0x4c */ s32 (*get_screen_index)(Rider *);
} RiderMethods;

struct Rider {
	/* 0x00 */ s32 f0;
	/* 0x04 */ u8 pad4[0x10];
	/* 0x14 */ RiderMethods *methods;
	/* 0x18 */ u8 pad18[0x28];
	/* 0x40 */ s128 f40;
	/* 0x50 */ u8 pad50[0x50];
	/* 0xa0 */ Point position;
	/* 0xb0 */ Point rotation;
	/* 0xc0 */ u8 padC0[0x70];
	/* 0x130 */ s128 f130;
	/* 0x140 */ u8 pad140[0x18c];
	/* 0x2cc */ f32 f2CC;
	/* 0x2d0 */ u8 pad2D0[0xcc];
	/* 0x39c */ s16 f39C;
	/* 0x39e */ u8 pad39E[0x15d2];
	/* 0x1970 */ u8 f1970[0x18c];
	/* 0x1afc */ f32 f1AFC;
	/* 0x1b00 */ u8 pad1B00[0xb6d];
	/* 0x266d */ u8 is_local;
	/* 0x266e */ u8 f266E;
	/* 0x266f */ u8 pad266F[0x781];
	/* 0x2df0 */ s32 f2DF0;
	/* 0x2df4 */ u8 pad2DF4[0x2c];
	/* 0x2e20 */ f32 health;
	/* 0x2e24 */ u8 pad2E24[0xcc];
	/* 0x2ef0 */ Moby *moby;
	/* 0x2ef4 */ u8 pad2EF4[0xc];
	/* 0x2f00 */ Pad *pad;
	/* 0x2f04 */ u8 pad2F04[0xc];
	/* 0x2f10 */ s32 f2F10;
	/* 0x2f14 */ u8 pad2F14[0x10];
	/* 0x2f24 */ f32 max_health;
};

typedef struct {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ u8 f10;
	/* 0x11 */ u8 pad11[0xb];
	/* 0x1c */ Moby *moby;
} Sound;

typedef struct {
	/* 0x00 */ u8 pad0[0x20];
	/* 0x20 */ s32 attacker;
	/* 0x24 */ s32 flags;
	/* 0x28 */ u8 pad28[0x14];
	/* 0x3c */ Moby *victim;
} Hit;

extern s32 worldUpdateTime;
extern s32 g_gameType;
extern f32 HeroDeathHeight;
extern Rider *g_Hero[];
extern Hit CollDamage[];
typedef struct {
	/* 0x00 */ u8 pad0[0xa8];
	/* 0xa8 */ u8 fA8[10];
	/* 0xb2 */ u8 padB2[0x100];
} Session;

extern Session bootSettings;

f32 D_21E858 GAME_GP_DATA = 3.0f;
f32 D_21E85C GAME_GP_DATA = 0.25f;

extern void FUN_0042eb18(Moby *, s32, s32);
extern void M3709_SpawnPoofEffect(Moby *, s32);
extern void M3709_LayEgg(Moby *);
extern void M3709_SheepDeath(Moby *);
extern void M3709_DuckDeath(Moby *);
extern void M3709_PigDeath(Moby *);
extern void M3709_PigFlames(Moby *);
extern s32 FastDecTimer(s32 *);
extern s32 FastDecTimer___dupe3(u16 *);
extern Sound *sound_GetChannelFromHandle(s16);
extern void FPSCam_Reset(void *, s128 *, f32, f32);
extern void DeleteMoby(Moby *);
extern s32 MB_rand(s32);
extern s32 MB_randRangeInt(s32, s32);
extern f32 MB_randRot(void);
extern void MB_setState(Moby *, u8, s32);
extern void MB_RegisterLameShadow(Moby *, f32, f32);
extern Hit *_MB_damage(Moby *, s32, s32);
extern f32 Lerp___dupe2(f32, f32, f32);
extern Motion *MB_GetMoveVars_2(Moby *);
extern Target *MB_getTargetVars(Moby *);
extern void MB_StartColorFlash(Moby *, s32, s32, void *);
extern void MB_UpdateColorFlash(Moby *, s32);
extern Moby *MB_getTarget(s128, s32, f32, f32, f32, f32);
extern void MB_Move_2___dupe2(Moby *, s128, f32);
extern s32 MB_Stand_2(Moby *);
extern s32 MB_Action_2(Moby *, s32, void *, s32, s32, s32, f32);
extern s32 MB_StopAction_2(Moby *, s32, s32);
extern void MB_ProcessDamage_2(Moby *, f32 *, Hit *);
extern s32 MB_GetMoveAction(Moby *);
extern void MB_HandleDeath(Moby *, s32, s32);
extern void MB_MoveSystemUpdate(Moby *);
extern s32 MB_GetMoveElevation(Moby *);
extern void GUI_SetHudPanelVisibility(s32, u32, s32);
extern void sound_Kill(s32);
extern s32 sound_MobyPlay(s32, s32, Moby *);
extern s32 GB_IsMobyAHero(Moby *);
extern void GetIdealThrustFromPad(Rider *, s32, f32);
extern void Turn(Rider *, s32, f32, f32, f32);
extern void ThrustModeAccel(Rider *, f32, f32);
extern void ThrustToMotion(Rider *, f32);
extern void GetGroundInfo(Rider *, s32);
extern u8 *CreateEvent(Rider *, s32, s32, s32);
extern s32 FindEvent(Rider *, s32, s32);
extern void write___dupe2(u8 *, u8 *, s32);

/* True the first time a state runs. */
static inline s32 entered(Moby *moby)
{
	if ((moby->fBE ^ 1) & 1) {
		moby->fBE |= 1;
		return 1;
	}
	return 0;
}

static inline s32 playing(Moby *moby, s16 handle)
{
	s32 on = 0;
	Sound *sound = sound_GetChannelFromHandle(handle);

	if (sound != 0) {
		if (moby == sound->moby) {
			on = sound->f10 != 0;
		}
	}
	return on;
}

static inline Hit *findHit(Moby *moby)
{
	if (moby->hit_slot == 0xff || (&CollDamage[moby->hit_slot])->victim != moby) {
		return 0;
	}
	return _MB_damage(moby, 0x400c00, 0);
}

static inline s32 stranded(Rider *rider, f32 z, f32 height)
{
	s32 out = 0;

	if (z < height && rider->f2CC > 2.0f) {
		out = !rider->f266E;
	}
	return out;
}

static inline void sendTime(u8 *message, Vars *vars)
{
	u8 value;

	value = 0xff;
	write___dupe2(message, &value, 1);
	value = vars->f2A4;
	write___dupe2(message, &value, 1);
}

static inline s32 nearFloor(f32 z, f32 floor, f32 margin)
{
	s32 out = z - margin <= floor;

	return out;
}

/* Length. */
static inline f32 vu0_length(s128 v)
{
	s128 product, weight, sum, root;
	s128 saved[2];

	weight = vu0_ones();
	product = vu0_square(v);
	sum = vu0_sum_slot_xyz(product, weight, &saved[0]);
	root = vu0_sqrt(sum, saved);
	return vu0_read_x(root);
}

/* Squared length over the ground. */
static inline f32 vu0_ground2(s128 v)
{
	s128 saved[1];
	s128 sum = vu0_sum_xy(vu0_mul(v, v));

	saved[0] = sum;
	return vu0_read_x(sum);
}

/* Squared length. */
static inline f32 vu0_length2(s128 v)
{
	s128 saved[1];
	s128 sum = vu0_dot_xyz(v, v);

	saved[0] = sum;
	return vu0_read_x(sum);
}

/* Point out from the origin at an angle, keeping w. */
static inline void aim(s128 *out, s128 lanes, f32 length)
{
	f32 s[2];
	f32 a, b;

	vu0_lanes_xy(lanes, s);
	a = s[0] * length;
	b = s[1] * length;
	*out = vu0_set_xyz(*out, vu0_pack(vu0_pair_floats(b, a), vu0_pair_const(0, 0)));
}

/* Move a point. */
static inline void offset(s128 *p, s128 by)
{
	*p = vu0_add_xyz(*p, by);
}

/* Update a vehicle: its rider's controls and damage, then the state it is in, with or without a rider. */
void UpdateMoby_3709(Moby *) __asm__("FUN_0042bd60");
GAME_SECTION(FUN_0042bd60) void UpdateMoby_3709(Moby *moby)
{
	Vars *vars;
	Rider *rider;
	Sound *sound;
	s32 vf15;
	f32 height;
	f32 z;
	f32 line;
	s32 i;

	vars = moby->pvars;
	rider = 0;
	if (vars->rider_index >= 0) {
		rider = g_Hero[vars->rider_index];
	}
	if (vars->release_request > 0) {
		FUN_0042eb18(moby, vars->release_request == 2, vars->release_request == 3);
		return;
	}
	if (rider != 0 && moby->state != 0x11) {
		Motion *motion;

		if (rider->is_local) {
			GUI_SetHudPanelVisibility(rider->methods->get_screen_index(rider), 1, 0);
			if ((worldUpdateTime & 0xf) == (((s32)moby >> 8) & 0xf) && vars->f2A4 > 180) {
				s32 kind = 5;

				switch (moby->class_id) {
				case 0x2692:
					kind = 8;
					break;
				case 0x1bc3:
					kind = 7;
					break;
				case 0x10e:
					kind = 9;
					break;
				case 0xe7d:
					kind = 5;
					break;
				}
				if (!FindEvent(rider, 5, 0) && !FindEvent(rider, 7, 0) && !FindEvent(rider, 8, 0)
					&& !FindEvent(rider, 9, 0)) {
					u8 *message = CreateEvent(rider, kind, 0, 0);

					sendTime(message, vars);
				}
			}
		}
		GetIdealThrustFromPad(rider, 0, D_21E858 * 0.016666668f);
		Turn(rider, 0, 0.05f, 0.25f, 0.116355293f);
		ThrustModeAccel(rider, D_21E85C * 0.010277778f, D_21E85C * 0.008333334f);
		ThrustToMotion(rider, 99999.0f);
		motion = MB_GetMoveVars_2(moby);
		if (motion != 0) {
			*(s32 *)&motion->f0 = 0;
			motion->fD4 = rider->rotation.v.z;
		}
		rider->position.q = moby->f10.q;
		GetGroundInfo(rider, 1);
		if (rider->health <= 0.0f || (line = HeroDeathHeight, z = rider->position.v.z, (u8)stranded(rider, z, line))) {
			MB_setState(moby, 4, -1);
		} else {
			MB_setState(moby, 0x10, -1);
		}
	}
	if ((((u8)moby->mode_flags ^ 1) & 1) && moby->state != 4 && moby->state != 0x11) {
		Hit *hit;
		f32 damage;

		if (moby->class_id == 0x2692 && rider == 0) {
			Moby *target = vars->target = MB_getTarget(moby->f10.q, 0, 1.5707964f, 7.5f, -1.0f, -1.0f);
			if (target != 0 && target->class_data != 0 && target->class_data->kind == 5 && (target->mode_flags & 0x1000)) {
				MB_setState(moby, 10, -1);
			}
		}
		if (moby->class_id == 0xe7d && rider == 0) {
			Moby *target = vars->target = MB_getTarget(moby->f10.q, 0, 1.5707964f, 7.5f, -1.0f, -1.0f);
			if (target != 0 && target->class_data != 0 && target->class_data->kind == 5 && (target->mode_flags & 0x1000)) {
				MB_setState(moby, 15, -1);
			}
		}
		if (vars->f1C8 >= 0 && ((vars->fF8 >> vars->f1C8) & 1)) {
			u8 low;

			height = 0.1f;
			z = vars->f1C4;
			low = nearFloor(moby->f10.v.z, z, height);

			if (low) {
				MB_setState(moby, 4, -1);
			}
		}
		if (FastDecTimer(&vars->f2A4)) {
			if (rider != 0) {
				MB_setState(moby, 5, -1);
			} else {
				MB_setState(moby, 4, -1);
			}
		} else if (vars->f2A4 <= 180) {
			if (!playing(moby, vars->sound_handle)) {
				switch (moby->class_id) {
				case 0xe7d:
					vars->sound_handle = sound_MobyPlay(3, 4, moby);
					break;
				case 0x1bc3:
					vars->sound_handle = sound_MobyPlay(2, 4, moby);
					break;
				case 0x10e:
					vars->sound_handle = sound_MobyPlay(7, 4, moby);
					break;
				case 0x2692:
					vars->sound_handle = sound_MobyPlay(6, 4, moby);
					break;
				}
			}
			MB_StartColorFlash(moby, 3, 0x80008080, 0);
		}
		hit = findHit(moby);
		damage = 0.0f;
		if (rider != 0) {
			MB_ProcessDamage_2(rider->moby, &damage, hit);
		} else {
			MB_ProcessDamage_2(moby, &damage, hit);
			if (vars->f7A > 0) {
				damage = 0.0f;
			}
		}
		if (hit != 0 && damage > 0.0f) {
			if (rider != 0) {
				if (rider->f39C != 0) {
					damage = 0.0f;
				} else if (hit->flags & 0x400) {
					damage = 0.0f;
				} else {
					rider->health = 0.0f;
					vars->health = 0.0f;
				}
			} else {
				Target *target;

				vars->health -= damage;
				MB_StartColorFlash(moby, 1, 0, 0);
				target = MB_getTargetVars(vars->f2A0);
				if (target != 0) {
					target->f0 = vars->health;
					target->f24 = 1;
					target->f18 = hit->attacker;
					target->f46 = vars->f96;
				}
			}
			if (vars->health <= 0.0f) {
				MB_setState(moby, 4, -1);
			}
		}
		moby->hit_slot = 0xff;
		MB_UpdateColorFlash(moby, 0);
		if (moby->class_id == 0x2692 && vars->f2BC != 0) {
			M3709_PigFlames(moby);
		}
	}
	switch (moby->state) {
	case 16: {
			f32 speed;
			s32 turning;
			s32 mode;
			s128 step;

			if (rider == 0) {
				MB_setState(moby, 4, -1);
				break;
			}
			speed = vu0_length(rider->f130);
			step = vu0_scale_xyz(rider->f130, vu0_const_x(0x42f00000));
			turning = 0;
			mode = MB_GetMoveAction(moby);
			switch (moby->class_id) {
			case 0xe7d:
				if (speed > 0.01f) {
					turning = 1;
					MB_Move_2___dupe2(moby, vu0_add_xyz(moby->f10.q, step), speed);
					if (mode == 2 || mode == 3) {
						MB_StopAction_2(moby, mode, 0);
					}
				} else {
					MB_Stand_2(moby);
				}
				if (mode != 2 && mode != 3 && mode != 5) {
					if (rider->pad->f1A4 & 0x40) {
						MB_Action_2(moby, 5, 0, 0, 0, 0, 0.0f);
					} else if ((rider->pad->f1A4 & 0x80) && !turning) {
						MB_Action_2(moby, 2, 0, 0, 0, 0, 0.0f);
					} else if ((rider->pad->f1A4 & 0x20) && !turning) {
						MB_Action_2(moby, 3, 0, 0, 0, 0, 0.0f);
					}
				}
				break;
			case 0x2692:
				if (speed > 0.01f) {
					turning = 1;
					MB_Move_2___dupe2(moby, vu0_add_xyz(moby->f10.q, step), speed);
					if (mode == 2 || mode == 3) {
						MB_StopAction_2(moby, mode, 0);
					}
				} else {
					MB_Stand_2(moby);
				}
				if (mode != 2 && mode != 3 && mode != 4) {
					if (rider->pad->f1A4 & 0x40) {
						MB_Action_2(moby, 4, 0, 0, 0, 0, 0.0f);
					} else if ((rider->pad->f1A4 & 0x80) && !turning) {
						MB_Action_2(moby, 2, 0, 0, 0, 0, 0.0f);
					} else if ((rider->pad->f1A4 & 0x20) && !turning) {
						MB_Action_2(moby, 3, 0, 0, 0, 0, 0.0f);
					}
				}
				break;
			case 0x1bc3:
				if (speed > 0.01f) {
					turning = 1;
					MB_Move_2___dupe2(moby, vu0_add_xyz(moby->f10.q, step), speed);
					if (mode == 2 || mode == 3) {
						MB_StopAction_2(moby, mode, 0);
					}
				} else {
					MB_Stand_2(moby);
				}
				if (mode != 2 && mode != 3 && mode != 4) {
					if (rider->pad->f1A4 & 0x40) {
						MB_Action_2(moby, 4, 0, 0, 0, 0, 0.0f);
					} else if ((rider->pad->f1A4 & 0x80) && !turning) {
						MB_Action_2(moby, 2, 0, 0, 0, 0, 0.0f);
					} else if ((rider->pad->f1A4 & 0x20) && !turning) {
						MB_Action_2(moby, 3, 0, 0, 0, 0, 0.0f);
					}
				}
				break;
			case 0x10e:
				if (speed > 0.01f) {
					turning = 1;
					MB_Move_2___dupe2(moby, vu0_add_xyz(moby->f10.q, step), speed);
					if (mode == 5 || mode == 3) {
						MB_StopAction_2(moby, mode, 0);
					}
				} else {
					MB_Stand_2(moby);
				}
				if (mode != 5 && mode != 3 && mode != 4) {
					if (rider->pad->f1A4 & 0x40) {
						MB_Action_2(moby, 4, 0, 0, 0, 0, 0.0f);
					} else if ((rider->pad->f1A4 & 0x80) && !turning) {
						MB_Action_2(moby, 5, 0, 0, 0, 0, 0.0f);
					} else if ((rider->pad->f1A4 & 0x20) && !turning) {
						MB_Action_2(moby, 3, 0, 0, 0, 0, 0.0f);
					}
				}
				break;
			}
			break;
		}
	case 0:
		if (entered(moby)) {
			moby->state_frames = MB_randRangeInt(0x14, 0x3c);
		}
		if (FastDecTimer___dupe3(&moby->state_frames)) {
			if (moby->class_id == 0x1bc3) {
				switch (MB_rand(3)) {
				case 0:
					MB_setState(moby, 1, -1);
					break;
				case 1:
				case 2:
					moby->state_frames = MB_randRangeInt(0xb4, 0x1a4);
					MB_Action_2(moby, 1, 0, 0, 0, 0, 0.0f);
					break;
				}
			} else {
				switch (MB_rand(5)) {
				case 0:
					MB_setState(moby, 1, -1);
					break;
				case 1:
				case 2:
					moby->state_frames = MB_randRangeInt(0xb4, 0x1a4);
					MB_Action_2(moby, 1, 0, 0, 0, 0, 0.0f);
					break;
				case 3:
				case 4:
					moby->state_frames = MB_randRangeInt(0xb4, 0x1a4);
					MB_Action_2(moby, 3, 0, 0, 0, 0, 0.0f);
					break;
				}
			}
		}
		MB_Stand_2(moby);
		if (MB_GetMoveAction(moby) == 0) {
			Rider *other;

			for (i = 0, other = g_Hero[0]; i < 10; other = g_Hero[++i]) {
				if (other != 0) {
					f32 range = 5.0f;
					f32 distance = vu0_ground2(vu0_sub_xyz(other->position.q, moby->f10.q));

					range *= range;
					if (distance < range) {
						s128 away;

						away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->position.q), 15.0f);
						vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
						MB_setState(moby, 2, -1);
						break;
					}
				}
			}
		}
		break;
	case 1:
		if (entered(moby)) {
			aim(&vars->f2D0, vu0_call_c60(MB_randRot(), vf15), 5.0f);
			vars->f2D0 = vu0_add_xyz(vars->f2D0, moby->f10.q);
			MB_Action_2(moby, 4, 0, 0, 0, 0, 0.0f);
		}
		MB_Move_2___dupe2(moby, vars->f2D0, 0.016666668f);
		if (MB_GetMoveVars_2(moby)->fDC == 0.0f && MB_GetMoveVars_2(moby)->fD8 == 0.0f) {
			MB_StopAction_2(moby, 4, 0);
		}
		if (MB_GetMoveVars_2(moby)->f4 & 0x200) {
			MB_setState(moby, 4, -1);
			return;
		}
		if (MB_GetMoveVars_2(moby)->f4 & 4) {
			MB_StopAction_2(moby, 4, 0);
			MB_setState(moby, 3, -1);
		}
		break;
	case 2:
		if (entered(moby)) {
			MB_Action_2(moby, 4, 0, 0, 0, 0, 0.0f);
		}
		MB_Move_2___dupe2(moby, vars->f2D0, 0.020833334f);
		if (MB_GetMoveVars_2(moby)->fDC == 0.0f && MB_GetMoveVars_2(moby)->fD8 == 0.0f) {
			MB_StopAction_2(moby, 4, 0);
		}
		if ((MB_GetMoveVars_2(moby)->f4 & 0x200) && g_gameType != 1) {
			MB_setState(moby, 4, -1);
		} else if (MB_GetMoveVars_2(moby)->f4 & 4) {
			if (moby->class_id == 0x1bc3) {
				M3709_LayEgg(moby);
			}
			MB_StopAction_2(moby, 4, 0);
			MB_setState(moby, 0, -1);
		}
		break;
	case 3:
		if (!MB_GetMoveElevation(moby)) {
			break;
		}
		if (entered(moby)) {
			MB_Action_2(moby, 2, 0, 0, 0, 0, 0.0f);
			moby->state_frames = MB_randRangeInt(0x28, 0x78);
			if (moby->class_id == 0x1bc3) {
				M3709_LayEgg(moby);
			}
		}
		MB_Stand_2(moby);
		if (FastDecTimer___dupe3(&moby->state_frames)) {
			MB_StopAction_2(moby, 2, 0);
			if (moby->class_id == 0x1bc3) {
				M3709_LayEgg(moby);
			}
			MB_setState(moby, 0, -1);
		}
		{
			s32 j;
			Rider *other;

			for (j = 0, other = g_Hero[0]; j < 10; other = g_Hero[++j]) {
				if (other != 0) {
					f32 range = 5.0f;
					f32 distance = vu0_ground2(vu0_sub_xyz(other->position.q, moby->f10.q));

					range *= range;
					if (distance < range) {
						s128 away;

						MB_StopAction_2(moby, 2, 0);
						away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->position.q), 15.0f);
						vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
						MB_setState(moby, 2, -1);
						break;
					}
				}
			}
		}
		break;
	case 15:
		if (entered(moby)) {
			MB_Action_2(moby, 5, 0, 0, 0, 0, 0.0f);
		}
		if (vars->target == 0) {
			MB_setState(moby, 4, -1);
			return;
		}
		MB_Move_2___dupe2(moby, vars->target->f10.q, 0.0625f);
		if (MB_GetMoveVars_2(moby)->fDC == 0.0f && MB_GetMoveVars_2(moby)->fD8 == 0.0f) {
			MB_StopAction_2(moby, 5, 0);
		}
		if (MB_GetMoveVars_2(moby)->f4 & 0x200) {
			MB_setState(moby, 4, -1);
			return;
		}

		if (rider == 0 && vu0_length2(vu0_sub_xyz(vars->target->f10.q, moby->f10.q)) < 9.0f) {
			MB_setState(moby, 4, -1);
		}
		break;
	case 11:
		if (!MB_GetMoveElevation(moby)) {
			break;
		}
		if (entered(moby)) {
			MB_Action_2(moby, 3, 0, 0, 0, 0, 0.0f);
			moby->state_frames = MB_randRangeInt(0x28, 0x78);
		}
		if (FastDecTimer___dupe3(&moby->state_frames)) {
			MB_StopAction_2(moby, 3, 0);
			MB_setState(moby, 12, -1);
		}
		MB_Stand_2(moby);
		{
			Rider *other;

			for (i = 0, other = g_Hero[0]; i < 10; other = g_Hero[++i]) {
				if (other != 0) {
					f32 range = 5.0f;
					f32 distance = vu0_ground2(vu0_sub_xyz(other->position.q, moby->f10.q));

					range *= range;
					if (distance < range) {
						s128 away;

						MB_StopAction_2(moby, 3, 0);
						away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->position.q), 15.0f);
						vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
						MB_setState(moby, 13, -1);
						break;
					}
				}
			}
		}
		break;
	case 12:
		if (entered(moby)) {
			moby->state_frames = MB_randRangeInt(0x1e, 0x50);
		}
		MB_Stand_2(moby);
		if (FastDecTimer___dupe3(&moby->state_frames)) {
			switch (MB_rand(6)) {
			case 2:
			case 3:
				MB_Action_2(moby, 1, 0, 0, 0, 0, 0.0f);
			case 0:
			case 1:
				MB_setState(moby, 14, -1);
				break;
			case 4:
			case 5:
				MB_Action_2(moby, 4, 0, 0, 0, 0, 0.0f);
				MB_setState(moby, 14, -1);
				break;
			}
		}
		{
			Rider *other;

			for (i = 0, other = g_Hero[0]; i < 10; other = g_Hero[++i]) {
				if (other != 0) {
					f32 range = 5.0f;
					f32 distance = vu0_ground2(vu0_sub_xyz(other->position.q, moby->f10.q));

					range *= range;
					if (distance < range) {
						s128 away;

						away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->position.q), 15.0f);
						vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
						MB_setState(moby, 13, -1);
						break;
					}
				}
			}
		}
		break;
	case 13:
		if (entered(moby)) {
			MB_Action_2(moby, 5, 0, 0, 0, 0, 0.0f);
			vars->f2BC = 1;
		}
		MB_Move_2___dupe2(moby, vars->f2D0, 0.050000004f);
		if (MB_GetMoveVars_2(moby)->fDC == 0.0f && MB_GetMoveVars_2(moby)->fD8 == 0.0f) {
			MB_StopAction_2(moby, 5, 0);
		}
		if (MB_GetMoveVars_2(moby)->f4 & 0x200) {
			MB_setState(moby, 4, -1);
			return;
		}
		if (MB_GetMoveVars_2(moby)->f4 & 4) {
			MB_StopAction_2(moby, 5, 0);
			MB_setState(moby, 12, -1);
		}
		break;
	case 14:
		if (entered(moby)) {
			aim(&vars->f2D0, vu0_call_c60(MB_randRot(), vf15), 5.0f);
			vars->f2D0 = vu0_add_xyz(vars->f2D0, moby->f10.q);
			MB_Action_2(moby, 5, 0, 0, 0, 0, 0.0f);
		}
		MB_Move_2___dupe2(moby, vars->f2D0, 0.016666668f);
		if (MB_GetMoveVars_2(moby)->fDC == 0.0f && MB_GetMoveVars_2(moby)->fD8 == 0.0f) {
			MB_StopAction_2(moby, 5, 0);
		}
		if (MB_GetMoveVars_2(moby)->f4 & 0x200) {
			MB_setState(moby, 4, -1);
			return;
		}
		if (MB_GetMoveVars_2(moby)->f4 & 4) {
			MB_StopAction_2(moby, 5, 0);
			MB_setState(moby, 11, -1);
		}

		{
			Rider *other;

			for (i = 0, other = g_Hero[0]; i < 10; other = g_Hero[++i]) {
				if (other != 0) {
					f32 range = 5.0f;
					f32 distance = vu0_ground2(vu0_sub_xyz(other->position.q, moby->f10.q));

					range *= range;
					if (distance < range) {
						s128 away;

						away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->position.q), 15.0f);
						vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
						MB_setState(moby, 13, -1);
						break;
					}
				}
			}
		}
		break;
	case 10:
		if (entered(moby)) {
			MB_Action_2(moby, 4, 0, 0, 0, 0, 0.0f);
			vars->f2BC = 1;
		}
		if (vars->target == 0) {
			MB_setState(moby, 4, -1);
			return;
		}
		MB_Move_2___dupe2(moby, vars->target->f10.q, 0.0625f);
		if (MB_GetMoveVars_2(moby)->fDC == 0.0f && MB_GetMoveVars_2(moby)->fD8 == 0.0f) {
			MB_StopAction_2(moby, 4, 0);
		}
		if (MB_GetMoveVars_2(moby)->f4 & 0x200) {
			MB_setState(moby, 4, -1);
			return;
		}

		if (rider == 0 && vu0_length2(vu0_sub_xyz(vars->target->f10.q, moby->f10.q)) < 9.0f) {
			MB_setState(moby, 4, -1);
		}
		break;
	case 6:
		if (!MB_GetMoveElevation(moby)) {
			break;
		}
		if (entered(moby)) {
			MB_Action_2(moby, 2, 0, 0, 0, 0, 0.0f);
			moby->state_frames = MB_randRangeInt(0x28, 0x78);
		}
		if (FastDecTimer___dupe3(&moby->state_frames)) {
			MB_StopAction_2(moby, 2, 0);
			MB_setState(moby, 7, -1);
		}
		MB_Stand_2(moby);
		{
			Rider *other;

			for (i = 0, other = g_Hero[0]; i < 10; other = g_Hero[++i]) {
				if (other != 0) {
					f32 range = 5.0f;
					f32 distance = vu0_ground2(vu0_sub_xyz(other->position.q, moby->f10.q));

					range *= range;
					if (distance < range) {
						s128 away;

						MB_StopAction_2(moby, 2, 0);
						away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->position.q), 15.0f);
						vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
						MB_setState(moby, 8, -1);
						break;
					}
				}
			}
		}
		break;
	case 7:
		if (entered(moby)) {
			moby->state_frames = MB_randRangeInt(0x1e, 0x50);
		}
		MB_Stand_2(moby);
		if (FastDecTimer___dupe3(&moby->state_frames)) {
			switch (MB_rand(6)) {
			case 2:
			case 3:
				MB_Action_2(moby, 1, 0, 0, 0, 0, 0.0f);
			case 0:
			case 1:
				MB_setState(moby, 9, -1);
				break;
			case 4:
			case 5:
				MB_Action_2(moby, 3, 0, 0, 0, 0, 0.0f);
				MB_setState(moby, 9, -1);
				break;
			}
		}
		{
			Rider *other;

			for (i = 0, other = g_Hero[0]; i < 10; other = g_Hero[++i]) {
				if (other != 0) {
					f32 range = 5.0f;
					f32 distance = vu0_ground2(vu0_sub_xyz(other->position.q, moby->f10.q));

					range *= range;
					if (distance < range) {
						s128 away;

						away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->position.q), 15.0f);
						vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
						MB_setState(moby, 8, -1);
						break;
					}
				}
			}
		}
		break;
	case 8:
		if (entered(moby)) {
			MB_Action_2(moby, 4, 0, 0, 0, 0, 0.0f);
			vars->f2BC = 1;
		}
		MB_Move_2___dupe2(moby, vars->f2D0, 0.050000004f);
		if (MB_GetMoveVars_2(moby)->fDC == 0.0f && MB_GetMoveVars_2(moby)->fD8 == 0.0f) {
			MB_StopAction_2(moby, 4, 0);
		}
		if (MB_GetMoveVars_2(moby)->f4 & 0x200) {
			MB_setState(moby, 4, -1);
			return;
		}
		if (MB_GetMoveVars_2(moby)->f4 & 4) {
			MB_StopAction_2(moby, 4, 0);
			MB_setState(moby, 7, -1);
		}
		break;
	case 9:
		if (entered(moby)) {
			aim(&vars->f2D0, vu0_call_c60(MB_randRot(), vf15), 5.0f);
			vars->f2D0 = vu0_add_xyz(vars->f2D0, moby->f10.q);
			MB_Action_2(moby, 4, 0, 0, 0, 0, 0.0f);
		}
		MB_Move_2___dupe2(moby, vars->f2D0, 0.016666668f);
		if (MB_GetMoveVars_2(moby)->fDC == 0.0f && MB_GetMoveVars_2(moby)->fD8 == 0.0f) {
			MB_StopAction_2(moby, 4, 0);
		}
		if (MB_GetMoveVars_2(moby)->f4 & 0x200) {
			MB_setState(moby, 4, -1);
			return;
		}
		if (MB_GetMoveVars_2(moby)->f4 & 4) {
			MB_StopAction_2(moby, 4, 0);
			MB_setState(moby, 6, -1);
		}

		{
			Rider *other;

			for (i = 0, other = g_Hero[0]; i < 10; other = g_Hero[++i]) {
				if (other != 0) {
					f32 range = 5.0f;
					f32 distance = vu0_ground2(vu0_sub_xyz(other->position.q, moby->f10.q));

					range *= range;
					if (distance < range) {
						s128 away;

						away = vu0_resize_copy(vu0_sub_xyz(moby->f10.q, other->position.q), 15.0f);
						vars->f2D0 = vu0_add_xyz(moby->f10.q, away);
						MB_setState(moby, 8, -1);
						break;
					}
				}
			}
		}
		break;
	case 5: {
			s32 fading = 0;

			sound = sound_GetChannelFromHandle(vars->sound_handle);
			if (sound != 0 && moby == sound->moby && sound->f10 != 0) {
				sound_Kill(vars->sound_handle);
				vars->sound_handle = -1;
			}
			if (entered(moby)) {
				Motion *motion;

				moby->collision = 0;
				moby->mode_flags |= 0x41;
				if (!GB_IsMobyAHero(vars->f2A0)) {
					vars->f2A0->mode_flags &= ~0x41;
					vars->f2A0->mode_flags |= vars->f2A0->class_data->moby_flags & 0x1000;
					vars->f2A0->collision = vars->f2A0->class_data->collision;
					vars->f2A0->mode_flags &= ~2;
				}
				vars->f2A0->f10.q = moby->f10.q;
				vars->f2A0->fF0 = moby->fF0;
				motion = MB_GetMoveVars_2(vars->f2A0);
				if (motion != 0) {
					motion->fD4 = vars->f1B4;
					motion->fD0 = vars->f1B0;
					motion->f120 = vars->f200;
					if (motion->f5C != 0) {
						motion->f5C->mode_flags &= ~0x41;
						motion->f5C->mode_flags |= motion->f5C->class_data->moby_flags & 0x1000;
						motion->f5C->collision = motion->f5C->class_data->collision;
					}
				}
				MB_StartColorFlash(vars->f2A0, 6, 0x80ffffff, 0);
				M3709_SpawnPoofEffect(moby, 0);
				if (rider != 0) {
					if (rider->is_local) {
						GUI_SetHudPanelVisibility(rider->methods->get_screen_index(rider), 1, 1);
					}
					rider->f2DF0 = 0;
					rider->methods->set_state(rider, 0, 1, 0, 1);
					rider->health = rider->max_health;
					if (bootSettings.fA8[rider->f2F10] == 1) {
						s128 target;

						target = vu0_resize_copy(rider->f40, rider->f1AFC);
						offset(&target, rider->position.q);
						FPSCam_Reset(rider->f1970, &target, rider->rotation.v.z, 0.0f);
					}
					DeleteMoby(moby);
					return;
				}
				fading = 1;
				moby->state_frames = 20;
				vars->f2AC = moby->bounding_radius / vars->f2A0->bounding_radius;
				height = vars->f2A8;
				vars->f2AC *= height;
			}
			if (FastDecTimer___dupe3(&moby->state_frames)) {
				DeleteMoby(moby);
				return;
			}
			{
				f32 t = moby->state_frames / 20.0f;
				vars->f2A0->scale = vars->f2A0->class_data->scale * Lerp___dupe2(vars->f2AC, vars->f2A8, 1.0f - t);
			}
			if (fading) {
				MB_MoveSystemUpdate(vars->f2A0);
			}
			break;
		}
	case 17:
		sound = sound_GetChannelFromHandle(vars->sound_handle);
		if (sound != 0 && moby == sound->moby && sound->f10 != 0) {
			sound_Kill(vars->sound_handle);
			vars->sound_handle = -1;
		}
		if (entered(moby)) {
			moby->state_frames = 600;
		}
		if (FastDecTimer___dupe3(&moby->state_frames)) {
			DeleteMoby(moby);
		}
		return;
	case 4:
		sound = sound_GetChannelFromHandle(vars->sound_handle);
		if (sound != 0 && moby == sound->moby && sound->f10 != 0) {
			sound_Kill(vars->sound_handle);
			vars->sound_handle = -1;
		}
		if (!GB_IsMobyAHero(vars->f2A0)) {
			Target *target;
			Motion *motion;

			vars->f2A0->mode_flags &= ~2;
			target = MB_getTargetVars(vars->f2A0);
			if (target != 0) {
				*(s32 *)&target->f0 = 0;
			}
			motion = MB_GetMoveVars_2(vars->f2A0);
			if (motion != 0) {
				motion->fD4 = vars->f1B4;
				motion->fD0 = vars->f1B0;
				motion->f120 = vars->f200;
			}
			MB_HandleDeath(vars->f2A0, 0, 1);
		}
		vars->f2A0->f10.q = moby->f10.q;
		vars->f2A0->fF0 = moby->fF0;
		if (moby->class_id == 0xe7d) {
			M3709_SheepDeath(moby);
		} else if (moby->class_id == 0x1bc3 || moby->class_id == 0x10e) {
			M3709_DuckDeath(moby);
		} else {
			M3709_PigDeath(moby);
		}
		return;
	}
	line = 50.0f;
	z = moby->f10.v.z;
	if (z < line) {
		MB_setState(moby, 4, -1);
	}
	if ((((u8)moby->mode_flags ^ 1) & 1)) {
		MB_MoveSystemUpdate(moby);
		MB_RegisterLameShadow(moby, 0.75f, vars->f1C4);
	}
}
