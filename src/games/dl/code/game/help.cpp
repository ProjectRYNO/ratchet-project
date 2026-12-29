#include "common.h"
#include "game_section.h"
#include "mathutil.h"
#include "globals.h"
#include "gameglobals.h"
#include "help.h"
#include "stream.h"
#include "guber/LocalHero.h"


/* id, flag and priority share one word: retail reads and writes them with lw/sw and masks */
struct Help_QueueItem { // 0x18
	/* 0x00 */ int id : 16;
	/* 0x02 */ int flag : 14;
	/* 0x03 */ int priority : 2;
	/* 0x04 */ void *pMoby;
	/* 0x08 */ float min_volume;
	/* 0x0c */ float max_volume;
	/* 0x10 */ float min_range;
	/* 0x14 */ float max_range;
};
struct Help_QueueData {
	/* 0x00 */ short head;
	/* 0x02 */ short tail;
	/* 0x04 */ short count;
	/* 0x08 */ Help_QueueItem queue[16];
};
extern HelpDef Help __asm__("Help");
extern Help_QueueData HelpQueue __asm__("HelpQueue");
extern HelpMsg *HelpMsgs __asm__("HelpMsgs");
extern HelpDatum HelpDataMessages[] __asm__("HelpDataMessages");
extern StreamInterface StreamSys __asm__("StreamSys");
extern unsigned int Menu_voStream __asm__("Menu_voStream");
extern MathUtilities MU __asm__("D_222010");
extern PAD *pPad0 __asm__("pPad0");
void Help_SetState(int) __asm__("Help_SetState");
int Help_FindIndex(int) __asm__("Help_FindIndex");
char *msg_string(int) __asm__("msg_string");
char *msg_string_mtap(int) __asm__("msg_string_mtap");
bool Help_CheckIfEmptyText(int) __asm__("Help_CheckIfEmptyText");
void HelpQueue_Advance() __asm__("HelpQueue_Advance");
int HelpQueue_GetNextIndex() __asm__("HelpQueue_GetNextIndex");
void Help_ClearUsedSinceDeath() __asm__("Help_ClearUsedSinceDeath");
bool Help_KillMenuMessage() __asm__("Help_KillMenuMessage");
void Help_Kill() __asm__("Help_Kill");
bool Help_QueueMessageRepeatDelay(short, short, unsigned int, int) __asm__("Help_QueueMessageRepeatDelay");
bool Help_QueueMessageDelay(short, short, unsigned int, int) __asm__("Help_QueueMessageDelay");
void Help_ShutDown() __asm__("Help_ShutDown");
void Help_StopVoice() __asm__("Help_StopVoice");
void Help_Reset() __asm__("Help_Reset");


extern Hero *g_Hero[10] __asm__("g_Hero");
extern tTriMode tri_mode[] __asm__("tri_mode");
extern unsigned int TotalPlayTime __asm__("TotalPlayTime");
extern int Level __asm__("Level");
char not_found[12] __asm__("D_21EEE0") GAME_GP_DATA = "Paradox ERR";
long FastDecTimer(short &) __asm__("FastDecTimer___dupe2");
bool Help_QueueMessage(short, short, short, void *, float, float, float, float) __asm__("Help_QueueMessage");
bool Help_IsMessageInQueue(short) __asm__("Help_IsMessageInQueue");
void HelpQueue_Insert(short, short, short, void *, float, float, float, float) __asm__("HelpQueue_Insert");
bool Help_QueueMessageOnce(short, short, int) __asm__("Help_QueueMessageOnce");
bool Help_QueueMessageOncePerLevel(short, short, int) __asm__("Help_QueueMessageOncePerLevel");
bool Help_QueueMessageEveryNTimes(short, short, int, int) __asm__("Help_QueueMessageEveryNTimes");
bool Help_DoAddToHelpLogException(int) __asm__("Help_DoAddToHelpLogException");
void Help_Resume() __asm__("Help_Resume");
bool Help_MessageCancelled() __asm__("Help_MessageCancelled");
bool Help_MessageCompleted() __asm__("Help_MessageCompleted");
bool HelpQueue_IsEmpty() __asm__("HelpQueue_IsEmpty");
int HelpQueue_GetInsertIndex(int, short) __asm__("HelpQueue_GetInsertIndex");

