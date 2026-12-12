#ifndef GUBER_GADGETBOX_H
#define GUBER_GADGETBOX_H

#include "../vector.h"
#include "../update/moby4244.h"
#include "Gadget.h"

typedef enum modBasicType {
	MOD_BSC_UNDEFINED = 0,
	MOD_BSC_SPEED = 1,
	MOD_BSC_AMMO = 2,
	MOD_BSC_AIMING = 3,
	MOD_BSC_IMPACT = 4,
	MOD_BSC_AREA = 5,
	MOD_BSC_XP = 6,
	MOD_BSC_JACKPOT = 7,
	MOD_BSC_NANOLEECH = 8,
	TOTAL_BASIC_MODS = 9,
	TOTAL_MOD_BSC_DEFS_SIZE = 9
} modBasicType_e;

typedef enum modPostFXType {
	MOD_PFX_UNDEFINED = 0,
	MOD_PFX_NAPALM = 1,
	MOD_PFX_ELECTRICDOOM = 2,
	MOD_PFX_FREEZING = 3,
	MOD_PFX_BOMBLETS = 4,
	MOD_PFX_MORPHING = 5,
	MOD_PFX_INFECTION = 6,
	MOD_PFX_PLAGUE = 7,
	MOD_PFX_SHOCK = 8,
	TOTAL_POSTFX_MODS = 9,
	TOTAL_MOD_PFX_DEFS_SIZE = 9
} modPostFXType_e;

typedef enum modWeaponType {
	MOD_WPN_UNDEFINED = 0,
	MOD_WPN_ROCKET_GUIDANCE = 1,
	MOD_WPN_SHOTGUN_WIDTH = 2,
	MOD_WPN_SHOTGUN_LENGTH = 3,
	MOD_WPN_GRENADE_MANUALDET = 4,
	MOD_WPN_MACHGUN_BEAM = 5,
	MOD_WPN_SNIPER_PIERCING = 6,
	TOTAL_WPN_MODS = 7,
	TOTAL_MOD_WPN_DEFS_SIZE = 7
} modWeaponType_e;

// dltypes.txt:2758; ghidra-layout.
typedef struct { // 0x8
    /* 0x0 */ unsigned int purchase_price;
    /* 0x4 */ unsigned int discount_price;
} ModPrices;

struct ModBasicDef { // 0x38
	/* 0x00 */ int modType;
	/* 0x04 */ int sLevel;
	/* 0x08 */ short mobyClass;
	/* 0x0a */ short pvarSize;
	/* 0x0c */ unsigned char rootID;
	/* 0x0d */ unsigned char supportedRootID[10];
	/* 0x18 */ float fModifier;
	/* 0x1c */ unsigned short icon;
	/* 0x1e */ short sUCNameTag;
	/* 0x20 */ short sModTag;
	/* 0x22 */ short sWpnTag;
	/* 0x24 */ short sQuickSelectTag;
	/* 0x26 */ short sAmmoTag;
	/* 0x28 */ short sUpgradeMsg;
	/* 0x2a */ short description;
	/* 0x2c */ short plateID;
	/* 0x30 */ ModPrices modPrices;
};

typedef struct modPostFXDef { // 0x38, PS2 ABI
	/* 0x00 */ s32 modType;
	/* 0x04 */ s16 mobyClass;
	/* 0x06 */ s16 pvarSize;
	/* 0x08 */ char rootID;
	/* 0x09 */ char supportedRootID[10];
	/* 0x14 */ u16 icon;
	/* 0x16 */ s16 sUCNameTag;
	/* 0x18 */ s16 sModTag;
	/* 0x1a */ s16 sWpnTag;
	/* 0x1c */ s16 sQuickSelectTag;
	/* 0x1e */ s16 sAmmoTag;
	/* 0x20 */ s16 sUpgradeMsg;
	/* 0x22 */ s16 description;
	/* 0x24 */ s16 plateId;
	/* 0x26 */ s16 sFXtimer;
	/* 0x28 */ float fModifier;
	/* 0x2c */ float fDamage;
	/* 0x30 */ ModPrices modPrices;
} modPostFXDef_t;

typedef struct modWeaponDef { // 0x28, PS2 ABI
	/* 0x00 */ s32 modType;
	/* 0x04 */ s16 mobyClass;
	/* 0x06 */ s16 pvarSize;
	/* 0x08 */ char rootID;
	/* 0x09 */ char supportedRootID;
	/* 0x0c */ float fModifier;
	/* 0x10 */ u16 icon;
	/* 0x12 */ s16 sUCNameTag;
	/* 0x14 */ s16 sModTag;
	/* 0x16 */ s16 sWpnTag;
	/* 0x18 */ s16 sQuickSelectTag;
	/* 0x1a */ s16 sAmmoTag;
	/* 0x1c */ s16 description;
	/* 0x1e */ s16 plateID;
	/* 0x20 */ ModPrices modPrices;
} modWeaponDef_t;

struct ModBasicEntry { // 0x4
	/* 0x0 */ int ID;
};

struct ModPostFXEntry { // 0x4
	/* 0x0 */ int ID;
};

struct ModWeaponEntry { // 0x4
	/* 0x0 */ int ID;
};

struct GadgetEntry { // 0x44
	/* 0x00 */ short level;
	/* 0x02 */ short sAmmo;
	/* 0x04 */ unsigned int sXP;
	/* 0x08 */ int iActionFrame;
	/* 0x0c */ ModPostFXEntry modActivePostFX;
	/* 0x10 */ ModWeaponEntry modActiveWeapon;
	/* 0x14 */ ModBasicEntry modActiveBasic[10];
	/* 0x3c */ ModWeaponEntry modWeapon[2];
};

struct GadgetEvent { // 0x50
	/* 0x00 */ unsigned char gadgetID;
	/* 0x01 */ unsigned char cPlayerIndex;
	/* 0x02 */ unsigned char cGadgetType;
	/* 0x03 */ unsigned char gadgetEventType;
	/* 0x04 */ int iActiveTime;
	/* 0x08 */ unsigned int targetUID;
	/* 0x10 */ vec4 targetOffsetQuat;
	/* 0x20 */ GadgetEvent *pNextGadgetEvent;
	/* 0x24 */ tNW_GadgetEventMessage gadgetEventMsg;
};

struct GadgetBox { // 0x12b0
	/* 0x0000 */ unsigned char initialized;
	/* 0x0001 */ unsigned char level;
	/* 0x0002 */ unsigned char bButtonDown[10];
	/* 0x000c */ short sButtonUpFrames[10];
	/* 0x0020 */ unsigned char cNumGadgetEvents;
	/* 0x0021 */ unsigned char modBasic[8];
	/* 0x002a */ short modPostFX;
	/* 0x002c */ GadgetEvent *pNextGadgetEvent;
	/* 0x0030 */ GadgetEvent gadgetEventSlots[32];
	/* 0x0a30 */ GadgetEntry gadgets[32];

	static GadgetDef &GetGadgetDef(int gadgetID, int gadgetType) __asm__("GetGadgetDef");
	static ModBasicDef &GetModBasicDefDirectly(int modID) __asm__("GetModBasicDefDirectly");
	static int GetDefaultBasicMod(int rootID, int level) __asm__("GetDefaultBasicMod");
};

#endif
