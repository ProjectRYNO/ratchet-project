# ProjectRYNO: instructions for AI contributors

Read this file before editing. It is the main rule set for every game in this
repository: rac, gc, uya, and dl. Game-specific examples must be adapted using
that game's own verified configuration; do not transplant Deadlocked addresses.
Follow the user's current scope and preserve unrelated work. These instructions
support authorized work; they do not create extra approval gates or authorize
publishing, deleting someone else's work, or changing unrelated tools.

## Start here

* Locate the Git root (the parent of this file's `.agents` directory). A surrounding
  workspace may also be called ProjectRYNO. Run `git status --short` here.
* Read [source conventions](../docs/decompilation/STYLE.md) before code edits.
* Read [the shared game workflow](guides/GAME_WORKFLOW.md) for strict matching and
  bringing up another game.
* For Deadlocked, read [AI workflow and commands](guides/DEADLOCKED.md) for environment
  setup, validation choices, clean builds, ISO packaging, and handoff requirements.
* For Deadlocked function recovery, check the
  [OpenRAC function map](../src/games/dl/DOCS/symbols/OPENRAC.md) first. OpenRAC's
  `rac4-decomp` is a separate, MIT-licensed decompilation of the same NTSC-U disc with
  matched C for most of the game. `src/games/dl/DOCS/symbols/OPENRAC_FUNCTION_MAP.tsv`
  pairs 3,867 of our functions with their source files, each verified by address, size
  and bytes. Use the checkout read-only (DECISIONS.md D30).
* Check the Deadlocked work boards before editing, and add your claim first:
  [GAME_ROOT_WORK.md](../src/games/dl/DOCS/libraries/GAME_ROOT_WORK.md) for game root
  files, [GUBER_WORK.md](../src/games/dl/DOCS/libraries/GUBER_WORK.md) for `game/guber`,
  and [LEVELS_WORK.md](../src/games/dl/DOCS/levels/LEVELS_WORK.md) for level overlays.
* Deadlocked level overlays (the code in each level WAD) are separate code images
  with their own split, names and byte check. Read
  [level code](../src/games/dl/DOCS/levels/README.md) before touching
  `config/levels/`, `code/game/levels/` or `build/levels/`.
* Load only the relevant skills below. They are ordinary Markdown instructions;
  assistants without a skill loader should read the indicated `SKILL.md` directly.

| Task | Repository skill |
| --- | --- |
| Replace an INCLUDE_ASM function with C/C++ | [.agents/skills/ryno-decompile/SKILL.md](skills/ryno-decompile/SKILL.md) |
| Decompile a Deadlocked level image function (`code/game/levels/<image>/`, or `code/game/levels/shared/` for SHARED lines) | [.agents/skills/ryno-decompile/SKILL.md](skills/ryno-decompile/SKILL.md) ("Level overlay functions") |
| Recover global names, declarations, structs, or headers | [.agents/skills/ryno-symbols-types/SKILL.md](skills/ryno-symbols-types/SKILL.md) |
| Split, compile, diagnose builds, audit an ELF, or pack an ISO | [.agents/skills/ryno-build-verify/SKILL.md](skills/ryno-build-verify/SKILL.md) |
| Split, name or byte-check a Deadlocked level overlay | [.agents/skills/ryno-build-verify/SKILL.md](skills/ryno-build-verify/SKILL.md) (level overlays section) |

## Invariants

1. Require identical executable bytes, retail runtime layout, and in-game behavior.
   Run the strict loaded-byte/header comparison; functional tests and allowed-slot
   audits alone do not establish 1:1 matching. Build output must genuinely
   come from compiled source and remaining split assembly, not a copied original
   ELF or executable bytes substituted for the function being decompiled.
2. Original public entry addresses, data addresses, load segments, and bytes
   inside and outside replacement slots must match for a completed build. Existing
   nonmatching replacements remain unfinished under this requirement. For the
   Deadlocked placement mechanism, register replacements
   in `config/decompiled_functions.yaml`; never hide failures by widening allowed
   ranges, restoring fallback symbols, removing assertions, or suppressing tests.
3. Keep Makefile/linker changes minimal. Fix source, symbols, manifest, or splitter
   inputs where appropriate. Generated `config/*.ld`, `code/asm`, and `build/`
   are not durable places for fixes. Read the generator before changing its output.
4. Finish `make split` before compiling. Never run `make -j8 split elf`, overlap
   splitting with compilation, or run two builds in the same output directory.
   `-j8` parallelizes jobs within a target; it does not enforce pipeline ordering.
5. Headers and INCLUDE_ASM files are not fully tracked as dependencies. After
   changing them, force the affected objects to rebuild; `make -B -j8 elf` is the
   straightforward full rebuild. After symbol/manifest/split changes, split first.
6. In Deadlocked, keep `ALLOW_NONMATCHING=0` (the default). Setting it to 1 suppresses assembly
   still needed by this mixed C/assembly build. PERMUTER is for host tests only.
7. Retail instructions determine behavior and addresses. Ghidra pseudocode,
   prototype sources, `dltypes.txt`, `dlglobals.txt`, and external ports are
   evidence, not interchangeable versions of the retail executable.
8. Name existing storage with ordinary `extern` declarations and symbol-file
   mappings. Do not allocate a duplicate global, invent a prototype-to-retail
   address delta, or guess layouts to make the compiler accept a declaration.
9. Use the original module grouping. In Deadlocked, keep boot-option functions in `boot.cpp`.
   Preserve per-function section attributes required by the fixed-address slots,
   even though ordinary organization should otherwise be at file/module level.
10. Keep tests outside production headers/source; do not restore SND_HOST_TEST
    branches or header size-check typedefs. Extend external ABI/behavior checks
    for meaningful new behavior. A cosmetic/documentation edit needs no ELF build.
11. Never leave worker, agent, or session tags in source, headers, or config. Test-file
    prefixes such as `AK_` or `AP_` belong only to scratch file names under
    `build/game-work/`; identifiers must not carry them (`AK_vec4`, `AK_g_Hero`) or
    tag suffixes (`NetInfoAJ`, `FadeToBlackAM`, `FsAM2`), and section comments must
    not say `===== AJ additions =====`. Use the real retail/prototype name. If the
    name already exists, extend or merge into the existing declaration (split filler,
    keep the real size and offsets) instead of adding a second view. Only when a
    distinct view is truly required for matching (for example a data-less or
    unknown-size declaration to avoid small-data addressing), give it a descriptive
    name such as `StreamSysSmall` or `g_gameTypeVol`, with a comment saying why.

## Nonmatching development builds

The user permits building, packing, and running nonmatching development builds
while working toward exact matching. Report their strict-comparison failures
clearly; do not block ordinary compile/test work merely because C output differs.
A slot-audit pass remains different from an exact-matching pass.

For SVO3, the user explicitly authorized integrating behavior-tested C/C++ that
fits the original retail slots even when instructions differ (2026-10-07). Track
those replacements as unfinished matching work; retain strict comparison results
and do not call them byte-exact. This does not permit guessed behavior or layouts.

In Deadlocked game code, a function counts as finished when it keeps retail's logic
flow and fits its original slot, and its match is at least 98% for a harder or bigger
function, or 100% for a simple one (decided 2026-12-25, user; DECISIONS.md D29 defines
the percentage and "simple"). Every agent works this way (restated 2026-12-31, user):

- A short or easy function: get it to 100%.
- A troublesome function, one that takes a long time because it is harder, bigger or
  otherwise difficult: work it to at least 98%.
- A function at 98% or more but not 100%: leave a comment directly above it saying so,
  so it can be found and taken to 100% later. Use the existing marker, with the cause
  when you know it:
  `/* Not byte-exact yet: 3 instruction words differ from retail (register allocation/scheduling only). */`
  This applies in boot, level and shared sources. Remove the marker when the function
  becomes exact.

Keep reporting a non-exact function as nonmatching in strict comparisons. The
verification tools and the 98% bar itself are unchanged.

## Reliable completion

Inspect the relevant source, manifest, and tool implementation before editing.
Record uncertain identifications separately; retain assembly when a function's
behavior or placement has not been established. Use the smallest meaningful
validation for the change, and investigate failures rather than relaxing checks.
Report what changed, what passed, and what was not exercised. Successful linking,
ELF auditing, ISO packing, emulator boot, and gameplay are separate claims.
Maintain the workflow/skills when changing the mechanism they describe. Historical
counts, compiler output sizes, and generated report paths in older docs are not
proof of the current checkout's behavior.

## Track progress and hand off

For sustained changes, consult the game's progress tracker and the
[decision/issue log](../docs/decompilation/DECISIONS.md) before repeating research.
Use [the verifier](../docs/build/VERIFICATION.md) for build/test reporting; update
tracked progress after verification. Record runtime observations with the
[smoke checklist](../docs/build/EMULATOR_SMOKE_TEST.md). Use
[the handoff template](templates/HANDOFF.md) when work needs a resumable summary.

## Current decompilation priority (2026-10-07)

The user subsequently requested more decompilation and less testing. For ongoing
SVO3 work, prioritize retail/Ghidra/prototype recovery and C/C++ integration.
Keep compilation, public-address/slot checks and matching-status reporting; defer
new behavior suites and routine full regressions unless a specific concern needs
one. Preserve existing tests. Mark new functions as behavior-unverified when
those tests were deferred; nonmatching integration remains authorized.
