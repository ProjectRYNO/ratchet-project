# Game VU0 and MMI functions

This page tracks the root `code/game` functions that use VU0 macro-mode or 128-bit MMI instructions,
under decision D20 in [DECISIONS.md](../../../../../docs/decompilation/DECISIONS.md).

> **To revisit later.** The inline asm in the functions listed below stands in for the original
> `mathfunc_inline.h`-style helpers. We can try to replace it with C at a later date, once those helpers
> are reconstructed or an intrinsic form is found that compiles to the same bytes. When a function no longer
> needs asm, move it to the "Plain C" table.
>
> `code/game/mathfunc_inline.h` is a first reconstruction of those helpers, with our own names. The root files and
> guber use it wherever the function still matches. On December 16 the root files went from 285 asm statements
> to 87, and guber to 510. About half of the register pins went too. Try these helpers before writing new asm.

## How these functions are written

- **Compiler support.** Game code is built with `-mvu0-use-vf0-vf31`, set in `GAME_COMPILE_FLAGS` and as
  `game_test.py`'s default. SN GCC then:
  - allocates VU0 registers for `s128` values passed with the `j` constraint;
  - emits `lqc2`, `sqc2`, `qmtc2` and `qmfc2`;
  - fills their delay slots, as retail does.

  Adding the flag left every existing match unchanged (726 changed bytes).
- **Plain C first.**
  - `s128` (from `code/include/types.h`, a TImode 128-bit integer) is a 128-bit scalar, and retail's `vec4` (in `code/game/vector.h`) is
    `struct vec4 { s128 v; }`. Copies of either compile to `lq`/`sq`.
  - A function that returns a vector in `$2` returns `s128`, not a struct.
  - Many functions that `vu_list.py` reports as "MMI" are only `vec4` copies and need no asm.
- **Helpers before raw asm (decision D28).** Use the inline functions in `code/game/mathfunc_inline.h` for VU0 and MMI
  operations, for example `pos = vecAdd3(pos, offset);`.
  - The plain form keeps source order. Try the `Free` form when retail schedules the operation elsewhere, and the
    `New` form when retail gives the result a register of its own.
  - If no form matches, use `VU0_ASM`/`MMI_ASM` for that one operation and keep the helpers for the rest.
  - If an operation has no helper, add one there when more than one function needs it.
- **Moves the compiler writes itself.** These need no asm when the function still matches:
  - `vmove.xyzw` between VU registers is `a = b;`.
  - `lqc2`/`sqc2` with an offset is a field access such as `mat->m_v1.v`.
  - `qmtc2.ni` is `v = bits;` when `bits` is declared `s128`. An `s32` gets sign extended first.
- **Asm only for the operation.**
  - Write the remaining VU0 operations (`vadd`, `vmul*`, `vmadd*`, `vcallms`, ...) with `VU0_ASM`, and MMI operations
    (`p*`, `qfsrv`, ...) with `MMI_ASM`.
  - Use `j` operands. The only hard-coded registers allowed are `vf0`, `ACC`, `I` and `Q`.
  - Retail interleaves loads between VU operations, which shows that each operation was its own statement.
    The compiler places the `lqc2` loads at their first use.
- **Moving a float or int into a VU register.** Retail's `mfc1 $3, $f12` / `daddu $2, $3, $0` / `qmtc2 $2, $vfN`
  comes from a sign-extended `long` copy fed to a non-volatile `qmtc2` asm:

  ```c
  long bits = *(int *)&alpha;
  __asm__("qmtc2.ni %1, %0" : "=j"(t) : "r"(bits));
  ```

  Each of these forms fails:
  - a `float` or `int` `j` operand crashes the compiler;
  - a union goes through the stack;
  - an `(unsigned)` cast adds `dsll32`/`dsrl32`.
- **Volatile or not.** VU operations that have outputs can be plain `__asm__` with in-place `+j` operands,
  which lets the scheduler interleave the `qmtc2`/`lqc2` moves like retail. Statements without outputs
  (`vmula*` into `ACC`, `vcallms`) are volatile by nature and act as barriers.
- **ACC chains without barriers.** Write the accumulator ops as non-volatile `VU0_OP` statements chained
  through a dummy `s128 acc`. The templates never use `acc`, so it emits nothing:

  ```c
  VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(v));
  VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(m1), "j"(v));
  VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(r) : "j"(v), "j"(acc));
  ```

  The ops stay in order, and the `lqc2` loads and the epilogue interleave as in retail. Volatile
  `VU0_ASM` blocks that interleaving. This took `GetMobyJointWorld` from 22 differing words to 11.
  - Add a `"memory"` clobber to keep a store before a given op.
  - Join two ops into one statement when retail loads both rows first.
  - Used in `CS_DoCollision_Sphere` and `CS_AttachPivot`.
  - A `"memory"` clobber on every op of the chain pins each `lqc2`/`sqc2` (including dead stores to a
    local `mtx3`) to its source position, while non-memory work still schedules. This matched
    `CS_MoveFree` and `CS_MoveFree_Sphere`.
- **Quaternion to matrix.** One non-volatile statement:
  `VU0_OP("vcallms %3\n\tvnop" : "=j"(r0), "=j"(r1), "=j"(r2) : "i"(VU0_QUAT_TO_MATRIX), "j"(q));`
  with `q` pinned to vf15 and `r0`Ã¢â‚¬â€œ`r2` pinned to vf27Ã¢â‚¬â€œvf29 (`CS_MoveFree`).
- **Storing a zero quadword.** Retail's `sq $0, off($x)` is `register s128 zero __asm__("$0"); p->v = zero;`.
  Assigning `0` gives `por $x,$0,$0` and a `sq` of that register.
- **Draft without register pins.** On December 16 about half of the pins in the game code, GPR, FPR and VU, turned out
  to be unnecessary. Write plain variables first, add a pin only where the register choice is wrong, and try removing
  each pin again once the function matches.
- **Pinning a VU register (last resort).** When the instructions and their order match but GCC picks
  different `vf` registers, bind the variable to the retail register:

  ```c
  register s128 a __asm__("vf2") = v0;
  ```

  Spell it `vfN`, without the `$`. This took `Lerp___dupe3` from 7 differing words to 2.

  **Never pin across a call.** VU registers are not preserved across calls, but the compiler assumes a
  pinned variable survives one. That can produce code that compiles but is wrong. Pin only within a
  stretch that has no calls.
- **A zero start value.** Retail's `qmtc2 $0, vfN` is
  `VU0_OP("qmtc2.ni %z1, %0" : "=j"(v) : "rJ"(0L));`.
- **Clear-then-accumulate.** Some retail sequences clear ACC first and then multiply-add into it:
  `vsuba.xyzw ACC, vf0, vf0` followed by `vmaddax`/`vmadday`/`vmaddaz.xyz`, as in `GetMobyJointMatrix`.
  Decode the `.byte` ops before assuming `vmulax`.
