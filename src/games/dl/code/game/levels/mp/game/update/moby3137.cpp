// Level image mp, .text piece game/update/moby3137 at 0x003b0180 (0xf3b0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"
#include "levels/include/update/moby3137.h"

/* $gp data of the image (GAME_GP_DATA becomes a reference to the retail bytes). */
u64 D_220BA8 __asm__("D_220BA8") GAME_GP_DATA = 0;
float D_00220CC4 __asm__("D_00220CC4") GAME_GP_DATA = 0;

SAME_AS_BOOT(MB_RegisterOrganicDeathEffect, MB_RegisterOrganicDeathEffect);
SAME_AS_BOOT(UpdateMoby_3303__FP12MobyInstance, UpdateMoby_3303);
SHARED(func_003B1010, func_003B1010);
SAME_AS_BOOT(func_003B1258, M3303_InitDust);
SAME_AS_BOOT(func_003B1320, M3303_DrawDust);
SHARED(M3303_EffectValidForHP__Fv, M3303_EffectValidForHP__Fv);
SAME_AS_BOOT(func_003B14F8, M3303_AddSparkleEmitter);
SAME_AS_BOOT(func_003B1660, M3303_UpdateSparkleEmitters);
SAME_AS_BOOT(func_003B18B0, M3303_AddSparkle);
SAME_AS_BOOT(func_003B19C8, M3303_UpdateSparkles);
SAME_AS_BOOT(func_003B1B08, M3303_DrawSparkles);
SAME_AS_BOOT(func_003B1BF0, M3303_DrawFX);
SAME_AS_BOOT(func_003B1D28, M3303_AddMyBoltExp);
SAME_AS_BOOT(func_003B1E98, M3303_UpdateMyBoltExp);
SAME_AS_BOOT(func_003B2190, M3303_DrawMyBoltExp);
SAME_AS_BOOT(func_003B22F8, M3303_DrawBoltExp);
SAME_AS_BOOT(func_003B24A8, M3303_CapBolt);
SAME_AS_BOOT(func_003B24D0, M3303_DrawBolt);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B2AD8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B2B38);
/* The three rows of an identity matrix, rotated out of vf0 = (0, 0, 0, 1). */
static inline void m3137Identity(mtx3 *m)
{
	s128 z, y, x;
	VU0_OP("vmr32.xyzw %0, $vf0" : "=j"(z));
	VU0_OP("vmr32.xyzw %0, %1" : "=j"(y) : "j"(z));
	VU0_OP("vmr32.xyzw %0, %1" : "=j"(x) : "j"(y));
	m->m_v1.v = y;
	m->m_v2.v = z;
	m->m_v0.v = x;
}

GAME_SECTION(func_003B2E28) void m3137UpdateB(MobyInstance *pMoby)
{
	/* Retail reserves a 16-byte local that nothing reads or writes. */
	vec4 unused;
	__asm__("" : : "X"(&unused));
	if (!pMoby->state) {
		m3137Identity(&pMoby->rMtx);
		pMoby->state = 1;
	}
	RegisterDrawFunction(pRegistered_PostDraws, m3137DrawB, pMoby);
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B2E88);
SHARED(func_003B3178, func_003B3178);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003B3540);
SHARED(func_003B3780, func_003B3780);
SHARED(func_003B3930, func_003B3930);
SHARED(func_003B3AA8, func_003B3AA8);
SHARED(func_003B3C88, func_003B3C88);
SHARED(func_003B3EF8, func_003B3EF8);
SHARED(func_003B44F8, func_003B44F8);
SHARED(func_003B5A90, func_003B5A90);

GAME_SECTION(func_003B5BD0) void mpSpawnFlash639(MobyInstance *pMoby)
{
	M639_paramInit params = D_38DBA0;
	SpawnMoby_639(&params, pMoby->pos, 0, 0);
}

SHARED(func_003B5C30, func_003B5C30);
SHARED(func_003B5C80, func_003B5C80);
SAME_AS_BOOT(func_003B5DE0, InitForCheats);
SHARED(func_003B5DE8, func_003B5DE8);
SHARED(func_003B60B0, func_003B60B0);
SHARED(func_003B6158, func_003B6158);
SHARED(func_003B6370, func_003B6370);
SAME_AS_BOOT(func_003B6548, M4244_UpdateShotTargeting);
SHARED(func_003B66A0, func_003B66A0);
SHARED(func_003B6C28, func_003B6C28);
SHARED(UpdateMoby_4244__FP12MobyInstance, UpdateMoby_4244__FP12MobyInstance);

GAME_SECTION(func_003B7BF0) void *m4244GetInterface(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 0) {
		*pSize = 8;
		return &D_220BA8;
	}
	return 0;
}

