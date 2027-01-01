// Level image mp, .text piece game/update/moby9923 at 0x003f2810 (0xc7f0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

#include "mobyutil.h"

extern int D_373A60[][6] __asm__("D_373A60");

#include "types.h"

struct MobyInstance;

u64 D_221118 __asm__("D_221118") GAME_GP_DATA = 0;

SAME_AS_BOOT(M9923_ClearPendingRocket, M9923_ClearPendingRocket);
GAME_SECTION(func_003F2868) void m9923ClearSlot(MobyInstance *pMoby)
{
	int *pVars = (int *)pMoby->pVar;

	if (pVars[0xb4 / 4] != -1) {
		pMoby->prevState = pVars[0xb4 / 4];
		D_373A60[pVars[0xb8 / 4]][pVars[0xb4 / 4]] = 0;
	}
}

SHARED(func_003F28B8, func_003F28B8);
SHARED(func_003F31F8, func_003F31F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9923", func_003F34A0);
SHARED(UpdateMoby_4236__FP12MobyInstance, UpdateMoby_4236__FP12MobyInstance);
SHARED(func_003F5470, func_003F5470);
SHARED(func_003F5B78, func_003F5B78);
SAME_AS_BOOT(func_003F5DF0, _M9923_GetExhaustPos);
SHARED(func_003F5E48, func_003F5E48);
SHARED(func_003F5EF8, func_003F5EF8);
SHARED(func_003F5F68, func_003F5F68);
SHARED(func_003F5F80, func_003F5F80);
SHARED(func_003F6170, func_003F6170);
SHARED(func_003F61A8, func_003F61A8);
SHARED(func_003F61F0, func_003F61F0);
SHARED(func_003F6298, func_003F6298);
SHARED(func_003F7280, func_003F7280);
SHARED(func_003F7558, func_003F7558);
SHARED(func_003F7968, func_003F7968);
SHARED(func_003F7A38, func_003F7A38);
SHARED(func_003F82F8, func_003F82F8);
SAME_AS_BOOT(func_003F8578, TransitionSpace_UpdateMobySpace);
SHARED(func_003F85A8, func_003F85A8);
SHARED(func_003F8630, func_003F8630);
SHARED(func_003F89D8, func_003F89D8);
SAME_AS_BOOT(func_003F8EC0, mode_creditsInit);
SAME_AS_BOOT(func_003F8EE0, M4246_UpdateShotTargeting);
SHARED(func_003F93F0, func_003F93F0);
SHARED(func_003F94E8, func_003F94E8);
SHARED(func_003F9700, func_003F9700);
SHARED(func_003F9858, func_003F9858);
SHARED(func_003F9AF8, func_003F9AF8);
SHARED(func_003F9FC0, func_003F9FC0);
SHARED(func_003FA090, func_003FA090);
SHARED(func_003FA7E0, func_003FA7E0);
SHARED(func_003FA808, func_003FA808);
SHARED(func_003FA848, func_003FA848);
SHARED(func_003FA950, func_003FA950);
SHARED(func_003FA9A0, func_003FA9A0);
void MB_setState(MobyInstance *pMoby, s32 state, s32 stateType) __asm__("MB_setState");
float FastArcTan(float, float) __asm__("FastArcTan");

/* Class 9923 vars (pMoby->pVar); only the fields func_003FABE8 sets are known. */
typedef struct m9923Vars {
	/* 0x00 */ s16 state;
	/* 0x02 */ s16 pad02;
	/* 0x04 */ float speed;
	/* 0x08 */ float angle;
	/* 0x0c */ float angleTarget;
	/* 0x10 */ s32 word10;
	/* 0x14 */ s32 word14;
	/* 0x18 */ float scaleA;
	/* 0x1c */ float scaleB;
	/* 0x20 */ s32 target;
	/* 0x24 */ s32 word24;
	/* 0x28 */ s32 lastTarget;
	/* 0x2c */ u8 byte2c;
	/* 0x2d */ u8 active;
	/* 0x2e */ s16 half2e;
	/* 0x30 */ s32 word30;
	/* 0x34 */ u8 pad34[2];
	/* 0x36 */ u8 byte36;
	/* 0x37 */ u8 byte37;
	/* 0x38 */ u8 pad38[4];
	/* 0x3c */ u8 byte3c;
	/* 0x3d */ u8 byte3d;
} m9923Vars_t;

/* Declared with three elements so the compiler splits its address into %hi/%lo like retail. */
extern float D_23D4B0[3] __asm__("D_23D4B0");
/* 16-byte tables, declared at 8 bytes (small data) so their addresses are built whole like retail (D23). */
extern float D_2222E0[2] __asm__("D_2222E0");
extern float D_2222F0[2] __asm__("D_2222F0");
extern float D_222300[2] __asm__("D_222300");
extern float D_222310[2] __asm__("D_222310");
/* Per-player copies of the four tables above, set when the player starts this moby. */
float D_2210B0[4] __asm__("D_2210B0") GAME_GP_DATA = {0};
float D_2210C0[4] __asm__("D_2210C0") GAME_GP_DATA = {0};
float D_2210D0[4] __asm__("D_2210D0") GAME_GP_DATA = {0};
float D_2210E0[4] __asm__("D_2210E0") GAME_GP_DATA = {0};

/* The hero's player index (Hero vtable slot 19; the vtable pointer is at 0x14). */
static inline s32 m9923HeroIndex(u8 *pHero)
{
	return (*(s32 (**)(u8 *))(*(u8 **)(pHero + 0x14) + 0x4c))(pHero);
}

GAME_SECTION(func_003FABE8) void m9923Start(MobyInstance *pMoby, u8 *pHero)
{
	m9923Vars_t *pVars = (m9923Vars_t *)pMoby->pVar;
	float angle;

	MB_setState(pMoby, 2, -1);
	pVars->state = 0;
	pVars->speed = 0.36666667f;
	angle = FastArcTan(1.0f, D_23D4B0[0]) * 2.0f;
	pVars->active = 1;
	pVars->angle = angle;
	pVars->byte36 = 0;
	pVars->angleTarget = angle + (0.17453292f - angle) * 0.25f;
	if (pHero[0x266d]) {
		s32 i = m9923HeroIndex(pHero);
		D_2210B0[i] = D_2222F0[i];
		D_2210C0[i] = D_222300[i];
		D_2210D0[i] = D_222310[i];
		D_2210E0[i] = D_2222E0[i];
	}
	pVars->scaleA = 1.0f;
	pVars->scaleB = 1.0f;
	pVars->byte37 = 0;
	pVars->target = -1;
	pVars->word24 = 0;
	pVars->lastTarget = -1;
	pVars->byte2c = 0;
	pVars->half2e = 0;
	pVars->word30 = 0;
	pVars->word10 = 0;
	pVars->word14 = 0;
	pVars->byte3c = 0;
	pVars->byte3d = 0;
}

SHARED(UpdateMoby_4246__FP12MobyInstance, UpdateMoby_4246__FP12MobyInstance);
GAME_SECTION(func_003FB7B0) void *m9923GetInterface(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0) {
		*pSize = 8;
		return &D_221118;
	}
	return 0;
}