extern unsigned short HelpLog[] __asm__("HelpLog");
extern int HelpLogPos __asm__("HelpLogPos");
extern int HelpLogPosLa[1] __asm__("HelpLogPos"); /* D23 view: retail reaches HelpLogPos via lui/%lo after the search loop */
bool Help_DontAddToHelpLogException(int) __asm__("Help_DontAddToHelpLogException");
bool Help_AddToLog(int) __asm__("Help_AddToLog");

extern int StreamInterface_m_num_open_streams __asm__("StreamInterface_m_num_open_streams");
extern int GuiMain_UpdateTime __asm__("GuiMain_UpdateTime");
int frameplayed_2613 __asm__("frameplayed_2613") GAME_GP_DATA = 0;
bool Help_QueueMenuMessage(short, short) __asm__("Help_QueueMenuMessage");






































GAME_SECTION(Help_Reset) void Help_Reset()
{
	Help.state = 0;
	Help.counter = 0;
	Help.message_id = -1;
	Help.message_index = -1;
	Help.message_flg = -1;
	Help.streamHandle = -1;
	Help.ready_timer = 0x78;
	Help.ready = 0;
	Help.suspend = 0;
	Help.suspend_timer = 0;
	Help.text_time = 0;
	HelpQueue.head = 0;
	HelpQueue.tail = 0;
	HelpQueue.count = 0;
}

extern int gameMode __asm__("gameMode");
extern int g_gameType __asm__("g_gameType");
extern int g_gameRules __asm__("g_gameRules");
void MB_SetTmode(int, int, int) __asm__("MB_SetTmode");
extern "C" unsigned int strlen(const char *);
void Help_Update() __asm__("Help_Update");

/* One more showing of help message flag: count, last time shown and the level it was shown in. */
static inline void helpMarkShown(int flag)
{
	HelpDatum *base = HelpDataMessages;
	HelpDatum *pData = base + flag;
	unsigned int now;

	if (pData->timesUsed <= 0xfffe)
		pData->timesUsed++;
	now = TotalPlayTime;
	if (pData->lastTime < now)
		pData->lastTime = now;
	pData->level_die = pData->level_die | (1 << ((Level - 1) % 20)) | 0x80000000;
}

/* Runs the help message player: waits until it is ready, then takes the next queued message, picks
   the text variant for the current view and game, starts its voice stream and counts it in the help
   log; while one shows, waits for it to finish or be cancelled. */
