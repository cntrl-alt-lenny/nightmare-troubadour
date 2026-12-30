extern int (*gCardPulledOutCallback)(void);
extern int data_021b5800;
extern void func_02052c48(void);
extern void OS_HaltForever(void);

void CARDi_PulledOutCallback(int tag, void *payload, int unusedFlag) {
    unsigned int data = (unsigned int)payload;
    int terminate;

    if ((data & 0x3f) == 0x11) {
        terminate = 1;
        data_021b5800 = 1;
        if (gCardPulledOutCallback != 0) {
            terminate = gCardPulledOutCallback();
        }
        if (terminate == 0) {
            return;
        }
        func_02052c48();
        return;
    }
    OS_HaltForever();
}
