// Level image mp, .text piece game/update/moby9479 at 0x00451078 (0x4e948 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"
#include "levels/include/update/moby9479.h"

/* $gp data of the image (GAME_GP_DATA becomes a reference to the retail bytes). */
u32 D_221CA8[1] __asm__("D_221CA8") GAME_GP_DATA = {0};
u32 D_221CD0[3] __asm__("D_221CD0") GAME_GP_DATA = {0};
u32 D_221CE0[2] __asm__("D_221CE0") GAME_GP_DATA = {0};
u32 D_221CE8[2] __asm__("D_221CE8") GAME_GP_DATA = {0};
u32 D_221D30[1] __asm__("D_221D30") GAME_GP_DATA = {0};
u32 D_221E00[3] __asm__("D_221E00") GAME_GP_DATA = {0};
u32 D_222008[3] __asm__("D_222008") GAME_GP_DATA = {0};
u32 D_222190[1] __asm__("D_222190") GAME_GP_DATA = {0};
u32 D_222250[1] __asm__("D_222250") GAME_GP_DATA = {0};
MobyInstance *D_00222248 __asm__("D_00222248") GAME_GP_DATA = 0;
s32 D_0022224C __asm__("D_0022224C") GAME_GP_DATA = 0;
vec4 *D_002220E0 __asm__("D_002220E0") GAME_GP_DATA = 0;
vec4 *D_00222100 __asm__("D_00222100") GAME_GP_DATA = 0;

