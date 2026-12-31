// Shared level code, .text piece game/guber/GuberEvent.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", Update__10GuberEvent);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", PostUpdate__10GuberEvent);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", NetEventMessageCallback__10GuberEventP21NetTypeConnectionInfoiiPv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", DispatchEvent__10GuberEventP10GuberEvent);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", FreeEvent__10GuberEventP10GuberEvent);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", reset__10GuberEvent);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", getEventSize__10GuberEvent);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", ReNewMe__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", GetPlayerInput__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", UpdateRemotePad__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", UpdateBehaviorCameraPosRot__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", DoBehavior__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", Remote_CanUseQuickselect__FP10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", Remote_WantsToUseQuickselect__FP10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", SpecialHackyMimicingLocalQuickSelectUp__FP10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", Update__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", UpdateSynchronization__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", UpdateGadgetsOwned__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", UpdateGadgetEvents__10RemoteHeroi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", ZeroMovement__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", AllowRemoteLedgeGrab__10RemoteHero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", AllowRemoteDeath__10RemoteHero15HERO_STATE_ENUM);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", SynchronizeOutOfBadState__10RemoteHero15HERO_STATE_ENUM);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/GuberEvent", GB_RemoteHeroDeletionCallback__FP10tNW_Player);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/GuberEvent", func_00_006EE920); // func_006EE920.s
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/GuberEvent", func_00_006EF318); // func_006EF318.s
