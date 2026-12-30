extern int func_02049ee0(void);
extern void OS_Halt(void);

/* Never returns. */
void func_020482e0(void) {
    func_02049ee0();
    for (;;) {
        OS_Halt();
    }
}
