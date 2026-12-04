#ifndef GUBER_GADGET_H
#define GUBER_GADGET_H

#include "Hero.h"

// dltypes.txt:2603; ghidra-layout.
typedef struct { // 0x24
    /* 0x00 */ unsigned int purchase_price;
    /* 0x04 */ unsigned int discount_price;
    /* 0x08 */ short unsigned int ammo_price;
    /* 0x0a */ short unsigned int pda_ammo_price;
    /* 0x0c */ short unsigned int ammo_count;
    /* 0x0e */ short unsigned int ammo_limit;
    /* 0x10 */ short unsigned int pad;
    /* 0x12 */ short unsigned int ammo_start;
    /* 0x14 */ unsigned int gold_price;
    /* 0x18 */ unsigned int mod_shock_price;
    /* 0x1c */ unsigned int mod_acid_price;
    /* 0x20 */ unsigned int mod_lock_on_price;
} GadgetPrice;

// dltypes.txt:2677; ghidra-layout.
typedef struct { // 0x20
    /* 0x00 */ int level;
    /* 0x04 */ int levelUpExperience;
    /* 0x08 */ int mpLevelUpExperience;
    /* 0x0c */ int ipadA;
    /* 0x10 */ float gadgetDamage[4];
} GadgetLevelDef;

// dltypes.txt:2685; prototype-layout.
typedef struct { // 0x10
    /* 0x0 */ int levelUpExperience;
    /* 0x4 */ float damageIncrement;
    /* 0x8 */ int levelUpExperienceBase;
    /* 0xc */ int ipadB;
} GadgetMegaLevelInfo;

struct GadgetDef { // 0xb0
	/* 0x00 */ int level;
	/* 0x04 */ short pickupTag;
	/* 0x06 */ short uppercaseTag;
	/* 0x08 */ short quickSelectTag;
	/* 0x0a */ short description;
	/* 0x0c */ short basicGotTag;
	/* 0x0e */ short basicAmmoTag;
	/* 0x10 */ short basicQSTag;
	/* 0x12 */ short basicUCTag;
	/* 0x14 */ short upgQSTag;
	/* 0x16 */ short megaUpgQSTag;
	/* 0x18 */ short upgUCTag;
	/* 0x1a */ short megaUpgUCTag;
	/* 0x1c */ short upgGotTag;
	/* 0x1e */ short megaUpgGotTag;
	/* 0x20 */ short mobyClass;
	/* 0x22 */ short mobyClass2;
	/* 0x24 */ short pvarSize1;
	/* 0x26 */ short pvarSize2;
	/* 0x28 */ unsigned char isWeapon;
	/* 0x29 */ unsigned char plateID;
	/* 0x2a */ unsigned char basicPlateID;
	/* 0x2b */ unsigned char upgPlateID;
	/* 0x2c */ signed char type;
	/* 0x2d */ signed char joint;
	/* 0x2e */ signed char handGadgetType;
	/* 0x2f */ unsigned char knockback;
	/* 0x30 */ short fullFireAnim;
	/* 0x32 */ short armFireAnimDefault;
	/* 0x34 */ short armFireAnimCrouch;
	/* 0x36 */ unsigned short icon;
	/* 0x38 */ short ammotag;
	/* 0x3a */ short upgAmmotag;
	/* 0x3c */ short ammoClass;
	/* 0x3e */ short ammoAmount;
	/* 0x40 */ unsigned short padButton;
	/* 0x42 */ short maxAmmo;
	/* 0x44 */ short mpMaxAmmo;
	/* 0x46 */ unsigned char cycleFire;
	/* 0x47 */ unsigned char rootID;
	/* 0x48 */ float metersPerSec1;
	/* 0x4c */ float shotsPerSec1;
	/* 0x50 */ GadgetPrice gadgetPrices;
	/* 0x80 */ GadgetFPSData gadgetFPSdata;
	/* 0xa0 */ void (*gadgetTargetFunc)();
};

#endif
