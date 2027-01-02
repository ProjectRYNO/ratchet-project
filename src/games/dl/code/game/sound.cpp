#include "common.h"
#include "game_section.h"
#include "vector.h"
#include "guber/Hero.h"
#include "guber/RemoteHero.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mobyutil.h"
#include "gameglobals.h"
#include "globals.h"
#include "wad.h"
#include "sound.h"
#include "stream.h"


struct SoundInstance;
struct lineEmitter {
	/* 0x00 */ unsigned short uniqueId;
	/* 0x02 */ short channels[3];
	/* 0x08 */ float radius;
	/* 0x0c */ unsigned int flags;
	/* 0x10 */ unsigned int sound;
	/* 0x14 */ moby *pOwner;
	/* 0x18 */ int oclass;
	/* 0x1c */ int unk1c;
	/* 0x20 */ float p0[4];
	/* 0x30 */ float p1[4];
	/* 0x40 */ char used;
	/* 0x41 */ unsigned char unused8[3];
	/* 0x44 */ unsigned int unused32[3];
};
extern SoundGlobals Sound __asm__("Sound");
extern lineEmitter gsLineEmitters[12] __asm__("gsLineEmitters");
unsigned short sound_unique_id __asm__("D_21FCC4") GAME_GP_DATA = 0;
extern wadinfo g_wad __asm__("D_001C2040");
extern "C" {
	void snd_PreAllocReverbWorkArea(int, int);
}
SoundData *sound_GetChannelFromHandle(short) __asm__("sound_GetChannelFromHandle");
short sound_CreateHandle(int) __asm__("sound_CreateHandle");
void sound_LevelInit() __asm__("sound_LevelInit");
int IsMobyPlayingSound(moby *, short) __asm__("IsMobyPlayingSound");
void sound_Kill(int) __asm__("sound_Kill");
void sound_KillByChannel(SoundData *) __asm__("sound_KillByChannel");
void sound_BasicCB(unsigned int, unsigned long) __asm__("sound_BasicCB");
void sound_PlayCB(unsigned int, unsigned long) __asm__("sound_PlayCB");
void sound_FreshenCB(unsigned int, unsigned long) __asm__("sound_FreshenCB");
void sound_initLineEmitters() __asm__("sound_initLineEmitters");

short sound_MobyPlay(unsigned int, unsigned int, moby *) __asm__("sound_MobyPlay");
void SOUND_PLAY_LOOP(int &, moby *, int) __asm__("SOUND_PLAY_LOOP");
void sound_KillById(int, moby *) __asm__("sound_KillById");
void sound_KillByMoby(moby *, int) __asm__("sound_KillByMoby");

struct SndMobyClass {
	/* 0x00 */ char unk00[0xd];
	/* 0x0d */ unsigned char sound_cnt;
	/* 0x0e */ char unk0e[0x1a];
	/* 0x28 */ SoundDef *sound_defs;
};
extern unsigned char MobyClassLookup[] __asm__("MobyClassLookup");
extern SndMobyClass *MobyClassPtrs[] __asm__("MobyClassPtrs");
int sound_Play(SoundDef *, unsigned int, moby *, float *, int) __asm__("sound_Play");
static inline SndMobyClass *sound_GetMobyClass(int oClass)
{
	int idx;
	if (oClass < 0) {
		return 0;
	}
	idx = MobyClassLookup[oClass];
	if (idx == 0xff) {
		return 0;
	}
	return MobyClassPtrs[idx];
}
short sound_MobyPlayOClass(int, unsigned int, moby *, int) __asm__("sound_MobyPlay___dupe2");
short sound_MobyPlayPos(int, unsigned int, moby *, float *, int) __asm__("sound_MobyPlay___dupe3");
extern int Level __asm__("Level");
static inline int IsMultiplayerLevel()
{
	return Level == 0 || Level >= 0x28;
}
static inline int sound_GetMinVolume(SoundDef *sd)
{
	int minVolume = sd->minVolume;
	if (IsMultiplayerLevel()) {
		minVolume = 0;
	}
	return minVolume;
}
int sound_GetFade(SoundDef *, float, float, float, bool) __asm__("sound_GetFade");

