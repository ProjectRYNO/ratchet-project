// Level image mp, .text piece unknown/0040cfb8 at 0x0040cfb8 (0x10448 bytes).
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
#include "mathfunc_inline.h"
#include "levels/include/unknown/0040cfb8.h"

/* Image data the code reaches through $gp (GAME_GP_DATA: the definitions become references). */
s32 m6557SyncValue __asm__("D_2212C0") GAME_GP_DATA = 0;
s32 upgradeHudSlotIds[4] __asm__("D_2212B0") GAME_GP_DATA = {0};
s32 upgradeHudSlotButtons[4] __asm__("D_2212C8") GAME_GP_DATA = {0};
float upgradeHudTextTimer[4] __asm__("D_2212D8") GAME_GP_DATA = {0};
s32 m6703SyncValue0 __asm__("D_221320") GAME_GP_DATA = 0;
s32 m6703SyncValue1 __asm__("D_221328") GAME_GP_DATA = 0;
s32 m6967State __asm__("D_2213DC") GAME_GP_DATA = 0;
s32 m7110SyncData[2] __asm__("D_221428") GAME_GP_DATA = {0};
s32 m7326SyncValue __asm__("D_221530") GAME_GP_DATA = 0;
s32 upgradeHudTimeA[4] __asm__("D_2212E8") GAME_GP_DATA = {0};
s32 upgradeHudTimeB[4] __asm__("D_2212F8") GAME_GP_DATA = {0};

