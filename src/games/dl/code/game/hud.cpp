#include "common.h"
#include "game_section.h"
#include "draw.h"
#include "gameglobals.h"
#include "hud.h"
#include "globals.h"
#include "mathfunc_inline.h"


extern MemSlotsUpper MemSlotsUpperView __asm__("D_0023AB10");
unsigned char disable_icon_fetching __asm__("D_21EEF4") GAME_GP_DATA = 0;
int GetIconFrame(int icon, int frame) __asm__("GetIconFrame");
int Hud_GetIconIndex(int id) __asm__("Hud_GetIconIndex");
extern hudGlobals Hud __asm__("Hud");
void Hud_HeapReset() __asm__("Hud_HeapReset");
void *Hud_HeapAlloc(int size) __asm__("Hud_HeapAlloc");
unsigned int Hud_GS_Max_Location __asm__("D_21EEF0") GAME_GP_DATA = 0;
int Hud_GsStashFreeRam() __asm__("Hud_GsStashFreeRam");

extern GSMEM GSmem __asm__("GSmem");
extern int *vu1_bufPtr __asm__("vu1_bufPtr");
extern "C" void FlushCache(int);
extern "C" int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
extern "C" int sceGsExecLoadImage(void *, void *);
void LinkHudBank(int bank, char *ram) __asm__("LinkHudBank");
void Hud_sendTexture(char *ram, int gsaddr, int psm, int uLog, int vLog, int immediate) __asm__("Hud_sendTexture");
void Hud_SendResidentBank(int bank, char *ram, int immediate) __asm__("Hud_SendResidentBank");






































extern int GSloc __asm__("GSloc");
extern int GifLoadCnt __asm__("GifLoadCnt");
extern GifLoad GifLoads[64] __asm__("GifLoads");
extern int GSlocV[1] __asm__("GSloc");
/* array view: retail reloads GSloc after the gsram store */
extern int GifLoadCntV[1] __asm__("GifLoadCnt");

GAME_SECTION(Hud_HeapAlloc) void *Hud_HeapAlloc(int size)
{
	void *result;
	hudGlobals *hud = &Hud;
	if (!hud->heap) Hud_HeapReset();
	if (hud->heap_end - hud->heap < size) return 0; result = hud->heap; size = (size + 0xf) & 0xfffffff0; hud->heap += size;
	return result;
}

GAME_SECTION(Hud_HeapReset) void Hud_HeapReset()
{
	char *base = (char *)MemSlotsUpperView.hud;
	Hud.heap = base;
	Hud.heap_end = base + 0x4b000;
}

GAME_SECTION(Hud_GsStashFreeRam) int Hud_GsStashFreeRam()
{
	int remain = 0;
	if (Hud_GS_Max_Location < 0x1d0000) remain = (0x1d0000 - Hud_GS_Max_Location) >> 2;
	return remain;
}

GAME_SECTION(LinkHudBank) void LinkHudBank(int bank, char *ram)
{
	int low;
	int high;
	int i;
	if (Hud.header->bank_load[bank] == 0) {
		ram = (char *)(((unsigned int)ram + 0xf) & 0xfffffff0);
		Hud.header->bank_load[bank] = ram;
		low = bank ? Hud.header->pal_count[bank - 1] : 0;
		high = Hud.header->pal_count[bank];
		for (i = low; i < high; i++) {
			Hud.pals[i].ram = (char *)((int)Hud.pals[i].ram & 0x7fffffff);
			Hud.pals[i].ram += (int)ram;
		}
		low = bank ? Hud.header->tex_count[bank - 1] : 0;
		high = Hud.header->tex_count[bank];
		for (i = low; i < high; i++) {
			Hud.texs[i].ram = (char *)((int)Hud.texs[i].ram & 0x7fffffff);
			Hud.texs[i].ram += (int)ram;
		}
	}
}

JUNK_ASM(func_0045E9C0,
	"\tsw $0, 0x74($2)\n"
	"\tnop\n");

/* Not byte-exact yet: 27 instruction words differ from retail (register allocation, scheduling and branch layout only). */
GAME_SECTION(Hud_SendResidentBank) void Hud_SendResidentBank(int bank, char *ram, int immediate)
{
	int gsloc;
	int low;
	int high;
	int i;
	int size;
	if (Hud.header->bank_load[bank] == 0) LinkHudBank(0, ram);
	gsloc = GSmem.stash_hud;
	if (bank == 0) low = 0;
	else low = Hud.header->tex_count[bank - 1];
	high = Hud.header->tex_count[bank];
	for (i = low; i < high; i++) {
		int uLog = Hud.texs[i].uLog;
		int vLog = Hud.texs[i].vLog;
		size = 1 << (uLog + vLog);
		Hud_sendTexture(Hud.texs[i].ram, gsloc >> 8, 0x1b, uLog, vLog, immediate);
		Hud.texs[i].gsram = gsloc >> 8;
		gsloc += size * 4;
		Hud_GS_Max_Location = gsloc;
	}
}

