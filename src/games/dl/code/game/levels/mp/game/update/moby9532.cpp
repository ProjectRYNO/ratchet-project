// Level image mp, .text piece game/update/moby9532 at 0x00441dd0 (0xe5b0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"
#include "levels/include/update/moby9532.h"

/* $gp data of the image (GAME_GP_DATA becomes a reference to the retail bytes). */
MobyInstance *D_00221960 __asm__("D_00221960") GAME_GP_DATA = 0;
s32 D_2219A8 __asm__("D_2219A8") GAME_GP_DATA = 0;
s32 D_2219B0 __asm__("D_2219B0") GAME_GP_DATA = 0;

SAME_AS_BOOT(SpawnMoby_9532, SpawnMoby_9532);
SHARED(func_00442350, func_00442350);
SHARED(func_004424D0, func_004424D0);

GAME_SECTION(func_004426C8) void m9532SpawnFx(void *a, void *b)
{
	func_0042E9F0(a, b, 12, 0x7f061827, 2.0f, 1.0f, 0.7f, 1.01f, 1.1f, 0.991f);
}

SHARED(func_00442730, func_00442730);
SHARED(func_00442CC0, func_00442CC0);
SHARED(func_00442D28, func_00442D28);

GAME_SECTION(func_00442EB0) void m9532UpdateFlicker(MobyInstance *pMoby)
{
	float *p = (float *)((char *)pMoby->pVar + 0x60);
	s32 i;
	for (i = 3; i >= 0; i--) {
		p[-4] += p[0];
		if (1.0f <= p[-4]) {
			p[-4] = 0;
			p[0] = MB_randRange(D_00221940[0], D_00221940[1]) * (1.0f / 60.0f);
			p[-8] = MB_randRange(D_00221948[0], D_00221948[1]);
		}
		p++;
	}
}

SHARED(func_00442F60, func_00442F60);
SHARED(func_00443118, func_00443118);
SHARED(UpdateMoby_9532__FP12MobyInstance, UpdateMoby_9532__FP12MobyInstance);
SAME_AS_BOOT(func_00443890, InitForCheats);

GAME_SECTION(func_00443898) void *m9732GetInterface(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (g_gameType != 1 || !D_00221960) return 0;
	if (id == 0) {
		*pSize = 0x14;
		return D_386050;
	}
	return 0;
}

GAME_SECTION(func_004438E0) s32 m9732PickCuboid(MobyInstance *pMoby)
{
	update9732_t *pVar = (update9732_t *)pMoby->pVar;
	s32 pick = 0;
	if (pVar->area != -1) {
		Area *pArea = &GameplayAreaList->areas[pVar->area];
		if (pArea->num_cuboids < 2) return 0;
		pick = MB_rand(pArea->num_cuboids);
		if (pVar->usedMask & (1 << pick)) {
			s32 found = 0;
			s32 i;
			for (i = pick + 1; i < pArea->num_cuboids && !found; i++) {
				if (!(pVar->usedMask & (1 << i))) {
					found = 1;
					pick = i;
				}
			}
			if (found) return pick;
			for (i = 0; i < pick && !found; i++) {
				if (!(pVar->usedMask & (1 << i))) {
					found = 1;
					pick = i;
				}
			}
			if (found) return pick;
			pVar->usedMask = 0;
			s32 tries = 4;
			while (pVar->index == pArea->cuboids[pick] && tries > 0) {
				tries--;
				pick = MB_rand(pArea->num_cuboids);
			}
		}
	}
	return pick;
}

GAME_SECTION(func_00443A68) s32 mpSoundDefIndex(s16 handle)
{
	s32 r = -1;
	if (handle < 0) return -1;
	SoundData *ch = sound_GetChannelFromHandle(handle);
	if (ch) r = ch->def_index;
	return r;
}

SAME_AS_BOOT(func_00443AB0, InitForCheats);

GAME_SECTION(func_00443AB8) bool m9732HasEvent0(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 0, false) != 0;
}

GAME_SECTION(func_00443AE0) void m9732SendState(MobyInstance *pMoby)
{
	guberEvent_t *ev = CreateEvent(pMoby, 0, 0, 0xfa);
	update9732_t *pVar = (update9732_t *)pMoby->pVar;
	if (ev) {
		s32 index = pVar->index;
		write(ev, (char *)&index, 4);
		s32 usedMask = pVar->usedMask;
		write(ev, (char *)&usedMask, 4);
	}
}

GAME_SECTION(func_00443B58) bool m9732IsEvent2Data(MobyInstance *pMoby, void *data)
{
	guberEvent_t *ev = FindEvent(pMoby, 2, false);
	return ev && ev->netEvent.netData == data;
}

GAME_SECTION(func_00443BA0) void m9732SendEvent2(MobyInstance *pMoby, s32 a, s32 b)
{
	guberEvent_t *ev = CreateEvent(pMoby, 2, 0, 0xfa);
	if (ev) {
		s32 x = a;
		write(ev, (char *)&x, 4);
		s32 y = b;
		write(ev, (char *)&y, 4);
	}
}

GAME_SECTION(func_00443C18) bool m9732IsEvent3Data(MobyInstance *pMoby, void *data)
{
	guberEvent_t *ev = FindEvent(pMoby, 3, false);
	return ev && ev->netEvent.netData == data;
}

