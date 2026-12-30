typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TouchState {
    u8 pad0[0x20];
    u32 unk20;
    u32 held : 1;
    u32 pressed : 1;
    u32 released : 1;
} TouchState;

extern TouchState gTouchState;

extern int func_020064e8(u32 bits);

int func_02006498(void) {
    if (gTouchState.pressed) {
        if (func_020064e8(gTouchState.unk20 & 0x3fffffff) >= 2) {
            return 1;
        }
    }
    return 0;
}