GAME_SECTION(Hud_GetIconIndex) int Hud_GetIconIndex(int iconId)
{
	int i;

	for (i = 0; Hud.iconTable[i].id != 0xffff; i++) {
		if (Hud.iconTable[i].id == iconId) break;
	}
	if (i >= 0x400) return -1;
	return i;
}

GAME_SECTION(GetIconFrame) int GetIconFrame(int icon, int frame)
{
	int index;
	int frame_index;
	icon_t *pIcon;
	if (disable_icon_fetching) return 0;
	index = Hud_GetIconIndex(icon);
	disable_icon_fetching = (unsigned int)index >> 31;
	pIcon = (icon_t *)(index * sizeof(icon_t) + (int)Hud.iconTable);
	if (pIcon->id == 0xffff) return 0;
	if (frame >= pIcon->len) return 0;
	frame_index = pIcon->start + frame;
	if ((unsigned int)Hud.pals[Hud.frames[frame_index].hPal].ram & 0x80000000) return 0;
	if ((unsigned int)Hud.texs[Hud.frames[frame_index].hTex].ram & 0x80000000) return 0;
	return frame_index;
}

/* array view: retail rereads GifLoadCnt after the gsram store */
unsigned long GetFrameTex(int index) __asm__("GetFrameTex");
GAME_SECTION(GetFrameTex) unsigned long GetFrameTex(int index)
{
	framePal_t *pPal;
	frameTex_t *pTex;
	int load;
	int tbw;
	int tformat;
	int tex_size;
	load = 0;
	pPal = &Hud.pals[Hud.frames[index].hPal];
	pTex = &Hud.texs[Hud.frames[index].hTex];
	if (pPal->gsram == 0 || pTex->gsram == 0) {
		int i = GifLoadCnt;
		GifLoads[i].pal = pPal->ram;
		GifLoads[i].texFmt = 0x13;
		GifLoads[i].palFmt = 0;
		GifLoads[i].ploc = 0x3ff0;
		GifLoads[i].tex = pPal->ram;
		GifLoads[i].uLog = 5;
		GifLoads[i].vLog = 5;
		GifLoads[i].tloc = 0x3ff0;
	}
	if (pPal->gsram == 0) {
		pPal->gsram = GSloc >> 8;
		GSloc = GSlocV[0] + 0x400;
		if (GifLoadCntV[0] < 0x40) {
			load = 1;
			GifLoads[GifLoadCntV[0]].pal = pPal->ram;
			GifLoads[GifLoadCntV[0]].texFmt = 0x13;
			GifLoads[GifLoadCntV[0]].palFmt = 0;
			GifLoads[GifLoadCntV[0]].ploc = pPal->gsram;
		}
	}
	if (pTex->gsram == 0) {
		pTex->gsram = GSloc >> 8;
		tex_size = (pTex->uLog < pTex->vLog) ? pTex->vLog : pTex->uLog;
		GSlocV[0] += 1 << (tex_size * 2);
		if (GifLoadCntV[0] < 0x40) {
			load = 1;
			GifLoads[GifLoadCntV[0]].tex = pTex->ram;
			GifLoads[GifLoadCntV[0]].uLog = pTex->uLog;
			GifLoads[GifLoadCntV[0]].vLog = pTex->vLog;
			GifLoads[GifLoadCntV[0]].tloc = pTex->gsram;
		}
	}
	if (load) GifLoadCnt++;
	tbw = pTex->uLog - 6;
	tbw = (-1 < tbw) ? tbw : 0;
	tbw = 1 << tbw;
	tformat = 0x13;
	if (pTex->gsram < GSmem.draw >> 8) tformat = 0x1b;
	return (unsigned long)pTex->gsram | (unsigned long)tbw << 14 | (unsigned long)tformat << 20 | (unsigned long)pTex->uLog << 26 | (unsigned long)pTex->vLog << 30 | (unsigned long)1 << 34 | (unsigned long)pPal->gsram << 37 | (unsigned long)4 << 61;
}

