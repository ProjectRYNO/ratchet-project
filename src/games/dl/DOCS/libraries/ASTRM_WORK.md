# ASTRM recovery and coordination

Updated: 2026-12-12. Owner: Codex astrm conversation, with three delegated agents.

## Scope and concurrent work

Troy assigned `code/game/astrm/ee/src/astrm.cpp` and `gadgetcache.cpp`. Claude Code
owns the root `code/game/*.cpp` work. Troy reported Claude ran out of tokens;
background compiler searches nevertheless remained active, and other root-file
changes appeared during this task. Preserve all of that work. This session did
not run game_harvest/game_round, stop searches, or alter root game source files.

New work is confined to the astrm sources/headers, their manifest/object/symbol
registration, focused checks, documentation, and the generic conditional-move
recognition needed by cache reset. Shared manifest edits preserve existing entries.
Builds use a fresh `/tmp/astrm-checkpoint.*` snapshot; never reuse or clean
Claude's `/tmp/ckroot`. Scratch/evidence is in `build/astrm-work/` (ignored and
removed by a normal clean). This document and `DOCS/progress/ASTRM.json` are the
durable handoff; production implementations and tests contain the completed work.

## Verified checkpoint

- 14/14 real functions are compiled plain C++ and byte-exact in the linked ELF.
- `astrm.cpp`: all 5 real functions complete.
- `gadgetcache.cpp`: all 9 real functions complete, including `Process___dupe2`.
- Every one of the 2,572 bytes in 0x004393d0..0x00439ddc matches retail.
- Two stack-adjust debris entries are preserved with `JUNK_ASM` and excluded
  from real-function counts. No matching instruction bytes are embedded in C.
- Full serial split/forced ELF build and slot/runtime-header audit pass.
- Whole-game strict comparison still reports 726 pre-existing differing bytes;
  comparison against the saved prior checkpoint reports zero loaded differences.
- Prior checkpoint: 55 actual SN EE layout/offset/ABI checks and 21 bitfield vectors passed; layouts are unchanged.
- Prior checkpoint: 22 short-loop regression tests passed, including actual assembler byte fixtures; the compatibility tool is unchanged.
- Gameplay, emulator boot, and ISO packaging were not exercised.

Commands, from `/ProjectRYNO/dl` inside the existing build container:

```sh
python3 TESTS/check_astrm_layouts.py
python3 ../tools/test_sound_loop_compat.py --assemble
python3 TESTS/check_astrm.py ../assets/dl/boot.elf SNAPSHOT/dl/build/boot_elf.elf SNAPSHOT/dl/build/code --report DOCS/progress/ASTRM.json
```

The final verified snapshot is `/tmp/astrm-checkpoint.cGUFpu` (2026-12-12).
The last snapshot path is in `build/astrm-work/checkpoint-root.txt`; logs are
`split.log`, `elf.log`, `slot-audit.log`, `strict.log`, `baseline-compare.log`.
`baseline.elf` and `rebuilt.elf` retain the compared artifacts. The local
`checkpoint.sh` creates a new snapshot and stops at the first failed stage.
It uses the established snapshot-only `DnsCache.h` case alias and the unrelated
Medius `D_168BAC = 0x168bac` linker alias, as the previous checkpoint did.

## Evidence and matching details

Retail split assembly is authoritative. Prototype `game_dl/astrm/ee/src/`,
`dltypes.txt` and `dlfuncs.txt` establish names and complete layouts, checked
against retail accesses and the SN compiler. The new owner headers follow
Troy's tabs, lowercase tags, `_t`/`_e` typedefs and PS2 offset conventions.
`gadgetWadEntry_t.sram` reuses the existing `datablock` from `iopload.h`.

- `astrmFreeCallback`: clear only bit 0 at offset 0x08 of a 0x1c record.
- `astrmCompleteProc_GetSpu2CoreStatus`: callback data is 64-bit; retail narrows
  and sign-extends the 32-bit pointer before storing the status word.
- `StopAll`: initialize timeout after `snd_FlushSoundCommands`; use indexed
  cleanup of 16 callbacks. Pointer cleanup loops introduce a saved register.
- Cache initialization: initialize `wad_start` immediately after `Fs::GetBuffer`
  and reuse it for the IOP request and cache-invalidation endpoint.
- Cache `IsLoaded`: retain early returns and operand ordering; it returns true
  when uninitialized or when the class is absent from the 48-entry WAD list.
- Cache reset needs generic `movn`/`movz` single-instruction recognition in the
  game-mode short-loop profile. All three operands must be valid GPRs. This
  leaves sound mode unchanged and uses no function names or retail input.
- Per-function `game_test.py` masks relocations. `relchk.py` does not account
  for encoded addends in some symbol comparisons (e.g. manager.core_status,
  Sound.channels). The full linked module comparison proves those addresses.

Verified data addresses: g_astrmmgr 0x00206dc0; g_s_astrm_callbacks 0x002298a0;
g_s_gc_mgr 0x0020b9c0; g_s_gc_wad 0x0020ba10. Moby class storage already has
`MobyClassPtrs = 0x00242c00`; reuse it through the established asm alias rather
than add a duplicate MobyClasses symbol (splat rejects duplicate addresses).
The sound completion callback is typed from the retail calling convention.
The separate astrmCallback.fn_complete signature remains unknown and is never
called by these retained retail functions; its pointer layout is preserved.

Debris at 0x004393f8 and 0x004394a0 consists only of stack increments/nops, with
no control flow, no split-assembly references, and no aligned absolute pointer
occurrences in boot.elf. D21 classification preserves both original slots and
all padding; exported labels retain their existing spelling.

Ghidra initially was not running. After Troy opened it, the bridge discovered
PID 18840 but failed schema connection with `socket.AF_UNIX` unavailable. No
Ghidra database edits were made; retail assembly/ELF evidence remained usable.

## Final function recovery

`Process___dupe2` at 0x00439b28 now compiles to its exact 0x1fc-byte body
within the original 0x200-byte slot. All nine production gadgetcache functions
pass `game_test.py`; all 16 Process relocations pass `relchk.py`.
An independent agent reviewed retail control flow and the production ABI.

The slot scan uses a local boolean `occupied` and a cached `slot_state` for
the old-slot predicate. This avoids hoisting an extra slot-array base and
changing register lifetimes. The request loop uses a nonconst signed 64-bit
`no_request = -1`, declared immediately after initializing `r`. Comparing the
signed request against that sentinel preserves the signed halfword load and
keeps the comparison constant separate from the halfword-store constant.
Making it const, moving its declaration, or narrowing the predicate changes
SN compiler output. Keep these declaration and expression choices when editing.
No compiler flags, inline assembly, padding tricks, or slot sizes were changed.

The successful scratch candidate is `process_flow_sentinel_afterr.cpp` under
`build/astrm-work/`; production `gadgetcache.cpp` now contains the implementation.
Earlier loop/RTL and register-allocation probes are scratch evidence only.
All real functions in the assigned ASTRM folder have been recovered. The two
classified debris regions remain preserved; gameplay is still untested.