SAME_AS_BOOT(func_003FB7D0, InitForCheats);
SAME_AS_BOOT(func_003FB7D8, InitForCheats);
SHARED(func_003FB7E0, func_003FB7E0);
SHARED(func_003FBAE0, func_003FBAE0);
SHARED(func_003FBB10, func_003FBB10);
SHARED(func_003FBBE8, func_003FBBE8);
SHARED(func_003FBF18, func_003FBF18);
SHARED(func_003FC908, func_003FC908);
SHARED(func_003FCD78, func_003FCD78);
SHARED(func_003FCED0, func_003FCED0);
SAME_AS_BOOT(func_003FCEE0, M4249_FX_InitStrand);
SHARED(func_003FCF70, func_003FCF70);
SAME_AS_BOOT(func_003FCFC0, func_00448F90);
SHARED(func_003FCFC8, func_003FCFC8);
SHARED(func_003FD400, func_003FD400);
SHARED(func_003FD828, func_003FD828);
SHARED(func_003FDA08, func_003FDA08);
SAME_AS_BOOT(func_003FDC80, TransitionSpace_UpdateMobySpace);
SHARED(func_003FDCB0, func_003FDCB0);
SHARED(func_003FDF08, func_003FDF08);
SHARED(func_003FDF28, func_003FDF28);
SHARED(func_003FE2D0, func_003FE2D0);
SAME_AS_BOOT(func_003FEB60, func_00459750);
SHARED(func_003FEB68, func_003FEB68);
SHARED(func_003FEDA8, func_003FEDA8);
