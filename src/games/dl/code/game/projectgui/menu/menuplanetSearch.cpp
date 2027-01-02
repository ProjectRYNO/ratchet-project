// GAME_EXTRA_FLAGS: -ffixed-9
// Retail skips $9 and keeps the 24-byte list item stride in $10 in both searches.
#include "common.h"
#include "game_section.h"
#include "menuplanet.h"

extern "C" GAME_SECTION(MenuPlanet_TestForNewPlanet) int MenuPlanet_TestForNewPlanet()
{
	planetPlayer_t *data = &planetPlayers[GetCurrentCanvas()];
	int focus = -1;
	bool searching = true;
	for (int i = 0; i < getCount(&data->list); ++i) {
		planetEntry_t *entry = getPlanetItem(&data->list, i)->pData;
		if (entry->isNew && !entry->locked && searching) {
			focus = i;
			searching = false;
		}
	}
	return focus;
}

extern "C" GAME_SECTION(MenuPlanet_TestForIncompletePlanet) int MenuPlanet_TestForIncompletePlanet()
{
	planetPlayer_t *data = &planetPlayers[GetCurrentCanvas()];
	int focus = -1;
	bool searching = true;
	for (int i = 0; i < getCount(&data->list); ++i) {
		planetEntry_t *entry = getPlanetItem(&data->list, i)->pData;
		if (!*(volatile u8 *)&entry->complete && !entry->locked && searching) {
			focus = i;
			searching = false;
		}
	}
	return focus;
}
