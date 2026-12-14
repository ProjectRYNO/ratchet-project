# Guber recovery and coordination

Updated: 2026-12-13. Owner: Codex Guber conversation.

## Scope and coordination

Troy assigned the entire `code/game/guber/` folder, requiring byte-exact
replacements. Root `code/game/*.cpp` work belongs to the separate Claude Code
conversation; preserve that work. No shared builds, harvest, or `/tmp/ckroot`
changes are permitted from this task. The lead integrates shared manifests,
Makefile changes and performs isolated snapshot builds.

Assignments used in this session (all workers are now finished):
- Lead: GuberMoby.cpp, Team.cpp, LocalHero.cpp, MessageHandlers.cpp and GameController.cpp; shared integration and verification.
- guber_core: Guber.cpp, Master.cpp and Hero.cpp.
- guber_event: GuberEvent.cpp, LevelBox.cpp and GadgetBox.cpp with owner headers.
- guber_func: GuberFunc.cpp and Vehicle.cpp with owner headers.

Existing headers are shared: coordinate extensions and preserve known layouts.
Scratch and inventory: `build/guber-work/` (ignored). This document is the durable
handoff. Ghidra reconnected after Troy opened the program. The local TCP bridge at 8089
resolves `/Ratchet 4/PS2/NTSC-U/Retail_scus_974.65.elf` to
`DL_Retail_BootELF_974.65.elf`, r5900:LE:32:default. Dynamic tools were not exposed
by the client; read-only HTTP endpoints from `/mcp/schema` were used. No database
edits were made. Retail split assembly/ELF remains authoritative.

## Verified checkpoint, 2026-12-13

**InitBodyState is complete and enabled in the default build.** Snapshot
/tmp/guber-checkpoint.XtpSkW compiled 361/400 functions (90.25%) with
121,532/236,292 body bytes (51.43%). All 238,404 module bytes and all 12
compiled tables (2,040 bytes) match retail. The loaded image matches the
previous baseline with 726 existing differing bytes outside Guber.
The split, link and slot audit passed. No gameplay test was performed.

The user approved empty compiler barriers specifically for InitBodyState.
The barriers emit no machine instructions. The jump reset barrier reads
the position and descend fields and reserves $2 through $5 across the
boundary, keeping the immediate loads after the reset. File-local inline
helpers avoid two extra out-of-line copies of the splash calculation.
The standard SN flags are unchanged. The linker resolves PlayerAttackDefs
to 0x003d3a28. Both functions in HeroInitBodyState.cpp now match.

Run the following in the isolated dl build directory after linking.

~~~sh
python3 TESTS/trace_init_body_state.py /ProjectRYNO/assets/dl/boot.elf --linked build/boot_elf.elf --details
python3 TESTS/check_guber.py /ProjectRYNO/assets/dl/boot.elf build/boot_elf.elf build/code
~~~

The first check reports zero of 4,615 differing words and zero of 154
differing table entries. The second verifies the 0x481c-byte compiled
symbol and all linked Guber bytes. Prior experiments below are historical.
The old opt-in switch and private link definition are no longer needed.

`DOCS/progress/GUBER.json` records the final verified source state. `TESTS/guber_inventory.json` preserves retail entry sizes and
module bounds; `TESTS/check_guber.py` proves each replacement is an actual compiled
function with its original entry, size, section, and linked bytes. It checks all
module bytes, not relocation-masked comparisons alone. `TESTS/check_guber_layouts.py`
checks recovered layouts with the real SN compiler/assembler.

The isolated build script/logs/artifacts are in `build/guber-work/`. The snapshot
excludes generated `code/asm` while copying, then regenerates it with split. It
retains the established snapshot-only DnsCache.h case alias and unrelated Medius
D_168BAC linker alias. No shared build or Claude checkpoint was changed.

## Evidence and continuation

- GuberFunc's damager walk follows at most eight parent links in retail; the
  prototype's unbounded loop is not equivalent. The recovered bounded expression
  preserves retail behavior and instruction output.
- SN bool storage is four bytes. Retail byte fields use explicit u8; callback
  data, pointer widths, signed loads, and bitfields are checked against retail.
- Event allocation and payload copies preserve retail ordering and wrapping.
- GuberMoby initialization and migration stores need the documented source order
  to reproduce scheduled retail stores. Event scalar writes use inline helpers
  to reproduce stack-slot reuse.
- LevelBox unlock tests preserve signed shift semantics through inline helpers.
- GadgetBox clamping uses a fixed-limit reference helper; its identical switch
  branches preserve observed retail control flow. Do not simplify without checks.
- Shared `dead_reckon.cpp` received a coordinated owner-header merge required by
  Vehicle: complete tDR_Vars in dead_reckon.h, replacing three unknown stores with
  the verified position-history fields. DR_InitVars remains byte-exact. This is
  the sole necessary root-source exception; unrelated root work is preserved.

The C++ replacements use the documented VU0, MMI and scalar helpers.
No slots were widened. Original recovered function and variable names are
retained per Troy's correction (`PlayJumpLandSound`, not a new module prefix).
Flat existing linkage labels such as `GetTeam___dupe4` remain unchanged; original
source names use overloads where necessary. Global names include `LocalHostId`,
`sFreeEventList`, `sUsedEventList`, `pNetMobyClassEventHandler`, and
`s_juggernautIndex`.

39 split entries remain explicit assembly. They include additional suspected
remnants, so do not describe that number as a confirmed real-function count.
No worker, probe, or build from this task remains active. No commits were made.
The separate root-game progress CSV/summary was preserved; this report is scoped.

## Inventory

| Module | Compiled | Retained assembly entries | Classified debris |
| --- | ---: | ---: | ---: |
| GadgetBox | 76 | 1 | 7 |
| GameController | 26 | 5 | 2 |
| Guber | 11 | 0 | 0 |
| GuberEvent | 7 | 0 | 4 |
| GuberFunc | 14 | 0 | 5 |
| GuberMoby | 18 | 0 | 4 |
| Hero | 153 | 22 | 35 |
| HeroBehavior | 6 | 4 | 0 |
| HeroInitBodyState | 2 | 0 | 0 |
| HeroTransitions | 2 | 4 | 1 |
| LevelBox | 17 | 0 | 3 |
| LocalHero | 1 | 0 | 0 |
| Master | 3 | 0 | 2 |
| MessageHandlers | 1 | 0 | 0 |
| Targeting | 1 | 1 | 0 |
| Team | 2 | 0 | 0 |
| Vehicle | 21 | 2 | 9 |

## Toward 95%

PlayFootStep, ScaleMotion, ScaleRelativeZ and MulScalarRelativeZ passed
the full link in Hero.cpp. Each uses an explicit binding to the EE's
hardwired zero register. PlayFootStep selects zero when the ground is
not magnetic. The three motion routines use the register in a 64-bit
C++ addition so SN GCC emits the retail register copy. There is no inline
daddu instruction, new helper or empty barrier. In the two relative-Z
routines the paired vector loads keep the copy after the matrix load.
These matches supersede the scratch notes below.

