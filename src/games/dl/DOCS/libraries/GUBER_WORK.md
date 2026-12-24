# Guber recovery and coordination

Updated 2026-12-23. Claude owns the game root.

## December 23 end-game draft after Vehicle

Latest pass supersedes the 92-word result below. The guarded
GB_GameControllerEndGame draft matches 860/949 instructions. Letting
GCC allocate the deleted player's roster index and putting the dropped
flag in $6 corrected three words. clean72.py variant 0 and flags73.py
checked this without increasing the pin count. link74.py confirmed
89 differing words with all 15 direct calls still matching. save74.py
restored the identical default ELF (726 differing bytes from retail).
The private candidate is end67's successor end74/clean.cpp.

player70.py variant 128 and account75.py variant 0 reused settings
for the name copy. They put strcpy at the right address but exchanged
$16 and $18, with no net improvement. Next compare the source and
destination address lifetimes across both strcpy calls. No fallback
removed. The 11 remaining entries are still active.

GB_GameControllerEndGame (FUN_00544548) in GameController.cpp now
matches 857/949 words, up from 856. The isolated link preserved all
15 JAL targets in order. Keep the fallback. The live team update
separates GetJuggSafeTeam from the roster append. local68.py variant
32 removes the stats pin. The playerTeams pointer still needs $6
for this result. clean68.py verified 92 word differences and save68.py
restored the identical default ELF with the 726-byte retail delta.

Prototype game_dl/guber/GameController.cpp lines 2356 and 2916-2939
confirm the signature and final hero loop. names61.py reusing the
checked name changed saved registers. deleted62.py and deaths65.py
did not improve the match. Next check why the deleted account ID store
at +0x22c folds the 0x810 offset into sw instead of forming the base
address. The other alignment issue is the join at +0xe08. No new
instruction helpers. Guber still has 11 INCLUDE_ASM entries.

## December 23 RelativeZAngle after Vehicle

Hero.cpp still uses the RelativeZAngle fallback. The guarded draft
matches 409/416 words. helpers56.py found two shared replacements,
vecLowFloat(zCos) and FLOAT_BITS_REG(y1, cx). verify58.py compared
the old and cleaned drafts in the private Vehicle build. Both ELFs
were identical. Rebuilding with the fallback restored the default
ELF exactly. The seven mismatches are at +0x04/08/0c (entry),
+0x140/144 (cy and z2) and +0x45c/46c (sxsy and m20).

clean53.py replacing eight standalone scalar asm statements at once
gave 62 differences. arg59.py did not improve the entry. late60.py
got nine differences with native m20. No new assembly or exceptions.
Before promotion also split the grouped asm in the first matrix
calculation. Scratch is in build/guber-work/angle53 through angle60.

## December 23 vehicle promotion

GB_VehicleHandleDamage is active C++ at 0x0053e160. Advancing hit
after CollDamageMobyDirect fixed the final instruction swap. Keep
that increment separate from the target load. No D25 exception used.
The prefix pointer relies on dam following the 0x30-byte prefix on EE.
Vehicle.cpp has zero INCLUDE_ASM entries. Guber has 11 left.

pass52/prod.cpp and prod52.py verified the unguarded source with
the original symbols file. Only the function and its jump table
needed registration in decompiled_functions.yaml. Do not replay
link25.py's tentative symbol additions. The isolated link on 00a01a8
matched all 907 words, all 34 calls, the entire 0xe30-byte slot,
and all seven table entries at 0x003d4810. compare_elf.py reported
identical runtime headers and zero changed bytes in both loads versus
the fallback build. Retail delta remains 726 bytes. No gameplay test.
game_test.py reported 31/32 for Vehicle.cpp because it compared the
8-byte func_0053E118 with 0x40 bytes. Its declared 8-byte slot matches
retail directly. See verify52.py. Claude's root edits were not included
in this isolated comparison.

## Earlier December 23 vehicle draft on 00a01a8

GB_VehicleHandleDamage at 0x0053e160 improved from 86 through 70,
58, 33, 21, 19, 18, 13 and 4 to 2 differing words (905/907 match).
Keep the draft disabled. All 34 direct calls
match in order, and the seven jump table entries match. The draft
changes 8 bytes in the function and none elsewhere. Restoring the
fallback produced an identical ELF to the isolated default baseline
(726 bytes different from retail). No gameplay test. Still 12 fallbacks.

Latest pass (pass47/Vehicle.cpp, vehicle2.elf) uses a countdown and
groups knockback, len2 and len into a checked 0x30-byte prefix.
Advancing the prefix pointer keeps the address calculation in the loop
on SN GCC. This relies on dam immediately following the prefix on EE.
Pinning cdo to $19 frees the list cursor and fixes +0xb8c and +0xb94.
Only +0xc50 and +0xc54 differ. Retail computes $5 = sp + 0xe0 before
decrementing $16. SN GCC reverses them. order48.py tested moving the
two statements around the MMI and vector operations. No new asm helper.

Earlier pass (pass30/new.cpp, vehicle13.elf) removed 14 register pins
and replaced ten direct VU statements with shared helpers. The cleanup
alone reproduced vehicle18.elf exactly. Keep the vf3 pin on unit. Its
removal changes two register numbers even though the count stays the
same. Declaring dt after vel and separating loss and factor fixed the
five words at +0x460. See fmt30.py, pressure30.py and newlink30.py.
The remaining differences are all in the collision block. The sweep
in more30.py and argument variants in mask30.py did not improve them.

Follow-up for the 900-word target. pass31/count.cpp gets the hit
count in $5, the counter in $16 and the list address in $18 via $2.
The compiler hoists &work.dam into $20 at +0xbac and grows the frame
to 0x240. Keep this test isolated. gate31.py, first31.py, arm31.py,
pass31.py and store31.py did not beat 894. Disabling global common
subexpression elimination in a diagnostic changed the size to 0xe20
and left 887 differences. Keep the standard flags.

pass36/Vehicle.cpp (vehicle13ref.elf) corrects CollDamageMobyDirect's
second parameter to COLL_DAM_IN & per game/mobyutil.cpp and the
prototype. The private link still matches 894/907 with all 34 calls
and the jump table intact. idx34.py, copy35.py, go36.py and entry38.py
tested index comparisons, separate result variables and explicit loop
edges. None reduced the 13 differences. No scalar helper added.

The prior pass (pass29/Vehicle.cpp, vehicle18.elf) advances the loop
index before preparing the damage pointer. Both counter29.py and
link29.py verified the improvement. The countdown experiment in
dump29.py shows why it regresses. In the -dG dump GCC PRE hoists
the address of work.dam (expression 165 in that experiment) before
loop optimization. This consumes another saved register. Neither
splitting the stack aggregate nor a reference parameter fixed it.

The previous pass (pass28/Vehicle.cpp, vehicle19.elf) uses float Z bounds
of -10.0f / 60.0f and 1.0f / 60.0f. That fixed +0x50c and +0x510.
Tested with z28.py, helper28.py, link28.py and save28.py. Both pins
and direct transfers were required in the tested variants. Splitting
the damage record out of the work struct and trying alternate loop
conditions still left a 0x240 frame or an extra count test.

