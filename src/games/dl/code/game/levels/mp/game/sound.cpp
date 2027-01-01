// Level image mp, .text piece game/sound at 0x0058ce58 (0x34f0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

#include "sound.h"

extern SoundGlobals Sound __asm__("Sound");
extern SoundDef *LevelSounds __asm__("LevelSounds");
extern int CoreSoundCnt __asm__("CoreSoundCnt");
extern int LevelSoundCnt __asm__("LevelSoundCnt");
int sound_Play(SoundDef *, unsigned int, MobyInstance *, float *, int) __asm__("sound_Play");
int sound_CreateHandle(int) __asm__("sound_CreateHandle");

SAME_AS_BOOT(sound_CreateHandle, sound_CreateHandle);
SAME_AS_BOOT(SOUND_PLAY_LOOP, SOUND_PLAY_LOOP);
SAME_AS_BOOT(sound_CamOfs, sound_CamOfs);
SAME_AS_BOOT(sound_Occl, sound_Occl);
SAME_AS_BOOT(sound_GetFade, sound_GetFade);
SAME_AS_BOOT(sound_GetFade___dupe2, sound_GetFade___dupe2);
SAME_AS_BOOT(sound_GetPan, sound_GetPan);
SAME_AS_BOOT(sound_setVolumes, sound_setVolumes);
SAME_AS_BOOT(func_0058D5C8, func_00459750);
SAME_AS_BOOT(sound_LevelInit, sound_LevelInit);
SAME_AS_BOOT(sound_Update, sound_Update);
SHARED(sound_UpdateSplitScreen__Fv, sound_UpdateSplitScreen__Fv);
SAME_AS_BOOT(IsMobyPlayingSound, IsMobyPlayingSound);
SHARED(sound_IsMobySoundPlayingById__FUiP12MobyInstance, sound_IsMobySoundPlayingById__FUiP12MobyInstance);
SAME_AS_BOOT(sound_KillById, sound_KillById);
SAME_AS_BOOT(sound_KillByMoby, sound_KillByMoby);
SAME_AS_BOOT(sound_Kill, sound_Kill);
SAME_AS_BOOT(sound_KillByChannel, sound_KillByChannel);
SAME_AS_BOOT(sound_GetFreeChannel, sound_GetFreeChannel);
SAME_AS_BOOT(sound_Play, sound_Play);
SAME_AS_BOOT(sound_MobyPlay, sound_MobyPlay);
SAME_AS_BOOT(sound_MobyPlay___dupe2, sound_MobyPlay___dupe2);
SAME_AS_BOOT(sound_MobyPlay___dupe3, sound_MobyPlay___dupe3);
SAME_AS_BOOT(sound_CorePlay, sound_CorePlay);
GAME_SECTION(sound_LevelPlay__FUiUiP12MobyInstancei) short sound_LevelPlay(unsigned int sound, unsigned int flags, MobyInstance *pMoby, int delay)
{
	int channel;

	if (!LevelSounds) {
		return -1;
	}
	sound += CoreSoundCnt;
	if ((int)sound >= LevelSoundCnt) {
		return -1;
	}
	channel = sound_Play(LevelSounds + sound, flags, pMoby, 0, 0x400);
	if (channel >= 0) {
		Sound.channels[channel].pMoby = pMoby;
		Sound.channels[channel].def_index = sound;
		Sound.channels[channel].delay = delay;
	}
	return sound_CreateHandle(channel);
}

SHARED(sound_AmbientPlay__FUiUiP13SoundInstancei, sound_AmbientPlay__FUiUiP13SoundInstancei);
SAME_AS_BOOT(sound_FootstepPlay, sound_FootstepPlay);
SAME_AS_BOOT(sound_SetOffset, sound_SetOffset);
SAME_AS_BOOT(func_0058FC08, func_00438C80);
SHARED(func_0058FC10, func_0058FC10);
SHARED(func_0058FC48, func_0058FC48);
SHARED(func_0058FC80, func_0058FC80);
SAME_AS_BOOT(func_0058FCF0, SetPmMemory);
SHARED(func_0058FCF8, func_0058FCF8);
SHARED(func_0058FDA8, func_0058FDA8);
SAME_AS_BOOT(sound_StopAllSounds, sound_StopAllSounds);
SAME_AS_BOOT(sound_BasicCB, music_LoadBankCB);
SAME_AS_BOOT(sound_PlayCB, sound_PlayCB);
SAME_AS_BOOT(sound_FreshenCB, sound_FreshenCB);
SAME_AS_BOOT(func_0058FF68, func_004E24E0);
SAME_AS_BOOT(lineEmitterSetAttrib, lineEmitterSetAttrib);
SHARED(lineEmitterUpdate__FP11lineEmitter, lineEmitterUpdate__FP11lineEmitter);
SAME_AS_BOOT(sound_initLineEmitters, sound_initLineEmitters);
SAME_AS_BOOT(func_00590330, func_004E25D0);