extern SoundDef *LevelSounds __asm__("LevelSounds");
extern int CoreSoundCnt __asm__("CoreSoundCnt");
extern int LevelSoundCnt __asm__("LevelSoundCnt");

int sound_SetOffset(short handle, vec4 &offset) __asm__("sound_SetOffset");
extern "C" {
	void snd_SendCache();
	int snd_FlushSoundCommands();
	void snd_StopAllSounds();
}
void sound_StopAllSounds() __asm__("sound_StopAllSounds");
void lineEmitterSetAttrib(lineEmitter *pEmitter, unsigned int attrib, void *value) __asm__("lineEmitterSetAttrib");

int sound_GetFade(SoundData *, s128 &, s128 *, bool) __asm__("sound_GetFade___dupe2");


extern Hero *g_Hero[10] __asm__("g_Hero");
int sound_GetFreeChannel(MobyInstance *) __asm__("sound_GetFreeChannel");
















typedef struct duckerDef {
	/* 0x00 */ int source_group;
	/* 0x04 */ int target_groups;
	/* 0x08 */ int full_duck_mult;
	/* 0x0c */ int attack_time;
	/* 0x10 */ int release_time;
} duckerDef_t;
extern "C" void snd_StartSoundSystemEx(int);
extern "C" void snd_SetPlaybackMode(int);
extern "C" void snd_SetReverbMode(int);
extern "C" void snd_SetGroupVoiceRange(int, int, int);
extern "C" void snd_SetMasterVolume(int, int);
extern "C" void snd_SetMasterVolumeDucker(int, duckerDef_t *);
void sound_Init() __asm__("sound_Init");

GAME_SECTION(sound_CreateHandle) short sound_CreateHandle(int channel)
{
	unsigned short id;
	if (channel == -1) return -1;
	id = sound_unique_id;
	sound_unique_id++;
	Sound.channels[channel].unique_id = id;
	sound_unique_id = sound_unique_id % 0x3ff;
	return channel | (id << 6);
}

GAME_SECTION(SOUND_PLAY_LOOP) void SOUND_PLAY_LOOP(int &handle, moby *pMoby, int sound_id)
{
	SoundData *channel = sound_GetChannelFromHandle(handle);
	if (channel == 0 || (pMoby == channel->pMoby && channel->status == 0)) {
		handle = sound_MobyPlay(sound_id, 4, pMoby);
	}
}

void MB_randSphere(vec4 &, float, float) __asm__("MB_randSphere");
int CollLine_Fix(vec4 *start, vec4 *end, int flags, moby *pIgnore, void *pOut) __asm__("CollLine_Fix");
extern COLLOUTPUT CollOutput __asm__("CollOutput");
void sound_CamOfs(vec4 &cam_ofs_pos, vec4 *pos) __asm__("sound_CamOfs");
GAME_SECTION(sound_CamOfs) void sound_CamOfs(vec4 &cam_ofs_pos, vec4 *pos)
{
	if (!pos) pos = &Camera.pos;
	MB_randSphere(cam_ofs_pos, 0.5f, 6.0f);
	/* Code-free extra use of cam_ofs_pos. GCC 2.95 ranks global allocnos by
	   log2(refs) * refs / live length; with 8 refs instead of 7, cam_ofs_pos
	   outranks pos and takes $16, as in retail. */
	__asm__("" : : "r"(&cam_ofs_pos));
	{
		register s128 p __asm__("vf1") = pos->v;
		register s128 c __asm__("vf2") = cam_ofs_pos.v;
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(c) : "j"(p));
		cam_ofs_pos.v = c;
	}
	if (CollLine_Fix(pos, &cam_ofs_pos, 0x82, Sound.occl_ignore, 0)) {
		/* Pull the offset back to 3/4 of the way to the hit point. */
		register s128 p __asm__("vf3") = pos->v;
		register s128 ip __asm__("vf1");
		VU0_OP("lqc2 %0, 0(%1)" : "=j"(ip) : "r"(&CollOutput.ip));
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(ip) : "j"(p));
		register s128 d __asm__("vf2");
		VU0_OP("vmove.xyzw %0, %1" : "=j"(d) : "j"(ip));
		register s128 s __asm__("vf3");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(s) : "r"(0x3f400000));
		d = vecScale3Free(d, s);
		cam_ofs_pos.v = d;
		register s128 p2 __asm__("vf1") = pos->v;
		d = vecAdd3Free(d, p2);
		cam_ofs_pos.v = d;
	}
}