The prior pass (pass27/final.cpp, vehicle21.elf) matches the ten-hero
loop. The final branch delay slot reads 0x003367e0 (ObjectList) after
g_Hero at 0x003367b8. Use a target-width address and a word copy for
that discarded read. Do not index g_Hero[10]. Separate scalar terms
and vecSquare also match the velocity clamp and the radius additions.
See copy27.py, radius27.py, push27.py, minpush27.py and final27.py.

Remaining byte offsets within GB_VehicleHandleDamage, all hex:
0xb54/5c/64 (collision arguments), 0xb7c-94 and 0xba0 (loop entry),
0xc50-54 (counter decrement and damage pointer). The isolated link used the manifest and
symbol additions in link25.py. Avoid replaying earlier source edits
from those scripts on the new draft.

Prototype game_dl/update/moby5025.cpp identifies the effect arguments.
Prototype game_dl/guber/Vehicle.cpp lines 2014 and 2032-2036 show the
spawn call and positive-count test before walking CollMobyList. The
draft uses those names and a pointer for the hit loop. Register pins
were tested separately. No new instruction helpers or barriers.

The second pass loads the collision target before scaling momentum,
copies the vector in C++ and separates the W lane packing from the
constant load. The only remaining differences in the +0xc00 range
are +0xc54, +0xc58 and +0xc5c. A direct countdown loop hoists the
damage pointer into a saved register and grows the frame from 0x230
to 0x240. Preserve the smaller frame. Native high-lane shifts in
native25.py did not match. See wh25.py, pack25.py, w25.py, clean25.py
and link25.py. The isolated tree retains vehicle58.elf for comparison.

The third pass matches the explosion call setup. Keep the declaration
order before SpawnMoby_5025. Naming the color inputs, light radius and
molten rock count lets GCC allocate the position and vehicle pointer
without pins. The remaining 33 words are in the hero loop (6), velocity
response (11), collision radius and loop setup (13), and momentum
packing (3). Tests in exp26.py, arg26.py, min26.py and swap26.py gave
pass26/v33.cpp. The isolated link is vehicle33.elf. Use check24.py
with that image for the comparison. The older link scripts expect the
previous source revision. Mask, limit and velocity variants in mask26.py,
lim26.py and vel26.py did not improve this result.

Local scripts under build/guber-work include v24c.py, v24min.py,
loop24.py, link24.py, relink24.py and check24.py. The isolated tree
/tmp/guber-check24-r9y8kdxh in projectryno-svo75 is back on the
default configuration. Use link24.py's scratch symbol and table setup
with the checked-in switch for future runs. Do not copy the shared
manifest from that tree. Next inspect +0xb7c through +0xba0, where
GCC emits a redundant count test, and +0xc38 through +0xc7c, where
the packed momentum W component and collision call are scheduled.
The native shift variants in pack24c.py did not improve the count.
RelativeZAngle still has seven differences after checking SN GCC's
second scheduling pass (-dR) and testing alternative argument types.

## December 23 verification against 3af5778

Still 387/399. RelativeZAngle uses an unpinned yPair and wordsYzxFree
for the ground normal. The old and cleaned drafts linked to identical
ELFs. Both differ from retail by the same seven words (25 bytes).
The default full link retains the 726-byte baseline outside Guber.
No gameplay test ran.

Local verification used build/guber-work/verify23.py in projectryno-svo75
and /tmp/guber-dec23-077lyop4. Line breaks (lin23.py), incoming pointer
and zero transfers (pro23.py), and arithmetic scheduling (mid23.py and
late23.py) did not reduce the count. Next inspect scheduler dependencies
for the incoming pointer copy and the two arithmetic pairs.

Ghidra DL_Retail_BootELF_974.65.elf confirmed the ResetHero reference
from 0x00512480 to 0x00526520. No references were recorded to 0x00526518
or 0x0052651c. Prototype game_dl/guber/Hero.cpp line 22635 identifies
mpFPSCam_NetTargeting. Keep the two preceding words in the slot until
their ownership is clear.

## Read first, December 19 checkpoint

Deadlocked US SCUS-974.65, based on dd328be. This checkpoint includes
Claude's inline assembly cleanup, the matched functions, their symbol
and manifest updates, and seven disabled drafts. Follow D28 and
GAME_VU0.md. Use the checked-in files over older scratch copies.

387 of 399 functions are byte-exact C++ (96.99%). The default build
uses 12 retail fallbacks. Five have no in-source draft yet. These are
ResetHero, FUN_005185d0, func_00526518, DoBehavior and Transitions.
Start with RelativeZAngle in Hero.cpp at 0x00523b40. Enable only its
switch, rebuild build/code/game/guber/Hero.o and compare the seven
words listed below. Keep the fallback until full linked verification.

Final default verification ran make split and make -B -j8 elf in
projectryno-svo75 at /tmp/game-review.Yhxu9M/dl (split.log and elf.log).
The ELF is identical to the pre-draft build in /tmp/game-review.1hmAkD.
All Guber module and table bytes match retail. Across the entire image
726 loadable bytes still differ from retail outside Guber. No gameplay,
emulator or ISO tests ran. Verification covered builds and bytes only.

* Retail ELF SHA-256 `ffbdb083ed3682c20dede63219a5d228c3b0fd9c9d236f0864b2faee334f05c7`
* Default ELF SHA-256 `329ba63eaca11315e84beeea108ba6c4f6b8aa70aada5e4d6222012a7f7418e0`

Build directories, scripts under build/guber-work and backup archives
are local only. The seven guarded drafts are tracked in the sources.

## December 19, opt-in C++ drafts for Claude

Seven drafts are now in the source files. Uncomment one of the
GUBER_DRAFT_ defines near the top of its file, before any includes.
Rebuild that object, then comment the define again to restore retail.
Keep the matching #else comment beside each INCLUDE_ASM. The DL
Makefile passes compiler output to tools/game_asm_parts.py so it
omits only guarded fallback sections emitted by that compilation.

* Hero.cpp has RELATIVE_Z_ANGLE and HANDLE_GADGET_SWITCHING.
* HeroBehavior.cpp has DO_BEHAVIOR_SWING.
* GameController.cpp has UPDATE_GAME_CONTROLLER, GAME_CONTROLLER_END_GAME
  and GET_RESURRECTION_SPOT.
* Vehicle.cpp has VEHICLE_HANDLE_DAMAGE.

Each switch was compiled alone and all seven together at object level.
Default full link matched the previous build in every loadable byte.
All 12 fallbacks remain. No draft is promoted or registered. For
experimental links check symbol ownership and rodata slots separately.
See build/guber-work/trio20.py for the temporary controller and vehicle
symbols and jump tables. Do not ship the drafts. Some retain grouped
assembly, provisional types and pins that still need D28 cleanup.

RelativeZAngle (ang21/seven.cpp) improved to 409/416 words. split21.py
variant 177 split the Y cosine and sine transfers and used a C++ Z load.
Isolated link found 25 changed bytes in seven words at +0x04, +0x08,
+0x0c, +0x140, +0x144, +0x45c and +0x46c. No additional scalar helper
exceptions were granted. The other five slots have no draft here.

## December 19, three drafts linked together

Still 12 INCLUDE_ASM entries. Scratch files under build/guber-work are
backed up in ProjectRYNO/Guber-Controller-Dec19.zip. trio20.py builds
an isolated copy. compare3x20.py compares it to the fresh baseline and
retail. Last isolated link was /tmp/guber-dec19-lr88zebh/dl. No new
differences outside the three functions and controller jump table.

