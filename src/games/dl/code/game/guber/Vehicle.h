#ifndef GUBER_VEHICLE_H
#define GUBER_VEHICLE_H

#include "LocalHero.h"
#include "../dead_reckon.h"

struct vehicleInterface;
typedef struct vehicleInterface vehicleInterface_t;

// Recovered data layouts from dltypes.txt and the prototype sources.
// Sizes/offsets use the PS2 ABI. See DOCS/types/RECOVERED_TYPES.md.

// dltypes.txt:21062; prototype-layout.
typedef struct { // 0x18
    /* 0x00 */ unsigned char flags;
    /* 0x04 */ unsigned int UID;
    /* 0x08 */ int timeStamp;
    /* 0x0c */ short int rot_x;
    /* 0x0e */ short int rot_y;
    /* 0x10 */ short int rot_z;
    /* 0x12 */ short int pos_x;
    /* 0x14 */ short int pos_y;
    /* 0x16 */ short int pos_z;
} tNW_VehiclePosRotUpdateMessage;

struct VehicleBase : Guber { // 0x340
	/* 0x020 */ tDR_Vars drVars;
	/* 0x1b0 */ mtx4 invMtx;
	/* 0x1f0 */ vec4 netLocalPos;
	/* 0x200 */ vec4f netLocalRot;
	/* 0x210 */ vec4 netUpdatedPos;
	/* 0x220 */ vec4f netUpdatedRot;
	/* 0x230 */ vec4f netLocalPassengerRot;
	/* 0x240 */ vec4f netUpdatedPassengerRot;
	/* 0x250 */ vec4 vel;
	/* 0x260 */ vec4f rotSpeed;
	/* 0x270 */ vec4 initPos;
	/* 0x280 */ vec4f initRot;
	/* 0x290 */ vec4 comeToRestStart;
	/* 0x2a0 */ vec4 comeToRestTotal;
	/* 0x2b0 */ MobyInstance *pMoby;
	/* 0x2b4 */ MobyInstance *pTarget;
	/* 0x2b8 */ Hero *pDriver;
	/* 0x2bc */ Hero *pPassenger;
	/* 0x2c0 */ s32 netUpdatedTimeStamp;
	/* 0x2c4 */ s32 netUpdatedPassengerTimeStamp;
	/* 0x2c8 */ s32 explodeTime;
	/* 0x2cc */ s32 noRiderTimer;
	/* 0x2d0 */ s32 resurrectTimer;
	/* 0x2d4 */ s32 resurrectTimeTotal;
	/* 0x2d8 */ u32 flags;
	/* 0x2dc */ s16 vehicleType;
	/* 0x2de */ char whichGun;
	/* 0x2df */ char whichGun2;
	/* 0x2e0 */ char inAir;
	/* 0x2e1 */ char masterInAir;
	/* 0x2e2 */ s16 inAirTimer;
	/* 0x2e4 */ s16 vehicleMobyUID;
	/* 0x2e6 */ s16 exitToggle;
	/* 0x2e8 */ float hitPoints;
	/* 0x2ec */ float maxHP;
	/* 0x2f0 */ float speed;
	/* 0x2f4 */ s32 comeToRestTime;
	/* 0x2f8 */ s32 waitDriverTime;
	/* 0x2fc */ char bDriverInValidState;
	/* 0x2fd */ char bPassengerInValidState;
	/* 0x2fe */ char bDoPostSinkingCameraRaise;
	/* 0x2ff */ char cPad[1];
	/* 0x300 */ s32 waitPassengerTime;
	/* 0x304 */ s32 explodeRequestSent;
	/* 0x308 */ s32 justExited;
	/* 0x30c */ s32 teamNum;
	/* 0x310 */ s32 iLastExplodedTime;
	/* 0x314 */ s32 iLastDamageTime;
	/* 0x318 */ float fDriverAttackDamage;
	/* 0x31c */ float fPassengerAttackDamage;
	/* 0x320 */ s32 timeSinceLastMessage;
	/* 0x324 */ vehicleInterface_t *pInterface;
	/* 0x328 */ Hero *pCutSceneDriver;
	/* 0x32c */ Hero *pCutScenePassenger;
	/* 0x330 */ moby *pSpawningEffect;
	/* 0x334 */ moby *pSpawningPad;
	/* 0x338 */ float fRunOverDamageMultiplier;
	/* 0x33c */ s32 iPad[1];
};

