#include "common.h"
#include "game_section.h"
#include "missionfunc.h"
#include "guber/LocalHero.h"
#include "loaders.h"

int mf_NewLevels __asm__("mf_NewLevels") GAME_GP_DATA = 0;
int MF_GetNewLevelMask() __asm__("MF_GetNewLevelMask");
int mf_NewTournaments __asm__("mf_NewTournaments") GAME_GP_DATA = 0;
int MF_GetNewTournamentMask() __asm__("MF_GetNewTournamentMask");
int mf_deathsInMission __asm__("mf_deathsInMission") GAME_GP_DATA = 0;
void MF_ClearMissionSpecificData() __asm__("MF_ClearMissionSpecificData");
void MF_ClearMidMissionData() __asm__("MF_ClearMidMissionData");
int mf_midMissionMobySaveIndex __asm__("mf_midMissionMobySaveIndex") GAME_GP_DATA = 0;
extern char mf_midMissionMobySave[] __asm__("mf_midMissionMobySave");
void FastMemSet(void *, int, int) __asm__("FastMemSet");

LevelControllerInterface *mf_levelControllerInterface __asm__("mf_levelControllerInterface") GAME_GP_DATA = 0;
void *mf_levelController __asm__("mf_levelController") GAME_GP_DATA = 0;
void MF_ExitPostMissionScreen() __asm__("MF_ExitPostMissionScreen");

int mf_activeMissionIndex __asm__("mf_activeMissionIndex") GAME_GP_DATA = 0;
unsigned char mf_switchMissionsInLevel1WithMenu __asm__("mf_switchMissionsInLevel1WithMenu") GAME_GP_DATA = 0;
extern int Level __asm__("Level");
extern LevelChunkDef LevelChunk __asm__("LevelChunk");
int ConvertMissionIndex(int, int) __asm__("ConvertMissionIndex");
MissionDef *GetMissionDef(int) __asm__("GetMissionDef");
void MF_SetupSwitchMissionIndex(int) __asm__("MF_SetupSwitchMissionIndex");
int MF_AllocatePointReward(int, int) __asm__("MF_AllocatePointReward");
bool CheckUnlockMission(int) __asm__("CheckUnlockMission");
void MF_UpdateMissionProgress(int, int) __asm__("MF_UpdateMissionProgress");

struct SpawnPointList { // 0x110
	/* 0x000 */ SpawnPointData spawnPoint[8];
	/* 0x100 */ int activeIndex;
	/* 0x104 */ int size;
};
extern SpawnPointList mf_spawnPointList[2] __asm__("mf_spawnPointList");
extern int g_gameType __asm__("g_gameType");
extern int g_gameRules __asm__("g_gameRules");
Hero *GB_GetLocalHeroFromSlot(int) __asm__("GB_GetLocalHeroFromSlot");
bool MF_GetBestSpawnPointByOther(SpawnPointData **, Hero *, SpawnPointList *) __asm__("MF_GetBestSpawnPointByOther");
SpawnPointData *MF_GetBestSpawnPoint(Hero *) __asm__("MF_GetBestSpawnPoint");

extern float boltMultiplierPerLevel[] __asm__("boltMultiplierPerLevel");
int IsGameInChallengeMode() __asm__("IsGameInChallengeMode");
int MF_AllocateMissionBoltReward(int, int) __asm__("MF_AllocateMissionBoltReward");
int MF_GetDepreciatedValue(int, float, float, float, float) __asm__("MF_GetDepreciatedValue");
extern MF_MissionRewards mf_rewardData __asm__("mf_rewardData");
int MF_AllocateXPReward(moby *) __asm__("MF_AllocateXPReward");
int MF_AllocateBoltReward(moby *) __asm__("MF_AllocateBoltReward");
static inline int *MF_GetMissionBolts(int level, int missionIndex)
{
	int l = (level - 1) % 20;
	return (int *)((missionIndex * sizeof(MF_MissionSave) + l * sizeof(MF_LevelSave)) + (char *)&mf_levelStats[0].mission[0].bolts);
}

static inline int MF_ReadMissionBolts(int level, int missionIndex)
{
	return mf_levelStats[(level - 1) % 20].mission[missionIndex].bolts;
}

