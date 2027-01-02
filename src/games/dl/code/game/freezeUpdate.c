// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5 -G16
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/overlay_draw.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "pathVu.h"

typedef struct freezeCamPair {
	/* 0x00 */ s128 a;
	/* 0x10 */ s128 b;
} freezeCamPair_t;
typedef struct freezeCam {
	/* 0x00 */ s128 a;
	/* 0x10 */ s128 b;
	/* 0x20 */ s128 m[3];
} freezeCam_t;
typedef struct freezeMat {
	/* 0x00 */ s128 r[4];
} freezeMat_t;

typedef struct freezeOverlayState {
	/* 0x00 */ s128 home_position;
	/* 0x10 */ s128 home_angles;
	/* 0x20 */ s128 blend_position;
	/* 0x30 */ s128 blend_angles;
	/* 0x40 */ s32 state;
	/* 0x44 */ s32 input_delay;
	/* 0x48 */ u8 pad48[0x54 - 0x48];
	/* 0x54 */ s32 f54;
	/* 0x58 */ s32 step;
	/* 0x5c */ s32 frames;
	/* 0x60 */ s32 delay;
	/* 0x64 */ u8 pad64[0x68 - 0x64];
	/* 0x68 */ s32 exit_delay;
	/* 0x6c */ f32 camera_blend;
	/* 0x70 */ s32 f70;
	/* 0x74 */ u8 pad74[0x7c - 0x74];
	/* 0x7c */ s16 hide;
	/* 0x7e */ s16 f7E;
	/* 0x80 */ s32 f80;
	/* 0x84 */ s16 result;
	/* 0x86 */ u8 pad86[0x8c - 0x86];
	/* 0x8c */ s32 result2_buttons;
	/* 0x90 */ s32 result1_buttons;
	/* 0x94 */ s32 saved_occlusion_mode;
	/* 0x98 */ s32 f98;
} freezeOverlayState_t;

typedef struct freezeMemcard {
	/* 0x00 */ u8 pad0[8];
	/* 0x08 */ s32 f8;
	/* 0x0c */ u8 pad0C[4];
	/* 0x10 */ s32 f10;
	/* 0x14 */ u8 pad14[0x1c4 - 0x14];
	/* 0x1c4 */ s32 f1C4;
	/* 0x1c8 */ u8 pad1C8[4];
	/* 0x1cc */ s32 f1CC;
} freezeMemcard_t;
typedef struct freezePad {
	/* 0x00 */ u8 pad0[0x100];
	/* 0x100 */ u8 f100[0x40];
	/* 0x140 */ u8 pad140[8];
	/* 0x148 */ f32 f148;
	/* 0x14c */ f32 f14C;
	/* 0x150 */ u8 pad150[0x1a4 - 0x150];
	/* 0x1a4 */ s32 pressed_buttons;
	/* 0x1a8 */ u8 pad1A8[0x1c0 - 0x1a8];
	/* 0x1c0 */ s32 f1C0;
	/* 0x1c4 */ s32 f1C4;
} freezePad_t;
typedef struct freezeMoby freezeMoby_t;
struct freezeMoby {
	/* 0x00 */ u8 pad0[0xa8];
	/* 0xa8 */ void (*update)(freezeMoby_t *);
	/* 0xac */ u8 padAC[0x10];
	/* 0xbc */ s16 class_id;
	/* 0xbe */ u8 padBE[0x100 - 0xbe];
};

extern freezeOverlayState_t Freeze;
extern freezeMemcard_t D_171948;
extern freezePad_t *pPad0;
extern u8 D_171DF5[];
extern s32 D_171B2C[];
extern void Freeze_MessageCallback(void);
extern s32 OcclMode;
extern u8 PausePal;
extern s32 OcclUpdate;
extern u8 InFrontEnd;
extern u8 InEndgame;
extern u8 g_bSkipFreezeModePop;
extern u8 MCSTATE_lastOpLoad;
extern s32 g_gameType;
extern s32 g_gameRules;
extern s32 MyHero;
extern s32 Level;
extern s32 progressiveScan;
extern s32 nwLobbyInitIntoScreen;
extern s32 *gNumLocalHeroes;
extern u8 Update_ShowFreezePulled;
extern s128 SphericalCenter;
extern freezeCam_t Camera;
/* Keep the camera axes as a distinct address expression for SN scheduling. */
extern s128 camera_view_axes[] __asm__("Camera+32");
extern f32 OrganicDelt(f32 *, f32 *, f32, f32, f32, f32);
extern void Freeze_SphereMap_OrientDown(f32 *, s32);
extern void Freeze_SphereMap_Spin(f32 *);
extern void Freeze_SphereMap_Strafe(s128 *);
extern s128 VecLimitLen3(s128, f32);
extern s128 QuatSlerp(s128, s128, f32);
extern void DecomposeMtx4ToAng(s128 *, s128 *);
extern freezeMoby_t *MobyInstances;
extern freezeMoby_t *MobyInstancePermEnd;