struct vehicleInterface { // 0xd0
	/* 0x00 */ s32 iVehicleType;
	/* 0x04 */ bool bArialVehicle;
	/* 0x08 */ float fVehicleRadius;
	/* 0x0c */ u32 iVehicleInitFlags;
	/* 0x10 */ s32 iRespawnTime;
	/* 0x14 */ float fPlayerRunOverMinSpeed;
	/* 0x18 */ float fPlayerRunOverKillSpeed;
	/* 0x1c */ s32 iShotPrimaryType;
	/* 0x20 */ void *SpawnShotPrimary;
	/* 0x24 */ s32 iShotSecondaryType;
	/* 0x28 */ void *SpawnShotSecondary;
	/* 0x2c */ float fVehicleTopHeight;
	/* 0x30 */ float fPlayerExitRadius;
	/* 0x34 */ s32 iSeatSwitchButton;
	/* 0x38 */ s32 iMPHelpMessage;
	/* 0x3c */ s32 iMPRadarIcon;
	/* 0x40 */ s32 iDriverMessage;
	/* 0x44 */ s32 iPassengerMessage;
	/* 0x50 */ vec4 vDriverCameraOfs;
	/* 0x60 */ tDR_Profile DRProfile;
	/* 0x88 */ VehicleBase *(*GetVehicleBase)(MobyInstance *);
	/* 0x8c */ void *SetAsUnspawned;
	/* 0x90 */ void *ReinitPhysics;
	/* 0x94 */ void *UpdatePhysics;
	/* 0x98 */ void *DamageReact;
	/* 0x9c */ void *UpdateLocalDriverAttack;
	/* 0xa0 */ void *UpdatePassenger;
	/* 0xa4 */ void *UpdateRemoteVehicle;
	/* 0xa8 */ void *UpdateVisuals;
	/* 0xac */ void *GetExitGroundHeight;
	/* 0xb0 */ void *CheckSpecialEnterRules;
	/* 0xb4 */ void *CheckSpecialExitRules;
	/* 0xb8 */ void *GetJustExitedPlayer;
	/* 0xbc */ void *SetAutoSpawn;
	/* 0xc0 */ void *GetCamera29Pitch;
	/* 0xc4 */ void *HandleSpecialDamageRules;
	/* 0xc8 */ bool (*IsPlayerLockedIn)(MobyInstance *);
};

s32 GB_GetNumVehicles() __asm__("GB_GetNumVehicles");
VehicleBase *GB_GetVehicle(s32 i) __asm__("GB_GetVehicle");
VehicleBase *GB_GetVehicleForMoby(MobyInstance *pMoby) __asm__("GB_GetVehicleForMoby");
VehicleBase *GB_GetVehicleFromUID(u32 uid) __asm__("GB_GetVehicleFromUID");
s32 GetTeam(VehicleBase *pVehicle) __asm__("GetTeam___dupe3");
MobyInstance *GetMoby(VehicleBase *pVehicle) __asm__("GetMoby___dupe2");
void GB_VehicleCleanModReactions(VehicleBase *pVehicle) __asm__("GB_VehicleCleanModReactions");
bool GB_VehicleIsHeroInDeadVehicle(Hero *pHero) __asm__("GB_VehicleIsHeroInDeadVehicle");
bool GB_VehicleHasPlayerLockedIn() __asm__("GB_VehicleHasPlayerLockedIn");
bool GB_VehicleShouldBeTargetedByTeam(MobyInstance *pMoby, s32 team) __asm__("GB_VehicleShouldBeTargetedByTeam");
void GB_VehicleSendMessage(VehicleBase *pVehicle, u32 uid, u16 flags, s32 client) __asm__("GB_VehicleSendMessage");
void ClearLocalPlayersWithThisFlag(s32 flag, u32 uid) __asm__("ClearLocalPlayersWithThisFlag");
void GB_VehicleAssignPassenger(VehicleBase *pVehicle, Hero *pHero) __asm__("GB_VehicleAssignPassenger");
void GB_VehicleAssignDriver(VehicleBase *pVehicle, Hero *pHero) __asm__("GB_VehicleAssignDriver");

#endif
