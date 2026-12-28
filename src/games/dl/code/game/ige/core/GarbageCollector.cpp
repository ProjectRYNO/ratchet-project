// GAME_EXTRA_FLAGS: -G0
#include "common.h"
#include "game_section.h"
#include "core.h"

GAME_SECTION(GarbageCollector) GarbageCollector *GarbageCollector_GarbageCollector(GarbageCollector *collector,
	unsigned int min_position, unsigned int max_position, unsigned int extra_data,
	int (*callback_destroy_object)(unsigned int extra_data, unsigned int position))
{
	collector->m_min_position = min_position;
	collector->m_max_position = max_position;
	collector->m_callback_destroy_object = callback_destroy_object;
	collector->m_extra_data = extra_data;
	collector->m_current_position = 0;
	return collector;
}

int GarbageCollector_ForceFullGarbageCollect(GarbageCollector *collector) __asm__("ForceFullGarbageCollect");

GAME_SECTION(ForceFullGarbageCollect) int GarbageCollector_ForceFullGarbageCollect(GarbageCollector *collector)
{
	int any;
	unsigned int index;

	index = collector->m_min_position;
	any = 0;
	if (collector->m_max_position >= index) {
		do {
			unsigned int currentPosition = index;
			index++;
			any |= collector->m_callback_destroy_object(collector->m_extra_data, currentPosition) != 0;
		} while (collector->m_max_position >= index);
	}
	return any;
}

GAME_SECTION(GarbageCollect) int GarbageCollect(GarbageCollector *collector, int howManySteps)
{
	int result = 0;
	unsigned int next;
	unsigned int position;

	while (howManySteps > 0) {
		howManySteps--;
		result |= (collector->m_callback_destroy_object(collector->m_extra_data, collector->m_current_position) != 0);
		next = collector->m_current_position + 1;
		collector->m_current_position = next;
		position = collector->m_max_position < next ? collector->m_min_position : next;
		collector->m_current_position = position;
	}
	return result;
}
