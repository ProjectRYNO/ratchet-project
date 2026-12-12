#include "common.h"
#include "game_section.h"
#include "Hero.h"

extern Hero *g_Hero[10];
s32 NumTeams GAME_GP_DATA = 0;
extern s32 TeamNameTags[10];
void *memset(void *, s32, u32) __asm__("memset");
char *msg_string(s32) __asm__("msg_string");
s32 GetTeamCount() __asm__("GetTeamCount");
char *GetTeamColorStr(s32) __asm__("GetTeamColorStr");

GAME_SECTION(GetTeamCount) s32 GetTeamCount()
{
	u8 teams[11];
	if (!NumTeams) {
		memset(teams, 0, 11);
		for (s32 i = 0; i < 10; ++i) {
			Hero *hero = g_Hero[i];
			if (hero && hero->mpTeam < 11 && !teams[hero->mpTeam]) {
				++NumTeams;
				// Retail reloads mpTeam after updating the cached count.
				teams[*(volatile s32 *)&hero->mpTeam] = true;
			}
		}
		if (NumTeams < 2) NumTeams = 2;
	}
	return NumTeams;
}

GAME_SECTION(GetTeamColorStr) char *GetTeamColorStr(s32 teamNum)
{
	return msg_string(TeamNameTags[teamNum]);
}
