#include "common.h"
#include "game_section.h"
#include "Hero.h"

extern Hero *g_Hero[10];
extern s32 TeamNameTags[10];
char *msg_string(s32) __asm__("msg_string");
s32 GetTeamCount() __asm__("GetTeamCount");
char *GetTeamColorStr(s32) __asm__("GetTeamColorStr");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Team", GetTeamCount);

GAME_SECTION(GetTeamColorStr) char *GetTeamColorStr(s32 teamNum)
{
	return msg_string(TeamNameTags[teamNum]);
}