* v20/v86.cpp, GB_VehicleHandleDamage, 86 differing words (was 94).
  All 34 direct calls are in order after resolving MB_ProcessDamage_2___dupe2
  at 0x00481298. The seven jump table entries match. Start at +0x38c
  in the hero loop. See v20 notes for the last iteration constraint.
* sw20/e529.cpp, DoBehavior_Swing, 529 differing words (was 544).
  All 17 direct calls in order. First mismatch at +0x19c.
* ang20/ctrl942.cpp, GB_UpdateGameController (FUN_00542168), new
  draft with 44 direct calls in order and 0x80 frame. Linked comparison
  gives 950 differing words and five changed table entries at 0x003d4cb0.
  First call offset drift at call five. Check dropped player traversal.
  Prototype GameController.cpp lines 174 and 1154-1160 support
  sDroppedPlayerFrames at 0x00354e78 following the message array and
  gNumLocalHeroesInLastGame at 0x0021ddac. Symbols only in isolated link.
* RelativeZAngle remains at 10 differing words after z20.py and p20.py.

## December 19, C++ drafts for four remaining INCLUDE_ASM entries

The December 16 guidance above remains current. All 12 entries are still
in production. The following experiments use the current tree and the
retail DL_Retail_BootELF_974.65.elf. See build/guber-work and the
Guber-Dec19-drafts.zip recovery archive beside the repository.

* dec19/angle9ops.cpp at 0x00523b40 is RelativeZAngle. All 416 words
  fit. Ten differ at +4, +8, +c, +c0, +cc, +d0, +140, +144, +45c and
  +46c (hex). Each group is an instruction ordering issue. Compared
  with ra10.cpp the new draft uses 21 more native transfers and 60
  more mathfunc_inline.h calls, with 74 fewer register pins.
  Review accumulator data flow and replace remaining scalar asm and
  grouped instructions before integration. dec19/native.cpp tests
  native scalar replacements but loses matching instructions.
* dec19/swLoads.cpp is the new DoBehavior_Swing draft at 0x0052d598.
  Size 0xbf0, frame 0x190. swproof19.py verifies all 17 direct call
  symbols and their order. First difference at +0x19c is vf2 vs vf3.
  Continue at the matrix construction at +0x1fc. Check row ordering,
  preserved W lanes of the three xyz copies and cable correction.
  The prototype lists the locals at HeroBehavior.cpp line 5124.
  Move FastAddRots and AccelDeltAng declarations above this function
  when testing it in the module. sw544.cpp is an earlier variant.
* v19/v94clean.cpp improves GB_VehicleHandleDamage from 110 to 94
  differing words of 907. end19/endState.cpp removes one pin from
  GB_GameControllerEndGame (FUN_00544548), still 93 differences.
  Both are standalone checks only. Their NOTES files cover the blockers.

The isolated linked draft /tmp/guber-dec19-tox3u4d8 has 36 differing
bytes in RelativeZAngle and 1861 in DoBehavior_Swing (544 words).
compare19.py verified no other changes from /tmp/game-review.1hmAkD.
The original 726 game/boot differences remain. No gameplay tests.
Do not copy whole modules back from temporary builds.

## December 16, register pins removed

Guber went from 3007 register pins (register T x __asm__("$3")) to
1463, from 571 VU0/MMI asm statements to 510, and from 329 transfer and
HERO_ macro uses to 273. The root files went from 227 pins to 120 and
from 93 statements to 87. The linked image is byte-identical.

Draft without pins and add one only when the register choice is wrong.
Each pin left was tried alone and in groups with its neighbours, and
removing it changes the function. Converting whole functions at once
gave one more exact function, UpdateReactionEffects.

Tools in build/guber-work/_cl, run in the container with GD set to
/code/game or /code/game/guber:

* pins.py drops single pins and pins2.py drops groups.
* DEEP=1 inl.py also unpins operands and moves the call a few lines.
* whole.py converts whole functions and lists the near misses.
* flt.py folds a float, its GPR temporary and the transfer into
  vecFromFloat.
* checks.sh runs the full build and every check.

The sources before this round are in orig5.

## December 16, inline helpers in mathfunc_inline.h

The guber sources now have 571 VU0/MMI asm statements, down from 1779.
About 1200 became calls to inline functions in the new
code/game/mathfunc_inline.h, which holds 133 helpers of one to four
instructions and is shared with the root files. The linked image is byte-identical to the previous build.

The retail mathfunc_inline.h is lost. The names here follow the vec4
methods in the prototype's dltypes.txt (Sum3, SetZ, AddZ, MinX, ...)
and are not recovered names.

* Plain helpers keep source order. Free helpers may be rescheduled.
* New helpers never share the result register with an input. Use one
  when retail has a separate register and the plain form reuses it.
* Fence helpers also keep memory accesses on their side of the call.
* The acc helpers work on the VU0 accumulator and the q helpers on Q.
  Those with an extra acc argument order only the calls that share it.

Use these in new drafts before writing asm. The asm statements left
were tried with every matching helper form. They changed the function,
mostly through register choice, or have no helper because they mix
several instructions or appear once or twice.

inl.py in build/guber-work/_cl does the replacement. MERGE=1 joins
neighbouring calls into vecSum3. The sources before this round are in
orig3. prune.py drops helpers that no source uses, so run it only when
no draft needs them.

## December 15, second asm reduction

Another 141 VU0/MMI asm statements in Hero, HeroBehavior,
HeroInitBodyState and Vehicle became plain C++. The count fell from
1920 to 1779 across the guber sources. The linked image is
byte-identical to the previous build.

What worked:

* vmove.xyzw between two vf registers is the plain assignment a = b.
* qmtc2.ni from an s32 fails as an assignment because the compiler
  sign extends it. Declare the source register s128 and assign it.
* lqc2 with an offset is a field read such as mat->m_v1.v. Some need
  a volatile read to keep the load in place.
* A store of vf0 works through a local register s128 in vf0.

What did not: a union of s32, float and s128 in place of the transfer
helpers, and converting two to six neighbouring transfers together
(one exact group, in Vehicle). The transfers left over were tried as
assignments, with a retyped source, and moved up to five statements.

auto2.py in build/guber-work/_cl runs these searches. PAIR=1 tries
neighbouring groups. The sources before this round are in orig2.

## December 15, inline asm reduced

The guber sources have 94 fewer VU0/MMI asm statements. Warp,
PredictLand, UpdateLedge, SpawnWaterWake, SpawnLavaAssParticles and
ForwardThrust now set up their constants outside the asm. No function was added or lost, and every
section still matches its previous object, including relocations.
The full image keeps 726 changed bytes.

Most of these were whole-register transfers that the compiler emits
itself: vf = raw (qmtc2.ni), raw = vf (qmfc2.ni), and s128 or vec4
assignments (lqc2 and sqc2). Try the plain assignment first in new
drafts. Of the 432 single transfers tried this way, 93 stayed exact.
The others change the function or do not compile as an assignment. The HeroMath.h
helpers that remain also failed as plain C++ (HERO_FRAME_TO_WORD and
HERO_WORD_TO_FRAME were not tried), except that only some
HERO_READ_COSINE uses could be replaced.

build/guber-work/_cl holds the tools. gcmp.py tests edits to a single
function, auto.py converts transfers, and cmpall.py compares all
files with the copies in orig.

