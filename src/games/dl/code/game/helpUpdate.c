// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/message_update.c. Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
/* Adapted from the PAL subtitle update in merged src/pal/game/ui/hud/message_update.c.
 * NTSC-U uses eight duration ticks per character rather than the PAL rate. */

typedef struct helpMessageRecord {
	/* 0x00 */ u16 play_count;
	/* 0x02 */ u8 pad2[2];
	/* 0x04 */ u32 last_played_stamp;
	/* 0x08 */ u32 level_bits;
} helpMessageRecord_t;

extern helpMessageRecord_t HelpDataMessages[];
extern u8 *g_Hero[];
enum { PLAYER_SLOT_COUNT = 10 };

typedef struct helpState {
	/* 0x00 */ s32 mode;
	/* 0x04 */ s32 age;
	/* 0x08 */ s32 id;
	/* 0x0c */ s32 index;
	/* 0x10 */ s32 line;
	/* 0x14 */ s32 record;
	/* 0x18 */ s32 field18;
	/* 0x1c */ u32 handle;
	/* 0x20 */ s16 wait;
	/* 0x22 */ s16 duration;
	/* 0x24 */ s16 delay;
	/* 0x26 */ u8 active;
	/* 0x27 */ u8 pending;
} helpState_t;

typedef struct helpEvent {
	/* 0x00 */ s32 id : 16;
	/* 0x00 */ s32 record : 14;
	/* 0x00 */ s32 rank : 2;
	/* 0x04 */ void *source;
	/* 0x08 */ f32 x;
	/* 0x0c */ f32 y;
	/* 0x10 */ f32 nearDist;
	/* 0x14 */ f32 farDist;
} helpEvent_t;

typedef struct helpQueue {
	/* 0x00 */ s16 tail;
	/* 0x02 */ s16 head;
	/* 0x04 */ s16 count;
	/* 0x06 */ s16 pad;
	/* 0x08 */ helpEvent_t events[16];
} helpQueue_t;

typedef struct helpMessage {
	/* 0x00 */ char *text;
	/* 0x04 */ s16 id;
	/* 0x06 */ s16 normal;
	/* 0x08 */ s16 single;
	/* 0x0a */ s16 special;
	/* 0x0c */ u16 sound;
	/* 0x0e */ u16 pad;
} helpMessage_t;

typedef struct helpOptions {
	/* 0x00 */ u8 pad0[4];
	/* 0x04 */ u8 sound;
	/* 0x05 */ u8 text;
	/* 0x06 */ u8 pad6[0xa2];
	/* 0xa8 */ u8 layout;
} helpOptions_t;

typedef struct helpSlot {
	/* 0x00 */ s32 kind;
	/* 0x04 */ u8 pad[0x18];
} helpSlot_t;

extern helpState_t Help[];
extern helpQueue_t HelpQueue;
extern helpOptions_t bootSettings;
extern s32 gameMode, Level;
extern u32 TotalPlayTime;

extern helpMessage_t *HelpMsgs;
extern helpSlot_t tri_mode[];

extern s32 FastDecTimer___dupe2(s16 *);
extern void Help_StopVoice(void);
extern void Help_SetState(s32);
extern u32 HelpQueue_GetNextIndex(void);
extern s32 Help_FindIndex(s32);
extern void HelpQueue_Advance(void);
extern s32 Help_DoAddToHelpLogException(s32);
extern s32 Help_AddToLog(s32);
extern void GetLocs(s32, s32, s32, s32 *, s32 *, s32);
extern u32 Play___dupe2(s32, s32, s32, void *, u32);
extern s32 SetMinMaxVolume(f32, f32, void *, u32);
extern s32 SetMinMaxRange(s32, s32, f32, f32);
extern s32 strlen(char *);
extern s32 HelpQueue_IsEmpty(void);
extern s32 MB_SetTmode(s32, s32, s32);
extern s32 Help_MessageCancelled(void);
extern s32 Help_MessageCompleted(void);
extern void Help_ShutDown(void);
extern void Help_Resume(void);

static inline void updateRecord(s32 record) {
	helpMessageRecord_t *base = HelpDataMessages;
	helpMessageRecord_t *rec = base + record;
	u32 current;

	if (rec->play_count <= 0xfffe) rec->play_count++;
	current = TotalPlayTime;
	if (rec->last_played_stamp < current) rec->last_played_stamp = current;
	rec->level_bits = rec->level_bits | (1 << ((Level - 1) % 20)) | 0x80000000;
}

extern s32 g_gameType, g_gameRules;
extern s32 StreamSys;

