// Level image mp, .text piece game/mobyfunc at 0x004f7200 (0x2930 bytes).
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
#include "game_vu0.h"

#include "mobyutil.h"
#include "mobyfunc.h"

void sound_KillByMoby(MobyInstance *pMoby, int all) __asm__("sound_KillByMoby");

SAME_AS_BOOT(CreateMoby, CreateMoby);
SAME_AS_BOOT(InitMobyInstance, InitMobyInstance);
SAME_AS_BOOT(DeleteMoby, DeleteMoby);
SAME_AS_BOOT(SetupMobyVars, SetupMobyVars);
SAME_AS_BOOT(MobyPlayDesiredSound, MobyPlayDesiredSound);
SAME_AS_BOOT(MobyMayaFrame, MobyMayaFrame);
SAME_AS_BOOT(SetMobyCollPill, SetMobyCollPill);
SAME_AS_BOOT(GetMobyBangleStats, GetMobyBangleStats);
SAME_AS_BOOT(GetMobyBangleVolume, GetMobyBangleVolume);
SAME_AS_BOOT(MobyCornExists, MobyCornExists);
SAME_AS_BOOT(GetMobyCornVerts, GetMobyCornVerts);
SAME_AS_BOOT(GetMobyShadowVolumes, GetMobyShadowVolumes);
SAME_AS_BOOT(GetMobyShadowVolumesAndJoints, GetMobyShadowVolumesAndJoints);
SAME_AS_BOOT(AttachManipulator, AttachManipulator);
SAME_AS_BOOT(DetachManipulator, DetachManipulator);
SAME_AS_BOOT(GetMobyJointMatrix, GetMobyJointMatrix);
SHARED(GetMobyJointMatrixMoby__FP12MobyInstanceiR4mtx4, GetMobyJointMatrixMoby__FP12MobyInstanceiR4mtx4);
SAME_AS_BOOT(GetMobyJointWorld, GetMobyJointWorld);
SHARED(GetMobyJointMoby__FP12MobyInstanceiR4vec4, GetMobyJointMoby__FP12MobyInstanceiR4vec4);
SAME_AS_BOOT(GetMobyJointLocs, GetMobyJointLocs);
SAME_AS_BOOT(func_004F8470, func_0044DD98);
SAME_AS_BOOT(DmaMobyTextures, DmaMobyTextures);
SAME_AS_BOOT(PatchMobyGifs, PatchMobyGifs);
struct Hero;
Hero *GB_GetHeroFromPlayerIndex(int playerIdx) __asm__("GB_GetHeroFromPlayerIndex");
void func_004FDC90(MobyInstance *pMoby, vec4 *pDir) __asm__("func_004FDC90");
float FastArcTan(float, float) __asm__("FastArcTan");
float FastSin(float) __asm__("FastSin");
float FastCos(float) __asm__("FastCos");
extern vec4f ShadowVec1 __asm__("D_249140");

/* Points the moby shadows away from the local hero's light direction (default: straight down). */
GAME_SECTION(UpdateMobyShadowVecs__Fv) void UpdateMobyShadowVecs(void)
{
	vec4 dir;
	MobyInstance *pHeroMoby;
	float rot;
	int *pHero;

	pHero = (int *)GB_GetHeroFromPlayerIndex(0);
	if (pHero != 0 && (pHeroMoby = *(MobyInstance **)((u8 *)pHero + 0x2ef0)) != 0) {
		func_004FDC90(pHeroMoby, &dir);
	} else {
		// (0, 0, -0.99f, 0) built in GPRs and joined with pextlw/pcpyld, kept as one asm block for retail's registers.
		s128 c, xy;
		int x, y, z, w;
		MMI_ASM("li %3, 0\n\tli %4, 0\n\tpextlw %5, %3, %4\n\tli %1, 0\n\tli %2, %6\n\tpextlw %0, %1, %2\n\tpcpyld %0, %0, %5"
			: "=&r"(c), "=&r"(w), "=&r"(z), "=&r"(y), "=&r"(x), "=&r"(xy) : "i"(0xbf7d70a4));
		s128 d = dir.v;
		dir.v = vecCopyXyzFree(d, c);
	}
	rot = FastArcTan(((vec4f *)&dir)->x, ((vec4f *)&dir)->y);
	ShadowVec1.x = FastCos(rot) * 0.14f;
	ShadowVec1.y = FastSin(rot) * 0.14f;
	ShadowVec1.z = -0.99f;
}

