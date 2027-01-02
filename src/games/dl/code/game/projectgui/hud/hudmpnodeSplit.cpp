// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf8
#include "common.h"
#include "types.h"
#include "game_section.h"

#include "hudmpnode.h"

extern "C" {
	extern hudNode_t node __asm__("HudMPNode_CommonData");
	extern int HudMPNode_Panel[2];
	extern int nodeIds[] __asm__("D_3D1B00");
	u32 Element(int *, int);
	bool GetBoundingRectangle(u32, float &, float &, float &, float &);
	bool SetRectLTRB(u32, float, float, float, float);
}

extern "C" GAME_SECTION(HudMPNode_UpdateNumNodesSplit) void HudMPNode_UpdateNumNodesSplit(void *)
{
	float left, unused, right, top, bottom;
	int *outer, *inner;
	GetBoundingRectangle(Element(HudMPNode_Panel, 3), left, unused, right, unused);
	float width = (right - left - (node.iDisplayNodes - 1) * 0.0078125f) / node.iDisplayNodes;
	for (int i = 0; i < node.iDisplayNodes; ++i) {
		int *base = nodeIds;
		outer = base + (i * 3 + 1);
		inner = &nodeIds[i * 3 + 2];
		GetBoundingRectangle(Element(HudMPNode_Panel, *outer), unused, top, unused, bottom);
		float start = left + width * i + i * 0.0078125f + -0.001f;
		float end = start + width + -0.001f;
		SetRectLTRB(Element(HudMPNode_Panel, *outer), start, top, end, bottom);
		GetBoundingRectangle(Element(HudMPNode_Panel, *inner), unused, top, unused, bottom);
		start += 0.0029062498f;
		end -= 0.00490625f;
		SetRectLTRB(Element(HudMPNode_Panel, *inner), start, top, end, bottom);
	}
}
