# Guber recovery and coordination

Updated: 2026-12-12. Owner: Codex Guber conversation.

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

## Verified checkpoint: final batch

Snapshot `/tmp/guber-checkpoint.zrtewR`, 2026-12-12:
- 155 compiled functions in 13 Guber modules, all byte-exact.
- All 238,404 bytes across all 17 Guber source modules match retail, including
  explicitly retained assembly and original slot padding.
- Inventory: 471 split entries, including 14 classified debris entries. Other
  suspected remnants remain assembly until individually classified.
- Serial split, forced full ELF build, and slot/runtime-header audit pass.
- Whole-game strict comparison remains nonmatching: 726 pre-existing differing
  bytes outside Guber. The entire loaded image equals the completed ASTRM baseline.
- 573 SN layout/offset checks plus 18 event, Gid and pad-message bitfield
  vectors pass in the durable test. Both compiled switch tables (96 bytes)
  match retail at their original data addresses.
- No ISO packaging, emulator boot, or gameplay testing was performed.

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

All integrated replacements are plain C++; no executable instruction substitutions
or widened slots were used. Original recovered function and variable names are
retained per Troy's correction (`PlayJumpLandSound`, not a new module prefix).
Flat existing linkage labels such as `GetTeam___dupe4` remain unchanged; original
source names use overloads where necessary. Global names include `LocalHostId`,
`sFreeEventList`, `sUsedEventList`, `pNetMobyClassEventHandler`, and
`s_juggernautIndex`.

302 split entries remain explicit assembly. They include additional suspected
remnants, so do not describe that number as a confirmed real-function count.
No worker, probe, or build from this task remains active. No commits were made.
The separate root-game progress CSV/summary was preserved; this report is scoped.

## Inventory

| Module | Compiled | Retained assembly entries | Classified debris |
| --- | ---: | ---: | ---: |

| GadgetBox | 43 | 34 | 7 |
| GameController | 7 | 26 | 0 |
| Guber | 9 | 2 | 0 |
| GuberEvent | 7 | 1 | 4 |
| GuberFunc | 13 | 6 | 0 |
| GuberMoby | 13 | 9 | 0 |
| Hero | 29 | 181 | 0 |
| HeroBehavior | 0 | 10 | 0 |
| HeroInitBodyState | 0 | 2 | 0 |
| HeroTransitions | 0 | 7 | 0 |
| LevelBox | 17 | 0 | 3 |
| LocalHero | 1 | 0 | 0 |
| Master | 1 | 4 | 0 |
| MessageHandlers | 1 | 0 | 0 |
| Targeting | 0 | 2 | 0 |
| Team | 1 | 1 | 0 |
| Vehicle | 13 | 17 | 0 |

## Next recovery work and known traps

- Core: `GetObject___dupe2` is one redundant argument-move short despite its
  correct 0xf0 size; `CreateReservedObject` and `CreateMaster` need initial list
  base/register scheduling. `DeleteMaster` differs in two load/store positions.
  Best candidates and exact offsets are in `build/guber-work/core/NOTES.md`.
- GuberFunc distance: correct 0x88 size, nine differing words; VU arithmetic is
  established but integer register allocation and scratch-store scheduling differ.
  Keep the real function in assembly until exact. Integrated helpers use no VU asm.
- GuberMoby/Vehicle/Hero team-friendliness predicates: compiler coalesces a result
  register where retail has an additional move. Do not insert padding or fake
  operations to hide it. Master selection, migration-update and event-dispatch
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
- Hero `GetAnimScaledVal` and controller `GB_GetPlayerScore` use retail `cvt.w.s`
  rounding; an ordinary C integer cast emits `trunc.w.s`. Do not assume the
  prototype pseudocode cast proves equivalence. No scalar inline assembly was
  added to force these matches. `IsTired` also lacks retail division padding.
- Vehicle driver teleport's second call passes gettingOut=true, unlike the
  misleading prototype pseudocode. Targeting rejection uses <=0 hit points to
  preserve retail NaN behavior. Keep the verified FXSpawn empty-object size 1;
  an unsized byte-array declaration changes address-load scheduling.
- Hero `SendConvertToJuggernaut` uses `g_NetMessageId[11]`, not prototype [16].
  The explicit unsigned-byte transport-flags overload preserves the retail call
  ABI alongside the SDK's signed-char overload.
- `FUN_0053cc50` is the Vehicle `GB_GetNumVehicles` getter but is currently split
  into the tail of GuberEvent. It remains assembly until source ownership and
  boundaries are corrected together. Do not count it as completed GuberEvent C.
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
All workers finished. Continue Hero.cpp first. This file now has 46 compiled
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