s128 VecLimitLen3(s128 v, float len) __asm__("VecLimitLen3");
int sound_Occl(SoundData *channel, vec4 &camofspos, vec4 *pos) __asm__("sound_Occl");
GAME_SECTION(sound_Occl) int sound_Occl(SoundData *channel, vec4 &camofspos, vec4 *pos)
{
	/* One frame object: delta's address escapes to CollLine_Fix, which keeps
	   retail's otherwise dead store of the squared distance at 0($sp). */
	struct {
		/* 0x00 */ vec4 tmp;
		/* 0x10 */ vec4 delta;
	} v;
	if (!pos) pos = &Camera.pos;
	register s128 p __asm__("vf2") = pos->v;
	register s128 c __asm__("vf1") = channel->pos.v;
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(c) : "j"(p));
	register s128 s __asm__("vf3");
	VU0_ASM("qmtc2.ni %1, %0" : "=j"(s) : "r"(0x3f400000));
	v.delta.v = c;
	register s128 d __asm__("vf2") = v.delta.v;
	d = vecScale3Free(d, s);
	v.delta.v = d;
	register s128 r __asm__("vf3") = VecLimitLen3(d, 64.0f);
	register s128 cam __asm__("vf1") = camofspos.v;
	register s128 one __asm__("vf4") = vecOneFree();
	v.delta.v = r;
	register s128 p2 __asm__("vf2") = pos->v;
	r = vecAdd3Free(r, p2);
	cam = vecSub3Free(cam, r);
	v.delta.v = r;
	cam = vecSquareSelfFree(cam);
	one = vecSum3Free(one, cam);
	v.tmp.v = one;
	float dist = vecXFloat(one);
	if (dist > 900.0f) return 0;
	return CollLine_Fix(&camofspos, &v.delta, 0x82, channel->pMoby, 0);
}

GAME_SECTION(sound_GetFade) int sound_GetFade(SoundDef *sd, float dist, float minRange, float maxRange, bool bForceExp)
{
	int vol;
	int minVolume = sd->minVolume;
	bool bMute = Level == 0 || Level >= 40;
	if (bMute) minVolume = 0;
	if ((sd->flags & 1) || bForceExp) {
		if (dist <= minRange) {
			vol = sd->maxVolume;
		} else if (maxRange <= dist) {
			vol = minVolume;
		} else {
			float a = maxRange - dist;
			float b = maxRange - minRange;
			vol = minVolume + (int)(a * a * (float)(sd->maxVolume - minVolume) / (b * b));
		}
	} else {
		if (dist <= minRange) {
			vol = sd->maxVolume;
		} else if (maxRange <= dist) {
			vol = minVolume;
		} else {
			vol = minVolume + (int)((maxRange - dist) * (float)(sd->maxVolume - minVolume) / (maxRange - minRange));
		}
	}
	return vol;
}

GAME_SECTION(sound_GetFade___dupe2) int sound_GetFade(SoundData *channel, s128 &soundPos, s128 *camPos, bool bForceExp)
{
	volatile s128 tmp;
	volatile s128 tmp2;
	float dist;
	if (!camPos) camPos = &Camera.pos.v;
	{
		s128 c = *camPos;
		s128 one;
		register s128 d __asm__("vf1");
		one = vecOne();
		d = soundPos;
		d = vecSub3(d, c);
		d = vecSquareSelf(d);
		one = vecSum3(one, d);
		qSqrt(one);
		tmp = one;
		qWait();
		VU0_OP("vaddq.x %0, vf0, Q" : "=j"(d));
		tmp2 = d;
		VU0_OP("qmfc2.ni %0, %1" : "=r"(dist) : "j"(d));
	}
	return sound_GetFade(channel->def, dist, channel->def->minRange, channel->def->maxRange, bForceExp);
}

