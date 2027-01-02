// GAME_EXTRA_FLAGS: -fno-gcse
#include "common.h"
#include "game_section.h"
#include "menucallbacks.h"
#include "menumission.h"
#include "missionfunc.h"
#include "gameglobals.h"
#include "guber/LevelBox.h"

extern char missionTitle[48] __asm__("D_0030A660");
extern char missionFormat[] __asm__("D_21F900");
extern missionEntry_t entries[] __asm__("D_0030AC28");
extern missionPlayer_t players[] __asm__("D_0030A6F0");
extern int screen __asm__("MenuMission_Screen");
extern "C" {
	extern u8 g_fromPlanetScreen;
	extern u8 g_fromMissionScreen;
	extern int g_planetIndex;
	int sprintf(char *, const char *, ...);
	char *msg_string(int);
	bool MF_IsMissionIndexVisibleToMenu(int, int);
	int MenuMission_GetMissionFocus();
	int MenuMission_GetStatusIcon(missionEntry_t *, int);
	u32 MenuMission_GetStatusColor(missionEntry_t *, int);
	int Element(int *, int);
}

static inline u8 missionOptionalNew(bool optional, const missionEntry_t *entry)
{
	long result = 0;
	if (optional)
		result = entry->isNew != 0;
	return result;
}

extern "C" GAME_SECTION(MenuMission_UpdateMissions) void MenuMission_UpdateMissions()
{
	missionPlayer_t &data = players[GetCurrentCanvas()];
	int planet;
	if (g_fromPlanetScreen) {
		planet = g_planetIndex;
	} else {
		planet = GetCurrentLevelIndex();
		g_planetIndex = planet;
		g_fromMissionScreen = true;
	}
	CtlList *list = &data.list;
	levelDef_t *def = GetLevelDef(planet);
	if (def) {
		list->Clear();
		int next = 0;
		bool header = false;
		sprintf(missionTitle, missionFormat, msg_string(0x3008), msg_string(def->name_tag));
		SetText(Element(&screen, 45), missionTitle);
		SetText(Element(&screen, 30), msg_string(def->title_tag));
		int level = ConvertToLevelIndex(planet);
		int count = GetLevelMissionCount(ConvertLevelIndex(level));
		for (int i = 0; i < count; ++i) {
			CtlList *items = &data.list;
			if (MF_IsMissionIndexVisibleToMenu(level, i)) {
				missionEntry_t *entry = &entries[next++];
				list->Insert(entry, -1);
				MissionDef *mission = GetMissionDef(ConvertMissionIndex(level, i));
				bool optional = mission->mission_type != 0;
				if (optional && !header) {
					entry->type = 1;
					entry->title = 0x3471;
					header = true;
					entry = &entries[next++];
					list->Insert(entry, -1);
				}
				ctlListItem_t *item = missionEntryAt(list, missionCount(items) - 1);
				MF_MissionSave *stat = MF_GetMissionStat(level, i);
				entry->complete = stat->completes != 0;
				int flags = stat->status;
				entry->index = i;
				entry->isNew = !missionBit(flags, 2);
				flags = stat->status;
				entry->type = 0;
				entry->locked = !missionBit(flags, 1);
				if (entry->complete || (entry->isNew || (entry->locked || optional))) {
					int icon = MenuMission_GetStatusIcon(entry, missionOptionalNew(optional, entry));
					if (icon) {
						SetVisibility(Panel_Element(&item->pnlItem, 2), true);
						SetTexture(Panel_Element(&item->pnlItem, 2), icon);
						SetColor(Panel_Element(&item->pnlItem, 2), MenuMission_GetStatusColor(entry, false));
					} else {
						SetVisibility(Panel_Element(&item->pnlItem, 2), false);
					}
				} else {
					SetVisibility(Panel_Element(&item->pnlItem, 2), false);
				}
			}
		}
	}
	list->SetFocus(MenuMission_GetMissionFocus());
	data.updates |= 1;
	data.updates &= ~2;
}
