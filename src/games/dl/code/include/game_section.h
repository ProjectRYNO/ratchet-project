#ifndef GAME_SECTION_H
#define GAME_SECTION_H

/*
 * Game objects built with SN ProDG GCC 2.95.3 v1.36 (DOCS/libraries/GAME.md). Each function has its
 * own section so the linker can place it in its registered retail slot. Include after common.h.
 * Retained assembly is collected by tools/game_asm_parts.py and assembled separately, because
 * SN's Ps2EeAs cannot parse macro.inc.
 */
#define GAME_SECTION(name) __attribute__((section(".game_" #name)))

/*
 * Data retail defines in the same source file, which its code reaches through $gp. Declare it as
 * `int name __asm__("name") GAME_GP_DATA = 0;`. The value is unused: tools/game_fix_symtab.py turns
 * the definition back into a reference, so the real bytes stay in the retained data segment.
 */
#define GAME_GP_DATA __attribute__((section(".sdata")))

/*
 * Saves every callee-saved GPR the function uses with sq/lq instead of sd/ld. Retail's SN build did
 * this for every function that reads arguments from the stack; the v1.36 compiler only does it for
 * registers that hold a 128-bit value. Put it on the declaration: `void f(...) __asm__("f") GAME_SAVE_GPR128;`.
 * (The first register_precision entry is ignored when there are several, so $16 is listed twice.)
 *
 * The compiler sizes the frame during reload from the save modes left by the previously compiled
 * function, and fixes them only in the prologue. A function with stack arguments therefore reads
 * them at the wrong offset unless the function compiled just before it also has GAME_SAVE_GPR128
 * and makes a call. Leaf functions that save nothing, and INCLUDE_ASM functions, don't count. On a
 * function that saves no callee-saved GPRs the macro changes nothing, so it can be put on such a
 * function to prepare the next one. See DOCS/libraries/GAME_VU0.md.
 */
#define GAME_SAVE_GPR128 __attribute__((register_precision($16, 128), register_precision($16, 128), \
	register_precision($17, 128), register_precision($18, 128), register_precision($19, 128), \
	register_precision($20, 128), register_precision($21, 128), register_precision($22, 128), \
	register_precision($23, 128), register_precision($30, 128)))

/*
 * A GAME_SAVE_GPR128 function that only prepares the next one's frame, for when no real function can
 * come before it. Write GAME_SAVE_GPR128_PRIMER(name); right before the function. Its section is
 * never placed, so the linker discards it; the call makes the compiler run its save-mode analysis.
 */
#define GAME_SAVE_GPR128_PRIMER(NAME) \
	void NAME() __asm__(#NAME) __attribute__((section(".discard_primer_" #NAME))) GAME_SAVE_GPR128; \
	void NAME() { NAME(); }

#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME)
/*
 * Retail bytes that are not a function (DECISIONS.md D21), written inline in their own slot section.
 */
#undef JUNK_ASM
#define JUNK_ASM(NAME, BODY) \
	__asm__(".section .game_" #NAME ",\"ax\",@progbits\n.set noreorder\n.set noat\n" BODY ".set at\n.set reorder\n.text")

/*
 * End of a hand-written function body that returns by itself (DECISIONS.md D22): moves the jr $31 / nop
 * the compiler appends into a section the linker discards (sound_loop_compat.py repairs the debug records).
 */
#define GAME_ASM_TAIL(NAME) "\t.section .discard_game_" #NAME ",\"ax\",@progbits"

#endif /* GAME_SECTION_H */