## December 14, JumpOrSnapJumpCheck compiled

Hero.cpp now supplies JumpOrSnapJumpCheck at 0x00521720. All 62 words
match after linking. Snapshot Qe2VbS was split from jIU6Vv with only
this function and the manifest entry updated. The slot audit passed.
All 238404 Guber bytes match retail and the loaded image matches the
previous baseline. Keep the shared root-game build and reports separate.

The earlier stack blocker below is resolved. The prototype records
hitFrame at entry sp-0x30, or sp+0x20 after the 0x50 frame allocation.
At +0xa4, .mdebug records 614363 through 614384 preserve an inlined
vector math expression. Its nested mathfunc_inline.h and mathfunc.h
line sequence through 0x420 also appears at GetIdealThrustFromPad
0x51b790. That live sequence spills the dot product and length at
sp+0 and sp+0x10. The two vec4 slots in lengthWork represent these
inferred temporaries. The original names and input are unknown.
The jump variant has no surviving math instructions or runtime reads.
Run python build/guber-work/sfinal/line_records.py from dl to compare
the prototype records. See sfinal/NOTES.txt for the line sequence.

## December 14, JumpTurnTrans compiled

Hero.cpp now supplies JumpTurnTrans at 0x0051e1b8, all 799 instructions
(0xc7c bytes). This supersedes the earlier tied-register experiments.
The qmtc2 input shares $16 with the preserved register image. Only x
reads the 3.0f bits supplied by C++. The farDown assignment fills the
delay slot. Keep the length assignment with its adjacent VU operation
on one source line to avoid an extra nop at +0x94c.

dlfuncs.txt near 67716 puts top at sp-0xb0 in the 0xe0 frame. The
three scratch slots span up to that endpoint at sp+0x30. Only offsets
0 and 0x10 show accesses. The last slot's purpose remains unknown.
Private checkpoint jIU6Vv based on piw8dz matched baseline.elf, including
all 238404 Guber bytes and 13 tables against retail. The 726 unrelated
image differences remain. The shared credits section blocked a fresh link.

### Open C++ drafts after JumpTurnTrans

Guber-JumpTurnTrans-20261214.zip in ProjectRYNO preserves the drafts
from build/guber-work. None of the following count as compiled.

* RelativeZAngle ra10.cpp matches 406/416 words in game_test.py.
  Scheduling remains at +0x04, +0xc0, +0x140 and +0x45c. ra11scan.py
  variant 3 produced ra10.cpp. ra12.py did worse. Review the inherited
  ACC dependencies and instruction helpers before considering integration.
* FUN_00544548 (GB_GameControllerEndGame) endnew/endTyped.cpp has
  93 differences. endnew/fix.py corrected ten relocation sites for
  eight symbols and checked all fifteen calls. See endnew/NOTES.txt.
* FUN_00516c30 (HandleGadgetSwitching in the prototype) switch3.cpp
  and swopt2.py variant 70 give a first draft with a 0xb0 frame.
  FUN_00516c30Best.cpp is 0xe20 versus 0xeb4 with 815 differences.
  Check call targets and PadRingBitsOn target clearing against
  switch-retail.txt before further tuning.
* JumpOrSnapJumpCheck was subsequently resolved above.

## December 14, UpdateLedge compiled

UpdateLedge now uses C++ in Hero.cpp at 0x00514aa0. All 604 words
match retail. Grouping qmfc2 and mtc1 in the wall-facing dot product
exposes both outputs to SN GCC and eliminates the two comparison
unions. All branches and the facing comparison remain in C++.
The earlier one-byte mismatch notes are historical.

PWGzBw failed to link on the unrelated .game__credits_update.rodata
section. realledge.sh rebuilt production Hero.cpp in the isolated
piw8dz split. The slot audit and baseline comparison passed, as did
the Guber, layout and InitBodyState checks. No root-game edits.

## December 14, JumpTurnTrans transfer and stack

newjump/tied.cpp has 799 instructions. The first qmtc2 preserves its
GPR source and ties the input to its full-width register view. Only
the initialized x lane is consumed. This lets SN GCC place the native
farDown assignment in the conditional delay slot. The remaining 36
word differences all refer to a 0xd0 rather than 0xe0 frame.

newjump/oneextra.cpp gives the expected 0xe0 frame, but adds a store at
+0x494 and shifts seven branches. newjump/align.py compares the words.
Neither draft uses a lui helper. tj1 to tj3 also tested scalar casts,
trigonometric temporaries and constant aggregate initialization.
Do not promote either version until the frame and size agree together.

## December 14, remaining INCLUDE_ASM call-site evidence

Read-only queries on DL_Retail_BootELF_974.65.elf and the prototype
game_dl/guber sources give these candidates. Keep existing assembly
symbols until the corresponding replacements are verified.

| Retail symbol | Prototype source | Supporting retail calls |
| --- | --- | --- |
| FUN_00516c30 | Hero.cpp line 7103, HandleGadgetSwitching(int) | GUI_SwapMainGadget, GUI_UnequipGadget, GUI_UpdateAvailableGadgets |
| FUN_005185d0 | Hero.cpp line 8318, HandleDamage(int) | Transitions calls it. It calls ScaleGetHitMomentum, DecHitPoints and ResetWhoHitMe. |
| FUN_00542168 | GameController.cpp line 995, GB_UpdateGameController() | GB_UpdateNodeLockDown, GB_UpdateMPHud, GB_CheckForCheaters |
| FUN_00544548 | GameController.cpp line 2356, GB_GameControllerEndGame(int, int) | GB_GameControllerSessionMasterEndGame calls it. It calls GB_EndGameStatsAdjust. |

Ghidra reports no references to 0x00526518 or 0x0052651c, and a data
reference at 0x00512480 in ResetHero to 0x00526520. Neither address
has a defined function in this Ghidra database. Do not infer an extra
completed function from the eight bytes preceding the callback.
Retail bytes at 0x005150e8 are b7 00 40 12 2d 10 00 00. The lz22
bitfield comparison variant recovers beqz but spills the Boolean and
increases the frame. Keep lzclean.cpp as the comparison baseline.

For FUN_00544548 keep g95/eg39b.cpp (93 words off). egnew through
egnew9 tried checked name pointers, split field addresses, explicit
offset registers and a pinned result pointer. eg170.cpp restores size
but the player-name base displaces the result base, causing 170 word
differences. jfinal/q14 tested a shared conversion slot without removing
the two extra memory operations. No new production registrations.

## December 14, UpdateLedge native assignments

Prefer lzclean.cpp and HeroLedgeClean.cpp over la1.cpp and HeroLedge.cpp.
The C++ assignments v = ip, wallNormal.v = normal and raw = one replace
three explicit vector transfers. lzlink.sh verified the piw8dz link again.
Only 0x005150eb differs from baseline. No production replacement yet.

lz6 to lz8 and lz12 are diagnostic reductions only. The branch at +0x648
becomes beqz with a direct floating comparison in the following block,
but retail also materializes the Boolean and masks it to a byte.
lz9 and lz14 to lz16 tested the comparison and return forms. Preserve
both parts of the facing test. jfinal/q7 to q12 and jq1 to jq4 test
native transfers and predicted position lifetimes. q4eight.cpp remains
the closest structural JumpTurnTrans draft. Guber-LedgeClean-20261214.zip
in ProjectRYNO contains the drafts and experiments.