RotateAroundPoint passed the full link after placing the rotation load
after the pivot transfer. The real qmtc2 operation uses the memory
clobber described in GAME_VU0.md. No empty barriers were added.

Current candidates under build/guber-work (ignored, not counted):

- u217.cpp, UnderwaterTransitions, 46/48. The two volatile loads at
  0x20/24 are reversed. Returning zero through a shared label fixed
  the branch delay slot. Reversing the loads in C++ schedules 0.4f
  too early (u219.cpp). SwimSurfTransition in t87/swim12.cpp has two
  similar pairs among its 12 differences.
- t87/ca3.cpp, DoBehavior_Jump (FUN_0052cba8), 633/636. The first
  water cluster is solved with vmove/vmul/vaddy together. Behavior.z
  loads before the branch at 0x96c instead of after the delay slot.
  Before integration bind CollDamageMobyDirect___dupe2 and reconcile
  CollMobysSphere_Fix with the existing collision record declaration.
- h87/ThrowWrenchBest.cpp differs by ten words in the second rotation.
  h87/xbest7.cpp for Turn3D_XYZ still differs by seven. Keep the existing D25 limits.

- g87/eg7b.cpp is an unverified reconstruction of GameControllerEndGame.
  Keep its uppercase placeholder until it matches and is registered.
- For the particle functions, water90base.cpp is six words off and
  lv10.cpp is ten off. w238.py tested memory clobbers and point binding.
  lv239.py through lv243.py tested the utility pointer and grouped trig
  transfers. None improved the original scores. t86/b2m.cpp loads a
  vector constant from memory rather than building 1.15f in a GPR.
  b224.cpp gets the constant but misses the qmtc2 delay slot.

The 356/400 checkpoint adds UpdateReactionEffects and
_GameControllerHandleReceivedKillMessage. Both match at full link.
D_220BB8 uses GAME_GP_DATA like D_220BB0. The GameController game-over
record now includes team and player statistics through 0x730, using
the tTeamStats and tGameOverData layouts in dltypes.txt.

## Toward 90%

Six more linked matches are needed for 90%. The following scratch paths
are relative to build/guber-work and are excluded from the build.

- g87/jh33b.cpp has 627/636 matching words for the proposed DoBehavior_Jump
  (FUN_0052cba8). At 0x65c..0x668 the vector store and scalar multiply must
  precede the vector move and multiply. At 0x974..0x984 load behavior.z
  before 1.5f. Reordering the four declarations and combining the two VU
  operations did not resolve these. Leave the assembly symbol unchanged.
- h87/Turn3D_XYZBest.cpp is seven words off. h86/GetJumpPeakBest.cpp
  has four differences at 0x4c and 0xc0..0xc8.
- u185.cpp retains the six-word UnderwaterTransitions attempt. The union
  variant in u185.py gets bc1t but still moves the position load too late.
- g87/ev5b.cpp has eight differences in HandleEvent, including three stack
  addresses formed with ori instead of addiu. Pointer casts in ev186.py
  did not improve this. See h87/notes.txt, g87/NOTES.md and t87/NOTES.txt
  for the workers' experiments. Only the linked inventory counts as progress.

Turn3D passed the full link with the fffi argument order in dlfuncs.txt.
Keep the matrix transform together and extract both scalar components in
the same MMI expression. RotateAroundPoint remains two words off in
build/guber-work/r2g.cpp (0x0c and 0x10) and rot2.cpp (0x1c and 0x20).
GB_FindValidResurrectionSpot still schedules the 4.0f constant early
in g86/r22b.cpp. Moving radiusScale around the vector operations did
not change the result.

SetBankTwistSway and DoBehavior_JumpAttack passed the full link. Keep
armScale in f12 across all three branches. The jump attack uses a 0x30-byte
collision damage record at offset 0x20 in the local workspace.

FPS_SetCamera matches all 255 instructions. The resetHeight and reset
paths differ by the VU0 vector reload. Preserve the source line with
the gain and division for the final camera pitch adjustment.

DoBehavior_NonMoving and DoBehavior_Walk passed together. Preserve the
rate and speed division on one source line in DoBehavior_NonMoving
because the SN assembler interlock changes with debug line boundaries.

JumpThrustGrav and RelativeXYComponent are linked. Hero.h now defines
the prototype's HeroNPJumpThrustStage. The inverse rotation in
RelativeXYComponent follows GetHeroRelativeGroundAngs with a different
stack layout and returns the local XY length.

mp_PlayHelp now matches. The message tag table at 0x003d3e48 is const.
This lets SN issue both address calculations before the two loads. Keep
the help queue layout consistent with the file-local type in help.cpp.

Death, UpdateWalkAnim, JumpTranslation, DoBehavior_ComboAttack and
DoBehavior_FlailAttack passed the full link. Death uses playerStateMessageId[4]
at 0x00212108 and ST_PlayerStatistics at 0x0020b480. TheGame.m_ResetWorld
is at 0x003392a8. Its field offset and the 0x2a0 player statistics stride
come from dltypes.txt. The retail DeathsPerLevel modulus is 20.

The const walk speed table view and the small-data declaration for
PlayerWalkTransDelta reproduce the retail instruction order. UpdateWalkAnim
replaces FUN_00521818 in the symbol map and inventory.

## 2026-12-13 Guber batch

Reached 340 verified functions (85%). The seven latest matches are
all in Hero.cpp. SendGetHitMessage at 0x005198b8 uses tNW_GetHitMessage
and the three arguments read by retail. The prototype also names two
trailing parameters that retail never reads. The MMI load and paired
pextuw and mtc1 reproduce the momentum extraction. The uppercase symbol,
inventory and manifest now use the recovered name.

For the next session, rot2.cpp has two swapped instructions at 0x1c
and 0x20 in RotateAroundPoint. UnderwaterTransitionsBest.cpp reached six
differences in u129.py (variant 2090). t87/predict.cpp has eight
differences in PredictLand. g87/wa10b.cpp has ten differences
in UpdateWalkAnim. These candidates remain outside production.
No additional D25 exceptions were used.

KneeBumpMotion matches all 320 words. Use CollOutput.normal directly
at offset 0x40. Preserve the destination address across ScaleRelativeZ
with a bitwise union so SN keeps $18 separate from the argument.

Resurrect matches at 0x0051a110. The mission spawn point and multiplayer
respawn paths share one function. Verified the renamed callees in the
full linked image, including GB_GetCOOPRespawnHoverBike and MakeAvailable.

CreditKill matches at 0x0051a998. The prototype identifies the function
and its tNW_KillDeathMessage argument. Updated the uppercase placeholder
in symbols_text.txt, the manifest and the Guber inventory.

GetIdealThrustFromPad matches in Hero.cpp. Preserve 128-bit register
precision for $16 and the packed input built with pextlw and pcpyld.

The preceding two matches are ScaleRelativeXY and MulScalarRelativeXY in
Hero.cpp. xySplit.cpp separates the scalar transfer from the initial
matrix load. mulClean.cpp uses a union for the X scalar and a float
for Y, preserving two copies from the original register.

