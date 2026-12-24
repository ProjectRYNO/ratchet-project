#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mobyutil.h"
#include "mobyupd.h"
#include "gameglobals.h"
#include "stash.h"
#include "globals.h"
#include "draw.h"
#include "fs.h"
#include "wad.h"
#include "loaders.h"

/* bloaders */
extern wadinfo g_wad __asm__("D_001C2040");
extern GSMEM GSmem __asm__("GSmem");
extern char MobyGrids[] __asm__("MobyGrids");
extern unsigned long DebugFontTex0 __asm__("DebugFontTex0");
void LoadPifAsPSMT8H(PifHeader *pPif, unsigned long *gsRegs, int tex_loc, int pal_loc) __asm__("LoadPifAsPSMT8H");
extern "C" void FlushCache(int);
extern "C" int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
extern "C" int sceGsExecLoadImage(void *, void *);
extern "C" int sceGsSyncPath(int, unsigned short);
struct sceGsLoadImage { // 0x60
	/* 0x00 */ u64 data[12];
} __attribute__((aligned(16)));
/* fastfunc_inline.h-style log2 of a power-of-two size from the leading-zero count */
static inline int pifLog2(int value)
{
	int res;
	MMI_OP("plzcw %0, %1" : "=r"(res) : "r"(value));
	return 0x1e - res;
}
void LoadDebugFont() __asm__("LoadDebugFont");


/* movieoverlay */
extern qword *vu1_bufPtr __asm__("vu1_bufPtr");
extern fsAABuff *pAAbuff __asm__("pAAbuff");
extern long aaMovieDisplayRegs[37] __asm__("aaMovieDisplayRegs");
extern SceneDef Scene __asm__("Scene");
extern MovieQueue gMovieQueue __asm__("gMovieQueue");
void DrawLogoAndStart() __asm__("DrawLogoAndStart");
void DrawSubtitles() __asm__("DrawSubtitles");
void UpdateMovieOverlay(unsigned long *vu_ptr, bool init) __asm__("UpdateMovieOverlay");
/* mobyupd */
extern mobyVtblEntry mobyupdate_vtbl[] __asm__("D_003F0E80");
extern mobyfuncs empty_moby_funcs __asm__("D_3D8C70");
extern mobyfuncs default_moby_funcs[] __asm__("D_3F0E8C");
extern short MobyClassRef[] __asm__("MobyClassRef");
extern short MobyClassNullRef[] __asm__("MobyClassNullRef");
extern unsigned char MobyClassFuncsIndex[] __asm__("MobyClassFuncsIndex");
extern unsigned char MobyClassNullFuncsIndex[] __asm__("MobyClassNullFuncsIndex");
extern void *MobyClassUpdate[] __asm__("MobyClassUpdate");
extern void *MobyClassNullUpdate[] __asm__("MobyClassNullUpdate");
extern int MobyClassIndex __asm__("MobyClassIndex");
extern int MobyClassNullIndex __asm__("MobyClassNullIndex");
mobyfuncs *GetMobyFunctions(MobyInstance *pMoby) __asm__("GetMobyFunctions");
void SetupMobyFunctions(int oClass, int null_moby) __asm__("SetupMobyFunctions");
/* stash */
extern StashInfo Stash __asm__("Stash");
extern StashBlock Blocks[64] __asm__("Blocks");
extern char g_StashEEMemory[] __asm__("g_StashEEMemory");
extern char *g_StashMainMemory __asm__("D_21DD7C");
extern char *g_StashGadgetMemory __asm__("g_StashGadgetMemory");
extern int g_gameType __asm__("g_gameType");
void FastMemSet(void *, int, int) __asm__("FastMemSet");
void FastMemCopy(void *, const void *, int) __asm__("FastMemCopy");
void Stash_InitOnce() __asm__("Stash_InitOnce");
int Stash_SendData(void *src, int data_qwc, int alloc_qwc, const char *comment) __asm__("Stash_SendData");

GAME_SECTION(LoadPifAsPSMT8H) void LoadPifAsPSMT8H(PifHeader *pPif, unsigned long *gsRegs, int tex_loc, int pal_loc)
{
	PifParser pp;
	sceGsLoadImage image;
	int tbw;
	FastMemSet(&pp, 0, 0x54);
	pp.pClut = pPif + 1;
	if (pPif->clutFormat == 0) pp.cSize = 0x400;
	else pp.cSize = 0x200;
	pp.uLog = pifLog2(pPif->uSize);
	pp.vLog = pifLog2(pPif->vSize);
	pp.pTex[0] = (char *)(pPif + 1) + pp.cSize;
	pp.tSize[0] = pPif->uSize * pPif->vSize;
	sceGsSetDefLoadImage(&image, pal_loc >> 8, 1, pPif->clutFormat, 0, 0, 0x10, 0x10);
	FlushCache(0);
	sceGsExecLoadImage(&image, pp.pClut);
	sceGsSyncPath(0, 0);
	tbw = pPif->uSize >> 6;
	pp.tbw[0] = tbw > 0 ? tbw : 1;
	pp.tPos[0] = tex_loc >> 8;
	sceGsSetDefLoadImage(&image, pp.tPos[0], pp.tbw[0], 0x1b, 0, 0, pPif->uSize, pPif->vSize);
	FlushCache(0);
	sceGsExecLoadImage(&image, pp.pTex[0]);
	sceGsSyncPath(0, 0);
	gsRegs[0] = (long)pp.tPos[0] | (long)pp.tbw[0] << 14 | 0x1b00000L | (long)pp.uLog << 26 | (long)pp.vLog << 30 | 0x400000000L | (long)(pal_loc >> 8) << 37 | (long)pPif->clutFormat << 51 | 0x8000000000000000L;
	gsRegs[1] = 1;
	gsRegs[2] = 0;
}

GAME_SECTION(LoadDebugFont) void LoadDebugFont()
{
	unsigned long regs[3];
	char *pFile = MobyGrids;
	Fs::Sync(1);
	Fs::Load(0, (unsigned int)pFile, g_wad.misc.debugfont.offset + g_wad.misc.sector, g_wad.misc.debugfont.length, 0, 0, 0);
	LoadPifAsPSMT8H((PifHeader *)pFile, regs, GSmem.stash_font, GSmem.perm_debug_font);
	DebugFontTex0 = regs[0];
}

JUNK_ASM(func_0043A040,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tsw $4, 0x0($2)\n"
	"\tnop\n"
	"\tsw $2, 0x38($5)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");
