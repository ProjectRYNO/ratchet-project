#include "common.h"
#include "game_section.h"
#include "gameglobals.h"
#include "hud.h"
#include "globals.h"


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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/hud", Hud_SendResidentBank);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/hud", GetFrameTex);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/hud", Hud_DrawRotatedSprite16);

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