Troy kept D25 unchanged. Do not insert daddu helpers for ScaleMotion,
ScaleRelativeZ or MulScalarRelativeZ. zx0.s shows the self-copy in the
branch delay slot. In zx.cc.sched2 it appears in the correct position
but SN removes it before emitting zx.s. No new barriers are permitted.

The preceding six matches are
VerticalThrust, KillGadget, WallSloopMotion, GetHeroRelativeGroundAngs,
WhoHitMe and SpawnLavaAssParticles. All are in Hero.cpp.

The preceding batch added GetGroundCollTestVecs,
CheckForSquattingYourAss, AddGravity, GetAutoTargetMoby, ComputeTargetScore,
ComputeTargetScoreSpherical and CheckFloorOkAhead.
The squat check keeps its float limit and state comparisons local to the loop.
The target score uses distinct yaw and elevation temporaries. Keep FastArcTan
declared before both scoring routines. WallSloopMotion now matches. VEC_LOW_ORDERED
with the zero register keeps the second andi in its retail delay slot.
The same transfer in SpawnWaterSplash reduces differences from 12 to six
in water90base.cpp. The initial position stores and a trig store remain.

In g87/NOTES.md, fp19b.cpp has
three mismatches for ToggleFPSMode around the Level branch. ev5b.cpp has
eight for HandleEvent including three stack address calculations. mp_PlayHelp
in b75/mp_PlayHelpBest.cpp swaps the load and address calculation at +0x88.
GB_CheckForCheaters in g85/ck.cpp swaps the byte store at +0x10c with
the loop index reset. The explicit back edge in ck100.py made this worse.
help89.py through help92.py tried pointers, local register bindings and
index widths without resolving it. The byte-offset variants in mp100.py
also failed. ScaleMotion in sm2.cpp now differs by two words. Using sqc2
for the behavior vector fixed the final store order. The scale transfer
still needs mfc1 $2 then daddu $2,$2,$0. sm111.py and sm112.py varied
operand constraints, type widths and register bindings without matching.
RotateAroundPoint in h87/r8save.cpp has eight differences. CheckGrindAtPos
in g87/gr5b.cpp differs at 91 words, including sd/ld vs sq/lq saves.

WhoHitMe matches with explicit parent traversal and shared exit labels.
This prevents loop-invariant hoisting of three class and gadget constants.
The CollDamage symbol resolves to CollOutput + 0x80. SpawnLavaAssParticles
uses MU.GetVectorSphere and the prototype SpawnPart_004 and SpawnPart_025
signatures. Both linked exactly. SpawnLavaDeathParts remains ten words
off in lv10.cpp, and Turn3D has five prologue saves out of order in turn5.cpp.
GetHeroRelativeGroundAngs matches using fastSqrt and an unpinned sine
temporary with FLOAT_BITS_ORDERED on the Z rotation. ForwardThrust in
t87/fw7.cpp is seven words off, including two similar rotation swaps.
KillGadget now matches at 0x174. Its old ID test must remain even though
the compiler merges the final slot checks. See g87/KillGadgetBest.cpp.
VerticalThrust now matches with the e constraint on the magnitude input
to qmtc2. That keeps the transfer on $2 during delay slot optimization.
The linked 0x1b8 function uses the existing Hero.cpp signature.
UnderwaterTransitions remains eight instructions off in h87.

SpawnWaterBubbles still needs the immediate transfer scheduled in the branch
delay slot. See h87/notes.txt for variants. No explicit waits were added.

The preceding three additions
are IsTired, SpawnWaterWake and CancelGravity. All three are in Hero.cpp.
IsTired matches in C++ with the health ratio calculated on its own line.
For CancelGravity the ground normal uses vf0w as the vrsqrt numerator.
The assembler emits the timing instructions. This also works for five
existing Hero calculations and the shared vehicle exit helper after
separating ACC operations and the square root.

SpawnWaterWake calls SpawnPart_046 with the prototype signature from
dlfuncs.txt. The final water height pointer is passed in $6. The root
partupd.cpp implementation calls that register an integer lifespan.
Both encode the same call ABI. Leave investigation of the root definition
to the root owner.

Troy declined representing unidentified stack space in JumpOrSnapJumpCheck.
Keep it in assembly until the locals are identified. dlfuncs.txt confirms
hitFrame at sp-0x30, which is offset 0x20 in the retail 0x50 frame.
Do not use empty barriers outside InitBodyState.

Workers finished. Scratch under build/guber-work includes h86/p2.cpp
(GetHeroRelativePolarVector swaps the stack adjustment and vector load),
g86/r22b.cpp (GB_FindValidResurrectionSpot has five differences at the
4.0f load), t86/b2m.cpp (SpawnWaterBubbles loads a literal from memory
instead of an immediate), and t86/s12.cpp (SpawnWaterSplash has 12
differences). None of those candidates counts toward coverage.

The preceding pass added six.
ThrustToMotion uses two separate D25 zero loads to construct the vector.
SpawnWaterDrops uses a contiguous MMI rotation and two low-word transfers.
The remaining four are GetAnimScaledVal and three Vehicle functions
(GB_VehicleExitPassenger, GB_VehicleExitDriver and GB_GetCOOPRespawnHoverBike).
Troy approved the two individual FPU conversion helpers in HeroMath.h for
GetAnimScaledVal. The SN disassembler prints trunc.w.s for the same encoded
word as retail cvt.w.s. Keeping the intermediate in an FPU register avoids
an extra transfer pair. No other function needs these helpers.

Updated 19 uppercase FUN_ symbols for compiled functions with source names,
including SetGadgetLevel. GetGadgetEvent___dupe2 distinguishes the GadgetBox
link name from Hero's GetGadgetEvent. Lowercase func_ and assembly-only names
remain unchanged. Run a fresh isolated split before comparisons with new names.

The earlier batch added 31 exact functions.

Scratch h85/foot7.cpp has seven mismatched words for PlayFootStep.
h85/GetHeroRelativePolarVectorBest.cpp has 11, including the stack
adjustment and pextlw ordering. u85.py got UnderwaterTransitions to eight
differences. g85/ck.cpp still swaps the byte store and index initialization.
ScaleMotion
(sm4.py) differs at +0x08, +0x10, +0x3c and +0x54 due to the scale
register and store order. No new empty barriers were used.

The last four matches in that batch are InitTweakers, SurfBob, GB_DisplayGameOverMsg
(including the switch table at 0x003d4c90) and GB_GetNumVehicles. The split, inventory and compiled slot now
agree on the start of Vehicle at ROM 0x43cbd0. The total entry count is unchanged.
Scratch hit80.py reached two differences for SendGetHitMessage at +0x38
and +0x3c. The grouped MMI variant regressed. WhoHitMe needs a different
second switch tree (h80/who.py).

The first 27 matches today add 16 Hero, nine GadgetBox and two Vehicle
functions. This includes the previously pending GB_QueuePrintMsg, both
vehicle entry checks, and four jump tables. Both state tables use the
Hero enums from HeroInitBodyState.h. Empty barriers remain exclusive to
InitBodyState. The other AI owns the root game sources and shared tools.
Use build/guber-work/checkpoint80.sh to copy tools into a private snapshot.
The Qo2UrW snapshot needed a make retry after the assembler stalled on
space.cpp. The slot audit and comparison to the previous baseline passed.

