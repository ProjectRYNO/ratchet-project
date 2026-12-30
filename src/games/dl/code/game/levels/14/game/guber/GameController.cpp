// Level image 14, .text piece game/guber/GameController at 0x00673f80 (0x7a80 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GB_SendGameStateCallback, GB_SendGameStateCallback);
SHARED(GB_ReceiveGameStateCallback__FP20tNW_GameStateMessage, GB_ReceiveGameStateCallback__FP20tNW_GameStateMessage);
SAME_AS_BOOT(func_00674A38, func_00448F90);
SAME_AS_BOOT(GB_DisplayFragMess, GB_DisplayFragMess);
SAME_AS_BOOT(GB_DisplayGameOverMsg, GB_DisplayGameOverMsg);
SAME_AS_BOOT(GB_DisplayDroppedPlayerMsg, GB_DisplayDroppedPlayerMsg);
SHARED(func_00675518, GB_RegisterDroppedPlayerMsg__FPc);
SAME_AS_BOOT(ClearJuggernaut, ClearJuggernaut);
SAME_AS_BOOT(GB_UpdateJuggernaut, GB_UpdateJuggernaut);
SAME_AS_BOOT(GB_CheckForCheaters, GB_CheckForCheaters);
SAME_AS_BOOT(GB_GetNumStartPlayersAndTeams, GB_GetNumStartPlayersAndTeams);
SAME_AS_BOOT(func_00675BD8, FUN_00542168);
SAME_AS_BOOT(GB_GameControllerDisplayKillMessage, GB_GameControllerDisplayKillMessage);
SAME_AS_BOOT(GB_GameControllerHandleReceivedKillMessages, GB_GameControllerHandleReceivedKillMessages);
SAME_AS_BOOT(GB_GameControllerKillReceieved, GB_GameControllerKillReceieved);
SAME_AS_BOOT(_GameControllerHandleReceivedKillMessage, _GameControllerHandleReceivedKillMessage);
SAME_AS_BOOT(GB_GameControllerSessionMasterEndGame, GB_GameControllerSessionMasterEndGame);
SAME_AS_BOOT(GB_GameControllerEndGame__Fii, FUN_00544548);
SAME_AS_BOOT(GB_CheckResurrectionSpot, GB_CheckResurrectionSpot);
SAME_AS_BOOT(GB_FindValidResurrectionSpot, GB_FindValidResurrectionSpot);
SAME_AS_BOOT(GB_GetRandomFirstRez, GB_GetRandomFirstRez);
SAME_AS_BOOT(GB_GetResurrectionSpot, GB_GetResurrectionSpot);
SAME_AS_BOOT(GB_GadgetIdToIndex, GB_GadgetIdToIndex);
SAME_AS_BOOT(GB_IndexToGadgetId, GB_IndexToGadgetId);
SAME_AS_BOOT(GB_IsWeaponEnabled, GB_IsWeaponEnabled);
SAME_AS_BOOT(func_0067A4D0, func_00546A60);
SAME_AS_BOOT(GB_StartGameStatsAdjust, GB_StartGameStatsAdjust);
SAME_AS_BOOT(GB_EndGameStatsAdjust, InitForCheats);
SAME_AS_BOOT(GB_GetPlayerScore, GB_GetPlayerScore);
SAME_AS_BOOT(GB_UpdateNodesOwnedList, GB_UpdateNodesOwnedList);
SAME_AS_BOOT(GB_UpdatePlayerHillReward, GB_UpdatePlayerHillReward);
SAME_AS_BOOT(GB_UpdatePlayerHillTimeList, GB_UpdatePlayerHillTimeList);
SAME_AS_BOOT(GB_UpdateNodeLockDown, GB_UpdateNodeLockDown);
SAME_AS_BOOT(GB_SetupMPHud, GB_SetupMPHud);
SAME_AS_BOOT(GB_UpdateMPHud, GB_UpdateMPHud);
SAME_AS_BOOT(func_0067B460, func_00448F90);
SHARED(func_0067B468, Gadget_GetConstantsChecksum__Fv);
SAME_AS_BOOT(func_0067B568, func_00438C80);
SHARED(func_0067B570, Gadget_UnFudge__FiRss);
SHARED(func_0067B600, Gadget_UnFudge__FiRff);
SHARED(func_0067B6A8, Gadget_ApplyConstantsToDefs__Fv);
SHARED(func_0067B830, func_01_006BDB98);
SHARED(func_0067B9E0, func_01_006BDD48);
