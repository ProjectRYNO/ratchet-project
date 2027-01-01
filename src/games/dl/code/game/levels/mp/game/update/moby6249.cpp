// Level image mp, .text piece game/update/moby6249 at 0x00405950 (0x4f70 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

#include "mobyutil.h"

void func_00406080(MobyInstance *pMoby, vec4 pos) __asm__("func_00406080");
void func_00409B58(MobyInstance *pMoby) __asm__("func_00409B58");
void func_00409DE0(MobyInstance *pMoby) __asm__("func_00409DE0");

SAME_AS_BOOT(M6249_UpdateDamage, M6249_UpdateDamage);
SHARED(UpdateMoby_6249__FP12MobyInstance, UpdateMoby_6249__FP12MobyInstance);
SAME_AS_BOOT(SpawnMoby6249, SpawnMoby6249);
GAME_SECTION(func_00406060) void m6249CallWithVarsVec(MobyInstance *pMoby)
{
	func_00406080(pMoby, *(vec4 *)pMoby->pVar);
}

SHARED(func_00406080, func_00406080);
SHARED(func_004065B8, func_004065B8);
SAME_AS_BOOT(func_004066A8, InitForCheats);
SHARED(func_004066B0, func_004066B0);
SHARED(func_00406800, func_00406800);
JUNK_ASM(func_00407840,
	"\tsb $2, 0x20($4)\n");
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_00407848);
SHARED(func_00407B58, func_00407B58);
SHARED(func_00407E20, func_00407E20);
SHARED(func_00407E70, func_00407E70);
GAME_SECTION(func_00408198) void m6249Update(MobyInstance *pMoby)
{
	func_00409B58(pMoby);
	func_00409DE0(pMoby);
}

SAME_AS_BOOT(func_004081C8, M8263_DrawScreenFlash);
SHARED(func_00408218, func_00408218);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby6249", func_004087A0);
SHARED(func_004089B8, func_004089B8);
SHARED(func_00409460, func_00409460);
SAME_AS_BOOT(func_00409B50, func_0053E158);
SHARED(func_00409B58, func_00409B58);
SHARED(func_00409DE0, func_00409DE0);
MobyInstance *SpawnMoby_639(M639_paramInit *params, vec4 &pos, MobyInstance *parent, vec4 *offset) __asm__("SpawnMoby_639");
extern M639_paramInit D_38E060 __asm__("D_38E060");
GAME_SECTION(func_0040A060) void m6249SpawnFlash639(MobyInstance *pMoby)
{
	M639_paramInit params = D_38E060;
	SpawnMoby_639(&params, pMoby->pos, 0, 0);
}

SHARED(func_0040A0C0, func_0040A0C0);
SHARED(UpdateMoby_6295__FP12MobyInstance, UpdateMoby_6295__FP12MobyInstance);
SAME_AS_BOOT(func_0040A768, SpawnMoby_6295);
