#include "common.h"
#include "game_section.h"
#include "globals.h"
#include "tiefunc.h"


extern MEMSLOTS MemSlots __asm__("D_0023AB00");
extern char TieCacheListBuf[] __asm__("TieCacheListBuf");
extern TieInstance *TieInstances __asm__("TieInstances");
/* D23 view of TieInstanceEnd as an array of one, so the first loop reloads it after each store as retail does */
extern TieInstance *TieInstanceEndV[1] __asm__("TieInstanceEnd");
extern void *TieCache __asm__("TieCache");
extern char *TieCacheList __asm__("TieCacheList");
extern int TieCacheListHead __asm__("TieCacheListHead");
extern int TieCacheListTail __asm__("TieCacheListTail");
extern int TieCacheListTop __asm__("TieCacheListTop");
extern TieInstance *SS_TieInstances[4] __asm__("SS_TieInstances");
extern TieInstance *SS_TieInstanceEnd[4] __asm__("SS_TieInstanceEnd");
extern int SS_TieCacheListHead[4] __asm__("SS_TieCacheListHead");
extern int SS_TieCacheListTail[4] __asm__("SS_TieCacheListTail");
extern int SS_TieCacheListTop[4] __asm__("SS_TieCacheListTop");
extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");
void ResetTieLightingCache() __asm__("ResetTieLightingCache");

GAME_SECTION(ResetTieLightingCache) void ResetTieLightingCache()
{
	TieInstance *ptie;
	int ip;
	TieCache = MemSlots.tie_cache;
	TieCacheList = TieCacheListBuf;
	TieCacheListHead = 0;
	TieCacheListTail = 0;
	TieCacheListTop = 0;
	for (ptie = TieInstances; ptie != TieInstanceEndV[0]; ptie++) {
		ptie->cache_size = 0;
		ptie->cache_loc = 0xffff;
		ptie->cache_lod = 0xff;
	}
	if (*gNumLocalHeroes >= 2) {
		for (ip = 0; ip < *gNumLocalHeroes; ip++) {
			TieInstance *ptie;
			SS_TieCacheListHead[ip] = 0;
			SS_TieCacheListTail[ip] = 0;
			SS_TieCacheListTop[ip] = 0;
			for (ptie = SS_TieInstances[ip]; ptie != SS_TieInstanceEnd[ip]; ptie++) {
				ptie->cache_size = 0;
				ptie->cache_loc = 0xffff;
				ptie->cache_lod = 0xff;
			}
		}
	}
}

JUNK_ASM(func_004E4B38,
	"\tlui $31, (0x70000000 >> 16)\n"
	"\tnop\n"
	"\tlui $31, (0x70000000 >> 16)\n"
	"\tnop\n");
