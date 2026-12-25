#include "common.h"
#include "game_section.h"
#include "gameglobals.h"
#include "wad.h"
#include "sound.h"
#include "stream.h"
#include "mobyutil.h"
#include "mathfunc_inline.h"


struct MobyInstance;
struct Stream {
	/* 0x00 */ unsigned int m_989_handle;
	/* 0x04 */ unsigned short m_track_id;
	/* 0x06 */ unsigned char m_type;
	/* 0x07 */ unsigned char m_command;
	/* 0x08 */ unsigned char m_state;
	/* 0x09 */ unsigned char m_last_state;
	/* 0x0a */ unsigned char m_internal_flags;
	/* 0x0b */ unsigned char pad8_0[1];
	/* 0x0c */ unsigned short m_sound_handle;
	/* 0x0e */ unsigned short pad16_0[1];
	/* 0x10 */ unsigned short m_unique_id;
	/* 0x12 */ unsigned short m_flags;
	/* 0x14 */ MobyInstance *m_owner;
	/* 0x18 */ unsigned int m_stream_handle;
	/* 0x1c */ unsigned int pad32_0[1];
	/* 0x20 */ float m_master_gain;
	/* 0x24 */ float m_fade_gain;
	/* 0x28 */ float m_fade_time_remaining;
	/* 0x2c */ float m_inv_fade_time;
	/* 0x30 */ float m_sd[8];
};
extern Stream m_streams[3] __asm__("StreamInterface_m_streams");
int m_num_open_streams __asm__("StreamInterface_m_num_open_streams") GAME_GP_DATA = 0;
unsigned short ms_unique_id __asm__("D_21F35C") GAME_GP_DATA = 0;
extern "C" {
	int snd_ContinueVAGStream(unsigned int);
	void snd_StopSound(unsigned int);
	void snd_PauseVAGStream(unsigned int);
	void snd_SoundIsStillPlaying_CB(unsigned int, void (*)(unsigned int, unsigned long), unsigned long);
	void snd_IsVAGStreamBuffered_CB(unsigned int, void (*)(unsigned int, unsigned long), unsigned long);
}
void InitSoundDef(SoundDef *) __asm__("InitSoundDef");



struct StreamInterface2 {
	void Reset() __asm__("Reset___dupe3");
	void PauseAll(unsigned int) __asm__("PauseAll");
	void UnPauseAll(unsigned int) __asm__("UnPauseAll");
	unsigned int Start(unsigned int) __asm__("Start");
	void Update(float) __asm__("Update___dupe54");
	void Initialize(Stream *) __asm__("Initialize___dupe3");
	static void Callback_SoundIsStillPlaying(unsigned int, unsigned long) __asm__("Callback_SoundIsStillPlaying");
};
extern float NtscPalFrameTimeInSecondsFloat __asm__("NtscPalFrameTimeInSecondsFloat");
extern "C" int snd_FlushSoundCommands();

struct StreamInterface3 {
	unsigned int Stop(unsigned int, float) __asm__("Stop");
	unsigned int SetMinMaxVolume(unsigned int, float, float) __asm__("SetMinMaxVolume");
	static void Callback_PlayVAGStreamByLoc(unsigned int, unsigned long) __asm__("Callback_PlayVAGStreamByLoc");
	static void Callback_IsVAGStreamBuffered(unsigned int, unsigned long) __asm__("Callback_IsVAGStreamBuffered");
};
struct SoundChannelHandle {
	/* 0x00 */ unsigned int handle;
};
SoundChannelHandle *sound_GetChannelFromHandle(short) __asm__("sound_GetChannelFromHandle");
extern SoundGlobals Sound __asm__("Sound");
int sound_GetFreeChannel(MobyInstance *) __asm__("sound_GetFreeChannel");
short sound_CreateHandle(int) __asm__("sound_CreateHandle");
extern "C" void snd_PlayVAGStreamByLocEx_CB(int, int, int, int, int, int, int, int, int, int, void (*)(unsigned int, unsigned long), unsigned long);

extern "C" void *memset(void *, int, unsigned int);
extern "C" int sceGsSyncV(int);

















































extern wadinfo g_wad __asm__("D_001C2040");
extern levelscenewad g_wadLevelScene __asm__("D_001CFAF8");
extern int g_sceneSpeechRight[] __asm__("D_001CFB04");
/* &g_wadLevelScene.scenes[0].speech_r: retail loads this address on its own */
extern unsigned char SettingsLanguage[] __asm__("D_171DF5");

/* array view: retail rereads ms_unique_id after the handle store */
extern unsigned short ms_unique_idV[1] __asm__("D_21F35C");

