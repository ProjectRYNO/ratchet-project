/* Compiled in front of a @stackargs file and dropped again whole (tools/stack_args.py): saves every s-register with sq. */
#ifdef __cplusplus
extern "C" {
#endif
extern int stack_args_callee(int);
void stack_args_front(void)
{
    stack_args_callee(0);
    __asm__("" : : : "$16", "$17", "$18", "$19", "$20", "$21", "$22", "$23", "$30");
}
#ifdef __cplusplus
}
#endif
