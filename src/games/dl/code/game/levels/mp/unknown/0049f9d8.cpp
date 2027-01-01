// Level image mp, .text piece unknown/0049f9d8 at 0x0049f9d8 (0x7e28 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

struct UpdateCam;

void func_004A4000(UpdateCam *pCam) __asm__("func_004A4000");
void func_004A47A0(UpdateCam *pCam) __asm__("func_004A47A0");
void func_004A0D90(UpdateCam *pCam) __asm__("func_004A0D90");
void func_004A12C8(UpdateCam *pCam) __asm__("func_004A12C8");

SHARED(func_0049F9D8, func_0049F9D8);
SHARED(func_0049FA40, func_0049FA40);
SAME_AS_BOOT(func_0049FAB0, func_00459750);
SHARED(func_0049FAB8, func_0049FAB8);
SHARED(func_0049FB38, func_0049FB38);
SAME_AS_BOOT(func_0049FCF0, Camera_DeactivateMobyDrivenCam);
SHARED(func_004A0010, func_004A0010);
SHARED(InitCamera_5__FP9UpdateCam, InitCamera_5__FP9UpdateCam);
SHARED(UpdateMobyDrivenCam__FP9UpdateCam, UpdateMobyDrivenCam__FP9UpdateCam);
SAME_AS_BOOT(ActivateCamera_5__FP9UpdateCamT0, GetCurrentFrameRate);
SHARED(UpdateCamera_5__FP9UpdateCam, UpdateCamera_5__FP9UpdateCam);
SAME_AS_BOOT(ExitCamera_5__FP9UpdateCam, InitForCheats);
SHARED(InitCamera_7__FP9UpdateCam, InitCamera_7__FP9UpdateCam);
SHARED(func_004A0D90, func_004A0D90);
SHARED(func_004A12C8, func_004A12C8);
GAME_SECTION(func_004A1650) void cam49f9d8Update(UpdateCam *pCam)
{
	func_004A0D90(pCam);
	func_004A12C8(pCam);
}

SHARED(func_004A1680, func_004A1680);
SHARED(func_004A16C8, func_004A16C8);
SHARED(func_004A1750, func_004A1750);
SHARED(func_004A17A8, func_004A17A8);
SAME_AS_BOOT(ActivateCamera_7__FP9UpdateCamT0, GetCurrentFrameRate);
SHARED(UpdateCamera_7__FP9UpdateCam, UpdateCamera_7__FP9UpdateCam);
SHARED(ExitCamera_7__FP9UpdateCam, ExitCamera_7__FP9UpdateCam);
SHARED(InitCamera_19__FP9UpdateCam, InitCamera_19__FP9UpdateCam);
SHARED(UpdateCamera_19__FP9UpdateCam, UpdateCamera_19__FP9UpdateCam);
SHARED(func_004A2D08, func_004A2D08);
SHARED(func_004A3210, func_004A3210);
SHARED(func_004A3240, func_004A3240);
SHARED(func_004A3278, func_004A3278);
SHARED(func_004A33F0, func_004A33F0);
SHARED(func_004A3448, func_004A3448);
SHARED(func_004A34C8, func_004A34C8);
SHARED(func_004A3550, func_004A3550);
JUNK_ASM(func_004A35E8,
	"\tsb $0, 0xb2($3)\n"
	"\tnop\n"
	"\tsb $0, 0xb4($2)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n");
SHARED(func_004A3600, func_004A3600);
SHARED(ActivateCamera_19__FP9UpdateCamT0, ActivateCamera_19__FP9UpdateCamT0);
SAME_AS_BOOT(ExitCamera_19__FP9UpdateCam, InitForCheats);
SHARED(ActivateCamera_32__FP9UpdateCamT0, ActivateCamera_32__FP9UpdateCamT0);
SHARED(InitCamera_32__FP9UpdateCam, InitCamera_32__FP9UpdateCam);
SHARED(UpdateCamera_32__FP9UpdateCam, UpdateCamera_32__FP9UpdateCam);
SHARED(ExitCamera_32__FP9UpdateCam, ExitCamera_32__FP9UpdateCam);
SHARED(func_004A3B18, func_004A3B18);
SHARED(InitCamera_29__FP9UpdateCam, InitCamera_29__FP9UpdateCam);
GAME_SECTION(UpdateCamera_29__FP9UpdateCam) void UpdateCamera_29(UpdateCam *pCam)
{
	func_004A4000(pCam);
	func_004A47A0(pCam);
}

SHARED(func_004A4000, func_004A4000);
SHARED(func_004A47A0, func_004A47A0);
SHARED(ActivateCamera_29__FP9UpdateCamT0, ActivateCamera_29__FP9UpdateCamT0);
SHARED(ExitCamera_29__FP9UpdateCam, ExitCamera_29__FP9UpdateCam);
SHARED(func_004A4D70, func_004A4D70);
SHARED(func_004A4F38, func_004A4F38);
SAME_AS_BOOT(func_004A54B8, func_0044D930);
SHARED(sndvtbl_Update_2, sndvtbl_Update_2);
SHARED(func_004A5710, func_004A5710);
SHARED(func_004A5938, func_004A5938);
SHARED(func_004A5CA8, func_004A5CA8);
SHARED(func_004A5D88, func_004A5D88);
SHARED(func_004A5E90, func_004A5E90);
SHARED(func_004A6230, func_004A6230);
SHARED(func_004A62D8, func_004A62D8);
SHARED(func_004A6790, func_004A6790);
SHARED(func_004A6FF0, func_004A6FF0);
SHARED(func_004A71A0, func_004A71A0);
SHARED(func_004A77E0, func_004A77E0);
