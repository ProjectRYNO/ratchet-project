#include "common.h"
#include "game_section.h"
#include "skyfunc.h"
#include "gameglobals.h"
#include "mathfunc_inline.h"
#include "fastfunc.h"


extern skyDef_t *Sky __asm__("Sky");
void SkyDrawShellGouraud(skyShellDef_t *) __asm__("SkyDrawShellGouraud");
void SkyDrawShellTextured(skyShellDef_t *) __asm__("SkyDrawShellTextured");
void SkyDrawShell(int index) __asm__("SkyDrawShell");

extern int *vu1_bufPtr __asm__("vu1_bufPtr");
extern int GSbase __asm__("GSbase");
extern int *sky_gif_page_markerA __asm__("sky_gif_page_markerA");
extern int *sky_gif_page_markerB __asm__("sky_gif_page_markerB");
void BuildGifTextureDma() __asm__("BuildGifTextureDma");
void VU1_texFlush() __asm__("VU1_texFlush");
void DoSkyGifPaging() __asm__("DoSkyGifPaging");
extern int GSloc __asm__("GSloc");
extern int GifLoadCnt __asm__("GifLoadCnt");
extern "C" int rand();
int MB_rand(int) __asm__("MB_rand");
float MB_randRot() __asm__("MB_randRot");
float MB_randRange2(float, float) __asm__("MB_randRange2");
extern int gameMode __asm__("gameMode");
extern int worldUpdateTime __asm__("worldUpdateTime");
extern int skyWorldUpdateTime __asm__("skyWorldUpdateTime");
void SkyInitNightSprites(int, int) __asm__("SkyInitNightSprites");
void UpdateSkyShellMatrix(int, int) __asm__("UpdateSkyShellMatrix");
void SkySpriteProc() __asm__("SkySpriteProc");
void SkyLevelGeneric() __asm__("SkyLevelGeneric");
void SetupSkyGifPaging() __asm__("SetupSkyGifPaging");
void SkyUpdateNightSprites() __asm__("SkyUpdateNightSprites");


/* D23 views as arrays of one: retail keeps these stores in source order ahead of the Sky loads */
extern int *vu1_bufPtrV[1] __asm__("vu1_bufPtr");
extern int GifLoadCntV[1] __asm__("GifLoadCnt");
extern int GSlocV[1] __asm__("GSloc");
/* D23 view: the Sky pointer as a one-element array; retail reloads it after every store through it, as for an aggregate */
extern skyDef_t *SkyPtr[1] __asm__("Sky");
void PreserveRegs() __asm__("PreserveRegs");
void RestoreRegs() __asm__("RestoreRegs");
void SkyBsphereCheck(skyClusterDef_t *, int, char *) __asm__("SkyBsphereCheck");
void SkyShellSetup() __asm__("SkyShellSetup");
int SkyProcessVerts(char *, char *, int) __asm__("SkyProcessVerts");

static inline s128 vec4SetSky(float x, float y, float z, int w)
{
	s128 _xy;
	s128 _zw;
	int _tmp1 = *(int *)&x;
	int _tmp2 = *(int *)&y;
	int _tmp3 = *(int *)&z;
	register int _tmp4 __asm__("$6") = w;
	_xy = wordsMergeLowNew(_tmp2, _tmp1);
	MMI_ASM("pextlw %0, %1, %2" : "=&r"(_zw) : "r"(_tmp4), "r"(_tmp3));
	return wordsJoinLow(_zw, _xy);
}

/* sin and cos of a, from the VU0 microprogram, written out to sc[0] and sc[1] */
static inline void skySinCos(float a, float *sc)
{
	register s128 arg __asm__("vf15");
	s128 bits;
	s128 pair;
	FLOAT_BITS_REG(bits, a);
	VU0_OP("qmtc2.ni %1, %0" : "=j"(arg) : "r"(bits));
	VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(arg) : "i"(VU0_SIN_COS));
	sc[0] = vecLowFloat(pair);
	sc[1] = vecLowFloat(wordsYzxFree(pair));
}

