#ifndef GUBER_LEVELBOX_H
#define GUBER_LEVELBOX_H

#include "types.h"
#include "../missionfunc.h"

// Recovered data layouts from dltypes.txt and the prototype sources.
// Sizes/offsets use the PS2 ABI. See DOCS/types/RECOVERED_TYPES.md.

// dltypes.txt:11654; ghidra-layout.
typedef struct { // 0x18
    /* 0x00 */ int points;
    /* 0x04 */ int badgeType;
    /* 0x08 */ int badges;
    /* 0x0c */ int armorLevel;
    /* 0x10 */ int completeMission;
    /* 0x14 */ int playedScene;
} UnlockData;

// dltypes.txt:14698; ghidra-layout.
typedef struct { // 0x5
    /* 0x0 */ char gadget;
    /* 0x1 */ char basic_mod;
    /* 0x2 */ char post_mod;
    /* 0x3 */ char weapon_mod;
    /* 0x4 */ char bot;
} RewardData;

// dltypes.txt:14706; ghidra-layout.
typedef struct { // 0x8
    /* 0x0 */ char gadget;
    /* 0x1 */ char bot1;
    /* 0x2 */ char bot2;
    /* 0x3 */ char wrench;
    /* 0x4 */ char pfxMod;
    /* 0x5 */ char replayGadget;
    /* 0x6 */ char replayWrench;
    /* 0x7 */ char replayBot;
} VendorData;

typedef struct levelDef { // 0x38, PS2 ABI
	/* 0x00 */ s32 level;
	/* 0x04 */ s32 name_tag;
	/* 0x08 */ s32 title_tag;
	/* 0x0c */ s32 desc_tag;
	/* 0x10 */ s32 first_mission;
	/* 0x14 */ s32 last_mission;
	/* 0x18 */ s32 save_img;
	/* 0x1c */ s32 mission_img;
	/* 0x20 */ UnlockData unlock;
} levelDef_t;

typedef struct skillPointDef { // 0x30, PS2 ABI
	/* 0x00 */ s32 skill_id;
	/* 0x04 */ s32 level_id;
	/* 0x08 */ s32 mission_id;
	/* 0x0c */ s32 name_tag;
	/* 0x10 */ s32 desc_tag;
	/* 0x14 */ s32 skill_type;
	/* 0x18 */ s32 visibility_type;
	/* 0x1c */ s32 difficulty;
	/* 0x20 */ s32 xp_reward;
	/* 0x24 */ s32 bolt_reward;
	/* 0x28 */ RewardData reward;
} skillPointDef_t;

extern s32 gLevelIndices[20];
extern levelDef_t gLevelDefs[13];
extern MissionDef gMissionDefs[120];
extern skillPointDef_t gSkillPointDefs[189];
levelDef_t *GetLevelDef(s32) __asm__("GetLevelDef");
MissionDef *GetMissionDef(s32) __asm__("GetMissionDef");
skillPointDef_t *GetSkillPointDef(s32) __asm__("GetSkillPointDef");
s32 GetCurrentLevelIndex() __asm__("GetCurrentLevelIndex");
s32 GetCurrentMissionIndex() __asm__("GetCurrentMissionIndex");
MissionDef *GetCurrentMissionDef() __asm__("GetCurrentMissionDef");
s32 GetLevelMissionCount(s32) __asm__("GetLevelMissionCount");
s32 ConvertLevelIndex(s32) __asm__("ConvertLevelIndex");
s32 ConvertMissionIndex(s32, s32) __asm__("ConvertMissionIndex");
s32 ConvertSkillPointIndex(s32, s32) __asm__("ConvertSkillPointIndex");
s32 ConvertToLevelIndex(s32) __asm__("ConvertToLevelIndex");
s32 ConvertToMissionIndex(s32, s32 *) __asm__("ConvertToMissionIndex");
bool CheckVisibleLevel(s32) __asm__("CheckVisibleLevel");
bool CheckUnlockLevel(s32) __asm__("CheckUnlockLevel");
bool CheckUnlockMission(s32) __asm__("CheckUnlockMission");
bool CheckBasicUnlock(UnlockData *) __asm__("CheckBasicUnlock");
bool CheckBadgeUnlock(UnlockData *) __asm__("CheckBadgeUnlock");

#endif
