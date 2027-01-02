#ifndef PROJECTGUI_MENUWEAPON_H
#define PROJECTGUI_MENUWEAPON_H

#include "types.h"
#include "projectgui/imagebuffer.h"

typedef struct weaponMenuPlayer {
	/* 0x00 */ int state;
	/* 0x04 */ float openLerp;
	/* 0x08 */ int update;
	/* 0x0c */ int weapon;
	/* 0x10 */ int button;
	/* 0x14 */ int omega;
	/* 0x18 */ int pool;
	/* 0x1c */ char ammo[16];
	/* 0x2c */ char damage[8];
	/* 0x34 */ char level[4];
	/* 0x38 */ char poolText[8][4];
	/* 0x58 */ s8 alphas[10];
	/* 0x62 */ u8 inPool;
	/* 0x64 */ float editPos;
	/* 0x68 */ DataSourceImageBuffer *header;
	/* 0x6c */ DataSourceImageBuffer *footer;
	/* 0x70 */ DataSourceImageBuffer *plate;
} weaponMenuPlayer_t;

typedef struct weaponMenuIcon {
	/* 0x00 */ int icon;
	/* 0x04 */ int target;
	/* 0x08 */ int mod;
} weaponMenuIcon_t;

typedef struct weaponMenuItem {
	/* 0x00 */ int icon;
	/* 0x04 */ int target;
} weaponMenuItem_t;

#endif
