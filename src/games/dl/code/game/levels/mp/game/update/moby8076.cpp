// Level image mp, .text piece game/update/moby8076 at 0x0041d400 (0x5990 bytes).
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

struct MobyInstance;

s32 D_221580 __asm__("D_221580") GAME_GP_DATA = 0;

SAME_AS_BOOT(SpawnMoby_8076, SpawnMoby_8076);
SHARED(func_0041D8D8, func_0041D8D8);
SHARED(UpdateMoby_8076__FP12MobyInstance, UpdateMoby_8076__FP12MobyInstance);
GAME_SECTION(func_0041DE18) void *m8076GetInterface(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0) {
		*pSize = 4;
		return &D_221580;
	}
	return 0;
}

SHARED(func_0041DE38, func_0041DE38);
SHARED(func_0041DFC8, func_0041DFC8);
SHARED(func_0041E1F0, func_0041E1F0);
SHARED(func_0041E2D0, func_0041E2D0);
SHARED(func_0041E3A8, func_0041E3A8);
SHARED(func_0041E7A0, func_0041E7A0);
SHARED(func_0041ECD0, func_0041ECD0);
SHARED(func_0041ED28, func_0041ED28);
SHARED(func_0041EF40, func_0041EF40);
SHARED(func_0041F058, func_0041F058);
SHARED(func_0041F268, func_0041F268);
SHARED(func_0041F298, func_0041F298);
SHARED(func_0041F2C8, func_0041F2C8);
SHARED(func_0041F338, func_0041F338);
SHARED(func_0041F3A8, func_0041F3A8);
SHARED(func_0041F5B8, func_0041F5B8);
SHARED(func_0041F778, func_0041F778);
SHARED(func_0041F840, func_0041F840);
SHARED(func_0041F9B0, func_0041F9B0);
SHARED(func_0041FAD0, func_0041FAD0);
SHARED(func_0041FB20, func_0041FB20);
SHARED(func_0041FB40, func_0041FB40);
SHARED(func_0041FC90, func_0041FC90);
SHARED(func_0041FCC8, func_0041FCC8);
SHARED(func_004202F0, func_004202F0);
SHARED(func_00420AC0, func_00420AC0);
SAME_AS_BOOT(func_00420C80, M8263_DrawGroundRing);
SHARED(func_00420D20, func_00420D20);
SHARED(func_00420E38, func_00420E38);
SHARED(func_00420F20, func_00420F20);
SHARED(func_00420F78, func_00420F78);
SAME_AS_BOOT(func_00420FA8, M8263_DrawPinchDistortion);
SHARED(func_004210B0, func_004210B0);
SAME_AS_BOOT(func_00421118, mode_creditsInit);
SHARED(M8263_Stage2_A_FX__FP12MobyInstance, M8263_Stage2_A_FX__FP12MobyInstance);
SAME_AS_BOOT(func_00421370, M8263_Stage2_B_FX);
SHARED(func_00421620, func_00421620);
SHARED(func_00421778, func_00421778);
SAME_AS_BOOT(func_00421AC0, M8263_DrawParticles);
SAME_AS_BOOT(func_00421D70, M8263_DrawScreenFlash);
SHARED(func_00421DC0, func_00421DC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8076", func_004221A8);
SAME_AS_BOOT(func_00422398, Sticky_PointRelativeToShadowVolumeJoint);
SAME_AS_BOOT(func_00422928, Sticky_GetStickPoint);
SAME_AS_BOOT(func_00422948, M8244_AttachPointToJoint);
SAME_AS_BOOT(func_00422AB8, Sticky_FX);
SAME_AS_BOOT(func_00422D70, mode_creditsInit);
