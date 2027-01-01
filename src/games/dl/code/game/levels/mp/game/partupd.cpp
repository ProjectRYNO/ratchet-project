// Level image mp, .text piece game/partupd at 0x00529dc0 (0x14558 bytes).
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

struct Part;
Part *CreatePart(int type) __asm__("CreatePart");
Part *createPartAlt(int type) __asm__("func_00528370");
void partInitParams(Part *pPart, int a0, int a1, int a2, float x, int a3, int a4, float y, int a5,
	float z, int a6, int a7, int flag, int a9) __asm__("func_005377A8");
Part *partSpawn59(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, float x, float y,
	float z, u8 flag, int a9) __asm__("func_00537938") GAME_SAVE_GPR128;
Part *partSpawn59Alt(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, float x, float y,
	float z, u8 flag, int a9) __asm__("func_00537A30") GAME_SAVE_GPR128;

SAME_AS_BOOT(SpawnPart_002_Main, SpawnPart_002_Main);
SAME_AS_BOOT(SpawnPart_002, SpawnPart_002);
SAME_AS_BOOT(func_0052A020, SpawnPart_002);
SHARED(func_0052A0E0, func_0052A0E0);
SHARED(func_0052A350, func_0052A350);
SAME_AS_BOOT(SpawnPart_004, SpawnPart_004);
SHARED(func_0052A460, func_0052A460);
SHARED(func_0052A548, func_0052A548);
SHARED(func_0052A5F8, func_0052A5F8);
SHARED(func_0052ADF0, func_0052ADF0);
SHARED(func_0052AE88, func_0052AE88);
SHARED(func_0052AF68, func_0052AF68);
SHARED(func_0052B068, func_0052B068);
SHARED(func_0052B1A8, func_0052B1A8);
SAME_AS_BOOT(SpawnPart_011, SpawnPart_011);
SHARED(func_0052B5D0, func_0052B5D0);
SHARED(func_0052BC08, func_0052BC08);
SHARED(func_0052BF18, func_0052BF18);
SHARED(func_0052C0A0, func_0052C0A0);
SHARED(func_0052C1D0, func_0052C1D0);
SAME_AS_BOOT(SpawnPart_015, SpawnPart_015);
SHARED(func_0052C460, func_0052C460);
SHARED(func_0052C7C0, func_0052C7C0);
SHARED(func_0052C978, func_0052C978);
SAME_AS_BOOT(func_0052CC90, InitForCheats);
SHARED(func_0052CC98, func_0052CC98);
SHARED(func_0052CE08, func_0052CE08);
SHARED(func_0052CF18, func_0052CF18);
SHARED(func_0052CFA0, func_0052CFA0);
SAME_AS_BOOT(func_0052D2F8, SpawnPart_021);
SHARED(UpdatePart_021__FP12PartInstance, UpdatePart_021__FP12PartInstance);
SAME_AS_BOOT(SpawnPart_022, SpawnPart_022);
SAME_AS_BOOT(func_0052D7A0, SpawnPart_023);
SHARED(func_0052D968, func_0052D968);
SHARED(func_0052DC28, func_0052DC28);
SAME_AS_BOOT(SpawnPart_025, SpawnPart_025);
SHARED(func_0052DED0, func_0052DED0);
SHARED(func_0052E2E0, func_0052E2E0);
SHARED(func_0052E458, func_0052E458);
SAME_AS_BOOT(SpawnPart_028, SpawnPart_028);
SHARED(UpdatePart_028__FP12PartInstance, UpdatePart_028__FP12PartInstance);
SAME_AS_BOOT(func_0052E9E8, SpawnPart_029);
SHARED(func_0052EB80, func_0052EB80);
SHARED(func_0052ED08, func_0052ED08);
SHARED(func_0052F260, func_0052F260);
SHARED(func_0052F3E0, func_0052F3E0);
SHARED(func_0052F5C0, func_0052F5C0);
SAME_AS_BOOT(SpawnPart_034, SpawnPart_034);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/partupd", UpdatePart_034__FP12PartInstance);
SAME_AS_BOOT(SpawnPart_035, SpawnPart_035);
SHARED(func_0052FBF0, func_0052FBF0);
SHARED(func_0052FE50, func_0052FE50);
SHARED(func_00530018, func_00530018);
SHARED(func_00530188, func_00530188);
SHARED(func_00530280, func_00530280);
SHARED(func_00530390, func_00530390);
SHARED(func_00530558, func_00530558);
SHARED(func_00530E10, func_00530E10);
SHARED(func_00530E58, func_00530E58);
SHARED(func_00530FC8, func_00530FC8);
SHARED(func_005316A0, func_005316A0);
SAME_AS_BOOT(SpawnPart_044, SpawnPart_044);
SHARED(UpdatePart_044__FP12PartInstance, UpdatePart_044__FP12PartInstance);
SAME_AS_BOOT(SpawnPart_045, SpawnPart_045);
SHARED(UpdatePart_045__FP12PartInstance, UpdatePart_045__FP12PartInstance);
SAME_AS_BOOT(SpawnPart_046, SpawnPart_046);
SHARED(func_00531FC8, func_00531FC8);
SHARED(func_005320F8, func_005320F8);
SHARED(func_00532178, func_00532178);
SHARED(func_00532218, func_00532218);
SHARED(func_005322D8, func_005322D8);
SHARED(func_005323C0, func_005323C0);
SHARED(func_005324A0, func_005324A0);
SAME_AS_BOOT(func_00532558, SpawnPart_053);
SHARED(func_00532710, func_00532710);
SHARED(func_005329F0, func_005329F0);
SHARED(func_00532B38, func_00532B38);
SHARED(func_00532CF8, func_00532CF8);
SHARED(func_00532D90, func_00532D90);
SHARED(func_00532E68, func_00532E68);
SHARED(func_00533060, func_00533060);
SHARED(func_00533308, func_00533308);
SHARED(func_00533440, func_00533440);
SHARED(func_005334B8, func_005334B8);
SHARED(func_00533628, func_00533628);
SHARED(func_00533830, func_00533830);
SHARED(func_00533B10, func_00533B10);
SHARED(func_00533C10, func_00533C10);
SHARED(func_00533D00, func_00533D00);
SAME_AS_BOOT(func_00533D40, SpawnPart_064);
SHARED(func_00533E60, func_00533E60);
SHARED(func_00534100, func_00534100);
SHARED(func_00534370, func_00534370);
SHARED(func_005344F8, func_005344F8);
SHARED(func_00534588, func_00534588);
SHARED(func_005346F8, func_005346F8);
SHARED(func_00534B60, func_00534B60);
SHARED(func_00534CF0, func_00534CF0);
SHARED(func_00534FB0, func_00534FB0);
SHARED(func_00535010, func_00535010);
SHARED(func_005353E8, func_005353E8);
SHARED(func_00535430, func_00535430);
SAME_AS_BOOT(func_00535528, SpawnPart_074);
SHARED(func_005356E0, func_005356E0);
SHARED(func_005358D8, func_005358D8);
SHARED(func_00535A08, func_00535A08);
SHARED(func_00535A50, func_00535A50);
SHARED(func_00535B18, func_00535B18);
SHARED(func_00535F50, func_00535F50);
SHARED(func_005360A8, func_005360A8);
SHARED(func_00536240, func_00536240);
SHARED(func_00536430, func_00536430);
SHARED(func_005366E0, func_005366E0);
SHARED(func_00536850, func_00536850);
SHARED(func_00536F10, func_00536F10);
SHARED(func_00537088, func_00537088);
SAME_AS_BOOT(SpawnPart_085, SpawnPart_085);
SAME_AS_BOOT(UpdatePart_085, UpdatePart_085);
SHARED(func_00537490, func_00537490);
SHARED(func_00537608, func_00537608);
SAME_AS_BOOT(func_00537798, func_00480EB8);
SHARED(func_005377A8, func_005377A8);
GAME_SAVE_GPR128_PRIMER(partupd_SaveGpr128Primer);

