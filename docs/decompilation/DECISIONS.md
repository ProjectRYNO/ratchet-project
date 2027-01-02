# Build decisions and known issues

These entries explain current constraints. Recheck source/tool evidence before
changing a mechanism; this is not a ban on justified improvements.

## Decisions

| ID | Decision and reason | Evidence / consequences |
| --- | --- | --- |
| D01 | Keep function sections and original slot bounds. Public addresses and raw pointers constrain placement. | `decompiled_functions.yaml`, `split_dl.py`; a single section per source file can shift entries. Never enlarge a slot into its neighbor. |
| D02 | Run splitting before compilation, serially. | Split post-processing normalizes alignment and regenerates the linker layout. Compiling midway previously shifted addresses. |
| D03 | Force compilation after header/INCLUDE_ASM edits. | The Makefile lacks complete dependency tracking; stale objects previously kept old D_ references after symbol renames. |
| D04 | Build 989snd with SN GCC 2.95.3 v1.36 and its bundled GNU assembler through pinned wibo; preserve remnant words and slot guards. | Updated 2026-10-16: `-G16 -O2 -fopt-stack -mno-check-zero-division`, assembler `-EL -G8 -g`. Use explicit 64-bit `mode(DI)` callback data: SN's `long long` is 128 bits. This supersedes the Sony 2.9 profile. See `989SND_MATCHING.md` and its verified inventory; do not apply sound flags globally or call remaining differences matching. |
| D05 | Pack ROM from configured load ranges, not raw RAM-address objcopy output. | Deadlocked network code lives far away in memory; the split ROM is packed. See ELF reconstruction history. |
| D06 | Bind names to existing storage with extern/symbol mappings. | Allocating another C global is not a rename. Prototype layouts/addresses need retail validation. |
| D07 | Matching and development usability are separate results. | Nonmatching development builds may compile/run; exact matching remains the goal. The verifier returns nonmatching separately and offers a strict gate. A genuinely matching C build must not be rejected merely for having zero changed bytes. |
| D08 | Preserve source/module ownership and keep tests external. | Boot options belong in boot.cpp; header ABI checks and host-test branches do not belong in production declarations. |
| D09 | Switch jump tables of compiled functions get read-only data slots at their retail addresses (decided 2026-10-14). Retail keeps each SVO3 function's tables in the main `.rodata`; without a slot, `switch` code cannot match. | `tools/svo3_rodata_sections.py` moves each SVO3 function's `.rdata` into `.svo_<Module>_<fn>.rodata` (contents unchanged). `decompiled_functions.yaml` `rodata:` lists each slot (exactly the retail table extent, code-address entries only, owning function named). `split_dl.py` carves the retail data at slot bounds and places the compiled section with overflow assertions; unregistered sections are discarded, so a missing slot fails the link. `check_main_elf.py` allows changes only inside slots of registered compiled functions. Ten SVO3 table slots are registered; all ten match retail. Extended to iksemel on 2026-10-14: the same helper routes `.iks_*` tables; later tables of one iksemel function receive numbered sections, preserving inter-table padding. Five iksemel slots and all 40 functions now match without relocation masking. |
| D10 | Classify retail zero padding as `junk` textbin segments, not functions (decided 2026-10-14). | splat labelled `func_01F27658` inside 150,332 zero bytes after the last SVO3 function (0x01F0C844..0x01F31380). The range is now `junk/net.text/4c0844_4e5380`; the fake function and its slot were removed. Loaded bytes are unchanged. |
| D11 | Write out SVO3/iksemel jump-table loads instead of using the `lw $r,$Lnn($r)` macro (decided 2026-10-18). Sony `as` 2.10-ee sometimes encodes the macro's first instruction as `lw` instead of `lui` depending on the preceding instruction; the linked code then loads its jump target from a garbage address. | `tools/svo3_rodata_sections.py` emits `lui $1,%hi(L)`, `addu $1,$1,r`, `lw r,%lo(L)($1)` (the macro's intended expansion, as retail has it). Found in UTF8 `UTF8_CountCharacters`; every other table load was already correct and is byte-identical after the change; iksemel unchanged (40/40). |
| D12 | Reproduce retail's binary patches in four CPage functions with an inline-asm branch (decided 2026-10-19, user). In `DestroyPre/Post/InTransitionArray` and the CPage constructor, one instruction of each element-clearing loop was overwritten with a branch to the loop's closing delay slot, so the memsets never run; no compiler output can produce that. | `code/svo3/CPage.cpp`: each loop contains `__asm__ __volatile__(".set noreorder
| D13 | Accept decomp-permuter "fake matches" in SVO3 (decided 2026-10-20, user): no-op or odd-but-valid C that changes only register allocation or scheduling, behaviour unchanged. | Each is marked `// fake match: permuter (register allocation)` or `(scheduling)`. Inline asm (other than D12), retail words and slot widening remain forbidden. Workflow: `src/games/dl/build/svo-library-work/PERMUTER.md`. First use: ListBoxTag `addItem` (`index++; index--;`). |
	b 1f-4
	.set reorder" ...)` with a `__asm__("1:")` label after the loop and a comment explaining the patch. Readable instructions only; no retail words. Runtime behaviour equals retail (the clears are skipped). All four match. The constructor's asm sits where the overwritten `i++` was (end of the loop body), is not volatile, and branches relative to itself (`b 2f+20` / `2:`), so it schedules exactly like the increment did. |
