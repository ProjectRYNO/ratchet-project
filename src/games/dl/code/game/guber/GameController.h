#ifndef GUBER_GAMECONTROLLER_H
#define GUBER_GAMECONTROLLER_H

#include "../vector.h"

// dltypes.txt:20938; prototype-layout.
typedef struct { // 0x140
    /* 0x000 */ int resurrectionPts[64];
    /* 0x100 */ int pad1;
    /* 0x104 */ int randomSpawn;
    /* 0x108 */ int smartSpawnPts;
    /* 0x10c */ int pad[13];
} DeathMatchGameData;

// dltypes.txt:21310; prototype-layout.
typedef struct { // 0x4e8
    /* 0x000 */ char gameType;
    /* 0x004 */ int timeEnd;
    /* 0x008 */ int timeStart;
    /* 0x00c */ char gameState;
    /* 0x00d */ char numTeams;
    /* 0x00e */ short int teamTicketScore[10];
    /* 0x022 */ char baseTeam[10];
    /* 0x02c */ int winningTeam;
    /* 0x030 */ int winningPlayer;
    /* 0x034 */ int gameIsOver;
    /* 0x038 */ short int weaponKills[10][9];
    /* 0x0ec */ short int weaponDeaths[10][9];
    /* 0x1a0 */ short int weaponShotsFired[10][9];
    /* 0x254 */ short int weaponShotsHit[10][9];
    /* 0x308 */ float vehicleTime[10];
    /* 0x330 */ short int vehicleWeaponKills[10];
    /* 0x344 */ short int vehicleWeaponDeaths[10];
    /* 0x358 */ short int vehicleRoadKills[10];
    /* 0x36c */ short int vehicleRoadDeaths[10];
    /* 0x380 */ short int vehicleShotsFired[10];
    /* 0x394 */ short int vehicleShotsHit[10];
    /* 0x3a8 */ short int playerKills[10];
    /* 0x3bc */ short int playerDeaths[10];
    /* 0x3d0 */ short int suicides[10];
    /* 0x3e4 */ short int multiKills[10];
    /* 0x3f8 */ short int sniperKills[10];
    /* 0x40c */ short int wrenchKills[10];
    /* 0x420 */ char conquestNodesCaptured[10];
    /* 0x42a */ char conquestNodeSaves[10];
    /* 0x434 */ char conquestDefensiveKills[10];
    /* 0x43e */ char conquestPoints[10];
    /* 0x448 */ char ctfFlagCaptures[10];
    /* 0x452 */ char ctfFlagSaves[10];
    /* 0x45c */ float kingHillHoldTime[10];
    /* 0x484 */ float juggernautTime[10];
    /* 0x4ac */ short int squats[10];
    /* 0x4c0 */ short int vehicleSquats[10];
    /* 0x4d4 */ short int ticketScore[10];
} tNW_GameStateMessage;

struct CTFGameData;
// dltypes.txt:21351. Retail uses baseTeam at 0x080.
struct LocalPlayerYourBaseGameData { // 0x1a8
	/* 0x000 */ int team1_spawnPts[3];
	/* 0x00c */ int team2_spawnPts[3];
	/* 0x018 */ int nodeResurrectionPts[8];
	/* 0x038 */ int baseMobys[8];
	/* 0x058 */ int nodeMobys[8];
	/* 0x078 */ int team1_StartBase;
	/* 0x07c */ int team2_StartBase;
	/* 0x080 */ int baseTeam[8];
	/* 0x0a0 */ int nodeTeam[8];
	/* 0x0c0 */ int origBaseTeam[8];
	/* 0x0e0 */ int baseHealth[8];
	/* 0x100 */ float totalHudHealth[8];
	/* 0x120 */ float prevHudHealth[8];
	/* 0x140 */ float hudHealth[8];
	/* 0x160 */ int numBases;
	/* 0x164 */ int winScore;
	/* 0x168 */ int team3_spawnPts[3];
	/* 0x174 */ int team4_spawnPts[3];
	/* 0x180 */ int homeNodeMobys[2];
	/* 0x188 */ int pad[8];
};

struct FragMsg { // 0x14
	/* 0x00 */ int killer;
	/* 0x04 */ int killee;
	/* 0x08 */ int killType;
	/* 0x0c */ int displayFramesLeft;
	/* 0x10 */ int delayFrames;
};