GAME_SECTION(func_00443C60) void m9732SendEvent3(MobyInstance *pMoby, s32 a, s32 b)
{
	guberEvent_t *ev = CreateEvent(pMoby, 3, 0, 0xfa);
	if (ev) {
		s32 x = a;
		write(ev, (char *)&x, 4);
		s32 y = b;
		write(ev, (char *)&y, 4);
	}
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00443CD8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00443F20);
static inline void m9732Draw(MobyInstance *pMoby, update9732_t *pVar)
{
	RegisterDrawFunction(pRegistered_PostDraws, func_00444F20, pMoby);
	func_005145D8(pMoby, 0x12, pVar->team == 10 ? -1 : pVar->team);
}

static inline s32 m9732FirstUpdate(MobyInstance *pMoby)
{
	if ((pMoby->triggers ^ 1) & 1) {
		pMoby->triggers |= 1;
		return 1;
	}
	return 0;
}

GAME_SECTION(func_00444170) void m9732Update(MobyInstance *pMoby)
{
	update9732_t *pVar = (update9732_t *)pMoby->pVar;
	if (pMoby->state == 0) {
		if (!g_NW_GameOptions->gameFlags[0x13]) {
			D_00221960 = 0;
			DeleteMoby(pMoby);
			return;
		}
		if (!func_004443E8(pMoby, pVar)) return;
	}
	pVar->team = 10;
	switch (pMoby->state) {
	case 1:
		return;
	case 2:
		if (m9732FirstUpdate(pMoby)) sound_MobyPlay(2, 0, pMoby);
		pVar->fade += 0.008333334f;
		if (pVar->fade >= 1.0f) {
			pVar->fade = 1.0f;
			MB_setState(pMoby, 4, -1);
		}
		m9732Draw(pMoby, pVar);
		return;
	case 3:
		if (m9732FirstUpdate(pMoby)) {
			if (g_NW_GameOptions->gameFlags[0x2c]) Help_QueueMessageOnce(0x2f6c, 0x64d, 2);
			sound_MobyPlay(3, 0, pMoby);
		}
		pVar->fade -= 0.0058333334f;
		if (pVar->fade <= 0.0f) {
			pVar->fade = 0.0f;
			MB_setState(pMoby, 1, -1);
			m9732SetValueColor(pMoby);
			if (g_NW_GameOptions->gameFlags[0x2c]) Help_QueueMessageRepeat(0x29af, 0x326, 0x258, 2);
		} else {
			func_00444890(pMoby);
		}
		if (pMoby->state == 1) return;
		m9732Draw(pMoby, pVar);
		return;
	case 4:
		func_00444890(pMoby);
		m9732Draw(pMoby, pVar);
		return;
	default:
		return;
	}
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_004443E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_004447E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00444890);

GAME_SECTION(func_00444F00) void m9732SetValueColor(MobyInstance *pMoby)
{
	s32 *v = (s32 *)pMoby->pVar;
	s32 c = D_003980C0[0] | 0x1f000000;
	v[0x68 / 4] = c;
	__asm__ volatile("" : : : "memory");
	v[0x6c / 4] = c;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00444F20);

GAME_SECTION(func_00445648) bool m9732InRange(void)
{
	MobyInstance *g = D_00221960;
	if (!g) return 0;
	update9732_t *pVar = (update9732_t *)g->pVar;
	if (pVar->index < 0) return 0;
	return IsDrawOK(&FXUtil, &g->pos, 40.0f, pVar->radius) != -1;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_004456A0);

GAME_SECTION(func_00445800) s32 m9732GetValue(void)
{
	MobyInstance *g = D_00221960;
	if (!g) return 0;
	register update9732_t *pVar __asm__("$3") = (update9732_t *)g->pVar;
	return pVar->value;
}

GAME_SECTION(func_00445820) s32 m9732CameraFade(void)
{
	MobyInstance *g = D_00221960;
	if (!g) return 0;
	s128 saved[2];
	register s128 gpos __asm__("vf3") = g->pos.v;
	register s128 one __asm__("vf2");
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
	register s128 d __asm__("vf1") = Camera.pos.v;
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(d) : "j"(gpos));
	update9732_t *pVar = (update9732_t *)g->pVar;
	VU0_OP("vmul.xyzw %0, %0, %0" : "+j"(d));
	int acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(d));
	VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(d), "l"(acc));
	int q;
	VU0_OP("vsqrt Q, %1x" : "=h"(q) : "j"(one));
	saved[0] = one;
	VU0_OP("vwaitq\n\tvaddq.x %0, vf0, Q" : "=j"(d) : "h"(q));
	register float t __asm__("$f3");
	__asm__ volatile("li.s %0, %1" : "=f"(t) : "F"(32.0f));
	saved[1] = d;
	register s32 bits __asm__("$2");
	VU0_OP("qmfc2.ni %0, %1" : "=r"(bits) : "j"(d));
	float dist;
	__asm__("mtc1 %1, %0" : "=f"(dist) : "r"(bits));
	float x = dist - pVar->radius;
	if (x < t) t = 1.0f;
	else t = 1.0f - ((x - t) * 0.125f <? 1.0f >? 0.0f);
	return Lerp(0, 0x28, pVar->fade * t);
}

GAME_SECTION(func_004458F8) s32 m9732GetSize(void)
{
	MobyInstance *g = D_00221960;
	if (!g) return 0;
	update9732_t *pVar = (update9732_t *)g->pVar;
	return pVar->index >= 0 ? 0x90 : 0;
}

