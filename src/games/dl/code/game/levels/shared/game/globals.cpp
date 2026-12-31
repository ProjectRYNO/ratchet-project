// Shared level code, .text piece game/globals.
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Shared level code". Each function here is in two or more level images (and not in
// boot); their level sources list it as SHARED(name, shared_name). Decompile it here,
// once: every image links the compiled function. INCLUDE_ASM points at the split of the
// first image that has it (mp, then 00, 01, ...); a trailing comment names the .s file
// when the shared name was qualified. Write C with GAME_SECTION and the shared name, exact
// to the letter, and check it with that image's level-check, then every image that lists it.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/globals", RebootToFrontEnd);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/globals", func_004E2B60);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/globals", func_004E2CA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/globals", func_004E2D38);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_00568C08); // func_00568C08.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_00568DB8); // func_00568DB8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_00568EF0); // func_00568EF0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_005690A0); // func_005690A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_00569138); // func_00569138.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_00569378); // func_00569378.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_00569478); // func_00569478.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_005698E0); // func_005698E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_00569918); // func_00569918.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_00569B50); // func_00569B50.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_00569CB0); // func_00569CB0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_00569EA0); // func_00569EA0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_00569ED8); // func_00569ED8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056A0F8); // func_0056A0F8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056A2C0); // func_0056A2C0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056A328); // func_0056A328.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056A828); // func_0056A828.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056A978); // func_0056A978.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056AA58); // func_0056AA58.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056AAD8); // func_0056AAD8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056AAF8); // func_0056AAF8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056AD80); // func_0056AD80.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056B038); // func_0056B038.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056B1D8); // func_0056B1D8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056B370); // func_0056B370.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056B5B0); // func_0056B5B0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056B640); // func_0056B640.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056B6E0); // func_0056B6E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056B7A0); // func_0056B7A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056B840); // func_0056B840.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056B900); // func_0056B900.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056B9D0); // func_0056B9D0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056BC58); // func_0056BC58.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056BF28); // func_0056BF28.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056BF60); // func_0056BF60.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056C2F8); // func_0056C2F8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056C450); // func_0056C450.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056C5A0); // func_0056C5A0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056C6C0); // func_0056C6C0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056C7E8); // func_0056C7E8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056C878); // func_0056C878.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056CCC8); // func_0056CCC8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056CDB0); // func_0056CDB0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056CE60); // func_0056CE60.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056D030); // func_0056D030.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056D0C8); // func_0056D0C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056D280); // func_0056D280.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056D560); // func_0056D560.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056D620); // func_0056D620.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056D698); // func_0056D698.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056D6C8); // func_0056D6C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056D6F8); // func_0056D6F8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056D748); // func_0056D748.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056D7D8); // func_0056D7D8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056D850); // func_0056D850.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056D9B0); // func_0056D9B0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056DB18); // func_0056DB18.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056DC88); // func_0056DC88.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056DD58); // func_0056DD58.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056DE68); // func_0056DE68.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056DF50); // func_0056DF50.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056DFC0); // func_0056DFC0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056E120); // func_0056E120.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056E200); // func_0056E200.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056E278); // func_0056E278.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056E4B0); // func_0056E4B0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056E630); // func_0056E630.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056E7A8); // func_0056E7A8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056E7F8); // func_0056E7F8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056E858); // func_0056E858.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056E8E0); // func_0056E8E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056E9D0); // func_0056E9D0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056EA38); // func_0056EA38.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056EB98); // func_0056EB98.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056ED38); // func_0056ED38.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056EE18); // func_0056EE18.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056F250); // func_0056F250.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/globals", func_01_0056F298); // func_0056F298.s
INCLUDE_ASM("build/levels/04/asm/nonmatchings/game/globals", RebootToFrontEnd_04); // RebootToFrontEnd.s
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/globals", RebootToFrontEnd_06); // RebootToFrontEnd.s
INCLUDE_ASM("build/levels/08/asm/nonmatchings/game/globals", RebootToFrontEnd_08); // RebootToFrontEnd.s
INCLUDE_ASM("build/levels/10/asm/nonmatchings/game/globals", RebootToFrontEnd_10); // RebootToFrontEnd.s
