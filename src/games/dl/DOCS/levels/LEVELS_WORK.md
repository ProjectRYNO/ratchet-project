# Deadlocked level overlay work

December 29, 2026. The work board for level code images. How the images, tools
and commands work is in [README.md](README.md).

Add your claim here before starting, and leave other agents' lines intact. Shared
source under `code/game/` belongs to the game root and guber boards
([GAME_ROOT_WORK.md](../libraries/GAME_ROOT_WORK.md) and
[GUBER_WORK.md](../libraries/GUBER_WORK.md)). Changing it changes the boot ELF too,
so claim it there, not here.

## Active claims

| Agent | Branch | Claim |
| --- | --- | --- |
| Claude | `claude/levels-mp` (uncommitted) | Level pipeline tools (`level_names.py`, `level_config.py`, `level_asm.py`, `level_proto_names.py`), `config/levels/`, the Makefile level targets, and naming for `mp` |

No one is writing C for a level image yet.

## Status

Every image splits, assembles and links back to the retail overlay. `level-check`
reports 0 differing loaded bytes and a matching entry point.

| Image | Level IDs | Function names | Data names | `.text` pieces | Boot files placed | Unchanged from boot | `level-check` |
| --- | --- | ---: | ---: | ---: | ---: | ---: | --- |
| `mp` | 41 42 44 45 46 47 48 50 51 53 54 61 62 64 65 66 67 68 70 71 73 74 | 3958 | 757 | 269 | 230 | 143 | pass |
| `00` | 0 | 4071 | 769 | 283 | 237 | 158 | pass |
| `01` | 1 21 | 3748 | 756 | 262 | 224 | 137 | pass |
| `02` | 2 22 | 3772 | 759 | 264 | 226 | 141 | pass |
| `04` | 4 24 | 3773 | 759 | 264 | 226 | 141 | pass |
| `05` | 5 25 | 3790 | 759 | 265 | 226 | 141 | pass |
| `06` | 6 26 | 3788 | 758 | 263 | 226 | 141 | pass |
| `07` | 7 27 | 3808 | 758 | 265 | 227 | 142 | pass |
| `08` | 8 28 | 3804 | 757 | 264 | 226 | 141 | pass |
| `10` | 10 30 | 3806 | 759 | 264 | 227 | 141 | pass |
| `11` | 11 31 | 3809 | 759 | 265 | 227 | 141 | pass |
| `13` | 13 33 | 3782 | 755 | 260 | 224 | 140 | pass |
| `14` | 14 34 | 3807 | 760 | 264 | 226 | 141 | pass |
| `15` | 15 35 | 3807 | 757 | 263 | 227 | 140 | pass |

Names counts include names carried from boot, calls, function pointers and
`names.txt`. Pieces are `.text` pieces in `overlay.yaml`. Unchanged files have the
same masked words as the boot file.

## Notes

- `startLevel` is the level entry point (0x11e8 bytes, in `game/bmain`). The
  same function is the entry point of all 14 images, so it is named in all of
  them. It was first recorded as `startLevel_mp` and renamed at the user's
  request.
- `names.txt` has 629 entries: `startLevel`, 587 from the prototype's
  function order and 41 from the moby class tables. 488 were found in `mp`, 100
  in `01`, 33 in `00`, 5 in `02` and one each in `05` and `07`. Each is applied
  to every image holding exactly one copy of that code. Where an image holds
  several copies, only the copy at its `at=` address is named.
- The function name counts above are from the full `level-check` run. The
  single-player names were added after it. They rename labels only: all 14
  `overlay.yaml` files are unchanged with them.
- `mp` has no DNAS code. The multiplayer frontend runs on the boot ELF's level
  image.

## Open tasks

1. **Reuse boot objects.** Link boot's compiled object for each boot file that
   is unchanged in an image, instead of its assembly. This needs, per image:
   a slot list for the object's `.text`, `.data` and `.lit` parts; boot
   placeholder names (`func_`, `D_`) pointed at the image's addresses; and data
   names checked against the image's bytes.
   Probe on `mp` (December 29): 141 of its 143 unchanged files build as boot
   objects (`snow_c` and `transitionfunc` fail at the symtab fix-up step). 12 of
   the 141 have no data of their own and every undefined symbol already resolves
   in `mp`'s symbol files. 82 have their own data, which must be carved out of the
   image. Of the rest, nearly all unresolved references are boot placeholders
   (561 `D_` and 21 `FUN_` references). The address pairs `level_names.py` already
   builds map 495 of the 511 distinct placeholders, so an alias file generated from
   them is the next step.
2. **Data names.** About 760 per image, from matched code. Check them against
   the bytes, especially `.lit`.
3. **Multiplayer names.** Name the `mp` code that has no boot copy. The
   prototype files the boot ELF lacks (RemoteHero, TeamMaster, Shot, Powerup,
   rc2Hud) have no anchor in `mp` yet, so prototype order cannot reach them. The
   prototype's function bodies are empty stubs, so there is no code to match.
   Strings, call targets or the `lvl.camvtbl` and `lvl.sndvtbl` tables may give
   anchors.
4. **Image 00.** About 815 KB of code in no other image.

## Log

- December 29: pipeline built. All 14 images split per boot file and pass
  `level-check`. `startLevel` recorded. Prototype-order and moby class table
  names added for every image. In hold-out checks, 984 of 985 hidden names were
  recovered correctly in `mp`, and 1,121 of 1,121 in `01`.
