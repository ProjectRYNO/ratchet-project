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
