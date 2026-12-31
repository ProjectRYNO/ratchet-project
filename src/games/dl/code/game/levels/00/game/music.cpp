// Level image 00, .text piece game/music at 0x005fec08 (0x1138 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(music_LoadBankCB, music_LoadBankCB);
SAME_AS_BOOT(music_LoadCoreBank, music_LoadCoreBank);
SAME_AS_BOOT(func_005FEC88, func_00438C80);
SAME_AS_BOOT(music_PreseekTrack, music_PreseekTrack);
SHARED(music_StartRandomTrack__Fiii, music_StartRandomTrack__Fiii);
SAME_AS_BOOT(music_StartTrack, music_StartTrack);
SAME_AS_BOOT(music_StartTrackBody, music_StartTrackBody);
SAME_AS_BOOT(music_Transition, music_Transition);
SHARED(music_SetTransition__Fii, music_SetTransition__Fii);
SAME_AS_BOOT(music_Stop, music_Stop);
SAME_AS_BOOT(music_Pause, music_Pause);
SAME_AS_BOOT(music_Unpause, music_Unpause);
SAME_AS_BOOT(music_UnpauseDelay, music_UnpauseDelay);
SAME_AS_BOOT(music_UpdateStream, music_UpdateStream);
SAME_AS_BOOT(music_Update, music_Update);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/music", func_005FFA48);
SAME_AS_BOOT(music_Sync, music_Sync);
SAME_AS_BOOT(func_005FFAD8, func_00438C80);
SAME_AS_BOOT(music_PreseekCB, music_PreseekCB);
SAME_AS_BOOT(music_PreseekTrackCB, music_PreseekTrackCB);
SAME_AS_BOOT(music_StartCB, music_StartCB);
SAME_AS_BOOT(music_StartBodyCB, music_StartBodyCB);
SAME_AS_BOOT(music_StartHeadCB, music_StartHeadCB);
SAME_AS_BOOT(music_FreshenCB, music_FreshenCB);
SAME_AS_BOOT(music_QueueLengthCB, music_QueueLengthCB);
SAME_AS_BOOT(music_TimeRemainingCB, music_TimeRemainingCB);
