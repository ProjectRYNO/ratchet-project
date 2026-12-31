// Shared level code, .text piece game/guber/Hero.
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

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", InitStuff__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateTweaker__4HeroR11HeroTweaker);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateAllTweakers__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005D19C0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateGadgetLights__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", LightFX__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", MtxEffects__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", RegisterFontDrawFX__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", PostDrawFX__4HeroP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", PostPreDrawFX__4HeroP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", FontDrawFX__4HeroP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateGadgetGlows__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateShadow__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", CaptureJoints__4HeroP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", BuildSubSkeletonFrame__4HeroP12MobyInstanceT1PCii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateGunElbow__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005D8D20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005D91A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005D98A8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005D9F20);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", CheckFireGrindRailGadget__FP4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateGrind__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005DB660);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", ArmSequenceSharesIdleBlender__4HeroiRf);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateGameplayAreaMap__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateHeadBlender__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", NeedsArmBlender__4Heroii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", AttachArmBlender__4Heroibiii);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateArmBlender__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateFiringBlender__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", CreateGadgets__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateGadgetsPosAndRot__4HeroP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005DF3D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005DF8D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005DF970);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005DFB00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005DFB28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", Explode__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", HandleGotHit__4HeroP17tNW_GetHitMessage);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005E3640);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", CheckForStrafeMode__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", Move__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", StickStrength__4HeroR4vec4);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", GroundSafety__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", CollPushCore__4Heroi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", CollPush__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdatePos__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateMagneticLean__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", RotateTowardNormal__4HeroR4vec4R4mtx4fffP5vec4f);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", MatchGroundSlopeSpherical__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", MatchGroundSlope__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateQueuedSounds__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", Collision__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", Hero_PushOffVehicle__FP4HeroP12MobyInstancef);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", PostCollision__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", CollBottomBumpMotion__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005EE558);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005EE888);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", CheckStateTypeHistory__4Hero14HERO_TYPE_ENUMi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", IsGadgetButtonDown__4Heroi);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateBackpackAnim__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateAnim__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", GravityType__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005F2D60);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005F2EC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005F2FD0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005F38D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005F3918);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005F4720);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005F5660);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", func_005F5B80);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", GetWeaponTarget__4HeroR4vec4T1fffffiPP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", GetWeaponTargetWithSwitching__4HeroR4vec4T1fffffiPP12MobyInstance);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", GetIgnoreList__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateFailsafeRing__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", ResetFailsafeRing__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdatePowerups__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", CalculateHeroExperience__4HeroRiN21);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", CalculateHeroLimitBreak__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UseLimitBreak__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", UpdateExperience__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", SetupAnimationSharing__4Hero);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/guber/Hero", GetParentPlayerFromNetObject__FP12MobyInstance);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/guber/Hero", func_00_006B19E8); // func_006B19E8.s
INCLUDE_ASM("build/levels/01/asm/nonmatchings/game/guber/Hero", func_01_00690CF8); // func_00690CF8.s