SAME_AS_BOOT(SpawnMoby_9479s, SpawnMoby_9479s);
SHARED(UpdateMoby_9479__FP12MobyInstance, UpdateMoby_9479__FP12MobyInstance);
SHARED(func_00451818, func_00451818);
SHARED(func_004518F8, func_004518F8);
SHARED(func_004519A8, func_004519A8);
SHARED(func_00451A08, func_00451A08);
SHARED(func_00451CE0, func_00451CE0);
SHARED(func_00452040, func_00452040);
SHARED(func_00452100, func_00452100);
SHARED(func_004521C0, func_004521C0);
SHARED(func_00452240, func_00452240);
SHARED(func_004524E8, func_004524E8);
SHARED(func_00452560, func_00452560);
SHARED(func_004525B0, func_004525B0);
SHARED(func_00453698, func_00453698);
SHARED(func_004536D0, func_004536D0);
GAME_SECTION(func_00453740) void *m9479GetLink(MobyInstance *pMoby)
{
	return *(void **)((u8 *)pMoby->pVar + 0x2d0);
}
SHARED(func_00453750, func_00453750);
SHARED(func_004538C8, func_004538C8);
SHARED(func_004538D8, func_004538D8);
SHARED(func_00453DF8, func_00453DF8);
SHARED(func_00453E48, func_00453E48);
SHARED(func_00454530, func_00454530);
SHARED(func_004546F8, func_004546F8);
SHARED(func_00454B28, func_00454B28);
SHARED(func_00455538, func_00455538);
SHARED(func_004562C0, func_004562C0);
SHARED(func_00456300, func_00456300);
SHARED(func_00458558, func_00458558);
SHARED(func_004588C0, func_004588C0);
SHARED(func_004589B0, func_004589B0);
SHARED(func_00458AA8, func_00458AA8);
SHARED(func_00458EC8, func_00458EC8);
SHARED(func_004590B8, func_004590B8);
SHARED(func_00459398, func_00459398);
SHARED(func_004599A8, func_004599A8);
SHARED(func_00459BB0, func_00459BB0);
SHARED(func_00459BE8, func_00459BE8);
GAME_SECTION(func_0045A6D0) s32 m9479LinkHasLink(MobyInstance *pMoby)
{
	u8 *pLink = *(u8 **)((u8 *)pMoby->pVar + 0x2d0);
	return *(s32 *)(pLink + 0x2b8) != 0;
}
SHARED(func_0045A6E8, func_0045A6E8);
SHARED(func_0045B088, func_0045B088);
GAME_SECTION(func_0045B190) float m9479GetAimZ(MobyInstance *pMoby)
{
	register float offset __asm__("$f0");
	__asm__ volatile("li.s %0, %1" : "=f"(offset) : "F"(0.5f));
	return ((float *)&pMoby->pos)[2] - offset;
}
GAME_SECTION(func_0045B1A8) s32 m9479IsFlag2d5Clear(MobyInstance *pMoby)
{
	return *((u8 *)pMoby->pVar + 0x2d5) == 0;
}
GAME_SECTION(func_0045B1B8) s32 m9479IsFlag335Clear(MobyInstance *pMoby)
{
	return *((u8 *)pMoby->pVar + 0x335) == 0;
}
GAME_SECTION(func_0045B1C8) void m9479SetFlag2d4(MobyInstance *pMoby, u8 value)
{
	*((u8 *)pMoby->pVar + 0x2d4) = value;
}
GAME_SECTION(func_0045B1D8) s32 m9479IsLinkedAndFlag335(MobyInstance *pMoby)
{
	u8 *pVar = (u8 *)pMoby->pVar;
	u8 *pLink = *(u8 **)(pVar + 0x2d0);
	if (!*(s32 *)(pLink + 0x2b8) && !*(s32 *)(pLink + 0x2bc)) return 0;
	return pVar[0x335] != 0;
}
SHARED(func_0045B208, func_0045B208);
GAME_SECTION(func_0045B4D0) void m9479EndFreezeA(MobyInstance *pMoby)
{
	sound_CorePlay(0xe, 0, 0);
	sound_Update();
	sound_Update();
	Freeze_KillMessage();
}
SHARED(func_0045B510, func_0045B510);
SHARED(func_0045BCB8, func_0045BCB8);
SHARED(func_0045C100, func_0045C100);
GAME_SECTION(func_0045C4A8) s32 m9479IsFlag312Set(MobyInstance *pMoby)
{
	return *((u8 *)pMoby->pVar + 0x312) != 0;
}
SHARED(func_0045C4B8, func_0045C4B8);
SHARED(func_0045C4C8, func_0045C4C8);
SHARED(func_0045C5A8, func_0045C5A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9479", func_0045C7F8);
SHARED(func_0045C988, func_0045C988);
SHARED(func_0045CC60, func_0045CC60);
SHARED(func_0045D578, func_0045D578);
SHARED(func_0045D598, func_0045D598);
SHARED(func_0045D758, func_0045D758);
GAME_SECTION(func_0045D788) void m9479SetWord54(MobyInstance *pMoby, s32 value)
{
	*(s32 *)((u8 *)pMoby->pVar + 0x54) = value;
}
GAME_SECTION(func_0045D798) void m9479SetHalf48(MobyInstance *pMoby, s16 value)
{
	*(s16 *)((u8 *)pMoby->pVar + 0x48) = value;
}
GAME_SECTION(func_0045D7A8) void m9479SetWord28(MobyInstance *pMoby, s32 value)
{
	*(s32 *)((u8 *)pMoby->pVar + 0x28) = value;
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9479", func_0045D7B8);
SHARED(func_0045DE88, func_0045DE88);
SHARED(func_0045E4D0, func_0045E4D0);
SHARED(func_0045E858, func_0045E858);
SHARED(func_0045EAF8, func_0045EAF8);
SHARED(func_0045ED38, func_0045ED38);
SHARED(func_0045EF28, func_0045EF28);
SHARED(func_0045F118, func_0045F118);
SHARED(func_0045F400, func_0045F400);
SHARED(func_0045F570, func_0045F570);
SHARED(func_0045F8A0, func_0045F8A0);
/* Retail starts this slot with eight words of leftover epilogue; nothing calls the function. */
JUNK_ASM(func_0045FEC8,
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x160\n"
	"\tnop\n");
GAME_SECTION(func_0045FEC8) void *m9479GetInterfaceJ(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	switch (id) {
	case 0:
		*pSize = 4;
		return D_221CA8;
	case 6:
		*pSize = 0xd0;
		return D_386BF0;
	}
	return 0;
}
/* Retail starts this slot with two words of leftover epilogue; nothing calls the function. */
JUNK_ASM(func_00497470,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");
GAME_SECTION(func_0045FF20) void m9479SetVisible(MobyInstance *pMoby, s32 visible)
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
GAME_SECTION(func_0045FF88) void m9479EndFreezeB(MobyInstance *pMoby)
{
	sound_CorePlay(0xe, 0, 0);
	sound_Update();
	sound_Update();
	Freeze_KillMessage();
}
SHARED(func_0045FFC8, func_0045FFC8);
SHARED(func_00460850, func_00460850);
SHARED(func_00460C20, func_00460C20);
GAME_SECTION(func_00460CA8) s32 m9479OtherOwnerHasLink(MobyInstance *pMoby, void *pOtherVar)
{
	u8 *pOwner = *(u8 **)((u8 *)pOtherVar + 0x170);
	return *(s32 *)(pOwner + 0x2b8) != 0;
}
SHARED(func_00460CB8, func_00460CB8);
SHARED(func_00460DA8, func_00460DA8);
SHARED(func_00460F70, func_00460F70);
SHARED(func_00460FE0, func_00460FE0);
SHARED(func_004612C0, func_004612C0);
SHARED(func_00461818, func_00461818);
SHARED(func_00461898, func_00461898);
GAME_SECTION(func_00461940) s32 m9479IsPickupKindA(s32 kind)
{
	switch (kind) {
	case 5:
	case 6:
	case 8:
	case 12:
		return 1;
	}
	return 0;
}
SHARED(func_00461990, func_00461990);
SHARED(func_004619D0, func_004619D0);
SHARED(func_00461A08, func_00461A08);
SAME_AS_BOOT(func_00461A30, func_00438D30);
SHARED(func_00461A38, func_00461A38);
SHARED(func_00461B98, func_00461B98);
SHARED(func_004627A8, func_004627A8);
SHARED(func_00462D18, func_00462D18);
SHARED(func_004630C8, func_004630C8);
SHARED(func_00463490, func_00463490);
SHARED(func_00463668, func_00463668);
SHARED(func_004638F0, func_004638F0);
SHARED(func_00463C68, func_00463C68);
SHARED(func_00463ED0, func_00463ED0);
SHARED(func_00463F50, func_00463F50);
SHARED(func_00464028, func_00464028);
SHARED(func_00464178, func_00464178);
SAME_AS_BOOT(func_00464300, InitForCheats);
SHARED(func_00464308, func_00464308);
SHARED(func_00464938, func_00464938);
SHARED(func_00464AB0, func_00464AB0);
GAME_SECTION(func_00465040) void *m9479GetOwner(MobyInstance *pMoby)
{
	return *(void **)((u8 *)pMoby->pVar + 0x170);
}
SHARED(func_00465050, func_00465050);
SHARED(func_00465250, func_00465250);
SHARED(func_00465630, func_00465630);
SHARED(func_004657D0, func_004657D0);
SHARED(func_00465AE8, func_00465AE8);
SHARED(func_00465E50, func_00465E50);
SHARED(func_00466108, func_00466108);
SHARED(func_004662D0, func_004662D0);
SHARED(func_00466388, func_00466388);
SHARED(func_00466B98, func_00466B98);
SHARED(func_00466F30, func_00466F30);
SHARED(func_00467200, func_00467200);
SHARED(func_00467288, func_00467288);
GAME_SECTION(func_00467298) s32 m9479IsFlag20eClear(MobyInstance *pMoby)
{
	return *((u8 *)pMoby->pVar + 0x20e) == 0;
}
SHARED(func_004672A8, func_004672A8);
GAME_SECTION(func_004672D0) void m9479SetFlag20f(MobyInstance *pMoby, u8 value)
{
	*((u8 *)pMoby->pVar + 0x20f) = value;
}
SHARED(func_004672E0, func_004672E0);
SHARED(func_00467308, func_00467308);
SHARED(func_00467398, func_00467398);
SHARED(func_004677F0, func_004677F0);
GAME_SECTION(func_00467F58) void *m9479GetInterfaceE(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0x13) {
		*pSize = 0xc;
		return D_221CD0;
	}
	return 0;
}
SHARED(func_00467F78, func_00467F78);
SHARED(func_004682B0, func_004682B0);
SHARED(func_00468330, func_00468330);
SHARED(func_004685F8, func_004685F8);
SHARED(func_00468940, func_00468940);
SHARED(func_00468978, func_00468978);
GAME_SECTION(func_004689B0) s32 m9479IsState16One(MobyInstance *pMoby)
{
	return *((u8 *)pMoby->pVar + 0x16) == 1;
}
GAME_SECTION(func_004689C8) void *m9479GetInterfaceF(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0x14) {
		*pSize = 8;
		return D_221CE0;
	}
	return 0;
}
SHARED(func_004689E8, func_004689E8);
SHARED(func_00468A20, func_00468A20);
SHARED(func_00468AC8, func_00468AC8);
SHARED(func_00468AF0, func_00468AF0);
SHARED(func_00468C00, func_00468C00);
GAME_SECTION(func_00468C50) void *m9479GetInterfaceA(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0) {
		*pSize = 8;
		return D_221CE8;
	}
	return 0;
}
SHARED(func_00468C70, func_00468C70);
SHARED(func_00468E38, func_00468E38);
SHARED(func_00468E58, func_00468E58);
SHARED(func_004693D8, func_004693D8);
SHARED(func_00469830, func_00469830);
GAME_SECTION(func_00469888) void *m9479GetInterfaceB(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0) {
		*pSize = 4;
		return D_221D30;
	}
	return 0;
}
SHARED(func_004698A8, func_004698A8);
SHARED(func_00469950, func_00469950);
SHARED(func_004699F8, func_004699F8);
SHARED(func_0046A140, func_0046A140);
SHARED(func_0046A218, func_0046A218);
SHARED(func_0046A2F0, func_0046A2F0);
SHARED(func_0046A4B8, func_0046A4B8);
SHARED(func_0046A598, func_0046A598);
SHARED(func_0046A640, func_0046A640);
SHARED(func_0046A660, func_0046A660);
SHARED(func_0046A7C0, func_0046A7C0);
SHARED(func_0046A9E8, func_0046A9E8);
SHARED(func_0046ABE8, func_0046ABE8);
SHARED(func_0046AF30, func_0046AF30);
SHARED(func_0046AF58, func_0046AF58);
SHARED(func_0046AF80, func_0046AF80);
SHARED(func_0046AFA8, func_0046AFA8);
SHARED(func_0046B190, func_0046B190);
SAME_AS_BOOT(func_0046B258, GetLastFreezeDialogType);
SAME_AS_BOOT(func_0046B260, FontGetClampScale);
SAME_AS_BOOT(func_0046B268, FontGetClampScale);
SAME_AS_BOOT(func_0046B270, FontGetClampScale);
SHARED(func_0046B278, func_0046B278);
SHARED(func_0046B2A0, func_0046B2A0);
SHARED(func_0046B5D0, func_0046B5D0);
SHARED(func_0046B780, func_0046B780);
SHARED(func_0046BF38, func_0046BF38);
SHARED(func_0046C020, func_0046C020);
SHARED(func_0046C080, func_0046C080);
SHARED(func_0046C338, func_0046C338);
SHARED(func_0046C7F8, func_0046C7F8);
SHARED(func_0046C9E0, func_0046C9E0);
SHARED(func_0046CB30, func_0046CB30);
SHARED(func_0046CBF8, func_0046CBF8);
GAME_SECTION(func_0046D478) void *m9479GetInterfaceG(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0x13) {
		*pSize = 0xc;
		return D_221E00;
	}
	return 0;
}
GAME_SECTION(func_0046D498) void m9479UpdateDoor(MobyInstance *pMoby)
{
	u8 *pVar;
	if (!pMoby->state) m9479InitManipulators(pMoby);
	pVar = (u8 *)pMoby->pVar;
	switch (pMoby->state) {
	case 1:
		if (!pVar[0x88]) MB_setState(pMoby, 2, -1);
		break;
	case 2:
		if (pVar[0x88] == 1) {
			MB_setState(pMoby, 4, -1);
			break;
		}
		*(float *)(pVar + 0x80) += 0.01f;
		if (*(float *)(pVar + 0x80) >= 1.0f) {
			*(float *)(pVar + 0x80) = 1.0f;
			MB_setState(pMoby, 3, -1);
		}
		func_0046D6A8(pMoby);
		break;
	case 3:
		if (pVar[0x88] == 1) MB_setState(pMoby, 4, -1);
		break;
	case 4:
		if (!pVar[0x88]) {
			MB_setState(pMoby, 2, -1);
			break;
		}
		*(float *)(pVar + 0x80) -= 0.01f;
		if (*(float *)(pVar + 0x80) <= 0.0f) {
			*(float *)(pVar + 0x80) = 0.0f;
			MB_setState(pMoby, 1, -1);
		}
		func_0046D6A8(pMoby);
		break;
	}
	m9479UpdateDoorSound(pMoby);
}
GAME_SECTION(func_0046D610) void m9479InitManipulators(MobyInstance *pMoby)
{
	u8 *pVar = (u8 *)pMoby->pVar;
	*(s32 *)(pVar + 0x80) = 0;
	pVar[0x88] = 1;
	FastMemSet(pVar, 0, 0x40);
	AttachManipulator(pMoby, 0, (Manipulator *)pVar);
	FastMemSet(pVar + 0x40, 0, 0x40);
	AttachManipulator(pMoby, 1, (Manipulator *)(pVar + 0x40));
	MB_setState(pMoby, 1, -1);
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9479", func_0046D6A8);
GAME_SECTION(func_0046D868) void m9479UpdateDoorSound(MobyInstance *pMoby)
{
	u8 *pVar = (u8 *)pMoby->pVar;
	if (*(s32 *)(pVar + 0x84) != -1 && !IsMobyPlayingSound(pMoby, *(s16 *)(pVar + 0x84))) *(s32 *)(pVar + 0x84) = -1;
	if (pMoby->state == 2 || pMoby->state == 4) {
		if (*(s32 *)(pVar + 0x84) != -1) return;
		if (Camera_IsInCutsceneAny() || gameMode == 1) {
			*(s32 *)(pVar + 0x84) = sound_MobyPlay(0, 0x114, pMoby);
		} else {
			*(s32 *)(pVar + 0x84) = sound_MobyPlay(0, 4, pMoby);
		}
	} else if (*(s32 *)(pVar + 0x84) != -1) {
		sound_Kill(*(s32 *)(pVar + 0x84));
		*(s32 *)(pVar + 0x84) = -1;
	}
}
GAME_SECTION(func_0046D948) void m9479ClearActive88(MobyInstance *pMoby)
{
	*((u8 *)pMoby->pVar + 0x88) = 0;
}
GAME_SECTION(func_0046D958) void m9479SetActive88(MobyInstance *pMoby)
{
	*((u8 *)pMoby->pVar + 0x88) = 1;
}
GAME_SECTION(func_0046D968) s32 m9479IsActive88(MobyInstance *pMoby)
{
	return *((u8 *)pMoby->pVar + 0x88) == 1;
}
SHARED(func_0046D980, func_0046D980);
GAME_SECTION(func_0046DC00) void m9479SetHalf40(MobyInstance *pMoby, s16 value)
{
	*(s16 *)((u8 *)pMoby->pVar + 0x40) = value;
}
SHARED(func_0046DC10, func_0046DC10);
SHARED(func_0046E220, func_0046E220);
SHARED(func_0046E820, func_0046E820);
GAME_SECTION(func_0046ECC0) void *m9479GetInterfaceI(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 6) {
		*pSize = 0xd0;
		return D_386F20;
	}
	return 0;
}
GAME_SECTION(func_0046ECE8) void *m9479GetOwnerB(MobyInstance *pMoby)
{
	return *(void **)((u8 *)pMoby->pVar + 0x170);
}
SHARED(func_0046ECF8, func_0046ECF8);
SHARED(func_0046ED20, func_0046ED20);
SHARED(func_0046EF80, func_0046EF80);
SHARED(func_0046F340, func_0046F340);
SHARED(func_0046F950, func_0046F950);
GAME_SECTION(func_0046F998) float m9479GetAimZLow(MobyInstance *pMoby)
{
	register float offset __asm__("$f0");
	__asm__ volatile("li.s %0, %1" : "=f"(offset) : "F"(2.0f));
	return ((float *)&pMoby->pos)[2] - offset;
}
SHARED(func_0046F9B0, func_0046F9B0);
GAME_SECTION(func_0046F9F0) u8 m9479GetFlag1f2(MobyInstance *pMoby)
{
	return *((u8 *)pMoby->pVar + 0x1f2);
}
GAME_SECTION(func_0046FA00) void m9479SetFlag1d4(MobyInstance *pMoby, u8 value)
{
	*((u8 *)pMoby->pVar + 0x1d4) = value;
}
GAME_SECTION(func_0046FA10) float m9479GetFloat174(MobyInstance *pMoby)
{
	return *(float *)((u8 *)pMoby->pVar + 0x174);
}
GAME_SECTION(func_0046FA20) s32 m9479IsOwnedAndFlag1dd(MobyInstance *pMoby)
{
	u8 *pVar = (u8 *)pMoby->pVar;
	u8 *pOwner = *(u8 **)(pVar + 0x170);
	if (!*(s32 *)(pOwner + 0x2b8) && !*(s32 *)(pOwner + 0x2bc)) return 0;
	return pVar[0x1dd] != 0;
}
SHARED(func_0046FA50, func_0046FA50);
SHARED(func_0046FC40, func_0046FC40);
SHARED(func_004700B0, func_004700B0);
SHARED(func_00470850, func_00470850);
SHARED(func_00470A90, func_00470A90);
SHARED(func_00471510, func_00471510);
SHARED(func_00471B18, func_00471B18);
SHARED(func_00471B48, func_00471B48);
SHARED(func_00471DB8, func_00471DB8);
SHARED(func_00472068, func_00472068);
SHARED(func_00472230, func_00472230);
SHARED(func_00472550, func_00472550);
SHARED(func_004725E8, func_004725E8);
SHARED(func_00472CD0, func_00472CD0);
SHARED(func_00472E38, func_00472E38);
SHARED(func_00472F10, func_00472F10);
SHARED(func_00472F58, func_00472F58);
SHARED(func_00473218, func_00473218);
SHARED(func_004734A0, func_004734A0);
GAME_SECTION(func_004738E0) s32 m9479OwnerHasLink(MobyInstance *pMoby)
{
	u8 *pOwner = *(u8 **)((u8 *)pMoby->pVar + 0x170);
	return *(s32 *)(pOwner + 0x2b8) != 0;
}
SHARED(func_004738F8, func_004738F8);
SHARED(func_00473C20, func_00473C20);
SHARED(func_004741A0, func_004741A0);
SHARED(func_004743F0, func_004743F0);
GAME_SECTION(func_00474858) void m9479EndFreezeC(MobyInstance *pMoby)
{
	sound_CorePlay(0xe, 0, 0);
	sound_Update();
	sound_Update();
	Freeze_KillMessage();
}
SHARED(func_00474898, func_00474898);
SHARED(func_00474F30, func_00474F30);
SHARED(func_00474F68, func_00474F68);
SHARED(func_00474FA8, func_00474FA8);
SHARED(func_004752C8, func_004752C8);
SHARED(func_00475760, func_00475760);
SHARED(func_00475B10, func_00475B10);
SHARED(func_00475C18, func_00475C18);
SHARED(func_00475D50, func_00475D50);
SHARED(func_00475F38, func_00475F38);
SHARED(func_00475F80, func_00475F80);
SHARED(func_00475FD8, func_00475FD8);
SHARED(func_00476038, func_00476038);
GAME_SECTION(func_00476058) float m9479GetFloat4(MobyInstance *pMoby)
{
	return *(float *)((u8 *)pMoby->pVar + 0x4);
}
SHARED(func_00476068, func_00476068);
GAME_SECTION(func_00476080) s32 m9479IsActiveC(MobyInstance *pMoby)
{
	return *((u8 *)pMoby->pVar + 0xc) == 1;
}
GAME_SECTION(func_00476098) s32 m9479IsCharged(MobyInstance *pMoby)
{
	return *(float *)((u8 *)pMoby->pVar + 0x4) >= 1.0f;
}
SHARED(func_004760C8, func_004760C8);
GAME_SECTION(func_00476150) void *m9479GetInterfaceH(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0x13) {
		*pSize = 0xc;
		return D_222008;
	}
	return 0;
}
SHARED(func_00476170, func_00476170);
SHARED(func_004762E0, func_004762E0);
SHARED(func_00476310, func_00476310);
GAME_SECTION(func_004763C8) void m9479ClearActiveC(MobyInstance *pMoby)
{
	*((u8 *)pMoby->pVar + 0xc) = 0;
}
GAME_SECTION(func_004763D8) void m9479SetActiveC(MobyInstance *pMoby)
{
	*((u8 *)pMoby->pVar + 0xc) = 1;
}
GAME_SECTION(func_004763E8) s32 m9479IsActiveCB(MobyInstance *pMoby)
{
	return *((u8 *)pMoby->pVar + 0xc) == 1;
}
SHARED(func_00476400, func_00476400);
SHARED(func_00476A78, func_00476A78);
SHARED(func_00476C30, func_00476C30);
SHARED(func_00476D08, func_00476D08);
SHARED(func_00476FA8, func_00476FA8);
SHARED(func_00476FD0, func_00476FD0);
SHARED(func_004771A8, func_004771A8);
SHARED(func_00477730, func_00477730);
SHARED(func_00478010, func_00478010);
SHARED(func_004784F8, func_004784F8);
SHARED(func_004785A8, func_004785A8);
SHARED(func_00478688, func_00478688);
SHARED(func_004786D8, func_004786D8);
GAME_SECTION(func_00478718) void m9479SetVisibleWithParts(MobyInstance *pMoby, s32 visible)
{
	u8 *pVar = (u8 *)pMoby->pVar;
	MobyInstance **ppParts;
	s32 i;
	if (visible) {
		pMoby->modeBits &= ~0x41;
		pMoby->modeBits |= pMoby->pClass->mode_bits & 0x1000;
		pMoby->collData = (int *)pMoby->pClass->collision;
	} else {
		pMoby->collData = 0;
		pMoby->modeBits = (pMoby->modeBits | 0x41) & ~0x1000;
		sound_KillByMoby(pMoby, 1);
	}
	if (!*(MobyInstance **)(pVar + 0x2f4)) return;
	ppParts = (MobyInstance **)((u8 *)(*(MobyInstance **)(pVar + 0x2f4))->pVar + 0xd0);
	for (i = 0; i < 4; i++) {
		if (!ppParts[i]) continue;
		if (visible) {
			ppParts[i]->modeBits &= ~0x41;
			ppParts[i]->modeBits |= ppParts[i]->pClass->mode_bits & 0x1000;
			ppParts[i]->collData = (int *)ppParts[i]->pClass->collision;
		} else {
			ppParts[i]->modeBits |= 0x41;
			ppParts[i]->modeBits &= ~0x1000;
			ppParts[i]->collData = 0;
			sound_KillByMoby(ppParts[i], 1);
		}
	}
}
GAME_SECTION(func_00478840) void *m9479GetTargetInterface(MobyInstance *pMoby)
{
	MobyInstance *pTarget = *(MobyInstance **)((u8 *)pMoby->pVar + 0x320);
	if (!pTarget) return 0;
	return MobyGetInterface(pTarget->oClass, 8, 0x24);
}
GAME_SECTION(func_00478880) void m9479EndFreezeD(MobyInstance *pMoby)
{
	sound_CorePlay(0xe, 0, 0);
	sound_Update();
	sound_Update();
	Freeze_KillMessage();
}
SHARED(func_004788C0, func_004788C0);
SHARED(func_004795A8, func_004795A8);
SHARED(func_00479A30, func_00479A30);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9479", func_00479A88);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9479", func_00479C08);
GAME_SECTION(func_00479CA8) void m9479ReleaseChild2f4(MobyInstance *pMoby)
{
	u8 *pVar = (u8 *)pMoby->pVar;
	if (*(void **)(pVar + 0x2f4)) {
		func_00481B80(*(void **)(pVar + 0x2f4));
		*(void **)(pVar + 0x2f4) = 0;
	}
}
GAME_SECTION(func_00479CE0) void m9479DeleteChild358(MobyInstance *pMoby)
{
	u8 *pVar = (u8 *)pMoby->pVar;
	if (*(MobyInstance **)(pVar + 0x358)) {
		DeleteMoby(*(MobyInstance **)(pVar + 0x358));
		*(MobyInstance **)(pVar + 0x358) = 0;
	}
}
SHARED(func_00479D18, func_00479D18);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9479", func_00479FA8);
SHARED(func_0047A1B0, func_0047A1B0);
SAME_AS_BOOT(func_0047A1E8, func_00452A90);
GAME_SECTION(func_0047A1F0) s32 m9479OtherTargetHasLink(MobyInstance *pMoby, void *pOtherVar)
{
	u8 *pTarget = *(u8 **)((u8 *)pOtherVar + 0x2e0);
	return *(s32 *)(pTarget + 0x2b8) != 0;
}
SHARED(func_0047A200, func_0047A200);
SHARED(func_0047A3D0, func_0047A3D0);
SHARED(func_0047A778, func_0047A778);
SHARED(func_0047A808, func_0047A808);
SHARED(func_0047AD18, func_0047AD18);
SHARED(func_0047B038, func_0047B038);
SHARED(func_0047B358, func_0047B358);
GAME_SECTION(func_0047B508) s32 m9479OtherTargetHasLink2bc(MobyInstance *pMoby, void *pOtherVar)
{
	u8 *pTarget = *(u8 **)((u8 *)pOtherVar + 0x2e0);
	return *(s32 *)(pTarget + 0x2bc) != 0;
}
SHARED(func_0047B518, func_0047B518);
SHARED(func_0047B660, func_0047B660);
SHARED(func_0047B688, func_0047B688);
SHARED(func_0047B6E0, func_0047B6E0);
SHARED(func_0047B738, func_0047B738);
SHARED(func_0047BA68, func_0047BA68);
SHARED(func_0047BD20, func_0047BD20);
SHARED(func_0047BEF0, func_0047BEF0);
SHARED(func_0047C0A8, func_0047C0A8);
SHARED(func_0047C490, func_0047C490);
SHARED(func_0047C768, func_0047C768);
SHARED(func_0047C7F8, func_0047C7F8);
SHARED(func_0047C820, func_0047C820);
SHARED(func_0047D168, func_0047D168);
GAME_SECTION(func_0047D2A8) float m9479GetFloat2f8(MobyInstance *pMoby)
{
	return *(float *)((u8 *)pMoby->pVar + 0x2f8);
}
GAME_SECTION(func_0047D2B8) float m9479GetFloat2e4(MobyInstance *pMoby)
{
	return *(float *)((u8 *)pMoby->pVar + 0x2e4);
}
GAME_SECTION(func_0047D2C8) float m9479GetFloat2fc(MobyInstance *pMoby)
{
	return *(float *)((u8 *)pMoby->pVar + 0x2fc);
}
GAME_SECTION(func_0047D2D8) s128 m9479TransformOffsetA(MobyInstance *pMoby)
{
	s128 *m = (s128 *)&pMoby->rMtx;
	s128 acc;
	register s128 m0 __asm__("vf2") = m[0];
	register s128 offset __asm__("vf3") = D_002220E0->v;
	register s128 m1 __asm__("vf1") = m[1];
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(offset));
	{
		register s128 m2 __asm__("vf2") = m[2];
		VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(m1), "j"(offset));
		VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(m2), "j"(offset));
	}
	{
		register s128 pos __asm__("vf1") = pMoby->pos.v;
		register s128 res __asm__("vf2");
		VU0_OP("vmaddw.xyzw %0, %1, vf0w" : "=j"(res) : "j"(pos), "j"(acc));
		return res;
	}
}
GAME_SECTION(func_0047D310) s128 m9479TransformOffsetB(MobyInstance *pMoby)
{
	s128 *m = (s128 *)&pMoby->rMtx;
	s128 acc;
	register s128 m0 __asm__("vf2") = m[0];
	register s128 offset __asm__("vf3") = D_00222100->v;
	register s128 m1 __asm__("vf1") = m[1];
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(offset));
	{
		register s128 m2 __asm__("vf2") = m[2];
		VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(m1), "j"(offset));
		VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(m2), "j"(offset));
	}
	{
		register s128 pos __asm__("vf1") = pMoby->pos.v;
		register s128 res __asm__("vf2");
		VU0_OP("vmaddw.xyzw %0, %1, vf0w" : "=j"(res) : "j"(pos), "j"(acc));
		return res;
	}
}
SHARED(func_0047D348, func_0047D348);
SHARED(func_0047D390, func_0047D390);
GAME_SECTION(func_0047D3A0) void *m9479GetTarget(MobyInstance *pMoby)
{
	return *(void **)((u8 *)pMoby->pVar + 0x2e0);
}
SHARED(func_0047D3B0, func_0047D3B0);
SHARED(func_0047D3C0, func_0047D3C0);
GAME_SECTION(func_0047D440) void *m9479GetWord320(MobyInstance *pMoby)
{
	return *(void **)((u8 *)pMoby->pVar + 0x320);
}
SHARED(func_0047D450, func_0047D450);
static inline void m9479HideMoby(MobyInstance *pMoby)
{
	pMoby->collData = 0;
	pMoby->modeBits = (pMoby->modeBits | 0x41) & ~0x1000;
	sound_KillByMoby(pMoby, 1);
}