GAME_SECTION(func_00445920) MobyInstance *m9758Spawn(vec4 pos, s32 owner)
{
	MobyInstance *pMoby = CreateMoby(0x261e, 0x80);
	if (pMoby) {
		update9758_t *pVar = (update9758_t *)pMoby->pVar;
		MB_SpawnInit(pMoby, 0);
		m9758ClearSlots(pMoby);
		pMoby->pos = pos;
		pVar->owner = owner;
		pVar->radius = 10.0f;
	}
	return pMoby;
}

GAME_SECTION(func_004459A8) s32 mpCallWithMobyIndex(MobyInstance *pMoby, MobyInstance *target)
{
	s32 r = 0;
	s32 i = 0;
	MobyInstance *it;
	for (it = MobyInstances; it != MobyInstanceEnd; i++, it++) {
		if (it == target) {
			r = m9758AddSlot(pMoby, i);
			break;
		}
	}
	return r;
}

GAME_SECTION(func_00445A00) void m9758SetTeam(MobyInstance *pMoby, s32 team)
{
	s32 *slot = ((update9758_t *)pMoby->pVar)->slots;
	s32 i;
	for (i = 15; i >= 0; slot++, i--) {
		if (*slot == -1) continue;
		MobyInstance *m = &MobyInstances[*slot];
		if (!m) continue;
		if (m->oClass == 0x261f) {
			m9759Interface_t *pIface = (m9759Interface_t *)MobyGetInterface(0x261f, 0, 0x18);
			if (pIface && pIface->setTeam) pIface->setTeam(m, team);
		} else if (m->oClass == 0x2628) {
			m9768Interface_t *pIface = (m9768Interface_t *)MobyGetInterface(0x2628, 0, 0x20);
			if (pIface && pIface->setCount) pIface->setCount(m, team);
		} else if (m->modeBits2 & 0x8000) {
			m->modeBits2 = (m->modeBits2 & 0x87ff) | (team << 11);
		}
	}
}
GAME_SECTION(func_00445B18) void m9758HideChildren(MobyInstance *pMoby, s32 oClass)
{
	s32 *slot = ((update9758_t *)pMoby->pVar)->slots;
	s32 i;
	for (i = 15; i >= 0; slot++, i--) {
		if (*slot == -1) continue;
		MobyInstance *m = &MobyInstances[*slot];
		if (oClass && m->oClass != oClass) continue;
		if (m->oClass == 0x261f) {
			m9759Interface_t *pIface = (m9759Interface_t *)MobyGetInterface(0x261f, 0, 0x18);
			if (pIface && pIface->hideAll) pIface->hideAll(m);
		} else if (m->oClass == 0x2628) {
			m9768Interface_t *pIface = (m9768Interface_t *)MobyGetInterface(0x2628, 0, 0x20);
			if (pIface && pIface->stop) pIface->stop(m);
		} else {
			m->collData = 0;
			m->modeBits = (m->modeBits | 0x41) & ~0x1000;
			sound_KillByMoby(m, 1);
		}
	}
}
GAME_SECTION(func_00445C30) void m9758ShowChildren(MobyInstance *pMoby, s32 oClass)
{
	s32 *slot = ((update9758_t *)pMoby->pVar)->slots;
	s32 i;
	for (i = 15; i >= 0; slot++, i--) {
		if (*slot == -1) continue;
		MobyInstance *m = &MobyInstances[*slot];
		if (oClass && m->oClass != oClass) continue;
		if (m->oClass == 0x261f) {
			m9759Interface_t *pIface = (m9759Interface_t *)MobyGetInterface(0x261f, 0, 0x18);
			if (pIface && pIface->showAll) pIface->showAll(m);
		} else if (m->oClass == 0x2628) {
			m9768Interface_t *pIface = (m9768Interface_t *)MobyGetInterface(0x2628, 0, 0x20);
			if (pIface && pIface->reset) pIface->reset(m);
		} else {
			m->modeBits &= ~0x41;
			m->modeBits |= m->pClass->mode_bits & 0x1000;
			m->collData = (int *)m->pClass->collision;
		}
	}
}

GAME_SECTION(func_00445D50) void *m9758GetInterface(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0) {
		*pSize = 0x14;
		return D_386070;
	}
	return 0;
}

GAME_SECTION(func_00445D70) void m9758ClearSlots(MobyInstance *pMoby)
{
	update9758_t *pVar = (update9758_t *)pMoby->pVar;
	s32 i;
	for (i = 15; i >= 0; i--) pVar->slots[i] = -1;
}

GAME_SECTION(func_00445DA0) s32 m9758AddSlot(MobyInstance *pMoby, s32 x)
{
	update9758_t *pVar = (update9758_t *)pMoby->pVar;
	s32 r = 0;
	s32 freeSlot = -1;
	s32 i;
	for (i = 0; i < 16; i++) {
		if (pVar->slots[i] == x) return 1;
		if (pVar->slots[i] == -1 && freeSlot == -1) freeSlot = i;
	}
	if (freeSlot != -1) {
		r = 1;
		pVar->slots[freeSlot] = x;
	}
	return r;
}