static inline bool MF_TestBit(int flags, int bit)
{
	return (flags >> bit) & 1;
}
static inline MF_LevelSave *MF_GetLevelStat(int level)
{
	return &mf_levelStats[(level - 1) % 20];
}
static inline bool MF_IsLevelUnlocked(int level)
{
	return MF_TestBit(MF_GetLevelStat(level)->status, 1);
}
static inline bool MF_IsLevelComplete(int level)
{
	return MF_TestBit(MF_GetLevelStat(level)->status, 3);
}
static inline bool MF_IsMissionUnlocked(int level, int missionIndex)
{
	return MF_TestBit(MF_GetMissionStat(level, missionIndex)->status, 0);
}
static inline bool MF_IsMissionComplete(int level, int missionIndex)
{
	return MF_TestBit(MF_GetMissionStat(level, missionIndex)->status, 1);
}
static inline MissionDef *MF_GetMissionDef(int level, int missionIndex)
{
	return GetMissionDef(ConvertMissionIndex(level, missionIndex));
}
void MF_UpdateLevelProgress(int) __asm__("MF_UpdateLevelProgress");
void MF_UpdateProgress() __asm__("MF_UpdateProgress");
bool MF_IsMissionIndexVisibleToMenu(int, int) __asm__("MF_IsMissionIndexVisibleToMenu");












































GAME_SECTION(MF_SetupSwitchMissionIndex) void MF_SetupSwitchMissionIndex(int missionIndex)
{
	MF_ClearMissionSpecificData();
	if ((Level == 1 || Level == 0x15) && mf_activeMissionIndex < 8 && LevelChunk.active_id == 0) mf_switchMissionsInLevel1WithMenu = 1;
	/* a plain-pointer store keeps the interface load after it, as retail does */
	*(int *)&mf_activeMissionIndex = missionIndex;
	mf_levelControllerInterface->SetupSwitchMissionIndex(missionIndex);
}