## December 14, UpdateLedge 603/604 and jump checks

Still 384 compiled functions. Keep UpdateLedge in assembly. Private
piw8dz split and link using build/guber-work/ledrun.sh compared against
baseline.elf with one differing byte at 0x005150eb, 0x12 vs 0x52.
la1.cpp and the integrated HeroLedge.cpp have the right 0x970 size.
At +0x648 SN GCC annuls the zero return assignment on fallthrough
(beqzl rather than beqz). All other words and relocations match.
la101 through la108 recovered the contact pointer, normal pointer,
zero scale and vector order. la109 through la120 explored the branch,
including return placement, loop shape and hard register lifetimes.
la1.dbr shows jump 1279 borrowing insn 1889 from the return block.
Keep the normal C++ condition. No branch assembly or emitted-byte edits.

jfinal/q4eight.cpp matches JumpTurnTrans frame offsets and the native
delay transfer, with an extra sw and lq from the lane conversion.
Keep J10.cpp too. See jfinal/NOTES.txt. snapfinal found no evidence
for the unidentified local space in JumpOrSnapJumpCheck.
The recovery archive Guber-Ledge603-20261214.zip is in ProjectRYNO.
Rebase the isolated integrated draft on current Hero.cpp before use.

## December 14, three functions verified in HxwYAu

GetGroundInfo, Warp and Vehicle HandleEvent___dupe2 now compile from
source. This supersedes their scratch notes below. The user authorized
the remaining scheduling fixes. GetGroundInfo keeps sub.s, addiu and
daddu together for each surface trace. Warp orders one sub.s and add.s
pair. Vehicle uses lui for the upper half of the fall constant and
retains the lower half in C++. The 16-entry event table is registered at
0x003d4790. No new empty barriers.

The clean isolated split, link, slot audit and baseline comparison passed.
All 238,404 Guber module bytes and 13 tables match retail. The 726
existing differing bytes outside Guber remain. The layout checks and
InitBodyState trace passed. Earlier draft counts below are historical.

## December 14, callback boundary and scheduling checks

In baseline.elf the preceding return at 0x00526510 has its own delay
slot at 0x00526514 (move $2,$6). The stack adjustment at 0x00526518
and nop at 0x0052651c therefore fall after that return. bounds90.py
found no direct branch, jump or aligned pointer to those words in
allocated PROGBITS sections. The only matching low immediate among
addiu, daddiu and ori in executable sections is at 0x00512478, forming
0x00526520 in ResetHero. This scan cannot rule out indirect entry.
Keep the original bytes and lowercase symbol until the split is resolved.

In build/guber-work, gs87.py and gs88.py tested inline call wrappers
and zero register conversions without improving fmt0.cpp. ld90.py to
ld93.py and ld95.py tested UpdateLedge returns, normal pointer types,
scale arguments and loop loads. Retain l18.cpp at 586/604. Warp w90
still has the two ordering differences.

## December 14, GetGroundInfo 808/814

fmt0.cpp replaces g8.cpp as the standalone comparison draft. The
private kZnoCM link used HeroGround.cpp from the current Hero.cpp
with only the GetGroundInfo assembly entry replaced by gbody.cpp.
The separate TkJVhx link with other drafts agrees. Retail frame 0x160,
body 0xcb8 and 25 calls all verified. The clean build differs from
baseline.elf by 22 bytes in just six words. Still 381/399 in production.

At +424/428/42c and +48c/490/494, both groups need sub.s before
li $6,4 and move $8,$0. The compiler issues both arguments while the
second collision height load waits for the FPU. gs75.py pins the first
height to $f0, fixing two more words. fmt0.cpp also removes the mask
and flag bitcasts and matches the existing s32 declaration for forceUpdate.
Keep both argument setups in C++ under D25. The union transfer in
gs83.py changed the function size. gs86.py tested 512 combinations
of argument register bindings, order, placement and skip pointer pinning.
None improved on six words.

Run bash clsync.sh and python3 claudit.py in build/guber-work for
the current clean snapshot. The standalone comparison needs GASM set to
/tmp/guber-checkpoint.kZnoCM/dl and game_test.py fmt0.cpp --show GetGroundInfo.
Guber-Ground6-20261214.zip contains this checkpoint. Never overwrite
the live Hero.cpp or manifest from an archived overlay.

## December 14, linked GetGroundInfo and Vehicle checkpoints

Production remains at 381/399. Keep both assembly entries enabled.
Guber-Ground8-Vehicle2-20261214.zip in the workspace root contains
the drafts and comparison scripts. Recompile g8.cpp and early56/v2off.cpp
with game_test.py from build/guber-work and a private GASM snapshot.
HeroGD.cpp and Vehicle2.cpp are reference overlays only. They also
contain unrelated drafts and must never replace production files.

- GetGroundInfo g8.cpp is 806/814 in private TkJVhx with the retail
  0xcb8 size and 0x160 frame. All 25 calls match at their addresses.
  Run bash gsync.sh then python3 gaudit.py for this snapshot. Compared
  with g24.cpp, early56/g20.cpp solved the counters and underwater test.
  reset56/namespacefirst.cpp binds a namespace-scoped s128 variable to
  the EE zero register. This lets SN GCC put qmtc2 in the reset branch
  delay slot. tail56/g18.cpp solved all remaining foot-loop differences.
  merge67.py combined those drafts. gs69.py variant 2 against sl0.cpp
  uses ordinary C++ for the two pre-Slope copies and an MMI_OP or
  MMI_ASM load for the argument after Slope (MMI_ASM in g8.cpp).
- Only +418/41c/424/42c and +480/484/48c/494 remain (hex). Target
  moves the flags zero to the end of each argument group. The draft
  issues it alongside the height store, then both pointer moves issue
  together and the height reload/subtraction move late. See gg56.sched2
  locally. gs53 through gs72 cover many argument type, register and
  volatile combinations. Review scratch formatting and remove obsolete
  declarations before registration. Check all Hero slots after linking.
- HandleEvent___dupe2 in early56/v2off.cpp is 563/565 in the DvGSVQ
  private link, including correct dispatch table. bash vsync2.sh checks
  Vehicle2.cpp. Only +220 and +224 are reversed. See early56/NOTES.txt.
  The volatile ordered reads and integer-one bit reinterpretation worked
  for both the Vehicle and Hero height tests without scalar load helpers.

## December 14, GetGroundInfo at 790/814

g24.cpp supersedes g44.cpp. Production still uses assembly, 381/399.
The private TkJVhx link has 24 differing words at the correct 0xcb8
size and 0x160 frame. All 25 jal sites and targets match. Run
python3 gaudit.py after bash gsync.sh from build/guber-work in the
same private snapshot. HeroGD.cpp is an overlay only. The archive
Guber-GetGroundInfo-24-20261214.zip contains the standalone drafts,
scans and a reference overlay. See the prior checkpoint for setup.

- From g44 use gs39 variant 14 (FLOAT_BITS_REG and VU0_OP for
  qmtc2/vaddx), gs42 variant 1 (VU0_OP for the distance result),
  gs45 variant 128 (roll pointer), gs46 variant 4 (signed hotspot
  via two shifts), gs48 deduplicated variant 6 (last angle call),
  gs50 variant 12 (normal load/store), gs51 variant 0 (saved hero
  address), gs53 variant 5 (mask/flags bits pinned to GPRs).
