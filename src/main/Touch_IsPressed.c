typedef unsigned char u8;
typedef unsigned int u32;

typedef struct TouchState {
    u8 pad0[0x24];
    u32 held : 1;
    u32 pressed : 1;
    u32 released : 1;
} TouchState;

extern TouchState gTouchState;

u32 Touch_IsPressed(void) {
    return gTouchState.pressed;
}