GAME_SECTION(func_00445E10) s32 m9758Emit(MobyInstance *pMoby, s32 owner)
{
	register s32 count __asm__("$17") = 0;
	register s32 i __asm__("$18") = 0;
	MobyInstance *it;
	for (it = MobyInstances; it != MobyInstanceEnd; it++, i++) {
		if (it) {
			register s32 v __asm__("$3");
			if (it->oClass == 0x261f) v = ((s32 *)it->pVar)[0x80 / 4];
			else if (it->oClass == 0x2628) v = ((s32 *)it->pVar)[0];
			else continue;
			__asm__("" : "+r"(v));
			if (v == owner) {
				m9758AddSlot(pMoby, i);
				count++;
			}
		}
	}
	return count;
}

GAME_SECTION(func_00445EE8) void m9758Update(MobyInstance *pMoby)
{
	update9758_t *pVar = (update9758_t *)pMoby->pVar;
	switch (pMoby->state) {
	case 0:
		if (!g_NW_GameOptions->gameFlags[9] && !g_NW_GameOptions->gameFlags[0x2f]) {
			DeleteMoby(pMoby);
			return;
		}
		pMoby->updateDist = 0xff;
		MB_setState(pMoby, 1, -1);
		break;
	case 1:
		if (FastDecTimer(pVar->radius)) {
			m9758Emit(pMoby, pVar->owner);
			pVar->radius = 10.0f;
		}
		break;
	}
}

GAME_SECTION(func_00445FA8) s32 m9758ModeBits(s32 mode)
{
	switch (mode) {
	case 0: return 1;
	case 1: return 3;
	case 2: return 7;
	case 3: return 5;
	}
	return 0;
}

GAME_SECTION(func_00446010) s32 mpGetTeamOrNone(s32 *p)
{
	s32 v = p[0x2318 / 4];
	s32 r = -1;
	if (v != 1) {
		if (v != 13) r = v;
	}
	return r;
}

GAME_SECTION(func_00446030) s32 m9759Spawn(Guber *pParent, vec4 *pos, s32 a, s32 b, s32 c, s32 d)
{
	guberEvent_t *ev = 0;
	s32 r = CreateSpawned(0x261f, 0x90, &ev, pParent);
	if (ev) {
		write(ev, (char *)pos, 12);
		s32 x = a;
		write(ev, (char *)&x, 4);
		s32 y = b;
		write(ev, (char *)&y, 4);
		s32 z = c;
		write(ev, (char *)&z, 4);
		s32 w = d;
		write(ev, (char *)&w, 4);
	}
	return r;
}

GAME_SECTION(func_00446110) void m9759SetMode(MobyInstance *pMoby, s32 mode)
{
	s32 *p = (s32 *)pMoby->pVar;
	p[0x78 / 4] = 30;
	p[0] = mode;
	if (mode == 1) p[0x78 / 4] = 60;
	else if (mode == 2) p[0x78 / 4] = 60;
	p[0x78 / 4] = p[0x78 / 4] * 1000;
}

GAME_SECTION(func_00446150) void m9759SetPair(MobyInstance *pMoby, s32 a, s32 b)
{
	s32 *p = (s32 *)pMoby->pVar;
	if (p[0x18 / 4]) m9759DeleteChildren(pMoby);
	p[0x10 / 4] = a;
	p[0x14 / 4] = b;
}

static inline s32 m9759ColorKey(u8 team)
{
	return D_3980C8[team].key;
}

static inline s32 m9759ColorValue(u8 team)
{
	return D_3980C8[team].value;
}

static inline void m9759SetTeamBits(MobyInstance *pMoby, u8 team)
{
	pMoby->modeBits2 = (pMoby->modeBits2 & 0x87ff) | (team << 11);
}

GAME_SECTION(func_004461A0) void m9759SetTeam(MobyInstance *pMoby, s32 team)
{
	u8 *p = (u8 *)pMoby->pVar;
	if (p[0x74] != team) {
		p[0x74] = team;
		((s32 *)p)[0x7c / 4] = 0;
		((s32 *)p)[0x8 / 4] = m9759ColorKey(p[0x74]);
		((s32 *)p)[0xc / 4] = m9759ColorValue(p[0x74]);
		m9759SetTeamBits(pMoby, p[0x74]);
	}
}

GAME_SECTION(func_00446208) void m9759HideAll(MobyInstance *pMoby)
{
	MobyInstance **p = (MobyInstance **)pMoby->pVar;
	if (p[0x18 / 4]) {
		p[0x18 / 4]->modeBits |= 0x41;
		p[0x18 / 4]->modeBits &= ~0x1000;
		p[0x18 / 4]->collData = 0;
		sound_KillByMoby(p[0x18 / 4], 1);
	}
	if (p[0x1c / 4]) {
		p[0x1c / 4]->modeBits |= 0x41;
		p[0x1c / 4]->modeBits &= ~0x1000;
		p[0x1c / 4]->collData = 0;
		sound_KillByMoby(p[0x1c / 4], 1);
	}
	pMoby->modeBits |= 0x41;
	pMoby->modeBits &= ~0x1000;
	pMoby->collData = 0;
	sound_KillByMoby(pMoby, 1);
}