extern s32 sound_Update(void);
extern s32 GuiSupport_DialogIgnoringInput(s32);
extern char *msg_string(s32);
extern void FUN_0049e790(s32, char *, void (*)(void), s32, f32, s32, s32, s32);
extern void SetCurrentCanvas___dupe2(s32);
extern void Ige_Update(void);
extern void Ige_UpdateCanvas(s32);
extern void RestartGame(void);
extern void FadeToBlack(s32, s32);
extern s32 mode_pop(s32, s32);
extern s32 MCSTATE_GetState(void);
extern void MCSTATE_SetResponse(s32);
extern s32 InBootUpTopPage(void);
extern void MCSTATE_ClearCommand(s32);
extern s32 MCSTATE_CommandIsSet(s32);
extern void MCSTATE_TransToState(s32);
extern void memcard_ResetGame(void);
extern void Freeze_ClearLastUserResponse(void);
extern void UpdateProgressiveScan(void);
extern void sound_CorePlay(s32, s32, s32);
extern void mode_requestChange(s32, s32, s32, s32, s32);
extern void SetModeChangeRequestDelay(s32);
extern void Help_Update(void);
extern void UpdateCommand(s32);
extern void UpdateCamera(void);
extern void Freeze_KillMessage(void);

s32 SPHERE_MAP_HEIGHT GAME_GP_DATA = 0;
f32 SPHERE_MAP_ROTSPEED GAME_GP_DATA = 40.0f;
f32 SPHERE_MAP_TILTSPEED GAME_GP_DATA = 40.0f;

/* The matrix that turns the other way: the three rows of m as columns. */
static inline void transpose(freezeMat_t *d, const s128 *m)
{
	d->r[0] = m[0];
	d->r[1] = m[1];
	d->r[2] = m[2];
	d->r[3] = vu0_axis_w();
	vu0_transpose(d->r, d->r);
}

/* The length of a vector in the x lane. */
static inline s128 length_of(s128 v)
{
	s128 saved[2];
	s32 acc;

	return vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved);
}

/* Whether a vector has neither y nor z. */
static inline s32 is_zero_yz(s128 v)
{
	s32 zero = vec_y(v) == 0.0f && vec_z(v) == 0.0f;
	return (u8)zero;
}

/* Whether a is less than b. */
static inline s32 below(f32 a, f32 b)
{
	s32 r = a < b;
	return (u8)r;
}

/* Limits a vector to a length, in place. */
static inline void to_length(s128 *v, f32 length)
{
	*v = vu0_from_quad(VecLimitLen3(*v, length));
}

/* Scales a vector, in place. */
static inline void scale_by(s128 *v, s128 s)
{
	*v = vu0_scale_xyz(*v, s);
}

