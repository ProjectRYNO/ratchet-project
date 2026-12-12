#include "common.h"
#include "game_section.h"
#include "types.h"

struct NetTypeConnectionInfo;
extern s32 s_juggernautIndex;
void FastMemCopy(void *, const void *, s32) __asm__("FastMemCopy");
s32 GB_ConvertToJuggernautMsgCB(NetTypeConnectionInfo *, s32, s32, void *) __asm__("GB_ConvertToJuggernautMsgCB");

GAME_SECTION(GB_ConvertToJuggernautMsgCB) s32 GB_ConvertToJuggernautMsgCB(NetTypeConnectionInfo *connectionIndex, s32 worldId, s32 sourceClientIndex, void *messageData)
{
	u8 playerIndex;
	FastMemCopy(&playerIndex, messageData, 1);
	s32 index;
	if (playerIndex == 0xff) index = -1;
	else index = playerIndex & 0xf;
	s_juggernautIndex = index;
	return 1;
}