GAME_SECTION(func_004462C8) void m9759ShowAll(MobyInstance *pMoby)
{
	MobyInstance **p = (MobyInstance **)pMoby->pVar;
	if (p[0x18 / 4]) {
		p[0x18 / 4]->modeBits &= ~0x41;
		p[0x18 / 4]->modeBits |= p[0x18 / 4]->pClass->mode_bits & 0x1000;
		p[0x18 / 4]->collData = (int *)p[0x18 / 4]->pClass->collision;
	}
	if (p[0x1c / 4]) {
		p[0x1c / 4]->modeBits &= ~0x41;
		p[0x1c / 4]->modeBits |= p[0x1c / 4]->pClass->mode_bits & 0x1000;
		p[0x1c / 4]->collData = (int *)p[0x1c / 4]->pClass->collision;
	}
	pMoby->modeBits &= ~0x41;
	pMoby->modeBits |= pMoby->pClass->mode_bits & 0x1000;
	pMoby->collData = (int *)pMoby->pClass->collision;
}

GAME_SECTION(func_00446388) void *m9759GetInterface(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0) {
		*pSize = 0x18;
		return D_386088;
	}
	return 0;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_004463A8);

GAME_SECTION(func_00446418) s32 m9759LookupValue(s32 key)
{
	s32 r = 0;
	s32 i;
	for (i = 0; i < 17; i++) {
		if (D_3860A0[i].key == key) {
			r = D_3860A0[i].value;
			break;
		}
	}
	return r;
}

SAME_AS_BOOT(func_00446478, CS_BallsType_Move);

GAME_SECTION(func_00446480) bool m9759IsSpecialClass(s32 oClass)
{
	s32 r = 0;
	switch (oClass) {
	case 0x1b0c:
	case 0x1bdd:
	case 0x1bde:
		r = 1;
	}
	return r;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_004464B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00446500);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00446848);

GAME_SECTION(func_00446BC8) bool m9759HasEvent3(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 3, false) != 0;
}

GAME_SECTION(func_00446BF0) void m9759SendEvent3(MobyInstance *pMoby, s32 a, s32 b)
{
	guberEvent_t *ev = CreateEvent(pMoby, 3, 0, 0);
	if (ev) {
		s32 x = a;
		write(ev, (char *)&x, 4);
		s32 y = b;
		write(ev, (char *)&y, 4);
	}
}

GAME_SECTION(func_00446C68) bool m9759HasEvent0(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 0, false) != 0;
}

GAME_SECTION(func_00446C90) void m9759SendEvent0(MobyInstance *pMoby, s32 a, s32 b)
{
	guberEvent_t *ev = CreateEvent(pMoby, 0, 0, 0);
	if (ev) {
		s32 x = a;
		write(ev, (char *)&x, 4);
		s32 y = b;
		write(ev, (char *)&y, 4);
	}
}

GAME_SECTION(func_00446D08) bool m9759HasEvent1(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 1, false) != 0;
}

GAME_SECTION(func_00446D30) void m9759SendEvent1(MobyInstance *pMoby, s32 a, s32 b, s32 c)
{
	guberEvent_t *ev = CreateEvent(pMoby, 1, 0, 0xfa);
	if (ev) {
		s32 x = a;
		write(ev, (char *)&x, 4);
		s32 y = b;
		write(ev, (char *)&y, 4);
		s32 z = c;
		write(ev, (char *)&z, 4);
	}
}

GAME_SECTION(func_00446DC8) bool m9759HasEvent2(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 2, false) != 0;
}

GAME_SECTION(func_00446DF0) void m9759SendEvent2(MobyInstance *pMoby, s32 a, s32 b)
{
	guberEvent_t *ev = CreateEvent(pMoby, 2, 0, 0xfa);
	if (ev) {
		s32 x = a;
		write(ev, (char *)&x, 4);
		s32 y = b;
		write(ev, (char *)&y, 4);
	}
}

SAME_AS_BOOT(func_00446E68, InitForCheats);
GAME_SECTION(func_00446E70) s32 m9759PickWeapon(s32 exclude)
{
	s32 key = 0;
	s32 count = 9;
	s32 i;
	if (!g_NW_GameOptions->gameFlags[0x21]) count = 8;
	for (i = 0; i < 16; i++) {
		key = D_386128[MB_rand(count)];
		if (GB_IsWeaponEnabled(m9759LookupValue(key)) && key != exclude) break;
		key = 0;
	}
	if (!key) {
		s32 j;
		for (j = 0; j < count; j++) {
			key = D_386128[j];
			if (GB_IsWeaponEnabled(m9759LookupValue(key)) && key != exclude) break;
			key = 0;
		}
	}
	return key ? key : exclude;
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00446F80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00447268);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00447718);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00447E90);
GAME_SECTION(func_004484C8) void m9759AttachWeapon(MobyInstance *pMoby)
{
	MobyInstance **p = (MobyInstance **)pMoby->pVar;
	MobyInstance *pHolder = p[0x18 / 4];
	if (!pHolder) return;
	s32 weapon = m9759LookupValue(((s32 *)p)[0x10 / 4]);
	if (!weapon) return;
	if (pHolder->oClass == 0x2106) {
		if (p[0x1c / 4]) DeleteMoby(p[0x1c / 4]);
		p[0x1c / 4] = CreateMoby(0x210b, 0);
		if (p[0x1c / 4]) {
			p[0x1c / 4]->lod_trans = 0;
			p[0x1c / 4]->lod_trans2 = 10;
			MB_SpawnInit(p[0x1c / 4], pHolder);
			p[0x1c / 4]->lights = pHolder->lights;
			if (pHolder->pVar) ((MobyInstance **)pHolder->pVar)[0x33c / 4] = p[0x1c / 4];
			p[0x1c / 4]->scale = p[0x1c / 4]->pClass->gScale * 1.6500001f;
			MB_AttachMobyToJoint(pHolder, p[0x1c / 4], 1, 0);
		}
	}
	BangelizeWeapons(pHolder, weapon, 0);
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_004485D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00448810);

