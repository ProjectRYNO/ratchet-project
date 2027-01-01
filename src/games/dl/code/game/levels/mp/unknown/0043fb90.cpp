// Level image mp, .text piece unknown/0043fb90 at 0x0043fb90 (0x2240 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"
#include "fastfunc.h"
#include "levels/include/update/moby9456.h"

SHARED(UpdateMoby_9456__FP12MobyInstance, UpdateMoby_9456__FP12MobyInstance);
SHARED(func_00440348, func_00440348);
SHARED(func_00440608, func_00440608);
SAME_AS_BOOT(func_00440A18, SpawnMoby_9475);
SHARED(UpdateMoby_9475__FP12MobyInstance, UpdateMoby_9475__FP12MobyInstance);
GAME_SECTION(func_00440B38) void m9456UpdateColor(MobyInstance *m)
{
	mpCaptureNode_t *pv = (mpCaptureNode_t *)m->pVar;
	float t = pv->capture;
	if (pv->team != 10) {
		t = (t + 1.0f) * 0.5f;
		if (pv->target < pv->team)
			t = 1.0f - t;
	} else if (t < 0.0f) {
		t = -t;
	}
	int c0 = FastTweenColor(m9456TeamColors[pv->team].color0, m9456TeamColors[pv->target].color0, t);
	int c1 = FastTweenColor(m9456TeamColors[pv->team].color1, m9456TeamColors[pv->target].color1, t);
	func_0050E2B0(m, &pv->effect, c0, c1, 0.235619449f);
}
GAME_SECTION(func_00440C50) float m9456TeamDirection(int dir)
{
	switch (dir) {
	case 10:
		return 0.0f;
	case 1:
		return 1.0f;
	case 0:
		return -1.0f;
	default:
		return 10.0f;
	}
}
GAME_SECTION(func_00440CB8) void m9456SendCapture(MobyInstance *m, float f)
{
	guberEvent_t *ev = CreateEvent(m, 1, 0, 0);
	float x = f;
	write(ev, (char *)&x, 4);
}
GAME_SECTION(func_00440D00) void m9456SendState(MobyInstance *m, float f, int a, int b)
{
	guberEvent_t *ev = CreateEvent(m, 0, 0, 0);
	float x = f;
	write(ev, (char *)&x, 4);
	int y = a;
	write(ev, (char *)&y, 4);
	int z = b;
	write(ev, (char *)&z, 4);
}
GAME_SECTION(func_00440D90) void m9456SendOwner(MobyInstance *m, int a, int b)
{
	guberEvent_t *ev = CreateEvent(m, 2, 0, 0);
	int x = a;
	write(ev, (char *)&x, 4);
	int y = b;
	write(ev, (char *)&y, 4);
}
GAME_SECTION(func_00440E00) void m9456AddCapture(Hero *h, MobyInstance *m)
{
	mpCaptureNode_t *pv = (mpCaptureNode_t *)m->pVar;
	int team = h->mpTeam;
	if (h->isLocal) {
		pv->owner = h->mpIndex;
		float dir = m9456TeamDirection(team);
		float k;
		if (pv->team != 10 && g_GameControllerData.teamStats.teamUpgradesLevel2[pv->team] == 3)
			k = 0.5f;
		else
			k = 1.0f;
		pv->rate += dir * 0.01f * k;
	}
}
SAME_AS_BOOT(func_00440E98, InitForCheats);
SAME_AS_BOOT(func_00440EA0, InitForCheats);
GAME_SECTION(func_00440EA8) int m9456IsActive(MobyInstance *m)
{
	if (g_gameType == 1 && g_NW_GameOptions->gameFlags[9] && g_NW_GameOptions->gameFlags[0x23]) {
		if (((mpCaptureNode_t *)m->pVar)->team == 10)
			return m->modeBits & 1;
		return 1;
	}
	return m->modeBits & 1;
}
SAME_AS_BOOT(func_00440F10, CS_BallsType_Move);
SAME_AS_BOOT(func_00440F18, GetCurrentFrameRate);
GAME_SECTION(func_00440F20) float m9456GetCaptureAmount(MobyInstance *m)
{
	return fastAbs(((mpCaptureNode_t *)m->pVar)->capture);
}
SAME_AS_BOOT(func_00440F38, InitForCheats);
SAME_AS_BOOT(func_00440F40, GetCurrentFrameRate);
SAME_AS_BOOT(func_00440F48, InitForCheats);
GAME_SECTION(func_00440F50) void *m9456GetSyncData(MobyInstance *m, int id, int *size)
{
	if (id == 0xc) {
		*size = 0x28;
		return m9456SyncData;
	}
	return 0;
}
SAME_AS_BOOT(func_00440F78, InitForCheats);
GAME_SECTION(func_00440F80) int m9456SyncCapture(MobyInstance *m)
{
	mpCaptureNode_t *pv = (mpCaptureNode_t *)m->pVar;
	if (pv->target != 10 && pv->capture == m9456TeamDirection(pv->target)
		&& (pv->team == 10 || pv->capture == -m9456TeamDirection(pv->team))) {
		m9456SendOwner(m, pv->target, pv->unk_10);
	} else {
		/* cvt.w.s as words: the assembler encodes the mnemonic as trunc.w.s. */
		register float a __asm__("$f0") = pv->sentCapture * 4.0f;
		register float b __asm__("$f1") = pv->capture * 4.0f;
		register float ta __asm__("$f2");
		register float tb __asm__("$f0");
		int ia, ib;
		__asm__ volatile(".word 0x460000a4" : "=f"(ta) : "f"(a));
		__asm__ volatile("mfc1 %0, %1" : "=r"(ia) : "f"(ta));
		__asm__ volatile(".word 0x46000824" : "=f"(tb) : "f"(b));
		__asm__ volatile("mfc1 %0, %1" : "=r"(ib) : "f"(tb));
		if (ia == ib)
			goto end;
		m9456SendCapture(m, pv->capture);
	}
	pv->sentCapture = pv->capture;
end:
	return 0;
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_00441068);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_004412A0);
SAME_AS_BOOT(func_00441510, mode_creditsInit);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0043fb90", func_00441530);
SAME_AS_BOOT(func_00441A98, M9532_DamageSphere);
SAME_AS_BOOT(func_00441B80, M9532_Init);
SAME_AS_BOOT(func_00441DB0, mode_creditsInit);
