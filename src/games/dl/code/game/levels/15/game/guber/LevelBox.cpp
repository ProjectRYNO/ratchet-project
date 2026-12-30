// Level image 15, .text piece game/guber/LevelBox at 0x0068f160 (0x14a8 bytes).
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
SAME_AS_BOOT(func_0068F1C0, func_00438C80);
SAME_AS_BOOT(GetCurrentLevelIndex, PutDispBuffer);
SAME_AS_BOOT(func_0068F1F0, func_00438C80);
SAME_AS_BOOT(GetCurrentMissionIndex, GetCurrentMissionIndex);
SAME_AS_BOOT(GetCurrentMissionDef, GetCurrentMissionDef);
SAME_AS_BOOT(GetLevelMissionCount, GetLevelMissionCount);
SAME_AS_BOOT(func_0068F298, func_00438C80);
SHARED(func_0068F2A0, func_01_006C1130);
SHARED(func_0068F2C8, func_01_006C1158);
SHARED(func_0068F2F0, func_01_006C1180);
SAME_AS_BOOT(ConvertLevelIndex, ConvertLevelIndex);
SAME_AS_BOOT(ConvertMissionIndex, ConvertMissionIndex);
SAME_AS_BOOT(ConvertSkillPointIndex, ConvertSkillPointIndex);
SAME_AS_BOOT(ConvertToLevelIndex, ConvertToLevelIndex);
SAME_AS_BOOT(ConvertToMissionIndex, ConvertToMissionIndex);
SHARED(func_0068F4F8, func_01_006C1388);
SHARED(func_0068F660, func_01_006C14F0);
SAME_AS_BOOT(CheckVisibleLevel, CheckUnlockLevel);
SAME_AS_BOOT(CheckUnlockLevel, CheckUnlockLevel);
SAME_AS_BOOT(CheckUnlockMission, CheckUnlockMission);
SAME_AS_BOOT(CheckBasicUnlock, CheckBasicUnlock);
SAME_AS_BOOT(CheckBadgeUnlock, CheckBadgeUnlock);
SAME_AS_BOOT(func_0068FA68, func_00438C80);
SHARED(func_0068FA70, GB_UpdateTargeting__FP9LocalHero);
SAME_AS_BOOT(func_0068FC28, GB_SetGunpointMobyIfTarget);
SAME_AS_BOOT(func_0068FCD0, func_00513568);
SHARED(func_0068FCD8, func_0062A4C0);
SAME_AS_BOOT(func_0068FD18, mode_creditsInit);
SAME_AS_BOOT(func_0068FD38, mode_creditsInit);
SAME_AS_BOOT(func_0068FD58, func_004393F8);
SHARED(func_0068FD70, GB_AssignMessageHandlers__Fv);
SHARED(func_0068FE40, GB_NetEventSize__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0068FE58, GB_FakeHeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_0068FEC0, func_0062A6A8);
SHARED(func_0068FED8, func_0062A6C0);
SHARED(func_0068FF98, GB_HeroStateMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00690028, GB_ShotSpawnMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00690208, GB_HeroPadInputMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_006902E0, GB_HeroWarpMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00690370, GB_MobyDestructMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_006903E8, GB_GadgetEventMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00690490, GB_VehiclePosRotUpdateMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_006904F8, GB_VehiclePosRotUpdateMessageSend__FP30tNW_VehiclePosRotUpdateMessage);
SHARED(func_00690550, GB_KillDeathMessageCallback__FP21NetTypeConnectionInfoiiPv);
SHARED(func_00690580, GB_GetHitMessageCallback__FP21NetTypeConnectionInfoiiPv);
