// Level image 07, .text piece game/guber/LevelBox at 0x0065c5e8 (0x14a8 bytes).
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
SAME_AS_BOOT(func_0065C648, func_00438C80);
SAME_AS_BOOT(GetCurrentLevelIndex, PutDispBuffer);
SAME_AS_BOOT(func_0065C678, func_00438C80);
SAME_AS_BOOT(GetCurrentMissionIndex, GetCurrentMissionIndex);
SAME_AS_BOOT(GetCurrentMissionDef, GetCurrentMissionDef);
SAME_AS_BOOT(GetLevelMissionCount, GetLevelMissionCount);
SAME_AS_BOOT(func_0065C720, func_00438C80);
SHARED(func_0065C728, func_01_006C1130);
SHARED(func_0065C750, func_01_006C1158);
SHARED(func_0065C778, func_01_006C1180);
SAME_AS_BOOT(ConvertLevelIndex, ConvertLevelIndex);
SAME_AS_BOOT(ConvertMissionIndex, ConvertMissionIndex);
SAME_AS_BOOT(ConvertSkillPointIndex, ConvertSkillPointIndex);
SAME_AS_BOOT(ConvertToLevelIndex, ConvertToLevelIndex);
SAME_AS_BOOT(ConvertToMissionIndex, ConvertToMissionIndex);
SHARED(func_0065C980, func_01_006C1388);
SHARED(func_0065CAE8, func_01_006C14F0);
SAME_AS_BOOT(CheckVisibleLevel, CheckUnlockLevel);
SAME_AS_BOOT(CheckUnlockLevel, CheckUnlockLevel);
SAME_AS_BOOT(CheckUnlockMission, CheckUnlockMission);
SAME_AS_BOOT(CheckBasicUnlock, CheckBasicUnlock);
SAME_AS_BOOT(CheckBadgeUnlock, CheckBadgeUnlock);
SAME_AS_BOOT(func_0065CEF0, func_00438C80);
SHARED(func_0065CEF8, GB_UpdateTargeting__FP9LocalHero);
SAME_AS_BOOT(func_0065D0B0, GB_SetGunpointMobyIfTarget);
SAME_AS_BOOT(func_0065D158, func_00513568);
SHARED(func_0065D160, func_0062A4C0);
SAME_AS_BOOT(func_0065D1A0, mode_creditsInit);
SAME_AS_BOOT(func_0065D1C0, mode_creditsInit);
SAME_AS_BOOT(func_0065D1E0, func_004393F8);
SHARED(func_0065D1F8, GB_AssignMessageHandlers__Fv);
SHARED(func_0065D2C8, GB_NetEventSize__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0065D2E0, GB_FakeHeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0065D348, func_0062A6A8);
SHARED(func_0065D360, func_0062A6C0);
SHARED(func_0065D420, GB_HeroStateMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0065D4B0, GB_ShotSpawnMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0065D690, GB_HeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0065D768, GB_HeroWarpMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0065D7F8, GB_MobyDestructMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0065D870, GB_GadgetEventMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0065D918, GB_VehiclePosRotUpdateMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0065D980, GB_VehiclePosRotUpdateMessageSend__FP30tNW_VehiclePosRotUpdateMessage);
SHARED(func_0065D9D8, GB_KillDeathMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0065DA08, GB_GetHitMessageCallback__FP21NetTypeConnectionInfoiiPv);
