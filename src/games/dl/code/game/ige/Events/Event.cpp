#include "common.h"
#include "game_section.h"
#include "events.h"
#include "../core/core.h"

GAME_SECTION(SetEventData) void Event_SetEventData(Event *event, int target_widget, int event_type, unsigned int ctrl_flags, unsigned int data)
{
	event->mTargetWidget = target_widget;
	event->mEventType = event_type | ctrl_flags;
	event->mData = data;
}

GAME_SECTION(Event) Event *Event_Event(Event *event)
{
	event->mTargetWidget = 0;
	event->mEventType = 0;
	event->mData = 0;
	return event;
}

GAME_SECTION(EventArray) EventArray *EventArray_EventArray(EventArray *array)
{
	Event *event = array->m_events;
	int count = 15;
	Event anEvent;

	do {
		Event_Event(event);
		event++;
		count--;
	} while (count != -1);
	Event_SetEventData(&anEvent, 0, 0, 0, 0);
	{
		Event *next = array->m_events;

		do {
			*next = anEvent;
			next++;
		} while ((int)next < (int)(array->m_events + 16));
	}
	return array;
}

GAME_SECTION(_EventResponseTOC) void EventResponseTOC__EventResponseTOC(EventResponseTOC *toc, int free_flags)
{
	int i;
	EventArray **cur;

	if (toc != 0) {
		i = 0;
		if (toc->m_array[0] != 0) {
			cur = toc->m_array;
			do {
				iHeap *heap = GetHeap(Engine_GetInstance(), HEAP_EVENT_LIST);

				i++;
				heap->__vtable->Free(heap, *cur);
				*cur = 0;
				cur++;
			} while (i < 0x30 && *cur != 0);
		}
	}
	if (free_flags & 1) {
		__builtin_delete(toc);
	}
}
