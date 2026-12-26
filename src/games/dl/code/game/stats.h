#ifndef STATS_H
#define STATS_H

#include "../include/types.h"

#ifndef __cplusplus
#include <stdbool.h>
#endif

struct MobyInstance;
struct Hero;

enum ST_RewardType {
	ST_RWRD_BADGE = 0,
	ST_RWRD_GADGET = 1,
	ST_RWRD_BSC_MOD = 2,
	ST_RWRD_PFX_MOD = 3,
	ST_RWRD_WPN_MOD = 4,
	ST_RWRD_ARMOR = 5,
	ST_RWRD_LEVEL = 6,
	ST_RWRD_TOURNAMENT = 7,
	ST_RWRD_NONE = 8,
	ST_RWRD_TOTAL_TYPES = 9
};

struct ST_MissionRewardData { // 0x18
	/* 0x00 */ ST_RewardType iType;
	/* 0x04 */ int iSubType;
	/* 0x08 */ int iIcon;
	/* 0x0c */ unsigned int iColor;
	/* 0x10 */ int iPlate;
	/* 0x14 */ int iName;
};

struct ST_MissionData { // 0x74
	/* 0x00 */ int bSuccess;
	/* 0x04 */ int iTime;
	/* 0x08 */ int iBolts;
	/* 0x0c */ int vKills[2];
	/* 0x14 */ int iRewardBolts;
	/* 0x18 */ int iRewardPoints;
	/* 0x1c */ int iSkillPoints;
	/* 0x20 */ int iSkillPointMax;
	/* 0x24 */ int iRewards;
	/* 0x28 */ ST_MissionRewardData vRewards[2];
	/* 0x58 */ int iXP;
	/* 0x5c */ int vShotsThatHit[2];
	/* 0x64 */ int vShotsThatMissed[2];
	/* 0x6c */ int vDeaths[2];
};

struct ST_PlayerData { // 0x2a0
	/* 0x000 */ u32 healthReceived;
	/* 0x004 */ u32 damageReceived;
	/* 0x008 */ u32 ammoReceived;
	/* 0x00c */ u32 timeChargeBooting;
	/* 0x010 */ u32 numDeaths;
	/* 0x014 */ u32 weaponKills[20];
	/* 0x064 */ float weaponKillPercentage[20];
	/* 0x0b4 */ u32 ammoUsed[20];
	/* 0x104 */ u32 shotsThatHit[20];
	/* 0x154 */ u32 shotsThatMiss[20];
	/* 0x1a4 */ float shotAccuracy[20];
	/* 0x1f4 */ u32 funcModKills[9];
	/* 0x218 */ u32 funcModUsed[9];
	/* 0x23c */ u32 timeSpentInVehicles[4];
	/* 0x24c */ u32 killsWithVehicleWeaps[4];
	/* 0x25c */ u32 killsFromVehicleSquashing[4];
	/* 0x26c */ u32 killsWhileInVehicle;
	/* 0x270 */ u32 vehicleShotsThatHit[4];
	/* 0x280 */ u32 vehicleShotsThatMiss[4];
	/* 0x290 */ float vehicleShotAccuracy[4];
};

/* dltypes leaves every parameter list unknown; RegisterKill's and RegisterBotKill's come from the calls in ST_RegisterStatKill */
struct ST_SkillPointMobyInterface { // 0x28
	/* 0x00 */ void (*InitMissionStartStats)();
	/* 0x04 */ void (*RegisterKill)(MobyInstance *, Hero *, int, int, int, int);
	/* 0x08 */ void (*RegisterComplete)();
	/* 0x0c */ void (*RegisterDestroy)();
	/* 0x10 */ void (*RegisterBotKill)();
	/* 0x14 */ void (*RegisterEmp)();
	/* 0x18 */ void (*RegisterTurn)();
	/* 0x1c */ void (*RegisterMorph)();
	/* 0x20 */ void (*RegisterInfect)();
	/* 0x24 */ void (*RegisterHoloshieldUse)();
};

typedef struct { // 0x18
	/* 0x00 */ int name;
	/* 0x04 */ int desc;
	/* 0x08 */ int difficulty;
	/* 0x0c */ int bolts;
	/* 0x10 */ int xp;
	/* 0x14 */ unsigned char completed;
} ST_SkillPointInfo;

extern int ST_ExterminatorCardOClasses[6] __asm__("ST_ExterminatorCardOClasses");
extern ST_PlayerData ST_PlayerStatistics[2] __asm__("ST_PlayerStatistics");

#endif