- **A float result from a VU register.** Write `VU0_OP("qmfc2.ni %0, %1" : "=r"(f) : "j"(v));` with a
  `float f`. The compiler emits the `mtc1` itself. Never hard-code a GPR or write `mtc1` in the asm;
  `MB_relativeXYComponent` is parked because it only matched that way.
- **Scratch quadwords stored to the stack.** These come from `volatile s128` locals.
- **Real sizes for globals.** Give global objects their real size (for example `IntFXReg`). A small object
  becomes small data and gets a different address split.
- **Decoding `.byte` VU ops.** For a word `op`:
  - special2 function = `((op >> 6) & 0x1f) * 4 + ((op & 0x3f) - 0x3c)`
  - dest = `(op >> 21) & 0xf`
  - ft = `(op >> 16) & 0x1f`
  - fs = `(op >> 11) & 0x1f`

  For example, `vopmula.xyz` and `vmaddaw.xyz` appear only as `.byte` in the split asm.
- **Parked near misses.** In `WPN_AddGravity` and `Lerp___dupe3`, the GPR copy (`daddu`) that feeds a
  `qmtc2` is scheduled one instruction away from retail's position.
- **Parked: the normalize / set-length helpers.** These are the `vrsqrt` or `vsqrt` sequences with a
  zero-length branch, used by `MB_FindGravity_CageMatch`, `Freeze_SphereMap_Strafe`, `MB_scaleRelativeXY`
  and `MB_SphericalHeight`. Retail seems to have at least two different `mathfunc_inline.h` helpers here
  (normalize and set-length); their branch orders differ.
  - **Best form so far:** `static inline void vecSetLength(vec4 &v)`.
    - The scratch slot is a plain `s128 lenSq[1]` array, not `volatile`, so its store can go into the
      `beqz` delay slot.
    - vadday and vmaddz are one `VU0_OP` with a `+j` output.
    - The non-zero test is a qmfc2 `"=r"` int.
  - **`MB_FindGravity_CageMatch` is 2 words off**, with two questions open:
    - Retail loads the zero that feeds the `qmtc2` with `addiu $3,$0,0`, where every C form gives `move $3,$0`.
    - In the zero path, retail stores straight off the stack pointer (`sqc2 0x20($29)`), where ours stores
      through the reference register.
  - **The caller also needs:**
    - a data-less view `SphericalCenterPair` (label `SphericalCenter`), indexed `[1]` for the cage-match center;
    - `int nbits = 0xbf800000` for -1.0.
  - **Saved attempts:** the best variants are in `build/game-work/parked/helper_*_best.txt`.
- **`$0` as an MMI operand.** Write `MMI_OP("pextuw %0, %z1, %2" : "=r"(f) : "J"(0), "r"(v.v));`.
  The `J` constraint with the `%z` modifier prints `$0` for the constant 0, so the register is not written
  into the template. This compiles byte-identical to retail's `pextuw $2, $0, $4`, which extracts the
  z word. A `float` output gets its `mtc1` from the compiler.
- **Open question: `addiu $x,$0,0` zeros.** About 150 retail sites, typically the `w = 0.0f` of a `vec4`
  built with `pextlw`/`pcpyld`, load zero with `addiu $x,$0,0`. Each C form gives something else:
  - a `float` 0.0 passed to an `"r"` asm operand goes through the FPU (`mtc1 $0` then `mfc1`);
  - an `int`, `long` or `s128` 0 gives `move $x,$0`.

  Functions blocked on it: `MB_decompressVector`, `MB_FindGravity_CageMatch`. Solving it would unlock
  many `vec4`-constructor functions.
  - **Research on 2026-11-20 found no matching form.** Probed with `-S`, comparing GCC's output to retail:
    - Every literal, inline, union and `register` form gives one shared register for all the `1.0f`s.
    - A float zero comes out as `mtc1 $0` + `mfc1`, an integer zero as `move $x,$0`, and a `s128`
      zero as `por $x,$0,$0`.
    - Each zero form tried: `0.0f`, `(float)0`, `1.0f - 1.0f`, `-0.0f`, and `short`/`char`/`long`/`double`.
    - With the `"rF"` constraint, GCC prints the constant itself as an immediate, which is not valid for
      `pextlw`.
  - **Lead: argument registers.** Retail uses `$5`Ã¢â‚¬â€œ`$8` for x, y, z, w, with `$4` free, which is the
    register order of a call to `vec4::Set(this, x, y, z, w)`. Each operand appears to be loaded right
    before its own `pextlw` (separate `lui`s).
  - **Lead: the assembler.** `addiu $8,$0,0` probably comes from the assembler expanding text such as
    `li.s $8,0.0`. That would require a float zero constant that GCC does not recognise as its canonical
    zero.
  - **Same blocker in the normalize helper.** `CS_DoCollision`'s normalize decodes to the parked
    `vecSetLength` (cage-match) form. Its only open item is this same zero.
  - **`CS_RemoveUnusedPivots` is out for another reason:** it also contains inline delay loops (nops), so
    it falls outside D20.
- **Hand-written assembly is D22, not D20:** split asm marked `handwritten` (and the hand-written
  modules such as `fastfunc`, `shadowproc`, `mathfunc_asm`, `miscproc`, `widgetasm`, `postcpu` and
  `not_labeled`) is written as `GAME_SECTION` functions whose body is the retail instructions; see D22.
  A module joins `GAME_SN_NAMES` through `game_register.py` while it is still `INCLUDE_ASM`; when one
  function branches into the next, merge their slots into one and make the later function a `.globl`
  label inside the first (`not_labeled`, `miscproc`).
- **Listing candidates:** `python build/game-work/vu_list.py [MAXSIZE]` (from the dl directory) lists the
  remaining root functions that use VU0/MMI instructions, with their size and the share of VU/MMI
  instructions.
- **Comparing:** `game_test.py` reads the VU0 instructions that splat left as `.byte` lines, so the compare
  stays aligned.
- **Solved: `sq`/`lq` callee saves.** Retail SN builds save every used callee-saved GPR (`$16`-`$23`, `$30`)
  with `sq`/`lq` in any function that reads arguments from the stack. The v1.36 compiler only does it for
  a register that holds a 128-bit value or is clobbered by an asm. In cc1plus the per-register save modes
  live in an array that the prologue resets to DImode (`sd`) and then marks TImode (`sq`) from the insns.
  The SN attribute `register_precision($reg, 128)` forces a register to TImode. When several are given,
  the first is ignored, so the first entry is repeated. Only the identifier form works (`"$16"` fails).
  - `GAME_SAVE_GPR128` (in `code/include/game_section.h`) puts that attribute on all nine registers. Put it
    on the declaration, after its `__asm__` name.
  - Compiler quirk: reload sizes the frame from the save modes left by the previously compiled function.
    The prologue then fixes the modes, but incoming stack-argument offsets stay 16 bytes off unless the
    previous compiled function also had `GAME_SAVE_GPR128` and made a call. Leaf functions that save
    nothing, and `INCLUDE_ASM` functions, do not count.
  - When no real function can come first, write `GAME_SAVE_GPR128_PRIMER(uniqueName);` right before the
    function. It defines a self-calling function in an unplaced `.discard_primer_<name>` section, which the
    linker discards. Do not name it `.discard_game_*`: `sound_loop_compat.py` would rewrite its stabs.
  - Matched this way: posteffects (AddFilterCopy, RegisterEngine_AddFilterCopy, RegisterEngine_Clear,
    RegisterEngine_AddStrips___dupe2, AddRemapAlpha, RegisterEngine_AddRemapAlpha, AddRemapAlpha_imm),
    partupd (SpawnPart_002, SpawnPart_097_Main), credits (Credit_AddSequence) and FXSpawn
    (Lightning_SimpleTwoPoint). Probe tests are in `build/game-work/sqp2/`.