ConvertToJuggernaut preloads the next entry in the original loop delay
slot. The last load reads ObjectList immediately after the ten player
pointers and discards it. The prototype's 70-byte message buffer starts
at 0x003392b0. For SpawnBackpack, keeping the two interface checks separate
preserves the hero pointer in the gravity load. For HandleLockon, a vec4f
temporary for the length preserves the store in the floating branch delay slot.

Local scratch under build/guber-work includes h80 (Hero), g80 (GadgetBox
and Vehicle), t80 (GameController and water effects). QueueGadgetEvent is
the one remaining GadgetBox entry. Its callee-save widths still differ.
GetJumpPeakBest.cpp has four differences. Keep all unmatched candidates
out of the shipped source and progress tally.

## 2026-12-12 Guber batch

Stopped at the requested 70% checkpoint. Eleven additional definitions
passed the full link and retail checks. All workers stopped. Empty compiler
barriers remain authorized for InitBodyState only.

- Hero gained KillLoopingSounds, ForwardComponent and RelativeZComponent.
- GuberMoby finished with GetMasterHandler and GetBestMaster.
- GadgetBox gained Init, ActivateMod and the post-FX AddPoolMod overload.
- GameController gained GB_DisplayFragMess. Keep the GP definition of
  g_CurrentFontName after this function for its absolute load.
- Targeting gained GB_SetGunpointMobyIfTarget. The prototype remoteTarget
  XOR and retail load identify g_nethash at 0x0021db4c.
- Vehicle gained GB_VehicleCheckBadHotSpot. The original 0x0053e118 slot
  starts with eight bytes of orphaned epilogue. The switch at 0x0053e120
  matches the prototype cases and all 13 words at 0x003d47d0. The split
  adds one inventory row and one debris region. It removes eight debris
  bytes from the function byte denominator and keeps 400 functions.

Next candidate in local build/guber-work/b109/GB_QueuePrintMsgBest.cpp
passed the object comparison only. Verify GB_msg02 at 0x003552a0 and the
two timer aliases before linking. No credit taken. The gc109 candidate
for GB_CheckForCheaters and hero109FUN_005198b8.cpp each have a pair of
swapped instructions. Continue with ordinary C++ scheduling.

## Previous Guber batch

Seven additional functions passed the full link and retail checks.
Hero adds RotateAroundCG, GetSnapJumpSnapWindow and FriendlyToTeam.
Vehicle and GuberMoby add their FriendlyToTeam overrides. GameController
adds GB_CheckResurrectionSpot and GB_UpdatePlayerHillTimeList. The three
team checks use a narrow comparison result to preserve the transfer from
$2 to $4. Separate VU transfers preserve the pivot setup before the call
in RotateAroundCG. No new empty compiler barriers were used.

CheckForSquattingYourAss is still assembly. Scratch sqbase108.cpp uses
a backward branch and an explicit vector of ones to avoid hoisting death
state constants. It matches the prologue up to offset 0x54, where retail
has a loop alignment nop. The first vector loads also need rescheduling.
sq108 through sq113 tested register constraints and alternate loops.
GetGadgetLevelDef still has a reversed pointer add and return-address
reload at offsets 0x28 and 0x2c. See event/GetGadgetLevelDef_ref.cpp
and gg108.py in build/guber-work. All three workers are finished.

# Next recovery work and known traps

- Core: `GetObject___dupe2` is one redundant argument-move short despite its
  correct 0xf0 size; `CreateReservedObject` and `CreateMaster` need initial list
  base/register scheduling. `DeleteMaster` differs in two load/store positions.
  Best candidates and exact offsets are in `build/guber-work/core/NOTES.md`.
- GuberFunc distance: correct 0x88 size, nine differing words; VU arithmetic is
  established but integer register allocation and scratch-store scheduling differ.
  Keep the real function in assembly until exact. Integrated helpers use no VU asm.
- Master selection, migration-update and event-dispatch
  paths still need recovery. Candidate functions remain in `main/` scratch.
- GadgetBox: `IsGadgetQuickSelectable` misses two conditional-move words;
  `GetGadgetLevelDef` differs in final pointer-add/return scheduling;
  `GadgetAmmoAdd` swaps saved registers and comparisons. Mod loops have additional
  allocator/induction differences. Retain the unused-but-observable
  `GetActivePostFXMod` call in the completed active-weapon getter.
- `HasGadget` uses a u8 result and local u64 byte/bit extraction. Retail and the
  implementation return the full register value 0 or 1 for all 256 possible
  level bytes. SN native bool normalization changes instructions; the explicit
  width preserves the observed ABI. Its RemoveGadget caller also remains exact.
- GetAnimScaledVal and GB_GetPlayerScore are now exact.
- Vehicle driver teleport's second call passes gettingOut=true, unlike the
  misleading prototype pseudocode. Targeting rejection uses <=0 hit points to
  preserve retail NaN behavior. Keep the verified FXSpawn empty-object size 1;
  an unsized byte-array declaration changes address-load scheduling.
- Hero `SendConvertToJuggernaut` uses `g_NetMessageId[11]`, not prototype [16].
  The explicit unsigned-byte transport-flags overload preserves the retail call
  ABI alongside the SDK's signed-char overload.
- `FUN_0053cc50` is now compiled as GB_GetNumVehicles in Vehicle.cpp.
- Vehicle `func_0053E118` contains a stack remnant followed by a real jump-table
  predicate at 0x0053e120. Do not classify the whole entry as debris.
- Fourteen classified remnants in Event/LevelBox/GadgetBox have no split branch
  references or aligned absolute-pointer occurrences anywhere in the retail ELF.
  Their instructions and original slots are preserved with JUNK_ASM, without
  counting them as recovered functions. Other suspicious entries remain assembly.

The ignored scratch directory retains candidate files and detailed worker notes;
production source, this document, the retail inventory and the scoped report are
the durable handoff. Large untouched Hero behavior/state-transition paths remain
for later work; use Ghidra plus retail assembly before translating the prototype.

## Reproduction

From the existing build container, with a fresh isolated snapshot after serial
split and forced ELF compilation:

```sh
python3 TESTS/check_guber_layouts.py
python3 TESTS/check_guber.py ../assets/dl/boot.elf SNAPSHOT/dl/build/boot_elf.elf SNAPSHOT/dl/build/code --report DOCS/progress/GUBER.json
python3 ../tools/compare_elf.py ../assets/dl/boot.elf SNAPSHOT/dl/build/boot_elf.elf
```

The strict whole-game command is expected to report the documented 726 existing
differences; the Guber checker must pass with zero differences. Saved baseline
comparison, split/build and slot-audit logs are in `build/guber-work/` along with
`checkpoint.sh`, `baseline.elf`, `rebuilt.elf`, and `checkpoint-root.txt`.

## Active Hero continuation (2026-12-12)

