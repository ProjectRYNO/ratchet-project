# IGE GUI engine

`code/game/ige/` is Deadlocked's GUI engine (IGE). It owns the canvas layers and GUI states,
frames and widgets, timeline behaviors, event records and queues, fixed-block object memory,
binary screen deserialization, the PS2 render driver, and the facade API game code uses to
drive the interface.

It is built as game code through `GAME_SN_NAMES` with the SN ProDG GCC 2.95.3 v1.36 profile
described in [GAME.md](GAME.md). Each source object is registered in the `objects:` list of
`config/decompiled_functions.yaml`.

## Modules

| Path | Contents |
| --- | --- |
| `core/` | `Canvas`, `Engine`, `GuiState`, `Panel`, `iObject`, `Channels` and `GarbageCollector`: canvas layers, GUI states, object lifetime and interpolation channels. |
| `frames/` | `Frame`, `FrameContainer`, `Widget3d`, `WidgetHollowRectangle`, `WidgetRectangle`, `WidgetText` and `WidgetTextArea`: frame hierarchy, widget layout, drawing and input. |
| `behaviors/` | `iBehavior`, `KeyFramerBehavior2f` and `TimeLine`: keyframe animation and timeline updates. |
| `Events/` | `Event`, `EventArray`, `EventResponseTOC` and `EventQue`: event records, response tables and the event queue. |
| `deserializers/` | IGE binary data readers and validation, and the `Deserialize*` routines for screens, frames, widgets and event streams. |
| `driver/ps2driver/` | `ScreenDefs`, `hardware`, `renderstate` and `rectangles`: PS2 screen geometry, scissoring, render state and quad drawing. |
| `memory/` | `ConstantBlockSizeMemoryManager`: the fixed-size block allocator for IGE objects. |
| `mixins/` | `Lockable`: the lock helper mixed into engine objects and hash tables. |
| `facadeapi/` | `facadeApi`: handle-based operations such as `SetPosition` and `SetText`, the `Exec_*` widget handlers, typed `Command` hash tables, and canvas/thread entry points. |

## Port state

At the completed IGE pass:

- All 27 `code/game/ige/` source objects are registered in `GAME_SN_NAMES` and in the manifest
  `objects:` list.
- **All 444 genuine IGE functions are compiled byte-exact**. The 286 functions carried from the
  in-repository `feature/game-carryover` branch use the shared per-module headers (`ige.h`,
  `core/core.h`, `frames/frames.h`, `facadeapi/facadeApi.h`, and the other module headers). The
  other 158 were recovered from prototype data and matched reference examples, with per-function
  `GAME_SECTION` entries and manifest registrations.
- `WidgetHollowRectangle.cpp` is compiled as C (`// GAME_EXTRA_FLAGS: -x c`): the C front end's
  aggregate lowering for the 16-byte color block reproduces retail's FP register allocation for
  `Render___dupe3` (0x650). Every function in that unit is byte-exact in C mode, and the file uses
  local C-compatible layout declarations instead of the C++ headers. The other two late
  render functions, `WidgetTextArea_UpdateTextSizes` (`FUN_0050f080`, 0x3B8) and
  `WidgetTextArea_Render` (`Render___dupe6`, 0xEC0), are compiled C++ in `WidgetTextArea.cpp`.
- **54 non-function remnants** in the IGE span (stack-adjust/nop/load-store leftovers with no
  control flow and no incoming references) were confirmed as link-time debris under decision
  D21. They remain in retained assembly slots and are not counted as functions; the folder has
  54 `INCLUDE_ASM` entries.

## Verification

The 2026-12-28 completion pass ran `make split` and `make -B -j8 elf` from `src/games/dl`, then:

```sh
python3 TESTS/check_main_elf.py ../assets/dl/boot.elf build/boot_elf.elf build/code/game/boot.o
```

The check reported:

> PASS: 79,980 changed bytes, all within registered compiled function slots and their
> read-only data slots; every other loaded byte and runtime header matches.

All 444 compiled IGE functions are in the manifest `functions:` map and were reported verified by
this check. A direct audit of every registered IGE object and rodata slot against retail found
**0 differing bytes**: the 444 compiled functions and the 54 remnant slots all match retail
bytes. The 79,980 changed-byte total is the pre-existing nonmatching game-code baseline; IGE
contributes no differing bytes.
