// Level image mp, .text piece unknown/003cf728 at 0x003cf728 (0x4f78 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

#include "types.h"

struct MobyInstance;

void *FindEvent(MobyInstance *pMoby, s32 type, bool remove) __asm__("FindEvent__9GuberMobyP12MobyInstanceib");

SHARED(func_003CF728, func_003CF728);
GAME_SECTION(func_003CF798) int hasEvent0(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 0, false) != 0;
}

GAME_SECTION(func_003CF7C0) int hasEvent1(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 1, false) != 0;
}

GAME_SECTION(func_003CF7E8) int hasEvent2(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 2, false) != 0;
}

GAME_SECTION(func_003CF810) int hasEvent3(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 3, false) != 0;
}

SHARED(func_003CF838, func_003CF838);
SHARED(func_003CF860, func_003CF860);
SHARED(func_003CF888, func_003CF888);
SHARED(func_003CF8B0, func_003CF8B0);
SHARED(func_003CF8D8, func_003CF8D8);
SHARED(func_003CF900, func_003CF900);
SHARED(func_003CF948, func_003CF948);
SHARED(func_003CF970, func_003CF970);
SHARED(func_003CF9E8, func_003CF9E8);
SHARED(func_003CFA10, func_003CFA10);
SHARED(func_003CFA38, func_003CFA38);
SAME_AS_BOOT(func_003CFC00, InitForCheats);
SAME_AS_BOOT(func_003CFC08, mode_creditsInit);
SHARED(func_003CFC28, func_003CFC28);
SHARED(func_003D0CA8, func_003D0CA8);
SHARED(func_003D0E68, func_003D0E68);
SHARED(func_003D0FD0, func_003D0FD0);
SHARED(func_003D11D8, func_003D11D8);
SHARED(func_003D1240, func_003D1240);
SHARED(func_003D12E8, func_003D12E8);
SHARED(func_003D13C0, func_003D13C0);
SHARED(func_003D33A0, func_003D33A0);
SHARED(func_003D34C0, func_003D34C0);
SHARED(func_003D34F8, func_003D34F8);
SHARED(func_003D35F8, func_003D35F8);
SHARED(func_003D3EB0, func_003D3EB0);
SHARED(func_003D3F60, func_003D3F60);
SHARED(func_003D40D0, func_003D40D0);
SHARED(func_003D41F8, func_003D41F8);
SHARED(func_003D4268, func_003D4268);
SHARED(func_003D4420, func_003D4420);
