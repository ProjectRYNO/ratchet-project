// Level image mp, .text piece game/credits at 0x004bd230 (0x2bc8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

#include "types.h"
#include "fonts.h"
#include "gameglobals.h"

SAME_AS_BOOT(_mode_creditsInit, _mode_creditsInit);
SAME_AS_BOOT(_mode_creditsUnInit, _mode_creditsUnInit);
SAME_AS_BOOT(setArrayContents, setArrayContents);
SHARED(getSumUpToN__FPii, getSumUpToN__FPii);
SAME_AS_BOOT(_credits_update, _credits_update);
SHARED(_credits_draw__Fv, _credits_draw__Fv);
SAME_AS_BOOT(Credit_AddSequence, Credit_AddSequence);
SHARED(func_004BEA80, func_004BEA80);
SHARED(func_004BEF70, func_004BEF70);
SHARED(func_004BEFB8, func_004BEFB8);
struct CreditDefView {
	/* 0x000 */ u8 pad000[0x22];
	/* 0x022 */ short page;
	/* 0x024 */ u8 pad024[0x36c];
	/* 0x390 */ int returnYIncrement;
};
struct CreditSequenceView { // 0x4c
	/* 0x00 */ int head[8];
	/* 0x20 */ int lineYIncrement[10];
	/* 0x48 */ int timeOnScreen;
};
extern CreditDefView Credit __asm__("Credit");
extern CreditSequenceView g_CreditPages[64] __asm__("g_CreditPages");
extern SCRN Scrn __asm__("Scrn");
/* Declared larger than 8 bytes so the compiler splits its address into %hi/%lo like retail. */
extern float D_23B880[3] __asm__("D_23B880");
/* Line flags that make a sliding line enter from the other side. */
u32 D_21E3DC __asm__("D_21E3DC") GAME_GP_DATA = 0;
extern "C" int strlen(const char *);
int FontLen(const char *s, int len) __asm__("FontLen");
void SetFontWindow(FontWindow *window, int win_top, int win_bot, int win_left, int win_right, int text_x,
	int text_y, int line_spacing, int flags) __asm__("SetFontWindow");
void FontPrintWindow(FontWindow *, unsigned long, char *, int, float, float, unsigned long) __asm__("FontPrintWindow");
void DrawRectOverlay(int, int, int, int, unsigned long) __asm__("DrawRectOverlay");
int creditSlideX(float a, float b, float t) __asm__("func_004BFAA8");
float creditScaleX(float t) __asm__("func_004BEF70");
float creditScaleY(float t) __asm__("func_004BEFB8");

// Draws one credit line: style 0 prints the text, style 1 draws its backing rectangle. mode picks how the
// line enters (0 centred, 1 offset by t, 2 slide in, 3 slide out); t is the transition time.
GAME_SECTION(func_004BEFE0) void creditDrawLine(char *text, int mode, unsigned long color, int y, int style, u32 flags,
	int line, float t)
{
	int x = 0;
	int side = flags & D_21E3DC;
	float alpha;
	float scaleX;
	float scaleY;

	FontLen(text, strlen(text));
	alpha = 0.0f;
	scaleX = 1.0f;
	scaleY = 1.0f;
	switch (mode) {
	case 1:
		x = (int)t;
	case 0:
		alpha = 1.0f;
		x += Scrn.size_x / 2;
		break;
	case 2:
		if (!side)
			x = creditSlideX(D_23B880[0], (float)(Scrn.size_x / 2), t);
		else
			x = Scrn.size_x - creditSlideX(D_23B880[0], (float)(Scrn.size_x / 2), t);
		alpha = t;
		scaleX = creditScaleX(alpha);
		scaleY = creditScaleY(alpha);
		break;
	case 3:
		if (!side)
			x = Scrn.size_x - creditSlideX(D_23B880[0], (float)(Scrn.size_x / 2), 1.0f - t);
		else
			x = creditSlideX(D_23B880[0], (float)(Scrn.size_x / 2), 1.0f - t);
		alpha = 1.0f - t;
		scaleX = creditScaleX(alpha);
		scaleY = creditScaleY(alpha);
		break;
	}
	if (style == 0) {
		FontWindow window;
		int h = g_CreditPages[Credit.page].lineYIncrement[line];
		SetFontWindow(&window, y, y + h, -Scrn.size_x, Scrn.size_x * 2, x, y + h / 2,
			Credit.returnYIncrement, 3);
		FontPrintWindow(&window, color, text, -1, scaleY, scaleX, 0x80000000);
	} else if (style == 1) {
		DrawRectOverlay(y + 2, y + g_CreditPages[Credit.page].lineYIncrement[line] - 2, -Scrn.size_x,
			Scrn.size_x * 2, (int)(alpha * 96.0f) << 24);
	}
}

SHARED(func_004BF328, func_004BF328);
SHARED(func_004BF5C0, func_004BF5C0);
SHARED(func_004BF7A0, func_004BF7A0);
SAME_AS_BOOT(Credit_InitializeMessagePool, Credit_InitializeMessagePool);
SAME_AS_BOOT(Credit_PageForLine, Credit_PageForLine);
SAME_AS_BOOT(Credit_SequenceTrigger, Credit_SequenceTrigger);
SAME_AS_BOOT(Credit_AdvancePage, Credit_AdvancePage);
SAME_AS_BOOT(Credit_SeekNextLines, Credit_SeekNextLines);
SHARED(func_004BFAA8, func_004BFAA8);
SHARED(func_004BFAD0, func_004BFAD0);
SAME_AS_BOOT(func_004BFCA0, InitForCheats);
SHARED(func_004BFCA8, func_004BFCA8);
SAME_AS_BOOT(func_004BFDF0, func_00459750);
