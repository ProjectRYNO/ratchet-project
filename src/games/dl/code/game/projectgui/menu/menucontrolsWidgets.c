// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf11
#include "common.h"
#include "game_section.h"
#include "menucontrols.h"

extern controlsOption_t options[] __asm__("D_3D9370");
extern int screen __asm__("MenuControls_Screen");
extern u8 controlsSettings[] __asm__("bootSettings");
extern char helpText[] __asm__("D_0030A130");
extern char helpFormat[] __asm__("D_21F888");
extern float labelPos[][2] __asm__("D_3D1D98");

int GetCurrentCanvas(void);
void Create___dupe3(int *, int, int);
u8 SetCanvasLayer(int, int);
int GuiMain_GetBaseFrame(int);
void SetFrame(int *, float, int);
int Element(int *, int);
char *msg_string(int);
u8 SetText(int, char *);
u32 GuiMain_GetTeamColor(int, int);
u8 SetVertexColors(int, u32, u32, u32, u32);
int sprintf(char *, const char *, ...);
u8 Create_WidgetText_(int);
u8 SetPosition(int, float, float);
u8 SetScale(int, float, float);
u8 SetDropShadow(int, u8);
u8 SetAlignmentFlags(int, u32, u32);
u8 SetVisibility(int, u8);
u8 SetColor(int, u32);
u8 AddFrameToContainer(int, int);

GAME_SECTION(MenuControls_CreateWidgets) void MenuControls_CreateWidgets(void)
{
	int light, dark;
	int i, id;
	int player = GetCurrentCanvas();
	float scale;
	Create___dupe3(&screen, 33, -1);
	SetCanvasLayer(15, screen);
	SetFrame(&screen, GuiMain_GetBaseFrame(player), -1);
	SetText(Element(&screen, options[0].label), msg_string(0x15e3));
	SetText(Element(&screen, options[1].label), msg_string(0x2373));
	SetText(Element(&screen, options[2].label), msg_string(0x2374));
	SetText(Element(&screen, options[3].label), msg_string(0x2f1e));
	SetText(Element(&screen, options[4].label), msg_string(0x18f));
	SetText(Element(&screen, options[5].label), msg_string(0x507));
	light = GuiMain_GetTeamColor(1, 0);
	dark = GuiMain_GetTeamColor(1, 2);
	SetVertexColors(Element(&screen, 23), dark, light, dark, light);
	sprintf(helpText, helpFormat, msg_string(0x234f), msg_string(0x2350));
	SetText(Element(&screen, 19), helpText);
	SetText(Element(&screen, 20), msg_string(0x112));

	for (i = 0; i < 13; ++i) {
		id = Element(&screen, 180 + i);
		Create_WidgetText_(id);
		SetPosition(id, labelPos[i][0], labelPos[i][1]);
		// GameSettings::Language at 0xbd controls the label scale.
		switch (controlsSettings[0xbd]) {
		case 2: scale = 0.8f; break;
		case 3: scale = 0.8f; break;
		case 4: scale = 1.0f; break;
		case 5: scale = 1.0f; break;
		default: scale = 1.0f; break;
		}
		SetScale(id, scale, scale);
		SetDropShadow(id, true);
		if (i < 5)
			SetAlignmentFlags(id, 2, 3);
		else
			SetAlignmentFlags(id, 1, 3);
		SetVisibility(id, true);
		SetColor(id, 0x80d0d0d0);
		AddFrameToContainer(screen, id);
	}
}