/* Not byte-exact yet: 72 instruction words differ from retail (register allocation: retail keeps the sprite in $17 and the VU0 position in vf1, and reuses the phi register for abs.s). */
GAME_SECTION(SkyInitNightSprites) void SkyInitNightSprites(int star_cnt, int upper_hemisphere)
{
	int is;
	SkyPtr[0]->sprite_cnt = star_cnt;
	for (is = 0; is < SkyPtr[0]->sprite_cnt; is++) {
		skySprite_t *pspr = &SkyPtr[0]->sprites[is];
		float size;
		float theta;
		float phi;
		float sinphi;
		float sc[2];
		int rand_color;
		int r;
		int rand_alpha;
		*(short *)&pspr->user = MB_rand(0x100);
		pspr->type = MB_rand(2);
		r = rand();
		pspr->gs_alpha = 0x48;
		pspr->tex = (r >> 16) & 1;
		pspr->rot = MB_randRot();
		size = (float)(MB_rand(0x58) + 0x38) * (1.0f / 256.0f);
		if (0.4f < size) pspr->tex = 1;
		{
			long wHigh = (long)floatBits(size) << 32;
			s128 w;
			s128 pos = vecLoad(pspr->pos.v);
			MMI_OP("pcpyld %0, %1, $0" : "=r"(w) : "r"(wHigh));
			pos = vecCopyW(pos, vecFromBits(w));
			pspr->pos.v = pos;
		}
		theta = MB_randRot();
		phi = MB_randRange2(-1.0f, 1.0f);
		phi = phi * -fastAbs(phi) * 3.1415927f;
		skySinCos(theta, sc);
		{
			float sintheta = sc[0];
			float costheta = sc[1];
			float cosphi;
			skySinCos(phi, sc);
			sinphi = sc[0];
			cosphi = sc[1];
			if (upper_hemisphere) sinphi = fastAbs(sinphi);
			{
				s128 pos = vecLoad(pspr->pos.v);
				s128 xyz = vec4SetSky(costheta * cosphi * 50.0f, sintheta * cosphi * 50.0f, sinphi * 50.0f, 0);
				pos = vecCopyXyzFree(pos, vecFromBits(xyz));
				pspr->pos.v = pos;
			}
		}
		rand_color = MB_rand(0x20);
		rand_alpha = MB_rand(0x38) << 24;
		if ((rand() >> 16) & 1) {
			pspr->user = rand_alpha + ((rand_color << 16) + 0x38505050);
		} else {
			pspr->user = (rand_alpha + ((rand_color << 8) + 0x38505050)) | rand_color;
		}
	}
}

GAME_SECTION(SkyUpdateNightSprites) void SkyUpdateNightSprites()
{
	int is;
	for (is = 0; is < Sky->sprite_cnt; is++) {
		skySprite_t *pspr = &Sky->sprites[is];
		if (pspr->type) {
			int v = rand() >> 16;
			int r = (v & 0x1f00) * 0x400 - 0x202020;
			pspr->rgba = pspr->user + r + (v & 0x1f0) * 0x40 + (v & 0x1f) * 4;
		}
	}
}

