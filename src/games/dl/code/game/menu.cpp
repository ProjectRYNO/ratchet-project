#include "common.h"
#include "game_section.h"
#include "fonts.h"

void Gui_DrawRC1_Help_Decorator(float, float, float, float, int, int) __asm__("Gui_DrawRC1_Help_Decorator");


void Gui_DrawDecoratedWindow(FontWindow &, int, char *, int, bool, int, bool, char *, char *, bool) __asm__("Gui_DrawDecoratedWindow");
int FontPrintWindow(FontWindow *, unsigned long, char *, int, float, float, unsigned long) __asm__("FontPrintWindow");
extern "C" int strlen(const char *);

GAME_SECTION(Gui_DrawRC1_Help_Decorator) void Gui_DrawRC1_Help_Decorator(float lowerY, float higherY, float lowerX, float higherX, int alpha, int rgb)
{
}

void Gui_DrawDecoratedWindow(FontWindow &, int, char *, int, bool, int, bool, char *, char *, bool) __asm__("Gui_DrawDecoratedWindow") GAME_SAVE_GPR128;
GAME_SAVE_GPR128_PRIMER(menu_SaveGpr128Primer);
/* Not byte-exact yet: 7 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(Gui_DrawDecoratedWindow) void Gui_DrawDecoratedWindow(FontWindow &rWindow, int rgba, char *text, int sizeType, bool centerY, int len, bool dontAddReturns, char *leftmsg, char *rightmsg, bool topBottomMsg)
{
	FontWindow tempWindow = rWindow;
	FontPrintWindow(&tempWindow, rgba, text, text ? strlen(text) : 0, 1.0f, 1.0f, 0x80000000);
	tempWindow.text_y = tempWindow.text_y + tempWindow.line_spacing * 9;
	FontPrintWindow(&tempWindow, rgba, leftmsg, leftmsg ? strlen(leftmsg) : 0, 1.0f, 1.0f, 0x80000000);
	tempWindow.text_y = tempWindow.line_spacing + tempWindow.text_y;
	FontPrintWindow(&tempWindow, rgba, rightmsg, rightmsg ? strlen(rightmsg) : 0, 1.0f, 1.0f, 0x80000000);
}

JUNK_ASM(func_00469798,
	"\tsw $2, 0x0($28)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xf0\n"
	"\tnop\n");