/* Per-frame update of the queued messages: takes the next one, picks its variant, starts its
   voice and subtitle, and ends it when its sound or timer is done. */
GAME_SECTION(Help_Update) void Help_Update(void)
{
	if (!Help[0].active) {
		if (FastDecTimer___dupe2(&Help[0].wait)) {
			Help[0].active = 1;
		}
		return;
	}
	if (gameMode != 0 && gameMode != 4) return;
	if (!bootSettings.sound) Help_StopVoice();
	Help[0].age++;
	switch (Help[0].mode) {
	case 0:
		if (Help[0].pending) {
			Help_SetState(2);
			return;
		}
		while (!HelpQueue_IsEmpty()) {
			s32 index = HelpQueue_GetNextIndex();
			if (HelpQueue.events[index].id == -1 || (Help[0].index = Help_FindIndex(HelpQueue.events[index].id)) == -1) {
				HelpQueue_Advance();
				continue;
			}

			Help[0].id = HelpQueue.events[index].id;
			Help[0].record = HelpQueue.events[index].record;
			Help[0].line = -1;
			if (!bootSettings.layout && HelpMsgs[Help[0].index].single != -1) {
				Help[0].line = Help_FindIndex(HelpMsgs[Help[0].index].single);
				if (Help_DoAddToHelpLogException(HelpQueue.events[index].id)) {
					Help_AddToLog(HelpQueue.events[index].id);
				} else if (Help[0].line != -1) {
					Help_AddToLog(HelpMsgs[Help[0].index].single);
				}
			}
			if (Help[0].line == -1 && g_gameType == 0 && g_gameRules == 1 && HelpMsgs[Help[0].index].special != -1) {
				Help[0].line = Help_FindIndex(HelpMsgs[Help[0].index].special);
				if (Help_DoAddToHelpLogException(HelpQueue.events[index].id)) {
					Help_AddToLog(HelpQueue.events[index].id);
				} else if (Help[0].line != -1) {
					Help_AddToLog(HelpMsgs[Help[0].index].special);
				}
			}
			if (Help[0].line == -1 && HelpMsgs[Help[0].index].normal != -1) {
				Help[0].line = Help_FindIndex(HelpMsgs[Help[0].index].normal);
				if (Help_DoAddToHelpLogException(HelpQueue.events[index].id)) {
					Help_AddToLog(HelpQueue.events[index].id);
				} else if (Help[0].line != -1) {
					Help_AddToLog(HelpMsgs[Help[0].index].normal);
				}
			}
			if (Help[0].line != -1) {
				s32 i;
				u8 *player;
				for (i = 0, player = g_Hero[0]; i < PLAYER_SLOT_COUNT; player = g_Hero[++i]) {
					if (player) {
						s32 kind = tri_mode[*(s32 *)(player + 0x2f10)].kind;
						if (kind && kind != 17) break;
					}
				}
			}
			Help_StopVoice();
			if (bootSettings.sound) {
				u16 sound = HelpMsgs[Help[0].index].sound;
				if ((s16)sound != -1 &&
					(HelpMsgs[Help[0].index].id != 0x3337 || bootSettings.layout)) {
					s32 id = sound & 0x7fff;
					u32 flag = ((u32)sound << 16) >> 31;
					void *source = HelpQueue.events[index].source;
					s32 available, size;

					GetLocs((s32)&StreamSys, id, 2, &available, &size, 0);
					if (available) {
						Help[0].handle = Play___dupe2((s32)&StreamSys, id, 2, source, flag);
						if (Help[0].handle != (u32)-1 && source) {
							SetMinMaxVolume(HelpQueue.events[index].x, HelpQueue.events[index].y, &StreamSys, Help[0].handle);
							SetMinMaxRange((s32)&StreamSys, Help[0].handle, HelpQueue.events[index].nearDist, HelpQueue.events[index].farDist);
						}
					}
				}
			}
			if (Help[0].record >= 0) {
				updateRecord(Help[0].record);
			}
			HelpQueue_Advance();
			if ((bootSettings.text && Help[0].line != -1) || Help[0].handle != (u32)-1) {
				if (Help[0].line != -1) {
					u32 length = strlen(HelpMsgs[Help[0].line].text);
					Help[0].duration = length << 3;
				}
				Help_SetState(1);
				return;
			}
		}
		break;
	case 1:
		if (Help[0].line != -1) MB_SetTmode(0, 17, 0);
		if (Help_MessageCancelled() || Help_MessageCompleted()) Help_ShutDown();
		break;
	case 2:
		if (!Help[0].pending || FastDecTimer___dupe2(&Help[0].delay)) {
			Help_SetState(0);
			Help_Resume();
		}
		break;
	}
}