extern s128 SkyShellMatrix[4] __asm__("SkyShellMatrix");
/* sin/cos of an angle from the VU0 microprogram at 0xc60 (vf15.x in; vf15.x = sin, vf15.y = cos out) */
#define ussmSinCos(out, angle, vf15) { s128 lanes_; __asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle)); __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15"); __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo"); out = lanes_; }
static inline float ussmVecX(s128 v)
{
	float r;
	__asm__("mtc1 %1, %0" : "=f"(r) : "r"(v));
	return r;
}
static inline s128 ussmQuadFloats(float lo, float hi)
{
	s128 pair;
	int a, b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
	return pair;
}
static inline s128 ussmZAndZero(float z)
{
	s128 pair;
	int a, b;
	__asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,!F"(0.0f), "r,r"(z));
	return pair;
}
static inline s128 ussmJoin(s128 xy, s128 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
	return v;
}
static inline s128 ussmRow(float x, float y, float z)
{
	s128 zw = ussmZAndZero(z);
	s128 xy = ussmQuadFloats(x, y);
	return ussmJoin(xy, zw);
}
static inline void ussmEuler(s128 *m, float *angles)
{
	float pair[2];
	int vf15;
	float sa, ca, sb, cb, sc, cc;
	s128 q0, q1, q2;
	register s128 vf0 __asm__("vf0");

	ussmSinCos(q0, angles[0], vf15);
	ussmSinCos(q1, angles[1], vf15);
	ussmSinCos(q2, angles[2], vf15);
	pair[1] = ussmVecX(__builtin_prot3w(q0));
	pair[0] = ussmVecX(q0);
	sa = pair[0];
	ca = pair[1];
	pair[0] = ussmVecX(q1);
	pair[1] = ussmVecX(__builtin_prot3w(q1));
	sb = pair[0];
	cb = pair[1];
	pair[0] = ussmVecX(q2);
	pair[1] = ussmVecX(__builtin_prot3w(q2));
	sc = pair[0];
	cc = pair[1];
	m[0] = ussmRow(cb * cc, cc * (sa * sb) + ca * sc, -(ca * sb) * cc + sa * sc);
	m[1] = ussmRow(-cb * sc, ca * cc - sa * sb * sc, cc * sa + ca * sb * sc);
	m[2] = ussmRow(sb, -cb * sa, ca * cb);
	m[3] = vf0;
}
GAME_SECTION(UpdateSkyShellMatrix) void UpdateSkyShellMatrix(int shell, int steps)
{
	float angles[4];
	int i;
	skyShellDef_t *pShell = Sky->shells[shell];

	for (i = 0; i < steps; i++) {
		pShell->rotx += pShell->rotdeltax;
		pShell->roty += pShell->rotdeltay;
		pShell->rotz += pShell->rotdeltaz;
	}
	angles[0] = 0.0f;
	angles[1] = 0.0f;
	angles[2] = 0.0f;
	angles[3] = 0.0f;
	if (pShell->rotx != 0) angles[0] = pShell->rotx * 9.58738019107841e-05f;
	if (pShell->roty != 0) angles[1] = pShell->roty * 9.58738019107841e-05f;
	if (pShell->rotz != 0) angles[2] = pShell->rotz * 9.58738019107841e-05f;
	ussmEuler(SkyShellMatrix, angles);
}

GAME_SECTION(SkyLevelGeneric) void SkyLevelGeneric()
{
	int do_stars = 0;
	int star_shell;
	int update_cnt;
	int ishell;
	if (Sky->sprite_max != 0) do_stars = Sky->fx_cnt >= 2;
	star_shell = 0;
	if (do_stars) {
		if (Sky->sprite_cnt == 0) SkyInitNightSprites(Sky->sprite_max, 0);
		else SkyUpdateNightSprites();
		star_shell = gameMode == 6;
	}
	update_cnt = worldUpdateTime - skyWorldUpdateTime;
	if (update_cnt > 2) update_cnt = 2;
	for (ishell = 0; ishell < Sky->shell_cnt; ishell++) {
		UpdateSkyShellMatrix(ishell, update_cnt);
		SkyDrawShell(ishell);
		if (do_stars && ishell == star_shell) SkySpriteProc();
	}
	skyWorldUpdateTime = worldUpdateTime;
}

GAME_SECTION(SetupSkyGifPaging) void SetupSkyGifPaging()
{
	int i;
	int *p = vu1_bufPtrV[0];
	sky_gif_page_markerA = p;
	GSlocV[0] = GSbase;
	p += 4;
	vu1_bufPtrV[0] = p;
	GifLoadCntV[0] = 0;
	for (i = 0; i < SkyPtr[0]->tex_cnt; i++) {
		SkyPtr[0]->tex_defs[i].tex0 = 0;
	}
}