SAME_AS_BOOT(ProcessMobyShadows, ProcessMobyShadows);
SAME_AS_BOOT(ProcessMobyTeamTexs, ProcessMobyTeamTexs);
SAME_AS_BOOT(ProcessMobyAnimData, ProcessMobyAnimData);
SAME_AS_BOOT(InitMobyClassDists, InitMobyClassDists);
SAME_AS_BOOT(StashMobyClassDists, StashMobyClassDists);
SAME_AS_BOOT(RestoreMobyClassDists, RestoreMobyClassDists);
SAME_AS_BOOT(DrawMobysSetup, DrawMobysSetup);
SAME_AS_BOOT(DrawMobyList, DrawMobyList);
SAME_AS_BOOT(DrawMobysCleanup, DrawMobysCleanup);
SAME_AS_BOOT(DrawMobys, DrawMobys);
SAME_AS_BOOT(MobyGetInterface, MobyGetInterface);
SAME_AS_BOOT(MobyGetInterface___dupe2, MobyGetInterface___dupe2);
SHARED(func_004F8EF0, func_004F8EF0);
SHARED(func_004F8F40, func_004F8F40);
SHARED(func_004F9070, func_004F9070);
SHARED(func_004F9078, func_004F9078);
SAME_AS_BOOT(MobyDynamicGroup_RemoveMoby, MobyDynamicGroup_RemoveMoby);
SAME_AS_BOOT(func_004F9258, func_0046D588);
SAME_AS_BOOT(MobyDynamicGroup_IsDynamicGroup, MobyDynamicGroup_IsDynamicGroup);
SHARED(MobySpawnPool_Init__Fv, MobySpawnPool_Init__Fv);
SHARED(MobySpawnPool_Add__FP12MobyInstance, MobySpawnPool_Add__FP12MobyInstance);
SHARED(MobySpawnPool_Grab__Fi, MobySpawnPool_Grab__Fi);
SAME_AS_BOOT(CollSphereFail, InitForCheats);
SAME_AS_BOOT(CountMobyGridUsage, CountMobyGridUsage);
SAME_AS_BOOT(ValidateMobyGrids, ValidateMobyGrids);
GAME_SECTION(setVisibility_Default__FP12MobyInstancei) void setVisibility_Default(MobyInstance *pMoby, int visible)
{
	if (visible) {
		pMoby->modeBits &= ~0x41;
		pMoby->modeBits |= pMoby->pClass->mode_bits & 0x1000;
		pMoby->collData = (int *)pMoby->pClass->collision;
	} else {
		pMoby->collData = 0;
		pMoby->modeBits = (pMoby->modeBits | 0x41) & ~0x1000;
		sound_KillByMoby(pMoby, 1);
	}
}

SAME_AS_BOOT(Moby2dReset, Moby2dReset);
SAME_AS_BOOT(Moby2dSetWindow, Moby2dSetWindow);
SAME_AS_BOOT(Moby2dCreate, Moby2dCreate);
SAME_AS_BOOT(Moby2dDelete, Moby2dDelete);
SAME_AS_BOOT(Moby2dGetPtr, Moby2dGetPtr);
SAME_AS_BOOT(Moby2dDraw, Moby2dDraw);
SAME_AS_BOOT(SetMobyLightDefault, SetMobyLightDefault);
SHARED(func_004F9A30, func_004F9A30);
