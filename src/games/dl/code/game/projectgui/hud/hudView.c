// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf1 -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/map_view_update.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "../guiVu.h"

typedef struct hudViewPair {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
} hudViewPair_t;

typedef struct hudViewMapView {
	/* 0x00 */ s32 kind;
	/* 0x04 */ u8 pad4[0x14];
	/* 0x18 */ s32 f18;
	/* 0x1c */ u8 pad1C[0x100];
	/* 0x11c */ hudViewPair_t place;
	/* 0x124 */ f32 half[2];
	/* 0x12c */ u8 pad12C[0x10];
	/* 0x13c */ f32 angle;
	/* 0x140 */ f32 scale;
	/* 0x144 */ f32 speed;
	/* 0x148 */ u8 pad148[0x10];
	/* 0x158 */ s32 selected;
	/* 0x15c */ u8 pad15C[0x14];
} hudViewMapView_t;

typedef struct hudViewScale {
	/* 0x00 */ f32 low;
	/* 0x04 */ f32 high;
} hudViewScale_t;

typedef struct hudViewMapMark {
	/* 0x00 */ s16 kind;
	/* 0x02 */ u8 pad2[6];
	/* 0x08 */ f32 x;
	/* 0x0c */ f32 y;
	/* 0x10 */ u8 pad10[0xc];
} hudViewMapMark_t;

typedef struct hudViewBounds {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ f32 x;
	/* 0x14 */ f32 y;
	/* 0x18 */ f32 half_width;
	/* 0x1c */ f32 half_height;
} hudViewBounds_t;

typedef struct hudViewHeading {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
	/* 0x08 */ u8 pad8[0x468];
} hudViewHeading_t;

typedef struct hudViewVehicle {
	/* 0x00 */ u8 pad0[0x250];
	/* 0x250 */ s128 velocity;
} hudViewVehicle_t;

typedef struct hudViewPlayer {
	/* 0x00 */ u8 pad0[0xa0];
	/* 0xa0 */ s128 pos;
	/* 0xb0 */ u8 padB0[0xa0];
	/* 0x150 */ s128 velocity;
	/* 0x160 */ u8 pad160[0x2d94];
	/* 0x2ef4 */ hudViewVehicle_t *vehicle;
} hudViewPlayer_t;

extern hudViewMapView_t D_00308B80[];
extern hudViewMapMark_t HudRadar_Blips[];
extern hudViewBounds_t HudRadar_CommonData;
extern hudViewHeading_t D_0022A010[] __asm__("GameCamera+912");
extern const hudViewScale_t D_3D1A00[];
extern s32 Level;
extern f32 FastArcTan(f32, f32);
extern f32 FastAddRots(f32, f32);
extern f32 FastSubRots(f32, f32);
extern f32 Lerp___dupe2(f32, f32, f32);
extern f32 OrganicDelt(f32 *, f32 *, f32, f32, f32, f32);
extern s32 GuiMain_GetScreenMode(s32);
extern s32 HudRadar_ValidSelection(s32);
extern void HudRadar_SlideTo(f32 *, f32);
extern void GetScale(s32, f32 *, f32 *);
extern s32 GetCurrentCanvas(void);
extern hudViewPlayer_t *GB_GetLocalHeroFromSlot(s32);

/* The length of a vector in the xy plane. */
static inline f32 length_xy(s128 v)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The part of a whole that a value is. */
static inline f32 part_of(f32 value, f32 whole)
{
	return value / whole;
}

/* The x and y of a direction. */
static inline f32 load_x(const hudViewHeading_t *p)
{
	return vu0_load_f(&p->x);
}

static inline f32 load_y(const hudViewHeading_t *p)
{
	return vu0_load_f(&p->y);
}

