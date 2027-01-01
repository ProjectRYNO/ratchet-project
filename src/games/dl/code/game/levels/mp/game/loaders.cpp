// Level image mp, .text piece game/loaders at 0x004e6900 (0x9940 bytes).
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

void FastMemSet(void *, int, int) __asm__("FastMemSet");
void FastMemCopy(void *, const void *, int) __asm__("FastMemCopy");

/* Three tables of 0x80-byte records loaded from the level data: count, then base. */
extern int D_00222824 __asm__("D_00222824");
extern u8 *D_00222820 __asm__("D_00222820");
extern int D_00222838 __asm__("D_00222838");
extern u8 *D_00222834 __asm__("D_00222834");
extern int D_00222840 __asm__("D_00222840");
extern u8 *D_0022283C __asm__("D_0022283C");

SAME_AS_BOOT(IsSceneLevel, GetCurrentFrameRate);
SHARED(ParseHeightmap__FPi, ParseHeightmap__FPi);
SAME_AS_BOOT(func_004E6960, func_00461438);
SAME_AS_BOOT(SwizzleTextureInPlace, SwizzleTextureInPlace);
SAME_AS_BOOT(ParseParticleTexs, ParseParticleTexs);
SAME_AS_BOOT(ParseEffectTexs, ParseEffectTexs);
SAME_AS_BOOT(ParseSky, ParseSky);
SAME_AS_BOOT(LoadArmor, LoadArmor);
SAME_AS_BOOT(RemapArmor, RemapArmor);
SAME_AS_BOOT(SwitchArmor, SwitchArmor);
SAME_AS_BOOT(SwitchArmor2, SwitchArmor2);
SAME_AS_BOOT(SwitchMobyToCoOpArmor, SwitchMobyToCoOpArmor);
SAME_AS_BOOT(AttachPaintJobTextures, AttachPaintJobTextures);
SAME_AS_BOOT(LoadBotTextures, LoadBotTextures);
SAME_AS_BOOT(LoadLandStalkerTextures, LoadLandStalkerTextures);
SAME_AS_BOOT(LoadDropshipTextures, LoadDropshipTextures);
SAME_AS_BOOT(LoadHudBanks, LoadHudBanks);
SAME_AS_BOOT(LoadCompressedHudBank, LoadCompressedHudBank);
SAME_AS_BOOT(SetUpVisGif, SetUpVisGif);
SAME_AS_BOOT(SetUpVisGifViewer, SetUpVisGifViewer);
SAME_AS_BOOT(ParsePermGsRam, ParsePermGsRam);
SAME_AS_BOOT(ParseMobyGifs, ParseMobyGifs);
SAME_AS_BOOT(ParseMobyClass, ParseMobyClass);
SAME_AS_BOOT(ParseMoby, ParseMoby);
SHARED(ParseTie__FPcPsT0i, ParseTie__FPcPsT0i);
SHARED(ParseShrub__FPcPsT0T1i, ParseShrub__FPcPsT0T1i);
SAME_AS_BOOT(ParseTfrag, ParseTfrag);
SHARED(ParseColl__FPc, ParseColl__FPc);
SHARED(PrintMobyMemory__FPiiT0, PrintMobyMemory__FPiiT0);
SAME_AS_BOOT(PrintTieMemory__FPii, InitForCheats);
SAME_AS_BOOT(LoadFrontData, LoadFrontData);
SHARED(SetChunkTfragOcclusion__Fv, SetChunkTfragOcclusion__Fv);
SHARED(ChunkSideOfPlane__FR4vec4, ChunkSideOfPlane__FR4vec4);
SHARED(ActivateChunkObjects__Fi, ActivateChunkObjects__Fi);
SHARED(LoadLevelChunk__Fii, LoadLevelChunk__Fii);
SAME_AS_BOOT(LoadLevelData, LoadLevelData);
SHARED(func_004EA110, func_004EA110);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/loaders", func_004EA128);
SAME_AS_BOOT(LoadNpcMobys, LoadNpcMobys);
SAME_AS_BOOT(ParseNpcMobys, ParseNpcMobys);
SAME_AS_BOOT(UnloadNpcMobys, UnloadNpcMobys);
SAME_AS_BOOT(LoadNpcSubtitles, LoadNpcSubtitles);
SAME_AS_BOOT(PreLoadNpcChunk, PreLoadNpcChunk);
SAME_AS_BOOT(ParseNpcChunk, ParseNpcChunk);
SAME_AS_BOOT(ParseSpaceSceneChunk, ParseSpaceSceneChunk);
SHARED(func_004EBD98, func_004EBD98);
SAME_AS_BOOT(PushMobyStack, PushMobyStack);
SAME_AS_BOOT(PopMobyStack, PopMobyStack);
SAME_AS_BOOT(QueuePifLoad, QueuePifLoad);
SAME_AS_BOOT(ResetLevelData, ResetLevelData);
SHARED(func_004EC820, func_004EC820);
SHARED(func_004ECBB0, func_004ECBB0);
SHARED(func_004ECC80, func_004ECC80);
SHARED(func_004ECD98, func_004ECD98);
SHARED(func_004ECE98, func_004ECE98);
SHARED(func_004ECEA0, func_004ECEA0);
SHARED(func_004ECF70, func_004ECF70);
SHARED(func_004ED2A8, func_004ED2A8);
SHARED(func_004ED3F0, func_004ED3F0);
SHARED(func_004ED4C8, func_004ED4C8);
SHARED(func_004ED5B0, func_004ED5B0);
SHARED(func_004ED6A0, func_004ED6A0);
SHARED(func_004ED708, func_004ED708);
SHARED(func_004ED760, func_004ED760);
SHARED(func_004ED8C8, func_004ED8C8);
SHARED(func_004ED9A0, func_004ED9A0);
SHARED(func_004EDA68, func_004EDA68);
SHARED(func_004EDBB8, func_004EDBB8);
GAME_SECTION(func_004EDC98) void loadRecordTableA(u8 *pData, int *pAlloc)
{
	int count;
	int i;

	count = *(int *)pData;
	D_00222824 = count;
	D_00222820 = (u8 *)*pAlloc;
	*pAlloc = (*pAlloc + count * 0x80 + 0x3f) & 0xffffffc0;
	pData += 0x10;
	if (D_00222824 != 0) {
		FastMemSet(D_00222820, 0, D_00222824 * 0x80);
	}
	for (i = 0; i < D_00222824; i++) {
		FastMemCopy(D_00222820 + i * 0x80, pData, 0x80);
		pData += 0x80;
	}
}

