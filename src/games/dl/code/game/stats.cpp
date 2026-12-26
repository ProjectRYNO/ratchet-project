#include "common.h"
#include "game_section.h"
#include "stats.h"
#include "missionfunc.h"
#include "gameglobals.h"
#include "guber/Hero.h"
#include "react.h"


struct ST_EnemyKill {
	/* 0x00 */ int id;
	/* 0x04 */ int count;
};
struct StarSave {
	/* 0x00 */ short spent;
	/* 0x02 */ short unk02[7];
};
extern ST_EnemyKill ST_EnemyKills[] __asm__("ST_EnemyKills");
ST_MissionRewardData *ST_GetMissionRewardData(int, int) __asm__("ST_GetMissionRewardData___dupe2");
void ST_RegisterEnemyKill(int) __asm__("ST_RegisterEnemyKill");
extern ST_MissionRewardData ST_Rewards[] __asm__("ST_Rewards");
ST_MissionRewardData *ST_GetMissionRewardData(int) __asm__("ST_GetMissionRewardData");
extern int Level __asm__("Level");
int ST_GetNumAcquiredSkillPoints() __asm__("ST_GetNumAcquiredSkillPoints");
int ST_GetNumAcquiredSkillPoints(int level) __asm__("ST_GetNumAcquiredSkillPoints___dupe2");
extern int SkillPoints[] __asm__("D_171BA8");
extern StarSave DifficultyStars __asm__("D_171B5C");
int ST_GetNumDifficultyStars() __asm__("ST_GetNumDifficultyStars");
int ST_GetNumRemainingDifficultyStars() __asm__("ST_GetNumRemainingDifficultyStars");
int ST_AcquiredAllSkillPoints() __asm__("ST_AcquiredAllSkillPoints");
int ST_GetTotalNumAcquiredSkillPoints() __asm__("ST_GetTotalNumAcquiredSkillPoints");


struct SkillPointDef {
	/* 0x00 */ int unk00[3];
	/* 0x0c */ int textId;
	/* 0x10 */ int descId;
	/* 0x14 */ int unk14[2];
	/* 0x1c */ int type;
	/* 0x20 */ int reward;
	/* 0x24 */ int percent;
};
extern ST_MissionData ST_MissionStatistics __asm__("D_MISSIONSTATS");
extern int mf_missionStatus __asm__("mf_missionStatus");
extern int worldUpdateTime __asm__("worldUpdateTime");
int ST_CalculateExterminatorCardVisibility(int, int *, int *) __asm__("ST_CalculateExterminatorCardVisibility");
int IsGameInChallengeMode() __asm__("IsGameInChallengeMode");
extern int pendingGameMode __asm__("pendingGameMode");
extern int gameMode __asm__("gameMode");
extern unsigned char g_ExterminatorCardFlags[] __asm__("D_21DE20");
extern _HeroSave HeroSave __asm__("HeroSave");
extern Hero *g_Hero[10] __asm__("g_Hero");
Hero *GB_GetLocalHeroFromSlot(int) __asm__("GB_GetLocalHeroFromSlot");
u64 HasGadget(GadgetBox *, s32) __asm__("HasGadget");
bool HasMod(GadgetBox *, s32) __asm__("HasMod");
s32 GetGadgetLevel(GadgetBox *, s32) __asm__("GetGadgetLevel");
void Freeze_DisplayMessage(int, int, void (*)(void *)) __asm__("Freeze_DisplayMessage");
int ConvertSkillPointIndex(int, int) __asm__("ConvertSkillPointIndex");
SkillPointDef *GetSkillPointDef(int) __asm__("GetSkillPointDef");
int ConvertMissionIndex(int, int) __asm__("ConvertMissionIndex");
MissionDef *GetMissionDef(int) __asm__("GetMissionDef");
void FastMemSet(void *, int, int) __asm__("FastMemSet");
int ST_GetNumExterminatorCardsCollected() __asm__("ST_GetNumExterminatorCardsCollected");
void ST_GetSkillPointInfo(int, int, ST_SkillPointInfo &) __asm__("ST_GetSkillPointInfo");
void ST_GetMissionStatistics(ST_MissionData *) __asm__("ST_GetMissionStatistics");
void ST_RegisterStatKill(moby *pMoby, moby *pBulletHack) __asm__("ST_RegisterStatKill");
TargetVars *MB_getTargetVars(moby *) __asm__("MB_getTargetVars");
reactVars_t *MB_getReactVars(moby *) __asm__("MB_getReactVars");
Hero *GB_GetHeroMobyController(moby *) __asm__("GB_GetHeroMobyController");
ST_SkillPointMobyInterface *MobyGetInterface(int, int, int) __asm__("MobyGetInterface___dupe2");
int MB_rand(int) __asm__("MB_rand");
s32 GetActivePostFXMod(GadgetBox *, s32) __asm__("GetActivePostFXMod");
extern int g_gameType __asm__("g_gameType");
extern int g_gameRules __asm__("g_gameRules");