- **The low word of an `s128` register as a float:** retail moves it with a single `mtc1 $x, $fN` straight
  from the 128-bit register. No C form does this (`(int)v` adds `dsll32`/`dsra32`, `*(float *)&v` crashes
  the compiler, a union goes through the stack), so `vecXFloat` in `mathfunc_inline.h` uses a one-op asm,
  next to `vecYFloat`/`vecZFloat` (used by SpawnPart_097_Main).
- **Open question: loop-header copy.** Retail search loops enter at the test and continue with `bnel`
  (`CreatePointLight`). GCC copies the first test ahead of the loop for every `for`/`while` form tried;
  `do { if (i >= n) break; ... } while (1);` comes closest.
- **Open question: a `vec4` parameter reloaded from its stack home.** Retail stores the parameter with
  `sq $5, 0x10($sp)` in the prologue and reloads it with a compiler `lqc2` that fills a delay slot
  (`Camera_StartShake`). Taking `&pos` into a pointer keeps the pointer in a register; an `"m"` operand on
  an asm `lqc2` gets the stack slot but asm never fills a delay slot.

## VU0 microprogram entry points

`vcallms` targets have names in `code/include/game_vu0.h`. Write `VU0_ASM("vcallms %0" : : "i"(VU0_SIN_COS));`,
which encodes the same as the literal. They were identified from the reversed microcode
(`code/asm/build/vutext/vutext.vsm`). Call counts are `vcallms` uses in the remaining split game asm.

| Name | Entry | Program | What it does | Calls |
|---|---|---|---|---|
| `VU0_SIN_COS` | 0xc60 | resident library | angle in `vf15.x` Ã¢â€ â€™ `vf15.x` = sin, `vf15.y` = cos | 250 |
| `VU0_COS_SIN` | 0xc78 | resident library | angle in `vf15.x` Ã¢â€ â€™ `vf15.x` = cos, `vf15.y` = sin (`FastCos`) | 3 |
| `VU0_QUAT_TO_MATRIX` | 0xd28 | resident library | quaternion in `vf15` Ã¢â€ â€™ rotation rows `vf27`Ã¢â‚¬â€œ`vf29`; overwrites ACC.xyzw, I, vf17 and vf22-vf26 | 13 |
| `VU0_ACOS` | 0xda0 | resident library | `vf15.x` Ã¢â€ â€™ acos (A&S polynomial Ãƒâ€” Ã¢Ë†Å¡(1Ã¢Ë†â€™x)) | 1 |
| `VU0_SAVE_VF16_23` | 0xe10 | resident library | store `vf16`Ã¢â‚¬â€œ`vf23` to VU0 data 16Ã¢â‚¬â€œ23 | 11 |
| `VU0_SAVE_VF16_23_1_14` | 0xe50 | resident library | store `vf16`Ã¢â‚¬â€œ`vf23`, then `vf1`Ã¢â‚¬â€œ`vf14` | 0 |
| `VU0_SAVE_VF1_14` | 0xe90 | resident library | store `vf1`Ã¢â‚¬â€œ`vf14` | 11 |
| `VU0_LOAD_VF16_23` | 0xf00 | resident library | reload `vf16`Ã¢â‚¬â€œ`vf23` | 10 |
| `VU0_LOAD_VF1_14` | 0xf40 | resident library | reload `vf1`Ã¢â‚¬â€œ`vf14` | 11 |
| `VU0_MAT3_MUL` | 0xa40 | `_dma_7` | `vf5`Ã¢â‚¬â€œ`vf7` Ãƒâ€” `vf1`Ã¢â‚¬â€œ`vf3` Ã¢â€ â€™ `vf20`Ã¢â‚¬â€œ`vf22` | 2 |
| `VU0_ANIM_SAVE_REGS` | 0x0 | `_dma_1` | `AnimSaveRegs` | 1 |
| `VU0_ANIM_RESTORE_REGS` | 0xf0 | `_dma_1` | `AnimRestoreRegs` | 1 |
| `VU0_ANIM_RESOLVE_MATS` | 0x738 | `_dma_1` | `AnimResolveMats` | 2 |

- **Resident library:** `InitOnce` loads the chain at 0x10f1e0 (`mpg_0010f1ec`, micro 0xb10Ã¢â‚¬â€œ0xfb0) at boot.
- **Animation programs:** `_dma_1` (0x1170d0) and `_dma_7` (0x117a60) are swapped in by mobyfunc and
  transition through `VU0_loadMicroProgram`. Their entries are valid only while that program is loaded.
- **Other user of 0x0:** `CmeUnpack` calls micro 0x0 while a different program is loaded, so it does not
  use `VU0_ANIM_SAVE_REGS`.

## Converted with inline asm (revisit)