/* A quaternion from its four numbers. */
static inline s128 make(f32 x, f32 y, f32 z, f32 w)
{
	return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

/* The quaternion of three turns from the sine and cosine of each half angle. */
static inline s128 quat_of(s128 a, s128 b, s128 c, f32 *sc)
{
	f32 sx, cx, sy, cy, sz, cz;
	f32 sxcz, cxsz, cxcz, sxsz;

	vu0_lanes_xy(a, sc);
	sx = sc[0];
	cx = sc[1];
	vu0_lanes_xy(b, sc);
	sy = sc[0];
	cy = sc[1];
	vu0_lanes_xy(c, sc);
	sz = sc[0];
	cz = sc[1];
	sxcz = sx * cz;
	cxcz = cx * cz;
	cxsz = cx * sz;
	sxsz = sx * sz;
	return make(cy * sxcz - sy * cxsz, cy * sxsz + sy * cxcz, cy * cxsz - sy * sxcz, -(cy * cxcz + sy * sxsz));
}

/* The quaternion of three angles. A macro, because the calls of two of them share vf15 and acc. */
#define euler_quat(angle) \
	__extension__({ \
		const f32 *angle_ = (angle); \
		f32 x_ = angle_[0], y_ = angle_[1], z_ = angle_[2]; \
		s128 a_ = vu0_c60_out_acc(x_ * 0.5f, vf15, acc); \
		s128 b_ = vu0_c60_out_acc(y_ * 0.5f, vf15, acc); \
		s128 c_ = vu0_c60_out_acc(z_ * 0.5f, vf15, acc); \
		quat_of(a_, b_, c_, pair); \
	})

/* The rows of the matrix of a quaternion. */
static inline void matrix_from_quat(s128 *m, s128 q)
{
	s32 acc;

	vu0_quat_rows_held(m, q, acc);
}

/* A vector from its two halves. */
static inline s128 pack(s128 xy, s128 zw)
{
	return vu0_join(xy, zw);
}

/* Per-frame update of the overlay menu: counts down its timers and acts on the current state. State 6 is a camera that
 * draws back from the focus, circles it with the stick, turns home and then blends into the saved view. */
GAME_SECTION(UpdateModeFreeze) void UpdateModeFreeze(void)
{
	f32 distance;
	s128 offset;
	s128 sub;
	s128 pos;
	s128 dir;
	f32 volume;
	s32 i;
	s32 mode;
	freezeMoby_t *moby;

	sound_Update();
	OcclMode = Freeze.saved_occlusion_mode;
	if (Freeze.input_delay != 0) {
		Freeze.input_delay--;
	}
	if (Freeze.hide != 0) {
		Freeze.hide--;
	}
	switch (Freeze.state) {
	case 2:
		if ((u32)(D_171948.f1C4 - 0xf) >= 2 && D_171948.f1CC != 0xf && GuiSupport_DialogIgnoringInput(4) != 0) {
			volume = 0.35f;
			if (D_171DF5[0] == 4) {
				volume = 0.4f;
			}
			FUN_0049e790(4, msg_string(0x3464), Freeze_MessageCallback, 2, volume, 0, 0, 1);
		}
		SetCurrentCanvas___dupe2(4);
		Ige_Update();
		Ige_UpdateCanvas(4);
		break;
	case 4:
		Freeze.frames++;
		if (Freeze.frames >= 0x1f && Freeze.delay != 0) {
			Freeze.delay--;
		}
		if (Freeze.delay == 0 && (pPad0->pressed_buttons & 0x40)) {
			D_171B2C[0] = 0;
			RestartGame();
		}
		break;
	case 3:
		switch (Freeze.step) {
		case 0:
			if (Freeze.input_delay == 0) {
				Freeze.step = 1;
			}
			break;
		case 1:
			if (pPad0->pressed_buttons & 0x10) {
				mode_pop(0, 0);
			} else if (pPad0->pressed_buttons & 0x40) {
				FadeToBlack(4, 0);
				Freeze.step = 2;
				Freeze.frames = 0x258;
				PausePal = 0;
			}
			break;
		case 2:
			if (Freeze.frames == 0 || --Freeze.frames == 0) {
				PausePal = 1;
				Freeze.step = 3;
			} else if (pPad0->pressed_buttons & 0x10) {
				FadeToBlack(4, 0);
				PausePal = 1;
				mode_pop(0, 0);
			} else if (pPad0->pressed_buttons & 0x40) {
				PausePal = 0;
				mode_pop(0, 0);
			}
			break;
		case 3:
			if (pPad0->pressed_buttons & 0x40) {
				mode_pop(0, 0);
			}
			break;
		default:
			mode_pop(0, 0);
			break;
		}
		break;
	case 1:
		Freeze.frames++;
		if (Freeze.frames >= 0x1f && Freeze.delay != 0) {
			Freeze.delay--;
		}
		switch (MCSTATE_GetState()) {
		case 3:
			if (Freeze.delay == 0 && (pPad0->pressed_buttons & 0x40)) {
				Freeze.result = 2;
				mode_pop(0, 0);
			}
			break;
		case 8:
			if (Freeze.delay == 0 && (pPad0->pressed_buttons & 0x20)) {
				MCSTATE_SetResponse(1);
				Freeze.result = 2;
			} else if (Freeze.input_delay == 0 && (pPad0->pressed_buttons & 0x10)) {
				if (InEndgame == 0) {
					MCSTATE_SetResponse(2);
					if (InBootUpTopPage() == 0) {
						MCSTATE_ClearCommand(1);
					}
					MCSTATE_ClearCommand(3);
					Freeze.result = 1;
					if (InFrontEnd == 0) {
						if (g_gameType == 1) {
							mode_pop(6, 0);
						} else {
							mode_pop(0, 0);
						}
					}
				} else {
					Freeze.result = 2;
					RestartGame();
				}
			}
			break;
		case 15:
			if (Freeze.delay == 0 && (pPad0->pressed_buttons & 0x20)) {
				MCSTATE_SetResponse(1);
				Freeze.result = 2;
			} else if (Freeze.input_delay == 0 && (pPad0->pressed_buttons & 0x10)) {
				if (InEndgame == 0) {
					MCSTATE_SetResponse(2);
					MCSTATE_ClearCommand(0);
					Freeze.result = 1;
					if (InFrontEnd == 0) {
						mode_pop(0, 0);
					}
				} else {
					Freeze.result = 2;
					RestartGame();
				}
			}
			break;
		case 31:
			if (pPad0->pressed_buttons & 0x20) {
				MCSTATE_SetResponse(1);
			} else if (pPad0->pressed_buttons & 0x10) {
				MCSTATE_SetResponse(2);
				MCSTATE_ClearCommand(0);
			}
			break;
		case 22:
			if (Freeze.delay == 0 && (pPad0->pressed_buttons & 0x40)) {
				MCSTATE_ClearCommand(0);
				MCSTATE_SetResponse(3);
				Freeze.result = 2;
				{
					u8 online = InFrontEnd;
					if (online != 0) {
						mode_pop(0, 0);
					} else {
						mode_pop(online, 0);
					}
				}
			}
			break;
		case 19:
		case 20:
		case 24:
			if (Freeze.exit_delay > 0) {
				if (--Freeze.exit_delay <= 0) {
					if (D_171948.f8 == 2) {
						{
							s32 v = D_171948.f10;
							if (v == 0) {
								MCSTATE_TransToState(0xb);
							} else if (v == -1) {
								D_171948.f10 = 0;
								MCSTATE_TransToState(0xb);
							} else if (v == -2) {
								MCSTATE_TransToState(7);
							} else {
								MCSTATE_TransToState(0xe);
							}
						}
						mode_pop(0, 0);
					} else {
						Freeze.result = 2;
						RestartGame();
					}
				}
			} else if (Freeze.delay == 0 && (pPad0->pressed_buttons & 0x40)) {
				if (InEndgame != 0) {
					Freeze.exit_delay = 0xf;
				} else {
					MCSTATE_ClearCommand(0);
					MCSTATE_SetResponse(3);
					Freeze.result = 2;
					mode_pop(0, 0);
				}
			}
			break;
		case 1:
		case 18:
			if (MCSTATE_CommandIsSet(1) == 0 && MCSTATE_CommandIsSet(3) == 0) {
				mode_pop(0, 0);
			}
			break;
		case 14:
			if (g_gameType == 1) {
				if (g_bSkipFreezeModePop == 0) {
					mode_pop(0, 0);
				}
			} else if (MCSTATE_lastOpLoad == 0) {
				break;
			}
		case 4:
		case 5:
		case 7:
			if (Freeze.delay == 0) {
				s32 buttons = pPad0->pressed_buttons;
				if (g_gameType == 0 ? buttons & 0x10 : buttons & 0x40) {
					MCSTATE_ClearCommand(0);
					Freeze.result = 1;
					mode_pop(0, 0);
				}
			}
			break;
		case 21:
			if (InFrontEnd != 0 && MCSTATE_lastOpLoad == 0) {
				if (Freeze.delay == 0) {
					s32 pad = pPad0->pressed_buttons;
					if (pad & 0x40) {
						memcard_ResetGame();
						MCSTATE_ClearCommand(0);
						Freeze.result = 2;
						RestartGame();
					} else if (g_gameType == 0 && (pad & 0x10)) {
						MCSTATE_ClearCommand(0);
						Freeze.result = 1;
						mode_pop(0, 0);
					}
				}
			} else if (InEndgame != 0) {
				if (Freeze.delay == 0 && (pPad0->pressed_buttons & 0x40)) {
					Freeze.result = 2;
					RestartGame();
				}
			} else if (Freeze.delay == 0) {
				s32 buttons = pPad0->pressed_buttons;
				mode = g_gameType;
				if (mode == 0 ? buttons & 0x10 : buttons & 0x40) {
					if (mode == 1) {
						MCSTATE_ClearCommand(0);
						Freeze.result = 2;
						mode_pop(0, 0);
					} else {
						MCSTATE_ClearCommand(0);
						Freeze.result = 1;
						mode_pop(0, 0);
					}
				}
			}
			break;
		case 26:
		case 27:
			if (Freeze.delay == 0) {
				s32 pad = pPad0->pressed_buttons;
				if (pad & 0x40) {
					memcard_ResetGame();
					MCSTATE_ClearCommand(0);
					MCSTATE_SetResponse(3);
					Freeze.result = 2;
					RestartGame();
				} else if (pad & 0x10) {
					MCSTATE_SetResponse(3);
					Freeze.result = 1;
					mode_pop(0, 0);
				}
			}
			break;
		case 6:
			if (InFrontEnd != 0) {
				if (MCSTATE_lastOpLoad == 0) {
					if (Freeze.delay == 0) {
						if (pPad0->pressed_buttons & 0x40) {
							memcard_ResetGame();
							Freeze.result = 2;
							MCSTATE_ClearCommand(0);
							RestartGame();
						}
						if (Freeze.delay == 0 && (pPad0->pressed_buttons & 0x10)) {
							MCSTATE_ClearCommand(0);
							Freeze.result = 1;
							mode_pop(0, 0);
						}
					}
				} else if (Freeze.delay == 0) {
					s32 buttons = pPad0->pressed_buttons;
					if (g_gameType == 1 ? buttons & 0x10 : buttons & 0x40) {
						MCSTATE_ClearCommand(0);
						Freeze.result = 1;
						mode_pop(0, 0);
					}
				}
			} else if (InEndgame != 0) {
				if (Freeze.delay == 0 && (pPad0->pressed_buttons & 0x20)) {
					Freeze.result = 2;
					RestartGame();
				}
			} else {
				mode = g_gameType;
				if (Freeze.delay == 0 && (pPad0->pressed_buttons & (mode == 0 ? 0x10 : 0x20))) {
					MCSTATE_ClearCommand(0);
					Freeze.result = 1;
					mode_pop(0, 0);
				} else if (mode == 1 && Freeze.delay == 0 && (pPad0->pressed_buttons & 0x10)) {
					MCSTATE_ClearCommand(0);
					Freeze.result = mode;
					mode_pop(0, 0);
					nwLobbyInitIntoScreen = 7;
				}
			}
			break;
		case 11:
			if (MCSTATE_CommandIsSet(1) == 0 && MCSTATE_CommandIsSet(3) == 0) {
				mode_pop(0, 0);
			}
			break;
		}
		break;
	case 6:
		switch (Freeze.step) {
		case 0:
			*(freezeCamPair_t *)&Freeze = *(freezeCamPair_t *)&Camera;
			Freeze.step = 1;
			if (Level == 0xb) {
				if (vu0_lane_x(SphericalCenter) == 200.0f) {
					SPHERE_MAP_HEIGHT = 0xaf;
				} else {
					SPHERE_MAP_HEIGHT = 0x7d;
				}
			}
			break;
		case 1: {
			if (Level != 0xb) {
				OcclMode = 3;
			}
			sub = Camera.a;
			sub = vu0_sub_xyz(sub, SphericalCenter);
			vu0_store_x_star(&distance, length_of(sub));
			OrganicDelt(&distance, &Freeze.camera_blend, (f32)SPHERE_MAP_HEIGHT, 0.041666668f, 0.041666668f, 5.0000005f);
			pos = vu0_resize_own(sub, distance);
			pos = vu0_add_xyz(pos, SphericalCenter);
			Camera.a = pos;
			Freeze_SphereMap_OrientDown((f32 *)&Freeze.f70, 0);
			if ((f32)SPHERE_MAP_HEIGHT <= distance) {
				Freeze.step = 2;
			}
			break;
		}
		case 2:
			if (Level != 0xb) {
				OcclMode = 3;
			}
			if (pPad0->f148 != 0.0f || pPad0->f14C != 0.0f) {
				offset = pack(vu0_zero_and_y(pPad0->f148), vu0_load_pair(pPad0->f14C, 0.0f));
				offset = vu0_turn(offset, Camera.m);
				to_length(&offset, 1.0f);
				scale_by(&offset, vu0_float_x((f32)-SPHERE_MAP_HEIGHT * (SPHERE_MAP_ROTSPEED * 0.0174532924f * 0.016666668f)));
				Freeze_SphereMap_Strafe(&offset);
			}
			Freeze_SphereMap_OrientDown((f32 *)&Freeze.f70, 1);
			Freeze_SphereMap_Spin((f32 *)pPad0->f100);
			break;
		case 3: {
			freezeMat_t basis;
			f32 turn_step;
			f32 a;
			f32 length;
			if (Level != 0xb) {
				OcclMode = 3;
			}
			a = (f32)SPHERE_MAP_HEIGHT;
			turn_step = a * (SPHERE_MAP_ROTSPEED * 0.0174532924f * 0.016666668f);
			sub = Freeze.home_position;
			sub = vu0_sub_xyz(sub, SphericalCenter);
			pos = vu0_resize_own(sub, a);
			pos = vu0_add_xyz(pos, SphericalCenter);
			pos = vu0_sub_xyz(pos, Camera.a);
			dir = pos;
			transpose(&basis, Camera.m);
			dir = vu0_turn(pos, basis.r);
			dir = vu0_set_x(dir, vu0_const_x(0));
			if (is_zero_yz(dir)) {
				dir = vu0_set_y(dir, vu0_const_x(0x3f800000));
			}
			dir = vu0_from_quad(VecLimitLen3(dir, turn_step));
			dir = vu0_turn(dir, Camera.m);
			Freeze_SphereMap_Strafe(&dir);
			Freeze_SphereMap_OrientDown((f32 *)&Freeze.f70, 1);
			length = vu0_read_x(length_of(dir));
			if (below(length, turn_step - 0.01f)) {
				s128 *start;
				OcclUpdate = 2;
				start = &Freeze.blend_position;
				*start = Camera.a;
				DecomposeMtx4ToAng(Camera.m, &Freeze.blend_angles);
				Freeze.step = 4;
			}
			break;
		}
		case 4:
			if (Level != 0xb) {
				OcclMode = 3;
			}
			OrganicDelt(&Freeze.camera_blend, (f32 *)&Freeze.f70, 1.0f, 0.00055555557f, 0.00055555557f, 0.025000002f);
			{
				s32 acc, vf15;
				f32 pair[2];

				Camera.a = vu0_lerp_acc(Freeze.blend_position, Freeze.home_position, vu0_float_x(Freeze.camera_blend), acc);
				matrix_from_quat(Camera.m, QuatSlerp(euler_quat((f32 *)&Freeze.blend_angles), euler_quat((f32 *)&Freeze.home_angles), Freeze.camera_blend));
			}
			if (1.0f <= Freeze.camera_blend) {
				mode_pop(0, 0);
			}
			break;
		}
		Freeze.f7E = 1;
		if (pPad0->pressed_buttons & 0x500) {
			if (Freeze.step == 2) {
				Freeze.f70 = 0;
				Freeze.camera_blend = 0;
				Freeze.step = 3;
			}
		}
		if ((u32)(Level - 0x16) < 2) {
			for (moby = MobyInstances; moby < MobyInstancePermEnd; moby++) {
				if (moby->class_id == 0xd3d && moby->update != 0) {
					moby->update(moby);
				}
			}
		}
		break;
	case 7:
		if (Freeze.step != 2) {
			if (Freeze.step < 3) {
				if (Freeze.step >= 0) {
					Freeze.step++;
				}
			}
		} else {
			mode_requestChange(3, 2, Freeze.f54, 0, 0);
			SetModeChangeRequestDelay(3);
			Freeze.step++;
		}
		break;
	case 8:
		switch (Freeze.step) {
		case 0:
			Freeze_ClearLastUserResponse();
			Freeze.step++;
			break;
		case 1:
			if (pPad0->f1C4 & Freeze.result2_buttons) {
				Freeze.result = 2;
				mode_pop(0, 0);
			} else if (pPad0->f1C4 & Freeze.result1_buttons) {
				Freeze.result = 1;
				mode_pop(0, 0);
			}
			break;
		}
		break;
	case 9:
		switch (Freeze.step) {
		case 0:
			Freeze_ClearLastUserResponse();
			Freeze.step++;
			break;
		case 1:
			if (pPad0->f1C4 & Freeze.result2_buttons) {
				Freeze.result = 2;
				sound_CorePlay(0x12, 0, 0);
				mode_pop(0, 0);
			}
			break;
		}
		break;
	case 10:
		switch (Freeze.step) {
		case 0:
			Freeze_ClearLastUserResponse();
			Freeze.step++;
			if (progressiveScan != 0) {
				progressiveScan = progressiveScan == 0;
				UpdateProgressiveScan();
				mode_pop(Freeze.f54, 0);
			}
			break;
		case 1:
			if (pPad0->f1C4 & 0x40) {
				Freeze.result = 2;
				Freeze.step++;
			} else if (pPad0->f1C0 & 0x10) {
				Freeze.result = 1;
				mode_pop(Freeze.f54, 0);
			}
			break;
		case 2:
			Freeze.frames = 0x384;
			Freeze.step++;
			Freeze.delay = 0;
			Freeze.result = 0;
			progressiveScan = progressiveScan == 0;
			UpdateProgressiveScan();
			break;
		case 3:
			if (pPad0->f1C4 & 0x20) {
				Freeze.result = 2;
			} else if (pPad0->f1C4 & 0x10) {
				Freeze.result = 1;
			}
			if (--Freeze.frames > 0) {
				if (Freeze.result == 0) {
					break;
				}
			}
			Freeze.step++;
			break;
		case 4:
			if (Freeze.result >= 0) {
				if (Freeze.result < 2) {
					progressiveScan = progressiveScan == 0;
					UpdateProgressiveScan();
				}
			}
			Freeze.step++;
			break;
		case 5:
			mode_pop(Freeze.f54, 0);
			break;
		}
		break;
	case 13:
		Freeze.f7E = 1;
		Help_Update();
		for (i = 0; i < gNumLocalHeroes[0]; i++) {
			Ige_UpdateCanvas(i);
		}
		Ige_UpdateCanvas(4);
		break;
	case 15:
		if (g_gameType != 0 || g_gameRules != 0) {
			break;
		}
		UpdateCommand(MyHero);
	case 11:
		UpdateCamera();
		break;
	case 16:
		for (i = 0; i < gNumLocalHeroes[0]; i++) {
			Ige_UpdateCanvas(i);
		}
		Ige_UpdateCanvas(4);
		if (Freeze.f98 == 0x582 && Update_ShowFreezePulled != 0) {
			Freeze_KillMessage();
		}
		break;
	}
}

/* The quaternion of a turn about a unit axis, given the sine of half the angle. */
static inline s128 quat_of_sine(s128 unit, f32 sine)
{
	s128 quat = unit;
	s128 axis = quat;
	s128 r, sum;
	s32 acc;

	sum = vu0_sum4_acc(vu0_mul(quat, quat), vu0_ones(), acc);
	quat = vu0_w_float(sqrt_asm(1.0f - sine * sine));
	r = vu0_resize4_sum(axis, sine, sum);
	return vu0_set_w(r, vu0_w_float(vec_w_r(quat)));
}

/* Rolls the camera matrix about its first row by the stick value times the roll rate. */
GAME_SECTION(Freeze_SphereMap_Spin) void Freeze_SphereMap_Spin(f32 *stick)
{
	s128 rows[3];
	s128 x, y, z, q;
	s32 state, acc;
	f32 angle = *stick * (SPHERE_MAP_TILTSPEED * 0.017453292f * 0.016666668f);

	q = quat_of_sine(camera_view_axes[0], angle);
	x = camera_view_axes[0];
	y = camera_view_axes[1];
	z = camera_view_axes[2];
	vu0_quat_rows(rows, q, state, acc);
	camera_view_axes[0] = vu0_quat_turn_row(x, state, acc);
	camera_view_axes[1] = vu0_quat_turn_row(y, state, acc);
	camera_view_axes[2] = vu0_quat_turn_row(z, state, acc);
}

/* Moves the camera by a step and puts it back at its set distance from the centre. */
GAME_SECTION(Freeze_SphereMap_Strafe) void Freeze_SphereMap_Strafe(s128 *step)
{
	s128 *place = &Camera.a;

	*place = vu0_sub_xyz(*place, SphericalCenter);
	*place = vu0_add_xyz(*place, *step);
	*place = vu0_resize_at(place, SPHERE_MAP_HEIGHT);
	Camera.a = vu0_add_xyz(Camera.a, SphericalCenter);
}