GAME_SECTION(func_004489F0) void m9759DeleteChildren(MobyInstance *pMoby)
{
	MobyInstance **p = (MobyInstance **)pMoby->pVar;
	if (p[0x18 / 4]) DeleteMoby(p[0x18 / 4]);
	p[0x18 / 4] = 0;
	if (p[0x1c / 4]) DeleteMoby(p[0x1c / 4]);
	p[0x1c / 4] = 0;
	p[0x84 / 4] = 0;
}

GAME_SECTION(func_00448A40) s32 m9768Spawn(Guber *pParent, vec4 *pos, s32 c, float a, float b)
{
	guberEvent_t *ev = 0;
	s32 r = CreateSpawned(0x2628, 0x40, &ev, pParent);
	if (ev) {
		write(ev, (char *)pos, 12);
		float x = a;
		write(ev, (char *)&x, 4);
		s32 y = c;
		write(ev, (char *)&y, 4);
		float z = b;
		write(ev, (char *)&z, 4);
	}
	return r;
}

GAME_SECTION(func_00448B00) void m9768SetCount(MobyInstance *pMoby, s32 count)
{
	s32 *v = (s32 *)pMoby->pVar;
	if (v) v[7] = count;
}

GAME_SECTION(func_00448B18) s32 m9768GetCount(MobyInstance *pMoby)
{
	s32 *v = (s32 *)pMoby->pVar;
	if (v) return v[7];
	return 10;
}

GAME_SECTION(func_00448B38) void m9768Stop(MobyInstance *pMoby)
{
	if (pMoby->pVar && pMoby->state != 0 && pMoby->state != 3 && pMoby->state != 4) MB_setState(pMoby, 3, -1);
}

GAME_SECTION(func_00448B80) void m9768Reset(MobyInstance *pMoby)
{
	s32 *p = (s32 *)pMoby->pVar;
	if (!p) return;
	if (pMoby->state == 3 || pMoby->state == 4) {
		p[0x10 / 4] = -1;
		p[0x1c / 4] = 10;
		p[0x3c / 4] = 0;
	}
	if (pMoby->modeBits & 1) {
		pMoby->modeBits &= ~0x41;
		if (pMoby->state != 1) MB_setState(pMoby, 1, -1);
	}
}

GAME_SECTION(func_00448BF8) void m9768EnableChildCollision(MobyInstance *pMoby)
{
	s32 *v = (s32 *)pMoby->pVar;
	if (v) {
		MobyInstance *child = (MobyInstance *)v[0x30 / 4];
		if (child) child->collData = (int *)child->pClass->collision;
	}
}

GAME_SECTION(func_00448C28) void m9768DisableChildCollision(MobyInstance *pMoby)
{
	s32 *v = (s32 *)pMoby->pVar;
	if (v) {
		MobyInstance *child = (MobyInstance *)v[0x30 / 4];
		if (child) child->collData = 0;
	}
}

GAME_SECTION(func_00448C48) void m9768EnsureEvent0(MobyInstance *pMoby)
{
	if (!m9768HasEvent0(pMoby)) m9768CreateEvent0(pMoby);
}

GAME_SECTION(func_00448C80) void *m9768GetInterface(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0) {
		*pSize = 0x20;
		return D_386170;
	}
	return 0;
}

GAME_SECTION(func_00448CA0) void m9768Init(MobyInstance *pMoby)
{
	s32 *p = (s32 *)pMoby->pVar;
	p[0x10 / 4] = -1;
	p[0x1c / 4] = 10;
	((float *)p)[0x18 / 4] = 1.0f;
	((float *)p)[0x04 / 4] = 2.0f;
	p[0x3c / 4] = 0;
	/* Fake match: the volatile read, asm load and asm copy keep these out of delay slots, as retail shows. */
	register s32 bits __asm__("$3");
	if (Level == 0x29 || Level == 0x3d) {
		float z = ((volatile float *)&pMoby->pos)[2];
		Guber *g = GetObject((u32)p[0]);
		MobyInstance *m;
		if (g) m = ((MobyInstance *(**)(Guber *))g->__vtable)[4](g);
		else m = 0;
		if (m) __asm__("lwc1 %0, 0x18(%1)" : "=f"(z) : "r"(m));
		FLOAT_BITS_REG(bits, z);
	} else {
		FLOAT_BITS_REG(bits, GetGroundZ(pMoby->pos.v, 0, 1.0f, 0, 32.0f));
	}
	register s32 zBits __asm__("$2");
	__asm__("move %0, %1" : "=r"(zBits) : "r"(bits));
	s128 v = pMoby->pos.v;
	register s128 tmp __asm__("vf2");
	tmp = vecFromBitsFree(zBits);
	VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(v) : "j"(tmp));
	pMoby->pos.v = v;
	__asm__ volatile("" : : : "memory");
	s32 ff = 0xff;
	pMoby->state = 0;
	pMoby->drawDist = ff;
	pMoby->updateDist = ff;
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00448DA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00448F00);
SAME_AS_BOOT(func_00449080, M4265_BsphereCheck);