| D14 | Build CHttp `downloadBody` without GCSE (decided 2026-10-26, user). Retail shows none of the `-Os` GCSE code hoisting of its two identical `Recv` arms (the source keeps the dead `m_contentLength` load only through those arms); turning GCSE off for all of CHttp breaks six other functions, and 2.96 has no per-function options. | `code/svo3/CHttp_downloadBody.cpp` holds the function unchanged; the Makefile adds `-fno-gcse` for that object only; its slot in `config/decompiled_functions.yaml` names the new object (same section `.svo_CHttp_downloadBody`, same address). Other flags unchanged. |
| D15 | Allow inline-asm `$gp` reads in six boot SDK functions (decided 2026-10-28 and extended 2026-11-03, user): `sceSifCallRpc`, `sceSifAddCmdHandler`, `sceSifAddRebootNotifyHandler`, `sceMpegAddCallback`, `sceMpegAddStrCallback`, `sceSifMCallRpc`. Retail copies `$28` through a register and keeps surrounding stores in source order, which a plain register variable does not reproduce. `iSetTimerHandler` was on the original list but matched without asm. | `GET_GP()` is one `__asm__ volatile("move %0, $28" : "=r"(x))` per function; `GET_GP_MEM()` adds a `"memory"` clobber where retail reloads afterwards (`sceSifAddCmdHandler`, which has one read per branch, and `sceMpegAddStrCallback`). Other inline asm stays forbidden apart from D12. |
| D16 | Allow minimal inline-asm fragments in boot SDK functions that are otherwise C (decided 2026-11-03, user): `sync`, `ei`, `mfc0 $12`, `$gp` save/restore and COP2 status reads, where retail shows C code around a small instruction fragment. `sbrk`, which the decision names, also uses single-instruction `di` and `sync.p` fragments. | Single-instruction fragments inside C bodies, in `code/sdk/`, plus the two-instruction `$gp` pairs (`move`/`move` and `move`/`lw`) that retail keeps together; splitting those pairs loses the match. Pure syscall stubs and whole-function assembly stay retained `INCLUDE_ASM`. No embedded retail words, slot widening or fallback symbols. |
| D17 | Allow two named exceptions beyond D16 (decided 2026-11-04, user): `InitTLB32MB` (`mtc0` writes to `$6`, `sync.p`, a variable pinned to `$25`) and `iWakeupThread` (one `addiu $3`/`syscall` block, result pinned to `$2`). | These two functions only. `SetT2`, `iGetTimerSystemTime` and `GetTimerSystemTime` were offered and declined here; D18 later allowed `SetT2` and `GetTimerSystemTime`. |
| D18 | To reach 80% of the boot SDK, allow larger inline asm in non-stub functions, only as many as the gap needs (decided 2026-11-04, user). Order: functions with real C structure first (`DIntr`, `StartThread`, `sceGsResetPath`), then `frombcd`, `sceVu0*`, `_sceSDC`, `_sceIDC`, `sceSifWriteBackDCache`; `SetT2` and `GetTimerSystemTime` last; `iGetTimerSystemTime` and `_kExitTLBHandler` followed for the 100% push; the latter ends its block by switching to a discarded section, so GCC's appended return leaves the slot. | Real instructions only: no embedded retail words, slot widening or fallback symbols. Pure syscall stubs stay `INCLUDE_ASM`. Functions converted under D18 are mostly asm inside a C wrapper, so they raise the percentage without adding recovered C logic; the docs must say which ones. |
| D19 | Convert the 66 pure syscall stubs to C wrappers through one `SYSCALL_STUB` macro, lifting the earlier rule that kept them as assembly (decided 2026-11-04, user). | Same bytes and no recovered logic, so docs must state a separate count of functions that are real C next to the headline percentage. No embedded retail words. |
| D20 | Allow VU0 macro-mode and 128-bit MMI inline asm in compiled game code (decided 2026-11-19, user), to recover the root `code/game` functions that use VU0/MMI. Game code is compiled with `-mvu0-use-vf0-vf31` (added for all game objects; every existing match was unchanged), so SN GCC allocates VU0 registers and emits `lqc2`/`sqc2`/`qmtc2`/`qmfc2` and their delay slots itself, which is how retail's code was produced. The inline asm can be revisited later and replaced with C once the original `mathfunc_inline.h`-style helpers (or an equivalent that compiles to the same bytes) are reconstructed. | Order: first try plain C, since `s128` copies already give `lq`/`sq` and `vec4 { s128 v; }` copies match without asm. Otherwise only the VU0/MMI operations go in asm, through `VU0_ASM`/`MMI_ASM` from `code/include/game_vu0.h`, with `j` operands so the compiler allocates registers and loads; no `$vf` names hard-coded in asm text besides `vf0`/`ACC`/`I`/`Q` (when only VU register allocation differs, a `register s128 x __asm__("vfN")` variable may pin the register retail uses), no whole-function asm, no `jr` in asm, no embedded retail words, no slot widening. Hand-written assembly (split asm marked `handwritten`, and modules not in `GAME_SN_NAMES` such as `fastfunc`, `shadowproc`, `mathfunc_asm`) stays `INCLUDE_ASM`. Every converted function is listed in `src/games/dl/DOCS/libraries/GAME_VU0.md` and counted separately from plain-C functions. |
| D21 | Count dead-stripped debris in game code as junk, not functions (decided 2026-11-20, user; extends D10). splat labelled 265 root `code/game` regions as `func_XXXXXXXX` that cannot be functions: nothing in the retail asm references them (no `jal`, no address taken) and they contain no `jr`, `j` or branch, so they can neither be reached nor return. 162 are only `addiu $29,$29,N`/`nop` runs (stack-adjust leftovers of functions the linker removed); the rest add at most a few stray loads/stores. | They are written inline in their module as `JUNK_ASM(name, "	instr
| D22 | Write hand-written game assembly as ordinary `GAME_SECTION` functions whose body is the retail instructions in inline asm (decided 2026-11-22, user; goal: no `INCLUDE_ASM`). Splat marks these `handwritten`: they use instructions GCC never emits for C (`addi`/`add`/`sub`, `mtc0`/`mfc0`, `teq`, `$1`), branch back to their own entry, etc., so there is no C to recover. | The function keeps its real signature (prototype mangled name where it decodes); the body is `__asm__ volatile(".set noreorder
| D23 | Keep game code at `-G8` and use per-symbol small-size declarations where retail loads a global's whole address (decided 2026-11-29, lead, from a full-module test). Retail builds some globals' addresses whole (`lui`+`addiu`, or the unsplit `lbu`/`sb sym` macro) and splits others into `%hi`/`%lo`. A global `-G16` reproduces the first kind for the 16-byte camera arrays and fixes Transition_SetupMovieIds, but makes 11 exact functions in 8 modules worse, because retail splits a genuine 12-byte array (`TfragDists`) that `-G16` treats as small data. | Under `-G8`, when retail takes a global's whole address, declare a small-size view of that symbol in the module with a one-line comment saying why (examples: `extern float ScreenFade[1]`, `extern int CamPostUpdRoutineCntLa[1] __asm__("CamPostUpdRoutineCnt")` in camera.cpp, the one-byte `GlobalFlags` view). Keep the real declaration in the owner header. Don't change the `-G` flag; revisit only if the retail selection rule is found. Test runner: `build/game-work/lctools/allcount_g16.sh`. |
| D24 | Allow a one-instruction inline-asm `sqrt.s` in compiled game code where retail emits it (decided 2026-12-04, user; extends D20). The original `mathfunc_inline.h` is not available (neither the prototype decomp nor the user has it), and the SN GCC build does not emit `sqrt.s` from `sqrtf` the way retail does. | Write a `static inline float` helper that wraps a single `sqrt.s %0, %1` with float register constraints and use it only where retail has `sqrt.s`. Keep everything else in C. |
| D25 | Allow one-instruction inline-asm helpers for retail instructions that SN GCC 2.95 cannot emit from C (decided 2026-12-09, user, delegated to lead; extends D20/D24). The allowed helpers are: `abs.s`; `mtc1` from the low word of an `s128` register to an FPR; `mfc1` of a float's bits into a GPR (`floatBits`) where retail feeds a float to VU0 through mfc1 + qmtc2; `addiu $x,$0,0` for a zero that retail builds that way; and the constant loads that retail emits next to each MMI op, placed inside that MMI asm statement. | Each helper is a `static inline` function or macro that emits exactly the retail instruction and nothing else, placed in its owner header (`fastfunc.h` for scalar math, `vector.h`/`game_vu0.h` for vector ops). Use a helper only where retail has that instruction; everything else stays C. Verify the linked function and its data under D31. |
| D25a | Scoped exceptions to D25 for Deadlocked boot functions (2027-01-01, extended 2027-01-02 by user). Only `M4265_SetupStripSTs`, `M4265_GetStripVerts` and `M4265_SetupStripVerts` may share a two-instruction integer absolute-value helper (`blezl` with signed `sub` in the delay slot). SN GCC emits `bltzl` and `subu` for the bounded row offset. | Only `_167_DrawMesh` may use individual retail scalar load, store or register-transfer helpers where native scheduling fails. Keep branches and arithmetic in C++ outside the shield helper. For `_167_DrawMesh` alone, two repeated C assignments to the same matrix row are allowed for scheduling if the compiler eliminates both extra stores and the linked function meets D29. Mark this in source if used. In `Transitions` only, the credited OpenRAC zero constraint may keep the rail probe multiplication and zero load inside the loop when the linked slot and table match exactly. No other empty barriers or whole-function assembly under this exception. D28, D29, D31 and D33 still apply. |
| D25b | Four boot ProjectGUI exceptions only (2027-01-02, user). GuiMain_PrintCommaNumber may reuse the D25a absolute-value helper. CtlBox::Update may read incoming $17 through an empty output constraint to preserve the retail return when neither transition changes. | HudRadar_UpdateNearest may load X before Y in its variant of FLOATS_LOAD_PAIR. MenuPlanet_TestForTournamentFocus may clobber $8 with an empty constraint in the first search loop only. No memory barriers. All four require exact linked retail matches and D31 verification. |
| D26 | Accept D22 whole-function inline asm for `NormalizeColumns`, `CS_RemoveRotationAroundAxis` and `CS_ReflectVector`, although the prototype lists them under `.cpp` sources (decided 2026-12-09, user). They were probably C++ built on the lost inline-asm helpers, with nops, `vwaitq`, `mtsab`/`qfsrv` and `beql` sequences that D20 C cannot reproduce. | They are counted as inline asm, not C. Revisit them if those helpers are ever recovered. |
| D27 | Accept register-allocation and scheduling fake matches in Medius as a temporary measure (decided 2026-12-15, user; extends D13 to Medius). The remaining Medius near misses come from gcc 2.96 register-allocation or scheduling ties that no plain-C form reproduces. Allowed: a local register variable pinned to the register retail uses (`register T x __asm__("$17");`) and the empty-asm operand statements already used in Medius (`__asm__("")`, `__asm__("" : "+r"(x))`, `__asm__("" :: "r"(x))`), only where they change allocation or scheduling and leave behaviour unchanged. | Each use is marked `// fake match: register pinning` or `// fake match: scheduling`. Try plain C first; raw instructions, retail words and slot widening stay forbidden. `DOCS/libraries/MEDIUS.md` keeps a list of fake-matched functions and counts them apart from plain C, so they can be revisited and replaced with plain C later. |
| D28 | Keep inline asm in game code to a minimum (decided 2026-12-16, user: there is more assembly in the decompiled code than wanted; applies D20). This covers asm statements and register pins. | Order for game code: plain C++; then a helper from `code/game/mathfunc_inline.h`; then `VU0_ASM`/`MMI_ASM` for a single operation. Add a register pin only where the function does not match without it. The helper names are ours, because the original header is lost. A cleanup counts only if the function stays exact and the linked build passes the D31 checks. How-to: `src/games/dl/DOCS/libraries/GAME_VU0.md`. |
| D29 | Completion bar for game-code functions (decided 2026-12-25, user). A function counts as finished and can be integrated when it has the same logic flow as retail and fits its original slot, and its match is at least **98%** for a harder function or **100%** for a simple one. User's words: "functions at a 98% or greater is acceptable for harder/troublesome/bigger functions, while 100% for smaller/easier functions ... the functions must still have the same logic flow, as well as fit in the same slot." As of 2026-12-28, only the per-function percentage determines match acceptance. There is no separate limit on differing instructions. Restated for all agents on 2026-12-31 (user): get a short or easy function to 100%. Work a troublesome function (one that takes a long time because it is harder, bigger or otherwise difficult) to at least 98%. When a function stops at 98% or more but not 100%, leave a comment directly above it saying so, so it can be found and taken to 100% later. User's words: "if it's a short or easy function, get it to 100%. If it's a troublesome function that takes awhile to decompile due to it being harder/bigger/something, do work it to be 98% correct. if the function is at 98% but not 100%, please leave a comment above the function saying so ... Codex has already been doing this, but I want all agents to do this." The verification tools and the 98% bar are unchanged. | Match % = identical instruction words at the same offset as retail, divided by the retail word count: (total - N) / total, where N is the "N words differ" count from `tools/game_test.py` or `build/game-work/st.sh`. Working definition of **simple**, for agents to apply consistently: plain C/C++ with no VU0/MMI or other inline asm, and a retail size up to 0x100 bytes (64 instructions). Everything else counts as harder; the lead or user may reclassify a function. The slot rule (D01) and logic equivalence are not relaxed. A function above the bar that is not exact keeps its `/* Not byte-exact yet: N instruction words differ ... */` marker on the line directly above it (boot, level and shared sources alike; give the cause when known, e.g. `(register allocation/scheduling only)`). The marker is the list of functions to take to 100% later (`grep -rn "Not byte-exact yet"`); remove it when the function becomes exact. It stays reported as nonmatching by the strict comparison (D07), and still has to pass the linked checks in D31. Below the bar, keep working on it, or integrate it as unfinished with the marker under the existing nonmatching-integration permission. |
| D30 | Use OpenRAC `rac4-decomp` (MIT until 2026-10-12, GPL-3.0 since; see D33; same NTSC-U disc) as reference evidence for function recovery (decided 2026-12-25, user). | Read-only: read and grep its files; never run its scripts, builds or tests. The verified function map is `src/games/dl/DOCS/symbols/OPENRAC_FUNCTION_MAP.tsv` (3,867 pairs, generated by `src/games/tools/openrac_map.py`). Pairs are checked by address, size and, for 3,116 of them, OpenRAC's committed byte fingerprint; rows that could not be proven are in `OPENRAC_FUNCTION_MAP_REJECTED.tsv` and must not be treated as matches. How to port: `src/games/dl/DOCS/symbols/OPENRAC.md`. Their C is evidence like the prototype (invariant 7). Keep our names, types and headers (D06) and the inline-asm limits (D20/D25/D28). First uses: `CS_AddRotationVel` and `SetPalMode` were ported exactly. |
| D31 | Remove the fixed 726-byte whole-ELF requirement (2026-12-28, user). | Report the actual differing byte count. No fixed total is required. Keep the runtime header, symbol, slot and read-only data checks. Compare the linked functions and tables against retail and report strict differences under D07. D29 still governs game-code acceptance. |
| D32 | Organize Deadlocked level overlays as code images, not per-level folders (decided 2026-12-29, user). The 47 level overlays on the disc reduce to 14 distinct code images. User's words: "start with the multiplayer maps" and "use mp for the folder name". | `config/levels/levels.txt` maps level IDs to images: `mp` for every multiplayer map, and the lowest level ID (`00`-`15`) for the others. Code the same as boot stays in its boot source file under `code/game/` and is linked into each image (`SAME_AS_BOOT` lines). `code/game/levels/shared/` holds code that two or more images have and boot does not, decompiled once and linked into each (`SHARED` lines; user chose this "Shared folder" design on 2026-12-31 over per-image copies), and `code/game/levels/<image>/` code found only in that image. Names come from the boot symbols plus `config/levels/names.txt` (`tools/level_names.py`); generated symbol files are not edited by hand. Each image must pass `make level-check` (0 differing loaded bytes and the retail entry point). Details: `src/games/dl/DOCS/levels/README.md`; claims: `LEVELS_WORK.md`. |
| D33 | Use clean-room tactics on the hardest functions (decided 2027-01-01, user). User's words: "update the decision rules to include using clean room tactics when on the hardest functions (those troublesome 98% ones for example)". This applies to a troublesome function (D29) that is still below the bar after ordinary work, or that sits at 98–99%, when an outside decompilation (such as OpenRAC `rac4-decomp`) has a matched version of it. | Split the work into two roles. The **reader** opens the outside source and writes a prose description only: helper layout and parameter kinds, statement order, types, control flow, compiler flags, and the scheduling or allocation tricks the match depends on, each with the retail instructions it produces. The description contains no code and no identifiers or comments copied from the outside source, and it stays out of the repository (use scratch space). The **implementer** is a separate agent that never opens the outside source. Its evidence is the description, retail asm, Ghidra, the prototype and our own sources. It writes the C/C++ under D06, D20, D25, D28 and D29. The reader does not write code for a function they have read. **Licence:** `rac4-decomp` was MIT only until 2026-10-12 (last MIT commit `dedfcd41`). Code added after that, which covers most of its functions, is GPL-3.0. Port outside code directly only with the user's approval for that function, as a fallback when the clean-room split fails, and say so in the commit. First use, 2027-01-01: ShadowVolume_Fire went from 55 differing words to exact (662/662). ComposeCameraMatrix did not reach the bar this way; the best clean-room attempt still had 177 of 275 words differing. |
.set noat
" ... ".set at
.set reorder" : : : "memory")` with retail's labels, and either the compiler supplies the final `jr $31; nop` (functions ending that way) or the asm keeps its own returns and ends with `GAME_ASM_TAIL(name)`, which moves the compiler's appended return into a discarded section; `sound_loop_compat.py` repoints the one debug record that would span sections, so no `-g0` is needed (`-g0` is not code-neutral with this compiler). The same pass leaves backward branches of short loops inside inline asm exactly as written, because retail's hand-written loops never got the compatibility padding. `%%hi`/`%%lo` are escaped; `%gp_rel` operands (unsupported by Ps2EeAs) are the numeric offset with the symbol in a comment. VU0 ops splat left as `.byte`/`.word` are written as mnemonics (`build/game-work/vu_decode.py`, every word round-trips). Functions that branch into another function's labels (6 groups in `miscproc`, `mobyanim`, `shadowproc`) share one slot: the group is one `GAME_SECTION` function named after its first member, later members are `.globl` entry labels inside it, and `game_test.py` compares a merged slot against the members' concatenated retail words. Reported as a separate inline-asm count next to the C count. |
" ...)` instead of `INCLUDE_ASM(...)`, so the source shows exactly which bytes they are: the same instructions in the same `.game_<name>` slot (`game_section.h`; in modules outside `GAME_SN_NAMES`, `include_asm.h` emits them into `.text` in place). `%gp_rel` operands are written as the numeric offset from the retail encoding, because SN's Ps2EeAs does not accept that syntax. `function_progress.py` counts only `INCLUDE_ASM`, so they are no longer counted as functions. Loaded bytes are unchanged (checkpoint still 726). Root `code/game` total went from 1,710 to 1,445 functions; matches are unchanged by this. List: `src/games/dl/DOCS/progress/JUNK_REGIONS.txt`. Any `func_` that is referenced or contains control flow stays a function. |

## Current issues / research backlog

| ID | Issue | Next evidence or action |
| --- | --- | --- |
| K01 | Existing C output is not fully byte-matching. | Use measured per-function slot results in the progress tracker; investigate compiler/ABI/codegen and padding without hiding differences. |
| K02 | Boot options have two build profiles. | The default retail comparison reproduces stack padding and assumes valid input. Use BOOT_OPTIONS=safe for deterministic padding and bounded decoding. Host tests retain the safe profile. See DOCS/build/ELF_REBUILD.md. |
| K03 | Full gameplay and audible sound are not established by the automated suites. | Record emulator scenarios using the smoke checklist; preserve the distinction between SDK mocks and hardware behavior. |
| K04 | RAC, GC, and UYA lack verified game Makefiles/profiles. | Establish each game's split/assembly matching baseline before borrowing the DL build design. |
| K05 | Some recovered types are prototype-only. | Validate retail access widths/offsets before using them; preserve the evidence labels in the type inventory. |
| K06 | Retired asset-bank repacking could corrupt debug-font extraction in rebuilt discs. | Superseded by boot-only CLI replacement, which preserves original game data. Full-disc byte comparison verifies preservation; keep emulator checks separate. |
| K07 | ps2dev ee-gcc 3.2.3 never emits MIPS sibling (tail) calls; retail does. Tail-calling functions and wrappers cannot fit retail slots. | **Decided 2026-10-13 (user):** SVO3 objects build with SCE ee-gcc 2.96-ee-001003-1 and its bundled `as` (Makefile `ee-gcc296` target, SVO3 rule); the rest of the game stays on 3.2.3. **Extended 2026-10-13 (user) to iksemel**, which ships with SVO3: 9/9 probed functions matched under 2.96 `-Os` vs 1/9 under 3.2.3; it uses the SVO3 flags minus `-mno-split-addresses` (`src/games/dl/DOCS/libraries/IKSEMEL.md`). The compiler is 32-bit and runs through `src/games/tools/ee296_statshim.c` (LD_PRELOAD) for bind-mount stat. Evidence: `src/games/dl/DOCS/libraries/SVO3_TAIL_CALL_BLOCKERS.md`. Do not widen slots. |
| K07 | ps2dev ee-gcc 3.2.3 never emits MIPS sibling (tail) calls; retail does. Tail-calling functions and wrappers cannot fit retail slots. | **Decided 2026-10-13 (user):** SVO3 objects build with SCE ee-gcc 2.96-ee-001003-1 and its bundled `as` (Makefile `ee-gcc296` target, SVO3 rule); the rest of the game stays on 3.2.3. The compiler is 32-bit and runs through `src/games/tools/ee296_statshim.c` (LD_PRELOAD) for bind-mount stat. Evidence: `src/games/dl/DOCS/libraries/SVO3_TAIL_CALL_BLOCKERS.md`. Do not widen slots. Sony `as` also runs with `-g` (no assembler delay-slot reordering, matching retail; only `.mdebug`, which the linker discards, changes). |

Medius compiler finding (2026-10-13): the recovered
`medius/rt_util/rt_memory` functions use SCE `2.96-ee-001003-1` plus bundled
`as`, with `-O2 -G0` and default split-address optimization. Three functions
(184 bytes) match retail exactly; the complete 776-byte module is preserved.
Only this verified object uses the new Medius rule. Other Medius components and
historical compiler identity remain unproven. See
[src/games/dl/DOCS/libraries/MEDIUS.md](../../src/games/dl/DOCS/libraries/MEDIUS.md)
for the controlled compiler matrix, flags, and verification limits.

SDK compiler finding (2026-10-13): `code/sdk` uses the SCE 2.96 compiler and
bundled assembler with its own `-O2 -G0` profile, preserving default split-address
optimization and alignment. Seven C probes across three modules match 744 retail
bytes; the fourth module still needs a C probe. Switching the four assembly-only
objects to this rule preserves every loaded byte in the isolated full rebuild.
See [SDK compiler evidence](../../src/games/dl/DOCS/libraries/SDK.md).

Historical failures to avoid repeating include exit/Exit filename collisions on
Windows, incorrect HI16/LO16 target aliases, misplaced section-relative linker
assignments, and stale lowercase test paths on Linux. The
[ELF reconstruction notes](../../src/games/dl/DOCS/build/ELF_REBUILD.md) and
[platform checks](../build/PLATFORM_VERIFICATION.md) describe the fixes.
See [989snd notes](../../src/games/dl/DOCS/sound/989SND_REUSE.md) for sound-specific
behavior and [type evidence](../../src/games/dl/DOCS/types/RECOVERED_TYPES.md) for
layout limits. Record new decisions with the concrete reason and evidence rather
than making a failed experiment into a universal rule.


### 2026-10-16: 989snd exceeds the 90% exact-function milestone

Fresh serial split and forced build verify 54/59 (91.53%) exact complete slots,
up from 51/59. Flush, bank-load callback, and EE bank load now match. The
prototype's four-word return buffer plus explicitly mapped scalar views of its
first word/status and the completion-record callback reproduce retail's mixed
GP/absolute accesses and independent reads; no new storage or instruction
patching is involved. Keep the SN v1.36 compiler `-G16` / assembler `-G8` profile.
The state suite asserts all shared-storage alias addresses. Sound behavior
3,013/3,013, ABI, globals, SDK, iksemel, and slot/runtime audits pass. Module
backlog is 1,291 bytes across five functions; whole-game strict comparison still
fails with 10,638 changed loaded bytes inside registered slots. Gameplay untested.
See `src/games/dl/DOCS/sound/989SND_MATCHING.md` and the 989SND progress JSON/CSV.


### 2026-10-17: 989snd sender recovery; 95% remains unfinished

Keep SN v1.36 and its current flags. The asynchronous sender now reproduces
retail packet-store/copy order and callback-index reloads, reducing 705 to 50
complete-slot differing bytes. All 54/59 exact functions remain; module backlog
is 636 bytes. Both sound suites (3013 cases), SDK, iksemel, slot/header audits
pass; strict whole-game result is 9983 differing loaded bytes inside registered
slots. Additional native assembler versions/options did not reproduce retail's
six-instruction short loops. No generated instruction rewriting was integrated.
The best startup countdown candidate overruns its slot and stays research-only.
See DOCS/sound/989SND_MATCHING.md for artifacts and rejected toolchain probes.

## 2026-10-19: 989snd reaches 100% with a source-derived assembler profile

All 59 C functions, 18 retained fragments, and 7,236 module bytes are exact.
SN GCC 2.95.3 v1.36 still uses `-G16 -O2 -fopt-stack -mno-check-zero-division`;
its GNU assembler uses `-EL -G8 -g`. The Makefile now inserts
`tools/sound_loop_compat.py` to reproduce the observed legacy six-instruction
short-loop profile, including the delay instruction. It consumes only compiler
assembly; branch encoding derives from operands and labels, without retail
ELF input, function-name exceptions or post-link copying. Four startup extern
views preserve the original second-element address forms without new storage.
The prior blanket rejection of assembly adaptation was an overly broad reading
of the rules against copied executable bytes and hidden assembly fallbacks.
This profile is explicit and independently tested; the exact historical
assembler version remains unidentified.

All 3,013 sound behavior cases, 17 compatibility tests (including five actual
assembler vectors), SDK 20/20 and iksemel 40/40 plus five tables pass. Strict sound
verification now runs through `tools/verify.py`; `TESTS/check_989snd.py` checks
compiled definitions, entry addresses, slot bounds and every module byte.
The isolated snapshot build needed the committed SVO3 RTCommSock source and
existing case-sensitive DnsCache header alias, plus a temporary medius D_168BAC
symbol alias. Those unrelated live files were not changed. Whole-game strict
comparison remains NONMATCH: 3,917 loaded bytes within registered slots, all
outside sound; runtime headers and other loaded bytes match. Gameplay untested.
See `src/games/dl/DOCS/sound/989SND_MATCHING.md` for reproducible evidence and limits.

## 2026-10-19: Recover the older newlib math sources

Imported the 37 math sources present in boot.elf from official newlib 1.9.0,
retaining attribution/license and excluding upstream copies from source discovery.
The evidence favors the older 1.8.2/1.9.0 family; it does not uniquely identify a
release. SN GCC 2.95.3 v1.36 with `-G0 -O2 -fno-builtin` and assembler `-EL -G0`
produces 14 exact C functions (37.84%), including the float cosine kernel and
scalbnf. Remaining functions keep explicit assembly. Source/compiler evidence,
archive hashes and follow-up targets are in `DOCS/libraries/NEWLIB_LIBM.md`.

Preserve the original CDCDCDCD alignment bytes as textbin fragments. Compiler
constants already materialized in instructions may leave duplicate unused
.rodata; the new helper refuses to remove it if any relocation, exported symbol,
or writable/executable flag makes removal unsafe. Five assembler fixtures test
that guard. No original executable instructions are copied into compiled functions.

All 21,272 libm bytes match; 1,760 are verified compiled function bytes. The
slot/header audit passes and existing 989snd/SDK/iksemel matches remain exact.
Whole-game strict differences remain 3,917 bytes outside libm. Verification uses
an isolated snapshot with the previously documented unrelated SVO3/header and
medius alias accommodations. Gameplay untested. The standard verifier now includes
`check_libm.py`; progress is scoped to LIBM.json/CSV to preserve concurrent SVO3 work.

## 2026-10-19: Expand libm to 31 exact C functions

Sony GCC 2.9-ee-991111-01 with `-G0 -O2 -fno-builtin` reproduces 30 of the 37
newlib 1.9.0 functions. Verbatim newlib 1.8.1 `rint` adds the 31st; 1.8.2 and
later introduce a volatile temporary and do not match. Pin this compiler archive
in the Makefile, preserve the older source attribution, and leave six unmatched
IEEE float kernels as explicit assembly. This does not establish one unique SDK release.

Reuse exact read-only-data placement for compiled numerical constants and strings.
The splitter now preserves partial-word padding after a six-byte string by splitting
only a literal word, never a relocation. Regression tests cover that boundary and
relocation rejection. No slot was widened. Unreferenced duplicate pools still use
the guarded removal helper. The library checker now verifies compiled pools too.

Full isolated ELF verification: 31/37 (83.78%), 15,956 compiled instruction bytes,
1,762 compiled constant bytes, and the entire 21,272-byte library match. Original
source splits survive splitting. Runtime-header/slot audit and placement safeguards
pass. Strict whole-game differences remain 3,917 bytes outside libm, unchanged from
the baseline. The same documented snapshot-only unrelated build accommodations
remain necessary; no gameplay testing was performed. See NEWLIB_LIBM.md and
LIBM_FOLLOWUP_PROBES.json for reproducible evidence and the remaining six targets.

## 2026-10-19: Complete libm at 37/37 exact C functions

Pin `ee-gcc2.9-991111-01.tar.xz` (SHA-256
`ed684fd98f89d36b0121caab311052089103e3b36241fcef4338cc9ea41c75b8`).
It reports the same version as the preceding `991111a` archive but emits the
retail floating-division workaround naturally. Five remaining float kernels
match unchanged 1.9.0 source; verbatim 1.8.2 `ef_asin.c` completes the last one.
Keep the already established 1.8.1 `s_rint.c`. No inline assembly, instruction
substitution, or padding adapter was needed. Related UYA compiler research supplied
the lead; Deadlocked's unmasked linked-byte checks establish the result.

All 37 functions are C and exact (100%): 21,180 instruction bytes, 2,046 compiled
constant bytes and all 23 four-byte alignment gaps. All original source splits
and public addresses remain. Full isolated ELF verification and slot/header audit
pass; strict whole-game comparison retains the same 3,917 differences outside
libm. The documented unrelated snapshot accommodations remain; gameplay untested.
See LIBM_FINAL_PROBES.json and NEWLIB_LIBM.md for provenance and reproduction.
