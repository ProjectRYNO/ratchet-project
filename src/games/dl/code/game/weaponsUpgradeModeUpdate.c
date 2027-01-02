// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/menu_preview_update_level_up.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "weaponsVector.h"

typedef struct wpnPlayer {
	/* 0x00 */ u8 pad00[0xa0];
	/* 0xa0 */ s128 position;
	/* 0xb0 */ u8 padB0[0xf0 - 0xb0];
	/* 0xf0 */ s128 fF0;
} wpnPlayer_t;

typedef struct wpnObject {
	/* 0x00 */ u8 pad00[0x20];
	/* 0x20 */ u8 state;
	/* 0x21 */ u8 pad21[0x13];
	/* 0x34 */ u16 flags;
} wpnObject_t;

typedef struct wpnSaved {
	/* 0x00 */ s128 origin;
	/* 0x10 */ s128 matrix[3];
	/* 0x40 */ s128 direction;
} wpnSaved_t;

typedef struct wpnMenuPreview {
	/* 0x00 */ s16 mode;
	/* 0x02 */ s16 duration;
	/* 0x04 */ f32 step;
	/* 0x08 */ s16 item;
	/* 0x0a */ s16 slot;
	/* 0x0c */ u8 fC;
	/* 0x0d */ u8 fD;
	/* 0x0e */ s16 fE;
	/* 0x10 */ s128 position;
	/* 0x20 */ s128 rotation;
	/* 0x30 */ u8 f30;
	/* 0x31 */ u8 active;
	/* 0x32 */ u8 f32;
	/* 0x33 */ u8 f33;
	/* 0x34 */ s16 camera_frames;
	/* 0x36 */ s16 zoom_frames;
	/* 0x38 */ f32 camera_fraction;
	/* 0x3c */ f32 zoom_fraction;
	/* 0x40 */ u8 f40;
	/* 0x41 */ u8 pad41[0xf];
	/* 0x50 */ wpnSaved_t saved;
	/* 0xa0 */ u8 fA0;
	/* 0xa1 */ u8 padA1[3];
	/* 0xa4 */ s32 saved_screen_offset;
	/* 0xa8 */ wpnObject_t *objects[4];
	/* 0xb8 */ s32 args[4];
	/* 0xc8 */ s32 saved_fade_level_0;
	/* 0xcc */ s32 saved_fade_level_1;
	/* 0xd0 */ f32 saved_scene_fade;
} wpnMenuPreview_t;

typedef struct wpnMatrix {
	/* 0x00 */ s128 rows[3];
} wpnMatrix_t;

typedef struct wpnWeaponCamera {
	/* 0x00 */ s128 origin;
	/* 0x10 */ s128 direction;
	/* 0x20 */ s128 matrix[3];
} wpnWeaponCamera_t;

typedef struct wpnCameraState {
	/* 0x00 */ u8 pad000[0x150];
	/* 0x150 */ f32 f150;
	/* 0x154 */ f32 f154;
	/* 0x158 */ f32 f158;
} wpnCameraState_t;

typedef struct wpnViewRenderParams {
	/* 0x00 */ u8 pad000[0xb0];
	/* 0xb0 */ f32 fov_tangent;
	/* 0xb4 */ u8 padB4[0x25c - 0xb4];
	/* 0x25c */ s32 fill_red;
	/* 0x260 */ s32 fill_green;
	/* 0x264 */ s32 fill_blue;
} wpnViewRenderParams_t;