- Linked differences in hex are 21c/220, 384/394, 418/41c/424/42c,
  480/484/48c/494, 64c/650, 7cc/7d0/7d8/7dc, a70/a74/a8c/a9c/ab0/ab4.
  The 418 group repeats at 480. flags is early and the height subtraction
  is late. gs54 and gs55 varied placement and pointer pinning. g26.cpp
  avoids the mask and flags bitcasts for two more differences. Review
  those bitcasts and clean draft formatting before final integration.
  No additional assembly permissions were used.

## December 14, GetGroundInfo linked update

g44.cpp supersedes the initial drafts. Private TkJVhx link verified
770/814 instructions, size 0xcb8, frame 0x160 and all 25 jal offsets
and targets. Still assembly in production, 381/399. The standalone
draft uses the prototype bool. HeroGD.cpp uses s32 to agree with the
existing Hero.cpp declaration. Do not copy the overlay into production.
The other experiments in the overlay also remain incomplete.

Run python3 /ProjectRYNO/tools/game_test.py g44.cpp --show GetGroundInfo
in build/guber-work with GASM=/tmp/guber-checkpoint.TkJVhx/dl.
For the existing private snapshot only, bash gsync.sh links HeroGD.cpp
and python3 gaudit.py compares the function and calls. gdev.yml and
the overlay are reference inputs. Fresh private builds need their own
snapshot path in groot.txt. Guber-GetGroundInfo-44-20261214.zip is at
the workspace root. Keep the earlier zip for historical scans.

- gs11 through gs16 recovered the signed counters, stack work area,
  collision probes and surface paths. gs18 corrected the offGood
  update after collisions. Do not use earlier drafts for this counter.
- gs19 and gs20 recovered the vector normal, slope and water checks.
  gs21 through gs24 cover gravity and foot calculations. gs28 index 2
  reuses the collision normal pointer to read pMoby via COLLOUTPUT,
  with a volatile quicksand reset. Verify the alias when integrating.
  gs29 index 0, gs31 index 18, gs32 index 12, gs33 index 8, gs34 index 1
  and gs37 index 1 lead to g44. Each scan overwrites GetGroundInfoBest.cpp.
- Biggest remaining pair is +0x410..42c and +0x478..494. Retail interleaves
  the collision arguments with the height load/subtract, ours emits the
  argument copies early. gs30, gs36 and gs38 failed to improve both.
  Other offsets are +58/64, +21c/220, +364/368, +384/394, +3ac/3b0,
  +5d8/5dc, +64c..654, +7cc/7d0/7d8/7dc, +a70/a74/a8c/a9c/ab0,
  +bf8/c00/c6c/c78. All offsets hexadecimal.
- Before promotion, reconcile prototype declarations and field types,
  remove unused externs, clean scratch formatting, move vector helpers
  to their owning headers and rerun the isolated full link and slot audit.
  No additional assembly exceptions were used.

## December 14, GetGroundInfo draft

Production remains at 381/399. No manifest or slot changes. Scratch in
build/guber-work. The separate Guber-GetGroundInfo-20261214.zip at
the workspace root includes the drafts and scans. Run in the container
from that folder with GASM set to /tmp/guber-checkpoint.XtpSkW/dl
or another private split tree. Use python3 /ProjectRYNO/tools/game_test.py
g600.cpp --show GetGroundInfo. Quick comparisons mask relocation fields.

- g600.cpp covers both update gates, collision and surface handling,
  gravity, and both foot probes. The frame matches 0x160. The body is
  0xcf8 vs 0xcb8 with 600 differing words including extra length.
  The 25 call sites need a linked target check. Verify all scratch
  declarations and move helpers into the owner header before integration.
- gs9.py variant 21 uses actual pitchSlopes, rollSlopes and feetHeights
  indexing. Prefer this over g674.cpp and g645.cpp, which are historical
  compiler experiments using out-of-array pointer arithmetic. The latter
  two are inputs or references only. fHpzJV map has CollOutput at
  0x239740 and CollOutputPush at 0x239770, so CollOutputPush[1]
  aliases CollOutput.normal and the word 0x28 before it is pMoby.
- gs10.py variant 64 (g675.cpp) has the shorter 0xcd0 body. Passing
  the angle arrays in $6 then reading the union directly prevents
  extra saved-register pressure. Keep both signed modulo expressions.
  In g600.cpp the $2 short yields lhu plus shifts at +0x1ec where
  retail uses lh. Look at the offGood conversion and underwater counter
  next. Check GP vs absolute loads of worldUpdateTime, SphericalWorld
  and g_gameType in the linked file. The scalar height adjustments in
  the hotspot 13 and 3 paths still need the retail vector operations.
  Review gravity sign and scratch ordering before treating as equivalent.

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

## Verified checkpoint, 2026-12-14

**InitBodyState is complete and enabled in the default build.** Snapshot
/tmp/guber-checkpoint.Qe2VbS compiled 387/399 functions (96.99%) with
156,644/236,184 body bytes (66.32%). All 238,404 module bytes and all 13
compiled tables (2,104 bytes) match retail. The loaded image matches the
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

12 split entries remain explicit assembly. They include additional suspected
remnants, so do not describe that number as a confirmed real-function count.
No worker, probe, or build from this task remains active. No commits were made.
The separate root-game progress CSV/summary was preserved; this report is scoped.

## Inventory

| Module | Compiled | Retained assembly entries | Classified debris |
| --- | ---: | ---: | ---: |
| GadgetBox | 77 | 0 | 7 |
| GameController | 28 | 3 | 2 |
| Guber | 11 | 0 | 0 |
| GuberEvent | 7 | 0 | 4 |
| GuberFunc | 14 | 0 | 5 |
| GuberMoby | 18 | 0 | 4 |
| Hero | 170 | 5 | 35 |
| HeroBehavior | 8 | 2 | 0 |
| HeroInitBodyState | 2 | 0 | 0 |
| HeroTransitions | 5 | 1 | 1 |
| LevelBox | 17 | 0 | 3 |
| LocalHero | 1 | 0 | 0 |
| Master | 3 | 0 | 2 |
| MessageHandlers | 1 | 0 | 0 |
| Targeting | 1 | 0 | 1 |
| Team | 2 | 0 | 0 |
| Vehicle | 22 | 1 | 9 |

## December 14, final 18 in progress

The verified production checkpoint is still AQ5hLD. These trials are isolated
in build/guber-work and do not change compiled totals. The local archive
Guber-381-drafts-20261214.zip at the ProjectRYNO root preserves seven
standalone comparison inputs. Run recheck.py there after extraction with
GASM pointing to a private split. This only checks masked instructions.
Use game_test.py --show to inspect the differences and link before promotion.

- Warp reached 574/576 in W2.cpp. HeroDev.cpp linked in WbyIYm with
  exactly six differing bytes from the baseline. Only sub.s at +0x40c
  and add.s at +0x410 exchange places. Reversing the two float assignments
  swaps mfc1 at +0x420 and +0x424 instead (xp16.cpp). See warp_end/NOTES.txt,
  w564.sched2 and wa574.py. The approved 0.866 and 1.15 immediate loads
  and matrix copy are used. The first-person mode constant 1 stays C++.
  D23 uses the small bootSettings address view through float then pointer
  in $2 to keep the addition operands in retail order. Before integration,
  move inline helpers into HeroMath.h and keep the real reference ABI of
  DeleteMotionBlur. devsync.sh is specific to the isolated WbyIYm snapshot.
