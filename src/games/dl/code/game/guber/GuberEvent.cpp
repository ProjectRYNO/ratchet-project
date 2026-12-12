#include "common.h"
#include "game_section.h"
#include "GuberEvent.h"
#include "../network/nw.h"
extern tNW_Info g_nwInfo;
void FastMemCopy(void *, const void *, s32) __asm__("FastMemCopy");
guberEvent_t *sFreeEventList GAME_GP_DATA = 0;
guberEvent_t *sUsedEventList GAME_GP_DATA = 0;

GAME_SECTION(CreateEvent) guberEvent_t *CreateEvent(Guber *pObj, s32 eventID, s32 sendDelay, s32 dispatchDelay)
{
	guberEvent_t *event = AllocEvent();
	event->netEvent.eventID = eventID;
	event->netEvent.objUID = pObj->UID;
	event->netEvent.netDataSize = 0;
	event->netEvent.originClientIdx = g_nwInfo.MyClientIndex;
	event->netDataOffset = 0;
	event->netSendTo = -1;
	event->msgSendPending = 1;
	setEventTimes(event, sendDelay, dispatchDelay);
	return event;
}

JUNK_ASM(func_0053C9E8, "\taddiu $29, $29, 0x10\n\tnop\n");

GAME_SECTION(FindEvent) guberEvent_t *FindEvent(Guber *pObj, s32 eventID, bool pendingOnly)
{
	guberEvent_t *event = sUsedEventList;
	u32 objUID = pObj->UID;
	while (event) {
		if (event->netEvent.objUID == objUID && event->netEvent.eventID == eventID && (!pendingOnly || event->msgSendPending)) break;
		event = event->nextEvent;
	}
	return event;
}

GAME_SECTION(EventExists) bool EventExists(Guber *pObj, s32 eventID)
{
	return FindEvent(pObj, eventID, false) != 0;
}

JUNK_ASM(func_0053CA60, "\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x30\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n");

GAME_SECTION(AllocEvent) guberEvent_t *AllocEvent()
{
	guberEvent_t *event = sFreeEventList;
	sFreeEventList = event->nextEvent;
	event->nextEvent = sUsedEventList;
	sUsedEventList = event;
	return event;
}

JUNK_ASM(func_0053CAA0, "\taddiu $29, $29, 0x10\n\tnop\n");

GAME_SECTION(write___dupe2) void write(guberEvent_t *event, char *buffer, u32 size)
{
	FastMemCopy(event->netEvent.netData + event->netDataOffset, buffer, size);
	event->netDataOffset += size;
	if (event->netEvent.netDataSize < event->netDataOffset) event->netEvent.netDataSize = event->netDataOffset;
}

GAME_SECTION(read___dupe2) void read(guberEvent_t *event, char *buffer, u32 size)
{
	FastMemCopy(buffer, event->netEvent.netData + event->netDataOffset, size);
	event->netDataOffset += size;
}

GAME_SECTION(setEventTimes) void setEventTimes(guberEvent_t *event, s32 sendDelay, s32 dispatchDelay)
{
	event->netEvent.createTime = g_nwInfo.NetFrameTime;
	if (dispatchDelay > 0) {
		u32 dispatchTime = g_nwInfo.NetFrameTime + sendDelay + dispatchDelay;
		event->netEvent.relDispatchTime = dispatchTime - event->netEvent.createTime;
	} else event->netEvent.relDispatchTime = 0;
	event->netSendTime = g_nwInfo.NetFrameTime + sendDelay;
}

JUNK_ASM(func_0053CBD0, "\taddiu $2, $2, 0xc\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n\taddiu $29, $29, 0x30\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x30\n\tnop\n\taddiu $29, $29, 0xb0\n\tnop\n\tnop\n\tnop\n\tsb $0, 0x22f8($5)\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x40\n\tnop\n\taddiu $29, $29, 0x60\n\tnop\n\taddiu $29, $29, 0x30\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/GuberEvent", FUN_0053cc50);