extern GAMECAMERA GameCamera[4] __asm__("GameCamera");
float FastArcTan(float, float) __asm__("FastArcTan");
float FastSubRots(float, float) __asm__("FastSubRots");
float FastAddRots(float, float) __asm__("FastAddRots");
int sound_GetPan(SoundData *channel, vec4 &pos) __asm__("sound_GetPan");
void FastMemCopy16(void *dst, const void *src, int size) __asm__("FastMemCopy16");
extern int gGroupVolumes[6] __asm__("gGroupVolumes");
extern int gFadeVolumes[6] __asm__("gFadeVolumes");
/* D23 word view of bootSettings: the volume settings at 0x0c (music), 0x10 (effects) and 0x14 (dialog) */
extern int bootSettingsWords[6] __asm__("bootSettings");
void sound_setVolumes() __asm__("sound_setVolumes");
GAME_SECTION(sound_setVolumes) void sound_setVolumes()
{
	int i;
	FastMemCopy16(Sound.vol_backup, &Sound, 0x20);
	Sound.sfxVol = gGroupVolumes[0] * gFadeVolumes[0] * bootSettingsWords[4] >> 20;
	Sound.musicVol = gGroupVolumes[1] * gFadeVolumes[1] * bootSettingsWords[3] >> 20;
	Sound.dialogVol = gGroupVolumes[2] * gFadeVolumes[2] * bootSettingsWords[5] >> 20;
	Sound.ambientVol = gGroupVolumes[3] * gFadeVolumes[3] * bootSettingsWords[4] >> 20;
	Sound.shellVol = gGroupVolumes[4] * gFadeVolumes[4] * bootSettingsWords[4] >> 20;
	Sound.mpegVol = gGroupVolumes[5] * gFadeVolumes[5] * bootSettingsWords[4] >> 20;
	{
		int *pOld = Sound.vol_backup;
		int *pNew = &Sound.sfxVol;
		for (i = 0; i < 6; i++) {
			int bit = *pOld != *pNew;
			pOld++;
			pNew++;
			Sound.volFlags |= bit << i;
		}
	}
}

GAME_SECTION(sound_Init) void sound_Init()
{
	int i;
	duckerDef_t ducker;
	vec4 *pv;
	i = 3;
	pv = Sound.cam_history + i;
	for (i = 0; i < 4; i++) (pv--)->v = 0;
	Sound.cam_history_pos = 0;
	Sound.load_busy = 0;
	for (i = 0x33; i >= 0; i--) {
		Sound.channels[0x33 - i].handle = 0;
		Sound.channels[0x33 - i].status = 0;
	}
	snd_StartSoundSystemEx(2);
	snd_SetPlaybackMode(bootSettings.Stereo == 0);
	snd_SetReverbMode(1);
	snd_SetGroupVoiceRange(1, 0x18, 0x2f);
	snd_SetGroupVoiceRange(2, 0x18, 0x2f);
	snd_SetGroupVoiceRange(4, 0x18, 0x2f);
	snd_SetGroupVoiceRange(5, 0x18, 0x2f);
	snd_SetGroupVoiceRange(6, 0x18, 0x2f);
	snd_SetGroupVoiceRange(7, 0x18, 0x2f);
	sound_setVolumes();
	snd_SetMasterVolume(0, Sound.sfxVol);
	snd_SetMasterVolume(1, Sound.musicVol);
	snd_SetMasterVolume(2, Sound.dialogVol);
	snd_SetMasterVolume(3, Sound.ambientVol);
	snd_SetMasterVolume(4, Sound.shellVol);
	snd_SetMasterVolume(5, Sound.mpegVol);
	snd_SetMasterVolume(6, Sound.dialogVol);
	snd_SetMasterVolume(7, Sound.dialogVol);
	ducker.source_group = 6;
	ducker.full_duck_mult = 0x6666;
	ducker.target_groups = 0x3b;
	ducker.attack_time = 0x8000;
	ducker.release_time = 0x8000;
	snd_SetMasterVolumeDucker(0, &ducker);
	ducker.target_groups = 0x3b;
	ducker.attack_time = 0x8000;
	ducker.release_time = 0x8000;
	ducker.source_group = 7;
	ducker.full_duck_mult = 0x8ccc;
	snd_SetMasterVolumeDucker(1, &ducker);
	sound_initLineEmitters();
}

GAME_SECTION(sound_LevelInit) void sound_LevelInit()
{
	snd_PreAllocReverbWorkArea(2, g_wad.level.reverb.type);
	GadgetCache::Reset();
}