User committed the 155-function checkpoint and requested Hero files first.
Lead owns Hero.cpp integration, manifests, and linked verification.
Parallel workers own scratch event/backpack helpers, multiplayer/help helpers,
and HeroTransitions.cpp respectively. Root game files remain outside this batch.
Ghidra retail metadata confirmed; decompiler currently throws Java RMI NoSuchObjectException.
Retail split instructions and prototype evidence remain available.

## Hero restart handoff (2026-12-12)

User requested a safe breaking point before restarting VSCode. All three workers
finished and stopped. New source batch: Hero.cpp gains GetJuggSafeTeam,
ZeroMovement, QueueGadgetEvent, PeekGadgetEvent, GetGadgetEvent, PlayBackpackIdle,
GetBackpackAnim, SnapAnim, GetStartWeaponGadgetId, CreateSheepDeathEvent, and
mp_PlayControllerHelp; HeroTransitions.cpp gains TryFlailAttack. Original names
and existing public addresses are retained. No new runtime globals.

Recovery details needed for continuation:
- Hero.cpp combined local check: 40/40 exact. HeroTransitions: 1/1 exact.
- GetStartWeaponGadgetId local initializer is compiled into its original
  32-byte constant slot 0x3d3dc8..0x3d3de8: 2,3,7,5,6,4,15,8.
- GetBackpackAnim retains original prototype local `int candidates[20]`
  (game_dl/guber/Hero.cpp lines18486..18493); this produces the retail0x50
  stack frame. No invented padding.
- ZeroMovement uses the established zero-quadword register idiom documented in
  GAME_VU0.md, without inline instructions; independent speed-store source order
  determines retail scheduling.
- QueueGadgetEvent loads isLocal/mpIndex before resolving gadgetID -1.
- CreateSheepDeathEvent serializes u8 locals: this compiler's bool is4bytes.
- GetJuggSafeTeam calls verified GetTeam vtable offset0x24; TryFlailAttack calls
  verified InitBodyState offset0x3c with four state arguments. No invented vtable
  struct or guessed callback members.
- SnapAnim preserves retail free-then-read-nextLayer order. Full MobyAnimLayer
  is in owner mobyanim_c.h (0x20). Existing private root mobyanim_c.cpp duplicate
  and partial pose-index view were merged into this header; field accesses use
  original names. This is the only required root implementation edit.
- Layer evidence: prototype mobyanim_c.h22..35 / dltypes.txt841;
  MobyAllocAnimLayer stride0x20; MobyFreeAnimLayer clears0x20;
  MobyAttachAnimLayer0x46f100 verifies all fields except pose index;
  AllocPoseCacheEntry0x46fce4 and FreePoseCacheEntry0x46fd10 verify signed16 at0x0e.
  Actual SN checks cover size and all12fields (586 total layout checks).

Remaining scratch research (all near-matches still explicit assembly):
- TransBackpackAnim0x110 vs retail0x114: fallback sequence/register/control flow.
  Do not assume cvt.w.s versus objdump trunc.w.s text alone implies byte mismatch;
  compare encoded instruction words.
- LookmodeTransition has matching0x130 size, six timeout-selection words differ.
- UnderwaterTransitions0xb8 vs0xc0: byte normalization and floating branch schedule.
- DeIceMe0x8c and IsPlayerLinkHealthy0xa8: register/store scheduling differs.
- Earlier UpdateStateHistory, PlayFootStep, KillLoopingSounds, ScaleMotion probes
  remain nonmatching; do not integrate them from candidate files.
- func_0053C8C0 and other Hero split remnants were not reclassified without a
  complete reference/boundary audit.

Local detailed evidence persists under build/guber-work/hero-events/NOTES.md,
hero-helpers/NOTES.md, hero-transitions/NOTES.md, and hero-main/NOTES.md.
Worker exact.cpp files are ready references; candidates.cpp may include failures.
The Ghidra bridge metadata works for the correct retail program, but decompile
calls fail Java RMI NoSuchObjectException. No Ghidra database edits were made.
Continue with Hero files first after restart, using independent scratch batches.
No commit, ISO packaging, emulator boot, or gameplay test performed.

Final restart checkpoint: /tmp/guber-checkpoint.LYczp1.
- 167 compiled functions across14modules; 14debris; 290assembly entries remain.
- Hero.cpp40compiled/170assembly; HeroTransitions1compiled/6assembly.
- All238,404 Guber module bytes and all128bytes in three compiled tables match retail.
- Isolated split, forced build, compiled-definition/slot/runtime-header audits PASS.
- Strict whole-game comparator still reports726 pre-existing differing bytes outside
  Guber. Entire loaded image equals the previous ASTRM/Guber baseline; root animation
  type merge therefore introduces zero executable differences.
- 586 actual SN layout/offset checks and18bitfield vectors PASS; diff whitespace PASS.
- GUBER.json, progress README and recovered-header index updated.
- All agents/probes/builds stopped. Changes are saved but NOT committed.

## Hero continuation after restart

Checkpoint /tmp/guber-checkpoint.zDSPbT supersedes the previous counts.
DeIceMe (0x51a790, 0x8c) matches with radius, radiusSqd, top, ideal_top,
bot, ideal_bot store order. LookmodeTransition (0x534c40, 0x130) matches
with explicit timeout assignments in both branches. Both linked exactly.
Hero.cpp now has 41 compiled functions and HeroTransitions.cpp has two.
Guber has 169 compiled, 14 debris and 288 assembly entries. All 238,404
module bytes and three tables match. Clean split, forced link, slot audit and
baseline comparison passed. Strict comparison still has 726 differences
in bytes outside Guber. Gameplay untested. No workers active.
RotateAroundCG remains assembly. The nonvolatile paired VU transfer probe
in hero-main/rotate.cpp matched size but had six scheduling differences
before the volatile variant (seven). Resume with the original Hero priority.

## Hero.cpp priority checkpoint, 2026-12-12

The lead integrated UpdateStateHistory and the workers' four Hero.cpp matches.
All workers finished. Continue InitBodyState first. This file now has 46 compiled
and 164 assembly entries. Guber has 174 compiled, 14 debris and 283 retained.
Snapshot /tmp/guber-checkpoint.GHxNcu passed split, forced rebuild, slot audit,
all 238,404 Guber module bytes and all three tables. Strict comparison retains
726 prior differing bytes elsewhere. Loaded image equals baseline. No gameplay test.

- UpdateStateHistory snapshots previous state and type before stores. The two
  identical timer values need separate stores in the verified source order.
- IsPlayerLinkHealthy uses the prototype timeDT local and explicit <= 1500 test.
- TransBackpackAnim uses long for the constant fallback animSwitch instead of
  prototype int to preserve the second comparison's independent register.
- ClearIdleTweakVals uses the member offset with a byte cursor to retain the
  Hero base in the loop. ResetTweakers uses both pointer and index induction
  across all 18 elements and the documented zero quadword register.
- Scratch evidence is in build/guber-work/hero-main/history.cpp, idle.cpp,
  hero-helpers/link.cpp and hero-events/verified.cpp. Earlier mismatch notes
  for these five functions are superseded. No compiler or layout changes.

