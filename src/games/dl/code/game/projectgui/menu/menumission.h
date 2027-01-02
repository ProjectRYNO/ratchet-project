#ifndef PROJECTGUI_MENUMISSION_H
#define PROJECTGUI_MENUMISSION_H

#include "../controls/ctllist.h"
#include "../imagebuffer.h"

typedef struct missionPlayer {
	/* 0x000 */ int state;
	/* 0x004 */ int updates;
	/* 0x008 */ int timer;
	/* 0x00c */ u8 change;
	/* 0x010 */ DataSourceImageBuffer *top;
	/* 0x014 */ DataSourceImageBuffer *bottom;
	/* 0x018 */ ctlListItem_t items[50];
	/* 0x4c8 */ CtlList list;
} missionPlayer_t;

typedef struct missionEntry {
	/* 0x00 */ u8 locked;
	/* 0x01 */ u8 complete;
	/* 0x02 */ u8 isNew;
	/* 0x04 */ int index;
	/* 0x08 */ int type;
	/* 0x0c */ int title;
} missionEntry_t;

static inline int missionCount(CtlList *list)
{
	return list->m_iCount;
}

static inline ctlListItem_t *missionEntryAt(CtlList *list, int i = -1)
{
	if (i < 0)
		i = list->m_iFocus;
	if (i < 0)
		return 0;
	return list->m_vItems + i;
}

static inline bool missionBit(int flags, int bit)
{
	return (flags >> bit) & 1;
}

#endif
