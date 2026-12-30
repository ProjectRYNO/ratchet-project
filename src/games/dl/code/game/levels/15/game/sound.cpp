// Level image 15, .text piece game/sound at 0x005f26e8 (0x3840 bytes).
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
SAME_AS_BOOT(sound_GetFade, sound_GetFade);
SAME_AS_BOOT(sound_GetFade___dupe2, sound_GetFade___dupe2);
SAME_AS_BOOT(sound_GetPan, sound_GetPan);
SAME_AS_BOOT(sound_setVolumes, sound_setVolumes);
SAME_AS_BOOT(func_005F2E58, func_00459750);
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
SAME_AS_BOOT(func_005F5248, func_0044D930);
SHARED(sound_AmbientPlay__FUiUiP13SoundInstancei, sound_AmbientPlay__FUiUiP13SoundInstancei);
SAME_AS_BOOT(sound_FootstepPlay, sound_FootstepPlay);
SAME_AS_BOOT(sound_SetOffset, sound_SetOffset);
SAME_AS_BOOT(func_005F53E8, func_00438C80);
SHARED(func_005F53F0, func_0058FC10);
SHARED(func_005F5428, func_0058FC48);
SHARED(func_005F5460, func_0058FC80);
SAME_AS_BOOT(func_005F54D0, SetPmMemory);
SHARED(func_005F54D8, func_0058FCF8);
SAME_AS_BOOT(func_005F5588, SetPmMemory);
SHARED(func_005F5590, func_0058FDA8);
SAME_AS_BOOT(sound_StopAllSounds, sound_StopAllSounds);
SAME_AS_BOOT(sound_BasicCB, music_LoadBankCB);
SAME_AS_BOOT(sound_PlayCB, sound_PlayCB);
SAME_AS_BOOT(sound_FreshenCB, sound_FreshenCB);
SAME_AS_BOOT(func_005F5750, func_0045C578);
SHARED(func_005F5758, func_01_00627548);
SAME_AS_BOOT(lineEmitterSetAttrib, lineEmitterSetAttrib);
SHARED(lineEmitterUpdate__FP11lineEmitter, lineEmitterUpdate__FP11lineEmitter);
SAME_AS_BOOT(sound_initLineEmitters, sound_initLineEmitters);
SHARED(func_005F5BE0, func_01_006279D0);
SHARED(func_005F5CA8, func_01_00627A98);
SHARED(func_005F5CC8, func_01_00627AB8);
SHARED(func_005F5D20, func_01_00627B10);
SHARED(func_005F5D88, func_01_00627B78);
SHARED(func_005F5DE8, func_01_00627BD8);
SAME_AS_BOOT(func_005F5F20, func_00438C80);