## Larger Hero.cpp routines, 2026-12-12

Checkpoint /tmp/guber-checkpoint.Uq4Xay. All workers finished.
Hero.cpp now has 50 of 210 entries compiled, covering 5,556 of 89,264
inventory body bytes. This batch adds 2,032 bytes. Keep prioritizing larger
Hero.cpp functions before other files.

- FeetSounds (428 bytes) uses a 93-entry switch at 0x3d3c10..0x3d3d84.
  Checked the twelve non-default cases against retail and all linked table bytes.
- UpdateCameraData (608 bytes) uses the camera data pointer for the matrix and
  scalars, direct camera fields for vectors, and vehicle callback slot 18.
  The 16-byte jump gravity copy spans adjacent fields as in retail.
- GetSpecialIdle (612 bytes) shares the index across three loops.
- IsLoopingAnim (384 bytes) preserves retail order for all 46 animation IDs.

50/50 combined compiler check. Split, forced build, slot audit and baseline
comparison passed. All 238,404 Guber bytes and four tables totaling 500 bytes
match retail. 178 compiled, 14 debris and 279 remaining assembly entries.
Strict whole-game comparison retains 726 prior differing bytes. No gameplay test.

Resume under build/guber-work with anim2/trans.cpp (TransAnim six differences
around table lookup at +0x48, investigate PlayerAnimEnvTickCnts at 0x220cf8),
jump2/jump2.cpp (JumpLandTransitions seven differences +0xd4..+0xec, verify
PlayerWalkStartFrames before mapping), hero-main/init3.cpp (InitTweakers
0x31c vs 0x310, game type selection and store scheduling). All three remain
assembly. Camera and idle evidence in camera2 and jump2.

## Guber 50% function checkpoint, 2026-12-12

Snapshot /tmp/guber-checkpoint.AsS04d. All workers finished. This checkpoint
supersedes earlier totals. 203 compiled C++ functions, 197 retained assembly
entries, 71 preserved non-function regions. Of 471 original split entries,
400 are currently counted as functions. 203/400 = 50.75%. The 25 new matches
alone give 203/457 on the former denominator. Compiled function bodies account
for 21,632 of 236,300 bytes (9.15%), excluding alignment and debris.
Hero.cpp has 51 compiled, 124 assembly, 35 remnants. Continue larger Hero work
first. 5,700 of 88,876 Hero function bytes are compiled.

- Hero.cpp gained FPS_ResetCameraHeight. A local height before the state-type
  override recovers the branch and store order. DropFlag and DecHitPoints
  remain unmatched in build/guber-work/hero-main.
- GadgetBox gained 15 matches including ammo, mod, power and XP logic.
  g_GadgetMegaLevelInfos at 0x3de168 uses the existing 16-byte record.
- Guber and Master gained CreateReservedObject and CreateMaster. References
  to both list heads before the conditional reproduce register allocation.
- GameController gained six matches and Team gained GetTeamCount. NumTeams
  at 0x220dd8, sDroppedPlayerMsg at 0x354c98, sNumDroppedPlayerMsgs at
  0x222060 and g_NodesOwnedList at 0x355080 name existing storage.
  Node stride is 0x10. IsGameRanked uses the unsigned byte loaded in
  GB_StartGameStatsAdjust. See controller50, box50 and vehicle50 scratch notes.

Remnant audit (local build/guber-work/audit50.py, applied to pre-batch report):
57 newly classified regions comprise Hero 35, HeroTransitions 1, GameController 2,
GuberFunc 5, GuberMoby 4, Master 2 and Vehicle 8. These orphaned instructions
follow jr ra and its delay slot, with zero alignment where applicable. They
lack control flow and have no aligned absolute pointer or direct jump/branch
target into their ranges in the scanned ELF. Indirect use cannot be ruled
out by a static scan alone. All bytes remain at their original addresses.
0x53e0d0 follows the return, stack restoration and three zero words.
Keep 0x53e118 in assembly because a real predicate starts inside it.
Two GP stores use the original signed displacements -0x4000 and 0 in
retained assembly. Hero remnant declarations go last so the original
GetStartWeaponGadgetId initializer remains attached to its compiler section.

Clean split, forced build, slot/runtime audit and Guber verifier passed.
All 238,404 module bytes and 500 compiled table bytes match retail including
retained assembly. Whole-game strict comparison still reports 726 differing
bytes elsewhere. Baseline loaded comparison passed. 591 SN layout checks
and 18 bitfield vectors passed. No boot or gameplay tests. No commit.

## Follow-up toward 75% (2026-12-12)

Verified 245/400 (61.25%), 32,808/236,300 body bytes. Need 55 more
functions to reach 75%. Same inventory and exclusions. See GUBER.json for
the exact symbol list. Guber and Master now complete. Hero gains include
DecHitPoints, HandleStrafeMovement, MakeVisible, SpawnWaterRings, DropFlag
and GiveMeRandomWeapons. Shared tuning declarations live in tuning.h.
MakeVisible uses update/moby4244.h for pOtherGun at +0x64. GuberMoby
HandleClassEvent owns the table at 0x3d4b50 through 0x3d4b63.
GameController gains GB_UpdateNodeLockDown and GB_UpdatePlayerHillReward.

Clean isolated split and forced ELF build passed. Slot and runtime header
audit passed. All 238,404 Guber bytes and 520 table bytes match retail.
Whole-game strict still differs by 726 bytes outside Guber, unchanged from
baseline. 629 SN layout checks and 18 bitfield vectors passed. No gameplay
tests or commit.

Resume Hero first. InitGadgetBox and UnconvertJuggernaut verified.
HasGadget uses inferred u64 return with u8 caller narrowing. An s32 return
with explicit narrowing in the callee also matched in scratch.
Review b75/cleanexact.cpp before integrating CleanTemporaryWeapons.
The four iterations index two-slot arrays. Verify bounds and adjacent
storage for g_LastGadgetEquipped at 0x00220d70 first. GadgetBox GetGadgetLevelDef has a late scheduling
difference. ActivateMod has the right size but the slot address calculation
and loop setup still differ. Scratch variants are ignored. Recheck all
direct calls after linking since game_test masks relocations.

## Post-245 checkpoint (2026-12-12)

261/400 compiled (65.25%), 41,452/236,300 body bytes. 39 more functions
needed for 75%. No inventory changes. See GUBER.json for verified addresses.
Hero gains TransAnim, mp_IsHelpPlayed, mp_MarkHelpPlayed, CleanTemporaryWeapons,
PlayGetHitSound and GetPlayerInput. Hero vtable slot 12 and prototype identify the empty
GetPlayerInput at 0x525bf8. Keep the original D_001DFD70 alias for mpProfiles.
The shared profile definition now lives in gameglobals.h. PlayerAnimEnvTickCnts
and mpProfileUsed use explicit small data sections with default flags.
CleanTemporaryWeapons accesses four words from 0x220d70 despite the prototype's
two-slot declaration. The last two saved-byte accesses overlap tempWeapons.
The retail access range is known, the underlying array extent remains uncertain.