- JumpTurnTrans in jump_end/clean.cpp reached 789/799. HeroJD.cpp
  linked both this and Warp in gRQnyW. Running python3 jdiff.py in
  build/guber-work confirms the ten and two remaining mismatches.
  s58/s59 split the D_220CA8 address around the grouped dot product.
  Offsets +0x2ac, +0x458, +0x50c and +0x940 store 16 bytes too high.
  The other six differences span +0x4cc to +0x4e8. See jump_end/NOTES.md.
  dlfuncs.txt 67716-67727 puts predictedPos in vf3 and the two top/bot
  pairs at 0x30/40 and 0x50/60. Do not invent a stack slot for predictedPos.
  Keep the 3.0f immediate in C++ per Troy.
- Vehicle HandleEvent___dupe2 reached 560/565. VehicleDev.cpp with
  evdev.yml linked in DvGSVQ. Running python3 vdiff.py confirms all 16
  jump table entries at 0x003d4790 and exactly five mismatched words.
  Keep the initialized GAME_GP_DATA definitions for D_220DB0/D_220DB4
  per game_section.h. Extern declarations add an instruction. Use the
  same link placement in the manifest when promoting the function.
  relative_end/v5off.cpp has vmaxw and move reversed at +0x220/224.
  At +0x440..448 the compiler prioritizes the final use of the position
  pointer over HeroDeathHeight. Both reads volatile give the right order
  but change the delay slot. Keep both loads in C++ per Troy.
- UpdateLedge in l18.cpp is 586/604 after linking in private snapshot
  fHpzJV. Recheck with bash lsync.sh from build/guber-work, using the
  HeroLD.cpp overlay and ldev.yml. No production changes. Remaining
  linked offsets in hex are 210 214 298 29c 394 39c 3a4 3b4 3b8 3bc
  3c0 508 50c 538 53c 540 544 648. From l23.cpp use ld649.py
  variant 10 (s64 collision mask in $5), ld657.py variant 11
  (group ground position store and transfer, then load and both
  vector additions), ld659.py variant 0 (scratch zero before
  wallNormal zero). Preserve escaped newline in l18.cpp. Start with
  ledge_end/l49.cpp, then ld628.py variant 23, ld629.py, ld630.py,
  ld633.py variant 2, then ld643.py variant 59 on l27.cpp. Pin testHigh
  and testLow pointers to $20 and $18 between ordered vector stores
  to match +0x78c..798. Branch-local wall constants and VU0_OP for
  forward fixed +0x1b4..1f4. Load gravity in both normalization paths
  before negating zOfsOnWall. Keep the ordered near load before ++step.
- RelativeZAngle reached 351/416 in relative_end/RelativeZAngleBest.cpp.
  Explicit accumulator dependencies and nonvolatile VU0_OPs let the
  comparison at +0x9c issue early. See relative_end/NOTES.txt for the
  remaining matrix and FUN_00544548 scheduling work.

## December 14, PredictLand and remaining work

AQ5hLD verified all 303 PredictLand instructions after linking. Hero.cpp
passed 200/200. Troy approved two position argument copies in addition
to the two frame copies and mask. HERO_LAND_ARGS keeps the pair
together in each nonvertical path. Preserve the shared source line for
vmove and vrsqrt in case 1. Splitting it inserts a nop at +0x1d8.
The projection, scalar arithmetic, branches and root selection stay in C++.

- Warp improved to 556/576 in warp_end/WarpBest.cpp. Keep the ordered
  camera flags store, grouped network stores and first matrix stores.
  wa536.py and wa537.py tested pointer types, mode loads and second
  matrix products without further improvement. See warp_end/NOTES.txt.
- JumpOrSnapJumpCheck still has 11 stack differences. Prototype line
  17475 and dlfuncs.txt 68809 identify only hitFrame on the stack.
  No speculative padding. jump_end/jt.cpp starts JumpTurnTrans with
  two states. Continue at 0x0051e2e0 per jump_end/NOTES.md.
- Investigate the split at func_00526518. ResetHero at 0x00512474
  references 0x00526520 for fps.fVars.special_target_func. Prototype
  mpFPSCam_NetTargeting(FpsCamVars &) matches the locals. The first
  eight bytes appear to precede the callback. Keep one pending function
  and leave lowercase symbols unchanged. See relative_end/NOTES.txt.
- Prefer h87/RelativeZAngleBest.cpp over relative_end/r1.py despite
  the lower difference count in the latter. Check the early compare
  and register lifetime. For FUN_00544548 keep g95/eg39b.cpp. Reusing
  the checked source name pointer in eg534.py changes register allocation
  and shortens the code. None of these drafts were enabled.

## 95% checkpoint (historical)

December 14 snapshot e1oyN6 supersedes the earlier scratch notes below.
Hero.cpp passed 199/199 and GameController.cpp passed 30/30.
SpawnLavaDeathParts matched all 141 words with the approved f14/f12
argument copies after loading &MU. The color uses C++.
GB_FindValidResurrectionSpot matched all 168 words. Keep the ground
query center load, axis store, radius transfer and approved radius copy
together with the two VU inputs. Splitting that sequence moves the
4.0f load. The second spot check uses the SN quadword calling convention
for both vectors through a target-specific function pointer cast.

Troy also approved two frame-bit copies in PredictLand. The isolated
pl526.py trial still swaps the position argument copy with mul.s at
0x234/0x238 and 0x3b8/0x3bc. Keep the retail assembly until resolved.
The five approved copies apply only to these three functions.
No additional barriers or arithmetic helpers were introduced.

Targeting func_0054AF48 meets D21. The preceding jr at 0x0054af40
returns after its delay slot. The next 112 bytes contain only register
adjustments and nops, including the last four bytes of slot alignment.
debris465.py checked the retail load segments for pointers, direct jumps
and relative branches and scanned split assembly for references. Only
the local labels matched. JUNK_ASM preserves the slot. This removes 108
body bytes from the denominator without adding a compiled function.

### December 14, CheckGrindAtPos

JGClS9 passed all 192 words. Keep PlaySound immediately before
CheckGrindAtPos with GRIND_PRECISION on both so the incoming stack
arguments use the quadword save area. The volatile input position store
belongs after work[2] in the stack layout. Passing the downward offset
through a float then s64 in $3 keeps the transfer order.

### December 14, VU immediate loads

uKJO6s verified SpawnWaterBubbles and ToggleFPSMode. Troy allowed the
two immediate VU transfer sources, the collision mask in PredictLand
and the color in SpawnLavaDeathParts. Additional scalar load/store
cases are CheckGrindAtPos, GB_FindValidResurrectionSpot and Warp.
The VU transfers in the two new matches use native register assignment
to keep qmtc2 in the branch delay slot.

### December 14, three further matches

TMpl4Q passed with Turn3D_XYZ, ThrowWrench and SwimSurfTransition.
The second set of user-approved scalar load/store cases covers those
three functions, PredictLand and SpawnLavaDeathParts. HERO_STORE_TRIG
handles the rotation stores. SwimSurfTransition pairs the ray start
with the hit height and uses a separate local for the adjusted height.
The linked totals are 375/399, five functions from 95%.