GAME_SECTION(func_004490C8) bool m9768HasEvent0(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 0, false) != 0;
}

GAME_SECTION(func_004490F0) void m9768CreateEvent0(MobyInstance *pMoby)
{
	CreateEvent(pMoby, 0, 0, 0xfa);
}

SAME_AS_BOOT(func_00449118, InitForCheats);
SAME_AS_BOOT(func_00449120, GetCurrentFrameRate);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00449128);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00449230);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00449608);

GAME_SECTION(func_00449850) void m9768Activate9819(MobyInstance *pMoby)
{
	m9819Interface_t *pIface = (m9819Interface_t *)MobyGetInterface(0x265b, 0, 0x14);
	if (pIface && pIface->activate) pIface->activate(pMoby);
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_004498A0);
SHARED(func_00449AB8, func_00449AB8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_00449BD8);
SHARED(func_00449E18, func_00449E18);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044A100);
SHARED(func_0044A3D8, func_0044A3D8);

GAME_SECTION(func_0044A8F8) void m9771SetScale(MobyInstance *pMoby)
{
	float s = ((u8 *)pMoby->pVar)[0xf6] / 15.0f;
	func_00449E18(pMoby, s, s);
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044A938);
SAME_AS_BOOT(func_0044AC08, TransitionSpace_UpdateMobySpace);
SHARED(func_0044AC38, func_0044AC38);
SHARED(func_0044B1A0, func_0044B1A0);
SHARED(func_0044B448, func_0044B448);
SHARED(func_0044B7C8, func_0044B7C8);
SHARED(func_0044BBF8, func_0044BBF8);
SHARED(func_0044BCB0, func_0044BCB0);
SHARED(func_0044C490, func_0044C490);

GAME_SECTION(func_0044C630) void m9819ClearList(void)
{
	s32 i;
	for (i = 63; i >= 0; i--) D_00379F60[i] = 0;
}

GAME_SECTION(func_0044C660) bool m9819AddToList(s32 x)
{
	s32 r = 0;
	s32 i;
	for (i = 0; i < 64; i++) {
		if (D_00379F60[i] == 0) {
			D_00379F60[i] = x;
			r = 1;
			break;
		}
	}
	return r;
}

GAME_SECTION(func_0044C6C0) bool m9819RemoveFromList(s32 x)
{
	s32 r = 0;
	s32 i;
	for (i = 0; i < 64; i++) {
		if (D_00379F60[i] == x) {
			D_00379F60[i] = 0;
			r = 1;
			break;
		}
	}
	return r;
}

GAME_SECTION(func_0044C720) void m9768EnableCollisionExcept(s32 count)
{
	m9768Interface_t *pIface = (m9768Interface_t *)MobyGetInterface(0x2628, 0, 0x20);
	if (!pIface || !pIface->getCount) return;
	s32 i;
	for (i = 0; i < 0x40; i++) {
		MobyInstance *m = ((MobyInstance **)D_00379F60)[i];
		if (!m) continue;
		if ((*(u64 *)&m->updateDist & 0x104100000000) == 0x4100000000 && !m->collData) continue;
		if (m->oClass != 0x2628) continue;
		if (count == -1 || pIface->getCount(m) != count) pIface->enableChildCollision(m);
	}
}
GAME_SECTION(func_0044C830) void m9768DisableCollisionExcept(s32 count)
{
	m9768Interface_t *pIface = (m9768Interface_t *)MobyGetInterface(0x2628, 0, 0x20);
	if (!pIface || !pIface->getCount) return;
	s32 i;
	for (i = 0; i < 0x40; i++) {
		MobyInstance *m = ((MobyInstance **)D_00379F60)[i];
		if (!m) continue;
		if ((*(u64 *)&m->updateDist & 0x104100000000) == 0x4100000000 && !m->collData) continue;
		if (m->oClass != 0x2628) continue;
		if (count == -1 || pIface->getCount(m) != count) pIface->disableChildCollision(m);
	}
}

GAME_SECTION(func_0044C940) void *m9819GetInterface(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0) {
		*pSize = 0x14;
		return D_3863F8;
	}
	return 0;
}

GAME_SECTION(func_0044C960) void *m10094GetInterface(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0) {
		*pSize = 4;
		return &D_2219A8;
	}
	return 0;
}

SHARED(func_0044C980, func_0044C980);
SHARED(func_0044CE90, func_0044CE90);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044D0B0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044D3E8);

GAME_SECTION(func_0044D708) void m10110CheckRange(MobyInstance *pMoby)
{
	float *p = (float *)pMoby->pVar;
	if (p) {
		if (IsDrawOK(&FXUtil, (vec4 *)(p + 8), pMoby->drawDist, p[3] + p[3]) != -1) func_0044D0B0(pMoby, p[2]);
	}
}

GAME_SECTION(func_0044D778) void m10110CheckRangeOn(MobyInstance *pMoby)
{
	float *p = (float *)pMoby->pVar;
	if (p) {
		if (IsDrawOK(&FXUtil, (vec4 *)(p + 8), pMoby->drawDist, p[3] + p[3]) != -1) {
			func_0044D0B0(pMoby, 1.0f);
			func_0044D3E8(pMoby, p[2], 0.0f);
		}
	}
}

