# OpenRAC rac4-decomp as a reference

OpenRAC's `rac4-decomp` is a separate, MIT-licensed decompilation of Deadlocked. It uses the
same NTSC-U disc as ProjectRYNO (SCUS-97465). It has matched C for most of the main image.
It is reference evidence (INSTRUCTIONS.md invariant 7, DECISIONS.md D30), not a copy of the
retail executable. Retail bytes still decide.

* Repository: `https://github.com/OpenRAC/rac4-decomp`. The map below was made from commit
  `edeadfc0501c3dcebb85f47b45071e6ea7ea41cd`.
* The checkout is a local input that a clone may not have. A previous local location was
  `D:/PS2/OpenRAC-src/rac4-decomp`, with shared agent notes at `D:/PS2/OpenRAC-src/AGENT_NOTES.md`.
  Ask the user where it is if it is missing.
* Use it read-only: read and grep its files. Do not run its scripts, builds or tests, and do
  not install its environment.

## The function map

[OPENRAC_FUNCTION_MAP.tsv](OPENRAC_FUNCTION_MAP.tsv) pairs ProjectRYNO functions with
OpenRAC's, one row per function. It has 3,867 pairs, all in the game `.text` section.

| Column | Meaning |
| --- | --- |
| `ryno_name` | Our function name (the `nonmatching` name in its `.s`). |
| `address`, `size` | Retail start address and size in bytes. These are the same in both projects. |
| `section` | Retail section (`.text` for every row). |
| `verified_by` | `bytes` (3,116 rows) or `address` (751 rows); see below. |
| `openrac_key` | OpenRAC's address name, `func_<ADDR>`. Their sources and headers call other functions this way. |
| `openrac_name` | OpenRAC's descriptive name, from `config/names.tsv` (their guess, not a retail name). |
| `openrac_source` | The OpenRAC C file that builds to the function. |
| `openrac_status`, `openrac_closeness` | From their `config/us/map.tsv`. `match 100.00` means their C builds to the disc's bytes. |
| `ryno_asm` | Our split assembly for the function. |

### What "verified" means

A row exists only when all of these hold:

1. Exactly one OpenRAC source claims the address.
2. Exactly one ProjectRYNO function starts at it. Identical copies of one function under two
   asm directories count as one.
3. The sizes are equal.
4. The bytes are checked, in one of two ways:
   * **`bytes`:** OpenRAC commits a fingerprint for the function in `config/us/functions.tsv`.
     It is a SHA-1 of the function's words with only address fields masked (their
     `tools/inventory.py` `identity()`). The script recomputes it from the retail words in our
     `code/asm/nonmatchings/*.s`, and the two must be equal. All 3,116 fingerprinted pairs
     agree; none differ.
   * **`address`:** OpenRAC has no fingerprint for this function (their table only covers
     functions that also appear in level programs). The row is in the game `.text` section,
     where every fingerprinted function agrees byte for byte, so the same address and size
     mean the same bytes.

Everything else is in [OPENRAC_FUNCTION_MAP_REJECTED.tsv](OPENRAC_FUNCTION_MAP_REJECTED.tsv),
with the reason. Do not treat those rows as matches:

* `core.text` (1,531) and `net.text` (2,380): the addresses and sizes agree, but OpenRAC
  commits no fingerprints for those sections. Nothing proves their bytes, so they are not
  listed as pairs.
* 592 OpenRAC functions with no ProjectRYNO function starting at their address. The two
  projects cut the code differently there. The reason column names the function of ours
  that contains the address, if there is one.
* 14 with the same start but different sizes.

Our names and theirs differ, sometimes a lot (for example `Level_PostTransitionFX` and
`emitter_exhaust_draw`). The pairing rests on address, size and bytes, not on names. Keep
our retail and prototype names; don't import their descriptive names into our code.

### Regenerating

The map reads OpenRAC's committed tables and our split assembly only. Run it from the Git
root after a new split, or after updating the OpenRAC checkout:

```
py -3 -I src/games/tools/openrac_map.py src/games/dl <OpenRAC checkout> src/games/dl/DOCS/symbols/OPENRAC_FUNCTION_MAP.tsv
```

The header line records the OpenRAC commit and the counts. A row whose fingerprint differs
goes to the rejected file with both fingerprints, which means one of the two inputs has
changed.

## Porting a function from OpenRAC

1. Look up our function in the map. Read `openrac_source` and the headers it includes.
2. Translate the names:
   * Callees and globals are `func_<ADDR>`/`D_<ADDR>` or descriptive aliases. Their
     `include/names/*.h` and `config/names.tsv` map aliases to addresses. Match the
     addresses to our symbols through `config/symbols_*.txt`, or through the `jal` and
     `%hi`/`%lo` names in our `.s`.
   * Types: their `vu0_q` is our `s128`, a struct `{ vu0_q q; }` is our `vec4`, and
     `f32`/`s32`/`u32` are `float`/`int`/`unsigned int`.
   * Use our existing types, headers and externs (D06).
3. Check compiler flags. OpenRAC's default is SN GCC 2.95.3 v1.36,
   `-O2 -G8 -fopt-stack -mno-check-zero-division`, compiled as C; we compile game code as
   C++. A `/* cflags: ... */` line at the top of their file lists extras. Some of these
   matter for us. For example, `-mvu0-use-vf0-vf12` changes VU0 register allocation;
   a module can add it with `// GAME_EXTRA_FLAGS:` only if every function in that module
   stays the same or improves.
4. Their `include/vu0.h` and `include/vu0_fixed.h` contain the inline-asm idioms that
   reproduce retail VU0/MMI code. Port an idiom as a `static inline` function or a
   single-line brace macro. Our `st.sh` slimmer does not accept `({ ... })` statement
   expressions or backslash-continued macros. Follow D20/D25/D28 for how much asm is allowed.
5. Port the logic, then match against retail with the usual tools. OpenRAC's C was matched
   as C on their build, so a direct translation is often exact. Expect differences in
   register choice and scheduling.
6. Integrate under D29. Record the OpenRAC source in your notes or commit, not in code
   comments.
