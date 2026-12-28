// GAME_EXTRA_FLAGS: -mno-split-addresses
#include "common.h"
#include "game_section.h"
#include "core.h"

GAME_SECTION(Interpolate) void Channel2f_Interpolate(float t, Channel2f *result, Channel2f *key0, Channel2f *key1)
{
	float remaining = 1.0f - t;
	result->m_x = remaining * key0->m_x + t * key1->m_x;
	result->m_y = remaining * key0->m_y + t * key1->m_y;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/ige/core/Channels", func_00500CE8);

GAME_SECTION(Interpolate___dupe2) void Channel1f_Interpolate(float t, Channel1f *result, Channel1f *key0, Channel1f *key1)
{
	float start;

	start = key0->m_t;
	result->m_t = start + (t * (key1->m_t - start));
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/ige/core/Channels", func_00500D10);

GAME_SECTION(Interpolate___dupe3) void ChannelARGB_Interpolate(float t, ChannelARGB *result, ChannelARGB *key0, ChannelARGB *key1)
{
	result->m_argb = FastTweenColor(key0->m_argb, key1->m_argb);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/ige/core/Channels", func_00500D60);