GAME_SECTION(func_0044D800) void m10110CheckRangeFull(MobyInstance *pMoby)
{
	float *p = (float *)pMoby->pVar;
	if (p) {
		if (IsDrawOK(&FXUtil, (vec4 *)(p + 8), pMoby->drawDist, p[3] + p[3]) != -1) {
			func_0044D0B0(pMoby, 1.0f);
			func_0044D3E8(pMoby, 1.0f, p[2]);
		}
	}
}

GAME_SECTION(func_0044D890) void m10110CheckRangeInv(MobyInstance *pMoby)
{
	float *p = (float *)pMoby->pVar;
	if (p) {
		if (IsDrawOK(&FXUtil, (vec4 *)(p + 8), pMoby->drawDist, p[3] + p[3]) != -1) func_0044D0B0(pMoby, 1.0f - p[2]);
	}
}

GAME_SECTION(func_0044D908) void *m10110GetInterface(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0) {
		*pSize = 4;
		return &D_2219B0;
	}
	return 0;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044D928);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044DC18);
/* Not byte-exact yet: 2 instruction words differ from retail (register choice for the g_LocalHero high half and j at the sheep check). */
GAME_SECTION(func_0044DDA0) void mpKillTouching(MobyInstance *pMoby)
{
	register s32 count __asm__("$20") = CollMobysSphere_Fix(pMoby->pos, ((float *)pMoby->pVar)[0xc / 4], 1, pMoby, 0);
	__asm__("" : "+r"(count));
	if (!count) return;
	s32 i;
	for (i = 0; i < count; i++) {
		if (GB_IsMobyAHero(CollMobyList[i])) {
			Guber *pObj = GetObject(CollMobyList[i]);
			Hero *hero = 0;
			if (pObj && ((pObj->UID & kGidObjectTypeMask) >> kGidObjectTypeShift) == 0) hero = (Hero *)pObj;
			if (hero && hero->isLocal) {
				hero->timers.armorLevelTimer = 0;
				DecHitPoints(hero, hero->maxHP);
			}
			continue;
		}
		if (CollMobyList[i]->oClass == 0xe7d) {
			register s32 found __asm__("$9") = 0;
			LocalHero *hero = g_LocalHero;
			s32 j = 0;
			goto test;
		next:
			j++;
			hero = &g_LocalHero[j];
		test:
			if (j < *gNumLocalHeroes) {
				if (hero->pSheepMoby != CollMobyList[i]) goto next;
				hero->timers.armorLevelTimer = 0;
				DecHitPoints(hero, hero->maxHP);
				found = 1;
				__asm__("" : "+r"(found));
			}
			if (found) continue;
		}
		VehicleBase *v = GB_GetVehicleFromMoby(CollMobyList[i]);
		if (!v || v->pMoby->subState) continue;
		if ((v->pDriver && v->pDriver->isLocal) || (v->pPassenger && v->pPassenger->isLocal) || (!v->pDriver && !v->pPassenger && g_nwInfo.SessionMaster)) {
			v->hitPoints = 0;
			GB_VehicleSendMessage(v, 0xffffffff, 7, -1);
		}
	}
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044DFC8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby9532", func_0044E300);

GAME_SECTION(func_0044E620) void m6529CheckRange(MobyInstance *pMoby)
{
	float *p = (float *)pMoby->pVar;
	if (p) {
		if (IsDrawOK(&FXUtil, (vec4 *)(p + 8), pMoby->drawDist, p[1] + p[1]) != -1) func_0044DFC8(pMoby, p[0]);
	}
}

GAME_SECTION(func_0044E690) void m6529CheckRangeOn(MobyInstance *pMoby)
{
	float *p = (float *)pMoby->pVar;
	if (p) {
		if (IsDrawOK(&FXUtil, (vec4 *)(p + 8), pMoby->drawDist, p[1] + p[1]) != -1) {
			func_0044DFC8(pMoby, 1.0f);
			func_0044E300(pMoby, p[0], 0.0f);
		}
	}
}

GAME_SECTION(func_0044E718) void m6529CheckRangeFull(MobyInstance *pMoby)
{
	float *p = (float *)pMoby->pVar;
	if (p) {
		if (IsDrawOK(&FXUtil, (vec4 *)(p + 8), pMoby->drawDist, p[1] + p[1]) != -1) {
			func_0044DFC8(pMoby, 1.0f);
			func_0044E300(pMoby, 1.0f, p[0]);
		}
	}
}

GAME_SECTION(func_0044E7A8) void m6529CheckRangeInv(MobyInstance *pMoby)
{
	float *p = (float *)pMoby->pVar;
	if (p) {
		if (IsDrawOK(&FXUtil, (vec4 *)(p + 8), pMoby->drawDist, p[1] + p[1]) != -1) func_0044DFC8(pMoby, 1.0f - p[0]);
	}
}

SHARED(func_0044E820, func_0044E820);
SHARED(func_0044E898, func_0044E898);
SHARED(func_0044F2F0, func_0044F2F0);
SHARED(func_0044F888, func_0044F888);
SHARED(func_0044F900, func_0044F900);
SHARED(func_0044FA00, func_0044FA00);
SHARED(func_0044FC08, func_0044FC08);
SHARED(func_00450080, func_00450080);
SHARED(func_00450098, func_00450098);
SHARED(func_00450210, func_00450210);
SHARED(func_00450228, func_00450228);
