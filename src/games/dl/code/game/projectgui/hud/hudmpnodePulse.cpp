// GAME_EXTRA_FLAGS: -ffast-math -mvu0-use-vf0-vf8
#include "common.h"
#include "hudmpnode.h"
#include "game_section.h"

typedef struct hudNodeIds {
	/* 0x00 */ int vLabels[4];
	/* 0x10 */ int vUpgrades[3];
} hudNodeIds_t;

extern "C" {
	extern hudNodeTeam_t teams[] __asm__("D_003095D0");
	extern int HudMPNode_Panel[2];
	extern const hudNodeIds_t ids[] __asm__("D_3D1AC8");
	void HudMPNode_GetOrderedTeams(hudMPTeam_t **first, hudMPTeam_t **second);
	u32 GuiMain_GetTeamColor(int, int);
	u32 GuiMain_UpdatePulse(float &, float, u32, u32);
	u32 FastTweenColor(u32, u32, float);
	float Lerp___dupe2(float, float, float);
	u32 Element(int *, int);
	bool SetColor(u32, u32);
}

extern "C" GAME_SECTION(HudMPNode_UpdatePulse) void HudMPNode_UpdatePulse()
{
	hudMPTeam_t *ordered[2];
	int i, j;
	u32 color;
	float value;
	HudMPNode_GetOrderedTeams(&ordered[0], &ordered[1]);
	for (i = 0; i < 2; ++i) {
		for (j = 0; j < 3; ++j) {
			if (teams[i].vUpgrades[j]) {
				if (j == teams[i].iInProgress) {
					color = GuiMain_GetTeamColor(ordered[i]->iTeam, 2);
					u32 target = GuiMain_GetTeamColor(ordered[i]->iTeam, 3);
					value = 5.0f;
					float fraction = teams[i].iTimer / value;
					fraction = fraction > 1.0f ? 1.0f : fraction;
					fraction = fraction < 0.0f ? 0.0f : fraction;
					color = GuiMain_UpdatePulse(teams[i].fPulse,
						Lerp___dupe2(0.2f, 0.02f, fraction), color, target);
				} else if (j == teams[i].iNew) {
					value = teams[i].fPulse - 0.02f;
					teams[i].fPulse = value;
					if (value <= 0.0f) {
						teams[i].fPulse = 0.0f;
						teams[i].iNew = -1;
					}
					color = FastTweenColor(GuiMain_GetTeamColor(ordered[i]->iTeam, 3), 0x80ffffff,
						teams[i].fPulse > 1.0f ? 1.0f : teams[i].fPulse);
				} else {
					color = GuiMain_GetTeamColor(ordered[i]->iTeam, 3);
				}
			} else {
				color = GuiMain_GetTeamColor(ordered[i]->iTeam, 2);
			}
			SetColor(Element(HudMPNode_Panel, ids[i].vUpgrades[j]), color);
		}
	}
}
