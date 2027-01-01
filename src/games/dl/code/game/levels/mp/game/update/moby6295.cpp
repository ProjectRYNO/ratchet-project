// Level image mp, .text piece game/update/moby6295 at 0x0040a8c0 (0x2538 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

#include "mathfunc_inline.h"
#include "levels/include/update/moby6295.h"

/* $gp data of the image (GAME_GP_DATA becomes a reference to the retail bytes). */
s32 D_00221274 __asm__("D_00221274") GAME_GP_DATA = 0;

/* Functions of this piece that are still assembly. */
void func_0040B310(MobyInstance *pMoby, m6295Entry_t *pEntry) __asm__("func_0040B310");

SAME_AS_BOOT(SpawnMoby_6295s, SpawnMoby_6295s);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040AB68);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040ACA0);
GAME_SECTION(func_0040B090) void m6295Draw(MobyInstance *pMoby)
{
	s32 i;
	s32 team = 1;
	s32 rgba;
	for (i = 0; i < D_00221274; i++) {
		m6295Entry_t *pEntry = &D_00374B50[i];
		if (pEntry->pMoby == pMoby) {
			func_0040B310(pMoby, pEntry);
			if (!pEntry->hidden) {
				float scale = MB_randRange(0.125f, 0.25f) * 5.0f;
				FX_DrawCamFacingPoly(pEntry->pos, 0x39, 0x3f7f0000, 1, scale, 1.25f, MB_randRot());
				scale = MB_randRange(0.0625f, 0.125f) * 5.0f;
				FX_DrawCamFacingPoly(pEntry->pos, 0x39, 0x5f7f7f7f, 1, scale, 1.24f, MB_randRot());
				FX_DrawCamFacingPoly(pEntry->pos, 0xb, 0x103f0000, 1, MB_randRange(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
			}
		}
	}
	s32 alpha = D_002235FC << 24;
	rgba = alpha | 0xff0032;
	if (team != 1) {
		if (team == 2) rgba = alpha | 0x204080;
		else if (team == 3) rgba = alpha | 0x1040ff;
	}
	FX_DrawCamFacingPoly(pMoby->pos, 0x3d, rgba, 1, D_00223600, 0.5f, 0.0f);
	FX_DrawCamFacingPoly(pMoby->pos, 0x3d, rgba, 1, D_00223600 * 1.5f, 0.5f, 0.0f);
	float s = D_00223600 + 0.3f;
	s32 a = D_002235FC - 6;
	if (a < 0) a = 0;
	D_002235FC = a;
	D_00223600 = s;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040B310);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040B518);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040B760);
SAME_AS_BOOT(func_0040BA78, M3303_CapBolt);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040BAA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", UpdateMoby_6298__FP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6295", func_0040C840);
SAME_AS_BOOT(func_0040CDF0, func_0044D930);
