#include "common.h"
#include "game_section.h"
#include "LevelBox.h"
#include "../gameglobals.h"
extern s32 Level;
extern s32 mf_activeMissionIndex;
extern _HeroSave HeroSave;
extern u32 MoviesPlayedRecord[];

static inline bool testBit(s32 flags, s32 bit)
{
	return (flags >> bit) & 1;
}

GAME_SECTION(GetLevelDef) levelDef_t *GetLevelDef(s32 iLevel)
{
	return &gLevelDefs[iLevel];
}

GAME_SECTION(GetMissionDef) MissionDef *GetMissionDef(s32 iMission)
{
	return &gMissionDefs[iMission];
}

GAME_SECTION(GetSkillPointDef) skillPointDef_t *GetSkillPointDef(s32 iSkillPoint)
{
	return &gSkillPointDefs[iSkillPoint];
}

JUNK_ASM(func_0054A9C8, "\taddiu $29, $29, 0x10\n\tnop\n");

GAME_SECTION(GetCurrentLevelIndex) s32 GetCurrentLevelIndex()
{
	return ConvertLevelIndex(Level);
}

JUNK_ASM(func_0054A9F8, "\taddiu $29, $29, 0x10\n\tnop\n");

GAME_SECTION(GetCurrentMissionIndex) s32 GetCurrentMissionIndex()
{
	return ConvertMissionIndex(Level, mf_activeMissionIndex);
}

GAME_SECTION(GetCurrentMissionDef) MissionDef *GetCurrentMissionDef()
{
	return GetMissionDef(GetCurrentMissionIndex());
}

GAME_SECTION(GetLevelMissionCount) s32 GetLevelMissionCount(s32 iLevel)
{
	levelDef_t *last = GetLevelDef(iLevel);
	levelDef_t *first = GetLevelDef(iLevel);
	return last->last_mission - first->first_mission + 1;
}

JUNK_ASM(func_0054AAA0, "\taddiu $29, $29, 0x10\n\tnop\n\tlw $2, 0x0($3)\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n");

GAME_SECTION(ConvertLevelIndex) s32 ConvertLevelIndex(s32 iLevel)
{
	if (iLevel < 0) iLevel = 0;
	return gLevelIndices[iLevel % 20];
}

GAME_SECTION(ConvertMissionIndex) s32 ConvertMissionIndex(s32 iLevel, s32 iMission)
{
	return GetLevelDef(ConvertLevelIndex(iLevel))->first_mission + iMission;
}

GAME_SECTION(ConvertSkillPointIndex) s32 ConvertSkillPointIndex(s32 iLevel, s32 iSkillPoint)
{
	for (s32 i = 0; i < 189; ++i) {
		if (gSkillPointDefs[i].skill_id == iSkillPoint) return i;
	}
	return 0;
}

GAME_SECTION(ConvertToLevelIndex) s32 ConvertToLevelIndex(s32 level)
{
	return GetLevelDef(level)->level;
}

GAME_SECTION(ConvertToMissionIndex) s32 ConvertToMissionIndex(s32 mission, s32 *pLevelIndex)
{
	levelDef_t *level = GetLevelDef(GetMissionDef(mission)->level_id);
	if (pLevelIndex) *pLevelIndex = level->level;
	return mission - level->first_mission;
}

GAME_SECTION(CheckVisibleLevel) bool CheckVisibleLevel(s32 iLevel)
{
	bool result;
	if (iLevel) result = CheckBadgeUnlock(&GetLevelDef(iLevel)->unlock);
	else result = false;
	return result;
}

GAME_SECTION(CheckUnlockLevel) bool CheckUnlockLevel(s32 iLevel)
{
	bool result;
	if (iLevel) result = CheckBasicUnlock(&GetLevelDef(iLevel)->unlock);
	else result = false;
	return result;
}

GAME_SECTION(CheckUnlockMission) bool CheckUnlockMission(s32 iMission)
{
	if (!iMission) return false;
	MissionDef *mission = GetMissionDef(iMission);
	if (mission->unlock[4] == -1) {
		s32 level = ConvertToLevelIndex(mission->level_id);
		if (!testBit(mf_levelStats[(level - 1) % 20].status, 3)) return false;
	}
	return CheckBasicUnlock((UnlockData *)mission->unlock) != 0;
}

GAME_SECTION(CheckBasicUnlock) bool CheckBasicUnlock(UnlockData *unlock)
{
	if (!CheckBadgeUnlock(unlock)) return false;
	if (HeroSave.points < unlock->points) return false;
	if (unlock->completeMission != -1 && unlock->completeMission != 0) {
		s32 levelIndex;
		s32 mission = ConvertToMissionIndex(unlock->completeMission, &levelIndex);
		if (!MF_GetMissionStat(levelIndex, mission)->completes) return false;
	}
	if (unlock->playedScene != -1) {
		u32 scene = unlock->playedScene;
		u32 mask = 1 << (scene & 31);
		s32 cell = scene >> 5;
		if (!(MoviesPlayedRecord[cell] & mask)) return false;
	}
	return true;
}

GAME_SECTION(CheckBadgeUnlock) bool CheckBadgeUnlock(UnlockData *unlock)
{
	if (unlock->badgeType == 1 && HeroSave.blueBadges < unlock->badges) return false;
	if (unlock->badgeType == 2 && HeroSave.redBadges < unlock->badges) return false;
	if (unlock->badgeType == 3 && HeroSave.greenBadges < unlock->badges) return false;
	if (unlock->badgeType == 4 && HeroSave.goldBadges < unlock->badges) return false;
	if (unlock->badgeType == 5 && HeroSave.blackBadges < unlock->badges) return false;
	return HeroSave.progressionArmorLevel >= unlock->armorLevel;
}
