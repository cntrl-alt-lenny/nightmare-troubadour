extern int (*gCardPulledOutCallback)(void);
extern int data_021b3760;
extern void func_02051fbc(void);
extern void OS_HaltForever(void);

void CARDi_PulledOutCallback(int tag, void *payload, int unusedFlag) {
    unsigned int data = (unsigned int)payload;
    int terminate;

    if ((data & 0x3f) == 0x11) {
        terminate = 1;
        data_021b3760 = 1;
        if (gCardPulledOutCallback != 0) {
            terminate = gCardPulledOutCallback();
        }
        if (terminate == 0) {
            return;
        }
        func_02051fbc();
        return;
    }
    OS_HaltForever();
}