struct PlayerStats { // 0x4d8
	/* 0x000 */ short weaponKills[10][9];
	/* 0x0b4 */ short weaponDeaths[10][9];
	/* 0x168 */ short weaponShotsFired[10][9];
	/* 0x21c */ short weaponShotsHit[10][9];
	/* 0x2d0 */ float vehicleTime[10];
	/* 0x2f8 */ short vehicleWeaponKills[10];
	/* 0x30c */ short vehicleWeaponDeaths[10];
	/* 0x320 */ short vehicleRoadKills[10];
	/* 0x334 */ short vehicleRoadDeaths[10];
	/* 0x348 */ short vehicleShotsFired[10];
	/* 0x35c */ short vehicleShotsHit[10];
	/* 0x370 */ short playerKills[10];
	/* 0x384 */ short playerDeaths[10];
	/* 0x398 */ short suicides[10];
	/* 0x3ac */ short multiKills[10];
	/* 0x3c0 */ short sniperKills[10];
	/* 0x3d4 */ short wrenchKills[10];
	/* 0x3e8 */ unsigned char conquestNodesCaptured[10];
	/* 0x3f2 */ unsigned char conquestNodeSaves[10];
	/* 0x3fc */ unsigned char conquestDefensiveKills[10];
	/* 0x406 */ unsigned char conquestPoints[10];
	/* 0x410 */ unsigned char ctfFlagCaptures[10];
	/* 0x41a */ unsigned char ctfFlagSaves[10];
	/* 0x424 */ float kingHillHoldTime[10];
	/* 0x44c */ float internalKingHillHoldTime[10];
	/* 0x474 */ float juggernautTime[10];
	/* 0x49c */ short squats[10];
	/* 0x4b0 */ short vehicleSquats[10];
	/* 0x4c4 */ short ticketScore[10];
};

struct TeamStats { // 0xd8
	/* 0x00 */ short teamTicketScore[10];
	/* 0x14 */ unsigned char teamUpgradesLevel1[10];
	/* 0x1e */ unsigned char teamUpgradesLevel2[10];
	/* 0x28 */ unsigned char teamUpgradesLevel3[10];
	/* 0x34 */ float teamCaptureTimer[10];
	/* 0x5c */ short teamCaptureTimerSettings[10];
	/* 0x70 */ unsigned char numNodesOwned[10];
	/* 0x7c */ float percentNodesCaptured[10];
	/* 0xa4 */ float nodeHoldTime[10];
	/* 0xcc */ unsigned char flagCaptureCounts[10];
};

struct GameData { // 0x664
	/* 0x000 */ int timeEnd;
	/* 0x004 */ int timeStart;
	/* 0x008 */ int gameState;
	/* 0x00c */ int numTeams;
	/* 0x010 */ int winningTeam;
	/* 0x014 */ int winningPlayer;
	/* 0x018 */ int baseHoldTime;
	/* 0x01c */ int fragDisplayCount;
	/* 0x020 */ FragMsg fragMsg[3];
	/* 0x05c */ int gameEndReceived;
	/* 0x060 */ int gameEndReason;
	/* 0x064 */ int gameIsOver;
	/* 0x068 */ int numNodes;
	/* 0x06c */ int numStartPlayers;
	/* 0x070 */ int numStartTeams;
	/* 0x074 */ int MyTotalSquats;
	/* 0x078 */ int MyTotalTimesSquatted;
	/* 0x07c */ int MyTotalGangSquats;
	/* 0x080 */ int teamCaptain[10];
	/* 0x0a8 */ PlayerStats playerStats;
	/* 0x580 */ TeamStats teamStats;
	/* 0x658 */ LocalPlayerYourBaseGameData *allYourBaseGameData;
	/* 0x65c */ CTFGameData *ctfGameData;
	/* 0x660 */ DeathMatchGameData *deathMatchGameData;
};

typedef struct playerHillTime {
	/* 0x00 */ s32 captureTime;
	/* 0x04 */ s32 lastUpdateTime;
	/* 0x08 */ s32 gadgetId;
	/* 0x0c */ float gadgetAmmo;
} playerHillTime_t;

typedef struct nodesOwned {
	/* 0x00 */ s32 UID;
	/* 0x04 */ s32 captureTime;
	/* 0x08 */ s32 lastUpdateTime;
	/* 0x0c */ s32 team;
} nodesOwned_t;

// Store the network error and help-text flags together before resetting the local slot index.
#define GB_STORE_DISCONNECT_FLAGS(errorFlag, helpFlag, value) \
	__asm__("sw %2, %1\n\tsb $0, %0" : "=m"(helpFlag), "=m"(errorFlag) : "r"(value) : "memory")

/* Keep the ground query argument live while transferring the cuboid axis and scaled radius. */
#define GB_RESURRECTION_INPUTS(cp, upSlot, raw, bits, axis, scale, centerSlot, av, base) \
	VU0_OP("lq %0, %6\n\tsq %7, %1\n\tmfc1 %2, %8\n\tdaddu %3, %2, $0\n\tlqc2 %4, %1\n\tqmtc2.ni %3, %5" \
		: "=r"(cp), "=m"(upSlot), "=r"(raw), "=r"(bits), "=j"(axis), "=j"(scale) \
		: "m"(centerSlot), "r"(av), "f"(base))

#endif
