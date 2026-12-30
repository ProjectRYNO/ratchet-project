// Level image mp, .text piece game/sound at 0x0058ce58 (0x34f0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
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
SAME_AS_BOOT(func_0058D5C8, func_00459750);
SAME_AS_BOOT(sound_LevelInit, sound_LevelInit);
SAME_AS_BOOT(sound_Update, sound_Update);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", sound_UpdateSplitScreen__Fv);
SAME_AS_BOOT(IsMobyPlayingSound, IsMobyPlayingSound);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", sound_IsMobySoundPlayingById__FUiP12MobyInstance);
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
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", sound_LevelPlay__FUiUiP12MobyInstancei);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", sound_AmbientPlay__FUiUiP13SoundInstancei);
SAME_AS_BOOT(sound_FootstepPlay, sound_FootstepPlay);
SAME_AS_BOOT(sound_SetOffset, sound_SetOffset);
SAME_AS_BOOT(func_0058FC08, func_00438C80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", func_0058FC10);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", func_0058FC48);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", func_0058FC80);
SAME_AS_BOOT(func_0058FCF0, SetPmMemory);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", func_0058FCF8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", func_0058FDA8);
SAME_AS_BOOT(sound_StopAllSounds, sound_StopAllSounds);
SAME_AS_BOOT(sound_BasicCB, music_LoadBankCB);
SAME_AS_BOOT(sound_PlayCB, sound_PlayCB);
SAME_AS_BOOT(sound_FreshenCB, sound_FreshenCB);
SAME_AS_BOOT(func_0058FF68, func_0045C578);
SAME_AS_BOOT(lineEmitterSetAttrib, lineEmitterSetAttrib);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/sound", lineEmitterUpdate__FP11lineEmitter);
SAME_AS_BOOT(sound_initLineEmitters, sound_initLineEmitters);
SAME_AS_BOOT(func_00590330, func_004E25D0);