JUNK_ASM(func_0045EE68,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

extern SCRN Scrn __asm__("Scrn");
void Hud_DrawRotatedSprite16(float cx, float cy, float width, float height, float theta, int texW, int texH, unsigned long tex0) __asm__("Hud_DrawRotatedSprite16");
float FastSin(float) __asm__("FastSin");
float FastCos(float) __asm__("FastCos");

/* v with x and y replaced by (x, y), as the inlined vec4 setter does. */
static inline s128 hudSetXY(s128 v, float x, float y, s128 zw)
{
	int bx;
	int by;
	s128 t;
	FLOAT_BITS_REG(bx, x);
	FLOAT_BITS_REG(by, y);
	t = vecFromBitsFree(wordsJoinLowFree(zw, wordsMergeLowFree(by, bx)));
	VU0_OP("vmove.xy %0, %1" : "+j"(v) : "j"(t));
	return v;
}

/* GS XYZ2 word for screen point p (x, y in pixels). */
static inline unsigned long hudXYZ(s128 p)
{
	int x = (int)vecXFloat(p);
	int y = (int)vecXFloat(wordsYzxFree(p));
	return (long)(x + Scrn.ofs_x - 8) | (long)(y + Scrn.ofs_y - 8) << 16 | (long)Hud.zDraw << 32;
}

/* Not byte-exact yet: 210 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(Hud_DrawRotatedSprite16) void Hud_DrawRotatedSprite16(float cx, float cy, float width, float height, float theta, int texW, int texH, unsigned long tex0)
{
	vec4 tmp;
	vec4 w;
	vec4 center;
	vec4 h;
	s128 zw = wordsMergeLowFree(0, 0);
	unsigned long *pkt;
	int u;
	int v;
	center.v = hudSetXY(center.v, cx, cy, zw);
	{
		float s = height * FastSin(theta);
		float c = height * FastCos(theta);
		h.v = hudSetXY(tmp.v, s, c, zw);
	}
	{
		float c = -width * FastCos(theta);
		float s = width * FastSin(theta);
		vu1_bufPtr[0] = 0x10000007;
		vu1_bufPtr[1] = 0;
		vu1_bufPtr[2] = 0;
		vu1_bufPtr[3] = 0x50000007;
		w.v = hudSetXY(w.v, c, s, zw);
	}
	pkt = (unsigned long *)(vu1_bufPtr + 4);
	vu1_bufPtr += 4;
	u = texW << 4;
	v = texH << 20;
	{
		s128 ch = vecAdd3(center.v, h.v);
		s128 cl = vecSub3(center.v, h.v);
		pkt[0] = 0xb400000000008001;
		pkt[1] = 0x53535353106;
		pkt[2] = tex0;
		pkt[3] = 0x154;
		pkt[4] = 0x807f7f7f;
		pkt[5] = u;
		pkt[6] = hudXYZ(vecToGpr(vecSub3(vecFromBits(vecToGpr(ch)), w.v)));
		pkt[7] = v + u;
		pkt[8] = hudXYZ(vecToGpr(vecAdd3(ch, w.v)));
		pkt[9] = 0;
		pkt[10] = hudXYZ(vecToGpr(vecSub3(vecFromBits(vecToGpr(cl)), w.v)));
		pkt[11] = v;
		pkt[12] = hudXYZ(vecToGpr(vecAdd3(cl, w.v)));
		pkt[13] = 0;
	}
	vu1_bufPtr += 0x1c;
}

JUNK_ASM(func_0045F1E8,
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n"
	"\tsw $2, 0x0($28)\n"
	"\tnop\n"
	"\tsw $2, 0x0($28)\n"
	"\tnop\n");

GAME_SECTION(Hud_sendTexture) void Hud_sendTexture(char *ram, int gsaddr, int psm, int uLog, int vLog, int immediate)
{
	char local[0x60];
	int dbw = (1 << uLog) >> 6;
	int qwc = 1 << (uLog + vLog - 4);
	char *image;
	if (dbw <= 0) dbw = 1;
	if (!immediate) {
		vu1_bufPtr[0] = 0x10000006;
		vu1_bufPtr[1] = 0;
		vu1_bufPtr[2] = 0;
		vu1_bufPtr[3] = 0x50000006;
		image = (char *)(vu1_bufPtr + 4);
		vu1_bufPtr += 0x1c;
	} else {
		image = local;
	}
	sceGsSetDefLoadImage(image, gsaddr, dbw, psm, 0, 0, 1 << uLog, 1 << vLog);
	if (!immediate) {
		vu1_bufPtr[0] = qwc | 0x30000000;
		vu1_bufPtr[1] = (int)ram;
		vu1_bufPtr[2] = 0;
		vu1_bufPtr[3] = qwc | 0x50000000;
		vu1_bufPtr += 4;
	} else {
		FlushCache(0);
		sceGsExecLoadImage(image, ram);
	}
}

JUNK_ASM(func_0045F370,
	"\tdaddu $2, $0, $0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\tsb $3, 0x2a($4)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $2, $0, 0x1\n"
	"\tnop\n"
	"\tdaddu $2, $0, $0\n"
	"\tnop\n"
	"\taddiu $2, $0, 0x1\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xa0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $2, $0, 0x1\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xc0\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $2, $2, 0x0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tdaddu $2, $0, $0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");