/* Moves and scales the player's map: around the player, or so that every shown player fits on it. */
GAME_SECTION(HudRadar_UpdateMap) void HudRadar_UpdateMap(s32 snap)
{
	s32 player_index = GetCurrentCanvas();
	hudViewPlayer_t *hero = GB_GetLocalHeroFromSlot(player_index);
	s32 zoom = GuiMain_GetScreenMode(player_index);
	f32 x, y, scale, angle;

	if (D_00308B80[player_index].selected == -1) {
		if (D_00308B80[player_index].kind == 2 && Level != 41 && Level != 61) {
			f32 speed = hero->vehicle != 0 ? length_xy(hero->vehicle->velocity) : length_xy(hero->velocity);

			speed = part_of(speed, 0.120833337f);
			speed = speed > 1.0f ? 1.0f : speed;
			speed = speed < 0.0f ? 0.0f : speed;
			scale = Lerp___dupe2(D_3D1A00[zoom].low, D_3D1A00[zoom].high, speed);
		} else {
			scale = D_3D1A00[zoom].low;
		}
		angle = FastSubRots(1.57079637f, FastArcTan(load_x(&D_0022A010[player_index]), load_y(&D_0022A010[player_index])));
		x = vec_x(hero->pos);
		y = vec_y(hero->pos);
	} else {
		f32 left = HudRadar_CommonData.x + HudRadar_CommonData.half_width;
		f32 right = HudRadar_CommonData.x - HudRadar_CommonData.half_width;
		f32 top = HudRadar_CommonData.y + HudRadar_CommonData.half_height;
		f32 bottom = HudRadar_CommonData.y - HudRadar_CommonData.half_height;
		f32 width, height;
		f32 window_width, window_height;
		s32 upright, window_upright;
		u8 turned;
		s32 i;

		angle = 0.0f;
		for (i = 0; i < 64; i++) {
			if (HudRadar_ValidSelection(i) || i == D_00308B80[player_index].f18) {
				right = HudRadar_Blips[i].x > right ? HudRadar_Blips[i].x : right;
				left = HudRadar_Blips[i].x < left ? HudRadar_Blips[i].x : left;
				bottom = HudRadar_Blips[i].y > bottom ? HudRadar_Blips[i].y : bottom;
				top = HudRadar_Blips[i].y < top ? HudRadar_Blips[i].y : top;
			}
		}
		width = right - left;
		height = bottom - top;
		width += 100.0f;
		height += 100.0f;
		height *= 1.33333f;
		x = (left + right) * 0.5f;
		y = (top + bottom) * 0.5f;
		GetScale(0x70001, &window_width, &window_height);
		upright = width / height < 1.0f;
		window_upright = window_width / window_height < 1.0f;
		turned = upright ^ window_upright;
		if (turned) {
			f32 swap = width;

			angle = 1.57079637f;
			width = height;
			height = swap;
		}
		if (width / height > window_width / window_height) {
			scale = width / window_width;
		} else {
			scale = height / window_height;
		}
		scale = scale < D_3D1A00[zoom].low ? D_3D1A00[zoom].low : scale;
	}
	if (snap != 0) {
		D_00308B80[player_index].scale = scale;
		D_00308B80[player_index].place.x = x;
		D_00308B80[player_index].place.y = y;
		D_00308B80[player_index].angle = angle;
	} else {
		f32 step;

		if (D_00308B80[player_index].scale < scale) {
			OrganicDelt(&D_00308B80[player_index].scale, &D_00308B80[player_index].speed, scale, 0.5f, 0.5f, 5.0f);
		} else if (D_00308B80[player_index].scale > scale) {
			OrganicDelt(&D_00308B80[player_index].scale, &D_00308B80[player_index].speed, scale, 1.5f, 1.5f, 15.0f);
		}
		HudRadar_SlideTo(&D_00308B80[player_index].place.x, x);
		HudRadar_SlideTo(&D_00308B80[player_index].place.y, y);
		angle = FastSubRots(angle, D_00308B80[player_index].angle);
		step = 0.0f;
		HudRadar_SlideTo(&step, angle);
		D_00308B80[player_index].angle = FastAddRots(D_00308B80[player_index].angle, step);
	}
	GetScale(0x70001, &D_00308B80[player_index].half[0], &D_00308B80[player_index].half[1]);
	D_00308B80[player_index].half[0] *= 0.5f;
	D_00308B80[player_index].half[1] *= 0.5f;
}
