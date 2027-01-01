// Level image mp, .text piece game/FXSpawn at 0x004ca9c8 (0x5630 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(Teleport_VehiclePlayer, Teleport_VehiclePlayer);
SHARED(func_004CAA50, func_004CAA50);
SHARED(func_004CAAC0, func_004CAAC0);
SAME_AS_BOOT(func_004CAB50, func_0043D930);
SAME_AS_BOOT(Lightning_SimpleTwoPoint, Lightning_SimpleTwoPoint);
SAME_AS_BOOT(func_004CAC18, func_0044E1C0);
SHARED(func_004CAC28, func_004CAC28);
SAME_AS_BOOT(FXS_DrawFrozen, FXS_DrawFrozen);
SAME_AS_BOOT(ShadowVolume_Ice, ShadowVolume_Ice);
SAME_AS_BOOT(ShadowVolume_Electric, ShadowVolume_Electric);
SAME_AS_BOOT(ShadowVolume_Fire, ShadowVolume_Fire);
SHARED(func_004CC4E0, func_004CC4E0);
SHARED(func_004CC6A0, func_004CC6A0);
SHARED(func_004CC978, func_004CC978);
float FastSin(float) __asm__("FastSin");
float FastCos(float) __asm__("FastCos");

/* Two words of an earlier function's epilogue sit at the start of this slot (D21). */
JUNK_ASM(func_004CCD50, "\taddiu $29, $29, 0xf0\n\tnop\n");
// Waveform value at time t (wrapped into 0..1) for wave type 0..8: constant, ramp up, ramp down, sine,
// cosine, square, triangle, and triangles in the first or second half only. Other types give 0.
GAME_SECTION(func_004CCD50) float fxWaveform(void *pThis, int type, float t)
{
	float r = 0.0f;

	if (t < 0.0f || t > 1.0f) {
		t -= (float)(int)t;
		if (t < 0.0f)
			t += 1.0f;
	}
	switch (type) {
	case 1:
		r = t;
		break;
	case 2:
		r = 1.0f - t;
		break;
	case 3:
		r = FastSin((t - 0.5f) * 2.0f * 3.14159274f) * 0.5f + 0.5f;
		break;
	case 4:
		r = FastCos((t - 0.5f) * 2.0f * 3.14159274f) * 0.5f + 0.5f;
		break;
	case 5:
		r = 0.0f;
		if (!(t < 0.5f))
			break;
	case 0:
		r = 1.0f;
		break;
	case 6:
		if (t < 0.5f)
			r = t + t;
		else
			r = (0.5f - (t - 0.5f)) * 2.0f;
		break;
	case 7:
		if (t > 0.5f)
			r = 0.0f;
		else if (t < 0.25f)
			r = t * 4.0f;
		else
			r = (0.25f - (t - 0.25f)) * 4.0f;
		break;
	case 8:
		if (t < 0.5f)
			r = 0.0f;
		else if (t < 0.75f)
			r = (t - 0.5f) * 4.0f;
		else
			r = (0.25f - (t - 0.75f)) * 4.0f;
		break;
	}
	return r;
}

SHARED(DrawShell__16FXUtilsInterfaceR4mtx415FX_TEXTURE_ENUMfii15FX_BlendModes_e, DrawShell__16FXUtilsInterfaceR4mtx415FX_TEXTURE_ENUMfii15FX_BlendModes_e);
SAME_AS_BOOT(func_004CD2C0, DrawShellEdgeFaded);
SHARED(func_004CDB98, func_004CDB98);
SHARED(func_004CEE38, func_004CEE38);
SHARED(func_004CF130, func_004CF130);
SHARED(func_004CF438, func_004CF438);
