// GAME_EXTRA_FLAGS: -G16 -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/system/level_change_begin.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "effectsCommonVector.h"

typedef struct streamedBankState {
	/* 0x00 */ s32 bank0_id;
	/* 0x04 */ s32 bank0_buffer;
	/* 0x08 */ s32 pad8[6];
	/* 0x20 */ s32 bank1_id;
	/* 0x24 */ s32 bank1_buffer;
	/* 0x28 */ s32 pad28[6];
	/* 0x40 */ s32 bank2_id;
	/* 0x44 */ s32 pad44[5];
	/* 0x58 */ s32 bank3_id;
	/* 0x5c */ s32 pad5C[5];
	/* 0x70 */ s32 bank4_id;
} streamedBankState_t;
typedef struct playerProgress {
	/* 0x00 */ u8 pad0[0x12];
	/* 0x12 */ s16 f12;
	/* 0x14 */ u8 pad14[0x20];
	/* 0x34 */ s16 f34;
} playerProgress_t;
typedef struct options {
	/* 0x00 */ u32 pad0 : 2;
	/* 0x00 */ u32 f2 : 1;
} options_t;
typedef struct memoryLayout {
	/* 0x00 */ u8 pad0[0xac];
	/* 0xac */ s32 top_ptr;
	/* 0xb0 */ s32 streamed_bank0_buffer;
	/* 0xb4 */ s32 streamed_bank1_buffer;
	/* 0xb8 */ s32 fB8;
} memoryLayout_t;
typedef struct collHit {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ u32 flags;
} collHit_t;
typedef struct soundSystem {
	/* 0x00 */ u8 pad0[0x90];
	/* 0x90 */ s32 bank_handles[0x84];
} soundSystem_t;
typedef struct levelChangeState {
	/* 0x00 */ s16 f0;
	/* 0x02 */ s16 f2;
	/* 0x04 */ u8 pad4[8];
	/* 0x0c */ s16 fC;
	/* 0x0e */ s16 transition_type;
	/* 0x10 */ u8 pad10[4];
	/* 0x14 */ s32 f14;
} levelChangeState_t;
typedef struct rule {
	/* 0x00 */ s16 from;
	/* 0x02 */ s16 to;
	/* 0x04 */ s32 type;
	/* 0x08 */ s32 a;
	/* 0x0c */ s32 b;
} rule_t;
typedef struct levelChangeType {
	/* 0x00 */ s32 id;
	/* 0x04 */ void (*begin_callback)(s32, s32);
	/* 0x08 */ s32 f8;
	/* 0x0c */ s32 fC;
	/* 0x10 */ void (*f10)(void);
	/* 0x14 */ s32 f14;
} levelChangeType_t;
typedef struct viewRenderParams {
	/* 0x00 */ u8 pad0[0x228];
	/* 0x228 */ f32 fog_near;
	/* 0x22c */ f32 fog_far;
	/* 0x230 */ u8 pad230[8];
	/* 0x238 */ f32 fog_near_amount;
	/* 0x23c */ f32 fog_far_amount;
	/* 0x240 */ u8 pad240[0x10];
	/* 0x250 */ s32 fog_red;
	/* 0x254 */ s32 fog_green;
	/* 0x258 */ s32 fog_blue;
} viewRenderParams_t;

extern streamedBankState_t ArmorLoad;
extern playerProgress_t HeroSave;
extern s32 MoviesPlayedRecord[];
static inline long bit_of(unsigned long x, int n) { return (x >> n) & 1; }

extern u8 D_171BA4[];
extern memoryLayout_t D_0023AB00;
extern collHit_t CollOutput;
extern soundSystem_t Sound;
extern levelChangeState_t Space;
extern rule_t D_3DB8B0[];
extern s32 D_3DB820[][6];
extern viewRenderParams_t VC;
extern s128 D_229E50[];
extern s32 OcclVisibility[];
extern u8 D_0023AB10[];
extern char D_3DB7E0[];
extern u8 Music[];
extern s32 g_gameType;
extern s32 pendingGameMode;
extern s32 gameMode;
extern s32 Level;
extern s32 g_newlevelnum;
extern s8 D_2209B4;
extern s32 g_preload_landstalker_texture;
extern s32 D_21DD5C;
extern s32 LevelLoadState;
extern s32 LevelSounds;
extern u8 LevelFogR;
extern u8 LevelFogG;
extern u8 LevelFogB;
extern f32 LevelFogNearDist;
extern f32 LevelFogFarDist;
extern f32 LevelFogNearIntensity;
extern f32 LevelFogFarIntensity;