GAME_SECTION(DoSkyGifPaging) void DoSkyGifPaging()
{
	int *p = vu1_bufPtrV[0];
	sky_gif_page_markerB = p;
	p += 4;
	vu1_bufPtrV[0] = p;
	sky_gif_page_markerA[0] = 0x20000000;
	sky_gif_page_markerA[1] = (int)vu1_bufPtrV[0];
	sky_gif_page_markerA[2] = 0;
	sky_gif_page_markerA[3] = 0;
	BuildGifTextureDma();
	VU1_texFlush();
	vu1_bufPtrV[0][0] = 0x20000000;
	vu1_bufPtrV[0][1] = (int)(sky_gif_page_markerA + 4);
	vu1_bufPtrV[0][2] = 0;
	vu1_bufPtrV[0][3] = 0;
	vu1_bufPtrV[0] = vu1_bufPtrV[0] + 4;
	sky_gif_page_markerB[0] = 0x20000000;
	sky_gif_page_markerB[1] = (int)vu1_bufPtrV[0];
	sky_gif_page_markerB[2] = 0;
	sky_gif_page_markerB[3] = 0;
	GSlocV[0] = GSbase;
}

JUNK_ASM(func_004DF090,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(SkyDrawShell) void SkyDrawShell(int index)
{
	if (index < Sky->shell_cnt) {
		skyShellDef_t *shell = Sky->shells[index];
		if (shell->flags & 1) SkyDrawShellGouraud(shell);
		else SkyDrawShellTextured(shell);
	}
}

int SkyDrawClusterTextured(int, char *, char *, char *, int) __asm__("SkyDrawClusterTextured");
extern char sky_ref_textured[] __asm__("sky_ref_textured");
extern char sky_ref_textured_bloom[] __asm__("sky_ref_textured_bloom");
extern int g_BloomFlag __asm__("g_BloomFlag");
extern int g_BloomFlagV[1] __asm__("g_BloomFlag"); /* D23 view: retail stores g_BloomFlag via lui/%lo after a gp-relative load */
GAME_SECTION(SkyDrawShellTextured) void SkyDrawShellTextured(skyShellDef_t *shell)
{
	unsigned char *off_screen;
	int bDrawn;
	int bBloomShell;
	int active_tex_id;
	skyClusterDef_t *pcluster;
	int icluster;
	char *tri_ptr;
	char *st_ptr;
	char *vert_ptr;
	if (shell->cluster_cnt != 0) {
		PreserveRegs();
		SkyBsphereCheck(shell->clusters, shell->cluster_cnt, (char *)0x70003f00);
		SkyShellSetup();
		off_screen = (unsigned char *)0x70003f00;
		bBloomShell = ((unsigned short)shell->flags >> 1) & 1;
		vu1_bufPtrV[0][0] = 0x30000007;
		vu1_bufPtrV[0][2] = 0;
		vu1_bufPtrV[0][3] = 0x50000007;
		bDrawn = 0;
		if (bBloomShell) vu1_bufPtrV[0][1] = (int)sky_ref_textured_bloom;
		else vu1_bufPtrV[0][1] = (int)sky_ref_textured;
		vu1_bufPtrV[0] = vu1_bufPtrV[0] + 4;
		active_tex_id = -1;
		pcluster = shell->clusters;
		for (icluster = 0; icluster < shell->cluster_cnt; icluster++, pcluster++, off_screen++) {
			if (*off_screen == 0) {
				tri_ptr = (char *)pcluster->data + pcluster->tri_ofs;
				vert_ptr = (char *)pcluster->data + pcluster->vert_ofs;
				st_ptr = (char *)pcluster->data + pcluster->st_ofs;
				if (SkyProcessVerts(vert_ptr, (char *)0x70000000, pcluster->vert_cnt) == 0) {
					active_tex_id = SkyDrawClusterTextured(pcluster->tri_cnt, tri_ptr, st_ptr, (char *)0x70000000, active_tex_id);
					bDrawn = 1;
				}
			}
		}
		RestoreRegs();
		if (bBloomShell && bDrawn) g_BloomFlagV[0] = g_BloomFlag | 4;
	}
}

void SkyDrawClusterGouraud(int, char *, char *, char *) __asm__("SkyDrawClusterGouraud");
extern char sky_ref_gouraud[] __asm__("sky_ref_gouraud");
void VU1_addGSregister(unsigned int, unsigned long, int) __asm__("VU1_addGSregister");
extern GSMEM GSmem __asm__("GSmem");
GAME_SECTION(SkyDrawShellGouraud) void SkyDrawShellGouraud(skyShellDef_t *shell)
{
	unsigned char *off_screen;
	skyClusterDef_t *pcluster;
	int icluster;
	char *tri_ptr;
	char *rgb_ptr;
	char *vert_ptr;
	if (shell->cluster_cnt != 0) {
		PreserveRegs();
		SkyBsphereCheck(shell->clusters, shell->cluster_cnt, (char *)0x70003f00);
		SkyShellSetup();
		off_screen = (unsigned char *)0x70003f00;
		vu1_bufPtrV[0][0] = 0x30000007;
		vu1_bufPtrV[0][1] = (int)sky_ref_gouraud;
		vu1_bufPtrV[0][2] = 0;
		vu1_bufPtrV[0][3] = 0x50000007;
		vu1_bufPtrV[0] = vu1_bufPtrV[0] + 4;
		pcluster = shell->clusters;
		for (icluster = 0; icluster < shell->cluster_cnt; icluster++, pcluster++, off_screen++) {
			if (*off_screen == 0) {
				tri_ptr = (char *)pcluster->data + pcluster->tri_ofs;
				vert_ptr = (char *)pcluster->data + pcluster->vert_ofs;
				rgb_ptr = (char *)pcluster->data + pcluster->st_ofs;
				if (SkyProcessVerts(vert_ptr, (char *)0x70000000, pcluster->vert_cnt) == 0) {
					SkyDrawClusterGouraud(shell->clusters[icluster].tri_cnt, tri_ptr, rgb_ptr, (char *)0x70000000);
				}
			}
		}
		RestoreRegs();
		VU1_addGSregister(0x47, 0x3180b, 0);
		VU1_addGSregister(0x4e, (unsigned long)(GSmem.zbuf >> 13) | (unsigned long)1 << 24 | (unsigned long)1 << 32, 0);
	}
}

GAME_SECTION(SkySpriteProc) void SkySpriteProc(void)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tlw $10, -0x3c8f($28)\n" /* Sky */
		"\tlui $1, %%hi(VC)\n"
		"\taddiu $1, $1, %%lo(VC)\n"
		"\tlui $2, %%hi(D_0022597F + 0x4101)\n"
		"\taddiu $2, $2, %%lo(D_0022597F + 0x4101)\n"
		"\tnop\n"
		"\tlw $24, 0x1c($10)\n"
		"\tlhu $25, 0x8($10)\n"
		"\tlw $13, 0x14($10)\n"
		"\tlw $14, 0x10($10)\n"
		"\tbeqz $25, .L004DF768\n"
		"\tnop\n"
		"\tlw $15, -0x3b5f($28)\n" /* vu1_bufPtr */
		"\tpcpyld $31, $31, $0\n"
		"\tlqc2 $vf25, 0x210($1)\n"
		"\tlqc2 $vf26, 0xb0($1)\n"
		"\tlqc2 $vf27, 0x1f0($1)\n"
		"\taddi $24, $24, -0x20\n"
		"\tvdiv Q, $vf25x, $vf26x\n"
		"\tlqc2 $vf29, 0x0($2)\n"
		"\tlqc2 $vf30, 0x10($2)\n"
		"\tlqc2 $vf31, 0x20($2)\n"
		"\tlqc2 $vf20, -0x5bff($28)\n" /* part_dma_template */
		"\tlqc2 $vf21, -0x5bef($28)\n" /* part_draw_template */
		"\tlqc2 $vf22, -0x5bdf($28)\n" /* part_flush_template */
		"\tlqc2 $vf23, -0x5ccf($28)\n" /* sky_sprite_tex_template */
		"\tvwaitq\n"
		"\tvaddq.x $vf25, $vf0, Q\n"
		"\tsq $0, 0x0($15)\n"
		"\tlui $2, %%hi(D_101140)\n"
		"\taddiu $2, $2, %%lo(D_101140)\n"
		"\tlui $1, %%hi(D_101150)\n"
		"\taddiu $1, $1, %%lo(D_101150)\n"
		"\tlw $2, 0x0($2)\n"
		"\tsw $1, 0x4($15)\n"
		"\tlui $1, (0x30000000 >> 16)\n"
		"\tsw $1, 0x0($15)\n"
		"\tnop\n"
		"\tsh $2, 0x0($15)\n"
		"\taddi $15, $15, 0x10\n"
		"\tlq $1, -0x5c1f($28)\n" /* part_dma_setup_a */
		"\tlq $2, -0x5c0f($28)\n" /* D_21FD70 */
		"\tsq $1, 0x0($15)\n"
		"\tsq $2, 0x70($15)\n"
		"\tlui $1, %%hi(VC)\n"
		"\taddiu $1, $1, %%lo(VC)\n"
		"\tlq $2, 0x220($1)\n"
		"\tlq $3, 0x1a0($1)\n"
		"\tsq $2, 0x50($15)\n"
		"\tsq $3, 0x60($15)\n"
		"\tlui $2, (0x44800000 >> 16)\n"
		"\tlui $1, %%hi(D_0022597F + 0x4101)\n"
		"\taddiu $1, $1, %%lo(D_0022597F + 0x4101)\n"
		"\tqmtc2.ni $2, $vf5\n"
		"\tlqc2 $vf1, 0x40($1)\n"
		"\tlqc2 $vf2, 0x50($1)\n"
		"\tlqc2 $vf3, 0x60($1)\n"
		"\tlqc2 $vf4, 0x70($1)\n"
		"\tvmulx.xyzw $vf1, $vf1, $vf5x\n"
		"\tvmulx.xyzw $vf2, $vf2, $vf5x\n"
		"\tvmulx.xyzw $vf3, $vf3, $vf5x\n"
		"\tnop\n"
		"\tsqc2 $vf1, 0x10($15)\n"
		"\tsqc2 $vf2, 0x20($15)\n"
		"\tsqc2 $vf3, 0x30($15)\n"
		"\tsqc2 $vf4, 0x40($15)\n"
		"\taddi $15, $15, 0x80\n"
		"\tnop\n"
		"\taddi $12, $0, 0x0\n"
		"\tnop\n"
		"\taddi $11, $15, 0x0\n"
		"\taddi $15, $15, 0x10\n"
		".globl func_004DF588\nfunc_004DF588:\n"
		"\tblez $25, .L004DF720\n"
		"\tlw $1, 0x3c($24)\n"
		"\tlqc2 $vf1, 0x30($24)\n"
		"\taddi $24, $24, 0x20\n"
		"\tqmtc2.ni $1, $vf10\n"
		"\taddi $25, $25, -0x1\n"
		"\tvmulax.xyz ACC, $vf29, $vf1x\n"
		"\tlbu $10, 0x1($24)\n"
		"\tvmadday.xyz ACC, $vf30, $vf1y\n"
		"\tlb $9, 0x2($24)\n"
		"\tvmaddz.xyz $vf2, $vf31, $vf1z\n"
		"\tlw $7, 0x4($24)\n"
		"\tbltz $9, .L004DF710\n"
		"\tlbu $6, 0x3($24)\n"
		"\tvmulx.xy $vf4, $vf27, $vf10x\n"
		"\tlw $5, 0x8($24)\n"
		"\tvmulw.x $vf10, $vf10, $vf25w\n"
		"\tpref 0x00, 0x40($24)\n"
		"\tvabs.xy $vf3, $vf2\n"
		"\tnop\n"
		"\tvmulz.xy $vf5, $vf26, $vf2z\n"
		"\tnop\n"
		"\tpextlb $7, $0, $7\n"
		"\tqmtc2.ni $0, $vf0\n"
		"\tpextlh $7, $0, $7\n"
		"\tqmtc2.ni $0, $vf0\n"
		"\tvsub.xy $vf3, $vf3, $vf4\n"
		"\tnop\n"
		"\tvdiv Q, $vf10x, $vf2z\n"
		"\tnop\n"
		"\tsll $9, $9, 4\n"
		"\tnop\n"
		"\tadd $9, $9, $14\n"
		"\tnop\n"
		"\tvsub.xy $vf3, $vf5, $vf3\n"
		"\tnop\n"
		"\tld $8, 0x0($9)\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tqmfc2.ni $3, $vf3\n"
		"\tnop\n"
		"\tvaddq.xyzw $vf11, $vf0, Q\n"
		"\tnop\n"
		"\tbltz $3, .L004DF710\n"
		"\tdsll32 $3, $3, 0\n"
		"\tbltz $3, .L004DF710\n"
		"\tnop\n"
		"\tsqc2 $vf1, 0x0($15)\n"
		"\tnop\n"
		"\tqmtc2.ni $5, $vf15\n"
		"\tnop\n"
		"\tvcallms 0xc78\n"
		"\tnop\n"
		"\tbnez $10, .L004DF680\n"
		"\taddi $1, $0, 0x1\n"
		"\tsb $1, 0x1($24)\n"
		"\tnop\n"
		".L004DF680:\n"
		"\tqmfc2.i $1, $vf15\n"
		"\tnop\n"
		"\tvmul.xy $vf11, $vf11, $vf15\n"
		"\tnop\n"
		"\tsw $0, 0xc($15)\n"
		"\tnop\n"
		"\tsq $7, 0x10($15)\n"
		"\tnop\n"
		"\tsqc2 $vf11, 0x20($15)\n"
		"\tnop\n"
		"\tbgezal $8, . + (200)\n"
		"\tsd $6, 0x28($15)\n"
		"\tsd $8, 0x30($15)\n"
		"\tnop\n"
		"\taddi $12, $12, 0x4\n"
		"\tsd $0, 0x38($15)\n"
		"\taddi $1, $12, -0x78\n"
		"\tnop\n"
		"\tbltz $1, func_004DF588\n"
		"\taddi $15, $15, 0x40\n"
		"\tsqc2 $vf21, 0x0($15)\n"
		"\tsub $1, $15, $11\n"
		"\tsrl $2, $1, 4\n"
		"\taddi $15, $15, 0x10\n"
		"\tsqc2 $vf20, 0x0($11)\n"
		"\tnop\n"
		"\tsh $2, 0x0($11)\n"
		"\taddi $2, $2, -0x1\n"
		"\tsb $2, 0xe($11)\n"
		"\tnop\n"
		"\tsw $12, 0x3c($11)\n"
		"\taddi $12, $0, 0x0\n"
		"\taddi $11, $15, 0x0\n"
		"\taddi $15, $15, 0x10\n"
		"\tj func_004DF588\n"
		"\tnop\n"
		".L004DF710:\n"
		"\tbeqz $10, func_004DF588\n"
		"\tnop\n"
		"\tj func_004DF588\n"
		"\tsb $0, 0x1($24)\n"
		".L004DF720:\n"
		"\tbeqz $12, .L004DF758\n"
		"\taddi $15, $15, -0x10\n"
		"\taddi $15, $15, 0x10\n"
		"\tnop\n"
		"\tsqc2 $vf21, 0x0($15)\n"
		"\tsub $1, $15, $11\n"
		"\tsrl $2, $1, 4\n"
		"\taddi $15, $15, 0x10\n"
		"\tsqc2 $vf20, 0x0($11)\n"
		"\tnop\n"
		"\tsh $2, 0x0($11)\n"
		"\taddi $2, $2, -0x1\n"
		"\tsb $2, 0xe($11)\n"
		"\tsw $12, 0x3c($11)\n"
		".L004DF758:\n"
		"\tsqc2 $vf22, 0x0($15)\n"
		"\taddi $15, $15, 0x10\n"
		"\tsw $15, -0x3b5f($28)\n" /* vu1_bufPtr */
		"\tpcpyud $31, $31, $0\n"
		".L004DF768:\n"
		".set at\n.set reorder" : : : "memory");
}