### December 14, six additional linked functions

Five user-approved D25 load/store cases passed together in KxcuMQ.
The exceptions are limited to these sites. UnderwaterTransitions loads
position Z with lwc1. SpawnWaterSplash uses swc1 for the first trig
component. DoBehavior_Swim reads previousState with lw after qmfc2.
DoBehavior_Jump uses lwc1 for behavior.z. GB_CheckForCheaters stores
the disconnect and help flags with sw and sb. All branches and scalar
arithmetic remain C++. The jump loop retains the retail final preload
of the adjacent ObjectList word, which is never used.

QueueGadgetEvent___dupe2 (0x00548620, 1,004 bytes) passed in tRP9eH.
Its source name is QueueGadgetEvent. SN calculates incoming stack
offsets using the previous function's register precision. Keep
GetGadgetSpeed immediately before the overload with both instances of
GADGET_EVENT_PRECISION. The repeated first register is intentional.
This checkpoint has 372/399 functions. Eight more reach 95%.

### Historical trials before the six matches

Scratch nine.py runs game_test.py for the nine candidates and saves
nine-<symbol>.log. All nine have retail sizes. The December 14 check
found 23 differing words before relocation checks.

| Symbol | Differing byte offsets |
| --- | --- |
| UnderwaterTransitions | 0x20, 0x24 |
| DoBehavior_Swim | 0x9c4, 0x9c8 |
| SpawnWaterSplash | 0x190, 0x194 |
| GB_CheckForCheaters | 0x10c, 0x110 |
| SpawnWaterBubbles | 0x1a0, 0x1a8 |
| ToggleFPSMode | 0x1a4, 0x1a8, 0x1ac |
| FUN_0052cba8 | 0x96c, 0x970, 0x974 |
| GB_FindValidResurrectionSpot | 0xf8, 0xfc, 0x100 |
| Turn3D_XYZ | 0x1b8, 0x1bc, 0x1ec, 0x1f0 |

For GB_FindValidResurrectionSpot prefer rs464.cpp. It uses the prototype
GetGroundZ(vec4, int, float, moby *, float) by value. In rs461.sched2,
cycle 9 issues the store and transfer group before the center load.
rs458.cpp corrects that order but issues 4.0f too early at cycle 11.
The separate th9, la9 and su9 NOTES.txt files cover ThrowWrench,
SpawnLavaDeathParts and SwimSurfTransition. Keep their prior drafts.

The linked count remains 366. Keep these trials under build/guber-work
out of the manifest until the instruction and relocation checks pass.

- Prefer j375/proto.cpp for FUN_0052cba8. WaterTile and collDamIn
  pointers and the CollDamageMobyDirect___dupe2 call at +0x944 were
  checked. The last three words at +0x96c through +0x974 still differ.
- t375/NOTES.txt covers the two Turn3D_XYZ scheduling conflicts.
  The latter store aliases the hero rotation load at insn 643.
- r375/NOTES.txt covers GB_FindValidResurrectionSpot (165/168).
  Grouping the loads with conversion allows a constant to issue early.
- For GB_CheckForCheaters compare ck443.sched2 block 8 with
  ck444.sched2 block 6. Only the latter groups the first timer reset
  with setting the disconnect flag. That fixes the body but changes
  the prologue. ck442 and ck446 through ck450 did not beat g85/ck.cpp.
- u451.py tests scalar casts for UnderwaterTransitions, still 46/48.
  bu454.py tests narrowing the scale before a native vector transfer.
  Keep bu416.cpp. No new assembly exceptions used.

HandleEvent passed at 0x350 bytes. Passing individual byte references
through readByte preserves the three addiu stack addresses. spawnCritter
keeps the common spawn, owner and hit point operations in each event arm.
The return event uses update3709_t::death at 0x2b0. The typed version
in Hero.cpp checks the prototype size (0x2e0) and death offset at compile
time. The isolated link and baseline comparison passed again.

December 14 follow-up under build/guber-work (no new matches):
- snew/try1.py through try3.py tested state aliases and local layout in
  DoBehavior_Swim. Keep the 770/772 candidates below.
- wnew/NOTES.txt records SpawnWaterSplash at 166/168. The multiply
  feeding MB_randRange still issues before the second trig store.
- cnew/NOTES.txt records the failed pointer binding and threshold tests
  for GB_CheckForCheaters. Keep g85/ck.cpp.
- u433.py and u435.py tried pinning the 0.4f constant and volatile
  registers. Keep u217.cpp. j434.py changed earlier code in the jump.
- bu437.py tested union bitfields for the bubble scale. The compiler
  rejects both s32 and s64 bindings to vf2 (bu438.py, bu439.py).
  Keep bu416.cpp and fp416.cpp as scratch candidates only.

ForwardThrust now matches at 0x240 bytes. For the initial and Y rotations
combine prot3w with the sine mtc1, then extract cosine with vecLowFloat.
Only the first trig scratch store in each pair needs volatile ordering.
The W lane of vf1 survives the subsequent xyz move as it does in retail.

GetJumpPeak passed the full link at 0xfc bytes. Troy approved using
VEC_LOW_ORDERED on the float held in $1 for this function only. The transfer
keeps the half-step constant ahead of both loads. Use unsigned address
registers for velocity and outTicks to preserve their saved registers.

The earlier December 14 links added 5,536 bytes across five functions.

- GetHeroRelativePolarVector in Hero.cpp (184 bytes). Binding the radius
  to $f12 and the scaled cosine to $10 as a float puts the stack adjustment
  after both multiplies. HERO_READ_COSINE transfers the rotated low word
  with mtc1 after the destination load. No empty barrier is needed.
- GadgetTransitions in HeroTransitions.cpp (3,676 bytes). Read ground.dist
  again in each second descent test to schedule the floating-point copy.
  Passing the state timer through an unsigned register before its signed
  comparison preserves the branch delay slots.

Scratch under build/guber-work is excluded from the count. h95/w45.cpp
matches 548/576 words of Warp at the retail size. h95/x11.cpp and
h95/x21.cpp are both four words off for Turn3D_XYZ. See h95/NOTES.txt
for the remaining offsets. For DoBehavior_Swim, b95/ds36.cpp matches
770/772 with the store and immediate reversed at 0x9cc and 0x9d0.
b95/ds54.cpp moves that discrepancy to the load and transfer at
0x9c4 and 0x9c8. ds396.sched2 shows why the compiler chooses the load
first. ds36proto.cpp and ds54proto.cpp correct SpawnPart_034 to the
dlfuncs.txt signature (two vec4 references, two floats, packed color)
without changing those scores. The prototype lists float len at sp-0x50.
ds430.py combines the VU store and transfer, leaving the 0x9cc pair.
Changing the comparison width in ds431.py did not improve it. Wider
transfer outputs in ds432.py made the match worse. g95/eg39b.cpp reduces the end-game routine to 93
word mismatches plus an incorrect relocation. Do not promote it yet.
g95/NOTES.md tracks GB_CheckForCheaters (two differences) and
GB_FindValidResurrectionSpot (three). b95/NOTES.txt covers the jump
and swim transitions.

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
  too early (u219.cpp). SwimSurfTransition in b95/sw8.cpp has eight differences
  including reversed loads at 0x78 and 0x1f4 and argument setup at 0x2e0.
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