SAME_AS_BOOT(func_003B7C10, InitForCheats);
SAME_AS_BOOT(func_003B7C18, InitForCheats);
SHARED(func_003B7C20, func_003B7C20);
SHARED(func_003B7DE8, func_003B7DE8);
SHARED(func_003B8120, func_003B8120);
SHARED(func_003B8290, func_003B8290);
SAME_AS_BOOT(func_003B8440, M3303_CapBolt);
SHARED(func_003B8468, func_003B8468);
SHARED(func_003B8A80, func_003B8A80);
SHARED(func_003B9288, func_003B9288);
SHARED(func_003BA308, func_003BA308);
SHARED(func_003BA3E8, func_003BA3E8);
SHARED(func_003BA618, func_003BA618);
SHARED(func_003BAD00, func_003BAD00);
SHARED(func_003BAFD0, func_003BAFD0);
SAME_AS_BOOT(func_003BB238, Spawn_Moby6736);
SHARED(UpdateMoby_6736__FP12MobyInstance, UpdateMoby_6736__FP12MobyInstance);

GAME_SECTION(func_003BB850) MobyInstance *m6899Spawn(MobyInstance *pParent, s32 slot)
{
	if ((s8)pParent->state < 0) return 0;
	MobyInstance *pMoby = CreateMoby(0x1af3, 0x80);
	if (pMoby) {
		u8 *p = (u8 *)pMoby->pVar;
		pMoby->updateDist = 0xff;
		pMoby->state = 0;
		pMoby->pParent = pParent;
		p[0x53] = slot;
		pMoby->collData = 0;
		pMoby->modeBits |= 0x41;
		pMoby->pos = pParent->pos;
	}
	return pMoby;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BB8D8);

GAME_SECTION(func_003BBA70) void m6899GetOffsetPos(MobyInstance *pMoby, vec4 *out, s32 i)
{
	vec4 *p = (vec4 *)((char *)pMoby->pVar + 0x10);
	register s128 a __asm__("vf1") = p->v;
	register s128 b __asm__("vf2") = D_00372CB0[i].v;
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	out->v = a;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BBA98);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BBBE8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BBC28);

GAME_SECTION(func_003BBFE8) void m6899Start(MobyInstance *pMoby, s32 arg)
{
	s32 *v = (s32 *)pMoby->pVar;
	v[0x5c / 4] = arg;
	pMoby->state = 3;
	*(s16 *)((char *)v + 0x50) = 300;
	pMoby->updateDist = 0xff;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BC010);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BC1F0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BC2A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BCD00);

GAME_SECTION(func_003BD528) void m4202Destroy(MobyInstance *pMoby)
{
	part **parts = (part **)((char *)pMoby->pVar + 0x30);
	s32 i;
	for (i = 7; i >= 0; i--) {
		if (*parts) {
			DeletePart(*parts);
			*parts = 0;
		}
		parts++;
	}
	if (D_00223588 == pMoby) pMoby->state = 4;
	else DeleteMoby(pMoby);
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BD5A8);

GAME_SECTION(func_003BD870) void *m4290GetInterface(MobyInstance *pMoby, s32 id, s32 *pSize)
{
	if (id == 6) {
		*pSize = 0xd0;
		return D_37FD10;
	}
	return 0;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BD898);
GAME_SECTION(func_003BD8D0) void *m4290GetData(MobyInstance *pMoby)
{
	return ((void **)pMoby->pVar)[0x268 / 4];
}

GAME_SECTION(func_003BD8E0) void m4290Reset(MobyInstance *pMoby)
{
	s32 *p = (s32 *)pMoby->pVar;
	char *q = (char *)p[0x268 / 4];
	p[0x250 / 4] = 0;
	p[0x260 / 4] = 0;
	*(float *)(q + 0x2e8) = 200.0f;
	*(float *)(q + 0x2ec) = 200.0f;
	p[0x134 / 4] = 10;
	register s32 bits __asm__("$8") = 0x3f800000;
	register s128 one __asm__("vf2");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(one) : "r"(bits));
	register s128 pos __asm__("vf1") = ((vec4 *)(q + 0x270))->v;
	pMoby->pos.v = pos;
	VU0_OP("vsubx.z %0, %0, %1x" : "+j"(pos) : "j"(one));
	pMoby->pos.v = pos;
	*(vec4 *)&pMoby->rot = *(vec4 *)(q + 0x280);
	MB_setState(pMoby, 1, -1);
}

