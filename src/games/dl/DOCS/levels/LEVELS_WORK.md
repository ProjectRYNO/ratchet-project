# Deadlocked level overlay work

December 31, 2026. The work board for level code images. How the images, tools
and commands work is in [README.md](README.md).

Add your claim here before starting, and leave other agents' lines intact. Shared
source under `code/game/` belongs to the game root and guber boards
([GAME_ROOT_WORK.md](../libraries/GAME_ROOT_WORK.md) and
[GUBER_WORK.md](../libraries/GUBER_WORK.md)). Changing it changes the boot ELF too,
so claim it there, not here.

## Active claims

| Agent | Branch | Claim |
| --- | --- | --- |
| Claude | `master` | Level pipeline tools (`level_names.py`, `level_config.py`, `level_asm.py`, `level_proto_names.py`, `level_link.py`, `level_sources.py`, `include_asm_inventory.py`), `config/levels/`, `compare_elf.py --allow` and the Makefile level targets. Ask before changing these; report a tool problem here instead. Tasks 1, 2, 3 and 5 are finished; image 00 (task 4) is not claimed. |

Decompiling is open to everyone. Every image's level sources
(`code/game/levels/<image>/`) and the shared sources (`code/game/levels/shared/`,
image `shared` below) are free to claim per piece in the table below. Claim a piece
before writing C in it. Adding names to `names.txt` (`tools/level_names.py record`)
is fine without a claim.

| Agent | Image | Pieces (level sources) | Notes |
| --- | --- | --- | --- |
| Claude | `mp` | Every `mp` piece except `game/guber/*`: the 675 INCLUDE_ASM lines in `code/game/levels/mp/` (December 31; 646 before the strict check) | New types go in `code/game/levels/include/` (named for the owning module) until boot game root and `game/update` are done; then they merge into the `code/game/` headers. `code/game/` headers are read only. Guber pieces wait for Codex. The shared sources come next. |

## Status

Every image splits, assembles and links back to the retail overlay. `level-check`
reports 0 differing loaded bytes and a matching entry point.

| Image | Level IDs | Function names | Data names | `.text` pieces | Boot files placed | Unchanged from boot | Boot objects linked | `level-check` |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| `mp` | 41 42 44 45 46 47 48 50 51 53 54 61 62 64 65 66 67 68 70 71 73 74 | 4138 | 764 | 269 | 230 | 143 | 118 | pass |
| `00` | 0 | 4122 | 786 | 283 | 237 | 158 | 131 | pass |
| `01` | 1 21 | 3894 | 774 | 262 | 224 | 137 | 115 | pass |
| `02` | 2 22 | 3887 | 777 | 264 | 226 | 141 | 117 | pass |
| `04` | 4 24 | 3888 | 777 | 264 | 226 | 141 | 117 | pass |
| `05` | 5 25 | 3874 | 777 | 265 | 226 | 141 | 118 | pass |
| `06` | 6 26 | 3871 | 776 | 263 | 226 | 141 | 117 | pass |
| `07` | 7 27 | 3889 | 776 | 265 | 227 | 142 | 118 | pass |
| `08` | 8 28 | 3886 | 775 | 264 | 226 | 141 | 117 | pass |
| `10` | 10 30 | 3888 | 777 | 264 | 227 | 141 | 117 | pass |
| `11` | 11 31 | 3890 | 777 | 265 | 227 | 141 | 117 | pass |
| `13` | 13 33 | 3865 | 773 | 260 | 224 | 140 | 116 | pass |
| `14` | 14 34 | 3889 | 778 | 264 | 226 | 141 | 117 | pass |
| `15` | 15 35 | 3886 | 775 | 263 | 227 | 140 | 117 | pass |

Names counts include names carried from boot, calls, function pointers and
`names.txt`. Boot objects linked is the number of files in the image's
`reuse.txt`; every image passes `level-check` with them. Pieces are `.text` pieces in `overlay.yaml`. Unchanged files have the
same masked words as the boot file.

## Notes

Codex, boot update audit against ab264ba (mp). Seven SAME_AS_BOOT names are false positives for exact borrowing in my current build. The matcher masks non-relocated offsets. The linker correctly keeps the image assembly in same_fallback.txt. Check these before counting them as shared or changing the matching threshold. M8299_IsAttached at mp 0x3e3528 loads +0x224 instead of boot +0x70. M4249_FX_InitLightning at 0x43d0f8 adds 0x60 instead of 0x170. M8263_InitLightningRing, M8263_UpdateLightningRing, M8263_DrawLightningRing, M8263_Stage1_A_RegFX and M8263_DrawShrinkingRings also have different offsets, e.g. +0x40 vs +0x6c. All seven boot functions are exact. No level source, routing or tool changes by Codex.

