#include "common.h"
#include "game_section.h"
#include "stream.h"
#include "wad.h"
#include "sound.h"
#include "gameglobals.h"

void Sync(int) __asm__("Sync");
int snd_FlushSoundCommands() __asm__("snd_FlushSoundCommands");
void music_Update() __asm__("music_Update");
int IsLoading() __asm__("IsLoading");
void music_Pause(int immediate) __asm__("music_Pause");
void music_Unpause() __asm__("music_Unpause");
void music_LoadBankCB(unsigned int handle, unsigned long user) __asm__("music_LoadBankCB");
void music_QueueLengthCB(int length, unsigned long user) __asm__("music_QueueLengthCB");
int music_Sync(int wait) __asm__("music_Sync");

extern music_Globals Music __asm__("Music");

extern SoundGlobals Sound __asm__("Sound");
extern musicStartView musicStart __asm__("musicStart");
extern int g_stream_handle __asm__("g_stream_handle");
unsigned int snd_BankLoadFromEE(void *) __asm__("snd_BankLoadFromEE");
void music_ResetQueue(void *) __asm__("Reset___dupe3");
extern char musicQueue[] __asm__("musicQueue");
void music_FreshenCB(int handle, unsigned long user) __asm__("music_FreshenCB");
void music_LoadBankFromEE(void *data, int slot) __asm__("music_LoadBankFromEE");
void music_PreseekCB(int result, unsigned long user) __asm__("music_PreseekCB");
void music_StartCB(int handle, unsigned long user) __asm__("music_StartCB");
void music_UnpauseDelay(int time) __asm__("music_UnpauseDelay");
void music_Init() __asm__("music_Init");

extern int g_gameType __asm__("g_gameType");
void music_StartHeadCB(unsigned int, unsigned long) __asm__("music_StartHeadCB");
void music_StartBodyCB(unsigned int, unsigned long) __asm__("music_StartBodyCB");

extern wadinfo g_wad __asm__("D_001C2040");
int gMusicStopping __asm__("gMusicStopping") GAME_GP_DATA = 0;
void music_PreseekTrack(int, int, int) __asm__("music_PreseekTrack");
void snd_SRAMGetFreeMem() __asm__("snd_SRAMGetFreeMem");
void snd_BankLoadByLoc_CB(int, int, void (*)(unsigned int, unsigned long), unsigned long) __asm__("snd_BankLoadByLoc_CB");
void music_LoadCoreBank() __asm__("music_LoadCoreBank");
void music_PreseekTrackCB(unsigned int, unsigned long) __asm__("music_PreseekTrackCB");
void music_TimeRemainingCB(unsigned int, unsigned long) __asm__("music_TimeRemainingCB");


void music_StartTrack(int, int, int) __asm__("music_StartTrack");
void music_StartTrackBody(int, int, int) __asm__("music_StartTrackBody");

extern StreamInterface StreamSys __asm__("StreamSys");















extern "C" {
	void snd_StopSound(unsigned int);
	void snd_PauseVAGStream(unsigned int);
	void snd_ContinueVAGStream(unsigned int);
	void snd_GetVAGStreamQueueCount_CB(unsigned int, void (*)(int, unsigned long), unsigned long);
	void snd_GetVAGStreamTimeRemaining_CB(unsigned int, void (*)(unsigned int, unsigned long), unsigned long);
	void snd_SoundIsStillPlaying_CB(unsigned int, void (*)(int, unsigned long), unsigned long);
	void snd_IsVAGStreamBuffered_CB(unsigned int, void (*)(int, unsigned long), unsigned long);
}
int FastDecTimer(short *) __asm__("FastDecTimer___dupe2");
void music_UpdateStream(music_Playing &stream) __asm__("music_UpdateStream");

GAME_SECTION(music_LoadBankCB) void music_LoadBankCB(unsigned int handle, unsigned long user)
{
	unsigned int *p = (unsigned int *)(long)(int)user;
	if (p) *p = handle;
}