SHARED(func_0040CFB8, func_0040CFB8);
SHARED(func_0040D070, func_0040D070);
GAME_SECTION(func_0040D2E0) void mobyOffsetPos(MobyInstance *m, vec4 *out, int idx)
{
	out->v = vecAdd3Free(((mobyVarsPos_t *)m->pVar)->pos.v, mobyOffsets[idx].v);
}
SHARED(func_0040D308, func_0040D308);
SHARED(func_0040D468, func_0040D468);
SHARED(func_0040D4C8, func_0040D4C8);
SHARED(func_0040D510, func_0040D510);
SHARED(func_0040D970, func_0040D970);
SHARED(func_0040DA20, func_0040DA20);
SAME_AS_BOOT(func_0040DAB0, InitForCheats);
SHARED(func_0040DAB8, func_0040DAB8);
GAME_SECTION(func_0040DC50) void *m6557GetSyncData(MobyInstance *m, int id, int *size)
{
	if (id == 0) {
		*size = 4;
		return &m6557SyncValue;
	}
	return 0;
}
GAME_SECTION(func_0040DC70) void upgradeHudResetFlash(int i)
{
	upgradeHudFlashes[i].active = 0;
	upgradeHudFlashes[i].timer = 0;
	upgradeHudFlashes[i].rot = 0;
}
GAME_SECTION(func_0040DCA0) void upgradeHudSetFlash(s32 player, s32 on)
{
	upgradeHudFlashes[player].active = on;
	upgradeHudFlashes[player].timer = on ? 0.6f : 0.0f;
	upgradeHudFlashes[player].rot = 0;
	if (!on) {
		s32 canvas = GetCurrentCanvas();
		s32 mode;
		SetCurrentCanvas(player);
		mode = GUI_GetPlayerScreenMode(player);
		SetAlpha(upgradeHudFrameIds[mode], 1.0f);
		SetCurrentCanvas(canvas);
	}
}
GAME_SECTION(func_0040DD68) void upgradeHudUpdateFlash(int p)
{
	upgradeHudFlash_t *f = &upgradeHudFlashes[p];
	if (f->active) {
		int c = GetCurrentCanvas();
		float alpha = 1.0f;
		int mode;
		SetCurrentCanvas(p);
		mode = GUI_GetPlayerScreenMode(p);
		if (FastDecTimer(upgradeHudFlashes[p].timer)) {
			f->active = 0;
		} else {
			alpha = fastAbs(FastSin(upgradeHudFlashes[p].rot) * 0.5f + 0.5f) * 0.9f + 0.1f;
			upgradeHudFlashes[p].rot = FastAddRots(upgradeHudFlashes[p].rot, 0.5235988f);
		}
		SetAlpha(upgradeHudFrameIds[mode], alpha);
		SetCurrentCanvas(c);
	}
}
GAME_SECTION(func_0040DE98) s32 upgradeHudIsRecentA(s32 player)
{
	s32 *start = &upgradeHudTimeA[player];
	s32 age = netTime[0] - *start;
	if (*start == 0 || age > 2000)
		return 0;
	return 1;
}
GAME_SECTION(func_0040DED8) s32 upgradeHudRemainingB(s32 player)
{
	s32 *start = &upgradeHudTimeB[player];
	s32 left = 2000 - (netTime[0] - *start);
	if (!*start || left < 0)
		left = 0;
	if (left > 2000)
		left = 2000;
	return left > -1 ? left : 0;
}
GAME_SECTION(func_0040DF30) void upgradeHudShow(int p)
{
	int i;
	int c = GetCurrentCanvas();
	int mode;
	SetCurrentCanvas(p);
	mode = GUI_GetPlayerScreenMode(p);
	SetVisibility(upgradeHudFrameIds[mode], 1);
	for (i = 0; i < 4; i++)
		SetVisibility(upgradeHudFrameIds[mode] + upgradeHudSlotIds[i], !upgradeHudIsSlotEmpty(p, i));
	upgradeHudResetFlash(p);
	upgradeHudSetFlash(p, 1);
	SetCurrentCanvas(c);
}
GAME_SECTION(func_0040E010) void upgradeHudHide(int p)
{
	int i;
	int c = GetCurrentCanvas();
	int mode;
	SetCurrentCanvas(p);
	mode = GUI_GetPlayerScreenMode(p);
	SetVisibility(upgradeHudFrameIds[mode], 0);
	SetVisibility(0xa0001, 0);
	for (i = 0; i < 4; i++)
		SetVisibility(upgradeHudFrameIds[mode] + upgradeHudSlotIds[i], 0);
	upgradeHudSetFlash(p, 0);
	SetCurrentCanvas(c);
}
GAME_SECTION(func_0040E0E0) u8 upgradeHudIsVisible(int p)
{
	u8 vis = 0;
	int c = GetCurrentCanvas();
	int mode;
	SetCurrentCanvas(p);
	mode = GUI_GetPlayerScreenMode(p);
	func_005C17C0(upgradeHudFrameIds[mode], &vis);
	SetCurrentCanvas(c);
	return vis;
}
GAME_SECTION(func_0040E150) void upgradeHudResetPosition(int p)
{
	float pos[2];
	int mode = GUI_GetPlayerScreenMode(p);
	if (mode != 2) {
		int c = GetCurrentCanvas();
		SetCurrentCanvas(p);
		GetPosition(upgradeHudFrameIds[mode], pos[0], pos[1]);
		SetPosition(upgradeHudFrameIds[mode], pos[0], 0.0f);
		SetPosition(0xa0001, 0.15f, upgradeHudTextY[mode] + 0.055f);
		SetCurrentCanvas(c);
	}
}
GAME_SECTION(func_0040E218) void upgradeHudInitIcon(int p, int i)
{
	int c = GetCurrentCanvas();
	HANDLE_ID id;
	SetCurrentCanvas(p);
	id = upgradeHudFrameIds[GUI_GetPlayerScreenMode(p)] + upgradeHudSlotIds[i];
	SetColor(id, 0x80d0d0d0);
	SetDropShadow(id, 1);
	SetVisibility(id, 0);
	SetCurrentCanvas(c);
}
GAME_SECTION(func_0040E2C0) void upgradeHudCreate(int p)
{
	int c = GetCurrentCanvas();
	int mode;
	int i;
	int j;
	SetCurrentCanvas(p);
	mode = GUI_GetPlayerScreenMode(p);
	if (*gNumLocalHeroes >= 2 || mode < 0)
		mode = 3;
	CreateFrameContainer(0xa0000);
	CreateScreen(GetDigeRam(), 0, upgradeHudScreenIds[mode], 1, 0, upgradeHudFrameIds[mode]);
	SetVisibility(upgradeHudFrameIds[mode], 0);
	AddFrameToContainer(0xa0000, upgradeHudFrameIds[mode]);
	for (i = 0; i < 4; i++) {
		SetVisibility(upgradeHudFrameIds[mode] + upgradeHudSlotIds[i], 0);
		SetDropShadow(upgradeHudFrameIds[mode] + upgradeHudSlotIds[i], 1);
	}
	Create_WidgetText(0xa0001);
	SetPosition(0xa0001, 0.15f, upgradeHudTextY[mode] + 0.055f);
	SetScale(0xa0001, upgradeHudTextScale[mode], upgradeHudTextScale[mode]);
	SetColor(0xa0001, 0xd0d0d0);
	SetDropShadow(0xa0001, 1);
	SetAlignmentFlags(0xa0001, 3, 2);
	SetVisibility(0xa0001, 0);
	AddFrameToContainer(0xa0000, 0xa0001);
	for (j = 0; j < 4; j++)
		upgradeHudInitIcon(p, j);
	SetCanvasLayer(6, 0xa0000);
	SetCurrentCanvas(c);
}
GAME_SECTION(func_0040E4E8) int upgradeHudIsSlotEmpty(int a, int b)
{
	return upgradeHudEntries[a][b].type == 0;
}
GAME_SECTION(func_0040E518) int upgradeHudIsSlotReady(int a, int b)
{
	return upgradeHudEntries[a][b].active == 1;
}
GAME_SECTION(func_0040E548) void upgradeHudClear(int p)
{
	int i;
	int c = GetCurrentCanvas();
	int mode;
	SetCurrentCanvas(p);
	mode = GUI_GetPlayerScreenMode(p);
	for (i = 0; i < 4; i++) {
		upgradeHudEntry_t *e = &upgradeHudEntries[p][i];
		e->active = 0;
		e->type = 0;
		e->text = 0;
		e->texture = 0;
		e->pulse = 0;
		e->pulsing = 0;
		SetColor(upgradeHudFrameIds[mode] + upgradeHudSlotIds[i], 0x80d0d0d0);
		SetScale(upgradeHudFrameIds[mode] + upgradeHudSlotIds[i], upgradeHudIconScale[mode], upgradeHudIconScale[mode] * 1.3333300f);
	}
	upgradeHudTextTimer[p] = 0;
	upgradeHudResetPosition(p);
	SetCurrentCanvas(c);
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_0040E680);
GAME_SECTION(func_0040EA88) void upgradeHudUpdateTextures(int p)
{
	int i;
	int c = GetCurrentCanvas();
	int mode;
	SetCurrentCanvas(p);
	mode = GUI_GetPlayerScreenMode(p);
	for (i = 0; i < 4; i++) {
		if (!upgradeHudIsSlotEmpty(p, i))
			SetTexture2(upgradeHudFrameIds[mode] + upgradeHudSlotIds[i], upgradeHudEntries[p][i].texture);
	}
	SetCurrentCanvas(c);
}
GAME_SECTION(func_0040EB60) void upgradeHudCheckSlots(int p)
{
	int i;
	int c = GetCurrentCanvas();
	SetCurrentCanvas(p);
	for (i = 0; i < 4; i++)
		upgradeHudIsSlotEmpty(p, i);
	SetCurrentCanvas(c);
}
GAME_SECTION(func_0040EBC8) void upgradeHudUpdatePulse(int p)
{
	int i;
	int c = GetCurrentCanvas();
	int mode;
	SetCurrentCanvas(p);
	mode = GUI_GetPlayerScreenMode(p);
	for (i = 0; i < 4; i++) {
		if (!upgradeHudIsSlotEmpty(p, i) && upgradeHudEntries[p][i].pulsing) {
			register float t __asm__("$f0");
			float s;
			upgradeHudEntries[p][i].pulse += 0.15f;
			if (2.0f <= upgradeHudEntries[p][i].pulse) {
				upgradeHudEntries[p][i].pulse = 0;
				upgradeHudEntries[p][i].pulsing = 0;
			}
			t = upgradeHudEntries[p][i].pulse;
			if (!(t < 1.0f))
				t = 2.0f - t;
			s = Lerp(upgradeHudIconScale[mode], 0.15f, t);
			SetScale(upgradeHudFrameIds[mode] + upgradeHudSlotIds[i], s, s * 1.3333300f);
		}
	}
	SetCurrentCanvas(c);
}
GAME_SECTION(func_0040ED70) int upgradeHudIsIdle(int p)
{
	int i;
	for (i = 0; i < 4; i++) {
		if (upgradeHudEntries[p][i].pulsing)
			return 0;
	}
	if (0.0f < upgradeHudTextTimer[p])
		return 0;
	return 1;
}
GAME_SECTION(func_0040EDE0) void upgradeHudFadeText(int p)
{
	float pos[2];
	int c = GetCurrentCanvas();
	int mode;
	float *t;
	float v;
	SetCurrentCanvas(p);
	mode = GUI_GetPlayerScreenMode(p);
	t = &upgradeHudTextTimer[p];
	v = *t - 0.05f;
	*t = v;
	if (v <= 0.0f) {
		SetVisibility(0xa0001, 0);
	} else if (v < 1.0f) {
		SetColor(0xa0001, ((int)(v * 128.0f) << 24) | 0xd0d0d0);
		SetDropShadowColor(0xa0001, (int)(*t * 64.0f) << 24);
		GetPosition(0xa0001, pos[0], pos[1]);
		pos[1] = Lerp(upgradeHudTextY[mode], upgradeHudTextShownY[mode], *t) + 0.055f;
		SetPosition(0xa0001, pos[0], pos[1]);
	}
	SetCurrentCanvas(c);
}
GAME_SECTION(func_0040EF58) void upgradeHudShowText(int p, int i)
{
	float x = 0.15f;
	int c = GetCurrentCanvas();
	int mode;
	float w;
	float sc;
	SetCurrentCanvas(p);
	mode = GUI_GetPlayerScreenMode(p);
	upgradeHudTextTimer[p] = 4.0f;
	upgradeHudEntries[p][i].pulsing = 1;
	SetVisibility(0xa0001, 1);
	SetText(0xa0001, upgradeHudEntries[p][i].text);
	sc = upgradeHudTextScale[mode];
	if (upgradeHudEntries[p][i].text != 0 && sc != 0.0f)
		w = FontLenScaled(upgradeHudEntries[p][i].text, -1, sc * upgradeHudFontScale) / upgradeHudFontWidth;
	else
		w = 0;
	{
		float v = w * 0.5f + 0.03f;
		if (x < v)
			x = v;
	}
	SetPosition(0xa0001, x, upgradeHudTextShownY[mode] + 0.055f);
	SetColor(0xa0001, 0x80d0d0d0);
	SetDropShadowColor(0xa0001, 0x40000000);
	SetCurrentCanvas(c);
}
GAME_SECTION(func_0040F128) int upgradeHudReadInput(LocalHero *h)
{
	int i;
	if (h->isLocal && (GUI_GetMode(h->slot) & 0x10))
		return -1;
	if (GUI_GetState(h->slot) != 2) {
		for (i = 0; i < 4; i++) {
			if (!upgradeHudIsSlotEmpty(h->slot, i) && upgradeHudIsSlotReady(h->slot, i)) {
				PAD *pad = h->pPad;
				if (~pad->digitalBitsPrev & pad->digitalBits & upgradeHudSlotButtons[i]) {
					upgradeHudShowText(h->slot, i);
					upgradeHudSetFlash(h->slot, 0);
					return i;
				}
			}
		}
	}
	return -1;
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_0040F218);
GAME_SECTION(func_0040F390) float upgradeTimerScale(MobyInstance *m, u32 i)
{
	float r = 1.0f;
	upgradeVars_t *pv = (upgradeVars_t *)m->pVar;
	if (i < 10) {
		int s = -1;
		int v;
		if (pv->has1[i]) {
			if ((v = pv->has1[i]) != 0)
				s = v;
		}
		if (pv->has2[i]) {
			if ((v = pv->has2[i]) != 0)
				s = v + 2;
		}
		if (pv->has3[i]) {
			if ((v = pv->has3[i]) != 0)
				s = v + 6;
		}
		if (s != -1 && g_NW_GameOptions->upgradeTimerMultipliers[0])
			r = (float)g_NW_GameOptions->upgradeTimerMultipliers[s] / (float)g_NW_GameOptions->upgradeTimerMultipliers[0];
	}
	return r;
}
GAME_SECTION(func_0040F438) void upgradeClearTeamLevel(MobyInstance *m, int team, int level)
{
	upgradeVars_t *pv = (upgradeVars_t *)m->pVar;
	Hero **hp = g_Hero;
	Hero *h = *hp;
	int i;
	for (i = 0; i < 10; i++) {
		if (h && h->mpTeam == team) {
			switch (level) {
			case 1:
				pv->level1[h->mpIndex] = 0;
				break;
			case 2:
				pv->level2[h->mpIndex] = 0;
				break;
			case 3:
				pv->level3[h->mpIndex] = 0;
				break;
			}
		}
		h = *++hp;
	}
}
GAME_SECTION(func_0040F4E0) void upgradeSendEvent1(MobyInstance *m, int a, int b, int c)
{
	guberEvent_t *ev = CreateEvent(m, 1, 0, 0xfa);
	if (ev) {
		eventWrite<int>(ev, a);
		eventWrite<u8>(ev, b);
		eventWrite<u8>(ev, c);
	}
}
GAME_SECTION(func_0040F578) int upgradeIsEvent3Data(MobyInstance *m, char *data)
{
	guberEvent_t *ev = FindEvent(m, 3, 0);
	register int r __asm__("$5") = 0;
	if (ev) {
		register char *d __asm__("$2") = ev->netEvent.netData;
		r = d == data;
	}
	return r;
}
GAME_SECTION(func_0040F5C0) void upgradeSetTeamLevel(MobyInstance *m, int team, int level, int val)
{
	guberEvent_t *ev = CreateEvent(m, 3, 0, 0xfa);
	if (ev) {
		eventWrite<int>(ev, team);
		eventWrite<u8>(ev, level);
		eventWrite<u8>(ev, val);
	}
	if (level == 1)
		g_GameControllerData.teamStats.teamUpgradesLevel1[team] = val;
	else if (level == 2)
		g_GameControllerData.teamStats.teamUpgradesLevel2[team] = val;
	else if (level == 3)
		g_GameControllerData.teamStats.teamUpgradesLevel3[team] = val;
	g_GameControllerData.teamStats.teamCaptureTimer[team] = 0;
}
GAME_SECTION(func_0040F6B8) int upgradeIsEvent0Data(MobyInstance *m, char *data)
{
	guberEvent_t *ev = FindEvent(m, 0, 0);
	register int r __asm__("$5") = 0;
	if (ev) {
		register char *d __asm__("$2") = ev->netEvent.netData;
		r = d == data;
	}
	return r;
}
GAME_SECTION(func_0040F700) void upgradeSendEvent0(MobyInstance *m, int a, int b)
{
	guberEvent_t *ev = CreateEvent(m, 0, 0, 0xfa);
	if (ev) {
		int v[2];
		v[0] = a;
		write(ev, (char *)&v[0], 4);
		v[1] = b;
		write(ev, (char *)&v[1], 4);
	}
}
GAME_SECTION(func_0040F778) int upgradeIsEvent2Data(MobyInstance *m, char *data)
{
	guberEvent_t *ev = FindEvent(m, 2, 0);
	register int r __asm__("$5") = 0;
	if (ev) {
		register char *d __asm__("$2") = ev->netEvent.netData;
		r = d == data;
	}
	return r;
}
GAME_SECTION(func_0040F7C0) void upgradeSendEvent2(MobyInstance *m, int a, int b, int c, int d)
{
	guberEvent_t *ev = CreateEvent(m, 2, 0, 0xfa);
	if (ev) {
		eventWrite<int>(ev, a);
		eventWrite<u8>(ev, b);
		eventWrite<u8>(ev, c);
		eventWrite<int>(ev, d);
	}
}
SAME_AS_BOOT(func_0040F878, InitForCheats);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_0040F880);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00410110);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_004109B8);
GAME_SECTION(func_00411408) void m6703SetClass(MobyInstance *m, int cls)
{
	m->oClass = cls;
	m->mClass = MobyClassLookup[m->oClass];
	m->pClass = MobyClassPtrs[m->mClass];
}
GAME_SECTION(func_00411448) int m6703HasWeapon(MobyInstance *m)
{
	return ((update6703_t *)m->pVar)->weapon != -1;
}
GAME_SECTION(func_00411460) int m6703IsAmmoClass(MobyInstance *m)
{
	switch (m->oClass) {
	case 0x1aba:
	case 0x1abb:
	case 0x1abc:
	case 0x1abd:
	case 0x1abe:
	case 0x1ac0:
	case 0x1ac1:
		return 1;
	}
	return 0;
}
GAME_SECTION(func_00411498) int m6703IsPickupClass(MobyInstance *m)
{
	return (u16)(m->oClass - 0x1aba) < 8;
}
GAME_SECTION(func_004114A8) int m6703IsRandomWeapon(MobyInstance *m)
{
	return m->oClass == 0x1f1e;
}
GAME_SECTION(func_004114B8) int m6703IsHealth(MobyInstance *m)
{
	return m->oClass == 0x1af2;
}
GAME_SECTION(func_004114C8) int m6703IsClass1b0b(MobyInstance *m)
{
	return m->oClass == 0x1b0b;
}
GAME_SECTION(func_004114D8) void m6703ReleaseItem(MobyInstance *m)
{
	update6703_t *pv = (update6703_t *)m->pVar;
	if (pv->pItem) {
		if (m6703HasWeapon(m) || m6703IsClass1b0b(m) || m6703IsRandomWeapon(m)) {
			DeleteMoby(pv->pItem);
			pv->pItem = 0;
		} else {
			if (pv->pItem->oClass == 0x1af3)
				func_003BD528(pv->pItem);
			pv->pItem = 0;
		}
	}
}
GAME_SECTION(func_00411570) int m6703IsEnabled(MobyInstance *m)
{
	int f = ((update6703_t *)m->pVar)->modeMask;
	return f == 0 || (f & g_NW_GameOptions->gameFlags[0x14]) != 0;
}
GAME_SECTION(func_004115A8) void m6703Activate(MobyInstance *m, s32 arg1, s32 arg2)
{
	if (!m)
		return;
	if (m->state == 0xfe)
		return;
	if (m->state == 0xfd)
		return;
	update6703_t *pv = (update6703_t *)m->pVar;
	MB_setState(m, 1, -1);
	m->modeBits &= ~0x41;
	m->modeBits |= m->pClass->mode_bits & 0x1000;
	m->collData = (int *)m->pClass->collision;
	m->collDamage = 0xff;
	m6703ReleaseItem(m);
	pv->scale = 1.0f;
	m->modeBits |= 0x1000;
	if (m6703IsHealth(m))
		func_00412DB8(m);
}
GAME_SECTION(func_00411660) void m6703Reset(MobyInstance *m, int a1, int a2)
{
	if (!m)
		return;
	if (m->state == 0xfe)
		return;
	if (m->state == 0xfd)
		return;
	update6703_t *pv = (update6703_t *)m->pVar;
	if (m->state == 0xfe)
		return;
	if (m->state == 0xfd)
		return;
	if (!m6703IsEnabled(m))
		return;
	pv->active = 1;
	if (m6703IsHealth(m))
		func_00412DB8(m);
	if (m->state) {
		pv->respawnTimer = 30000;
		m6703Activate(m, a1, a2);
	} else {
		pv->respawnTimer = 30;
	}
}
GAME_SECTION(func_00411728) void *m6703GetSyncData(MobyInstance *m, int id, int *size)
{
	void *ret = 0;
	switch (id) {
	case 0x4027571:
		ret = &m6703SyncValue0;
		*size = 4;
		break;
	case 0x4027572:
		*size = 4;
		ret = &m6703SyncValue1;
		break;
	}
	return ret;
}
GAME_SECTION(func_00411778) int m6703HasEvent0(MobyInstance *m)
{
	return FindEvent(m, 0, 0) != 0;
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_004117A0);
GAME_SECTION(func_004118E8) int m6703HasEvent2(MobyInstance *m)
{
	return FindEvent(m, 2, 0) != 0;
}
GAME_SECTION(func_00411910) void m6703SendEvent2(MobyInstance *m)
{
	CreateEvent(m, 2, 0, 0xfa);
}
GAME_SECTION(func_00411938) int m6703HasEvent1(MobyInstance *m)
{
	return FindEvent(m, 1, 0) != 0;
}
GAME_SECTION(func_00411960) void m6703SendEvent1(MobyInstance *m, int v)
{
	guberEvent_t *ev = CreateEvent(m, 1, 0, 0xfa);
	int x = v;
	write(ev, (char *)&x, 4);
}
GAME_SECTION(func_004119A8) int m6703WeaponForClass(int cls)
{
	int r = -1;
	switch (cls) {
	case 0x1aba:
		r = 7;
		break;
	case 0x1abd:
		r = 3;
		break;
	case 0x1abc:
		r = 5;
		break;
	case 0x1abb:
		r = 4;
		break;
	case 0x1b09:
		r = 0x11;
		break;
	}
	return r;
}
GAME_SECTION(func_00411A28) int m6703IconForType(int type)
{
	switch (type) {
	case 5:
		return 0x1096;
	case 3:
		return 0x1087;
	case 4:
		return 0x1089;
	case 7:
		return 0x108a;
	case 6:
		return 0x1098;
	}
	return -1;
}
GAME_SECTION(func_00411A80) int m6703ClassForType(int type)
{
	switch (type) {
	case 5:
		return 0x1abc;
	case 3:
		return 0x1abd;
	case 4:
		return 0x1abb;
	case 7:
		return 0x1aba;
	case 6:
		return 0x1ac1;
	}
	return -1;
}
GAME_SECTION(func_00411AD8) int m6703IconForClass(MobyInstance *m)
{
	update6703_t *pv = (update6703_t *)m->pVar;
	switch (m->oClass) {
	case 0x1aba:
		return 0x108a;
	case 0x1abb:
		return 0x1089;
	case 0x1abc:
		return 0x1096;
	case 0x1abd:
		return 0x1087;
	case 0x1abe:
		return 0x10a4;
	case 0x1abf:
		return 0x10a5;
	case 0x1ac0:
		return 0x10a7;
	case 0x1ac1:
		return 0x1098;
	case 0x1af2:
		return 0x1af3;
	case 0x1b09:
		return 0x1b0c;
	case 0x1b0a:
		return 0x1b0d;
	case 0x1b0b:
		return 0x1b0e;
	case 0x1f1e:
		return m6703IconForType(pv->randomWeapon);
	}
	return -1;
}
GAME_SECTION(func_00411C00) int m6703GetWeapon(MobyInstance *m)
{
	return m6703WeaponForClass(m->oClass);
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00411C20);
GAME_SECTION(func_00411D70) void m6703HandleEvent(MobyInstance *m, guberEvent_t *ev)
{
	update6703_t *pv = (update6703_t *)m->pVar;
	switch (ev->netEvent.eventID) {
	case 0:
		if (m->state == 1 || m->state == 2) {
			pv->scale = 0;
			m->modeBits &= ~0x1000;
			if (m->state == 1) {
				func_00413148(m, 0, 0);
			} else {
				m->modeBits |= 0x41;
				m->collData = 0;
				sound_KillByMoby(m, 1);
				MB_setState(m, 4, -1);
			}
			if (m6703IsRandomWeapon(m)) {
				u8 weapon;
				read(ev, (char *)&weapon, 1);
				pv->randomWeapon = weapon;
			}
			if (m6703HasWeapon(m) || m6703IsClass1b0b(m) || m6703IsRandomWeapon(m))
				func_00412DB8(m);
		}
		break;
	case 1: {
		u32 uid;
		Hero *h;
		read(ev, (char *)&uid, 4);
		h = GB_GetHeroFromUID(uid);
		if (m->state == 4 || m->state == 5)
			func_00413000(m, h);
		m->collData = 0;
		m->modeBits = (m->modeBits | 0x41) & ~0x1000;
		sound_KillByMoby(m, 1);
		m6703ReleaseItem(m);
		pv->unk_e4 = netTime[0];
		MB_setState(m, 6, -1);
		break;
	}
	case 2:
		m6703Activate(m, -1, 0);
		sound_LevelPlay(0x15, 0, m, 0);
		if (m6703IsHealth(m))
			func_00412DB8(m);
		break;
	}
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00411F60);
SAME_AS_BOOT(func_00412280, InitForCheats);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00412288);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00412A88);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00412DB8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00413000);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00413148);
SAME_AS_BOOT(func_00413528, func_00438C80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00413530);
SHARED(func_00413738, func_00413738);
GAME_SECTION(func_00413758) int m6898HasEvent0(MobyInstance *m)
{
	return FindEvent(m, 0, 0) != 0;
}
GAME_SECTION(func_00413780) int m6898HasEvent1(MobyInstance *m)
{
	return FindEvent(m, 1, 0) != 0;
}
GAME_SECTION(func_004137A8) int m6898HasEvent2(MobyInstance *m)
{
	return FindEvent(m, 2, 0) != 0;
}
GAME_SECTION(func_004137D0) void m6898SendEvent0(MobyInstance *m, int v)
{
	guberEvent_t *ev = CreateEvent(m, 0, 0, 0xfa);
	int x = v;
	write(ev, (char *)&x, 4);
}
SHARED(func_00413818, func_00413818);
GAME_SECTION(func_00413890) void m6898SendEvent2(MobyInstance *m)
{
	CreateEvent(m, 2, 0, 0xfa);
}
SHARED(func_004138B8, func_004138B8);
SHARED(func_00413A28, func_00413A28);
SHARED(func_00413B60, func_00413B60);
SHARED(func_00413C20, func_00413C20);
SHARED(func_00413F80, func_00413F80);
SHARED(func_00414178, func_00414178);
SHARED(UpdateMoby_6908__FP12MobyInstance, UpdateMoby_6908__FP12MobyInstance);
SAME_AS_BOOT(func_00414660, M6908_SpawnMoby);
SHARED(func_00414740, func_00414740);
SHARED(func_00414910, func_00414910);
SHARED(func_00414988, func_00414988);
SHARED(func_00414C08, func_00414C08);
SHARED(func_00414CF8, func_00414CF8);
SAME_AS_BOOT(func_00415018, M6908_Icon_Update);
SHARED(func_004150F8, func_004150F8);
SHARED(func_00415190, func_00415190);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00415280);
GAME_SECTION(func_00415B78) void m6967UpdateActive(MobyInstance *m)
{
	if (gameMode == 0) {
		update6967_t *pv = (update6967_t *)m->pVar;
		if (m6967CanCharge(m, WPN_IsShieldChargerActive()) && m6967State != 0x28) {
			GetMobyJointWorld(pv->pHero->pMoby, 10, pv->jointPos);
			func_00415C00(m);
			func_00415EA0(m);
			func_00416380(m);
		}
	}
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00415C00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00415EA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00416380);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00416798);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00416E38);
GAME_SECTION(func_00417010) s32 m6967CanCharge(MobyInstance *m, float charge)
{
	update6967_t *pv = (update6967_t *)m->pVar;
	if (charge <= 0.0f || pv->pHero->state == 0x31 || pv->pHero->stateType == 0x14 || pv->pHero->hitPoints <= 0.0f)
		return 0;
	return 1;
}
SHARED(func_00417078, func_00417078);

