#ifndef MOBYUTIL_H
#define MOBYUTIL_H

#include "../include/game_vu0.h"
#include "vector.h"
#include "draw.h"

struct MobyClass;
struct MobySeq;
struct MobyAnimLayer;
struct Manipulator;

struct MobyInstance { // 0x100
	/* 0x00 */ BSphere bSphere;
	/* 0x10 */ vec4 pos;
	/* 0x20 */ unsigned char state;
	/* 0x21 */ unsigned char group;
	/* 0x22 */ unsigned char mClass;
	/* 0x23 */ unsigned char alpha;
	/* 0x24 */ MobyClass *pClass;
	/* 0x28 */ MobyInstance *pChain;
	/* 0x2c */ unsigned char collDamage;
	/* 0x2d */ signed char deathCnt;
	/* 0x2e */ unsigned short occlIndex;
	/* 0x30 */ unsigned char updateDist;
	/* 0x31 */ unsigned char drawn;
	/* 0x32 */ short drawDist;
	/* 0x34 */ unsigned short modeBits;
	/* 0x36 */ unsigned short modeBits2;
	/* 0x38 */ unsigned long lights;
	/* 0x40 */ MobySeq *animSeq;
	/* 0x44 */ float animSeqT;
	/* 0x48 */ float animSpeed;
	/* 0x4c */ short animIScale;
	/* 0x4e */ short poseCacheEntryIndex;
	/* 0x50 */ MobyAnimLayer *animLayers;
	/* 0x54 */ unsigned char animSeqId;
	/* 0x55 */ unsigned char animFlags;
	/* 0x56 */ unsigned char lSeq;
	/* 0x57 */ unsigned char jointCnt;
	/* 0x58 */ mtx4 *jointCache;
	/* 0x5c */ Manipulator *pManipulator;
	/* 0x60 */ int glow_rgba;
	/* 0x64 */ unsigned char lod_trans;
	/* 0x65 */ unsigned char lod_trans2;
	/* 0x66 */ unsigned char metal;
	/* 0x67 */ unsigned char subState;
	/* 0x68 */ unsigned char prevState;
	/* 0x69 */ unsigned char stateType;
	/* 0x6a */ unsigned short stateTimer;
	/* 0x6c */ unsigned char soundTrigger;
	/* 0x6d */ unsigned char soundDesired;
	/* 0x6e */ short soundChannel;
	/* 0x70 */ float scale;
	/* 0x74 */ unsigned short bangles;
	/* 0x76 */ unsigned char shadow;
	/* 0x77 */ unsigned char shadow_index;
	/* 0x78 */ float shadow_plane;
	/* 0x7c */ float shadow_range;
	/* 0x80 */ BSphere lSphere;
	/* 0x90 */ void *netObject;
	/* 0x94 */ short updateID;
	/* 0x96 */ short spad0;
	/* 0x98 */ int *collData;
	/* 0x9c */ int collActive;
	/* 0xa0 */ unsigned int collCnt;
	/* 0xa4 */ unsigned char grid_min_x;
	/* 0xa5 */ unsigned char grid_min_y;
	/* 0xa6 */ unsigned char grid_max_x;
	/* 0xa7 */ unsigned char grid_max_y;
	/* 0xa8 */ void *pUpdate;
	/* 0xac */ void *pVar;
	/* 0xb0 */ unsigned char mission;
	/* 0xb1 */ unsigned char pad;
	/* 0xb2 */ short UID;
	/* 0xb4 */ short bolts;
	/* 0xb6 */ unsigned short xp;
	/* 0xb8 */ MobyInstance *pParent;
	/* 0xbc */ short oClass;
	/* 0xbe */ unsigned char triggers;
	/* 0xbf */ unsigned char standarddeathcalled;
	/* 0xc0 */ mtx3 rMtx;
	/* 0xf0 */ vec4f rot;
};
typedef MobyInstance moby;

