extern int (*data_021b632c)(void);
extern void CTRDG_TerminateForPulledOut(void);
extern void OS_HaltForever(void);

void func_02055400(int tag, void *payload, int error) {
    unsigned int data = (unsigned int)payload;
    int terminate;

    if ((data & 0x3f) == 0x11) {
        terminate = 0;
        if (data_021b632c != 0) {
            terminate = data_021b632c();
        }
        if (terminate == 0) {
            return;
        }
        CTRDG_TerminateForPulledOut();
        return;
    }
    OS_HaltForever();
}