/* The slot starts with two words of the previous function's epilogue (D21 debris). */
JUNK_ASM(func_00417338, "addiu $sp, $sp, 0x10\nnop\n");
GAME_SECTION(func_00417338) u32 m7110Spawn(Guber *parent, vec3 *a, vec3 b, short oClass, int c, int d)
{
	guberEvent_t *ev = 0;
	u32 uid = CreateSpawned(oClass, 0x50, &ev, parent);
	if (ev) {
		write(ev, (char *)a, 12);
		write(ev, (char *)&b, 12);
		eventWrite<int>(ev, c);
		eventWrite<int>(ev, d);
	}
	return uid;
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00417410);
GAME_SECTION(func_004174A8) void *m7110GetSyncData(MobyInstance *m, int id, int *size)
{
	if (id == 0) {
		*size = 8;
		return m7110SyncData;
	}
	return 0;
}
GAME_SECTION(func_004174C8) int m7110QueryInterface(MobyInstance *m)
{
	int r = 0;
	mobyInterface266e_t *i = (mobyInterface266e_t *)MobyGetInterface(0x266e, 0, 0x18);
	if (i) {
		if (i->query)
			r = i->query(m);
	}
	return r;
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00417528);
GAME_SECTION(func_00417758) int m7110HasEvent0(MobyInstance *m)
{
	return FindEvent(m, 0, 0) != 0;
}
GAME_SECTION(func_00417780) void m7110SendEvent0(MobyInstance *m, int v)
{
	guberEvent_t *ev = CreateEvent(m, 0, 0, 0xfa);
	int x = v;
	write(ev, (char *)&x, 4);
}
GAME_SECTION(func_004177C8) int m7110HasEvent1(MobyInstance *m)
{
	return FindEvent(m, 1, 0) != 0;
}
GAME_SECTION(func_004177F0) void m7110SendEvent1(MobyInstance *m, int a, u8 b)
{
	guberEvent_t *ev = CreateEvent(m, 1, 0, 0);
	u8 v = a;
	write(ev, (char *)&v, 1);
	v = b;
	write(ev, (char *)&v, 1);
}
GAME_SECTION(func_00417860) int m7110HasEvent2(MobyInstance *m)
{
	return FindEvent(m, 2, 0) != 0;
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00417888);
GAME_SECTION(func_00417B40) int m7110HasEvent3(MobyInstance *m)
{
	return FindEvent(m, 3, 0) != 0;
}
GAME_SECTION(func_00417B68) void m7110SendEvent3(MobyInstance *m, vec3 *p)
{
	vec3 v = *p;
	guberEvent_t *ev = CreateEvent(m, 3, 0, 0xfa);
	write(ev, (char *)&v, 12);
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00417BB8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00418858);
SAME_AS_BOOT(func_00418CE0, InitForCheats);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_00418CE8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/unknown/0040cfb8", func_0041A048);
SAME_AS_BOOT(func_0041A2B0, SpawnMoby_7257);
SHARED(UpdateMoby_7257__FP12MobyInstance, UpdateMoby_7257__FP12MobyInstance);
SHARED(func_0041B270, func_0041B270);
SAME_AS_BOOT(func_0041B440, M7326_Init);
SAME_AS_BOOT(func_0041B888, M7326_SetColorsByType);
SAME_AS_BOOT(func_0041B9A8, M7326_SpawnSmoke);
SAME_AS_BOOT(func_0041BC88, M7326_SmokeCluster);
SAME_AS_BOOT(func_0041BE60, M7326_CollisionRockEffect);
SAME_AS_BOOT(func_0041C158, M7326_ConcreteEffectByPos);
SAME_AS_BOOT(UpdateMoby_7326__FP12MobyInstance, UpdateMoby_7326);
GAME_SECTION(func_0041C7D0) void *m7326GetSyncData(MobyInstance *m, int id, int *size)
{
	if (id == 0) {
		*size = 4;
		return &m7326SyncValue;
	}
	return 0;
}
SHARED(func_0041C7F0, func_0041C7F0);
SAME_AS_BOOT(func_0041C958, func_00459750);
SHARED(func_0041C960, func_0041C960);
SHARED(func_0041CA78, func_0041CA78);
SHARED(func_0041CB38, func_0041CB38);
SHARED(func_0041CEF0, func_0041CEF0);
SAME_AS_BOOT(func_0041D0F0, M9532_DamageSphere);
SAME_AS_BOOT(func_0041D1D8, M8076_Init);
SAME_AS_BOOT(func_0041D3E0, mode_creditsInit);
