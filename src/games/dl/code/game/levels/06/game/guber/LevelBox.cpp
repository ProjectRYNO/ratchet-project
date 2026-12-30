// Level image 06, .text piece game/guber/LevelBox at 0x00669600 (0x14a8 bytes).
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
SAME_AS_BOOT(func_00669660, func_00438C80);
SAME_AS_BOOT(GetCurrentLevelIndex, PutDispBuffer);
SAME_AS_BOOT(func_00669690, func_00438C80);
SAME_AS_BOOT(GetCurrentMissionIndex, GetCurrentMissionIndex);
SAME_AS_BOOT(GetCurrentMissionDef, GetCurrentMissionDef);
SAME_AS_BOOT(GetLevelMissionCount, GetLevelMissionCount);
SAME_AS_BOOT(func_00669738, func_00438C80);
SHARED(func_00669740, func_01_006C1130);
SHARED(func_00669768, func_01_006C1158);
SHARED(func_00669790, func_01_006C1180);
SAME_AS_BOOT(ConvertLevelIndex, ConvertLevelIndex);
SAME_AS_BOOT(ConvertMissionIndex, ConvertMissionIndex);
SAME_AS_BOOT(ConvertSkillPointIndex, ConvertSkillPointIndex);
SAME_AS_BOOT(ConvertToLevelIndex, ConvertToLevelIndex);
SAME_AS_BOOT(ConvertToMissionIndex, ConvertToMissionIndex);
SHARED(func_00669998, func_01_006C1388);
SHARED(func_00669B00, func_01_006C14F0);
SAME_AS_BOOT(CheckVisibleLevel, CheckUnlockLevel);
SAME_AS_BOOT(CheckUnlockLevel, CheckUnlockLevel);
SAME_AS_BOOT(CheckUnlockMission, CheckUnlockMission);
SAME_AS_BOOT(CheckBasicUnlock, CheckBasicUnlock);
SAME_AS_BOOT(CheckBadgeUnlock, CheckBadgeUnlock);
SAME_AS_BOOT(func_00669F08, func_00438C80);
SHARED(func_00669F10, GB_UpdateTargeting__FP9LocalHero);
SAME_AS_BOOT(func_0066A0C8, GB_SetGunpointMobyIfTarget);
SAME_AS_BOOT(func_0066A170, func_00513568);
SHARED(func_0066A178, func_0062A4C0);
SAME_AS_BOOT(func_0066A1B8, mode_creditsInit);
SAME_AS_BOOT(func_0066A1D8, mode_creditsInit);
SAME_AS_BOOT(func_0066A1F8, func_004393F8);
SHARED(func_0066A210, GB_AssignMessageHandlers__Fv);
SHARED(func_0066A2E0, GB_NetEventSize__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0066A2F8, GB_FakeHeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0066A360, func_0062A6A8);
SHARED(func_0066A378, func_0062A6C0);
SHARED(func_0066A438, GB_HeroStateMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0066A4C8, GB_ShotSpawnMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0066A6A8, GB_HeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0066A780, GB_HeroWarpMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0066A810, GB_MobyDestructMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0066A888, GB_GadgetEventMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0066A930, GB_VehiclePosRotUpdateMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0066A998, GB_VehiclePosRotUpdateMessageSend__FP30tNW_VehiclePosRotUpdateMessage);
SHARED(func_0066A9F0, GB_KillDeathMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0066AA20, GB_GetHitMessageCallback__FP21NetTypeConnectionInfoiiPv);