static inline void m9479ShowMoby(MobyInstance *pMoby)
{
	pMoby->modeBits &= ~0x41;
	pMoby->modeBits |= pMoby->pClass->mode_bits & 0x1000;
	pMoby->collData = (int *)pMoby->pClass->collision;
}

GAME_SECTION(func_0047D488) void m9479SetHidden(MobyInstance *pMoby, s32 hide)
{
	u8 *pVar = (u8 *)pMoby->pVar;
	MobyInstance **ppParts;
	s32 i;
	if (hide) {
		m9479HideMoby(pMoby);
		pMoby->modeBits |= 2;
	} else {
		m9479ShowMoby(pMoby);
		pMoby->modeBits &= ~2;
	}
	if (*(MobyInstance **)(pVar + 0x2f4)) {
		ppParts = (MobyInstance **)((u8 *)(*(MobyInstance **)(pVar + 0x2f4))->pVar + 0xd0);
		for (i = 0; i < 4; i++) {
			if (!ppParts[i]) continue;
			if (hide) {
				ppParts[i]->modeBits |= 0x41;
				ppParts[i]->modeBits &= ~0x1000;
				ppParts[i]->collData = 0;
				sound_KillByMoby(ppParts[i], 1);
			} else {
				ppParts[i]->modeBits &= ~0x41;
				ppParts[i]->modeBits |= ppParts[i]->pClass->mode_bits & 0x1000;
				ppParts[i]->collData = (int *)ppParts[i]->pClass->collision;
			}
		}
	} else if (*(MobyInstance **)(pVar + 0x358)) {
		if (hide) m9479HideMoby(pMoby);
		else m9479ShowMoby(pMoby);
	}
}
GAME_SECTION(func_0047D630) void *m9479GetTargetB(MobyInstance *pMoby)
{
	return *(void **)((u8 *)pMoby->pVar + 0x2e0);
}
SHARED(func_0047D640, func_0047D640);
SHARED(func_0047D690, func_0047D690);
SHARED(func_0047D758, func_0047D758);
SHARED(func_0047DA20, func_0047DA20);
SHARED(func_0047DC60, func_0047DC60);
SHARED(func_0047DF10, func_0047DF10);
SHARED(func_0047DFC8, func_0047DFC8);
SHARED(func_0047DFF8, func_0047DFF8);
SHARED(func_0047E4F0, func_0047E4F0);
SHARED(func_0047E908, func_0047E908);
SHARED(func_0047EB58, func_0047EB58);
SHARED(func_0047EF20, func_0047EF20);
SHARED(func_0047F000, func_0047F000);
SHARED(func_0047F360, func_0047F360);
SHARED(func_0047F398, func_0047F398);
SHARED(func_0047F3C0, func_0047F3C0);
GAME_SECTION(func_0047F428) void m9479SetFlag35f(MobyInstance *pMoby, u8 value)
{
	*((u8 *)pMoby->pVar + 0x35f) = value;
}
SHARED(func_0047F438, func_0047F438);
GAME_SECTION(func_0047F4B8) s32 m9479IsTargetedAndFlag355(MobyInstance *pMoby)
{
	u8 *pVar = (u8 *)pMoby->pVar;
	u8 *pTarget = *(u8 **)(pVar + 0x2e0);
	if (*(s32 *)(pTarget + 0x2b8) == 0 && *(s32 *)(pTarget + 0x2bc) == 0) return 0;
	return pVar[0x355] ? 1 : 0;
}
SHARED(func_0047F4E8, func_0047F4E8);
SHARED(func_0047F948, func_0047F948);
SHARED(func_0047F998, func_0047F998);
SHARED(func_0047FAB8, func_0047FAB8);
SHARED(func_0047FAE0, func_0047FAE0);
SHARED(func_00480270, func_00480270);
SHARED(func_004802B0, func_004802B0);
SHARED(func_00480338, func_00480338);
SHARED(func_00480628, func_00480628);
SHARED(func_004807A8, func_004807A8);
SHARED(func_00480860, func_00480860);
SHARED(func_00480878, func_00480878);
SHARED(func_00480A68, func_00480A68);
SHARED(func_00481100, func_00481100);
SHARED(func_00481520, func_00481520);
SHARED(func_00481710, func_00481710);
SHARED(func_004818A8, func_004818A8);
SHARED(func_00481B80, func_00481B80);
SHARED(func_00481EF0, func_00481EF0);
SHARED(func_00481FD8, func_00481FD8);
SHARED(func_00482038, func_00482038);
SHARED(func_00482090, func_00482090);
SHARED(func_004821F0, func_004821F0);
SHARED(func_00482268, func_00482268);
SHARED(func_004823C8, func_004823C8);
SHARED(func_004826F8, func_004826F8);
SHARED(func_00482CF8, func_00482CF8);
SHARED(func_00483070, func_00483070);
SHARED(func_004834E0, func_004834E0);
SHARED(func_004842F8, func_004842F8);
SHARED(func_00484370, func_00484370);
SHARED(func_004846D0, func_004846D0);
SHARED(func_00484C68, func_00484C68);
SHARED(func_00484F00, func_00484F00);
SHARED(func_004851A8, func_004851A8);
SHARED(func_004852B0, func_004852B0);
SHARED(func_00485388, func_00485388);
SHARED(func_004853B0, func_004853B0);
SHARED(func_00485468, func_00485468);
SHARED(func_00485498, func_00485498);
SHARED(func_004854A8, func_004854A8);
GAME_SECTION(func_004854E0) s32 m9479IsPickupKindB(s32 kind)
{
	switch (kind) {
	case 5:
	case 6:
	case 8:
	case 12:
		return 1;
	}
	return 0;
}
SHARED(func_00485530, func_00485530);
SHARED(func_00485558, func_00485558);
SHARED(func_00485AA0, func_00485AA0);
SHARED(func_00486E40, func_00486E40);
SHARED(func_00486F38, func_00486F38);
SHARED(func_00487578, func_00487578);
SHARED(func_00487BF8, func_00487BF8);
SHARED(func_00487C38, func_00487C38);
SHARED(func_00487CB8, func_00487CB8);
SHARED(func_00487DA0, func_00487DA0);
SHARED(func_004886D0, func_004886D0);
SHARED(func_00488AE8, func_00488AE8);
SHARED(func_004898D0, func_004898D0);
SHARED(func_00489BB8, func_00489BB8);
SHARED(func_00489D08, func_00489D08);
SHARED(func_00489DF8, func_00489DF8);
SHARED(func_00489FD8, func_00489FD8);
SHARED(func_0048A018, func_0048A018);
SHARED(func_0048A3D0, func_0048A3D0);
SHARED(func_0048A5D0, func_0048A5D0);
SHARED(func_0048A650, func_0048A650);
SHARED(func_0048A848, func_0048A848);
SHARED(func_0048AB68, func_0048AB68);
SHARED(func_0048ABA0, func_0048ABA0);
SHARED(func_0048AFE8, func_0048AFE8);
SHARED(func_0048B7B0, func_0048B7B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9479", func_0048C268);
GAME_SECTION(func_0048C468) void m9479InitWithEffect(MobyInstance *pMoby)
{
	u8 *pVar = (u8 *)pMoby->pVar;
	MobyInstance *pFx = CreateMoby(0x2083, 0);
	if (pFx) {
		u16 bits;
		pFx->pos = pMoby->pos;
		bits = (pFx->modeBits & ~3) | 0x800;
		pFx->drawDist = pMoby->drawDist;
		pFx->updateDist = pMoby->updateDist;
		pFx->drawn = 1;
		pFx->modeBits = bits;
		PostUpdateMoby(pFx);
	}
	*(MobyInstance **)(pVar + 0x60) = pFx;
	u8 *pBlock = pVar + 0x50;
	*(float *)(pBlock + 0x4) = 6.25f;
	*(s32 *)(pBlock + 0x8) |= 8;
	pMoby->soundChannel = -1;
	pMoby->modeBits2 |= 0x10;
	MB_setState(pMoby, 1, -1);
}
SHARED(func_0048C530, func_0048C530);
SHARED(func_0048C570, func_0048C570);
SHARED(func_0048CD60, func_0048CD60);
SHARED(func_0048CDF0, func_0048CDF0);
SHARED(func_0048CFC8, func_0048CFC8);
SHARED(func_0048D130, func_0048D130);
SHARED(func_0048D180, func_0048D180);
SHARED(func_0048D350, func_0048D350);
SHARED(func_0048D3A0, func_0048D3A0);
SHARED(func_0048D518, func_0048D518);
SHARED(func_0048D788, func_0048D788);
SHARED(func_0048D920, func_0048D920);
SHARED(func_0048DA18, func_0048DA18);
SHARED(func_0048DA50, func_0048DA50);
SHARED(func_0048DCC0, func_0048DCC0);
SHARED(func_0048DDA0, func_0048DDA0);
SHARED(func_0048DF30, func_0048DF30);
GAME_SECTION(func_0048E040) void *m9479GetBlock108(MobyInstance *pMoby)
{
	return (u8 *)pMoby->pVar + 0x108;
}
SAME_AS_BOOT(func_0048E050, GetCurrentFrameRate);
SAME_AS_BOOT(func_0048E058, InitForCheats);
SAME_AS_BOOT(func_0048E060, InitForCheats);
SAME_AS_BOOT(func_0048E068, GetCurrentFrameRate);
SAME_AS_BOOT(func_0048E070, InitForCheats);
SAME_AS_BOOT(func_0048E078, InitForCheats);
SHARED(func_0048E080, func_0048E080);
SAME_AS_BOOT(func_0048E140, GetCurrentFrameRate);
SHARED(func_0048E148, func_0048E148);
SHARED(func_0048E3E0, func_0048E3E0);
SHARED(func_0048E4C0, func_0048E4C0);
SHARED(func_0048E540, func_0048E540);
SHARED(func_0048E670, func_0048E670);
SAME_AS_BOOT(func_0048E730, InitForCheats);
GAME_SECTION(func_0048E738) void *m9479GetInterfaceC(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0) {
		*pSize = 4;
		return D_222190;
	}
	return 0;
}
SHARED(func_0048E758, func_0048E758);
SHARED(func_0048EAE0, func_0048EAE0);
SHARED(func_0048F4B8, func_0048F4B8);
SHARED(func_0048F738, func_0048F738);
SHARED(func_0048F7B0, func_0048F7B0);
SHARED(func_0048F9B0, func_0048F9B0);
SHARED(func_00490170, func_00490170);
SAME_AS_BOOT(func_00490258, func_0044DD98);
SAME_AS_BOOT(func_00490260, GUI_PrintPrompt);
SHARED(func_00490280, func_00490280);
SHARED(func_004908A8, func_004908A8);
SHARED(func_00490B28, func_00490B28);
SHARED(func_00490F98, func_00490F98);
SHARED(func_00491670, func_00491670);
SHARED(func_00491A48, func_00491A48);
SHARED(func_00491A88, func_00491A88);
SHARED(func_00491CE0, func_00491CE0);
SHARED(func_00491F00, func_00491F00);
SHARED(func_00491FD0, func_00491FD0);
SHARED(func_00492458, func_00492458);
GAME_SECTION(func_00492DD0) void m9479PlaceAtScale(MobyInstance *pMoby)
{
	u8 *pVar = (u8 *)pMoby->pVar;
	func_00492458(&pMoby->pos, *(s32 *)(pVar + 0x28), *(s32 *)(pVar + 0x2c), pMoby, pMoby->scale * 90.0f);
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9479", func_00492E10);
SAME_AS_BOOT(func_004933A0, func_0044DD98);
SHARED(func_004933A8, func_004933A8);
SHARED(func_00493520, func_00493520);
JUNK_ASM(func_004944B8,
	"\tsb $2, 0x20($4)\n");
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9479", func_004944C0);
SHARED(func_004947D0, func_004947D0);
SHARED(func_00494A98, func_00494A98);
SAME_AS_BOOT(func_00494AD8, M8263_DrawScreenFlash);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9479", func_00494B28);
SHARED(func_00494D40, func_00494D40);
SAME_AS_BOOT(func_004952A0, func_0053E158);
SHARED(func_004952A8, func_004952A8);
SHARED(func_00495530, func_00495530);
GAME_SECTION(func_004957B0) void m9479SpawnEffect(MobyInstance *pMoby)
{
	M639_paramInit params = D_38E6F0;
	SpawnMoby_639(&params, pMoby->pos, 0, 0);
}
GAME_SECTION(func_00495810) void m9479ActivateA(MobyInstance *pMoby)
{
	if (!pMoby->state) pMoby->state = 1;
	func_00504058(pMoby, 32.0f, -1.0f, 0.0f);
}
GAME_SECTION(func_00495850) void m9479ActivateB(MobyInstance *pMoby)
{
	if (!pMoby->state) pMoby->state = 1;
	func_00504058(pMoby, 32.0f, -1.0f, 0.0f);
}
GAME_SECTION(func_00495890) void m9479ActivateC(MobyInstance *pMoby)
{
	if (!pMoby->state) pMoby->state = 1;
	func_00504058(pMoby, 32.0f, -1.0f, 0.0f);
}
GAME_SECTION(func_004958D0) void m9479ActivateD(MobyInstance *pMoby)
{
	if (!pMoby->state) pMoby->state = 1;
	func_00504058(pMoby, 32.0f, -1.0f, 0.0f);
}
GAME_SECTION(func_00495910) void m9479ActivateE(MobyInstance *pMoby)
{
	if (!pMoby->state) pMoby->state = 1;
	func_00504058(pMoby, 32.0f, -1.0f, 0.0f);
}
GAME_SECTION(func_00495950) void m9479ActivateF(MobyInstance *pMoby)
{
	if (!pMoby->state) pMoby->state = 1;
	func_00504058(pMoby, 32.0f, -1.0f, 0.0f);
}
SHARED(func_00495990, func_00495990);
SHARED(func_00495D80, func_00495D80);
SHARED(func_00495F48, func_00495F48);
SHARED(func_00496028, func_00496028);
SHARED(func_004960C0, func_004960C0);
GAME_SECTION(func_00496150) void m9479ActivateG(MobyInstance *pMoby)
{
	if (!pMoby->state) pMoby->state = 1;
	func_00504058(pMoby, 32.0f, -1.0f, 0.0f);
}
GAME_SECTION(func_00496190) void m9479ActivateH(MobyInstance *pMoby)
{
	if (!pMoby->state) pMoby->state = 1;
	func_00504058(pMoby, 32.0f, -1.0f, 0.0f);
}
GAME_SECTION(func_004961D0) void m9479ActivateI(MobyInstance *pMoby)
{
	if (!pMoby->state) pMoby->state = 1;
	func_00504058(pMoby, 32.0f, -1.0f, 0.0f);
}
GAME_SECTION(func_00496210) void *m9479GetInterfaceD(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0) {
		*pSize = 4;
		return D_222250;
	}
	return 0;
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9479", func_00496230);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9479", func_004966F8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9479", func_00496910);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9479", func_00496EF8);
GAME_SECTION(func_004973B0) void m9479UpdateAll(MobyInstance *pDrawMoby)
{
	MobyInstance *pMoby;
	for (pMoby = D_00222248; pMoby; pMoby = *(MobyInstance **)((u8 *)pMoby->pVar + 0x64)) func_00496EF8(pMoby);
}
GAME_SECTION(func_004973F0) void m9479QueueDraw(MobyInstance *pMoby)
{
	register u8 *pVar __asm__("$6") = (u8 *)pMoby->pVar;
	float t = *(float *)(pVar + 0x60);
	t = t <? 1.0f;
	t = t >? 0.0f;
	*(float *)(pVar + 0x60) = t;
	if (worldUpdateTime != D_0022224C) {
		D_00222248 = pMoby;
		D_0022224C = worldUpdateTime;
		*(MobyInstance **)(pVar + 0x64) = 0;
		RegisterDrawFunction(pRegistered_PostDraws, m9479UpdateAll, 0);
	} else {
		*(MobyInstance **)(pVar + 0x64) = D_00222248;
		D_00222248 = pMoby;
	}
}
GAME_SECTION(func_00497470) void m9479UpdateSpark(MobyInstance *pMoby)
{
	u8 *pVar = (u8 *)pMoby->pVar;
	if (FastDecTimer(*(s32 *)pVar)) {
		DeleteMoby(pMoby);
		return;
	}
	if (*(s32 *)pVar % 10) return;
	if ((cpu_usage < 0.95f && !MB_rand(3)) || (cpu_usage > 0.95f && !MB_rand(3))) {
		vec4 start, end;
		sound_MobyPlay(1, 4, pMoby, 0x275c);
		start.v = LerpVec(*(s128 *)(*(u8 **)(pVar + 0x4) + 0x10), *(s128 *)(*(u8 **)(pVar + 0x4) + 0x20), (float)*(s32 *)pVar / 180.0f);
		end.v = LerpVec(*(s128 *)(*(u8 **)(pVar + 0x8) + 0x10), *(s128 *)(*(u8 **)(pVar + 0x8) + 0x20), (float)*(s32 *)pVar / 180.0f);
		Lightning_SimpleTwoPoint(&FXSpawn, start, end, MB_randRangeInt(60, 90), 2, 1, D_388510, 0, 0, 0xffffaaaa);
	}
}
SAME_AS_BOOT(func_004975D8, Cam0_GetHeroPos);
SHARED(func_00497600, func_00497600);
SHARED(func_00497740, func_00497740);
SAME_AS_BOOT(func_00497768, GetHeroGroundPos);
SHARED(func_004978A0, func_004978A0);
SAME_AS_BOOT(func_004979C8, Cam_GetCurrHeroElv);
SHARED(func_00497B40, func_00497B40);
SAME_AS_BOOT(func_00497DC8, GetWorldHeightAtHeroGndOfs);
SHARED(func_00497E80, func_00497E80);
SAME_AS_BOOT(func_004984C0, HandleSpecialTargetUpVec);
SHARED(func_00498B88, func_00498B88);
SAME_AS_BOOT(func_00498C60, GetIdealPitchTarget);
SHARED(func_00498D10, func_00498D10);
SHARED(func_00498E38, func_00498E38);
SHARED(func_00499448, func_00499448);
SHARED(func_00499700, func_00499700);
SHARED(func_0049A1E8, func_0049A1E8);
SHARED(func_0049A4F0, func_0049A4F0);
SHARED(InitCamera_0__FP9UpdateCam, InitCamera_0__FP9UpdateCam);
SHARED(func_0049AA70, func_0049AA70);
SHARED(func_0049ACD8, func_0049ACD8);
SHARED(func_0049B078, func_0049B078);
SHARED(func_0049B088, func_0049B088);
SHARED(func_0049B168, func_0049B168);
SHARED(func_0049B5C0, func_0049B5C0);
SHARED(func_0049B628, func_0049B628);
SHARED(func_0049BAF8, func_0049BAF8);
SAME_AS_BOOT(func_0049C530, func_0046D588);
SHARED(func_0049C538, func_0049C538);
SHARED(func_0049C590, func_0049C590);
SHARED(func_0049C5D8, func_0049C5D8);
SHARED(func_0049C648, func_0049C648);
SHARED(func_0049C680, func_0049C680);
GAME_SECTION(func_0049C6B8) void m9479SetCamControlFC(s32 index, float a, float b)
{
	UpdateCam *pCam = GameCamera[index].pCurrentUpdCam;
	if (pCam->type) return;
	u8 *pControl = (u8 *)pCam->control + 0x60;
	if (a != 0.0f) *(float *)(pControl + 0xfc) = a;
	if (b != 0.0f) *(float *)(pControl + 0x100) = b;
}
GAME_SECTION(func_0049C710) void m9479SetCamControl104(s32 index, float a, float b)
{
	UpdateCam *pCam = GameCamera[index].pCurrentUpdCam;
	if (pCam->type) return;
	u8 *pControl = (u8 *)pCam->control + 0x60;
	if (a != 0.0f) *(float *)(pControl + 0x104) = a;
	if (b != 0.0f) *(float *)(pControl + 0x108) = b;
}
SHARED(func_0049C770, func_0049C770);
SHARED(func_0049C7A8, func_0049C7A8);
SHARED(func_0049C7E8, func_0049C7E8);
SHARED(func_0049C820, func_0049C820);
SHARED(func_0049C890, func_0049C890);
SHARED(func_0049C8E8, func_0049C8E8);
SHARED(func_0049CB68, func_0049CB68);
SHARED(func_0049CB98, func_0049CB98);
SHARED(func_0049CBF8, func_0049CBF8);
SHARED(func_0049CC40, func_0049CC40);
SHARED(func_0049CED8, func_0049CED8);
SHARED(func_0049D5B8, func_0049D5B8);
SHARED(func_0049D720, func_0049D720);
SHARED(func_0049DFD8, func_0049DFD8);
SHARED(func_0049E238, func_0049E238);
SHARED(func_0049E278, func_0049E278);
SHARED(func_0049E938, func_0049E938);
SHARED(ActivateCamera_0__FP9UpdateCamT0, ActivateCamera_0__FP9UpdateCamT0);
SHARED(UpdateCamera_0__FP9UpdateCam, UpdateCamera_0__FP9UpdateCam);
SAME_AS_BOOT(ExitCamera_0__FP9UpdateCam, InitForCheats);
SHARED(func_0049ED28, func_0049ED28);
SHARED(func_0049EE88, func_0049EE88);
SHARED(UpdateCamera_4__FP9UpdateCam, UpdateCamera_4__FP9UpdateCam);
SHARED(ActivateCamera_4__FP9UpdateCamT0, ActivateCamera_4__FP9UpdateCamT0);
SHARED(InitCamera_4__FP9UpdateCam, InitCamera_4__FP9UpdateCam);
SHARED(ExitCamera_4__FP9UpdateCam, ExitCamera_4__FP9UpdateCam);
SHARED(OverridePadCamera_4__Fi, OverridePadCamera_4__Fi);