extern void FastMemSet(void *, s32, s32);
extern void mode_requestChange(s32, s32, s32, s32, s32);
extern void mode_doChange(void);
extern s32 Transition_GetLevelTo(void);
extern s32 ConvertLevelIndex(s32);
extern s32 *GetLevelDef(s32);
extern char *msg_string(s32);
extern char *strncpy(char *, char *, s32);
extern void Transition_DoMovieMpeg(void);
extern void InitMemSlots(void);
extern void LoadArmor(s32, s32);
extern void LoadBotTextures(u8);
extern s32 Transition_GetLandStalkerTexture(s32);
extern void LoadLandStalkerTextures(s32);
extern s32 Transition_GetDropshipTexture(s32);
extern void LoadDropshipTextures(s32);
extern void MobyResetAnimLayerCache(void);
extern void FlushCache(s32);
extern void snd_SetReverbEx(s32, s32, s32, s32, s32);
extern void snd_SendCache(void);
extern void snd_FlushSoundCommands(void);
extern void sound_StopAllSounds(void);
extern void VoiceProcess(void);
extern void nwUpdate__Fv(void);
extern void music_Stop(void);
extern void snd_UnloadBank(s32);
extern void snd_ResolveBankXREFS(void);
extern void SetBackgroundColor(s32, s32, s32);
extern void wad_GetLevelHeaders(s32, void *);
extern void Transition_SetupMidSceneOrMovie(void);
extern void Transition_DefaultDraw(void);

s32 g_SpaceScene = 0;
s32 g_LevelTransitions_LevelFrom = 1;
s32 g_LevelTransitions_LevelTo = 1;
s32 D_220948 = 0;
s32 D_22094C = 0;
void (*D_220934)(s32, s32) = 0;
s32 D_220938 = 0;
s32 D_22093C = 0;
void (*D_220940)(void) = 0;
s32 D_220944 = 0;

// Starts a level change: picks the transition type for the level pair and installs its callbacks.
/* Changes from the level in `Level` to the one in `g_newlevelnum`: loads the new one's settings, frees the open handles and picks
 * the routines of the change by the first rule in `D_3DB8B0` that fits both. */