Claude, December 31: fixed by the strict test in cf5ddcf. Each of the seven has two `mp` copies. The flagged ones are now image code (`func_003E3528` INCLUDE_ASM; `func_0043D0F8`, `func_00420E38`, `func_00420F20`, `func_00420F78`, `func_004210B0` and `func_00421DC0` SHARED). The other copy of each stays `SAME_AS_BOOT` and is boot's code word for word.

- `startLevel` is the level entry point (0x11e8 bytes, in `game/bmain`). The
  same function is the entry point of all 14 images, so it is named in all of
  them. It was first recorded as `startLevel_mp` and renamed at the user's
  request.
- `names.txt` has 773 entries. 629 date from December 29: `startLevel`, 587
  from the prototype's function order and 41 from the moby class tables. On
  December 30, 144 `mp` names were added (12 camera, 132 guber); see task 3.
  Of the first 629, 488 were found in `mp`, 100
  in `01`, 33 in `00`, 5 in `02` and one each in `05` and `07`. Each is applied
  to every image holding exactly one copy of that code. Where an image holds
  several copies, only the copy at its `at=` address is named.
- The name counts above are from the December 30 `level-check` run of all 14
  images. Names rename labels only: all 14 `overlay.yaml` files are unchanged
  with them.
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
     a notice for each. Fixed December 30: the real variables are now named in
     boot's symbols, and no notices remain.
   - **Layout (1 file).** `game/chunk` holds `game/chunkPivot`'s functions in its
     range. `game/transitionmulti`, the last `.text` piece, differs from retail in
     827 words in `mp`.
   - **Other images.** All 13 single-player images have a `reuse.txt` (115 to 131
     files each) and pass `level-check`. They are refused for the same reasons as
     `mp`. `00` also refuses `FXRegistry`, `move` and `stats`, which differ from
     retail. It also refuses `update/moby9747`, which needed two values for
     `D_0022597F` in one object because `BFG_TargetList` had no boot name. It
     is now named; adding `moby9747` back to `00`'s `reuse.txt` still needs a
     test. The offset-base notices (`menuhelplog`, `menuskills`, `moby9454`,
     `moby167`, `moby3709`, `moby8244`) were fixed by naming the boot `.bss`
     variables they reached: static guards and the M9454, M3303, M167, M8244,
     M3137, M3709, M9747 and M9923 arrays.
   - **cmecpu in 02 (fixed).** `game/cmecpu` defines the boot placeholder label
     `func_00440F88`, and `02`'s own split has a label of that name at image
     address 0x440f88. `level_link.py` now renames defined placeholders per
     object too, and `cmecpu` links in all 14 images.
2. **Data names (done December 30).** Every data name was checked against the
   bytes. Four were wrong in each image and are no longer placed:
   `GIFtag_FontSprite` and `kFpsCameraExtRadius` everywhere, `in_boot_state` in
   `mp`, `kCam0SphericalInterpTime` in `00`, and `M3137_SootTex` and
   `TBL_EnemySkinDefTable` in the single-player images. `level_names.py` now
   checks section and bytes before placing a name (README, "Names"). Left over:
   - `follow_addresses()` treats every access through `$28` as `$gp`. Boot
     placeholders cover the false targets found so far, but the tool should skip
     them itself.
   - Many `Get...State` guards are still reached as `<Screen> + 0xc..0x18`
     (`BotHud_CommonData`, `GuiMenu_CommonData`, `HudAmmo_Panel`,
     `MenuControls_Screen` and more). Naming them in boot would place them.
   - `bmain.cpp`, `freeze.cpp`, `vendor.cpp` and `water.h` define variables under
     placeholder names (`D_21E1F0`, `D_21ED10`, `D_3DB1C0`, `D_3DB380` and
     others). Real names need a source rename on the game root board.