extern wpnMenuPreview_t _WPN_umv;
extern wpnWeaponCamera_t Camera;
extern wpnViewRenderParams_t VC;
extern s32 gFadeVolumes[];
extern s32 pendingScreenMode, prevScreenMode;
extern s32 ScreenMobyLodDistClamp;
extern u32 g_stream_handle;
extern s32 D_2209DC;
extern f32 ScreenFade;
extern s32 pRegistered_PostDraws;
extern s32 pRegistered_FontDraws;
extern s32 pRegistered_ScreenEffectDraws;
extern s32 StreamSys;
typedef struct wpnOverlay {
	/* 0x00 */ s32 countdown;
	/* 0x04 */ u8 drawOverlay;
} wpnOverlay_t;
extern wpnOverlay_t upgradeScreen __asm__("WPN_UpdateCountDown");
extern s32 WPN_fonttimer[];
extern s32 WPN_loopcount[];
s32 WPN_UPGRADE_SOUND_QUEUED GAME_GP_DATA = 0;
s32 WPN_UPGRADE_SOUND_FAILSAFE_TIMER GAME_GP_DATA = 0;
s32 _WPN_UPGRADE_MODE_TRANS_TIMER GAME_GP_DATA = 20;
s32 _WPN_UPGRADE_MODE_OLD_DISP_TIMER GAME_GP_DATA = 25;
s32 _WPN_UPGRADE_MODE_PART_SPLASH GAME_GP_DATA = 40;
s32 _WPN_UPGRADE_MODE_XFORM GAME_GP_DATA = 160;
s32 WPN_startStatus GAME_GP_DATA = 0;
s32 WPN_pwrstart GAME_GP_DATA = 0x4d2;
s32 WPN_pwrend GAME_GP_DATA = 0x11d7;
s32 WPN_scrollTimer GAME_GP_DATA = 0;

extern void Camera_SetFov(s32, s32, s32, f32, f32, f32, f32);
extern void UpdateViewContext(void);
extern void SetupGifPaging(s32);
extern void DoGifPaging(void);
extern void RegisterDrawFunction(void *, void (*)(void), void *);
extern s32 FastDecTimer___dupe2(s16 *);
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern void SetBackgroundColor(s32, s32, s32);
extern s128 Lerp___dupe3(s128, s128, f32);
extern s32 mode_requestChange(s32, s32, s32, s32, s32);
extern s32 GetState(s32 *, s32, s32 *);
extern s32 Start(s32 *, s32);
extern s32 Stop(void *, u32, f32);
extern void SetTfragDistsByFOV(s32);
extern void WPN_DeleteMoby(wpnObject_t *);
extern void WPN_PostFX_Showcase(void);
extern void WPN_PostFX_Screen(void);
extern void WPN_FontScroll(void);
extern void WPN_drawIcon(void);
extern void WPN_ShowcaseGadgets(void);
extern void WPN_UpgradeDrawFx(void);
extern wpnPlayer_t *GB_GetLocalHeroFromSlot(s32);
extern f32 GetGadgetDamageDirectly(s32, s32, s32, s32);
extern s32 GetGadgetPowerDirectly(s32, s32);

/* Joins the two halves of a vector. */
static inline s128 join(s128 xy, s128 zw)
{
	return wordsJoinXyZwOrZero(xy, zw);
}

/* Whether a sound is in its fourth state. */
static inline s32 loaded(s32 id)
{
	s32 status;
	s32 done = 0;

	if (GetState(&StreamSys, id, &status)) {
		done = status == 4;
	}
	return done;
}

/* Copies a vector. */
static inline void set_vec(s128 *out, const s128 *v)
{
	*out = *v;
}

/* Puts the camera back where it was. */
static inline void restore(void)
{
	set_vec(&Camera.origin, &_WPN_umv.saved.origin);
	*(wpnMatrix_t *)Camera.matrix = *(wpnMatrix_t *)_WPN_umv.saved.matrix;
	set_vec(&Camera.direction, &_WPN_umv.saved.direction);
}

/* Turns the camera's angles back to zero. */
static inline void face_forward(wpnCameraState_t *camera)
{
	ScreenFade = camera->f150 = camera->f154 = camera->f158 = 0.0f;
}

/* Moves the camera between the player's eyes and the place it had before. */
static inline s128 between(s128 to, s128 from, f32 angle)
{
	return Lerp___dupe3(to, from, (1.0f - FastCos(angle)) * 0.5f);
}

/* While the camera was moved, brings it one step nearer to where it belongs. */
static inline void ease_camera(wpnPlayer_t *player)
{
	if (_WPN_umv.fA0) {
		s128 *place = &Camera.origin;
		s128 eye = player->fF0;

		eye = vu0_add_z(eye, wordsFromFloat(vec_z(eye) - vu0_lane_z(player->position)));
		*place = between(eye, _WPN_umv.saved.origin, _WPN_umv.duration * 3.14159274f / _WPN_UPGRADE_MODE_TRANS_TIMER);
	}
}