GAME_SECTION(func_004EDD60) void loadRecordTableB(u8 *pData, int *pAlloc)
{
	int count;
	int i;

	count = *(int *)pData;
	D_00222838 = count;
	D_00222834 = (u8 *)*pAlloc;
	*pAlloc = (*pAlloc + count * 0x80 + 0x3f) & 0xffffffc0;
	pData += 0x10;
	if (D_00222838 != 0) {
		FastMemSet(D_00222834, 0, D_00222838 * 0x80);
	}
	for (i = 0; i < D_00222838; i++) {
		FastMemCopy(D_00222834 + i * 0x80, pData, 0x80);
		pData += 0x80;
	}
}

GAME_SECTION(func_004EDE28) void loadRecordTableC(u8 *pData, int *pAlloc)
{
	int count;
	int i;

	count = *(int *)pData;
	D_00222840 = count;
	D_0022283C = (u8 *)*pAlloc;
	*pAlloc = (*pAlloc + count * 0x80 + 0x3f) & 0xffffffc0;
	pData += 0x10;
	if (D_00222840 != 0) {
		FastMemSet(D_0022283C, 0, D_00222840 * 0x80);
	}
	for (i = 0; i < D_00222840; i++) {
		FastMemCopy(D_0022283C + i * 0x80, pData, 0x80);
		pData += 0x80;
	}
}

SAME_AS_BOOT(func_004EDEF0, InitForCheats);
SHARED(func_004EDEF8, func_004EDEF8);
SHARED(func_004EDF60, func_004EDF60);
SHARED(func_004EDFC8, func_004EDFC8);
SHARED(func_004EE210, func_004EE210);
SHARED(func_004EE238, func_004EE238);
SHARED(func_004EE560, func_004EE560);
SHARED(func_004EE8F8, func_004EE8F8);
SHARED(func_004EFED8, func_004EFED8);
SHARED(func_004F0068, func_004F0068);
SHARED(func_004F01F8, func_004F01F8);
SAME_AS_BOOT(func_004F0238, InitForCheats);