GAME_SECTION(func_003BD950) void m4290ShakeCamera(MobyInstance *pMoby)
{
	char *q = (char *)((void **)pMoby->pVar)[0x268 / 4];
	Hero *hero = *(Hero **)(q + 0x2b8);
	if (!hero || !hero->isLocal) return;
	actuator_dbgplaywave(0x12, hero->pPad);
	GameCamera[m4290HeroIndex(hero)].shake.strength = 0.3f;
	GameCamera[m4290HeroIndex(hero)].shake.time = 0x18;
	GameCamera[m4290HeroIndex(hero)].shake.div = 0;
	GameCamera[m4290HeroIndex(hero)].shakeFwd.strength = 0.1f;
	GameCamera[m4290HeroIndex(hero)].shakeFwd.time = 0x18;
	GameCamera[m4290HeroIndex(hero)].shake.div = 0;
	GameCamera[m4290HeroIndex(hero)].shakeTilt.strength = 0.01f;
	GameCamera[m4290HeroIndex(hero)].shakeTilt.time = 0x18;
	GameCamera[m4290HeroIndex(hero)].shake.div = 0;
}
GAME_SECTION(func_003BDAE0) void m4290TurnToTarget(MobyInstance *pMoby)
{
	char *p = (char *)pMoby->pVar;
	char *q = *(char **)(p + 0x268);
	if (!(*(u32 *)(q + 0x2d8) & 2)) {
		Hero *hero = *(Hero **)(q + 0x2b8);
		if (hero && !hero->isLocal && (hero->pNetPlayer->flags & 4)) {
			float diff = FastDiffRots(pMoby->rot.z, *(float *)(q + 0x228));
			float speed = 10.0f;
			if (diff > 0.7853982f) speed = 120.0f;
			DeltAng(pMoby->rot.z, ((RemoteHero *)hero)->receivedSyncRot.z, speed * 0.017453292f * 0.016666668f, 0);
		} else {
			float diff = FastDiffRots(pMoby->rot.z, *(float *)(q + 0x228));
			float speed = 10.0f;
			if (diff > 0.7853982f) speed = 120.0f;
			DeltAng(pMoby->rot.z, *(float *)(q + 0x228), speed * 0.017453292f * 0.016666668f, 0);
		}
		if (!(*(u32 *)(q + 0x2d8) & 2)) return;
	}
	AccelDeltAng(pMoby->rot.x, *(float *)(q + 0x220), *(float *)(p + 0x244), 0.008f, 0.1f, 4.166667f, 0);
	AccelDeltAng(pMoby->rot.z, *(float *)(q + 0x228), *(float *)(p + 0x240), 0.008f, 0.1f, 4.166667f, 0);
}
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BDCB8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BE7B8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BEAD8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BECE0);

GAME_SECTION(func_003BEE28) void m4290FireShot(MobyInstance *pMoby, s32 a, s32 b, s32 joint, s32 c, u32 id)
{
	vec4 pos;
	s32 *p = (s32 *)pMoby->pVar;
	p[0x248 / 4] = joint;
	GetMobyJointWorld(pMoby, joint + 2, pos);
	s32 t = 0;
	if (((s8 *)g_NW_GameOptions->gameFlags)[0x22]) t = c;
	char *shot = (char *)func_003EBF40(pMoby, a, &pos, 0x801, b, 1, t, D_00220CC4);
	if (shot && id != 0xffffffff) *(s32 *)(shot + 0x90) = id;
	p[0x248 / 4] ^= 1;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BEEF0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3137", func_003BF128);
GAME_SECTION(func_003BF358) void m4290UpdateAim(MobyInstance *pMoby)
{
	vec4 rot;
	char *p = (char *)pMoby->pVar;
	rot = *(vec4 *)&pMoby->rot;
	*(float *)(p + 0x240) = ((float *)&rot)[2] - *(float *)(p + 0x2b0);
	pMoby->rot.z = *(float *)(p + 0x2b0);
	float f = *(float *)(p + 0x2d0);
	*(float *)(p + 0x250) = f;
	*(float *)(p + 0x1a8) = f;
	*(float *)(p + 0x228) = f;
	if (pMoby->state != 2) m4290UpdateTurn(pMoby);
	if (__builtin_fabsf(*(float *)(p + 0x240)) > 0.0f || __builtin_fabsf(*(float *)(p + 0x244)) > 0.0f) {
		if (*(s32 *)(p + 0x264) == -1 || !IsMobyPlayingSound(pMoby, *(s16 *)(p + 0x264))) {
			*(s32 *)(p + 0x264) = -1;
			SOUND_PLAY_LOOP(*(s32 *)(p + 0x264), pMoby, 4);
		}
	} else {
		SoundData *ch = sound_GetChannelFromHandle(*(s16 *)(p + 0x264));
		if (ch && pMoby == ch->pMoby && ch->status) {
			sound_Kill(*(s32 *)(p + 0x264));
			*(s32 *)(p + 0x264) = -1;
		}
	}
	func_00509D90(p + 0x50, ZeroVec, &rot, (vec4 *)&pMoby->rot);
}

GAME_SECTION(func_003BF4A0) float mpMobyFootZ(MobyInstance *pMoby)
{
	register float half __asm__("$f0");
	__asm__ volatile("li.s %0, %1" : "=f"(half) : "F"(0.5f));
	return ((float *)&pMoby->pos)[2] - half;
}

SHARED(func_003BF4B8, func_003BF4B8);

GAME_SECTION(func_003BF4F8) s32 mpMobyIsActive(MobyInstance *pMoby)
{
	s32 r = 1;
	switch (pMoby->subState) {
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
		r = 0;
		break;
	default:
		if (pMoby->state == 5) r = 0;
		break;
	}
	return r;
}