extern "C" {
	void snd_AutoReverb(int, int, int, int);
	void snd_SetReverbEx(int, int, int, int, int);
	int snd_GetDopplerPitchMod(int);
	void snd_StopSound(u32);
	void snd_SoundIsStillPlaying_CB(u32, void (*)(u32, unsigned long), unsigned long);
	void snd_SetSoundParams_CB(u32, u32, int, int, int, int, void (*)(u32, unsigned long), unsigned long);
	void snd_PlaySoundVolPanPMPB_CB(u32, int, int, int, int, int, void (*)(u32, unsigned long), unsigned long);
}
extern float NtscPalFrameTimeInSecondsFloat __asm__("NtscPalFrameTimeInSecondsFloat");
extern int gameMode __asm__("gameMode");
extern u8 InFrontEnd __asm__("InFrontEnd");
extern int KLUDGEVOL __asm__("D_21EDA0");
extern vec4 sound_ZeroVel __asm__("D_21FCD0");
extern int worldUpdateTime __asm__("worldUpdateTime");
extern int g_gameType __asm__("g_gameType");
extern StreamInterface StreamSys __asm__("StreamSys");
Hero *GB_GetLocalHeroFromSlot(int) __asm__("GB_GetLocalHeroFromSlot");
void FastMemSet(void *, int, int) __asm__("FastMemSet");
int FastDecTimer(int &) __asm__("FastDecTimer");
int FastCountChars(void *, int) __asm__("FastCountChars");
void music_Update() __asm__("music_Update");
void astrmProcess() __asm__("Process");
void gadgetCacheProcess() __asm__("Process___dupe2");

static inline u8 sound_IsMpLevel()
{
	int mp = 0;
	if (Level == 0 || Level >= 0x28)
		mp = 1;
	return mp;
}

int sound_Update() __asm__("sound_Update");

GAME_SECTION(IsMobyPlayingSound) int IsMobyPlayingSound(moby *pMoby, short handle)
{
	int ret = 0;
	SoundData *channel = sound_GetChannelFromHandle(handle);
	if (channel) {
		if (pMoby == channel->pMoby) ret = channel->status != 0;
	}
	return ret;
}

JUNK_ASM(func_004E19D0,
	"\tdaddu $2, $7, $0\n"
	"\tnop\n");

GAME_SECTION(sound_KillById) void sound_KillById(int sound_id, moby *pMoby)
{
	int i;
	SoundData *channel = Sound.channels;
	for (i = 0x33; i >= 0; i--) {
		if ((pMoby == 0 || pMoby == channel->pMoby) && sound_id == channel->def_index) {
			sound_KillByChannel(channel);
		}
		channel++;
	}
}

GAME_SECTION(sound_KillByMoby) void sound_KillByMoby(moby *pMoby, int bLoopingSoundsOnly)
{
	int i;
	SoundData *channel;
	if (pMoby) {
		channel = Sound.channels;
		for (i = 0x33; i >= 0; i--) {
			if (pMoby == channel->pMoby && (bLoopingSoundsOnly == 0 || (channel->flags & 4))) {
				sound_KillByChannel(channel);
			}
			channel++;
		}
		pMoby->soundChannel = -1;
	}
}

GAME_SECTION(sound_Kill) void sound_Kill(int handle)
{
	SoundData *channel = sound_GetChannelFromHandle(handle);
	if (channel) sound_KillByChannel(channel);
}

GAME_SECTION(sound_KillByChannel) void sound_KillByChannel(SoundData *channel)
{
	unsigned char status = channel->status;
	if (status == 7) {
		channel->pMoby = 0;
		channel->pAmbient = 0;
		channel->status = 0;
		return;
	}
	if (status != 0 && status != 6) channel->status = 4;
}

GAME_SECTION(sound_GetFreeChannel) int sound_GetFreeChannel(MobyInstance *pMoby)
{
	int i;
	int max_channel = 0x2a;
	int iHeroLoopIndex;
	Hero *pLoopHero;
	if (pMoby) {
		for (iHeroLoopIndex = 0, pLoopHero = g_Hero[0]; iHeroLoopIndex < 10; iHeroLoopIndex++, pLoopHero = g_Hero[iHeroLoopIndex]) {
			if (!pLoopHero) continue;
			if (pLoopHero->pMoby != pMoby) continue;
			if (!pLoopHero->isLocal) continue;
			max_channel = 0x34;
			break;
		}
	}
	for (i = 0; i < max_channel; i++) {
		if (!Sound.channels[i].status) break;
	}
	return i == max_channel ? -1 : i;
}

