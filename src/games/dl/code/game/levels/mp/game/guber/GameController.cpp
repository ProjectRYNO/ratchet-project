// Level image mp, .text piece game/guber/GameController at 0x0061ed38 (0x7d78 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GB_SendGameStateCallback, GB_SendGameStateCallback);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", GB_ReceiveGameStateCallback__FP20tNW_GameStateMessage);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", GB_InitMPHelp__Fv);
SAME_AS_BOOT(GB_DisplayFragMess, GB_DisplayFragMess);
SAME_AS_BOOT(GB_DisplayGameOverMsg, GB_DisplayGameOverMsg);
SAME_AS_BOOT(GB_DisplayDroppedPlayerMsg, GB_DisplayDroppedPlayerMsg);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", GB_RegisterDroppedPlayerMsg__FPc);
SAME_AS_BOOT(ClearJuggernaut, ClearJuggernaut);
SAME_AS_BOOT(GB_UpdateJuggernaut, GB_UpdateJuggernaut);
SAME_AS_BOOT(GB_CheckForCheaters, GB_CheckForCheaters);
SAME_AS_BOOT(GB_GetNumStartPlayersAndTeams, GB_GetNumStartPlayersAndTeams);
SAME_AS_BOOT(GB_UpdateGameController__Fv, FUN_00542168);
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
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", GB_GetNumEnabledWeapons__Fv);
SAME_AS_BOOT(GB_StartGameStatsAdjust, GB_StartGameStatsAdjust);
SAME_AS_BOOT(GB_EndGameStatsAdjust, InitForCheats);
SAME_AS_BOOT(GB_GetPlayerScore, GB_GetPlayerScore);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", GB_InitNodesOwnedList__Fv);
SAME_AS_BOOT(GB_UpdateNodesOwnedList, GB_UpdateNodesOwnedList);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", GB_SetNodesOwnedList__Fiii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", GB_InitPlayerHillTimeList__Fv);
SAME_AS_BOOT(GB_UpdatePlayerHillReward, GB_UpdatePlayerHillReward);
SAME_AS_BOOT(GB_UpdatePlayerHillTimeList, GB_UpdatePlayerHillTimeList);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", GB_SetPlayerHillTimeCapture__Fii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", GB_GetPlayerHillTimeCapture__Fi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", GB_SetPlayerHillTimeRelease__Fii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", GB_InitNodeLockDown__Fv);
SAME_AS_BOOT(GB_UpdateNodeLockDown, GB_UpdateNodeLockDown);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", GB_InitHomeNodes__Fv);
SAME_AS_BOOT(GB_SetupMPHud, GB_SetupMPHud);
SAME_AS_BOOT(GB_UpdateMPHud, GB_UpdateMPHud);
SAME_AS_BOOT(func_006266B8, func_00448F90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", Gadget_GetConstantsChecksum__Fv);
SAME_AS_BOOT(func_006267C0, func_00438C80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", Gadget_UnFudge__FiRss);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", Gadget_UnFudge__FiRff);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", Gadget_ApplyConstantsToDefs__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GameController", func_00626A88);
