#ifndef MEDIUS_ASM_H
#define MEDIUS_ASM_H

/*
 * Hand-written Medius functions (DECISIONS.md D22) are section functions whose body is the retail
 * instructions in inline asm, ending with MEDIUS_ASM_TAIL(name). It closes the function where its
 * code ends, so the symbol keeps its retail size, and moves the return the compiler appends into a
 * section the linker discards, under a local entry that the compiler's own .end closes.
 */
#define MEDIUS_ASM_TAIL(NAME) "\t.end " #NAME "\n\t.section .discard_medius_" #NAME ",\"ax\",@progbits\n" \
    "\t.ent .Ldiscard_" #NAME "\n.Ldiscard_" #NAME ":\n"

#endif /* MEDIUS_ASM_H */
