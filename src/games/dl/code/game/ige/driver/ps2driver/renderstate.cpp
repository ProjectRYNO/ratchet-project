#include "common.h"
#include "game_section.h"
#include "ps2driver.h"
#include "../../../draw.h"
#include "../../../gameglobals.h"

void VU1_addGSregister(unsigned int reg, unsigned long rval, bool bFXRegTrackingAcknowledged) __asm__("VU1_addGSregister");
void UpdateViewContext(void) __asm__("UpdateViewContext");
void SetupGifPaging(int no_hud) __asm__("SetupGifPaging");
void DoGifPaging(void) __asm__("DoGifPaging");
void FontSet(int) __asm__("FontSet");

extern float IGE_DRIVER_PS2_prevVC_xratio;
extern int IGE_DRIVER_PS2_prev_font;
extern ViewContext VC __asm__("VC");
extern int g_CurrentFontName;
extern int gameMode;
extern unsigned char InFrontEnd;
extern GSMEM GSmem __asm__("GSmem");

GAME_SECTION(TurnZBufferOff) void TurnZBufferOff(void)
{
	VU1_addGSregister(0x47, 0x33001, 0);
}

GAME_SECTION(PostEngineRender) void PostEngineRender(void)
{
	FontSet(IGE_DRIVER_PS2_prev_font);
	VU1_addGSregister(0x4E, (long)(GSmem.zbuf >> 13) | 0x31000000, 0);
	VU1_addGSregister(0x47, 0x3000D, 0);
	VC.xratio = IGE_DRIVER_PS2_prevVC_xratio;
	UpdateViewContext();
}

/* PostEngineRender addresses these absolutely; GetEngineReadyToRender uses their $gp-relative form. */
float IGE_DRIVER_PS2_prevVC_xratio GAME_GP_DATA = 0;
int IGE_DRIVER_PS2_prev_font GAME_GP_DATA = 0;
unsigned char IGE_DRIVER_PS2_bMaskRenderClearZ GAME_GP_DATA = 0;

GAME_SECTION(GetEngineReadyToRender) void GetEngineReadyToRender(void)
{
	IGE_DRIVER_PS2_prevVC_xratio = VC.xratio;
	VC.xratio = 0.62f;
	UpdateViewContext();
	VU1_addGSregister(0x47, 0x33001, 0);
	IGE_DRIVER_PS2_prev_font = g_CurrentFontName;
	if (gameMode != 0) {
		IGE_DRIVER_PS2_bMaskRenderClearZ = 1;
	} else if (InFrontEnd != 0) {
		IGE_DRIVER_PS2_bMaskRenderClearZ = 1;
	} else {
		IGE_DRIVER_PS2_bMaskRenderClearZ = 0;
	}
}

GAME_SECTION(SetupTextureUploadTag) void SetupTextureUploadTag(void)
{
	SetupGifPaging(0);
}

GAME_SECTION(DoTextureUploads) void DoTextureUploads(void)
{
	DoGifPaging();
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00501980,
	"\tswc1 $f13, 0($28)\n"
	"\tnop\n");