GAME_SECTION(Transition_Pre) s32 Transition_Pre(void)
{
	s32 i;
	s32 old;
	s32 from;
	s32 to;
	s32 index;
	s32 size;
	s32 t;
	s32 id;
	rule_t *rule;
	s32 *type;

	FastMemSet(OcclVisibility, -1, 0x80);
	if (g_gameType == 1) {
		mode_requestChange(6, 2, 0, 0, 0);
		mode_doChange();
	} else {
		gameMode = 6;
		D_2209B4 = 0;
		if (g_newlevelnum == 1 || g_newlevelnum == 0x15) {
			if (!bit_of(MoviesPlayedRecord[0], 2)) {
				{ s32 *e = GetLevelDef(ConvertLevelIndex(Transition_GetLevelTo())); strncpy(D_3DB7E0, msg_string(e[1]), 0x40); }
				pendingGameMode = 6;
				g_SpaceScene = 2;
				Transition_DoMovieMpeg();
				D_2209B4 = 1;
				pendingGameMode = -2;
				g_SpaceScene = 0;
			}
		}
		if ((u32)(g_newlevelnum - 1) < 0x27) {
			old = Level;
			Level = g_newlevelnum;
			InitMemSlots();
			Level = old;
			ArmorLoad.bank0_buffer = D_0023AB00.streamed_bank0_buffer;
			if (ArmorLoad.bank0_id != HeroSave.f12) {
				LoadArmor(HeroSave.f12, 0);
			}
			if (g_newlevelnum >= 0x14) {
				ArmorLoad.bank1_buffer = D_0023AB00.streamed_bank1_buffer;
				if (ArmorLoad.bank1_id != 5) {
					LoadArmor(HeroSave.f34, 1);
				}
			} else {
				ArmorLoad.bank1_id = -1;
				D_0023AB00.top_ptr = D_0023AB00.streamed_bank0_buffer;
				ArmorLoad.bank1_buffer = 0;
			}
			if (ArmorLoad.bank2_id != D_171BA4[0]) {
				LoadBotTextures(D_171BA4[0]);
			}
			t = Transition_GetLandStalkerTexture(g_newlevelnum);
			g_preload_landstalker_texture = t;
			if (ArmorLoad.bank3_id != t) {
				LoadLandStalkerTextures(t);
			}
			t = Transition_GetDropshipTexture(g_newlevelnum);
			D_21DD5C = t;
			if (ArmorLoad.bank4_id != t) {
				LoadDropshipTextures(t);
			}
		} else {
			ArmorLoad.bank0_id = -1;
			ArmorLoad.bank1_id = -1;
			ArmorLoad.bank0_buffer = 0;
			ArmorLoad.bank1_buffer = 0;
		}
	}
	CollOutput.flags |= 0x80000000;
	if (g_gameType == 0) {
		MobyResetAnimLayerCache();
	}
	FlushCache(0);
	snd_SetReverbEx(2, 0, 0, 0, 0);
	snd_SendCache();
	snd_FlushSoundCommands();
	sound_StopAllSounds();
	if (g_gameType == 1) {
		VoiceProcess();
		nwUpdate__Fv();
	}
	music_Stop();
	Music[7] = 1;
	{
		soundSystem_t *h = &Sound;
		s32 *p = h->bank_handles;
		for (i = 0; i < 0x84; i++, p++) {
			if (*p != 0) {
				snd_UnloadBank(*p);
				snd_ResolveBankXREFS();
				LevelSounds = 0;
				*p = 0;
			}
		}
	}
	from = Level;
	to = g_newlevelnum;
	Space.transition_type = -1;
	Space.f2 = -1;
	Space.f14 = -1;
	Space.fC = 0;
	Space.f0 = 0;
	rule = D_3DB8B0;
	g_SpaceScene = 0;
	g_LevelTransitions_LevelFrom = from;
	g_LevelTransitions_LevelTo = to;
	rule = D_3DB8B0;
	i = 0;
	do {
		if (rule->from == -1 && rule->to == to) break;
		if (rule->from == from) {
			if (rule->to == -1) break;
			if (rule->to == to) break;
		}
		i++;
		rule++;
	} while (i < 0x66);
	index = 0;
	D_22094C = 0;
	D_220948 = 0;
	if (i < 0x66) {
		D_22094C = rule->b;
		D_220948 = rule->a;
		index = rule->type;
	}
	type = D_3DB820[index];
	D_220934 = 0;
	D_220938 = 0;
	D_22093C = 0;
	D_220940 = Transition_DefaultDraw;
	D_220944 = 0;
	if (type[1]) D_220934 = (void (*)(s32, s32))type[1];
	if (type[2]) D_220938 = type[2];
	if (type[3]) D_22093C = type[3];
	if (type[4]) D_220940 = (void (*)(void))type[4];
	if (type[5]) D_220944 = type[5];
	VC.fog_blue = 0x10;
	VC.fog_red = 0;
	VC.fog_green = 0;
	VC.fog_near = 0.0f;
	VC.fog_far = 524288.0f;
	VC.fog_near_amount = 255.0f;
	VC.fog_far_amount = 128.0f;
	id = type[0];
	Space.transition_type = id;
	LevelFogR = VC.fog_red;
	LevelFogG = VC.fog_green;
	LevelFogB = VC.fog_blue;
	LevelFogNearDist = VC.fog_near;
	LevelFogFarDist = 524288.0f;
	LevelFogNearIntensity = 255.0f;
	LevelFogFarIntensity = 128.0f;
	SetBackgroundColor(0, 0, 0);
	D_229E50[0] = 0;
	D_229E50[0] = vu0_set_z(D_229E50[0], vu0_const_x(0xbf800000));
	size = 0;
	if (g_newlevelnum == 0 || (g_gameType == 1 && g_newlevelnum != -1)) {
		size = 0x200000;
	}
	D_0023AB00.top_ptr = D_0023AB00.fB8 = (D_0023AB00.top_ptr - size) & ~0x3f;
	CollOutput.flags |= 0x80000000;
	Level = g_newlevelnum;
	LevelLoadState = 0;
	wad_GetLevelHeaders(g_newlevelnum, D_0023AB10 + 0xf0);
	if (g_gameType == 1) {
		VoiceProcess();
		nwUpdate__Fv();
	}
	Transition_SetupMidSceneOrMovie();
	if (D_220934 != 0) {
		D_220934(D_220948, D_22094C);
	}
	return 1;
}
