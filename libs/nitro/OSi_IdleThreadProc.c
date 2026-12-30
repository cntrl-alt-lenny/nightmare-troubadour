extern int OS_EnableInterrupts(void); /* switches interrupts on, returns the state from before */
extern void OS_Halt(void);

/* The thread that runs when no other can: it sleeps until the next interrupt, for ever. */
void OSi_IdleThreadProc(void) {
    OS_EnableInterrupts();
    for (;;) {
        OS_Halt();
    }
}