struct MotionBlur { // 0x150
	/* 0x000 */ vec4 posRing[8];
	/* 0x080 */ vec4 rotRing[8];
	/* 0x100 */ int blurAlphas[4];
	/* 0x110 */ int blurSteps[4];
	/* 0x120 */ moby *blurMobys[4];
	/* 0x130 */ float gapReduction[4];
	/* 0x140 */ short ringIndex;
	/* 0x142 */ short ringValidSize;
	/* 0x144 */ moby *pTrackedMoby;
	/* 0x148 */ int blurCnt;
	/* 0x14c */ int active;
};

struct TargetVars { // 0x90
	/* 0x00 */ float hitPoints;
	/* 0x04 */ int maxHitPoints;
	/* 0x08 */ unsigned char attackDamage[6];
	/* 0x0e */ short hitCount;
	/* 0x10 */ int flags;
	/* 0x14 */ float targetHeight;
	/* 0x18 */ moby *mobyThatHurtMeLast;
	/* 0x1c */ float camPushDist;
	/* 0x20 */ float camPushHeight;
	/* 0x24 */ short damageCounter;
	/* 0x26 */ short empTimer;
	/* 0x28 */ short infectedTimer;
	/* 0x2a */ short invincTimer;
	/* 0x2c */ short bogeyType;
	/* 0x2e */ short team;
	/* 0x30 */ unsigned char lookAtMeDist;
	/* 0x31 */ unsigned char lookAtMePriority;
	/* 0x32 */ unsigned char lookAtMeZOfsIn8ths;
	/* 0x33 */ unsigned char lookAtMeJoint;
	/* 0x34 */ unsigned char lookAtMeExpression;
	/* 0x35 */ unsigned char lockOnPriority;
	/* 0x36 */ unsigned char soundType;
	/* 0x37 */ unsigned char targetRadiusIn8ths;
	/* 0x38 */ unsigned char noAutoTrack;
	/* 0x39 */ unsigned char trackSpeedInMps;
	/* 0x3a */ unsigned char camModOverride;
	/* 0x3b */ unsigned char destroyMe;
	/* 0x3c */ unsigned char morphoraySpecial;
	/* 0x3d */ unsigned char headJoint;
	/* 0x3e */ unsigned char hitByContinuous;
	/* 0x3f */ unsigned char infected;
	/* 0x40 */ unsigned char empFxTimer;
	/* 0x41 */ unsigned char weaponTargetedOnMe;
	/* 0x42 */ unsigned char isOrganic;
	/* 0x43 */ signed char bundleIndex;
	/* 0x44 */ unsigned char bundleDamage;
	/* 0x45 */ unsigned char firedAt;
	/* 0x46 */ unsigned char weaponThatHurtMeLast;
	/* 0x47 */ unsigned char invalidTarget;
	/* 0x48 */ int maxDifficultySlotted;
	/* 0x4c */ int curDifficultySlotted;
	/* 0x50 */ moby *pTargettedByBogeys[8];
	/* 0x70 */ moby *mobyThatFiredAtMe;
	/* 0x74 */ int targetShadowMask;
	/* 0x78 */ int damageTypes;
	/* 0x7c */ int padA;
	/* 0x80 */ float morphDamage;
	/* 0x84 */ float freezeDamage;
	/* 0x88 */ float infectDamage;
	/* 0x8c */ float lastDamage;
};

