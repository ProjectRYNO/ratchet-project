// Level image 00, .text piece game/sound at 0x0066a9f8 (0x33b8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(sound_CreateHandle, sound_CreateHandle);
SAME_AS_BOOT(SOUND_PLAY_LOOP, SOUND_PLAY_LOOP);
SAME_AS_BOOT(sound_CamOfs, sound_CamOfs);
SAME_AS_BOOT(sound_Occl, sound_Occl);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/sound", sound_GetFade);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/sound", func_0066ACD8);
SAME_AS_BOOT(sound_GetFade___dupe2, sound_GetFade___dupe2);
SAME_AS_BOOT(sound_GetPan, sound_GetPan);
SAME_AS_BOOT(sound_setVolumes, sound_setVolumes);
SAME_AS_BOOT(func_0066B168, func_00459750);
SAME_AS_BOOT(sound_LevelInit, sound_LevelInit);
SAME_AS_BOOT(sound_Update, sound_Update);
SHARED(sound_UpdateSplitScreen__Fv, sound_UpdateSplitScreen__Fv);
SAME_AS_BOOT(IsMobyPlayingSound, IsMobyPlayingSound);
SAME_AS_BOOT(func_0066CC60, func_004E19D0);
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
SAME_AS_BOOT(func_0066D508, func_0044D930);
SHARED(sound_AmbientPlay__FUiUiP13SoundInstancei, sound_AmbientPlay__FUiUiP13SoundInstancei);
SAME_AS_BOOT(sound_FootstepPlay, sound_FootstepPlay);
SAME_AS_BOOT(sound_SetOffset, sound_SetOffset);
SAME_AS_BOOT(func_0066D6A8, func_00438C80);
SHARED(func_0066D6B0, func_0058FC10);
SHARED(func_0066D6E8, func_0058FC80);
SAME_AS_BOOT(func_0066D758, SetPmMemory);
SHARED(func_0066D760, func_0058FCF8);
SHARED(func_0066D810, func_0058FDA8);
SAME_AS_BOOT(sound_StopAllSounds, sound_StopAllSounds);
SAME_AS_BOOT(sound_BasicCB, music_LoadBankCB);
SAME_AS_BOOT(sound_PlayCB, sound_PlayCB);
SAME_AS_BOOT(sound_FreshenCB, sound_FreshenCB);
SAME_AS_BOOT(func_0066D9D0, func_0045C578);
SAME_AS_BOOT(lineEmitterSetAttrib, lineEmitterSetAttrib);
SHARED(lineEmitterUpdate__FP11lineEmitter, lineEmitterUpdate__FP11lineEmitter);
SAME_AS_BOOT(sound_initLineEmitters, sound_initLineEmitters);
SAME_AS_BOOT(func_0066DD98, func_004E25D0);
