typedef unsigned int u32;

typedef void (*Callback)(void);

typedef struct SharedState {
    Callback scene;
    Callback vblank;
    Callback unk8;
    Callback unkc;
    int unk10;
    u32 unk14;
    char pad18[0xc];
    int unk24;
} SharedState;

typedef struct Dtcm {
    char pad0[0x3ff8];
    u32 unk3ff8;
} Dtcm;

extern SharedState gSharedState;
extern signed char gDtcmStart[];
extern void *data_02093e58;

extern void OS_WakeupThreadDirect(void *thread);

void func_02006a34(void) {
    gSharedState.unk14 |= 1;
    gSharedState.unk24++;
    ((Dtcm *)gDtcmStart)->unk3ff8 |= 1;
    if (gSharedState.unkc != 0) {
        gSharedState.unkc();
    }
    if (gSharedState.unk8 != 0) {
        gSharedState.unk8();
    }
    if (gSharedState.vblank != 0) {
        gSharedState.vblank();
    }
    OS_WakeupThreadDirect(data_02093e58);
}
