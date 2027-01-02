#ifndef PROJECTGUI_MENUPLANET_H
#define PROJECTGUI_MENUPLANET_H

#include "types.h"
#include "menucallbacks.h"

typedef struct planetEntry {
	/* 0x00 */ u8 locked;
	/* 0x01 */ u8 complete;
	/* 0x02 */ u8 isNew;
	/* 0x04 */ int link;
	/* 0x08 */ int type;
} planetEntry_t;

typedef struct planetItem {
	/* 0x00 */ u8 bEnabled;
	/* 0x04 */ int panel;
	/* 0x08 */ planetEntry_t *pData;
	/* 0x0c */ u8 bDirty;
	/* 0x0d */ u8 bCreated;
	/* 0x10 */ float fOffset;
	/* 0x14 */ float fHalfSize;
} planetItem_t;

typedef struct planetList {
	/* 0x00 */ u8 box[0x2c];
	/* 0x2c */ u32 frame;
	/* 0x30 */ u8 reserved[4];
	/* 0x34 */ planetItem_t *items;
	/* 0x38 */ u8 settings[0x18];
	/* 0x50 */ int count;
	/* 0x54 */ int focus;
	/* 0x58 */ int updates;
	/* 0x5c */ float idealOffset;
	/* 0x60 */ float offset;
	/* 0x64 */ int firstVisible;
	/* 0x68 */ int lastVisible;
} planetList_t;

typedef struct planetPlayer {
	/* 0x000 */ int state;
	/* 0x004 */ int update;
	/* 0x008 */ u8 switching;
	/* 0x00c */ int closeDelay;
	/* 0x010 */ float alpha;
	/* 0x014 */ DataSource *images[4];
	/* 0x024 */ planetItem_t items[19];
	/* 0x1ec */ planetList_t list;
} planetPlayer_t;

static inline int getCount(planetList_t *list)
{
	return list->count;
}

static inline planetItem_t *getPlanetItem(planetList_t *list, int index)
{
	if (index < 0)
		index = list->focus;
	if (index < 0)
		return 0;
	return &list->items[index];
}

extern "C" {
	extern planetPlayer_t planetPlayers[] __asm__("D_0030B358");
}

#endif