GAME_SECTION(music_LoadCoreBank) void music_LoadCoreBank()
{
	snd_SRAMGetFreeMem();
	Sound.handles[3] = 0xffffffff;
	snd_BankLoadByLoc_CB(g_wad.level.core_bank.offset + g_wad.level.sector, 0, music_LoadBankCB, (unsigned long)(unsigned int)&Sound.handles[3]);
}

GAME_SECTION(music_LoadBankFromEE) void music_LoadBankFromEE(void *data, int slot)
{
	Sound.handles[slot] = snd_BankLoadFromEE(data);
}

GAME_SECTION(music_Init) void music_Init()
{
	int m1 = -1;
	Music.nextspeech_track = m1;
	Music.transition_track = m1;
	Music.CdRMode.trycount = 0x20;
	Music.CdRMode.datapattern = 0;
	Music.CdRMode.pad = 0;
	Music.play.handle = 0;
	Music.play.status = 0;
	Music.speech.handle = 0;
	Music.speech.status = 0;
	Music.trans.handle = 0;
	Music.trans.status = 0;
	Music.CdRMode.spindlctrl = 0;
	StreamSys.Reset();
	*(unsigned int *)&g_stream_handle = 0xffffffff;
}

JUNK_ASM(func_00488F28,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" void snd_PlayVAGStreamByLocEx_CB(int, int, int, int, int, int, int, int, int, int, void (*)(unsigned int, unsigned long), unsigned long);
GAME_SECTION(music_PreseekTrack) void music_PreseekTrack(int track, int flags, int vol)
{
	unsigned long sector_l;
	unsigned long sector_r;
	int offset;
	if (Music.play.handle == 0) {
		offset = g_wad.levelaudio.bindata[track].offset;
		if (offset) {
			Music.play.handle = 0xffffffff;
			Music.play.status = 1;
			Music.play.queuelen = 10;
			Music.play.remain = 48000;
			Music.play.flags = flags;
			Music.play.track = track;
			Music.play.volume = vol;
			Music.play.transition = 0;
			sector_l = offset + g_wad.levelaudio.sector;
			sector_r = g_wad.levelaudio.bindata[track + 1].offset + g_wad.levelaudio.sector;
			snd_PlayVAGStreamByLocEx_CB(sector_l, sector_r, 0, 0, Music.play.volume, 0, 1, 0, 0, 1, music_PreseekTrackCB, (unsigned long)(unsigned int)&Music.play.handle);
		}
	}
}

GAME_SECTION(music_StartTrack) void music_StartTrack(int track, int flags, int vol)
{
	unsigned long sector_l;
	unsigned long sector_r;
	int offset;
	if (track >= 0 && Music.play.handle == 0) {
		offset = g_wad.levelaudio.bindata[track].offset;
		if (offset) {
			Music.play.handle = 0xffffffff;
			Music.play.status = 1;
			Music.play.queuelen = 10;
			Music.play.remain = 48000;
			Music.play.flags = flags;
			Music.play.track = track;
			Music.play.volume = vol;
			Music.play.transition = 0;
			sector_l = offset + g_wad.levelaudio.sector;
			sector_r = g_wad.levelaudio.bindata[track + 1].offset + g_wad.levelaudio.sector;
			snd_PlayVAGStreamByLocEx_CB(sector_l, sector_r, 0, 0, Music.play.volume, 0, 1, 0, 0, 0, music_StartHeadCB, (unsigned long)(unsigned int)&Music.play.handle);
		}
	}
}

GAME_SECTION(music_StartTrackBody) void music_StartTrackBody(int track, int flags, int vol)
{
	unsigned long sector_l;
	unsigned long sector_r;
	int offset;
	unsigned int handle;
	if (Music.play.status != 9) {
		handle = Music.play.handle;
		if (handle != 0 && handle != 0xffffffff) {
			offset = g_wad.levelaudio.bindata[track + 1].offset;
			if (offset) {
				Music.play.status = 9;
				Music.play.volume = vol;
				Music.play.queuelen = 10;
				Music.play.remain = 48000;
				Music.play.track = track;
				Music.play.flags = flags;
				Music.play.transition = 0;
				if (g_gameType == 1) {
					sector_l = offset + g_wad.levelaudio.sector;
					sector_r = g_wad.levelaudio.bindata[track].offset + g_wad.levelaudio.sector;
				} else {
					sector_r = g_wad.levelaudio.bindata[track + 2].offset + g_wad.levelaudio.sector;
					sector_l = g_wad.levelaudio.bindata[track + 3].offset + g_wad.levelaudio.sector;
				}
				snd_PlayVAGStreamByLocEx_CB(sector_l, sector_r, 0, 0, Music.play.volume, 0, 1, handle, 0, (flags & 1) << 2, music_StartBodyCB, (unsigned long)(unsigned int)&Music.play.handle);
			}
		}
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/music", music_Transition);

extern int g_delay_time __asm__("D_21F350");
int FastSitAndSpin(int) __asm__("FastSitAndSpin");
void sound_Update() __asm__("sound_Update");

void music_Stop() __asm__("music_Stop");
GAME_SECTION(music_Stop) void music_Stop()
{
	gMusicStopping = 1;
	sound_Update();
	do {
		FastSitAndSpin(g_delay_time);
	} while (snd_FlushSoundCommands());
	Music.play.status = 5;
	music_Unpause();
	while (Music.play.status) {
		music_UpdateStream(musicStart.play);
		do {
			FastSitAndSpin(g_delay_time);
		} while (snd_FlushSoundCommands());
	}
	Music.play.status = 0;
	Music.play.flags = 0;
	Music.play.handle = 0;
	if (Music.transition_track != -1) Music.play.track = Music.transition_track;
	Music.speech.status = 0;
	Music.speech.flags = 0;
	Music.speech.handle = 0;
	Music.trans.status = 0;
	Music.trans.flags = 0;
	Music.trans.handle = 0;
	Music.transition = 0;
	Music.transition_transition = Music.transition_track = -1;
	gMusicStopping = 0;
}

GAME_SECTION(music_Pause) void music_Pause(int immediate)
{
	Music.play.pause = -0x8000;
	Music.play.unpause = 0;
	Music.trans.pause = -0x8000;
	Music.trans.unpause = 0;
}

GAME_SECTION(music_Unpause) void music_Unpause()
{
	Music.play.pause = 4;
	Music.trans.pause = 4;
	Music.speech.pause = 4;
}

GAME_SECTION(music_UnpauseDelay) void music_UnpauseDelay(int time)
{
	if (Music.play.pause & 0x8000) Music.play.unpause = time;
	if (Music.trans.pause & 0x8000) Music.trans.unpause = time;
	if (Music.speech.pause & 0x8000) Music.speech.unpause = time;
}

GAME_SECTION(music_UpdateStream) void music_UpdateStream(music_Playing &stream)
{
	unsigned int temp_handle;
	short status = stream.status;

	if (status != 9 && stream.handle != 0 && stream.handle != 0xffffffff) {
		if (status == 5) {
			if (!stream.handle) {
				stream.status = 0;
			} else {
				snd_StopSound(stream.handle);
				stream.status = 6;
			}
		} else if (status == 6) {
			if (!stream.handle) stream.status = 0;
			else snd_StopSound(stream.handle);
		}
		if (stream.handle) {
			if (stream.pause & 0x8000) {
				if (!(stream.status & 0x8000)) {
					snd_PauseVAGStream(stream.handle);
					stream.status |= 0x8000;
				}
				if (FastDecTimer(&stream.unpause) == 2) stream.pause = 4;
			} else if (stream.status & 0x8000) {
				snd_ContinueVAGStream(stream.handle);
				stream.status ^= 0x8000;
			}
			if (!(stream.status & 0x8000)) {
				if (stream.status != 1 && stream.status != 8 && stream.status != 9) {
					if (stream.status != 2 && stream.status != 3) {
						temp_handle = stream.handle;
						stream.handle = 0xffffffff;
						snd_GetVAGStreamQueueCount_CB(temp_handle, music_QueueLengthCB, (unsigned long)(unsigned int)&stream);
						snd_GetVAGStreamTimeRemaining_CB(temp_handle, music_TimeRemainingCB, (unsigned long)(unsigned int)&stream);
						snd_SoundIsStillPlaying_CB(temp_handle, music_FreshenCB, (unsigned long)(unsigned int)&stream);
					} else if (stream.handle != 0xffffffff && stream.status == 2) {
						snd_IsVAGStreamBuffered_CB(stream.handle, music_PreseekCB, (unsigned long)(unsigned int)&stream);
					}
					goto done;
				}
			}
			if (g_gameType == 1 && stream.status == 8) {
				unsigned int handle = stream.handle;
				stream.handle = 0xffffffff;
				snd_SoundIsStillPlaying_CB(handle, music_FreshenCB, (unsigned long)(unsigned int)&stream);
			}
		}
	} else if (status == 7) {
		stream.status = 0;
	} else if (!stream.handle) {
		stream.status = 0;
	}
done:
	if (!stream.status) stream.track = -1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/music", music_Update);

JUNK_ASM(func_00489C20,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(music_Sync) int music_Sync(int wait)
{
	Sync(wait);
	while (snd_FlushSoundCommands()) {}
	music_Update();
	while (snd_FlushSoundCommands()) {}
	return IsLoading();
}

JUNK_ASM(func_00489C88,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(music_PreseekCB) void music_PreseekCB(int result, unsigned long user)
{
	music_Playing *t = (music_Playing *)(long)(int)user;
	if (t && result && t->status == 2) t->status = 3;
}

GAME_SECTION(music_PreseekTrackCB) void music_PreseekTrackCB(unsigned int ret_val, unsigned long p_data)
{
	music_Playing *mp = (music_Playing *)(int)p_data;
	if (mp) {
		mp->handle = ret_val;
		if (ret_val) {
			if (mp->status == 1) mp->status = 2;
		} else if (!gMusicStopping) {
			music_PreseekTrack(Music.play.track, Music.play.flags, Music.play.volume);
		} else {
			mp->status = 0;
		}
	}
}

GAME_SECTION(music_StartCB) void music_StartCB(int handle, unsigned long user)
{
	music_Playing *t = (music_Playing *)(long)(int)user;
	if (t) {
		t->handle = handle;
		if (handle) {
			short state = t->status;
			if (state == 1) {
				t->status = 4;
				if (t->transition) musicStart.transition = state;
			}
		} else {
			t->status = 0;
		}
	}
}

GAME_SECTION(music_StartBodyCB) void music_StartBodyCB(unsigned int ret_val, unsigned long p_data)
{
	music_Playing *mp = (music_Playing *)(int)p_data;
	if (mp) {
		if ((int)ret_val < 0) mp->handle = ret_val;
		if (ret_val != 0) {
			if (mp->status == 9) {
				mp->status = 4;
				if (mp->transition) {
					musicStart.transition = 1;
					return;
				}
			}
		} else {
			mp->status = 0;
		}
	}
}

GAME_SECTION(music_StartHeadCB) void music_StartHeadCB(unsigned int ret_val, unsigned long p_data)
{
	music_Playing *mp = (music_Playing *)(int)p_data;
	if (mp) {
		mp->handle = ret_val;
		if (ret_val != 0) {
			if (mp->status == 1) {
				if (g_gameType == 1) {
					mp->status = 4;
					return;
				}
				mp->status = 8;
			}
		} else {
			mp->status = 0;
		}
	}
}

GAME_SECTION(music_FreshenCB) void music_FreshenCB(int handle, unsigned long user)
{
	music_Playing *mp = (music_Playing *)(long)(int)user;
	if (mp && mp->handle == 0xffffffff) {
		mp->handle = handle;
		if (!handle) mp->status = 7;
	}
}

GAME_SECTION(music_QueueLengthCB) void music_QueueLengthCB(int length, unsigned long user)
{
	char *p = (char *)(long)(int)user;
	if (p) *(int *)(p + 0x14) = length;
}

GAME_SECTION(music_TimeRemainingCB) void music_TimeRemainingCB(unsigned int ret_val, unsigned long data)
{
	music_Playing *mp = (music_Playing *)(int)data;
	if (mp) {
		mp->remain = ret_val;
		if (mp->transition && Music.transition == 1 && ret_val) {
			Music.transition = 2;
			Music.transition_length = mp->remain;
			Music.transition_fade_time = mp->remain / 4;
		}
	}
}
