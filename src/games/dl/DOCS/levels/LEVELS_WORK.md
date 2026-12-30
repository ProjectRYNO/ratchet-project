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
| Claude | `claude/levels-mp` | Level pipeline tools (`level_names.py`, `level_config.py`, `level_asm.py`, `level_proto_names.py`, `level_link.py`), `config/levels/`, the Makefile level targets, naming, and boot object reuse (task 1) |

No one is writing level-only C yet. `mp` links 118 boot objects; see task 1.

## Status

Every image splits, assembles and links back to the retail overlay. `level-check`
reports 0 differing loaded bytes and a matching entry point.

| Image | Level IDs | Function names | Data names | `.text` pieces | Boot files placed | Unchanged from boot | Boot objects linked | `level-check` |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| `mp` | 41 42 44 45 46 47 48 50 51 53 54 61 62 64 65 66 67 68 70 71 73 74 | 3958 | 757 | 269 | 230 | 143 | 118 | pass |
| `00` | 0 | 4071 | 769 | 283 | 237 | 158 | 131 | pass |
| `01` | 1 21 | 3748 | 756 | 262 | 224 | 137 | 115 | pass |
| `02` | 2 22 | 3772 | 759 | 264 | 226 | 141 | 117 | pass |
| `04` | 4 24 | 3773 | 759 | 264 | 226 | 141 | 117 | pass |
| `05` | 5 25 | 3790 | 759 | 265 | 226 | 141 | 118 | pass |
| `06` | 6 26 | 3788 | 758 | 263 | 226 | 141 | 117 | pass |
| `07` | 7 27 | 3808 | 758 | 265 | 227 | 142 | 118 | pass |
| `08` | 8 28 | 3804 | 757 | 264 | 226 | 141 | 117 | pass |
| `10` | 10 30 | 3806 | 759 | 264 | 227 | 141 | 117 | pass |
| `11` | 11 31 | 3809 | 759 | 265 | 227 | 141 | 117 | pass |
| `13` | 13 33 | 3782 | 755 | 260 | 224 | 140 | 116 | pass |
| `14` | 14 34 | 3807 | 760 | 264 | 226 | 141 | 117 | pass |
| `15` | 15 35 | 3807 | 757 | 263 | 227 | 140 | 117 | pass |

Names counts include names carried from boot, calls, function pointers and
`names.txt`. Boot objects linked is the number of files in the image's
`reuse.txt`; every image passes `level-check` with them. Pieces are `.text` pieces in `overlay.yaml`. Unchanged files have the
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
   is unchanged in an image, instead of its assembly (README, "Reusing boot
   objects"). `mp` links 118 of its 143 unchanged files this way, 12 jump tables
   included, and passes `level-check`. 2 do not build (`snow_c`,
   `transitionfunc`), and `level_link.py` refuses 23. The reasons and next steps:
   - **Not byte-exact (21 files).** 13 are compiled code that differs from
     retail by the same number of words in boot and in `mp`, so they are boot's
     98%-rule functions: `draw2d`, `fonts`, `guber/HeroBehavior`, `menu`,
     `navsyslocal`, `path`, `quad`, `shadow`, `skyfunc`, `stats`, `tfragfunc`,
     `update_core`, `water`. They reach a level image once they match in boot. The
     other 8 differ only in unrelocated address literals, i.e. boot addresses or
     `$gp` offsets hard-coded in the source: `hud/hudammo`, `hud/hudbosshealth`,
     `hud/hudcomplete`, `menu/menuload`, `shadowproc`, `shrubproc`, `skyproc`,
     `tieproc`. For example, `game/shadowproc` has `lw $t8, -17723($gp)`. Writing
     these as symbol references in the source would let them move. These are game
     root files, so claim them on that board (guber files on the guber board).
   - **Offsets from named variables.** `menuskills` and `menuhelplog` reach other
     variables as offsets from `MenuSkills_Screen`, and moby9454 does the same from
     `LocalHostId`. They link with per-object values, and `level_link.py` prints
     a notice for each. Naming the real variables in boot's symbols, then
     re-splitting boot, would remove the notices. That is a boot change, so claim
     it on the game root board.
   - **Layout (1 file).** `game/chunk` holds `game/chunkPivot`'s functions in its
     range. `game/transitionmulti`, the last `.text` piece, differs from retail in
     827 words in `mp`.
   - **Other images.** All 13 single-player images have a `reuse.txt` (115 to 131
     files each) and pass `level-check`. They are refused for the same reasons as
     `mp`. `00` also refuses `FXRegistry`, `move` and `stats`, which differ from
     retail. It also refuses `update/moby9747`, which needs two values for
     `D_0022597F` in one object. Offset-base notices: `menuhelplog` and
     `menuskills` (`MenuSkills_Screen`) and `moby9454` (`LocalHostId`) in every
     image, `moby167` (`LocalHostId`) in the single-player images except `00`,
     and `moby3709` (`M3137_NumDying`) and `moby8244` (`LocalHostId`) in `00`.
   - **cmecpu in 02 (fixed).** `game/cmecpu` defines the boot placeholder label
     `func_00440F88`, and `02`'s own split has a label of that name at image
     address 0x440f88. `level_link.py` now renames defined placeholders per
     object too, and `cmecpu` links in all 14 images.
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
- December 29: boot object reuse. `level_link.py` and the Makefile link the
  boot objects listed in `reuse.txt`. `mp` links 11 and passes `level-check`.
- December 30: `level_link.py` places per-function sections, reads symbol
  values back from the retail relocations, renames boot placeholders per object
  and checks every word. This replaces the placeholder alias file. Jump tables are
  checked against the retail data and placed `NOLOAD`. Offset-base references
  get per-object values. `mp` links 118 boot objects and passes `level-check`.
