/*
 * STACK_ARGS: for a function that takes arguments on the stack (more than eight integer or eight float ones, read or
 * not). On the disc every such function saves all its s-registers with sq, whatever they hold (107 functions, and no
 * other SN function does it). SN's v1.36, the closest release known, saves them with sd; its own attribute
 * register_precision gives the width. The list is the same for every function: registers that a function does not use
 * are not saved. The first name stands twice because the compiler drops the first attribute of a list.
 *
 *     s32 func_XXXXXXXX(...) STACK_ARGS;
 *
 * goes with the file marker @stackargs (tools/stack_args.py says why; docs/build/toolchain.md).
 * FAKEMATCH: the attribute stands in for what the game's own compiler release did by itself.
 */
#ifndef STACK_ARGS_H
#define STACK_ARGS_H

#define STACK_ARGS                              \
    __attribute__((register_precision(s0, 128))) \
    __attribute__((register_precision(s0, 128))) \
    __attribute__((register_precision(s1, 128))) \
    __attribute__((register_precision(s2, 128))) \
    __attribute__((register_precision(s3, 128))) \
    __attribute__((register_precision(s4, 128))) \
    __attribute__((register_precision(s5, 128))) \
    __attribute__((register_precision(s6, 128))) \
    __attribute__((register_precision(s7, 128))) \
    __attribute__((register_precision(fp, 128)))

#endif
