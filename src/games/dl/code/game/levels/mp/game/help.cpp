// Level image mp, .text piece game/help at 0x004e2f80 (0x1958 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(Help_Reset, Help_Reset);
SAME_AS_BOOT(Help_Update, Help_Update);
SHARED(Help_Draw__Fv, Help_Draw__Fv);
SAME_AS_BOOT(Help_QueueMessage, Help_QueueMessage);
SAME_AS_BOOT(Help_IsMessageInQueue, Help_IsMessageInQueue);
SHARED(Help_RemoveMessage__Fsb, Help_RemoveMessage__Fsb);
SAME_AS_BOOT(Help_QueueMessageOnce, Help_QueueMessageOnce);
SAME_AS_BOOT(Help_QueueMessageOncePerLevel, Help_QueueMessageOncePerLevel);
SHARED(Help_QueueMessageOncePerDeath__Fssi, Help_QueueMessageOncePerDeath__Fssi);
SHARED(Help_QueueMessageOncePerIncompleteMission__Fssi, Help_QueueMessageOncePerIncompleteMission__Fssi);
SAME_AS_BOOT(func_004E3B18, func_00438C80);
SHARED(Help_QueueMessageRepeat__FssUii, Help_QueueMessageRepeat__FssUii);
SAME_AS_BOOT(Help_QueueMessageDelay, Help_QueueMessageDelay);
SAME_AS_BOOT(Help_QueueMessageRepeatDelay, Help_QueueMessageRepeatDelay);
SAME_AS_BOOT(Help_QueueMessageEveryNTimes, Help_QueueMessageEveryNTimes);
SAME_AS_BOOT(Help_QueueMenuMessage, Help_QueueMenuMessage);
SAME_AS_BOOT(Help_KillMenuMessage, Help_KillMenuMessage);
SAME_AS_BOOT(Help_ShutDown, Help_ShutDown);
SAME_AS_BOOT(Help_Kill, Help_Kill);
SAME_AS_BOOT(func_004E4020, func_00438C80);
SAME_AS_BOOT(Help_Resume, Help_Resume);
SAME_AS_BOOT(Help_ClearUsedSinceDeath, Help_ClearUsedSinceDeath);
SAME_AS_BOOT(Help_CheckIfEmptyText, Help_CheckIfEmptyText);
SAME_AS_BOOT(Help_DontAddToHelpLogException, Help_DontAddToHelpLogException);
SAME_AS_BOOT(Help_DoAddToHelpLogException, Help_DoAddToHelpLogException);
SAME_AS_BOOT(msg_string, msg_string);
SAME_AS_BOOT(func_004E41C0, func_00438C80);
SAME_AS_BOOT(msg_string_mtap, msg_string_mtap);
SAME_AS_BOOT(Help_MessageCancelled, Help_MessageCancelled);
SAME_AS_BOOT(Help_MessageCompleted, Help_MessageCompleted);
SAME_AS_BOOT(Help_SetState, Help_SetState);
SAME_AS_BOOT(Help_StopVoice, Help_StopVoice);
SAME_AS_BOOT(Help_AddToLog, Help_AddToLog);
SAME_AS_BOOT(Help_FindIndex, Help_FindIndex);
SAME_AS_BOOT(HelpQueue_Insert, HelpQueue_Insert);
SAME_AS_BOOT(HelpQueue_GetInsertIndex, HelpQueue_GetInsertIndex);
SAME_AS_BOOT(HelpQueue_Advance, HelpQueue_Advance);
SAME_AS_BOOT(HelpQueue_GetNextIndex, HelpQueue_GetNextIndex);
SAME_AS_BOOT(HelpQueue_IsEmpty, HelpQueue_IsEmpty);
