# Ratchet: Deadlocked

Decompilation of the NTSC-U retail boot ELF (`SCUS_974.65`).
See the [documentation index](DOCS/README.md) for build instructions, library
research, recovered types, and verification records.

## Boot ELF decompilation progress

**December 26, 2026** · **5,085 of 7,874 tracked functions implemented (64.58%)**

Paths are relative to [`code/`](code/). The `game/` row includes boot, engine
and aggregate library files directly in that directory. Each game subdirectory
has its own row. Level overlays are excluded.

| Directory | Implemented | Remaining | Total | Complete | Byte-exact |
| --- | ---: | ---: | ---: | ---: | ---: |
| [`989snd/`](code/989snd/) | 59 | 0 | 59 | 100% | 59 |
| [`game/`](code/game/) (root files only) | 1,402 | 673 | 2,075 | 67.57% | 1,226 |
| [`game/astrm/`](code/game/astrm/) | 14 | 0 | 14 | 100% | 14 |
| [`game/guber/`](code/game/guber/) | 399 | 0 | 399 | 100% | 388 |
| [`game/gui/`](code/game/gui/) | 16 | 0 | 16 | 100% | 16 |
| [`game/ige/`](code/game/ige/) | 0 | 444 | 444 | 0% | 0 |
| [`game/movie/`](code/game/movie/) | 87 | 0 | 87 | 100% | 87 |
| [`game/network/`](code/game/network/) | 264 | 0 | 264 | 100% | 264 |
| [`game/projectgui/`](code/game/projectgui/) | 0 | 1,308 | 1,308 | 0% | 0 |
| [`game/update/`](code/game/update/) | 0 | 218 | 218 | 0% | 0 |
| [`iksemel/`](code/iksemel/) | 40 | 0 | 40 | 100% | 40 |
| [`medius/`](code/medius/) | 1,399 | 0 | 1,399 | 100% | 1,399 |
| [`newlib/libm/`](code/newlib/libm/) | 37 | 0 | 37 | 100% | 37 |
| [`sdk/`](code/sdk/) | 434 | 146 | 580 | 74.83% | 434 |
| [`svo3/`](code/svo3/) | 934 | 0 | 934 | 100% | 934 |
| **Total** | **5,085** | **2,789** | **7,874** | **64.58%** | **4,898** |

### How to read the counts

- **Implemented** counts source-backed functions, including approved inline
  assembly and SDK syscall wrappers. **Remaining** counts functions still
  supplied by `INCLUDE_ASM`. Completion is implemented divided by total.
- **Byte-exact** counts implemented functions whose full linked slots match
  the retail boot ELF. Of the 5,085 implementations, 187 still differ.
  This comparison does not test gameplay or certify the entire executable.
- Headers, reference copies, data, padding and dead-code fragments are excluded.
  The [Medius batch 83 report](DOCS/libraries/MEDIUS.md#medius-batch-83-2026-12-26)
  identifies all 72 remaining Medius assembly entries as padding.

### Evidence and updates

This snapshot uses merged master `e0b205f` with local Guber changes and
eight pending slot corrections. The recount compares source entries with
[manifest slots](config/decompiled_functions.yaml) and linked function symbols.
The manifest's `functions` list alone omits some merged implementations.
The Medius directory has 1,399 linked source slots, 24 more than the 1,375
reported in the batch summary.

Following [decision D21](../../../docs/decompilation/DECISIONS.md), the recount
excludes unnamed fragments with no references in split assembly and no
control-flow instructions. See the [library inventory](DOCS/libraries/BOOT_LIBRARY_INVENTORY.md)
for code in the game aggregates and the [SDK inventory](DOCS/libraries/SDK_BOOT_INVENTORY.md)
for the overlapping SDK breakdown. Do not add those inventories to this table.

Refresh the [main README](../../../README.md#deadlocked-boot-elf-progress)
and this page together when recounting the linked build.
