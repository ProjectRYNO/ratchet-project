// GAME_EXTRA_FLAGS: -G16
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/system/level_file_load_update.c. Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

typedef struct entry {
	/* 0x00 */ s32 sector;
	/* 0x04 */ s32 size;
} entry_t;

typedef struct disc {
	/* 0x00 */ u8 pad0[0xcbb4];
	/* 0xcbb4 */ s32 base;
	/* 0xcbb8 */ u8 padCBB8[0xcbc8 - 0xcbb8];
	/* 0xcbc8 */ s32 index_sector;
	/* 0xcbcc */ s32 index_size;
	/* 0xcbd0 */ u8 padCBD0[0xd010 - 0xcbd0];
	/* 0xd010 */ entry_t entries[128];
} disc_t;

typedef struct item {
	/* 0x00 */ s32 id;
	/* 0x04 */ u8 pad4[0x14];
	/* 0x18 */ u8 kind;
	/* 0x19 */ u8 pad19[7];
} item_t;

typedef struct heap {
	/* 0x00 */ u8 pad0[0xac];
	/* 0xac */ s32 end;
} heap_t;

extern disc_t D_001C2040;
extern u32 D_001D229C[];
extern u8 D_0023AB00[];

typedef struct loading {
	/* 0x00 */ s32 step;
	/* 0x04 */ s32 index;
	/* 0x08 */ s32 end;
	/* 0x0c */ s32 data;
} loading_t;

extern loading_t LevelLoadState;
extern s32 D_0021DAA0;
extern s32 g_loadErr;
extern s32 g_LoadMissionIndex;
extern struct {
	s32 kind;
} g_LoadChunk;
extern s32 g_MissionFuncMissionIndex;
extern s32 g_spinSpeed;
extern s32 Level;
extern s32 g_newmissionindex;

extern s32 snd_FlushSoundCommands(void);
extern void Sync(s32);
extern s32 IsLoading(void);
extern void Abort(void);
extern s32 LoadAsync(s32, s32, s32, s32, s32, s32, s32);
extern void FastMemSet(s32, s32, s32);
extern void MF_UpdateProgress(void);
extern s32 MF_GetNextMissionIndex(void);
extern s32 IsSceneLevel(void);
extern void sound_LevelInit(void);
extern void music_LoadCoreBank(void);

/* Whether a level is one of the online levels. */
static inline u8 is_online_level(s32 level)
{
	s32 online = 0;

	if (level == 0 || level >= 40) {
		online = 1;
	}
	return online;
}

/* Runs one step of the loading sequence that reads the level's file index and data; returns 1 when it is finished. */
GAME_SECTION(LoadLevelData) s32 LoadLevelData(void)
{
	s32 i;
	s32 largest;
	s32 size;

	snd_FlushSoundCommands();
	Sync(0);
	if (IsLoading() != 0) {
		D_0021DAA0++;
		if (g_spinSpeed == 1 && D_0021DAA0 > 0x2d0) {
			g_loadErr = g_spinSpeed;
			g_spinSpeed = 0;
			if (LevelLoadState.step < 3)
				LevelLoadState.step--;
			Abort();
		}
		return 0;
	}
	switch (LevelLoadState.step) {
	case 0:
		largest = 0;
		g_LoadMissionIndex = 0;
		g_LoadChunk.kind = 0;
		for (i = 0; i < 128; i++) {
			s32 bytes = D_001C2040.entries[i].size << 11;

			if (largest < bytes) {
				largest = bytes;
			}
		}
		LevelLoadState.end = ((heap_t *)D_0023AB00)->end - 0x100;
		FastMemSet(LevelLoadState.end, 0, 0x100);
		size = (largest + 0xff) & ~0xff;
		LevelLoadState.data = LevelLoadState.end - size;
		FastMemSet(LevelLoadState.data, 0, size);
		size = ((D_001C2040.index_size << 11) + 0xfff) & ~0xfff;
		LevelLoadState.index = LevelLoadState.data - size;
		Sync(1);
		LoadAsync(0, LevelLoadState.index, D_001C2040.index_sector + D_001C2040.base, D_001C2040.index_size, 0, 0, 0);
		LevelLoadState.step++;
		break;
	case 1:
		if (!is_online_level(Level)) {
			u8 *block;

			MF_UpdateProgress();
			g_MissionFuncMissionIndex = MF_GetNextMissionIndex();
			if (g_MissionFuncMissionIndex == -1)
				g_MissionFuncMissionIndex = g_newmissionindex;
			g_newmissionindex = -1;
			block = 0;
			g_LoadMissionIndex = -1;
			g_LoadChunk.kind = 0;
			if (IsSceneLevel() == 0) {
				block = (u8 *)(LevelLoadState.index + *(s32 *)LevelLoadState.index);
				g_LoadMissionIndex = *(s32 *)(block + 0x800);
			}
			if (block != 0 && g_MissionFuncMissionIndex != -1) {
				item_t *item = (item_t *)block + g_MissionFuncMissionIndex;

				g_LoadChunk.kind = item->kind;
				g_LoadMissionIndex = item->id;
			}
			if (g_LoadMissionIndex >= 0) {
				Sync(1);
				LoadAsync(0, LevelLoadState.data, D_001C2040.entries[g_LoadMissionIndex].sector + D_001C2040.base,
							  D_001C2040.entries[g_LoadMissionIndex].size, 0, 0, 0);
			}
		}
		LevelLoadState.step++;
		break;
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
		LevelLoadState.step = 8;
		break;
	case 8:
		sound_LevelInit();
		if (is_online_level(Level))
			music_LoadCoreBank();
		else
			LoadAsync(1, g_LoadMissionIndex, 0, 0, 0, 0, 0);
		LevelLoadState.step++;
		break;
	case 9:
		if (is_online_level(Level)) {
			snd_FlushSoundCommands();
			if (D_001D229C[0] != 0xffffffff)
				LevelLoadState.step++;
		} else {
			LevelLoadState.step++;
		}
		break;
	case 10:
		return 1;
	}
	return 0;
}