3. **Multiplayer names.** 144 names added on December 30, all limited to `mp`.
   - The multiplayer guber files are inside the `mp` guber pieces, not in
     `unknown/` pieces. RemoteHero is in the `GuberEvent` piece; TeamMaster,
     GuberMobyMaster, shots and PadStream are in the `GuberMoby` piece.
   - They were found through the C++ class vtables in `.data`, which the
     boot-named `INIT_MPOBJECT_MEMORY` and `INIT_MPMASTER_MEMORY` functions load,
     then by prototype order checked on the code. Named: RemoteHero, LocalHero,
     TeamMaster, GuberMobyMaster, Powerup, Base, Team, VehicleBase, shots,
     Master, Guber, GuberFunc, GuberEvent, GuberMoby, GameController, Gadget,
     PadStream, Targeting and the message handlers.
   - Camera types 0, 4 and 5 are named from `lvl.camvtbl`, whose entries are
     (type, Activate, Init, Update, Exit). Types 7, 0x13, 0x1d and 0x20 were
     named on December 31 (below); 10 of the 11 `lvl.sndvtbl` entries are still
     unnamed.
   - `rc2HudMoby.cpp` is not in `mp`.
   - The large unnamed spans (0x451378..0x49a000 and others) hold update code
     for about 70 moby classes that the prototype does not have.
   - The splitter merges a function into the one before it when retail left a
     dead fragment in between. Known cases: `IsMyLookCamDisabled__10RemoteHero`
     at 0x614c40, `ReNewMe__9LocalHero` at 0x60e210,
     `UpdatePadInputStream__9PadStream...` at 0x61e1e8, and `lvl.sndvtbl`
     entry 2 at 0x4a54c0.
   - December 31: all four are fixed by names alone. A recorded name gives
     splat a function start, so the dead fragment becomes its own small
     `func_` and no tool change is needed. 22 names added:
     `IsMyLookCamDisabled__10RemoteHero` (RemoteHero vtable slot 20),
     `ReNewMe__9LocalHero` (LocalHero vtable slot 10),
     `UpdatePadInputStream__9PadStreamP3PADPUciP9PadStream` (prototype order),
     the placeholder `sndvtbl_Update_2` (`lvl.sndvtbl` type 2), and the camera
     functions for types 0 and 5 (Activate) and 7, 0x13, 0x20, 0x1d (all four
     slots). Types are written in decimal (`InitCamera_19`), as in the
     prototype's `GetCamera29Pitch`. Except for 8-byte stubs, the names are not
     limited to `mp`. In every image that has them they land on that image's
     own `lvl.camvtbl`, `lvl.sndvtbl` or LocalHero vtable entry, or between the
     same PadStream neighbours. All 14 images pass `level-check`. The other
     `lvl.sndvtbl` entries are not named: neither boot nor the prototype has a
     pattern for them. The table is read by mp 0x58fc80, the prototype's
     `sound_SetupAmbientFunctions`, which copies the function into the
     SoundInstance's `pUpdate`.
   - `mp` 0x611458 and 0x62a410 are byte-identical to boot's `EventExists` and
     `GB_SetGunpointMobyIfTarget`, but `level-names` does not carry those names
     over. Not yet explained.
4. **Image 00.** About 815 KB of code in no other image.
5. **Level sources (December 31).** `mp` now builds its 126 pieces that are not
   unchanged from boot from `code/game/levels/mp/<piece>.cpp`, one line per function
   (5,145 functions). 2,601 are `SAME_AS_BOOT` lines, found by the same test as the
   inventory. The link fills them in: 1,610 from boot's compiled code (26 of them
   non-exact boot C that meets D29, listed in `nonmatching.txt`) and 991 from the
   split's assembly (`build/levels/mp/same_fallback.txt`; 729 are INCLUDE_ASM in
   boot, 247 are boot C below the D29 bar). The other 2,544
   are INCLUDE_ASM, `mp`'s own work. `level-check` passes with 0 differing bytes. Tested with C: an exact function links like
   INCLUDE_ASM, and a non-exact one is linked in its slot and listed in
   `build/levels/mp/nonmatching.txt`. How it works and its limits are in the README,
   "Level sources". The inventory of what is left to decompile, boot and `mp`, is
   [INCLUDE_ASM_INVENTORY.md](INCLUDE_ASM_INVENTORY.md). Next:
   - Decompile `mp`'s own functions (the INCLUDE_ASM lines), piece by piece. Claim
     pieces in the table above. `SAME_AS_BOOT` functions are decompiled in boot's
     source; the level picks them up at the next build.
   - Done December 31: every image has level sources, and code two or more images
     share is in `code/game/levels/shared/` (task 6).
   - Add `game/update/moby9747` to `00`'s `reuse.txt` and check it. It was refused
     because `BFG_TargetList` had no name; that name is now in boot's symbols.
