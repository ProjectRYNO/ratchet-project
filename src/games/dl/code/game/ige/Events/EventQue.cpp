// GAME_EXTRA_FLAGS: -mno-split-addresses
#include "common.h"
#include "game_section.h"
#include "events.h"

GAME_SECTION(EventQue) EventQue *EventQue_EventQue(EventQue *que)
{
	int i;
	Event *event;

	event = que->mEvents;
	i = 0x3F;
	do {
		i -= 1;
		Event_Event(event);
		event += 1;
	} while (i != -1);
	que->mHead = 0;
	que->mTail = 0;
	que->mNumEvents = 0;
	return que;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/ige/Events/EventQue", func_00503D70);

GAME_SECTION(Enqueue) bool Enqueue(EventQue *que, Event *rEvent)
{
	if (que->mNumEvents == 64) {
		Dequeue(que);
	}
	que->mEvents[que->mHead] = *rEvent;
	que->mHead = (que->mHead + 1) % 64;
	que->mNumEvents++;
	return 1;
}

GAME_SECTION(Dequeue) bool Dequeue(EventQue *que)
{
	if (que->mNumEvents == 0) {
		return 0;
	}
	que->mNumEvents--;
	que->mTail = (que->mTail + 1) % 64;
	que->mUnamangedCounter = que->mUnamangedCounter - 1 < 0 ? 0 : que->mUnamangedCounter - 1;
	return 1;
}

GAME_SECTION(Dequeue___dupe2) bool Dequeue_Event(EventQue *que, Event *rEvent)
{
	if (!que->mNumEvents) {
		return 0;
	}
	*rEvent = que->mEvents[que->mTail];
	Dequeue(que);
	return 1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/ige/Events/EventQue", func_00503ED8);