extern int mf_activeMissionIndex __asm__("mf_activeMissionIndex");
int ST_GetMissionRewards(ST_MissionRewardData *, int, int, bool) __asm__("ST_GetMissionRewards");

GAME_SECTION(ST_GetMissionRewardData) ST_MissionRewardData *ST_GetMissionRewardData(int iReward)
{
	return &ST_Rewards[iReward];
}

GAME_SECTION(ST_GetMissionRewardData___dupe2) ST_MissionRewardData *ST_GetMissionRewardData(int type, int subtype)
{
	int i;
	for (i = 0; i < 30; i++) {
		if (ST_Rewards[i].iType == type && ST_Rewards[i].iSubType == subtype) return &ST_Rewards[i];
	}
	return ST_Rewards;
}

GAME_SECTION(ST_GetMissionRewards) int ST_GetMissionRewards(ST_MissionRewardData *pRewards, int iLevel, int iMission, bool bForce)
{
	int iItems = 0;
	MissionDef *pMissionDef;
	int i;
	if (iLevel < 0 || iMission < 0) {
		iLevel = Level;
		iMission = mf_activeMissionIndex;
	}
	if (bForce || !MF_GetMissionStat(iLevel, iMission)->completes) {
		pMissionDef = GetMissionDef(ConvertMissionIndex(iLevel, iMission));
		for (i = 0; i < 9 && iItems < 2; i++) {
			if (i == 0 && pMissionDef->badge_reward) {
				pRewards[iItems] = *ST_GetMissionRewardData(0, pMissionDef->badge_reward);
				iItems++;
			} else if (i == 1 && pMissionDef->postReward[0]) {
				pRewards[iItems] = *ST_GetMissionRewardData(1, pMissionDef->postReward[0]);
				iItems++;
			} else if (i == 5 && pMissionDef->armor_level_reward) {
				pRewards[iItems] = *ST_GetMissionRewardData(5, pMissionDef->armor_level_reward);
				iItems++;
			}
		}
	}
	return iItems;
}

GAME_SECTION(ST_GetMissionStatistics) void ST_GetMissionStatistics(ST_MissionData *pData)
{
	FastMemSet(pData, 0, 0x74);
	*pData = ST_MissionStatistics;
	*(int *)pData = mf_missionStatus == 1;
	pData->iTime = worldUpdateTime / 0x3c;
	pData->iSkillPoints = ST_GetNumAcquiredSkillPoints();
}