Guber *GetObject(MobyInstance *moby) __asm__("GetObject___dupe3");
int IsFPSModeActive(Hero *pHero) __asm__("IsFPSModeActive");
extern int kGidObjectTypeMask __asm__("kGidObjectTypeMask");
extern int kGidObjectTypeShift __asm__("kGidObjectTypeShift");
extern int screenMode __asm__("screenMode");
extern int g_gameType __asm__("g_gameType");
extern int SplitScreenHeadroom __asm__("D_21DD88");
int MB_rand(int) __asm__("MB_rand");

GAME_SECTION(sound_MobyPlay) short sound_MobyPlay(unsigned int sound, unsigned int flags, moby *pMoby)
{
	SndMobyClass *pClass;
	int channel;
	if (!pMoby) return -1;
	pClass = (SndMobyClass *)pMoby->pClass;
	if (!pClass) return -1;
	if (!pClass->sound_defs) return -1;
	if ((int)sound >= pClass->sound_cnt) return -1;
	channel = sound_Play((SoundDef *)((char *)pClass->sound_defs + sound * 0x20), flags, pMoby, 0, 0x400);
	if (channel >= 0) {
		SoundData *ch = (SoundData *)((char *)&Sound + channel * sizeof(SoundData));
		((SoundData *)((char *)ch + 0x2c0))->pMoby = pMoby;
		((SoundData *)((char *)ch + 0x2c0))->def_index = sound;
		((SoundData *)((char *)ch + 0x2c0))->oClass = -1;
	}
	return sound_CreateHandle(channel);
}

GAME_SECTION(sound_MobyPlay___dupe3) short sound_MobyPlayPos(int sound, unsigned int flags, moby *pMoby, float *pos, int oClass)
{
	SndMobyClass *pClass = MobyClassPtrs[MobyClassLookup[oClass]];
	int channel;
	if (!pClass) {
		return -1;
	}
	if (!pClass->sound_defs || sound >= pClass->sound_cnt) {
		return -1;
	}
	channel = sound_Play((SoundDef *)((char *)pClass->sound_defs + sound * 0x20), flags, 0, pos, 0x400);
	if (channel >= 0) {
		SoundData *ch = (SoundData *)((char *)&Sound + channel * sizeof(SoundData));
		((SoundData *)((char *)ch + 0x2c0))->pMoby = pMoby;
		((SoundData *)((char *)ch + 0x2c0))->def_index = sound;
		((SoundData *)((char *)ch + 0x2c0))->oClass = oClass;
	}
	return sound_CreateHandle(channel);
}

short sound_CorePlay(unsigned int sound, unsigned int flags, moby *pMoby) __asm__("sound_CorePlay");
GAME_SECTION(sound_CorePlay) short sound_CorePlay(unsigned int sound, unsigned int flags, moby *pMoby)
{
	int channel;
	if (sound == 0xffffffff) return -1;
	if (!LevelSounds) return -1;
	if ((int)sound >= CoreSoundCnt) return -1;
	channel = sound_Play(LevelSounds + sound, flags, pMoby, 0, 0x400);
	if (channel >= 0) {
		SoundGlobals *g = (SoundGlobals *)((char *)&Sound + channel * sizeof(SoundData));
		g->channels[0].pMoby = pMoby;
		g->channels[0].def_index = sound;
	}
	return sound_CreateHandle(channel);
}

