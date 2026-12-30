// Level image 02, .text piece game/guber/LevelBox at 0x00670f70 (0x14a8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(GetLevelDef, GetModBasicDefDirectly);
SAME_AS_BOOT(GetMissionDef, GetMissionDef);
SHARED(GetPostMissionSceneDef__8LevelBoxi, GetPostMissionSceneDef__8LevelBoxi);
SAME_AS_BOOT(GetSkillPointDef, GetSkillPointDef);
SAME_AS_BOOT(func_00670FD0, func_00438C80);
SAME_AS_BOOT(GetCurrentLevelIndex, PutDispBuffer);
SAME_AS_BOOT(func_00671000, func_00438C80);
SAME_AS_BOOT(GetCurrentMissionIndex, GetCurrentMissionIndex);
SAME_AS_BOOT(GetCurrentMissionDef, GetCurrentMissionDef);
SAME_AS_BOOT(GetLevelMissionCount, GetLevelMissionCount);
SAME_AS_BOOT(func_006710A8, func_00438C80);
SHARED(func_006710B0, func_01_006C1130);
SHARED(func_006710D8, func_01_006C1158);
SHARED(func_00671100, func_01_006C1180);
SAME_AS_BOOT(ConvertLevelIndex, ConvertLevelIndex);
SAME_AS_BOOT(ConvertMissionIndex, ConvertMissionIndex);
SAME_AS_BOOT(ConvertSkillPointIndex, ConvertSkillPointIndex);
SAME_AS_BOOT(ConvertToLevelIndex, ConvertToLevelIndex);
SAME_AS_BOOT(ConvertToMissionIndex, ConvertToMissionIndex);
SHARED(func_00671308, func_01_006C1388);
SHARED(func_00671470, func_01_006C14F0);
SAME_AS_BOOT(CheckVisibleLevel, CheckUnlockLevel);
SAME_AS_BOOT(CheckUnlockLevel, CheckUnlockLevel);
SAME_AS_BOOT(CheckUnlockMission, CheckUnlockMission);
SAME_AS_BOOT(CheckBasicUnlock, CheckBasicUnlock);
SAME_AS_BOOT(CheckBadgeUnlock, CheckBadgeUnlock);
SAME_AS_BOOT(func_00671878, func_00438C80);
SHARED(func_00671880, GB_UpdateTargeting__FP9LocalHero);
SAME_AS_BOOT(func_00671A38, GB_SetGunpointMobyIfTarget);
SAME_AS_BOOT(func_00671AE0, func_00513568);
SHARED(func_00671AE8, func_0062A4C0);
SAME_AS_BOOT(func_00671B28, mode_creditsInit);
SAME_AS_BOOT(func_00671B48, mode_creditsInit);
SAME_AS_BOOT(func_00671B68, func_004393F8);
SHARED(func_00671B80, GB_AssignMessageHandlers__Fv);
SHARED(func_00671C50, GB_NetEventSize__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00671C68, GB_FakeHeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00671CD0, func_0062A6A8);
SHARED(func_00671CE8, func_0062A6C0);
SHARED(func_00671DA8, GB_HeroStateMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00671E38, GB_ShotSpawnMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00672018, GB_HeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_006720F0, GB_HeroWarpMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00672180, GB_MobyDestructMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_006721F8, GB_GadgetEventMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_006722A0, GB_VehiclePosRotUpdateMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00672308, GB_VehiclePosRotUpdateMessageSend__FP30tNW_VehiclePosRotUpdateMessage);
SHARED(func_00672360, GB_KillDeathMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00672390, GB_GetHitMessageCallback__FP21NetTypeConnectionInfoiiPv);