JUNK_ASM(func_0046A300,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(MF_ExitPostMissionScreen) void MF_ExitPostMissionScreen()
{
	if (mf_levelControllerInterface && mf_levelControllerInterface->ExitPostMissionScreen) {
		mf_levelControllerInterface->ExitPostMissionScreen(mf_levelController);
	}
}

GAME_SECTION(MF_GetNewLevelMask) int MF_GetNewLevelMask()
{
	return mf_NewLevels;
}

GAME_SECTION(MF_GetNewTournamentMask) int MF_GetNewTournamentMask()
{
	return mf_NewTournaments;
}

GAME_SECTION(MF_UpdateProgress) void MF_UpdateProgress()
{
	unsigned char vTourneyMissions[4] = { 2, 3, 4, 5 };
	int iCurrentTournaments = 0;
	int i;
	int level;

	for (i = 0; i < 4; i++) {
		if (MF_IsMissionComplete(1, vTourneyMissions[i])) {
			iCurrentTournaments |= 1 << i;
		}
	}
	mf_NewLevels = 0;
	for (level = 1; level < 16; level++) {
		bool wasUnlocked = MF_IsLevelUnlocked(level);
		MF_UpdateLevelProgress(level);
		if (!wasUnlocked && MF_IsLevelUnlocked(level)) {
			mf_NewLevels |= 1 << level;
		}
	}
	MF_UpdateLevelProgress(1);
	mf_NewTournaments = 0;
	for (i = 0; i < 4; i++) {
		if (!((iCurrentTournaments >> i) & 1) && MF_IsMissionComplete(1, vTourneyMissions[i])) {
			mf_NewTournaments |= 1 << i;
		}
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/missionfunc", MF_UpdateLevelProgress);

GAME_SECTION(MF_UpdateMissionProgress) void MF_UpdateMissionProgress(int level, int missionIndex)
{
	if (MF_GetMissionDef(level, missionIndex)->visibility_type != 1) {
		MF_GetMissionStat(level, missionIndex)->status |= 1;
	}
	if (CheckUnlockMission(ConvertMissionIndex(level, missionIndex)) & 0xff) {
		MF_GetMissionStat(level, missionIndex)->status |= 2;
	}
}

GAME_SECTION(MF_IsMissionIndexVisibleToMenu) bool MF_IsMissionIndexVisibleToMenu(int level, int missionIndex)
{
	int i;

	if (!MF_IsMissionUnlocked(level, missionIndex)) {
		return false;
	}
	if (level == 1 || level == 21) {
		if (missionIndex >= 8) {
			return false;
		}
		if (!MF_IsMissionComplete(level, missionIndex) && missionIndex != 0) {
			return false;
		}
		if (MF_GetMissionDef(level, missionIndex)->mission_type != 0) {
			return false;
		}
		for (i = 0; i < 8; i++) {
			if (MF_IsMissionComplete(level, i) && MF_GetMissionDef(level, i)->mission_type == 0 && missionIndex < i) {
				return false;
			}
		}
		return true;
	}
	if (MF_IsLevelComplete(level)) {
		return true;
	}
	if (MF_GetMissionDef(level, missionIndex)->mission_type != 0) {
		return true;
	}
	if (MF_GetMissionStat(level, missionIndex)->completes != 0) {
		return false;
	}
	return true;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/missionfunc", MF_GetNextMissionIndex);

JUNK_ASM(func_0046B048,
	"\tdaddu $2, $0, $0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(MF_AllocateXPReward) int MF_AllocateXPReward(moby *pMoby)
{
	int xpReward;
	if (IsGameInChallengeMode()) return pMoby->xp;
	{
		xpReward = MF_GetDepreciatedValue(pMoby->xp, (float)MF_GetMissionStat(Level, mf_activeMissionIndex)->xp, (float)mf_rewardData.mission[mf_activeMissionIndex].xp, (float)mf_rewardData.xpDecay.rate / 100.0f, (float)mf_rewardData.xpDecay.min / 100.0f);
		MF_GetMissionStat(Level, mf_activeMissionIndex)->xp += xpReward;
	}
	return xpReward;
}

GAME_SECTION(MF_AllocateBoltReward) int MF_AllocateBoltReward(moby *pMoby)
{
	int boltReward;
	if (IsGameInChallengeMode()) return pMoby->bolts;
	boltReward = MF_GetDepreciatedValue(pMoby->bolts, (float)MF_ReadMissionBolts(Level, mf_activeMissionIndex), (float)mf_rewardData.mission[mf_activeMissionIndex].bolts, (float)mf_rewardData.boltDecay.rate / 100.0f, (float)mf_rewardData.boltDecay.min / 100.0f);
	mf_levelStats[(Level - 1) % 20].mission[mf_activeMissionIndex].bolts += boltReward;
	return boltReward;
}

GAME_SECTION(MF_GetDepreciatedValue) int MF_GetDepreciatedValue(int rewardAmount, float accumulated, float limit, float decayRate, float minRate)
{
	float remainingReward = (float)rewardAmount;
	float loopLimit = limit;
	float loopDecayRate = 1.0f;
	float reward = 0.0f;
	float nextLoopDecayRate;
	for (; 0.0f < remainingReward; remainingReward *= decayRate, loopLimit += limit * loopDecayRate) {
		if (accumulated < loopLimit) {
			float d = loopLimit - accumulated;
			float rewardToGive = remainingReward <? d;
			reward += rewardToGive;
			remainingReward -= rewardToGive;
		}
		nextLoopDecayRate = loopDecayRate * decayRate;
		if (nextLoopDecayRate < minRate) {
			reward += (remainingReward / loopDecayRate) * minRate;
			break;
		}
		loopDecayRate = nextLoopDecayRate;
	}
	return (int)reward;
}

JUNK_ASM(func_0046B328,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(MF_AllocatePointReward) int MF_AllocatePointReward(int level, int missionIndex)
{
	int points;
	int rewards = MF_GetMissionStat(level, missionIndex)->completes;
	if (rewards < 3) {
		points = MF_GetMissionDef(level, missionIndex)->point_reward;
		points >>= rewards;
	} else {
		points = 0;
	}
	return points;
}

GAME_SECTION(MF_AllocateMissionBoltReward) int MF_AllocateMissionBoltReward(int level, int missionIndex)
{
	int boltReward = GetMissionDef(ConvertMissionIndex(level, missionIndex))->bolt_reward;
	if (IsGameInChallengeMode()) {
		boltReward = (int)((float)boltReward * boltMultiplierPerLevel[(Level - 1) % 20]);
		boltReward /= 1000;
		boltReward *= 1000;
	} else {
		int completes = MF_GetMissionStat(level, missionIndex)->completes;
		if (completes >= 3) boltReward = 0;
		else if (completes) boltReward >>= completes;
	}
	return boltReward;
}

JUNK_ASM(func_0046B4A8,
	"\tlw $2, 0x40($3)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(MF_ClearMissionSpecificData) void MF_ClearMissionSpecificData()
{
	MF_ClearMidMissionData();
	mf_deathsInMission = 0;
}

GAME_SECTION(MF_GetBestSpawnPoint) SpawnPointData *MF_GetBestSpawnPoint(Hero *pHero)
{
	Hero *pOtherHero = 0;
	SpawnPointData *pSpawnPoint;
	if (g_gameType == 0 && g_gameRules == 1) {
		pOtherHero = GB_GetLocalHeroFromSlot(pHero->mpIndex == 0);
	}
	if (pOtherHero && MF_GetBestSpawnPointByOther(&pSpawnPoint, pOtherHero, 0)) return pSpawnPoint;
	if (MF_GetBestSpawnPointByOther(&pSpawnPoint, pOtherHero, &mf_spawnPointList[pHero->mpIndex])) return pSpawnPoint;
	{
		SpawnPointList *pCP = &mf_spawnPointList[pHero->mpIndex];
		if (pCP->size > 0) return &pCP->spawnPoint[pCP->activeIndex];
	}
	return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/missionfunc", MF_GetBestSpawnPointByOther);

JUNK_ASM(func_0046B6D0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/missionfunc", MF_CheckSpawnPoint);

GAME_SECTION(MF_ClearMidMissionData) void MF_ClearMidMissionData()
{
	FastMemSet(mf_midMissionMobySave, 0, 0x80);
	mf_midMissionMobySaveIndex = 0;
}