JUNK_ASM(func_004E2278,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

short sound_FootstepPlay(unsigned int ground_type, unsigned int right_foot, unsigned int magneboots, unsigned int flags, moby *pMoby, int vol_mod) __asm__("sound_FootstepPlay");
GAME_SECTION(sound_FootstepPlay) short sound_FootstepPlay(unsigned int ground_type, unsigned int right_foot, unsigned int magneboots, unsigned int flags, moby *pMoby, int vol_mod)
{
	int channel;
	int sound;
	if (ground_type == 0xffffffff) return -1;
	sound = ground_type * 4 + right_foot * 2 + magneboots + CoreSoundCnt;
	if (sound >= LevelSoundCnt) return -1;
	channel = sound_Play(LevelSounds + sound, flags, pMoby, 0, vol_mod);
	if (channel >= 0) {
		SoundGlobals *g = (SoundGlobals *)((char *)&Sound + channel * sizeof(SoundData));
		g->channels[0].pMoby = pMoby;
		g->channels[0].def_index = sound;
	}
	return sound_CreateHandle(channel);
}

GAME_SECTION(sound_SetOffset) int sound_SetOffset(short handle, vec4 &offset)
{
	SoundData *channel = sound_GetChannelFromHandle(handle);
	if (channel) {
		channel->flags |= 0x40;
		channel->offset = offset;
	}
	return 1;
}

JUNK_ASM(func_004E2388,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tsw $3, 0x4($6)\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n");

GAME_SECTION(sound_StopAllSounds) void sound_StopAllSounds()
{
	int i;
	vec4 *pv;
	snd_SendCache();
	snd_FlushSoundCommands();
	snd_StopAllSounds();
	while (snd_FlushSoundCommands()) {
	}
	pv = Sound.cam_history;
	for (i = 3; i >= 0; i--) {
		pv[i].v = 0;
	}
	Sound.cam_history_pos = 0;
	for (i = 0x33; i >= 0; i--) {
		Sound.channels[0x33 - i].handle = 0;
		Sound.channels[0x33 - i].status = 0;
	}
	sound_initLineEmitters();
}

GAME_SECTION(sound_BasicCB) void sound_BasicCB(unsigned int ret_val, unsigned long data)
{
	unsigned int *handle = (unsigned int *)(int)data;
	if (handle) *handle = ret_val;
}

GAME_SECTION(sound_PlayCB) void sound_PlayCB(unsigned int ret_val, unsigned long data)
{
	SoundData *channel = (SoundData *)(int)data;
	if (channel) {
		channel->handle = ret_val;
		if (ret_val != 0) {
			if (channel->status == 1) {
				channel->status = 2;
				return;
			}
		} else {
			channel->pMoby = 0;
			channel->pAmbient = 0;
			channel->status = 0;
		}
	}
}

GAME_SECTION(sound_FreshenCB) void sound_FreshenCB(unsigned int ret_val, unsigned long data)
{
	SoundData *channel = (SoundData *)(int)data;
	if (channel && channel->unused0 == channel->pad16_0) {
		channel->handle = ret_val;
		if (ret_val == 0) {
			channel->pMoby = 0;
			channel->pAmbient = 0;
			channel->status = 0;
		}
		channel->unused0 = 0;
	}
}

JUNK_ASM(func_004E24E0,
	"\tlh $2, 0x0($3)\n"
	"\tnop\n");

GAME_SECTION(lineEmitterSetAttrib) void lineEmitterSetAttrib(lineEmitter *pEmitter, unsigned int attrib, void *value)
{
	switch (attrib) {
	case 3:
		pEmitter->flags = *(unsigned int *)value;
		break;
	case 0:
		*(vec4 *)pEmitter->p0 = *(vec4 *)value;
		break;
	case 1:
		*(vec4 *)pEmitter->p1 = *(vec4 *)value;
		break;
	case 2:
		pEmitter->radius = *(float *)value;
		break;
	case 4:
		pEmitter->sound = *(unsigned int *)value;
		break;
	case 5:
		pEmitter->pOwner = (moby *)value;
		break;
	case 6:
		pEmitter->oclass = *(int *)value;
		break;
	}
}

GAME_SECTION(sound_initLineEmitters) void sound_initLineEmitters()
{
	int i;
	for (i = 0; i < 12; i++) {
		gsLineEmitters[i].used = 0;
		gsLineEmitters[i].channels[0] = -1;
		gsLineEmitters[i].channels[1] = -1;
		gsLineEmitters[i].channels[2] = -1;
		gsLineEmitters[i].flags = 0;
		gsLineEmitters[i].radius = 0.0f;
		gsLineEmitters[i].uniqueId = 0xffff;
		gsLineEmitters[i].sound = 0xffffffff;
		gsLineEmitters[i].pOwner = 0;
		gsLineEmitters[i].oclass = -1;
	}
}

JUNK_ASM(func_004E25D0,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tsq $3, 0x30($8)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");
