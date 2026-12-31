// Shared level code, .text piece game/missionfunc.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionfunc", MF_ClearAllCallBacks__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionfunc", MF_AddSpawnPoint__FP4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionfunc", func_004F6D70);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionfunc", func_004F70A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionfunc", func_004F7100);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/missionfunc", func_004F7170);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", MF_HandlePreBufferMission__Fv);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", MF_PreBufferMission__Fi);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", MF_MissionInit__Fv);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", MF_CompleteMission__Fv);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", MF_RegisterCallBack__FPPFP12MobyInstance_bPP12MobyInstanceiPFP12MobyInstance_bP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", MF_ExecuteCallBack__FPPFP12MobyInstance_bPP12MobyInstancei);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", MF_GivePreMissionRewards__Fv);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", MF_GivePostMissionRewards__Fv);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", MF_CheckObjective__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", MF_CheckObjectiveSuccess__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", MF_CheckObjectiveFailure__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", MF_HandleSlaveObjective__FP12MobyInstance);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", MF_ResetSpawnPoints__Fv);
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", func_01_00586138); // func_00586138.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", func_01_00586160); // func_00586160.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", func_01_005864C8); // func_005864C8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", func_01_00586540); // func_00586540.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", func_01_00586750); // func_00586750.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", func_01_00586830); // func_00586830.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", func_01_005868E0); // func_005868E0.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/missionfunc", func_01_00586920); // func_00586920.s
