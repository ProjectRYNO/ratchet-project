#include "common.h"
#include "game_section.h"
#include "gameglobals.h"
#include "globals.h"



void *g_pNoNetHeapAlloc __asm__("g_pNoNetHeapAlloc") GAME_GP_DATA = 0;
extern "C" void free(void *);
void DeinitNoNetHeap() __asm__("DeinitNoNetHeap");

void FontInitialize() __asm__("FontInitialize");
void *LoadFont(void *addr) __asm__("LoadFont");
extern "C" int sceCdMmode(int);
void SetMediaMode() __asm__("SetMediaMode");

extern int Level __asm__("Level");
extern char D_C2900[] __asm__("D_C2900");
extern "C" void *malloc(unsigned int);
extern MEMSLOTS MemSlots __asm__("D_0023AB00");
extern tNW_Info g_nwInfo __asm__("g_nwInfo");
extern int vu1_bufSize __asm__("vu1_bufSize");
extern char D_5566FF[] __asm__("D_5566FF");
extern char D_54E6D7[] __asm__("D_54E6D7");
extern char D_1FFC000[] __asm__("D_1FFC000");
extern char D_1F38000[] __asm__("D_1F38000");
extern char ezNetCnfInit[] __asm__("ezNetCnfInit");
extern void *g_DownloadPatchData __asm__("D_21DD74");
extern void *g_PatchData __asm__("g_PatchData");
extern "C" void *memset(void *, int, unsigned int);
void InitMemSlots() __asm__("InitMemSlots");
void InitNoNetHeap() __asm__("InitNoNetHeap");
static inline int isNoNetLevel(int level)
{
	int r = 0;
	if (level == 0 || level >= 0x28) r = 1;
	return r;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/initonce", InitMemSlots);

GAME_SECTION(SetMediaMode) void SetMediaMode()
{
	sceCdMmode(2);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/initonce", InitOnce);

GAME_SECTION(LoadFont) void *LoadFont(void *addr)
{
	FontInitialize();
	return addr;
}

GAME_SECTION(InitNoNetHeap) void InitNoNetHeap()
{
	long noNet = isNoNetLevel(Level);
	if (!noNet && (int)D_C2900 > 0xc24ff) {
		g_pNoNetHeapAlloc = malloc(0xc2500);
	}
}

GAME_SECTION(DeinitNoNetHeap) void DeinitNoNetHeap()
{
	if (g_pNoNetHeapAlloc) {
		free(g_pNoNetHeapAlloc);
		g_pNoNetHeapAlloc = 0;
	}
}