/* Not byte-exact yet: 319 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(Help_Update) void Help_Update()
{
	if (!Help.ready) {
		if (FastDecTimer(Help.ready_timer))
			Help.ready = 1;
		return;
	}
	if (gameMode != 0 && gameMode != 4)
		return;
	if (!bootSettings.HelpVoiceOn)
		Help_StopVoice();
	Help.counter++;
	switch (Help.state) {
	case 0:
		if (Help.suspend) {
			Help_SetState(2);
			return;
		}
		while (!HelpQueue_IsEmpty()) {
			int index = HelpQueue_GetNextIndex();
			if (HelpQueue.queue[index].id == -1 || (Help.message_index = Help_FindIndex(HelpQueue.queue[index].id)) == -1) {
				HelpQueue_Advance();
				continue;
			}
			Help.message_id = HelpQueue.queue[index].id;
			Help.message_flg = HelpQueue.queue[index].flag;
			Help.display_index = -1;
			if (!*bootSettings.FirstPersonModeOn && HelpMsgs[Help.message_index].thirdpersonid != -1) {
				Help.display_index = Help_FindIndex(HelpMsgs[Help.message_index].thirdpersonid);
				if (Help_DoAddToHelpLogException(HelpQueue.queue[index].id))
					Help_AddToLog(HelpQueue.queue[index].id);
				else if (Help.display_index != -1)
					Help_AddToLog(HelpMsgs[Help.message_index].thirdpersonid);
			}
			if (Help.display_index == -1 && g_gameType == 0 && g_gameRules == 1 && HelpMsgs[Help.message_index].coopid != -1) {
				Help.display_index = Help_FindIndex(HelpMsgs[Help.message_index].coopid);
				if (Help_DoAddToHelpLogException(HelpQueue.queue[index].id))
					Help_AddToLog(HelpQueue.queue[index].id);
				else if (Help.display_index != -1)
					Help_AddToLog(HelpMsgs[Help.message_index].coopid);
			}
			if (Help.display_index == -1 && HelpMsgs[Help.message_index].shortid != -1) {
				Help.display_index = Help_FindIndex(HelpMsgs[Help.message_index].shortid);
				if (Help_DoAddToHelpLogException(HelpQueue.queue[index].id))
					Help_AddToLog(HelpQueue.queue[index].id);
				else if (Help.display_index != -1)
					Help_AddToLog(HelpMsgs[Help.message_index].shortid);
			}
			if (Help.display_index != -1) {
				int i;
				Hero *pHero;
				for (i = 0, pHero = g_Hero[0]; i < 10; pHero = g_Hero[++i]) {
					if (pHero) {
						int mode = tri_mode[pHero->mpIndex].mode;
						if (mode && mode != 0x11)
							break;
					}
				}
			}
			Help_StopVoice();
			if (bootSettings.HelpVoiceOn) {
				unsigned short vag = HelpMsgs[Help.message_index].vag;
				if ((short)vag != -1 && (HelpMsgs[Help.message_index].id != 0x3337 || *bootSettings.FirstPersonModeOn)) {
					int streamId = vag & 0x7fff;
					unsigned int flag = ((unsigned int)vag << 16) >> 31;
					void *pMoby = HelpQueue.queue[index].pMoby;
					int available;
					int size;

					StreamSys.GetLocs(streamId, 2, &available, &size, 0);
					if (available) {
						Help.streamHandle = StreamSys.Play(streamId, 2, (MobyInstance *)pMoby, flag);
						if ((int)Help.streamHandle != -1 && pMoby) {
							StreamSys.SetMinMaxVolume(Help.streamHandle, HelpQueue.queue[index].min_volume, HelpQueue.queue[index].max_volume);
							StreamSys.SetMinMaxRange(Help.streamHandle, HelpQueue.queue[index].min_range, HelpQueue.queue[index].max_range);
						}
					}
				}
			}
			if (Help.message_flg >= 0)
				helpMarkShown(Help.message_flg);
			HelpQueue_Advance();
			if ((bootSettings.HelpTextOn && Help.display_index != -1) || (int)Help.streamHandle != -1) {
				if (Help.display_index != -1) {
					unsigned int length = strlen(HelpMsgs[Help.display_index].text);
					Help.text_time = length << 3;
				}
				Help_SetState(1);
				return;
			}
		}
		break;
	case 1:
		if (Help.display_index != -1)
			MB_SetTmode(0, 0x11, 0);
		if (Help_MessageCancelled() || Help_MessageCompleted())
			Help_ShutDown();
		break;
	case 2:
		if (!Help.suspend || FastDecTimer(Help.suspend_timer)) {
			Help_SetState(0);
			Help_Resume();
		}
		break;
	}
}

JUNK_ASM(func_0045D7A8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(Help_QueueMessage) bool Help_QueueMessage(short id, short flag, short priority, void *pMoby, float min_vol, float max_vol, float min_range, float max_range)
{
	if (Help_IsMessageInQueue(id)) return false;
	if (id != -1 && HelpQueue.count < 0x10) {
		HelpQueue_Insert(id, flag, priority, pMoby, min_vol, max_vol, min_range, max_range);
		return true;
	}
	return false;
}

GAME_SECTION(Help_IsMessageInQueue) bool Help_IsMessageInQueue(short id)
{
	int i;
	if (Help.message_id == id) return true;
	for (i = 0; i < HelpQueue.count;) {
		int next = i + 1;
		if (HelpQueue.queue[MU.WrapValue(HelpQueue.head + next, 0, 0xf)].id == id) return true;
		i = next;
	}
	return false;
}

GAME_SECTION(Help_QueueMessageOnce) bool Help_QueueMessageOnce(short id, short flag, int priority)
{
	bool ret;
	if (HelpDataMessages[flag].timesUsed != 0) {
		ret = false;
	} else {
		ret = Help_QueueMessage(id, flag, priority, 0, 0.0f, 1.0f, 0.0f, 64.0f);
	}
	return ret;
}

GAME_SECTION(Help_QueueMessageOncePerLevel) bool Help_QueueMessageOncePerLevel(short id, short flag, int priority)
{
	bool ret;
	if (HelpDataMessages[flag].level_die & (1 << ((Level - 1) % 0x14))) {
		ret = false;
	} else {
		ret = Help_QueueMessage(id, flag, priority, 0, 0.0f, 1.0f, 0.0f, 64.0f);
	}
	return ret;
}

JUNK_ASM(func_0045DA60,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(Help_QueueMessageDelay) bool Help_QueueMessageDelay(short id, short flag, unsigned int time, int priority)
{
	if (HelpDataMessages[flag].timesUsed == 0) return Help_QueueMessageRepeatDelay(id, flag, time, priority);
	return false;
}

GAME_SECTION(Help_QueueMessageRepeatDelay) bool Help_QueueMessageRepeatDelay(short id, short flag, unsigned int time, int priority)
{
	if (HelpDataMessages[flag].lastTime == 0) {
		if (HelpDataMessages[flag].lastTime < TotalPlayTime) HelpDataMessages[flag].lastTime = TotalPlayTime;
	} else if (TotalPlayTime - HelpDataMessages[flag].lastTime > time) {
		if (HelpDataMessages[flag].lastTime < TotalPlayTime) HelpDataMessages[flag].lastTime = TotalPlayTime;
		return Help_QueueMessage(id, flag, priority, 0, 0.0f, 1.0f, 0.0f, 64.0f);
	}
	return false;
}

GAME_SECTION(Help_QueueMessageEveryNTimes) bool Help_QueueMessageEveryNTimes(short id, short flag, int ntimes, int priority)
{
	bool ret = false;
	HelpDatum *msg = &HelpDataMessages[flag];
	unsigned short timesUsed = msg->timesUsed;
	if (timesUsed % ntimes == 0) {
		ret = Help_QueueMessage(id, flag, priority, 0, 0.0f, 1.0f, 0.0f, 64.0f);
	} else {
		if (timesUsed < 0xffff) msg->timesUsed = timesUsed + 1;
		unsigned int t = TotalPlayTime;
		if (msg->lastTime < t) msg->lastTime = t;
		msg->level_die = msg->level_die | (1 << ((Level - 1) % 0x14)) | 0x80000000;
	}
	return ret;
}

GAME_SECTION(Help_QueueMenuMessage) bool Help_QueueMenuMessage(short id, short flag)
{
	int streamState;
	int index = flag;
	HelpDatum *pData;
	unsigned short vag;
	if (StreamInterface_m_num_open_streams > 0) {
		if (StreamSys.GetState(Menu_voStream, &streamState)) return false;
		if (GuiMain_UpdateTime - frameplayed_2613 < 0x3d) return false;
		pData = &HelpDataMessages[index];
		if (pData->timesUsed) return false;
		vag = (unsigned short)HelpMsgs[Help_FindIndex(id)].vag & 0x7fff;
		Menu_voStream = StreamSys.Play(vag, 2, 0, (unsigned short)HelpMsgs[Help_FindIndex(id)].vag >> 15);
		if (StreamSys.GetState(Menu_voStream, &streamState)) {
			frameplayed_2613 = GuiMain_UpdateTime;
			if (index >= 0) {
				if (pData->timesUsed < 0xffff) pData->timesUsed++;
				if (TotalPlayTime > pData->lastTime) pData->lastTime = TotalPlayTime;
				pData->level_die = pData->level_die | (1 << ((Level - 1) % 20)) | 0x80000000;
			}
			return true;
		}
	}
	return false;
}

GAME_SECTION(Help_KillMenuMessage) bool Help_KillMenuMessage()
{
	return StreamSys.Stop(Menu_voStream, 0.0f) != 0;
}

GAME_SECTION(Help_ShutDown) void Help_ShutDown()
{
	Help_StopVoice();
	Help.message_id = -1;
	Help.message_index = -1;
	if (Help.suspend) Help_SetState(2);
	else Help_SetState(0);
}

GAME_SECTION(Help_Kill) void Help_Kill()
{
	if (Help.state != 0) {
		Help_StopVoice();
		Help.message_id = -1;
		Help.message_index = -1;
		Help.message_flg = -1;
		Help_SetState(0);
	}
}

JUNK_ASM(func_0045DED8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(Help_Resume) void Help_Resume()
{
	Help.suspend = 0;
}

GAME_SECTION(Help_ClearUsedSinceDeath) void Help_ClearUsedSinceDeath()
{
	int i;
	for (i = 0; i < 0x827; i++) {
		HelpDataMessages[i].level_die &= 0x7fffffff;
	}
}

GAME_SECTION(Help_CheckIfEmptyText) bool Help_CheckIfEmptyText(int id)
{
	return msg_string(id) == (char *)HelpMsgs;
}

GAME_SECTION(Help_DontAddToHelpLogException) bool Help_DontAddToHelpLogException(int id)
{
	switch (id) {
	case 0x26d4:
	case 0x2922:
	case 0x2923:
	case 0x2924:
	case 0x2925:
	case 0x3098:
	case 0x3099:
	case 0x309c:
	case 0x309d:
	case 0x309e:
	case 0x309f:
	case 0x30a0:
	case 0x30a1:
	case 0x30a6:
	case 0x30a7:
	case 0x31f5:
	case 0x31f9:
	case 0x3223:
	case 0x3224:
	case 0x3225:
	case 0x354c:
	case 0x354d:
	case 0x3779:
	case 0x377a:
		return true;
	}
	return false;
}

GAME_SECTION(Help_DoAddToHelpLogException) bool Help_DoAddToHelpLogException(int id)
{
	return id == 0x331e;
}

GAME_SECTION(msg_string) char *msg_string(int id)
{
	int msg_index = Help_FindIndex(id);
	if (msg_index >= 0) return HelpMsgs[msg_index].text;
	return not_found;
}

JUNK_ASM(func_0045E078,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(msg_string_mtap) char *msg_string_mtap(int tag)
{
	int shortid = HelpMsgs[Help_FindIndex(tag)].shortid;
	if (shortid > 0 && pPad0->multi_tap_connected) tag = shortid;
	return msg_string(tag);
}

GAME_SECTION(Help_MessageCancelled) bool Help_MessageCancelled()
{
	int i;
	Hero *pHero;
	if (Help.display_index == -1) return false;
	for (i = 0, pHero = g_Hero[0]; i < 10; i++, pHero = g_Hero[i]) {
		if (!pHero) continue;
		if (tri_mode[pHero->mpIndex].mode != 0x11) continue;
		if (!(pHero->pPad->bitsOn & 0x10)) continue;
		return true;
	}
	return false;
}

GAME_SECTION(Help_MessageCompleted) bool Help_MessageCompleted()
{
	if (Help.streamHandle != -1) {
		if (StreamSys.GetState(Help.streamHandle, 0) == 0) {
			Help.streamHandle = -1;
			return true;
		}
	} else if (FastDecTimer(Help.text_time)) return true;
	return false;
}

GAME_SECTION(Help_SetState) void Help_SetState(int state)
{
	Help.state = state;
	Help.counter = 0;
}

GAME_SECTION(Help_StopVoice) void Help_StopVoice()
{
	unsigned int none = 0xffffffff;
	if (Help.streamHandle != none) {
		StreamSys.Stop(Help.streamHandle, 0.0f);
		Help.streamHandle = none;
	}
}

GAME_SECTION(Help_AddToLog) bool Help_AddToLog(int id)
{
	unsigned short index;
	int log_index;
	if (Help_CheckIfEmptyText(id)) return false;
	if (Help_DontAddToHelpLogException(id)) return false;
	index = id;
	log_index = 0;
	for (; HelpLog[log_index] != index && log_index < HelpLogPos; log_index++);
	if (log_index < HelpLogPos) {
		for (; log_index < HelpLogPos - 1; log_index++) HelpLog[log_index] = HelpLog[log_index + 1];
		HelpLog[log_index] = 0;
		HelpLogPosLa[0]--;
	}
	HelpLog[HelpLogPosLa[0]++] = index;
	return true;
}

GAME_SECTION(Help_FindIndex) int Help_FindIndex(int id)
{
	int index = -1;
	int i;
	for (i = 0; i < Help.num_message; i++) {
		if (HelpMsgs[i].id == id) {
			index = i;
			break;
		}
	}
	return index;
}

GAME_SECTION(HelpQueue_Insert) void HelpQueue_Insert(short id, short flag, short priority, void *pMoby, float min_vol, float max_vol, float min_range, float max_range)
{
	int insertIndex;
	int lastIndex;
	int nextIndex;
	int f = flag;
	if (f < 0) f = -1;
	HelpQueue.tail = MU.WrapValue(HelpQueue.tail + 1, 0, 0xf);
	HelpQueue.count++;
	insertIndex = HelpQueue_GetInsertIndex(HelpQueue.tail, priority);
	for (lastIndex = HelpQueue.tail; lastIndex != insertIndex; lastIndex = nextIndex) {
		nextIndex = MU.WrapValue(lastIndex - 1, 0, 0xf);
		HelpQueue.queue[lastIndex].id = HelpQueue.queue[nextIndex].id;
		HelpQueue.queue[lastIndex].flag = HelpQueue.queue[nextIndex].flag;
		HelpQueue.queue[lastIndex].priority = HelpQueue.queue[nextIndex].priority;
		HelpQueue.queue[lastIndex].pMoby = HelpQueue.queue[nextIndex].pMoby;
		HelpQueue.queue[lastIndex].min_volume = HelpQueue.queue[nextIndex].min_volume;
		HelpQueue.queue[lastIndex].max_volume = HelpQueue.queue[nextIndex].max_volume;
		HelpQueue.queue[lastIndex].min_range = HelpQueue.queue[nextIndex].min_range;
		HelpQueue.queue[lastIndex].max_range = HelpQueue.queue[nextIndex].max_range;
	}
	HelpQueue.queue[insertIndex].id = id;
	HelpQueue.queue[insertIndex].flag = f;
	HelpQueue.queue[insertIndex].priority = priority;
	HelpQueue.queue[insertIndex].pMoby = pMoby;
	HelpQueue.queue[insertIndex].min_volume = min_vol;
	HelpQueue.queue[insertIndex].max_volume = max_vol;
	HelpQueue.queue[insertIndex].min_range = min_range;
	HelpQueue.queue[insertIndex].max_range = max_range;
}

GAME_SECTION(HelpQueue_GetInsertIndex) int HelpQueue_GetInsertIndex(int startIndex, short priority)
{
	int returnIndex;
	int i;
	int compareIndex;
	returnIndex = startIndex;
	for (i = 1; i < HelpQueue.count; i++) {
		compareIndex = MU.WrapValue(returnIndex - 1, 0, 0xf);
		if (HelpQueue.queue[compareIndex].priority <= priority) return returnIndex;
		returnIndex = compareIndex;
	}
	return returnIndex;
}

GAME_SECTION(HelpQueue_Advance) void HelpQueue_Advance()
{
	HelpQueue.head = HelpQueue_GetNextIndex();
	HelpQueue.count--;
}

GAME_SECTION(HelpQueue_GetNextIndex) int HelpQueue_GetNextIndex()
{
	return MU.WrapValue(HelpQueue.head + 1, 0, 0xf);
}

GAME_SECTION(HelpQueue_IsEmpty) bool HelpQueue_IsEmpty()
{
	return HelpQueue.count < 1;
}