GAME_SECTION(InitSoundDef) void InitSoundDef(SoundDef *p_def)
{
	p_def->minRange = 0.0f;
	p_def->maxRange = 64.0f;
	p_def->minVolume = 0;
	p_def->maxVolume = 0x800;
	p_def->minPitch = 0;
	p_def->maxPitch = 0;
	p_def->loop = 0;
	p_def->flags = 0x1a;
	p_def->index = 0;
	p_def->bank_index = -1;
}

GAME_SECTION(Reset___dupe3) void StreamInterface2::Reset()
{
	Stream *stream;
	m_num_open_streams = 3;
	stream = m_streams;
	do {
		Initialize(stream);
		stream->m_state = 0;
		stream++;
	} while ((int)stream < (int)&m_streams[3]);
}

JUNK_ASM(func_00489F98,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

GAME_SECTION(StopAll___dupe2) unsigned int StreamInterface::StopAll(unsigned int synchronous, int timeout_vsyncs, void (*func)(void *), void *arg)
{
	Stream *pp_streams[3];
	int i;
	memset(pp_streams, 0, sizeof(pp_streams));
	for (i = 0; i < 3; i++) {
		if (m_streams[i].m_state) {
			pp_streams[i] = &m_streams[i];
			m_streams[i].m_command |= 8;
		}
	}
	if (synchronous) {
		WaitForStop(pp_streams, timeout_vsyncs, func, arg);
	}
	return 1;
}

GAME_SECTION(PauseAll) void StreamInterface2::PauseAll(unsigned int synchronous)
{
	Stream *stream;
	stream = m_streams;
	do {
		if (stream->m_state) stream->m_command |= 2;
		stream++;
	} while ((int)stream < (int)&m_streams[3]);
	if (synchronous) {
		Update(NtscPalFrameTimeInSecondsFloat);
		snd_FlushSoundCommands();
	}
}

GAME_SECTION(UnPauseAll) void StreamInterface2::UnPauseAll(unsigned int synchronous)
{
	Stream *stream;
	stream = m_streams;
	do {
		if (stream->m_state) stream->m_command |= 4;
		stream++;
	} while ((int)stream < (int)&m_streams[3]);
	if (synchronous) {
		Update(NtscPalFrameTimeInSecondsFloat);
		snd_FlushSoundCommands();
	}
}

GAME_SECTION(Play___dupe2) unsigned int StreamInterface::Play(int track, int type, MobyInstance *owner, unsigned int flags)
{
	unsigned int stream_handle = Queue(track, type, owner, flags);
	if (stream_handle != 0xffffffff) {
		Start(stream_handle);
	}
	return stream_handle;
}

GAME_SECTION(Queue) unsigned int StreamInterface::Queue(int track, int type, MobyInstance *owner, unsigned int flags)
{
	unsigned int handle = 0xffffffff;
	Stream *stream = 0;
	if (Alloc(&stream)) {
		Initialize(stream);
		stream->m_flags = flags;
		stream->m_type = type;
		stream->m_track_id = track;
		stream->m_owner = owner;
		stream->m_state = 1;
		handle = CreateHandle(stream);
	}
	return handle;
}

GAME_SECTION(GetState) unsigned int StreamInterface::GetState(unsigned int stream_handle, int *stream_state)
{
	unsigned int ret = 0;
	Stream *stream = GetStreamFromHandle(stream_handle);
	if (stream) {
		if (stream_state) *stream_state = stream->m_state;
		ret = 1;
	}
	return ret;
}

JUNK_ASM(func_0048A280,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(Start) unsigned int StreamInterface2::Start(unsigned int stream_handle)
{
	unsigned int ret = 0;
	Stream *stream = StreamInterface::GetStreamFromHandle(stream_handle);
	if (stream && stream->m_state != 5 && stream->m_state != 6 && stream->m_state != 7) {
		ret = 1;
		stream->m_command |= 1;
	}
	return ret;
}

GAME_SECTION(Stop) unsigned int StreamInterface3::Stop(unsigned int stream_handle, float fade_time_s)
{
	unsigned int ret = 0;
	Stream *stream = StreamInterface::GetStreamFromHandle(stream_handle);
	if (stream) {
		stream->m_fade_time_remaining = fade_time_s;
		stream->m_command |= 8;
		stream->m_inv_fade_time = 1.0f / fade_time_s;
		ret = 1;
	}
	return ret;
}

GAME_SECTION(SetGain) unsigned int StreamInterface::SetGain(unsigned int stream_handle, float gain)
{
	unsigned int ret = 0;
	Stream *stream = GetStreamFromHandle(stream_handle);
	if (stream) {
		ret = 1;
		stream->m_master_gain = gain <? 1.0f;
	}
	return ret;
}

GAME_SECTION(SetMinMaxVolume) unsigned int StreamInterface3::SetMinMaxVolume(unsigned int stream_handle, float min_volume, float max_volume)
{
	unsigned int ret = 0;
	Stream *stream = StreamInterface::GetStreamFromHandle(stream_handle);
	if (stream) {
		((int *)stream->m_sd)[2] = (int)(min_volume * 1024.0f);
		((int *)stream->m_sd)[3] = (int)(max_volume * 1024.0f);
		ret = 1;
	}
	return ret;
}

GAME_SECTION(SetMinMaxRange) unsigned int StreamInterface::SetMinMaxRange(unsigned int stream_handle, float min_range, float max_range)
{
	unsigned int ret = 0;
	Stream *stream = GetStreamFromHandle(stream_handle);
	if (stream) {
		stream->m_sd[0] = min_range;
		stream->m_sd[1] = max_range;
		ret = 1;
	}
	return ret;
}

JUNK_ASM(func_0048A488,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(Update___dupe54) void StreamInterface::Update(float dt)
{
	int i;
	Stream *stream;
	for (i = 0; i < 3; i++) {
		stream = &m_streams[i];
		if (stream->m_state == 1) {
			if ((stream->m_command & 8) || !AcquireResources(stream)) {
				Free(stream);
				continue;
			}
			stream->m_state = 2;
		}
		if (stream->m_state == 2 && (stream->m_command & 8)) {
			Free(stream);
			continue;
		}
		if (stream->m_state == 3) {
			if (stream->m_command & 8) {
				stream->m_state = 7;
				stream->m_command &= ~8;
			} else {
				snd_IsVAGStreamBuffered_CB(stream->m_989_handle, StreamInterface3::Callback_IsVAGStreamBuffered, stream->m_stream_handle);
			}
		}
		if (stream->m_state == 4) {
			if (stream->m_command & 8) {
				stream->m_state = 7;
				stream->m_command &= ~8;
			} else if (stream->m_command & 2) {
				stream->m_last_state = stream->m_state;
				stream->m_command &= ~2;
				stream->m_state = 6;
			} else if (stream->m_command & 1) {
				SetGain(stream);
				Start(stream);
				stream->m_state = 5;
				stream->m_command &= ~1;
			}
		}
		if (stream->m_state == 5) {
			if (stream->m_command & 8) {
				stream->m_state = 7;
				stream->m_command &= ~8;
			} else if (stream->m_command & 2) {
				snd_PauseVAGStream(stream->m_989_handle);
				stream->m_last_state = stream->m_state;
				stream->m_state = 6;
				stream->m_command &= ~2;
			} else {
				SetGain(stream);
			}
			snd_SoundIsStillPlaying_CB(stream->m_989_handle, StreamInterface2::Callback_SoundIsStillPlaying, stream->m_stream_handle);
		}
		if (stream->m_state == 7) {
			if (stream->m_fade_time_remaining > 0.0f) {
				float t = (stream->m_fade_time_remaining - dt) >? 0.0f;
				stream->m_fade_time_remaining = t;
				stream->m_fade_gain = t * stream->m_inv_fade_time;
				SetGain(stream);
			} else {
				snd_StopSound(stream->m_989_handle);
			}
			snd_SoundIsStillPlaying_CB(stream->m_989_handle, StreamInterface2::Callback_SoundIsStillPlaying, stream->m_stream_handle);
		}
		if (stream->m_state == 6) {
			if (stream->m_command & 8) {
				stream->m_state = 7;
				stream->m_command &= ~8;
			} else if (stream->m_command & 4) {
				if (stream->m_last_state == 5) snd_ContinueVAGStream(stream->m_989_handle);
				stream->m_state = stream->m_last_state;
				stream->m_command &= ~4;
			}
		}
	}
}

GAME_SECTION(StreamsStopped) unsigned int StreamInterface::StreamsStopped(Stream **pp_streams_observed)
{
	unsigned int b_stopped = 1;
	int i;
	for (i = 2; i >= 0; i--) {
		if (*pp_streams_observed && (*pp_streams_observed)->m_state) b_stopped = 0;
		pp_streams_observed++;
	}
	return b_stopped;
}

GAME_SECTION(WaitForStop) void StreamInterface::WaitForStop(Stream **pp_streams_observed, int timeout_vsyncs, void (*func)(void *), void *arg)
{
	int i;
	for (; !StreamsStopped(pp_streams_observed) && timeout_vsyncs != 0; timeout_vsyncs--) {
		if (func) {
			func(arg);
		}
		Update(NtscPalFrameTimeInSecondsFloat);
		snd_FlushSoundCommands();
		sceGsSyncV(0);
	}
	if (!StreamsStopped(pp_streams_observed)) {
		for (i = 0; i < 3; i++) {
			if (m_streams[i].m_state) {
				Free(&m_streams[i]);
			}
		}
	}
}

GAME_SECTION(Alloc) unsigned int StreamInterface::Alloc(Stream **stream)
{
	unsigned int ret = 0;
	int i;
	for (i = 0; i < 3; i++) {
		Stream *s = &m_streams[i];
		if (!s->m_state) {
			m_num_open_streams--;
			*stream = s;
			InitSoundDef((SoundDef *)s->m_sd);
			ret = 1;
			break;
		}
	}
	if (!ret) {
		for (i = 2; i >= 0; i--) {
		}
	}
	return ret;
}

GAME_SECTION(Free) void StreamInterface::Free(Stream *stream)
{
	m_num_open_streams++;
	stream->m_unique_id = 0xffff;
	stream->m_state = 0;
}

GAME_SECTION(GetStreamFromHandle) Stream *StreamInterface::GetStreamFromHandle(unsigned int handle)
{
	Stream *ret = 0;
	int index = handle & 0xffff;
	if ((handle >> 16) == m_streams[index].m_unique_id && m_streams[index].m_state) {
		ret = &m_streams[index];
	}
	return ret;
}

GAME_SECTION(CreateHandle) unsigned int StreamInterface::CreateHandle(Stream *stream)
{
	unsigned int stream_handle;
	unsigned short id = ms_unique_id;

	stream->m_unique_id = id;
	stream_handle = (id << 16) | ((unsigned int)stream - (unsigned int)m_streams) / sizeof(Stream);
	stream->m_stream_handle = stream_handle;
	register int inc __asm__("$3") = ms_unique_idV[0] + 1;
	register unsigned int next __asm__("$4") = (unsigned short)inc;
	ms_unique_id = next % 0xfffe;
	return stream_handle;
}

GAME_SECTION(Initialize___dupe3) void StreamInterface::Initialize(Stream *stream)
{
	stream->m_master_gain = 1.0f;
	stream->m_fade_gain = 1.0f;
	stream->m_989_handle = 0xffffffff;
	stream->m_fade_time_remaining = 0.0f;
	stream->m_inv_fade_time = 0.0f;
	stream->m_command = 0;
	stream->m_internal_flags = 0;
	stream->m_owner = 0;
}

GAME_SECTION(AcquireResources) unsigned int StreamInterface::AcquireResources(Stream *stream)
{
	unsigned int ret;
	int left;
	int right;
	char sz_filename[64];
	int vol_group;
	unsigned char channel;
	int s_flags;
	long pvs_flags;
	ret = 0;
	GetLocs(stream->m_track_id, stream->m_type, &left, &right, sz_filename);
	switch (stream->m_type) {
	case 0:
	case 1:
	case 2:
		if (stream->m_owner) vol_group = 8;
		else if (stream->m_flags & 1) vol_group = 6;
		else vol_group = 7;
		break;
	case 6:
		vol_group = (stream->m_flags >> 2) & 1;
		break;
	case 4:
		vol_group = 0;
		break;
	case 3:
	case 5:
	default:
		vol_group = 2;
		break;
	}
	if (left) {
		channel = sound_GetFreeChannel(stream->m_owner);
		if (channel != 0xff) {
			s_flags = 0;
			stream->m_sound_handle = sound_CreateHandle(channel);
			Sound.channels[channel].def = (SoundDef *)stream->m_sd;
			Sound.channels[channel].index = ((short *)stream->m_sd)[0xd];
			Sound.channels[channel].def_index = -1;
			Sound.channels[channel].volumeMod = 0x400;
			MobyInstance *owner = stream->m_owner;
			Sound.channels[channel].pitchMod = 0;
			Sound.channels[channel].pAmbient = 0;
			Sound.channels[channel].pMoby = owner;
			Sound.channels[channel].offset.v = 0;
			if (stream->m_owner) {
				vec4 &v_ = Sound.channels[channel].pos;
				v_ = stream->m_owner->pos;
				((float *)&v_)[2] += 1.0f;
			} else {
				s_flags = 0x11;
				vecStoreZero(Sound.channels[channel].pos.v);
			}
			Sound.channels[channel].handle = -1;
			Sound.channels[channel].flags = s_flags;
			Sound.channels[channel].status = 8;
			Sound.channels[channel].pitch = 0;
			Sound.channels[channel].occlpos = 0;
			ret = 1;
			pvs_flags = 1;
			if (stream->m_flags & 2) pvs_flags = 5;
			snd_PlayVAGStreamByLocEx_CB(left, right, 0, 0, 0x400, 0, vol_group, 0, 0, pvs_flags, StreamInterface3::Callback_PlayVAGStreamByLoc, stream->m_stream_handle);
			stream->m_state = 3;
		}
	}
	return ret;
}


GAME_SECTION(Start___dupe2) void StreamInterface::Start(Stream *stream)
{
	snd_ContinueVAGStream(stream->m_989_handle);
}

GAME_SECTION(SetGain___dupe2) void StreamInterface::SetGain(Stream *stream)
{
	int gain = (int)(stream->m_master_gain * stream->m_fade_gain * 1024.0f);
	SoundChannelHandle *ch;
	if (gain > 1024) {
		gain = 1024;
	}
	ch = sound_GetChannelFromHandle(stream->m_sound_handle);
	if (ch) {
		((short *)ch)[6] = gain;
	}
}

GAME_SECTION(GetLocs) void StreamInterface::GetLocs(int track, int type, int *left, int *right, char *sz_filename)
{
	*left = 0;
	*right = 0;
	switch (type) {
	case 2: {
		int language = SettingsLanguage[0];
		if (language) language--;
		if ((&g_wad.audio.help)[language][track].offset) {
			*left = (&g_wad.audio.help)[language][track].offset + g_wad.audio.sector;
		}
		break;
	}
	case 0: {
		int language = SettingsLanguage[0];
		if (language) language--;
		if (g_wad.levelaudio.bindata[track + language].offset) {
			*left = g_wad.levelaudio.sector + g_wad.levelaudio.bindata[track + language].offset;
		}
		break;
	}
	case 3:
		if ((&g_wadLevelScene.scenes[track].speech)[(unsigned char)bootSettings.Language * 2]) {
			*left = g_wad.levelscene.sector + (&g_wadLevelScene.scenes[track].speech)[(unsigned char)bootSettings.Language * 2];
			if (*(int *)(track * 0x14c + (unsigned char)bootSettings.Language * 8 + (int)g_sceneSpeechRight)) {
				*right = g_wad.levelscene.sector + *(int *)(track * 0x14c + (unsigned char)bootSettings.Language * 8 + (int)g_sceneSpeechRight);
			}
		}
		break;
	case 4:
		if (g_wad.levelaudio.bindata[track].offset) {
			*left = g_wad.levelaudio.sector + g_wad.levelaudio.bindata[track].offset;
		}
		break;
	case 1: {
		int language = SettingsLanguage[0];
		if (language) language--;
		if (g_wad.audio.vendor[track + language].offset) {
			*left = g_wad.audio.sector + g_wad.audio.vendor[track + language].offset;
		}
		break;
	}
	case 6:
		if (g_wad.audio.global_sfx[track].offset) {
			*left = g_wad.audio.sector + g_wad.audio.global_sfx[track].offset;
		}
		if (g_wad.audio.global_sfx[track + 1].offset) {
			*right = g_wad.audio.sector + g_wad.audio.global_sfx[track + 1].offset;
		}
		break;
	}
}

GAME_SECTION(Callback_PlayVAGStreamByLoc) void StreamInterface3::Callback_PlayVAGStreamByLoc(unsigned int _989_handle, unsigned long data)
{
	Stream *stream = StreamInterface::GetStreamFromHandle(data);
	if (stream) {
		if (_989_handle != 0) {
			SoundChannelHandle *channel = sound_GetChannelFromHandle(stream->m_sound_handle);
			if (channel) {
				channel->handle = _989_handle;
				stream->m_989_handle = _989_handle;
				stream->m_state = 3;
			}
		} else {
			StreamInterface::Free(stream);
		}
	}
}

GAME_SECTION(Callback_IsVAGStreamBuffered) void StreamInterface3::Callback_IsVAGStreamBuffered(unsigned int ret_val, unsigned long data)
{
	Stream *stream = StreamInterface::GetStreamFromHandle(data);
	if (stream && ret_val != 0 && ret_val != 0xffffffff && stream->m_state == 3) {
		stream->m_state = 4;
	}
}

GAME_SECTION(Callback_SoundIsStillPlaying) void StreamInterface2::Callback_SoundIsStillPlaying(unsigned int ret_val, unsigned long data)
{
	Stream *stream = StreamInterface::GetStreamFromHandle(data);
	if (stream && ret_val == 0 && stream->m_989_handle != 0xffffffff) {
		StreamInterface::Free(stream);
	}
}