GuberFunc adds GB_GetDistSquaredToClosestPlayer3D.
HeroBehavior now compiles DoBehavior_IceCube. GameController adds random
resurrection selection, HUD setup and update, juggernaut update and both
state callbacks. GadgetBox adds both formatted upgrade and mod messages.
GB_QueuePrintMsg still differs in timer address generation (queue3.cpp).
Continue InitBodyState first. Scratch files under build/guber-work are ignored.

Clean split and forced link passed. Slot audit and baseline compare passed.
All 238,404 Guber bytes and 520 table bytes match. Whole-game strict comparison
still finds 726 differences elsewhere. 674 SN layout checks and 18 bitfield
vectors passed. No gameplay test or commit.

## Historical InitBodyState experiments before the exact match

Production still uses INCLUDE_ASM. No credit toward the 261/400 count.
The 0x481c-byte routine spans 0x5301f8..0x534a14 (exclusive). The dispatch
at 0x53032c uses 154 absolute pointers at 0x3d42b0..0x3d4518. Of these,
72 go directly to the shared tail at 0x534728. The remaining 82 labels
share 54 destinations. Static tracing covers every word between 0x530334
and 0x534728. Counts include delay slots and shared blocks, so do not add
the per-target byte totals. Several paths enter the tail at +4 or +8, or
return early via 0x5349dc. Retain the original switch and table ownership.

Run from dl in the compiler container. The first command works on a clean
checkout with the original ELF. The second uses ignored local drafts.

```sh
python3 TESTS/trace_init_body_state.py ../assets/dl/boot.elf
python3 TESTS/trace_init_body_state.py ../assets/dl/boot.elf --candidate build/guber-work/s53.cpp
```

The scratch draft build/guber-work/s53.cpp covers all 82 explicit
labels. The previous partial ibody.cpp is obsolete. With GASM pointing at
a private split dl tree, run these from build/guber-work in the container.

```sh
python3 compareinit.py s53.cpp
python3 compareinit.py s53.cpp 43
python3 ibcalls.py s53
python3 linkbody.py s53
python3 ../../TESTS/trace_init_body_state.py ../../../assets/dl/boot.elf --object /tmp/s53-comparison/a.o
python3 ../../TESTS/trace_init_body_state.py ../../../assets/dl/boot.elf --linked /tmp/s53-comparison/test.elf
```

The optional decimal argument selects one table index, -1 for the entry,
4 for the shared tail. s53 scores 4593/4615 in a per-span subsequence
comparison masking branches, calls and address operands. This measures
tuning progress only. The private link uses definitions
from /tmp/guber-checkpoint.Vnqsmg/dl/build/boot_elf.elf plus the retail
PlayerAttackDefs address. Set GBASE to a verified linked boot_elf.elf after a
container restart. All 616 linked table bytes match, but the linked body
still has 44 positional word differences (150 bytes).
The function symbol is exactly 0x481c (section rounded to 0x4820). All
154 table offsets match and the 182 direct calls have the same target
counts. Preserve the 0xe0 frame. The current draft uses message ID
0x2120f8 and network flag +0x7f8. Verify PlayerAttackDefs at 0x3d3a28 and
move update4246 into the proper header before integration. Require a linked
match for both the routine and its 616-byte table.

Reusing speed for params[9] in state 43 restores the fp load order.
Keeping actor in a0 across the conditional PlaySound call restores the
jump branch delay slot. Apply volatile access to individual sinCos writes,
not the whole local, to keep network stack reuse and delay slots intact.
The final 187 words of the shared tail now match after normalization.

A local copy of the files and scripts is in build/guber-work/InitBodyState-s53.zip.
A second copy lives at D:/Repos/ProjectRYNO/InitBodyState-s53.zip outside
the repository because make clean deletes build. Extract to build/guber-work
if needed. The zip excludes ELF, object and asset data.
Keep the ignored local candidate with s43_game_vu0.h and s44_fastfunc.h.
The two scratch headers isolate the D25 transfers and ordered zero. Move
the helpers to the respective owner headers only when integrating. No
inline scalar constants outside D25. The only extra linker symbol is
PlayerAttackDefs. PlayerWalkStartFrames[2] has 15,16 at 0x220bc0. Keep its
extent for the correct la expansion. State 0x16 matches by reading
hitMoby->collDamage directly in the guard and both array references.

Remaining linked positions in s53 are listed by representative state.
Ranges are contiguous layout intervals, not the union of executed paths.

| State | First difference | Words | Area |
|---|---|---:|---|
| 0x7e | 0x5305c8 | 8 | constant load and surf height |
| 0x36 | 0x53093c | 5 | depth, ordered zero and motion |
| 0x23 | 0x531004 | 2 | immediate load order |
| 0x3e | 0x53180c | 3 | speed product and timer load |
| 0x17 | 0x531974 | 2 | previous type and height |
| 0x07 | 0x532038 | 22 | water test, jump reset, flip branch |
| 0x8e | 0x5341fc | 2 | store and mfc1 |

posbody.py scores normalized positions. compareinit.py shows sequence
differences. Only the linked check tests every byte. The 0x7e experiment
using an immediate 1 in scalar asm is outside D25 and must not be used.

D23 small view for HeliPackThrustTable fixes 0x532eb0..0x532ed0.
Use flipbody.py s53.cpp 7 to retain branch offsets in the diff. Branch
0x532264 reaches 0x53317c in the draft vs retail 0x533180. Both paths
store 1, but retail skips a redundant li. Removing goto enableFlip puts
an extra instruction back into the first jump path. The remaining hit
reaction words at 0x53180c..0x531818 are the timer load, constant setup and x product.
No production registration or count until the entire linked body matches.


The archived draft was recompiled from a fresh extraction and linked
against the verified 261-function checkpoint. The linked test reproduced
44 different words and no table differences. The same test reports zero
differences for the production build retaining assembly. No gameplay test.
The shared flag trials (f4.cpp, flipscan.py) moved the extra li to a
different branch at 0x5330c8. The water test variants in swimscan.py
and the additional register-transfer trials in other75 did not improve
the s53 linked result. Start future experiments from a copy of s53.

The s53 hit reaction keeps xs and ys in f0 and f1, computes early before
the ordered y transfer, and uses !early for the original time >= 16 guard.
It matches 159/162 linked words. The remaining three are the positions
0x53180c, 0x531810 and 0x531818. The previous s52 archive is unchanged.
wc53.py and wc54.py tested water checks using inline argument ordering
and a reused wet flag. Neither improved the linked baseline. prod53.py
tested the transfer order and load constraints without another gain.

## InitBodyState in the source tree

The working copy now lives in code/game/guber/HeroInitBodyState.cpp.
Define DL_WIP_INIT_BODY_STATE for this translation unit during isolated
SN comparisons. GAME_WIP_SECTION emits the same section as GAME_SECTION
and keeps the draft out of the default compiled inventory. Leave the
switch off for normal builds. Both original assembly entries remain.

From build/guber-work in the comparison container with GASM set, run

