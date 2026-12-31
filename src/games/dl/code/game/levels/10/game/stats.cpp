// Level image 10, .text piece game/stats at 0x0060d038 (0x15a8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(ST_GetMissionRewardData, ST_GetMissionRewardData);
SAME_AS_BOOT(ST_GetMissionRewardData___dupe2, ST_GetMissionRewardData___dupe2);
SAME_AS_BOOT(ST_GetMissionRewards, ST_GetMissionRewards);
SAME_AS_BOOT(ST_GetMissionStatistics, ST_GetMissionStatistics);
SAME_AS_BOOT(func_0060D348, func_004FC288);
SHARED(func_0060D358, func_01_0064FAC8);
SHARED(func_0060D380, func_01_0064FAF0);
SAME_AS_BOOT(ST_GetNumAcquiredSkillPoints, PutDispBuffer);
SAME_AS_BOOT(ST_GetNumAcquiredSkillPoints___dupe2, ST_GetNumAcquiredSkillPoints___dupe2);
SHARED(func_0060D5F8, func_01_0064FD68);
SAME_AS_BOOT(ST_GetSkillPointInfo, ST_GetSkillPointInfo);
SAME_AS_BOOT(ST_GetTotalNumAcquiredSkillPoints, ST_GetTotalNumAcquiredSkillPoints);
SAME_AS_BOOT(ST_AcquiredAllSkillPoints, ST_AcquiredAllSkillPoints);
SAME_AS_BOOT(ST_GetNumDifficultyStars, ST_GetNumDifficultyStars);
SAME_AS_BOOT(ST_GetNumRemainingDifficultyStars, ST_GetNumRemainingDifficultyStars);
SAME_AS_BOOT(ST_RegisterEnemyKill, ST_RegisterEnemyKill);
SAME_AS_BOOT(ST_RegisterStatKill, ST_RegisterStatKill);
SAME_AS_BOOT(ST_CalculateExterminatorCardVisibility, ST_CalculateExterminatorCardVisibility);
SAME_AS_BOOT(ST_GetNumExterminatorCardsCollected, ST_GetNumExterminatorCardsCollected);
SHARED(func_0060E5C0, func_005B87E0);