// Creates a type 0x59 part and initialises it from the arguments. The empty asm use of z gives it
// one more reference, so the allocator ranks it first as retail does (z in $f20, x $f21, y $f22).
GAME_SECTION(func_00537938) Part *partSpawn59(int a0, int a1, int a2, int a3, int a4, int a5, int a6,
	int a7, float x, float y, float z, u8 flag, int a9)
{
	Part *pPart = CreatePart(0x59);
	__asm__("" : : "f"(z));
	if (pPart)
		partInitParams(pPart, a0, a1, a2, x, a3, a4, y, a5, z, a6, a7, flag, a9);
	return pPart;
}

// Same as partSpawn59, but creates the part through func_00528370.
GAME_SECTION(func_00537A30) Part *partSpawn59Alt(int a0, int a1, int a2, int a3, int a4, int a5, int a6,
	int a7, float x, float y, float z, u8 flag, int a9)
{
	Part *pPart = createPartAlt(0x59);
	__asm__("" : : "f"(z));
	if (pPart)
		partInitParams(pPart, a0, a1, a2, x, a3, a4, y, a5, z, a6, a7, flag, a9);
	return pPart;
}
SAME_AS_BOOT(UpdatePart_089, UpdatePart_089);
SHARED(SpawnPart_090__FR4vec4T0if, SpawnPart_090__FR4vec4T0if);
SHARED(UpdatePart_090__FP12PartInstance, UpdatePart_090__FP12PartInstance);
SAME_AS_BOOT(SpawnPart_091__FR4vec4T0iifiifiii, SpawnPart_091);
SHARED(UpdatePart_091__FP12PartInstance, UpdatePart_091__FP12PartInstance);
SAME_AS_BOOT(func_00538738, SpawnPart_092);
SHARED(func_00538968, func_00538968);
SHARED(func_00538C50, func_00538C50);
SHARED(func_00538D18, func_00538D18);
SHARED(func_00538E78, func_00538E78);
SHARED(func_00539000, func_00539000);
SAME_AS_BOOT(SpawnPart_097_Main, SpawnPart_097_Main);
SAME_AS_BOOT(SpawnPart_097, SpawnPart_097);
SAME_AS_BOOT(SpawnPart_097_Priority__FR4vec4T0iiiiifffi, SpawnPart_097);
SAME_AS_BOOT(UpdatePart_097, UpdatePart_097);
SHARED(func_00539588, func_00539588);
SAME_AS_BOOT(func_00539668, SpawnPart_099);
SHARED(func_005397B8, func_005397B8);
SHARED(func_005399D8, func_005399D8);
SHARED(func_00539AD8, func_00539AD8);
SAME_AS_BOOT(func_00539BE0, SpawnPart_102);
SHARED(func_00539D58, func_00539D58);
SHARED(func_00539FA0, func_00539FA0);
SHARED(func_00539FE0, func_00539FE0);
SHARED(func_0053A1B0, func_0053A1B0);
SHARED(func_0053A2A0, func_0053A2A0);
SHARED(func_0053A460, func_0053A460);
SHARED(func_0053A6F8, func_0053A6F8);
SHARED(func_0053AA18, func_0053AA18);
SHARED(func_0053AB70, func_0053AB70);
SAME_AS_BOOT(func_0053ACA8, SpawnPart_111);
SHARED(func_0053ADD0, func_0053ADD0);
SHARED(func_0053AF48, func_0053AF48);
SAME_AS_BOOT(func_0053B0D8, InitForCheats);
SHARED(func_0053B0E0, func_0053B0E0);
SHARED(func_0053B688, func_0053B688);
SHARED(func_0053BBB8, func_0053BBB8);
SHARED(func_0053BD88, func_0053BD88);
SHARED(func_0053BF50, func_0053BF50);
SHARED(func_0053BFC0, func_0053BFC0);
SHARED(func_0053C208, func_0053C208);
SHARED(func_0053C3D0, func_0053C3D0);
SHARED(func_0053C610, func_0053C610);
SAME_AS_BOOT(func_0053C670, SpawnPart_121);
SHARED(func_0053C7D0, func_0053C7D0);
SHARED(func_0053C9A0, func_0053C9A0);
SHARED(func_0053CB40, func_0053CB40);
SHARED(func_0053CD50, func_0053CD50);
SHARED(func_0053CEC8, func_0053CEC8);
SHARED(func_0053D3B0, func_0053D3B0);
SAME_AS_BOOT(SpawnPart_126, SpawnPart_126);
SHARED(UpdatePart_126__FP12PartInstance, UpdatePart_126__FP12PartInstance);
SAME_AS_BOOT(SpawnPart_127, SpawnPart_127);
SAME_AS_BOOT(UpdatePart_127, UpdatePart_127);
SAME_AS_BOOT(func_0053DCD0, SpawnPart_128);
SHARED(func_0053DE68, func_0053DE68);
JUNK_ASM(func_0053E210,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xa0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n");
SHARED(func_0053E228, func_0053E228);
SHARED(func_0053E308, func_0053E308);