struct ReactVars { // 0x80
	/* 0x00 */ int flags;
	/* 0x04 */ int lastReactFrame;
	/* 0x08 */ moby *pInfectionMoby;
	/* 0x0c */ float acidDamage;
	/* 0x10 */ unsigned char eternalDeathCount;
	/* 0x11 */ unsigned char doHotSpotChecks;
	/* 0x12 */ unsigned char unchainable;
	/* 0x13 */ unsigned char isShielded;
	/* 0x14 */ unsigned char state;
	/* 0x15 */ unsigned char deathState;
	/* 0x16 */ unsigned char deathEffectState;
	/* 0x17 */ unsigned char deathStateType;
	/* 0x18 */ signed char knockbackRes;
	/* 0x19 */ unsigned char padC;
	/* 0x1a */ unsigned char padD;
	/* 0x1b */ unsigned char padE;
	/* 0x1c */ unsigned char padF;
	/* 0x1d */ unsigned char padG;
	/* 0x1e */ unsigned char padH;
	/* 0x1f */ unsigned char padI;
	/* 0x20 */ float minorReactPercentage;
	/* 0x24 */ float majorReactPercentage;
	/* 0x28 */ float deathHeight;
	/* 0x2c */ float bounceDamp;
	/* 0x30 */ int deadlyHotSpots;
	/* 0x34 */ float curUpGravity;
	/* 0x38 */ float curDownGravity;
	/* 0x3c */ float shieldDamageReduction;
	/* 0x40 */ float damageReductionSameOClass;
	/* 0x44 */ int deathCorn;
	/* 0x48 */ int deathType;
	/* 0x4c */ short deathSound;
	/* 0x4e */ short deathSound2;
	/* 0x50 */ float peakFrame;
	/* 0x54 */ float landFrame;
	/* 0x58 */ float drag;
	/* 0x5c */ unsigned short effectStates;
	/* 0x5e */ unsigned short effectPrimMask;
	/* 0x60 */ unsigned short effectTimers[16];
};

typedef int arealink;

struct FlashVars { // 0x10
	/* 0x00 */ short timer;
	/* 0x02 */ short type;
	/* 0x04 */ int destColor;
	/* 0x08 */ int srcColor;
	/* 0x0c */ int flags;
};

typedef int cuboidlink;

struct CommandVars { // 0x14
	/* 0x00 */ FlashVars *pFlashVars;
	/* 0x04 */ moby *pDestroy;
	/* 0x08 */ short commandType;
	/* 0x0a */ char active;
	/* 0x0b */ char padA;
	/* 0x0c */ cuboidlink spot;
	/* 0x10 */ float parameter;
};

struct _2legAnim { // 0x50
	/* 0x00 */ int anim;
	/* 0x04 */ float stride;
	/* 0x08 */ float frame0;
	/* 0x0c */ float frames;
	/* 0x10 */ int fromIdle;
	/* 0x14 */ int pad[3];
	/* 0x20 */ float heelRange[2];
	/* 0x28 */ float heelDown[2];
	/* 0x30 */ float heelUp[2];
	/* 0x38 */ float footRange[2];
	/* 0x40 */ float footDown[2];
	/* 0x48 */ float footUp[2];
};

struct BotAbility { // 0x10
	/* 0x00 */ short tagUCName;
	/* 0x02 */ short tagName;
	/* 0x04 */ short tagDesc;
	/* 0x06 */ short imageIndex;
	/* 0x08 */ short iconIndex;
	/* 0x0c */ int price;
};

struct SubVars { // 0x50
	/* 0x00 */ void *tVars;
	/* 0x04 */ void *nVars;
	/* 0x08 */ void *trVars;
	/* 0x0c */ void *bVars;
	/* 0x10 */ void *rVars;
	/* 0x14 */ void *scVars;
	/* 0x18 */ void *mVars;
	/* 0x1c */ void *m2Vars;
	/* 0x20 */ void *aVars;
	/* 0x24 */ void *transVars;
	/* 0x28 */ void *eVars;
	/* 0x2c */ void *cmdVars;
	/* 0x30 */ void *roleVars;
	/* 0x34 */ void *flashVars;
	/* 0x38 */ void *sVars;
	/* 0x3c */ void *navVars;
	/* 0x40 */ void *oVars;
	/* 0x44 */ int pad[3];
};

struct IssuedCommand { // 0x18
	/* 0x00 */ int commandType;
	/* 0x04 */ moby *pMoby;
	/* 0x08 */ int playerNum;
	/* 0x0c */ int timeIssued;
	/* 0x10 */ moby *pTaker;
	/* 0x14 */ int spot;
};

