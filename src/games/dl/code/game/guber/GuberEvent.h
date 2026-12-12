#ifndef GUBER_GUBEREVENT_H
#define GUBER_GUBEREVENT_H

#include "types.h"
#include "GuberMoby.h"

typedef struct netEvent { // 0x4c, PS2 ABI
	/* 0x00:0 */ u32 eventID : 4;
	/* 0x00:4 */ u32 netDataSize : 6;
	/* 0x01:2 */ u32 originClientIdx : 4;
	/* 0x01:6 */ u32 relDispatchTime : 18;
	/* 0x04 */ s32 createTime;
	/* 0x08 */ u32 objUID;
	/* 0x0c */ char netData[64];
} netEvent_t;

typedef struct guberEvent { // 0x5c, PS2 ABI
	/* 0x00 */ netEvent_t netEvent;
	/* 0x4c */ s32 netSendTime;
	/* 0x50 */ s32 netSendTo;
	/* 0x54 */ u8 netDataOffset;
	/* 0x55 */ u8 msgSendPending;
	/* 0x58 */ struct guberEvent *nextEvent;
} guberEvent_t;

extern guberEvent_t *sFreeEventList;
extern guberEvent_t *sUsedEventList;
guberEvent_t *CreateEvent(Guber *, s32, s32, s32) __asm__("CreateEvent");
guberEvent_t *FindEvent(Guber *, s32, bool) __asm__("FindEvent");
bool EventExists(Guber *, s32) __asm__("EventExists");
guberEvent_t *AllocEvent() __asm__("AllocEvent");
void write(guberEvent_t *, char *, u32) __asm__("write___dupe2");
void read(guberEvent_t *, char *, u32) __asm__("read___dupe2");
void setEventTimes(guberEvent_t *, s32, s32) __asm__("setEventTimes");

#endif