```sh
EXTRA=-DDL_WIP_INIT_BODY_STATE python3 flipbody.py ../../code/game/guber/HeroInitBodyState.cpp
python3 linkbody.py HeroInitBodyState
python3 ../../TESTS/trace_init_body_state.py ../../../assets/dl/boot.elf --linked /tmp/HeroInitBodyState-comparison/test.elf
```

The first two commands use the local comparison scripts archived with
s53. The private link supplies PlayerAttackDefs at 0x3d3a28. The source
tree reproduces s53 with 44 differing words (150 bytes) and all 154
jump table entries matching. grind55.py tested 64 combinations of speed
and scale registers, upward velocity type, volatile stores and motion
load constraints. None improved case 0x3e. The default rebuild matched
the baseline and passed the 238404-byte Guber check at 261/400.

### Instruction comparison follow-up

Append `--details` to the linked trace command above for retail and
candidate instruction words by address. Of 44 differing positions, 42
have a counterpart at another differing position in the same handler
range, counting duplicates. This does not establish equivalent behavior.
Only the jump handler has unmatched encodings. Inspect the splash branch
at 0x532058 and the target at 0x532264 first. The default ELF passes
this check with zero differences.

scan56.py tested splash expressions, surf loads and float transfers.
The last 32 variants failed to compile because they used motion before
its declaration. scan57.py tested camera and jump reset ordering.
share58.py tried sharing the flip flag between the two incoming paths.
None improved the full candidate. Keep the tracked C++ as the baseline.

### Enum conversion and jump splash checkpoint

HeroInitBodyState.h preserves the two prototype dltypes.txt declarations
verbatim, including their numbering gaps. The dispatch trace now resolves
HERO_STATE names and finds 82 explicit cases with no missing non-default
labels. Keep the original signed function signature and shared Hero layout.
The enum-only conversion reproduced the previous linked output.

Use the tracked HeroInitBodyState.cpp as the next starting point. The
isolated DL_WIP_INIT_BODY_STATE build matches 4576/4615 linked words,
with 134 differing bytes and all 154 table entries exact. The default
build remains at 261/400 and every Guber module byte matches retail.

| Handler | First difference | Words |
| --- | --- | ---: |
| ICEWATER_FREEZE | 0x5305c8 | 8 |
| IDLESURF | 0x53093c | 5 |
| GRAPPLE_SHOOT | 0x531004 | 2 |
| GRIND_HIT | 0x53180c | 3 |
| LEDGE_GRAB | 0x531974 | 2 |
| JUMP | 0x53203c | 17 |
| GET_FLATTENED | 0x5341fc | 2 |

spl5934 and scan61 improved the splash block by loading water first,
reading z without volatile and initializing the bound splash boolean
separately. The branch at 0x532058 now matches. Five words remain in
that comparison, eleven in the resets at 0x5320a0 and one at 0x532264.
The draft uses movz where retail masks the low byte. Compare scan62
and scan65 before trying more boolean helper return types. scan63
tried narrow register constants in the resets. grap59 and scan64
found that a narrow grapple type can shift both mismatches into the
following load and store. scan60 tried speed and motion load order.
None of those alternatives bettered the tracked source.

### Jump branch solved at 0x532264

The current HeroInitBodyState.cpp is the baseline. In the JUMP and
JUMP_TO_POS path, chain the doubleJumpOk and flipJumpOk assignments
and fall through after setting descendGravity. Removing the goto and
label lets SN share the final byte store without reloading 1. The
branch now reaches 0x533180. Scratch spl68_508.cpp demonstrates the
same change on the older numeric source.

The private link matches 4577/4615 words. The remaining 38 words
differ in 133 bytes. The table matches 154/154, the source accounts
for all 82 explicit cases, and all 182 calls match by target count.
Use the preceding ledger with JUMP reduced to 16 words. The remaining
jump differences are the five splash words and eleven reset words.

SN emits its scheduler dumps with -dS and -dR. They are useful for
checking instruction pairings before testing another source change.
The .sched2 dump marks the start of each issue group with insn:TI.
Compare the generated assembly as well since the assembler expands
li.s. Keep these diagnostics out of normal compiler flags.

- scan66 through scan70 tested the position load, zero and float
  transfers, and register scheduling for IDLESURF and GET_FLATTENED.
  Moving the state store earlier also displaced the position load.
- gr68 and scan71 varied the camera and comparison types. The LEDGE_GRAB
  comparison constant pairs with the camera store. A 128-bit comparison
  is unsupported by this compiler. Discard those scan71 trials.
- spl68 and scan71 tested register widths and volatile accesses in
  the splash and gravity reset. The branch fix was the only gain.
- scan67, scan72 and scan73 tested GRIND_HIT. A float in $5 keeps the
  two constant instructions together but places them after the first
  multiply. The integer version remains closer.

### GET_FLATTENED matched

Start from the tracked HeroInitBodyState.cpp. scan78 variant 17
(scratch s78.cpp with numeric state names) resolves GET_FLATTENED.
The height remains a float in $4. Its copy in $2 feeds qmtc2, and the
original stays live as an input to the following vaddx.z. This lets SN
emit the transfer and copy itself and matches all 54 handler words.

The linked draft now has 36 differing words (125 bytes), 154/154
table entries exact and 182 calls matching by target count. The six
remaining ranges are ICEWATER_FREEZE (8), IDLESURF (5), GRAPPLE_SHOOT
(2), GRIND_HIT (3), LEDGE_GRAB (2) and JUMP (16). Of these positions
33 have a matching word at a different offset in the same range.
The splash comparison still uses a conditional move at 0x532064.

flags74 showed no improvement over the standard Makefile flags.
scan75 tried enum comparison and aggregate setup. scan77 supersedes
the invalid declarations in scan76. scan79 and scan80 explored float
register lifetimes, vector inputs and constant folding in GRIND_HIT,
IDLESURF and ICEWATER_FREEZE. No additional gains. No empty compiler
barriers were added.

### IDLESURF matched

Use HeroInitBodyState.cpp as the baseline. The scratch equivalent with
numeric names is gr68wtest1.cpp. The linked candidate matches 4584/4615
words. All 154 jump table entries match. There are 31 differing words
(106 bytes) across ICEWATER_FREEZE (8), GRAPPLE_SHOOT (2), GRIND_HIT (3),
LEDGE_GRAB (2) and JUMP (16). The target of 30 remains open.

IDLESURF now matches all 115 words. Load position z and speed before
subtracting the water height. Load motion before calculating the rate,
use fastZero() after the multiply and subtract level after loading the
cap. Splitting vmove.xyzw and qmtc2.ni into two VU0_OP statements fixed
the final four positions. The ordered zero helper was no longer needed
and was removed. No flags or empty compiler barriers were used for this
change. The isolated default rebuild matched the baseline and passed
the Guber check for all 238404 bytes.

scan81 through scan85 did not improve ice-water, reset or grapple load
ordering. scan87 through scan93 tested splitting the trig and packed zero
operations, C++ vector loads, additional MMI operands, narrow camera
and type temporaries, and splash condition register lifetimes. Discard
the undeclared early trials in scan88. The corrected time reuse in
scan89 did not improve the best match.