JUNK_ASM(func_004FC288,
	"\tlwc1 $f0, 0x64($3)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(ST_GetNumAcquiredSkillPoints) int ST_GetNumAcquiredSkillPoints()
{
	return ST_GetNumAcquiredSkillPoints(Level);
}

GAME_SECTION(ST_GetNumAcquiredSkillPoints___dupe2) int ST_GetNumAcquiredSkillPoints(int level)
{
	int count = 0;
	int i;
	for (i = 0; i < 0xf; i++) count += (SkillPoints[(level - 1) % 0x14] >> i) & 1;
	return count;
}

GAME_SECTION(ST_GetSkillPointInfo) void ST_GetSkillPointInfo(int level, int skillPoint, ST_SkillPointInfo &info)
{
	SkillPointDef *pSkillDef;
	if (skillPoint < 0x1e) skillPoint += (level - 1) % 0x14 * 0x1e;
	pSkillDef = GetSkillPointDef(ConvertSkillPointIndex(level, skillPoint));
	info.name = pSkillDef->textId;
	info.desc = pSkillDef->descId;
	info.difficulty = pSkillDef->type;
	info.bolts = (int)((float)pSkillDef->percent * 0.01f) * 100;
	info.xp = pSkillDef->reward;
	info.completed = (SkillPoints[(level - 1) % 0x14] >> (skillPoint - (level - 1) % 0x14 * 0x1e)) & 1;
}

GAME_SECTION(ST_GetTotalNumAcquiredSkillPoints) int ST_GetTotalNumAcquiredSkillPoints()
{
	int total = 0;
	int level, i, n;
	for (level = 1; level < 0x10; level++) {
		n = 0;
		if (level != 0xf) n = level == 0x23 ? 0 : 0xf;
		for (i = 0; i < n; i++) total += (*(SkillPoints + (level - 1) % 0x14) >> i) & 1;
	}
	return total;
}

GAME_SECTION(ST_AcquiredAllSkillPoints) int ST_AcquiredAllSkillPoints()
{
	int i;
	for (i = 1; i < 0x10; i++) {
		if (i == 3 || i == 9 || i == 0xc || i == 0xf) continue;
		if ((SkillPoints[(i - 1) % 0x14] & 0x7fff) != 0x7fff) return 0;
	}
	return 1;
}

GAME_SECTION(ST_GetNumDifficultyStars) int ST_GetNumDifficultyStars()
{
	int totalStars = 0;
	int i, j;
	for (i = 1; i < 0x10; i++) {
		for (j = 0; j < 0x40; j++) {
			if ((&mf_levelStats[(i - 1) % 0x14].mission[j])->difficulty - 1 < 0) continue;
			if (GetMissionDef(ConvertMissionIndex(i, j))->visibility_type) continue;
			if ((i == 1 || i == 0x15) && j < 9) continue;
			{
				int stars = (&mf_levelStats[(i - 1) % 0x14].mission[j])->difficulty;
				stars += totalStars;
				totalStars = stars;
			}
		}
	}
	return totalStars;
}

GAME_SECTION(ST_GetNumRemainingDifficultyStars) int ST_GetNumRemainingDifficultyStars()
{
	return ST_GetNumDifficultyStars() - DifficultyStars.spent;
}

/* NOT EXACT */
GAME_SECTION(ST_RegisterEnemyKill) void ST_RegisterEnemyKill(int id)
{
	int i;
	for (i = 0; ST_EnemyKills[i].id != -1; i++) {
		if (ST_EnemyKills[i].id == id) break;
	}
	if (ST_EnemyKills[i].id != -1) ST_EnemyKills[i].count++;
}

#define ST_ROOT_PARENT(p) \
	((p)->pParent \
	 ? ((p)->pParent->pParent \
		? ((p)->pParent->pParent->pParent \
		   ? ((p)->pParent->pParent->pParent->pParent \
			  ? ((p)->pParent->pParent->pParent->pParent->pParent \
				 ? ((p)->pParent->pParent->pParent->pParent->pParent->pParent \
					? ((p)->pParent->pParent->pParent->pParent->pParent->pParent->pParent \
					   ? ((p)->pParent->pParent->pParent->pParent->pParent->pParent->pParent->pParent ? (p)->pParent->pParent->pParent->pParent->pParent->pParent->pParent->pParent : (p)->pParent->pParent->pParent->pParent->pParent->pParent->pParent) \
					   : (p)->pParent->pParent->pParent->pParent->pParent->pParent) \
					: (p)->pParent->pParent->pParent->pParent->pParent) \
				 : (p)->pParent->pParent->pParent->pParent) \
			  : (p)->pParent->pParent->pParent) \
		   : (p)->pParent->pParent) \
		: (p)->pParent) \
	 : (p))
/* ST_ROOT_PARENT: the last of up to eight pParent links from p */

static inline void stCountWeaponKill(Hero *pHero, int weapon)
{
	int playerIdx = pHero->mpIndex;
	if (playerIdx < 2) ST_PlayerStatistics[playerIdx].weaponKills[weapon]++;
}
static inline void stCountModKill(Hero *pHero, int mod)
{
	int playerIdx = pHero->mpIndex;
	if (playerIdx < 2) ST_PlayerStatistics[playerIdx].funcModKills[mod]++;
}
static inline void stCountVehicleKill(Hero *pHero, int seat)
{
	int playerIdx = pHero->mpIndex;
	if (playerIdx < 2) {
		ST_PlayerStatistics[playerIdx].killsWithVehicleWeaps[seat]++;
		ST_PlayerStatistics[playerIdx].killsWhileInVehicle++;
	}
}
static inline void stCountSquashKill(Hero *pHero, int seat)
{
	int playerIdx = pHero->mpIndex;
	if (playerIdx < 2) {
		ST_PlayerStatistics[playerIdx].killsFromVehicleSquashing[seat]++;
		ST_PlayerStatistics[playerIdx].killsWhileInVehicle++;
	}
}
static inline void stCountTeamKill()
{
	int playerIdx = (g_gameType == 0 && g_gameRules == 1) ? MB_rand(2) : 0;
	ST_MissionStatistics.vKills[playerIdx]++;
}

GAME_SECTION(ST_RegisterStatKill) void ST_RegisterStatKill(moby *pMoby, moby *pBulletHack)
{
	TargetVars *tVars = MB_getTargetVars(pMoby);
	reactVars_t *rVars = MB_getReactVars(pMoby);
	if (!tVars) return;

	if (tVars->mobyThatHurtMeLast && ST_ROOT_PARENT(tVars->mobyThatHurtMeLast) && ST_ROOT_PARENT(tVars->mobyThatHurtMeLast)->oClass == 0x23f7) {
		Hero *pHero = GB_GetHeroMobyController(ST_ROOT_PARENT(tVars->mobyThatHurtMeLast));
		if (pHero) {
			ST_SkillPointMobyInterface *pInterface = MobyGetInterface(0x2682, 0, 0x28);
			if (tVars->weaponThatHurtMeLast == 0 || tVars->weaponThatHurtMeLast == 0xff) {
				if (tVars->mobyThatHurtMeLast->oClass == 0x2052) {
					if (pInterface && pInterface->RegisterKill) pInterface->RegisterKill(pMoby, pHero, 0, 1, 0, 0);
					stCountVehicleKill(pHero, 0);
				}
				if (tVars->mobyThatHurtMeLast->oClass == 0x253f) {
					if (pInterface && pInterface->RegisterKill) pInterface->RegisterKill(pMoby, pHero, 0, 0, 1, 0);
					stCountVehicleKill(pHero, 3);
				}
				if (tVars->mobyThatHurtMeLast->oClass == 0x2064 && pBulletHack) {
					if (pInterface && pInterface->RegisterKill) pInterface->RegisterKill(pMoby, pHero, 0, 0, 0, 1);
					stCountVehicleKill(pHero, 1);
					stCountSquashKill(pHero, 1);
				}
				if (tVars->mobyThatHurtMeLast->oClass == 0x23fa) {
					int weapon = 1;
					if (pInterface && pInterface->RegisterKill) pInterface->RegisterKill(pMoby, pHero, weapon, 0, 0, 0);
					stCountWeaponKill(pHero, weapon);
				}
			} else {
				int weapon = tVars->weaponThatHurtMeLast;
				if (tVars->mobyThatHurtMeLast->oClass == 0x1b35 && weapon == 0xc8) weapon = pHero->gadgets[0].id;
				if (pInterface && pInterface->RegisterKill) pInterface->RegisterKill(pMoby, pHero, weapon, 0, 0, 0);
				stCountWeaponKill(pHero, weapon);
				if (GetActivePostFXMod(pHero->pGadgetBox, weapon)) stCountModKill(pHero, GetActivePostFXMod(pHero->pGadgetBox, weapon));
			}
			ST_MissionStatistics.vKills[pHero->mpIndex]++;
		} else {
			stCountTeamKill();
		}
		return;
	} else if (tVars->mobyThatHurtMeLast && ST_ROOT_PARENT(tVars->mobyThatHurtMeLast) && ST_ROOT_PARENT(tVars->mobyThatHurtMeLast)->oClass == 0x268b) {
		ST_SkillPointMobyInterface *pInterface = MobyGetInterface(0x2682, 0, 0x28);
		if (pInterface && pInterface->RegisterBotKill) pInterface->RegisterBotKill();
		ST_MissionStatistics.vKills[0]++;
		return;
	} else if (rVars) {
		if (rVars->effectTimers[5]) {
			Hero **ppHero = g_Hero;
			Hero *pHero = *ppHero;
			int i;
			for (i = 0; i < 10; i++) {
				if (pHero && GetActivePostFXMod(pHero->pGadgetBox, pHero->gadgets[0].id) == 7) {
					ST_SkillPointMobyInterface *pInterface = MobyGetInterface(0x2682, 0, 0x28);
					if (pInterface && pInterface->RegisterKill) pInterface->RegisterKill(pMoby, pHero, pHero->gadgets[0].id, 0, 0, 0);
					ST_MissionStatistics.vKills[pHero->mpIndex]++;
					return;
				}
				ppHero++;
				pHero = *ppHero;
			}
			return;
		}
		if (rVars->effectTimers[7]) {
			Hero **ppHero = g_Hero;
			Hero *pHero = *ppHero;
			int i;
			for (i = 0; i < 10; i++) {
				if (pHero && GetActivePostFXMod(pHero->pGadgetBox, pHero->gadgets[0].id) == 8) {
					ST_SkillPointMobyInterface *pInterface = MobyGetInterface(0x2682, 0, 0x28);
					if (pInterface && pInterface->RegisterKill) pInterface->RegisterKill(pMoby, pHero, pHero->gadgets[0].id, 0, 0, 0);
					ST_MissionStatistics.vKills[pHero->mpIndex]++;
					return;
				}
				ppHero++;
				pHero = *ppHero;
			}
			return;
		}
	}
	stCountTeamKill();
}

/* Not byte-exact yet: 92 instruction words differ from retail (register allocation: retail keeps checked in $16 and oClass in $17; the card flag load/store share a %hi here, retail rebuilds it per access). */
GAME_SECTION(ST_CalculateExterminatorCardVisibility) int ST_CalculateExterminatorCardVisibility(int oClass, int *acquired, int *checked)
{
	int i;
	if (!IsGameInChallengeMode()) return 0;
	if (worldUpdateTime < 5) return 0;
	if (pendingGameMode == 2) return 0;
	if (pendingGameMode == 1) return 0;
	if (gameMode == 2) return 0;
	if (gameMode == 1) return 0;
	{
		int j;
		for (j = 0; j < 6; j++) {
			if (oClass == ST_ExterminatorCardOClasses[j] && (g_ExterminatorCardFlags[0] >> j & 1)) return 1;
		}
	}
	if (acquired && *acquired) return 1;
	if (checked && *checked) return 0;
	switch (oClass) {
	case 0x26fa: {
		int numGadgets = 0;
		int numMods = 0;
		for (i = 2; i < 0xb; i++) {
			if (HasGadget(GB_GetLocalHeroFromSlot(0)->pGadgetBox, i)) numGadgets++;
		}
		if (HasGadget(GB_GetLocalHeroFromSlot(0)->pGadgetBox, 0xf)) numGadgets++;
		for (i = 1; i < 9; i++) {
			if (HasMod(GB_GetLocalHeroFromSlot(0)->pGadgetBox, i)) numMods++;
		}
		if (numGadgets < 10) return 0;
		if (numMods < 8) return 0;
		g_ExterminatorCardFlags[0] |= 1;
		Freeze_DisplayMessage(0x352a, 2, 0);
		return 1;
	}
	case 0x26fb: {
		int numMaxed = 0;
		for (i = 2; i < 0xb; i++) {
			if (GetGadgetLevel(g_Hero[0]->pGadgetBox, i) >= 10) numMaxed++;
		}
		if (GetGadgetLevel(GB_GetLocalHeroFromSlot(0)->pGadgetBox, 0xf) >= 10) numMaxed++;
		if (numMaxed < 10) return 0;
		g_ExterminatorCardFlags[0] |= 2;
		Freeze_DisplayMessage(0x352b, 2, 0);
		return 1;
	}
	case 0x26fc:
		if (HeroSave.HeroMaxHp > 100) {
			g_ExterminatorCardFlags[0] |= 4;
			Freeze_DisplayMessage(0x352c, 2, 0);
			return 1;
		}
		break;
	case 0x26fd:
		if (HeroSave.points >= 400000) {
			g_ExterminatorCardFlags[0] |= 8;
			Freeze_DisplayMessage(0x352d, 2, 0);
			return 1;
		}
		break;
	case 0x26fe:
		if (ST_AcquiredAllSkillPoints()) {
			g_ExterminatorCardFlags[0] |= 0x10;
			Freeze_DisplayMessage(0x352e, 2, 0);
			return 1;
		}
		break;
	case 0x2716:
		if (ST_GetNumDifficultyStars() >= 0x1bd) {
			g_ExterminatorCardFlags[0] |= 0x20;
			Freeze_DisplayMessage(0x352f, 2, 0);
			return 1;
		}
		break;
	default:
		return 0;
	}
	if (checked) *checked = 1;
	return 0;
}

GAME_SECTION(ST_GetNumExterminatorCardsCollected) int ST_GetNumExterminatorCardsCollected()
{
	int numCards = 0;
	if (ST_CalculateExterminatorCardVisibility(0x26fa, 0, 0)) numCards++;
	if (ST_CalculateExterminatorCardVisibility(0x26fb, 0, 0)) numCards++;
	if (ST_CalculateExterminatorCardVisibility(0x26fc, 0, 0)) numCards++;
	if (ST_CalculateExterminatorCardVisibility(0x26fd, 0, 0)) numCards++;
	if (ST_CalculateExterminatorCardVisibility(0x26fe, 0, 0)) numCards++;
	if (ST_CalculateExterminatorCardVisibility(0x2716, 0, 0)) numCards++;
	return numCards;
}
