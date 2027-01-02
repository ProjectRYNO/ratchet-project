// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in ../drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/camera/follow_camera_update_vertical.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "updateVector.h"

typedef union {
	/* 0x00 */ s128 q;
	/* 0x00 */ f32 f[4];
} Vector;

typedef struct {
	/* 0x00 */ u8 pad0[0x20];
	/* 0x20 */ s128 f20;
	/* 0x30 */ s128 up;
} Frame;

typedef struct {
	/* 0x00 */ u8 pad0[0x60];
	/* 0x60 */ Frame frame;
	/* 0xa0 */ u8 padA0[0x250 - 0xa0];
	/* 0x250 */ s32 state;
	/* 0x254 */ u8 pad254[0x264 - 0x254];
	/* 0x264 */ f32 f264;
	/* 0x268 */ u8 pad268[0x270 - 0x268];
	/* 0x270 */ s16 h270;
	/* 0x272 */ s16 h272;
	/* 0x274 */ s16 h274;
	/* 0x276 */ u8 pad276[2];
	/* 0x278 */ s16 h278;
	/* 0x27a */ u8 b27A;
} Entry;

typedef struct {
	/* 0x00 */ s128 offset;
	/* 0x10 */ s128 height;
	/* 0x20 */ s128 start;
	/* 0x30 */ s128 target;
	/* 0x40 */ u8 pad40[0x20];
	/* 0x60 */ s128 f60;
	/* 0x70 */ u8 pad70[0x60];
	/* 0xd0 */ f32 fD0;
	/* 0xd4 */ u8 padD4[0x10];
	/* 0xe4 */ u8 mode;
	/* 0xe5 */ u8 padE5;
	/* 0xe6 */ s16 blend_frames;
	/* 0xe8 */ f32 blend_rate;
	/* 0xec */ f32 rise_rate;
	/* 0xf0 */ s32 rise_height;
	/* 0xf4 */ s16 rise_frames;
	/* 0xf6 */ u8 padF6;
	/* 0xf7 */ u8 rise_tick;
	/* 0xf8 */ u8 padF8[0x16];
	/* 0x10e */ u8 tilted;
	/* 0x10f */ s8 tilt_frames;
} State;

typedef struct {
	/* 0x00 */ u8 pad0[0x20];
	/* 0x20 */ s16 ease_frames;
	/* 0x22 */ u8 pad22[0x22];
	/* 0x44 */ f32 ease_rate;
	/* 0x48 */ u8 pad48[0x18];
	/* 0x60 */ State state;
} Follow;

typedef struct {
	/* 0x00 */ s128 position;
	/* 0x10 */ u8 pad10[0x20];
	/* 0x30 */ s128 f30;
	/* 0x40 */ s128 view_from;
	/* 0x50 */ u8 pad50[0x20];
	/* 0x70 */ Follow *follow;
	/* 0x74 */ u8 pad74[0x20];
	/* 0x94 */ s32 player;
} Camera;

extern u8 GameCamera[];
extern s32 SphericalWorld[2];
s32 kCam0MagInterpTime GAME_GP_DATA = 0x1e;
s32 kCam0SphericalInterpTime GAME_GP_DATA = 10;
extern void GetWorldHeightAtHeroGndOfs(Entry *, s128 *, s32, f32);
extern void Cam0_GetHeroPos(Camera *, s128 *);
extern s32 GetHeroGroundPos(Entry *, s128 *, s32);
extern f32 Cam_GetCurrHeroElv(Camera *, f32);
extern s32 CollSphere_Fix(s128 *, s32, s32, f32);
extern s32 FastDecTimer___dupe2(s16 *);

static inline f32 dot(s128 a, s128 b, s128 ones)
{
	Vector sum;
	s128 products = vu0_mul(a, b);
	s32 acc;

	sum.q = vu0_sum_acc(products, ones, acc);
	return vu0_read_x(sum.q);
}

static inline f32 length(s128 v, s128 ones)
{
	s128 saved[2];

	s32 acc;

	return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), ones, acc), saved));
}

/* Updates the vertical part of the follow camera: follows the hero along the up direction, with
 * the rise, ease and hold modes, and keeps the offset across the up direction. */