struct COLL_DAM_OUT { // 0x40
	/* 0x00 */ vec4 ip;
	/* 0x10 */ vec4 momentum;
	/* 0x20 */ MobyInstance *pDamager;
	/* 0x24 */ int damageFlags;
	/* 0x28 */ unsigned char damageClass;
	/* 0x29 */ unsigned char damageStrength;
	/* 0x2a */ unsigned short damageIndex;
	/* 0x2c */ float damageHp;
	/* 0x30 */ int flags;
	/* 0x34 */ float damageHeroHp;
	/* 0x38 */ int shotUID;
	/* 0x3c */ MobyInstance *pMoby;
};

struct Bot_Communication { // 0x210
	/* 0x000 */ unsigned char initialized;
	/* 0x001 */ unsigned char isLocked;
	/* 0x002 */ unsigned char ignoreVehicles;
	/* 0x003 */ unsigned char botActive;
	/* 0x004 */ int lastRoleUpdate;
	/* 0x008 */ int nextIndex;
	/* 0x00c */ float dbgHitPoints;
	/* 0x010 */ unsigned char dbgAttackDamage[4];
	/* 0x014 */ int lastAttackMsg;
	/* 0x018 */ int lastVO;
	/* 0x01c */ int numAttacking;
	/* 0x020 */ int numSighted;
	/* 0x024 */ moby *pBehaviourOverride;
	/* 0x028 */ int numEffectors;
	/* 0x02c */ int empCnt;
	/* 0x030 */ int nextSpeaker;
	/* 0x034 */ int lastMission;
	/* 0x038 */ int killVOTime;
	/* 0x03c */ int empVOTime;
	/* 0x040 */ int victoryVOTime;
	/* 0x044 */ int reviveVOTime;
	/* 0x048 */ int attackedVOTime;
	/* 0x04c */ int completeVOTime;
	/* 0x050 */ int damagedVOTime;
	/* 0x054 */ int deathVOTime;
	/* 0x058 */ int attackingVOTime;
	/* 0x05c */ int affirmVOTime;
	/* 0x060 */ vec4 avgAttackPos;
	/* 0x070 */ vec4 formationOverride;
	/* 0x080 */ vec4 movementOverride;
	/* 0x090 */ vec4 heroMovement;
	/* 0x0a0 */ vec4 heroProjection;
	/* 0x0b0 */ vec4 formationPos[4];
	/* 0x0f0 */ vec4 teleportPos;
	/* 0x100 */ moby *pEffectorList[48];
	/* 0x1c0 */ IssuedCommand *botCommands[4];
	/* 0x1d0 */ moby *pBot[4];
	/* 0x1e0 */ unsigned int botFlags[4];
	/* 0x1f0 */ int heroOnElevator;
	/* 0x1f4 */ unsigned char botAbilities[17];
};

struct BogeyVars { // 0x90
	/* 0x00 */ vec4 targetPos;
	/* 0x10 */ moby *pTarget;
	/* 0x14 */ short targetType;
	/* 0x16 */ short targetStatus;
	/* 0x18 */ short targetTimer;
	/* 0x1a */ short lookForTypes;
	/* 0x1c */ short flags;
	/* 0x1e */ short targetOverrideTimer;
	/* 0x20 */ float shotSpeed;
	/* 0x24 */ int bestPotentialIndex;
	/* 0x28 */ int lastTargetTime;
	/* 0x2c */ short allAwareTimer;
	/* 0x2e */ short padA;
	/* 0x30 */ int alertArea;
	/* 0x34 */ float alertRadius;
	/* 0x38 */ float alertZDiff;
	/* 0x3c */ unsigned char curLookIndex;
	/* 0x3d */ unsigned char curTargetIndex;
	/* 0x3e */ unsigned char lookFrames;
	/* 0x3f */ unsigned char shotIsClear;
	/* 0x40 */ int difficultyRating;
	/* 0x44 */ float lookHeight;
	/* 0x48 */ float lookAcquireThreshold;
	/* 0x4c */ float lookLoseThreshold;
	/* 0x50 */ moby *pPotentialTargets[8];
	/* 0x70 */ float potentialLookAccum[8];
};

