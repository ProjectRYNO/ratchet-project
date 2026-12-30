// Level image 08, .text piece game/sound at 0x005d7470 (0x3840 bytes).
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
SAME_AS_BOOT(func_005D7BE0, func_00459750);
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
SAME_AS_BOOT(func_005D9FD0, func_0044D930);
SHARED(sound_AmbientPlay__FUiUiP13SoundInstancei, sound_AmbientPlay__FUiUiP13SoundInstancei);
SAME_AS_BOOT(sound_FootstepPlay, sound_FootstepPlay);
SAME_AS_BOOT(sound_SetOffset, sound_SetOffset);
SAME_AS_BOOT(func_005DA170, func_00438C80);
SHARED(func_005DA178, func_0058FC10);
SHARED(func_005DA1B0, func_0058FC48);
SHARED(func_005DA1E8, func_0058FC80);
SAME_AS_BOOT(func_005DA258, SetPmMemory);
SHARED(func_005DA260, func_0058FCF8);
SAME_AS_BOOT(func_005DA310, SetPmMemory);
SHARED(func_005DA318, func_0058FDA8);
SAME_AS_BOOT(sound_StopAllSounds, sound_StopAllSounds);
SAME_AS_BOOT(sound_BasicCB, music_LoadBankCB);
SAME_AS_BOOT(sound_PlayCB, sound_PlayCB);
SAME_AS_BOOT(sound_FreshenCB, sound_FreshenCB);
SAME_AS_BOOT(func_005DA4D8, func_0045C578);
SHARED(func_005DA4E0, func_01_00627548);
SAME_AS_BOOT(lineEmitterSetAttrib, lineEmitterSetAttrib);
SHARED(lineEmitterUpdate__FP11lineEmitter, lineEmitterUpdate__FP11lineEmitter);
SAME_AS_BOOT(sound_initLineEmitters, sound_initLineEmitters);
SHARED(func_005DA968, func_01_006279D0);
SHARED(func_005DAA30, func_01_00627A98);
SHARED(func_005DAA50, func_01_00627AB8);
SHARED(func_005DAAA8, func_01_00627B10);
SHARED(func_005DAB10, func_01_00627B78);
SHARED(func_005DAB70, func_01_00627BD8);
SAME_AS_BOOT(func_005DACA8, func_00438C80);