GAME_SECTION(HandleSpecialTargetUpVec) void HandleSpecialTargetUpVec(Camera *camera, s128 *out)
{
	State *state;
	Entry *view;
	Frame *frame;
	s128 target;
	s128 ground;
	s128 point;
	u8 *ratchet;
	s32 tilted;
	f32 angle;
	u8 flag;

	view = (Entry *)(GameCamera + camera->player * 0x470);
	state = &camera->follow->state;
	frame = &view->frame;
	ratchet = (u8 *)view + 0x150;
	tilted = 0;
	if (dot(frame->f20, frame->up, vu0_ones()) < 0.999f || SphericalWorld[0] != 0) {
		tilted = 1;
	}
	if ((u8)tilted) {
		state->tilted = 1;
		if (SphericalWorld[0] != 0) {
			state->tilt_frames = kCam0SphericalInterpTime;
		} else if (state->tilt_frames <= 0) {
			state->tilt_frames = kCam0MagInterpTime;
		} else {
			state->tilt_frames += 2;
			state->tilt_frames = state->tilt_frames > kCam0MagInterpTime ? kCam0MagInterpTime : state->tilt_frames;
		}
	}
	if (*(s16 *)(ratchet + 0x124) != 0 || SphericalWorld[0] != 0 || (state->tilted != 0 && *(s16 *)(ratchet + 0x122) != 0)) {
		state->height = vu0_scale_xyz(frame->up, vu0_float_x(dot(state->offset, frame->up, vu0_ones())));
		state->start = state->height;
		*out = state->height;
		if (state->mode == 5 || state->mode == 6 || state->mode == 7 || state->mode == 3) {
			GetWorldHeightAtHeroGndOfs(view, &state->target, 1, 1.5f);
		}
	}
	Cam0_GetHeroPos(camera, &target);
	if (*(s32 *)(ratchet + 0x100) == 0x76) {
		*out = vu0_scale_xyz(frame->up, vu0_float_x(dot(state->offset, frame->up, vu0_ones())));
		state->offset = vu0_sub_xyz(state->offset, *out);
		*out = vu0_scale_xyz(frame->up, vu0_float_x(dot(frame->up, state->f60, vu0_ones())));
		state->height = *out;
		if (state->mode != 11) {
			state->mode = 11;
			camera->view_from = camera->position;
			{
				Follow *follow = camera->follow;

				follow->ease_frames = 90;
				follow->ease_rate = 1.0f / follow->ease_frames;
			}
		}
		return;
	}
	switch (state->mode) {
	case 2:
		if (*(s32 *)(ratchet + 0x100) == 0x11 ||
			(ratchet[0x12a] != 0 && *(f32 *)(ratchet + 0x114) > 0.2f &&
			 ((angle = Cam_GetCurrHeroElv(camera, state->fD0)) < -0.01f || angle > 1.5707964f))) {
			state->mode = 1;
			state->blend_frames = 10;
			state->blend_rate = 1.0f / state->blend_frames;
		}
		flag = 0;
		if (*(s16 *)(ratchet + 0x120) != 0 && (ratchet[0x12a] == 0 || *(s16 *)(ratchet + 0x128) >= 16)) {
			flag = 1;
		} else if (GetHeroGroundPos(view, &ground, 1) != 1) {
			flag = 1;
		} else if (dot(ground, frame->up, vu0_ones()) < length(state->height, vu0_ones())) {
			flag = 1;
		}
		if (flag) {
			*out = state->height;
			state->offset = vu0_sub_xyz(target, vu0_scale_xyz(frame->up, vu0_float_x(dot(target, frame->up, vu0_ones()))));
		} else {
			GetHeroGroundPos(view, &point, 1);
			*out = vu0_scale_xyz(frame->up, vu0_float_x(dot(point, frame->up, vu0_ones())));
			state->offset = vu0_sub_xyz(point, *out);
		}
		break;
	case 3:
	case 5:
	case 6:
	case 7:
		state->height = vu0_lerp_xyz(state->target, state->start, vu0_float_x(state->rise_frames * state->rise_rate));
		if (state->rise_tick == 0 && CollSphere_Fix(&camera->f30, 0x1002, 0, 0.2f)) {
			state->rise_tick = 1;
			state->target = state->height;
		}
		*out = state->height;
		state->offset = vu0_sub_xyz(target, vu0_scale_xyz(frame->up, vu0_float_x(dot(target, frame->up, vu0_ones()))));
		if (FastDecTimer___dupe2(&state->rise_frames)) {
			if (state->mode == 9) {
				state->mode = 10;
				state->rise_frames = 30;
				state->start = state->height;
				state->target = vu0_sub_xyz(state->start, vu0_scale_xyz(frame->up, vu0_load_x(state->rise_height)));
			} else if (state->mode == 6) {
				state->mode = 7;
				state->rise_frames = 35;
				state->target = state->start;
				state->start = state->height;
			} else {
				state->mode = 4;
				state->blend_frames = 20;
				state->blend_rate = 1.0f / state->blend_frames;
			}
		}
		break;
	case 8:
		*out = state->height;
		state->offset = vu0_sub_xyz(target, vu0_scale_xyz(frame->up, vu0_float_x(dot(target, frame->up, vu0_ones()))));
		break;
	case 9:
	case 10:
		*out = vu0_scale_xyz(frame->up, vu0_float_x(dot(target, frame->up, vu0_ones())));
		state->offset = vu0_sub_xyz(target, *out);
		*out = vu0_lerp_xyz(*out, state->start, vu0_const_x(0x3f000000));
		break;
	default:
		*out = vu0_scale_xyz(frame->up, vu0_float_x(dot(target, frame->up, vu0_ones())));
		state->offset = vu0_sub_xyz(target, *out);
		break;
	}
}