typedef int spherelink;
typedef int cylinderlink;

struct Sphere { // 0x80
	/* 0x00 */ mtx3 matrix;
	/* 0x30 */ vec4 pos;
	/* 0x40 */ mtx3 imatrix;
	/* 0x70 */ vec4 rot;
};

struct Cylinder { // 0x80
	/* 0x00 */ mtx3 matrix;
	/* 0x30 */ vec4 pos;
	/* 0x40 */ mtx3 imatrix;
	/* 0x70 */ vec4 rot;
};

struct Area { // 0x30
	/* 0x00 */ BSphere bSphere;
	/* 0x10 */ short num_paths;
	/* 0x12 */ short num_cuboids;
	/* 0x14 */ short num_spheres;
	/* 0x16 */ short num_cylinders;
	/* 0x18 */ short num_neg_cuboids;
	/* 0x1a */ short lastUpdateTime;
	/* 0x1c */ int *paths;
	/* 0x20 */ int *cuboids;
	/* 0x24 */ int *spheres;
	/* 0x28 */ int *cylinders;
	/* 0x2c */ int *neg_cuboids;
};

struct AreaList { // 0x20
	/* 0x00 */ int cnt;
	/* 0x04 */ int *paths;
	/* 0x08 */ int *cuboids;
	/* 0x0c */ int *spheres;
	/* 0x10 */ int *cylinders;
	/* 0x14 */ int *neg_cuboids;
	/* 0x18 */ int pad[2];
	/* 0x20 */ Area areas[0];
};

extern Sphere *Spheres;
extern int SphereCnt;
extern Cylinder *Cylinders;
extern int CylinderCnt;
extern int PathCnt;

struct M639_paramInit { // 0x50
	/* 0x00 */ vec4 offset;
	/* 0x10 */ u8 backlight;
	/* 0x11 */ u8 r_start;
	/* 0x12 */ u8 r_peak;
	/* 0x13 */ u8 r_min;
	/* 0x14 */ u8 r_inc;
	/* 0x15 */ u8 r_dec;
	/* 0x16 */ u8 g_start;
	/* 0x17 */ u8 g_peak;
	/* 0x18 */ u8 g_min;
	/* 0x19 */ u8 g_inc;
	/* 0x1a */ u8 g_dec;
	/* 0x1b */ u8 b_start;
	/* 0x1c */ u8 b_peak;
	/* 0x1d */ u8 b_min;
	/* 0x1e */ u8 b_inc;
	/* 0x1f */ u8 b_dec;
	/* 0x20 */ float radius_start;
	/* 0x24 */ float radius_peak;
	/* 0x28 */ float radius_min;
	/* 0x2c */ float radius_inc;
	/* 0x30 */ float radius_dec;
	/* 0x34 */ int lifetime;
	/* 0x38 */ u32 flags;
	/* 0x3c */ u8 drawDist;
	/* 0x3d */ u8 r_sustain;
	/* 0x3e */ u8 g_sustain;
	/* 0x3f */ u8 b_sustain;
	/* 0x40 */ short r_duty_cycle;
	/* 0x42 */ short g_duty_cycle;
	/* 0x44 */ short b_duty_cycle;
	/* 0x46 */ short radius_duty_cycle;
	/* 0x48 */ u8 radius_sustain;
	/* 0x49 */ u8 delay;
	/* 0x4a */ u8 pad2[2];
	/* 0x4c */ int pad3;
};

extern M639_paramInit SmallerExplodeFlash __asm__("SmallerExplodeFlash");
void MB_genericExplosion(moby *pMoby, vec4 pos, float scale, int sound, float pointlight_radius) __asm__("MB_genericExplosion");

#endif