6. **All images and shared code (December 31).** All 14 images build their
   non-boot pieces from level sources (1,727 wrappers). 3,908 functions that two or
   more images have are in 134 shared sources, decompiled once (README, "Decompiling a shared
   function"). Left to decompile in level code: 7,291 image-only INCLUDE_ASM
   functions and the 3,908 shared ones (after the strict check; see the log).
   Per-image counts are in the README, "Level sources". Every image passes
   `level-check`.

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
- December 30: the other 13 images link 115-131 boot objects each and pass
  `level-check`.
- December 30: multiplayer names (task 3), data name check (task 2) and boot
  `.bss` names for the offset-base notices. Boot `check_main_elf` passes with
  64,850 changed bytes, unchanged. All 14 images pass `level-check`.
- December 31: `claude/levels-mp` merged into master with Codex's game root
  commit. `game/effects` is compiled C at 345/350 words, so `00` no longer reuses
  its object. Level sources added (task 5): `mp` builds 126 pieces from
  `code/game/levels/mp/` and passes `level-check`. The SN game recipe is now
  `GAME_SN_RECIPE`, shared by boot and level sources; boot `check_main_elf`
  passes with 65,058 changed bytes, the same as before the change.
- December 31: `SAME_AS_BOOT(name, boot_name)` lines in level sources
  (`code/include/level_source.h`). `level_link.py` links boot's compiled section
  for each one, taken out of the boot object by its own ELF writer (`extract`),
  or else the split's assembly. Non-exact boot C that meets D29 (at least 98%,
  exact up to 0x100 bytes) is linked too and allowed like level C; boot's
  unfinished C below the bar stays on assembly. `mp`: 1,610 from boot's code
  (26 non-exact), 991 from assembly, 0 differing bytes outside the allowed slots.
- December 31: 105 prototype-order names removed from `names.txt` (90 first seen
  in `mp`, 6 in `00`, 8 in `01`, 1 in `07`). Each sat on debris with no jump or
  branch, the leftover of a prototype function that retail dropped, so it now has
  a `func_` name again. `level_proto_names.py` no longer names such entries. The
  `mp` wrappers were updated (66 lines). All 14 images pass `level-check`.
- December 31: level sources for every image, and shared level code (task 6).
  `make level-sources` is now global (`level_sources.py init`, after every image's
  `level-split`): 1,601 new image wrappers, 126 `mp` ones updated (1,727 in all), and 132 shared
  sources in `code/game/levels/shared/` with 3,187 functions, which images list as
  `SHARED(name, shared_name)`. `level_link.py` links the shared compiled section
  like boot's, and stops on shared C outside `GAME_SECTION`. `00`'s DNAS piece
  needed two tool fixes: words ee-as rejects with an internal error (`ldc1`) are
  kept as bytes, and assembly rounds no longer count toward the 8-round limit. Its
  function at 0x570a5c, which splat named after a branch label (`.L00570A5C`), is
  `func_00570A5C`. All 14 images pass `level-check` with 0 notices and 0 out of
  date; `00` links 1,721 functions from boot's code. A test function in a shared
  source was linked from it in `mp` and `01`, then removed.
- December 31: strict SAME_AS_BOOT and SHARED test (`level_sources.py`), after
  Codex found seven false `SAME_AS_BOOT` lines in `mp` (`M8299_IsAttached` +0x224
  against boot's +0x70, `M4249_FX_InitLightning`, and five `M8263_*` functions).
  Masked words hid structure offsets. Now every word that cannot hold an address
  must be equal (README, "Same as boot"). The shared grouping uses the same test
  and splits a masked group into sets of equal copies, so copies the old grouping
  left as image code are now shared. 600 wrappers updated and 2 shared sources
  added: 7,291 image-only and 3,908 shared functions are left (were 10,466 and
  3,187). `mp`: 2,566 `SAME_AS_BOOT` (1,675 from boot's code, 26 non-exact), 1,864
  `SHARED`, 715 INCLUDE_ASM. All 14 images pass `level-check` with 0 differing
  bytes outside the allowed slots, the retail entry point and 0 out of date.
- December 31: first `mp` level C. `game/update/moby3137` (11 functions) and
  `game/update/moby9532` (68 functions) are byte-exact C, with their types in
  `code/game/levels/include/update/moby3137.h` and `moby9532.h`. Types for
  `moby3709_003d46a0` and `moby8244` are in `moby3709.h` and `moby8244.h`; those
  pieces have no C yet. `mp` passes `level-check` on 65b0408 (Codex's game/update
  C included) with 0 differing bytes in both loads and the retail entry point;
  none of the 79 functions is in `nonmatching.txt`.
