#ifndef IGE_EVENTS_H
#define IGE_EVENTS_H

#include "../ige.h"

struct EventArray { // 0xc0
	/* 0x00 */ Event m_events[16];
};

static inline unsigned short Event_Kind(Event *event)
{
	return *(unsigned short *)&event->mEventType;
}

struct EventResponseTOC { // 0xc0
	/* 0x00 */ EventArray *m_array[48];
};

// Events/Event.cpp
void Event_SetEventData(Event *event, int target_widget, int event_type, unsigned int ctrl_flags, unsigned int data) __asm__("SetEventData");
Event *Event_Event(Event *event) __asm__("Event");
EventArray *EventArray_EventArray(EventArray *array) __asm__("EventArray");
void EventResponseTOC__EventResponseTOC(EventResponseTOC *toc, int free_flags) __asm__("_EventResponseTOC");

// Events/EventQue.cpp
bool Enqueue(EventQue *que, Event *rEvent) __asm__("Enqueue");
bool Dequeue(EventQue *que) __asm__("Dequeue");
bool Dequeue_Event(EventQue *que, Event *rEvent) __asm__("Dequeue___dupe2");

#endif
