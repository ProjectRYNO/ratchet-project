// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf0
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/system/transition_scene_begin_message.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootMessageScreen {
	/* 0x00 */ s32 buffer;
	/* 0x04 */ u8 pad4[0xc];
	/* 0x10 */ char title[0x40];
	/* 0x50 */ u8 advance_done;
	/* 0x51 */ u8 is_ending;
} bootMessageScreen_t;

typedef struct bootList {
	/* 0x00 */ s32 count;
	/* 0x04 */ s32 items[5];
} bootList_t;

typedef struct bootLevelInfo {
	/* 0x00 */ s32 f0;
	/* 0x04 */ s32 text_id;
} bootLevelInfo_t;

typedef struct bootMemoryLayout {
	/* 0x00 */ u8 pad0[0xa8];
	/* 0xa8 */ s32 heap_ptr;
} bootMemoryLayout_t;

extern s32 Transition_GetLevelTo(void);
extern void Transition_SetKeepLastFrame(s32);
extern s32 ConvertLevelIndex(s32);
extern bootLevelInfo_t *GetLevelDef(s32);
extern char *strncpy(char *, const char *, u32);
extern char *msg_string(s32);
extern void Transition_LoadWad(s32, s32);
extern void Transition_LoadSounds(s32, bootList_t *);
extern void Transition_SetupMovieIds(s32, s32 *, s32);
extern void Transition_LoadPlanetTex(s32, s32 *, s32);
extern s32 Transition_GetMovieId(void);
extern void Transition_SetupFirstMovie(s32);
extern void Transition_InitMobys(void (*)(void));
extern void TransitionSpace_ResetParticles(void);
extern void TransitionSpace_InitMoby(void);

u8 D_2209B4 GAME_GP_DATA = 0;
extern s32 screenMode;
extern s32 D_221F44;
extern s16 D_1DFC4A[];
extern bootMessageScreen_t g_TransitionData_Space;
extern u8 D_3DB7E0[];
extern bootList_t TransitionSpace_MovieIds;
extern bootList_t TransitionSpace_Level1MovieIds;
extern bootMemoryLayout_t D_0023AB00;
extern s128 D_23F800[4];

/* Open the message screen: take its text, send the item lists, reserve its memory and set the corners it is drawn with. */
GAME_SECTION(TransitionPre_Space) s32 TransitionPre_Space(void)
{
	s32 size;
	s32 id;
	s32 base;
	bootLevelInfo_t *entry;
	s128 *corners;
	s128 low, wide, tall, tail, left;

	screenMode = 0;
	g_TransitionData_Space.advance_done = 0;
	g_TransitionData_Space.is_ending = 0;
	id = Transition_GetLevelTo();
	Transition_SetKeepLastFrame(1);
	entry = GetLevelDef(ConvertLevelIndex(id));
	if (D_2209B4) {
		if (D_3DB7E0[0])
			strncpy(g_TransitionData_Space.title, (char *)D_3DB7E0, 0x40);
	} else {
		strncpy(g_TransitionData_Space.title, msg_string(entry->text_id), 0x40);
	}
	Transition_LoadWad(1, 0);
	Transition_LoadSounds(5, &TransitionSpace_MovieIds);
	if (D_2209B4)
		Transition_SetupMovieIds(4, TransitionSpace_Level1MovieIds.items, TransitionSpace_Level1MovieIds.count);
	else
		Transition_SetupMovieIds(4, TransitionSpace_MovieIds.items, TransitionSpace_MovieIds.count);
	base = D_0023AB00.heap_ptr;
	Transition_LoadPlanetTex(id, &size, base);
	g_TransitionData_Space.buffer = base;
	base += size;
	D_0023AB00.heap_ptr = base;
	D_221F44 = 0x2a2828;
	corners = D_23F800;
	low = vu0_pair_const_q(0xbf000000, 0);
	wide = vu0_pair_const_q(0x3f19999a, 0x3f19999a);
	tall = vu0_pair_const_q(0x3f4ccccd, 0x3f4ccccd);
	tail = vu0_pair_const_q(0x3f4ccccd, 0xbecccccd);
	left = vu0_pair_const_q(0xbf19999a, 0xbf19999a);
	corners[0] = pcpyld_asm(tail, tall);
	corners[1] = pcpyld_asm(low, left);
	corners[2] = pcpyld_asm(vu0_pair_const_q(0x3f19999a, 0xbecccccd), wide);
	corners[3] = pcpyld_asm(low, wide);
	Transition_SetupFirstMovie(Transition_GetMovieId());
	Transition_InitMobys(TransitionSpace_InitMoby);
	TransitionSpace_ResetParticles();
	D_1DFC4A[0] = 1;
	return 1;
}