/* Runs the weapon level-up screen: loads it, shows the weapon, moves through its parts and puts the camera back. */
GAME_SECTION(WPN_UpgradeModeUpdate) void WPN_UpgradeModeUpdate(wpnPlayer_t *player)
{
	s32 item;
	s32 slot;
	s32 next;

	SetupGifPaging(0);
	if (player == 0) {
		player = GB_GetLocalHeroFromSlot(0);
	}
	item = _WPN_umv.item;
	slot = _WPN_umv.slot;
	next = slot + 1;
	WPN_pwrstart = GetGadgetDamageDirectly(item, slot, 0, 1) * 100.0f;
	WPN_pwrend = GetGadgetDamageDirectly(item, next, 0, 1) * 100.0f;
	WPN_pwrstart = GetGadgetPowerDirectly(item, slot);
	WPN_pwrend = GetGadgetPowerDirectly(item, next);
	if (_WPN_umv.objects[0] != 0 && _WPN_umv.objects[0]->state != 0xfe && _WPN_umv.objects[0]->state != 0xfd && _WPN_umv.mode > 0) {
		if (_WPN_umv.f32) {
			_WPN_umv.zoom_frames++;
		} else if (FastDecTimer___dupe2(&_WPN_umv.zoom_frames)) {
			_WPN_umv.f32 = 1;
		}
		if (_WPN_umv.zoom_frames >= 20) {
			_WPN_umv.f32 = 0;
		}
		_WPN_umv.zoom_fraction = _WPN_umv.zoom_frames / 20.0f;
		if (FastDecTimer___dupe2(&_WPN_umv.camera_frames) == 0) {
			_WPN_umv.camera_fraction = _WPN_umv.camera_frames / 132.0f;
			upgradeScreen.drawOverlay = 0;
			RegisterDrawFunction(&pRegistered_PostDraws, WPN_PostFX_Showcase, _WPN_umv.objects[0]);
		} else {
			upgradeScreen.drawOverlay = 1;
			RegisterDrawFunction(&pRegistered_PostDraws, WPN_PostFX_Screen, _WPN_umv.objects[0]);
		}
		RegisterDrawFunction(&pRegistered_FontDraws, WPN_FontScroll, 0);
		if (next < 10) {
			RegisterDrawFunction(&pRegistered_PostDraws, WPN_drawIcon, 0);
		}
	}
	switch (_WPN_umv.mode) {
	case 0:
		if (FastDecTimer___dupe2(&_WPN_umv.duration) && (WPN_UPGRADE_SOUND_QUEUED == 0 || loaded(g_stream_handle) || WPN_UPGRADE_SOUND_FAILSAFE_TIMER++ >= 19)) {
			s128 x, y, z;

			if (loaded(g_stream_handle) && WPN_UPGRADE_SOUND_QUEUED != 0) {
				Start(&StreamSys, g_stream_handle);
				WPN_UPGRADE_SOUND_QUEUED = 0;
			}

			WPN_UPGRADE_SOUND_FAILSAFE_TIMER = 0;
			_WPN_umv.saved_screen_offset = D_2209DC;
			_WPN_umv.mode = 1;
			D_2209DC = 0;
			z = vu0_rotated_axis();
			Camera.matrix[2] = z;
			y = vu0_rotate_lanes(z);
			Camera.matrix[1] = y;
			x = vu0_rotate_lanes(y);
			Camera.origin = vu0_set_xyz(Camera.origin, join(vu0_pair_const_q(0x41c80000, 0x41c80000), vu0_pair_const_q(0x44610000, 0)));
			Camera.matrix[0] = x;
			face_forward((wpnCameraState_t *)((u8 *)&Camera - 0x140));
			_WPN_umv.fE = 0;
			_WPN_umv.duration = _WPN_UPGRADE_MODE_OLD_DISP_TIMER;
			_WPN_umv.step = 1.0f / _WPN_UPGRADE_MODE_OLD_DISP_TIMER;
			VC.fov_tangent = FastSin(0.55501467f) / FastCos(0.55501467f);
			UpdateViewContext();
			{
				s32 i;

				for (i = 0; i < 4; i++) {
					wpnObject_t *object = _WPN_umv.objects[i];

					if (object != 0 && object->state != 0xfe && object->state != 0xfd) {
						object->flags &= ~0x41;
					}
				}
			}
		} else {
			ease_camera(player);
			RegisterDrawFunction(&pRegistered_ScreenEffectDraws, WPN_UpgradeDrawFx, 0);
		}
		break;
	case 1:
		WPN_ShowcaseGadgets();
		if (FastDecTimer___dupe2(&_WPN_umv.duration)) {
			_WPN_umv.mode = 2;
			_WPN_umv.duration = _WPN_UPGRADE_MODE_PART_SPLASH;
			_WPN_umv.step = 1.0f / _WPN_UPGRADE_MODE_PART_SPLASH;
			_WPN_umv.f30 = 0;
			_WPN_umv.f40 = 0;
		} else {
			RegisterDrawFunction(&pRegistered_ScreenEffectDraws, WPN_UpgradeDrawFx, 0);
		}
		break;
	case 2:
		WPN_ShowcaseGadgets();
		if (FastDecTimer___dupe2(&_WPN_umv.duration)) {
			_WPN_umv.duration = 2;
			_WPN_umv.step = 1.0f / 2;
			_WPN_umv.mode = 3;
		}
		break;
	case 3:
		WPN_ShowcaseGadgets();
		if (FastDecTimer___dupe2(&_WPN_umv.duration)) {
			_WPN_umv.duration = 12;
			_WPN_umv.step = 1.0f / 12;
			_WPN_umv.mode = 4;
		}
		break;
	case 4:
		WPN_ShowcaseGadgets();
		if (FastDecTimer___dupe2(&_WPN_umv.duration)) {
			_WPN_umv.mode = 5;
			_WPN_umv.duration = _WPN_UPGRADE_MODE_XFORM;
			_WPN_umv.step = 1.0f / _WPN_UPGRADE_MODE_XFORM;
		}
		break;
	case 5:
		WPN_ShowcaseGadgets();
		if (FastDecTimer___dupe2(&_WPN_umv.duration)) {
			_WPN_umv.mode = 6;
			_WPN_umv.duration = _WPN_UPGRADE_MODE_TRANS_TIMER;
			_WPN_umv.step = 1.0f / _WPN_UPGRADE_MODE_TRANS_TIMER;
		}
		break;
	case 6:
		WPN_ShowcaseGadgets();
		if (FastDecTimer___dupe2(&_WPN_umv.duration)) {
			_WPN_umv.duration = 0;
			_WPN_umv.step = 1.0f / _WPN_UPGRADE_MODE_TRANS_TIMER;
			_WPN_umv.fE = 1;
			{
				s32 i;

				for (i = 0; i < 4; i++) {
					if (_WPN_umv.objects[i] != 0 && _WPN_umv.objects[i]->state != 0xfe && _WPN_umv.objects[i]->state != 0xfd) {
						WPN_DeleteMoby(_WPN_umv.objects[i]);
						_WPN_umv.objects[i] = 0;
					}
				}
			}
			{
				s32 i;

				for (i = 3; i >= 0; i--) {
					_WPN_umv.objects[i] = 0;
				}
			}
			Stop(&StreamSys, g_stream_handle, 0.0f);
			restore();
			ScreenFade = _WPN_umv.saved_scene_fade;
			gFadeVolumes[0] = _WPN_umv.saved_fade_level_0;
			gFadeVolumes[1] = _WPN_umv.saved_fade_level_1;
			D_2209DC = _WPN_umv.saved_screen_offset;
			Camera_SetFov(0, 0, 3, 1.11002934f, 0.005f, 0.2f, 0.0f);
			ScreenMobyLodDistClamp = 0xe0;
			SetTfragDistsByFOV(1);
			_WPN_umv.mode = 7;
		} else {
			RegisterDrawFunction(&pRegistered_ScreenEffectDraws, WPN_UpgradeDrawFx, 0);
		}
		break;
	case 7:
		{
			s32 i;

			for (i = 0; i < 5; i++) {
				WPN_fonttimer[i] = 0;
				WPN_loopcount[i] = 0;
			}
		}
		WPN_startStatus = 0;
		WPN_scrollTimer = 0;
		ease_camera(player);
		if (_WPN_umv.duration++ >= _WPN_UPGRADE_MODE_TRANS_TIMER) {
			restore();
			pendingScreenMode = prevScreenMode;
			mode_requestChange(0, 2, 0, 0, 0);
			SetBackgroundColor(VC.fill_red, VC.fill_green, VC.fill_blue);
		} else {
			RegisterDrawFunction(&pRegistered_ScreenEffectDraws, WPN_UpgradeDrawFx, 0);
		}
		break;
	}
	DoGifPaging();
}