| Function | Module | Kind | Notes |
|---|---|---|---|
| GetHeroGroundPos | update/camera0 | VU0 | Two lqc2 reads for the hero's up vector and position. Shared vector helpers scale the ground offset. |
| GetWorldHeightAtHeroGndOfs | update/camera0 | VU0 | Scale the hero up vector and project the ground point. |
| HandleSpecialTargetUpVec | update/camera0 | VU0/MMI | Project and interpolate the camera target along the hero up vector. |
| GetIdealPitchTarget | update/camera0 | VU0 | Shared vector add for the selected camera target. |
| M6298_SpawnMobyWithoutParent | update/moby6298 | VU0, MMI | Clear the rotation and construct its matrix using the shared fxuEuler.h helpers. |
| SpawnMoby_428 | update/moby428 | VU0, MMI | Add random lift, shift along velocity and halve the second rotation row. |
| SpawnMoby_775_V2 | update/moby775 | MMI | Load the spawn position. The user approved a single lwc1 for Z here only. Prototype dlfuncs.txt line 1252 records the temporary. |
| SpawnMoby_775rot | update/moby775 | MMI | Load the full spawn position quadword before setting the initial rotation. |
| M4265_CheckCollisions (FUN_004339c0) | update/moby4265 | VU0 | Trace the center line and the two offset edges using the shield axes. |
| UpdateMoby_4265 (FUN_00433f30) | update/moby4265 | VU0/MMI | Grow and settle the shield, select targets and direct return fire. |
| UpdateMoby_4249_mine (FUN_00417038) | update/moby4249 | VU0/MMI | Normalize impact vectors, tilt the mine, track moving targets and pack the position for network events. |
| M7326_Init | update/moby7326 | VU0/MMI | Normalize the ground axes, rotate dust offsets and pack the radius in W. |
| M4265_SetupStripVerts | update/moby4265 | VU0 | Scale the shield axes per row and write both strip edges, UVs and colors. |
| M4265_SetupQuadVerts | update/moby4265 | VU0/MMI | Normalize the up axis and write two rows of shield positions, texture coordinates and colors. |
| M4265_PostFX_Layer01 | update/moby4265 | VU0 | Compute camera facing and draw the layered shield strips and quad. |
| M4265_PostFX_HitLayer01 | update/moby4265 | VU0/MMI | Rotate and draw both layers of the shield hit effect using the hit timer and team color. |
| M4265_DrawParticleTrail | update/moby4265 | VU0 | Step along the shield path and spawn trail and fragment particles. |
| M4265_GrowShield | update/moby4265 | VU0 | Resize shield axes to the current width and height with zero-length handling. |
| Cam_GetCurrHeroElv | update/camera0 | VU0/MMI | Project the direction to the hero into the camera elevation plane and determine its signed angle. |
| FUN_0042eb18 | update/moby3709 | VU0/MMI | Offset the upper and lower sphere sweep endpoints for the morphed hero. |
| Spawn_Moby112 | update/moby112 | MMI | Pack three random rotation components and a zero fourth lane. |
| SpawnMoby_8374 | update/moby8374 | VU0 | Compute spawn direction and position. |
| M9747_SpawnRocket | update/moby9747 | VU0 | Normalize the rocket launch direction. |
| M8263_Stage2_B_FX | update/moby8263 | VU0 | Set up particle positions and velocities. |
| M8263_DrawParticles | update/moby8263 | VU0 | Transform effect particles for drawing. |
| FUN_0041a4a0 | update/moby4249 | VU0/MMI | Compute mine launch spread, gravity and collision reflection. |
| M4249_ImpactFX | update/moby4249 | VU0/MMI | Scale the mine debris velocities along the shot direction, local axes and up vector. |
| Camera_DeactivateMobyDrivenCam | update/camera5 | VU0/MMI | Rebuild orientation from hero angles and offset the exiting camera along its up and back axes. |
| UpdateMoby_9747 | update/moby9747 | VU0 | Build the firing frame with two cross products. The first preserves forward.w and the second preserves up.w. |
| M8076_Init | update/moby8076 | VU0 | Initialize pillar motion using the same dot product and length helpers as M9532_Init. |
| M9450_SpawnMoby | update/moby9450 | VU0, MMI | Offset the spawned piece along its initial velocity and construct the rotation quaternion from a randomized axis. |
| SpawnMoby_9532 | update/moby9532 | VU0 | Normalize particle velocity with the shared burstVelocity helper used by SpawnMoby_8076. |
| M9532_Init | update/moby9532 | VU0 | Reflect pillar velocity into the normal-facing hemisphere and measure its speed. |
| M9747_SetupTargetPaths | update/moby9747 | VU0/MMI | Trace the launch corridor and distribute targets between the side hits. CollOutputIP is CollOutput.ip at +0x20. |
| SpawnMoby_8263 | update/moby8263 | VU0 | Normalize the up vector, direction to the camera and perpendicular axis to orient the blast. |
| M8263_Stage2_A_FX | update/moby8263 | VU0/MMI | Pack random offsets and turn particle velocities away from the camera. |
| M3303_UpdateMyBoltExp | update/moby3303 | VU0/MMI | Move the bolt endpoints with the hero and interpolate the tip. |
| UpdateMoby_3709 (FUN_0042bd60) | update/moby6295 | VU0/MMI | Compute movement, steering and target direction for morphed characters. |
| M3709_LayEgg | update/moby3709 | VU0/MMI | Offset the spawn along the up vector and update velocity xyz in place. |
| Sticky_SetClosestPrim | update/moby8244Closest | VU0/MMI | Compare squared distances to point volumes and segment midpoints. |
| Sticky_PointRelativeToShadowVolumeJoint | update/moby8244 | VU0/MMI | Test sphere and capsule volumes and transform the contact into joint space. |
| Sticky_UpdatePos_NearestPrim | update/moby8244 | VU0/MMI | Approach the chosen point or midpoint and reject jumps over ten units. |
| M3303_DrawSparkles | update/moby3303 | VU0 | Translate each owned particle by the hero position before drawing both layers. |
| M8244_AttachPointToJoint | update/moby8244 | VU0/MMI | Transform an attachment point with the cached joint matrix. |
| M8263_SetupLightningRingVerts | update/moby8263 | VU0/MMI | Rotate each point on the ring into the moby basis and translate by the impact position. |
| M8263_DrawPinchDistortion | update/moby8263 | VU0/MMI | Scale and offset the matrix axes for the distortion disc. |
| M8340_DrawShell | update/moby8340 | VU0/MMI | Scale the three mine basis vectors with the pulse angle. |
| M8340_FX_MineBasic | update/moby8340 | VU0/MMI | Normalize barrel spark directions and scale the random particle velocity. |
| M8340_FX_SpawnSparks | update/moby8340 | VU0/MMI | Pack the velocity offset and use its dot product to select the hemisphere. |
| M8340_FX_UpdateFiringLightning | update/moby8340 | VU0/MMI | Offset the three gun strands from the piston positions. |
| UpdateMoby_8340 (FUN_0041eda0) | update/moby8340 | VU0 | Calculate the mine radius and update the launcher state. |
| M8340_UpdateMinePos (FUN_0041e3b0) | update/moby8340 | VU0/MMI | Cast from the barrel, smooth the collision point and limit the loaded mine velocity. |
| M8340_CalcTrajectory | update/moby8340 | VU0/MMI | Choose the mine launch direction and adjust the velocity for a double jump. |
| M8340_FX_UpdateAirStrand | update/moby8340 | VU0/MMI | Rotate both arc directions, interpolate the strand and advance the parameter in W. |
| M8340_FX_UpdateTangent | update/moby8340 | VU0/MMI | Normalize the node direction and endpoint gap, then scale the interpolated tangent. |
| M8340_FX_UpdateGroundStrand | update/moby8340 | VU0/MMI | Trace across the hero's vertical axis and normalize the ground contact. |
| M8340_DrawGroundArc | update/moby8340 | VU0 + MMI | Compare squared endpoint distance against 7 and clear the tip particle velocity using the hardware zero register. |
| M8340_FX_UpdateGunStrand | update/moby8340 | MMI | Clear the velocity shared by the two endpoint particles. |
| M8340_FX_SpawnElecParts | update/moby8340 | VU0, MMI | Offset the random spawn position from the barrel and clear particle velocity. |
| M4265_SpawnElecPart | update/moby4265Elec | VU0, MMI | Add a random strip vertex to each particle offset and clear its velocity. |
| M4265_SpawnShotParts | update/moby4265 | VU0, MMI | Add the shot position to each random offset and clear particle velocity. |
| M9747_UpdatePointLights | update/moby9747 | VU0, MMI | Offset the light from the muzzle and pack the fading RGB channels while preserving the backlight. |
| M7326_CollisionRockEffect | update/moby7326 | VU0, MMI | Adjust the fragment velocity using the vertical component or ground normal. |
| UpdateMoby_7326 | update/moby7326 | VU0, MMI | Build the ground orientation from the surface normal and tangent, then clear the translation. |
| M7326_ConcreteEffectByPos | update/moby7326 | VU0, MMI | Set the upward velocity or add a scaled ground normal to the concrete fragments. |
| M7326_SpawnSmoke | update/moby7326 | VU0, MMI | Normalize the smoke direction to its per-frame speed and add lateral velocity. |
| M7326_SmokeCluster | update/moby7326 | VU0, MMI | Assemble random offsets or add a scaled normal to sphere jitter, then translate to world space. |
| SpawnMoby_7257 | update/moby7257 | VU0, MMI | Compute sine and cosine, assemble the rotation rows and scale the spin vector. |
| Sticky_FX | update/moby8244 | VU0 | Translate the particle position and scale its upward velocity. |
| M8340_FX_ResetAirStrand | update/moby8340 | VU0, MMI | Rotate the initial arc direction around a random axis and clear the interpolation fraction. |
| M4249_RelativeZ | update/moby4249 | VU0 | Project the position delta onto the normalized reticule normal. The vmove memory clobber keeps the copy before the stack adjustment. |
| M4249_WaterExplode | update/moby4249 | VU0 | Emit water droplets and normalized puffs, reducing particle counts at a distance. |
| M357_UpdateTracking | update/moby357 | VU0/MMI | Rotate the position and orientation with the tracked object, optionally undoing its old rotation first. |
| M3709_SpawnFeatherEffect | update/moby3709 | VU0 | Share puff and fragment generation with SpawnPoofEffect. The death branch adds eight debris objects. |
| M3709_SpawnPoofEffect | update/moby3709 | VU0 | Spawn two groups of particles. Keep the center Y coordinate separate from its randomized value and preserve the fourth lane when setting XYZ. |
| Spawn_Moby4249_mine | update/moby4249 | VU0 | Compare squared distances to deployed mines before choosing one to retire. |
| M3709_PigDeath | update/moby3709 | VU0/MMI | Scatter 25 particles relative to the camera, then launch flaming debris. |
| M3709_PigFlames | update/moby3709 | VU0 | Emit eight joint flames and a smoke particle using the local up direction. |
| UpdateMoby_3303 | update/moby3303 | VU0 | Compute the bolt direction and damage impulse. |
| _167_CreatePartFx | update/moby167 | VU0/MMI | Transform the thruster offsets and compute particle distances. |
| UpdateMoby_167 | update/moby167 | VU0/MMI | Scatter particles about the thruster joint and set their downward velocity. |
| M3303_DrawBolt | update/moby3303 | VU0/MMI | Build camera-facing frames from the path and place the core and glow corners for each segment. |
| SpawnMoby_3709 | update/moby3709 | VU0 | Set up the morphed object and resize its motion vector. |
| M3303_UpdateSparkleEmitters | update/moby3303 | VU0 | Rotate each active emitter around local up, spawn a sparkle, and advance the emitter. |
| M4249_Detonate (FUN_00415f40) | update/moby4249 | VU0/MMI | Spawn a child mine, apply radial damage, trigger effects and report the explosion to peers. |
| M4249_GetGround | update/moby4249 | VU0 | Normalize the reticule normal and build the two collision line endpoints. |
| M3303_DrawBoltExp | update/moby3303 | VU0 | Interpolate the bolt and normalize the random displacement of each point. |
| M3303_AddMyBoltExp | update/moby3303 | MMI | Clear both control vectors with vecStoreZero. |
| M3303_DrawDust | update/moby3303 | VU0 | Normalize the gravity vector and move each dust position. |
| M3303_AddSparkleEmitter | update/moby3303 | VU0 | Scale the cross product to the emitter's perpendicular distance. |
| M3303_InitDust | update/moby3303 | VU0 | Offset dust positions from the hero's center. |
| M3303_AddSparkle | update/moby3303 | MMI | Use the zero register for the particle velocity. |
| M4231_UpdateShotTargeting | update/moby4231 | MMI | Copy the firing direction through shotVector.h. |
| M4234_UpdateShotTargeting | update/moby4234 | MMI | Copy projected velocity and reticule position. |
| M4261_UpdateShotTargeting | update/moby4261 | MMI | Copy target and joint position. |
| M8263_Stage3_A_RegFX | update/moby8263 | VU0 | Compute the ground ring origin from the local Z axis. |
| M8263_LoadExplodeTarget | update/moby8263 | VU0 | Compute squared distance to each collision candidate. |
| UpdateMoby_8263 | update/moby8263 | VU0/MMI | Use the shared vectorRadius helper to set the bounding sphere radius. |
| M3303_CapBolt | update/moby3303 | VU0 | Extend the last line segment by its previous displacement. |
| M4246_UpdateShotTargeting | update/moby4246 | VU0/MMI | Compute origin, facing and spread with vector operations and pack random components with pextlw. |
| M4249_AddRelativeZ | update/moby4249 | VU0 | Add along world Z or rescale the reticule normal. The two-quadword scratch follows the resize helper layout documented in OpenRAC vu0.h. |
| M4249_KillRelativeZVel | update/moby4249 | VU0 | Normalize the reticule normal, project velocity and cancel that component. |
| Spawn_Moby1007 | update/moby1007 | MMI | Extract position coordinates and pack the fallback position with WORDS_CONST_PAIR and wordsJoinXyZw. |
| M3303_UpdateSparkles | update/moby3303 | VU0 | Advance the sparkle and apply gravity along the local up vector. |
| UpdateMoby_3137 | update/moby3137 | VU0 | Insert radius 5 into the position W lane for the visibility test. |
| M3137_SpawnDeathSmoke, M3137_SpawnDeathSoot | update/moby3137 | MMI, VU0 | Sample the volumes or primitive points. The fallback executes VU0_SIN_COS and stores both results, preserving the retail RNG calls. |
| M3137_SpawnDeathAsh, M3137_SpawnDeathIce | update/moby3137 | MMI, VU0 | Read shadow volume radii, interpolate along the volume and offset each particle. |
| SpawnMoby_6295s | update/moby6295 | VU0 | Aim each shot at the next target or a random heading and add upward speed and parent velocity. |
| UpdateMoby_8244 | update/moby8244 | VU0, MMI | Normalize the rotation axis, build the quaternion matrix and test the trajectory against collision geometry. |
| Sticky_StickingState___dupe2 | update/moby8244 | VU0 | Normalize the movement direction, extend the collision probe and check squared distance to the hit. |
| M4265_AdjustPosVsGround | update/moby4265 | VU0 | Sum squared axis components in ACC, normalize and project the ground probe along the shield axis. |
| M4265_ApplyImpact | update/moby4265 | VU0 | Normalize the impact direction and scale by damage strength. |
| M8340_FX_InitLightning | update/moby8340 | VU0/MMI | Set W on both endpoints using a packed 1.0f. |
| SpawnMoby_9923 | update/moby9923 | VU0 | Build the rocket basis, normalize its direction and test the firing line. |
| _M9923_GetExhaustPos | update/moby9923 | VU0 | Rotate the exhaust offset and translate it into world space. |
| M4265_CreatePointLight | update/moby4265 | VU0/MMI | Pack RG and BA with pextlw and adjacent D25 constants, then set the sphere radius in W. |
| M4265_BsphereCheck | update/moby4265 | VU0/MMI | Construct the radius in the W lane and copy it into the sphere. |
| M4244_UpdateShotTargeting | update/moby4244 | VU0 | Shared vector helpers for shot targeting. |
| SpawnMoby_5025 | update/moby5025 | VU0 | Orient the explosion toward the camera and normalize the ground ring direction. |
| M5025_Explode | update/moby5025Explode | VU0/MMI | Rotate and launch the explosion fragments and apply inherited velocity. |
| M5025_DamageSphere | update/moby5025 | VU0/MMI | Normalize momentum and pack the retail W constant with sphereDamage.h. |
| M8076_DamageSphere | update/moby8076Damage | VU0/MMI | Shared sphere damage implementation. Separate SN compilation preserves the moby9923 object boundary. |
| M9532_DamageSphere | update/moby9532 | VU0/MMI | Same prototype layout and damage calculations as M8076_DamageSphere. |
| SpawnMoby_8076 | update/moby8076 | VU0 | Scale the particle directions with a reciprocal square root. |
| M8263_ExplodeTargetFX | update/moby8263 | VU0 | Convert the target sphere coordinates for the lightning effect. |
| M8454_UpdateShotTargeting | update/moby8454 | MMI | Extract the position components for both event vectors with the shared vector helpers. |
| M6244_UpdateShotTargeting | update/moby6244 | VU0 | Inline normalization keeps the aim copy and stack address calculation in retail order. |
| Sticky_Init | update/moby8244 | MMI | Bind the zero value to $0 for the quadword clear. |
| MB_randVector | bootutil | VU0/MMI | Compute sine and cosine for both angles with VU0_SIN_COS, then pack the scaled XYZ components and a zero fourth lane. |
| Level_PostTransitionFX | bmainTransitionFX | VU0 | Transform the exhaust positions and velocities with the C front end and vf0 through vf8. |
| CS_MovePivot | chunkPivot | VU0 | Rotate pivot offsets using ACC and update the chunk transform with vf0 through vf6. |
| `FPSCam_HandleExtension` | fpsmode | VU0/MMI | Limit camera extension against collisions and apply the rotational offset. |
| `MB_Move_2` | move | VU0/MMI | Update navigation, steering, collision response, ground contact and stuck detection. |
| `MB_ProcessDamage_2___dupe2` | move | VU0/MMI | Apply collision and environmental damage, knockback and weapon effects. |
| `MB_UpdateReaction_2` | move | VU0/MMI | Update reaction velocity, ground impacts and animation timing. The quadratic solver arguments and three bounce updates differ in scheduling. |
| `MB_UpdateReactionEffects` | move | VU0/MMI | Update effect timers, select a nearby target and spawn particles along the lightning arcs. |
| `GB_GetDistSquaredToClosestPlayer3D` | guber/GuberFunc | VU0 | vector subtraction and squared length with ACC, then qmfc2 and vecLowFloat |
| `SpawnWaterRings` | guber/Hero | VU0 | vector loads and ring position calculations |
| `ApplyTaper` | guber/Hero | VU0 | vadd.xyz preserves the fourth component |
| CheckWall | guber/Hero | VU0 | Compute the length from the near point to the collision point. |
| SpawnBackpack | guber/Hero | MMI | Extract position and gravity lanes for the spawn callback. |
| ThrustToMotion___dupe2 | guber/Hero | VU0 | Normalize the ideal motion with reciprocal square root and apply thrust. |
| SetAttackRot | guber/Hero | VU0/MMI | Extract Y coordinates and subtract the two positions. |
| ZRotDiffSpherical | guber/Hero | VU0/MMI | Project through the inverse matrix and extract the angle inputs. |
| EdgeStop | guber/Hero | VU0 | Scale the look-ahead movement and add the hero position. |
| GetGroundCollTestVecs | guber/Hero | VU0 | Normalize the ground collision test vectors. |
| CheckForSquattingYourAss | guber/HeroInitBodyState | VU0/MMI | Test nearby heroes against the squat distance limit. |
| AddGravity | guber/Hero | VU0 | Apply gravity according to gravity type. |
| GetAutoTargetMoby | guber/Hero | VU0/MMI | Prepare aiming vectors and choose a target. |
| ComputeTargetScoreSpherical | guber/Hero | VU0/MMI | Transform the target into camera space and score distance and angle. |
| KillGadget | guber/Hero | VU0 | Reset both gadget tweaker scales to one. |
| WallSloopMotion | guber/Hero | VU0/MMI | Project motion along the contact surface and apply downward acceleration. |
| GetHeroRelativeGroundAngs | guber/Hero | VU0/MMI | Transform a vector into local space and compute the two ground angles. |
| SpawnLavaAssParticles | guber/Hero | VU0/MMI | Build particle velocities and spawn the timed lava effects. |
| ScaleRelativeXY | guber/Hero | VU0/MMI | Set the horizontal length in the gravity frame and transform back. |
| MulScalarRelativeXY | guber/Hero | VU0 | Multiply both horizontal components in the gravity frame. |
| GetHeroRelativePolarVector | guber/Hero | VU0/MMI | Rotate the polar offset by the hero matrix and optionally add the hero position. |
| PredictLand | guber/Hero | VU0/MMI, lwc1, addiu, daddu | Project motion along gravity and solve the collision time. |
| SpawnLavaDeathParts | guber/Hero | VU0/MMI, mov.s | Build particle offsets from a random angle and radius. |
| GB_FindValidResurrectionSpot | guber/GameController | VU0/MMI | Test rotated spawn offsets around the selected cuboid. |
| CheckGrindAtPos | guber/Hero | VU0/MMI, lwc1 | Filter grind paths by bounding sphere and confirm the nearest point with a collision ray. |
| SpawnWaterBubbles | guber/Hero | VU0/MMI, li | Build the idle-underwater scale directly in the register transferred in the branch delay slot. |
| ToggleFPSMode | guber/Hero | VU0, li | Load the first-person offset constant alongside the camera vector. |
| Turn3D_XYZ | guber/Hero | VU0/MMI, swc1 | Store the Y angle increment and sine during matrix construction. |
| ThrowWrench | guber/Hero | VU0/MMI, swc1 | Keep the three cosine stores in the second rotation. |
| SwimSurfTransition | guber/HeroTransitions | VU0/MMI, lwc1, lw | Check both surface thresholds and load the collision ray and excluded moby. |
| UnderwaterTransitions | guber/HeroTransitions | lwc1 | Read position Z before computing the surface threshold. |
| SpawnWaterSplash | guber/Hero | VU0/MMI, swc1 | Store the first trigonometric component before scaling the spray velocity. |
| DoBehavior_Swim | guber/HeroBehavior | VU0/MMI, lw | Read the previous state immediately after transferring the taper length. |
| DoBehavior_Jump | guber/HeroBehavior | VU0/MMI, lwc1 | Read vertical velocity after the lava jump descent check. |
| GB_CheckForCheaters | guber/GameController | sw, sb | Store the disconnect and help flags before resetting the local slot index. |
| ForwardThrust | guber/Hero | VU0/MMI | Add yaw-relative thrust or rotate a local offset through the full orientation for nonstandard gravity. |
| GetIdealThrustFromPad | guber/Hero | VU0/MMI | Compute desired thrust from controller input. |
| GetJumpPeak | guber/Hero | mtc1 | Transfer the half-step from $1 with VEC_LOW_ORDERED. Troy approved this pinned float for GetJumpPeak only. |
| KneeBumpMotion | guber/Hero | VU0/MMI | Test upper and lower collision rays and remove motion into the surface. |
| DoBehavior_JumpAttack | guber/HeroBehavior | VU0 | Compute the attack direction and scale motion toward the target. |
| ScaleMotion | guber/Hero | VU0 | Scale thrust and the five motion vectors. |
| ScaleRelativeZ | guber/Hero | VU0 | Set the local Z component, transforming through the hero matrices for relative gravity. |
| MulScalarRelativeZ | guber/Hero | VU0 | Multiply the local Z component and transform back to world space. |
| RotateAroundPoint | guber/Hero | VU0/MMI | Rotate the hero about a fixed pivot and recover the new angles. |
| UpdateReactionEffects | guber/Hero | VU0/MMI | Scale the particle offset for acid damage effects. |
| Turn3D | guber/Hero | VU0/MMI | Transform the desired direction into local space and extract its heading. |
| FPS_SetCamera | guber/Hero | VU0/MMI | Apply ground height and camera pitch offsets in first-person mode. |
| JumpThrustGrav | guber/Hero | VU0/MMI | Apply acceleration and the staged ascent curve. |
| RelativeXYComponent | guber/Hero | VU0/MMI | Measure horizontal length in the local gravity frame. |
| Death | guber/Hero | VU0 | Compute horizontal distance for the kill message. |
| JumpTranslation | guber/Hero | VU0/MMI | Apply jump acceleration in the active gravity frame. |
| DoBehavior_ComboAttack | guber/HeroBehavior | VU0 | Determine target direction and apply attack motion. |
| DoBehavior_FlailAttack | guber/HeroBehavior | VU0 | Calculate target distance and adjust thrust during the attack. |
| SendGetHitMessage | guber/Hero | MMI | Extract the hit momentum components for the network message. |
| VerticalThrust | guber/Hero | VU0/MMI | Add a vertical offset in world space or rotate it by the moby orientation. |
| CheckFloorOkAhead | guber/Hero | VU0/MMI | Use the heading sine and cosine to place a vertical collision probe ahead of the hero. |
| ComputeTargetScore | guber/Hero | VU0/MMI | Measure target distance, yaw and elevation for scoring. |
| CancelGravity | guber/Hero | VU0/MMI | Remove the component along the ground normal or gravity vector. |
| SpawnWaterWake | guber/Hero | VU0/MMI | Rotate and scale the two wake particle velocities at the water surface. |
| SpawnWaterDrops | guber/Hero | VU0/MMI | Build the randomized splash position and pack the particle velocity. |
| ThrustToMotion | guber/Hero | VU0/MMI | Form the polar thrust vector and apply the hero orientation matrix. |
| GetAnimScaledVal | guber/Hero | FPU | Keep frame conversions in the FPU with the two approved HeroMath.h helpers. |
| SurfBob | guber/Hero | FPU | Use fastAbs to test whether the surface oscillation has settled. |
| HandleLockon | guber/Hero | VU0 | Compute distance to the current target with a square root and Q readback. |
| Slope | guber/Hero | VU0/MMI | Project into local space and extract Z and XY length for the slope angle. |
| GB_VehicleExitDriver | guber/Vehicle | VU0 | Restore the driver's camera position using the normalized offset. |
| GB_VehicleExitPassenger | guber/Vehicle | VU0 | Restore the passenger's camera position using the same offset calculation. |
| GB_VehicleCheckAllowDriver | guber/Vehicle | VU0/MMI | Check height and squared horizontal distance to the vehicle. |
| GB_VehicleCheckAllowPassenger | guber/Vehicle | VU0/MMI | Check passenger height and squared horizontal distance. |
| ForwardComponent | guber/Hero | VU0/MMI | Zero the forward vector with por, then compute its dot product with the saved input. |
| RelativeZComponent | guber/Hero | VU0/MMI | Transform by the inverse basis and extract the Z lane with pextuw. |
| GetBestMaster | guber/GuberMoby | VU0 | Squared distance from each hero to the moby before scoring. |
| RotateAroundCG | guber/Hero | VU0 | Builds the rotation pivot at z = 0.6 before RotateAroundPoint. |
| GB_CheckResurrectionSpot | guber/GameController | VU0 | Computes the two endpoints for the ground test along the local up vector. |
| JumpTurnTrans | guber/Hero | VU0/MMI | Jump direction, collision probes and transition checks. |
| UpdateLedge | guber/Hero | VU0/MMI | Ledge collision probes, wall-facing dot product and grab position. |
| GetGroundInfo | guber/Hero | VU0/MMI | Ground traces, gravity and surface normals. Ordered subtraction and collision arguments for water and quicksand. |
| Warp | guber/Hero | VU0/MMI | Transform and camera reset. Ordered scalar subtraction and addition. |
| HandleEvent___dupe2 | guber/Vehicle | VU0/MMI | Vehicle events and particle vectors. Load the upper half of the fall constant before completing it in C++. |
| InitBodyState | guber/HeroInitBodyState | VU0/MMI | Ordered lane transfers, packed movement, water and grind calculations. See GUBER_WORK.md for the approved empty barriers. |
| `DoBehavior_IceCube` | guber/HeroBehavior | VU0 | XY length, square root interlocks and Q readback |
| GB_GetResurrectionSpot | guber/GameController | VU0/MMI | Calculate spawn position and orientation from the selected resurrection point. |
| HandleDamage | guber/Hero | VU0/MMI | Transform the damage response vector into the hero's frame. |
| ResetHero | guber/Hero | VU0/MMI | Initialize the hero's position, rotation and movement vectors. |
| HandleGadgetSwitching | guber/Hero | VU0 | Compare squared horizontal distances during gadget selection. |
| OutsideStrafeDirTolerance | guber/Hero | FPU | Take the absolute angular difference when checking strafe direction. |
| SetBankTwistSway | guber/Hero | FPU | Use the magnitude of the angle difference for bank, twist and sway. |
| RelativeZAngle | guber/Hero | VU0/MMI | Transform the facing vector through the gravity and rotation matrices and recover its heading. |
| mpFPSCam_NetTargeting | guber/Hero | VU0/MMI | Calculate camera direction and target offsets for network aiming. |
| DoBehavior_NonMoving | guber/HeroBehavior | FPU | Compare the magnitude of turn speed with the stationary turn threshold. |
| DoBehavior_Walk | guber/HeroBehavior | FPU | Use the absolute turn difference for quick turns and movement thresholds. |
| DoBehavior_Swing | guber/HeroBehavior | VU0/MMI | Calculate swing direction and movement relative to the attachment point. |
| DoBehavior | guber/HeroBehavior | VU0/MMI, FPU | Update movement vectors and compare turn angles across behavior states. |
| Transitions | guber/HeroTransitions | VU0/MMI, FPU | Check movement, surface directions and vertical speed during state changes. |
| GB_VehicleHandleDamage | guber/Vehicle | VU0/MMI | Compute vehicle damage vectors and pack their components. |
| GB_GetCOOPRespawnHoverBike | guber/Vehicle | VU0 | Compare squared distances to candidate hoverbikes. |
| `MB_GetWorldSpaceVector` | mobyutil | VU0 | three `VU0_ASM` accumulator ops, then `VU0_OP` vmaddw/vadd; `v`/`r`/`pos` pinned to vf3/vf1/vf4 |
| `MB_AlignWithGravity` | mobyutil | VU0 | -1.0f via `long` bits + `VU0_OP` qmtc2, then `vmulx`; registers pinned to vf1/vf2 |
| `Camera_CopyLastQuatToPolar` | camera | VU0 | one `VU0_OP` vadd with `+j`; the rest is plain C |
| `MB_autoTarget3D` | mobyutil | VU0/MMI | Project directions onto the local ground plane and score target angles. Pin the direction for Z extraction before the elevation test. |
| `MB_randPrimPoints` | mobyutil | VU0/MMI | Weight collision primitives by volume, sample points inside the chosen primitive and transform them to world space. |
| `MB_FindVisibleContextCommand` | mobyutil | VU0/MMI | Compare horizontal distances, average matching hack positions and shorten the visibility ray by four units. |
| `FX_DrawCamFacingPoly` | effects | VU0/MMI | Build the camera-facing basis, rotate it with VU0_SIN_COS when requested and transform the four strip corners. The sqrt(2) high word uses WORDS_CONST_X before adding the low bits in C++. |
| `WPN_UpgradeModeUpdate` | weapons | VU0/MMI | Build the display camera and interpolate the saved position from the hero height. Copy the Z lane into the FPU with pextuw and mtc1. |
| `Camera_BlendCamsPolQuat` | camera | VU0 | Normalize the camera axes and rotate the offset with half-angle quaternions. Preserve W on masked writes. The sine and cosine microprogram returns through the interlocked vf15 transfer. |
| `WPN_DrawReticule` | weapons | VU0/MMI | Rotate two reticule quads around the surface normal. The local sine/cosine macros pair VU0_SIN_COS with the interlocked result transfer from vf15. |
| `WPN_MP_CalcProjectileVelocity` | weapons | VU0/MMI | Rotate the aim vector and compensate for gravity over the flight time. The projection reductions share ACC.x and return through $f4. |
| `WPN_PostFX_Showcase` | weapons | VU0/MMI | Form camera and weapon quads, tilt the view with VU0_SIN_COS and normalize their axes. In-place operations keep strip corners in the same vector registers. |
| `DrawShellEdgeFaded` | FXUtil | VU0/MMI | Transform shell normals and positions and use the view direction to fade each strip. |
| `DrawPinchDistort` | FXUtil | VU0/MMI | Rotate the distortion ring and transform its vertices for the mask and texture strips. |
| `CubicLine_Draw` | FXUtil | VU0/MMI | Build camera-facing core and glow strips from the line tangents and interpolated colors. |
| `CubicLine_Update` | FXUtil | VU0 | Ã¢Ë†Å¡2 via `long` bits + qmtc2; two 3-op `VU0_OP` quaternion-rotate groups, registers pinned |
| `sound_GetFade___dupe2` | sound | VU0 | distance: vmaxw/vsub/vmul `VU0_OP`, vadday/vmaddz/vsqrt/vwaitq `VU0_ASM`, float out via qmfc2 `"=r"` |
| `CS_DoCollision_Sphere` | chunk | VU0 | matrixÃƒâ€”vector `VU0_OP` chain via dummy `acc`, pinned registers; `CollOutputPush` = `CollOutput + 0x30` |
| `CS_AttachPivot` | chunk | VU0 | `acc` chain, `"memory"` clobber on vmulax, vmadday+vmaddaz in one statement |
| `MB_getJumpPeak` | mobyutil | MMI | two `MMI_ASM("pextuw ...")` with float outputs in GPRs |
| `GetMobyBangleStats` | mobyfunc | MMI | `MMI_OP("plzcw ...")`; non-volatile so the scheduler moves the `li`/store across it |

## Plain C (no asm needed)

These functions were listed as VU0/MMI candidates but match as ordinary C using `s128`/`vec4`.

| Function | Module | Notes |
|---|---|---|
| `NAVG_SetTargetWp` | navsysglobal | `vec4` copy (`lq`/`sq`) |
| `NAVG_WpSet` | navsysglobal | `vec4` copy through a stack temporary, node handle in the w word |
| `NAVG_NodeGetCenter` | navsysglobal | `vec4` copy |
| `NAVG_WpSetPos` | navsysglobal | `vec4` copies through a stack temporary |
| `NAVG_WpGetNode` | navsysglobal | volatile word read gives retail's `lw`+`andi` |
| `sound_SetOffset` | sound | `vec4` store |
| `lineEmitterSetAttrib` | sound | jump table; `vec4` stores |
| `SetCollDamIn` | mobyutil | `vec4` passed by value as the 5th argument |
| `MB_IsPntInPath` | mobyutil | `vec4` by value |
| `MB_SpawnInit` | mobyutil | `vec4` copies |
