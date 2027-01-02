#ifndef PROJECTGUI_MENUCHEATS_H
#define PROJECTGUI_MENUCHEATS_H

#include "types.h"

#ifdef __cplusplus
struct Cheat_s;
#else
typedef struct Cheat_s Cheat_s;
typedef struct DataSource DataSource;
typedef u8 bool;
#endif

typedef struct cheatItem {
	/* 0x00 */ u8 bEnabled;
	/* 0x04 */ int panel;
	/* 0x08 */ Cheat_s *pData;
	/* 0x0c */ u8 bDirty;
	/* 0x0d */ u8 bCreated;
	/* 0x10 */ float fOffset;
	/* 0x14 */ float fHalfSize;
} cheatItem_t;

struct Cheat_s {
	/* 0x00 */ u32 cheat;
	/* 0x04 */ u8 locked;
	/* 0x08 */ int numOpts;
	/* 0x0c */ int titleId;
	/* 0x10 */ int descId;
	/* 0x14 */ int points;
	/* 0x18 */ void (*update)(void *, bool);
	/* 0x1c */ int options[21];
	/* 0x70 */ cheatItem_t *item;
	/* 0x74 */ char pointStr[4];
};

typedef struct cheatList {
	/* 0x00 */ u8 box[0x2c];
	/* 0x2c */ u32 frame;
	/* 0x30 */ u8 reserved[4];
	/* 0x34 */ cheatItem_t *items;
	/* 0x38 */ u8 settings[0x18];
	/* 0x50 */ int count;
	/* 0x54 */ int focus;
	/* 0x58 */ int updates;
	/* 0x5c */ float idealOffset;
	/* 0x60 */ float offset;
	/* 0x64 */ int firstVisible;
	/* 0x68 */ int lastVisible;
} cheatList_t;

typedef struct cheatPlayer {
	/* 0x000 */ int iState;
	/* 0x004 */ int iCursor;
	/* 0x008 */ int iUpdate;
	/* 0x00c */ DataSource *image;
	/* 0x010 */ DataSource *plate;
	/* 0x014 */ DataSource *footer;
	/* 0x018 */ cheatItem_t items[12];
	/* 0x138 */ cheatList_t list;
} cheatPlayer_t;

#endif
