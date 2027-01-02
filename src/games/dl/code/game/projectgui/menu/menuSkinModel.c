// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/menus/skin_menu_create_model.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "../guiVu.h"

typedef struct menuSkinModelAnimSequence {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ u8 frame_count;
} menuSkinModelAnimSequence_t;

typedef struct menuSkinModelMobyClass {
	/* 0x00 */ u8 pad00[0x48];
	/* 0x48 */ menuSkinModelAnimSequence_t *sequences[0];
} menuSkinModelMobyClass_t;

typedef struct menuSkinModelMoby {
	/* 0x00 */ u8 pad00[0x23];
	/* 0x23 */ u8 alpha;
	/* 0x24 */ menuSkinModelMobyClass_t *moby_class;
	/* 0x28 */ u8 pad28[0x4c];
	/* 0x74 */ u16 f74;
} menuSkinModelMoby_t;

typedef struct menuSkinModelSkinMenu {
	/* 0x00 */ u8 pad0000[0x13a8];
	/* 0x13a8 */ f32 slide_step;
	/* 0x13ac */ s32 slide_steps;
	/* 0x13b0 */ u8 pad13B0[0x10];
	/* 0x13c0 */ s32 anim_tracks[4];
	/* 0x13d0 */ s32 track_frames;
	/* 0x13d4 */ s32 track_index;
	/* 0x13d8 */ s32 f13D8;
	/* 0x13dc */ s32 f13DC;
	/* 0x13e0 */ u8 f13E0;
} menuSkinModelSkinMenu_t;

extern menuSkinModelSkinMenu_t MenuSkinScreen_CommonData;
extern u8 bootSettings[];
extern s16 HeroSave[];
extern s32 g_gameType;
extern s32 g_gameRules;
extern void Moby2dReset(void);
extern void Moby2dSetWindow(s32, s32, s32, s32);
extern menuSkinModelMoby_t *Moby2dCreate(s32, s32, const s128 *);
extern void MobyTransitionSequence(void *, void *, s32, f32, s32);
extern void MB_SetMobyTeamTex(menuSkinModelMoby_t *, s32);
extern void UpdateMobyAnim(menuSkinModelMoby_t *);
extern void AnimEvaluateResolve(menuSkinModelMoby_t *);
extern void PostUpdateMoby(menuSkinModelMoby_t *);
extern void SwitchMobyToCoOpArmor(menuSkinModelMoby_t *);
extern void SwitchArmor2(s32);

/* Sets up the view and the menu's model, in the place for a normal or a wide screen, and in one state a second model. */
GAME_SECTION(MenuSkinScreen_Setup2dMoby) void MenuSkinScreen_Setup2dMoby(void)
{
	s128 place, xy, zw;
	menuSkinModelMoby_t *model;
	s32 track;

	MenuSkinScreen_CommonData.anim_tracks[0] = 0;
	MenuSkinScreen_CommonData.anim_tracks[1] = 1;
	MenuSkinScreen_CommonData.anim_tracks[2] = 2;
	MenuSkinScreen_CommonData.f13D8 = 3;
	MenuSkinScreen_CommonData.f13DC = 10;
	MenuSkinScreen_CommonData.track_index = 0;
	MenuSkinScreen_CommonData.f13E0 = 0;
	Moby2dReset();
	Moby2dSetWindow(0x19, 0xc5, 0x32, 0x16b);
	zw = vu0_pair_const_q(0xbf19999a, 0);
	place = vu0_join(vu0_pair_const_q(0xc0000000, 0), zw);
	if (bootSettings[0xb3] != 0) {
		s128 x = vu0_pair_const_q(0xc0266666, 0);

		place = vu0_join(x, vu0_pair_const_q(0xbf266666, 0));
	}
	model = Moby2dCreate(0, 0x23f7, &place);
	track = MenuSkinScreen_CommonData.anim_tracks[MenuSkinScreen_CommonData.track_index];
	MobyTransitionSequence(model, model->moby_class->sequences[track], track, 0.0f, 0);
	MenuSkinScreen_CommonData.track_frames = model->moby_class->sequences[track]->frame_count;
	model->alpha = 0x80;
	model->f74 |= 0x1003;
	MB_SetMobyTeamTex(model, 1);
	UpdateMobyAnim(model);
	AnimEvaluateResolve(model);
	PostUpdateMoby(model);
	if (g_gameType == 0 && g_gameRules == 1) {
		s128 second;
		const s128 *at = &second;

		f32 up = 1.0f;

		xy = vu0_xy_mixed(-2.0f, up);
		second = vu0_join(xy, zw);
		if (bootSettings[0xb3] != 0) {
			s128 x = vu0_xy_mixed(-2.6f, up);

			second = vu0_join(x, vu0_pair_const_q(0xbf266666, 0));
		}
		model = Moby2dCreate(1, 0x23f7, at);
		SwitchMobyToCoOpArmor(model);
		SwitchArmor2(HeroSave[9]);
		model->f74 |= 0x1003;
		MobyTransitionSequence(model, model->moby_class->sequences[MenuSkinScreen_CommonData.track_index], MenuSkinScreen_CommonData.track_index, 0.0f, 0);
		MB_SetMobyTeamTex(model, 0);
		model->alpha = 0;
		UpdateMobyAnim(model);
		AnimEvaluateResolve(model);
		PostUpdateMoby(model);
		MenuSkinScreen_CommonData.slide_step = 0.1f;
		MenuSkinScreen_CommonData.slide_steps = 10;
	}
}
