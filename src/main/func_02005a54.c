typedef unsigned char u8;

typedef struct TextState {
    u8 pad0[0x1c];
    u8 delay;
} TextState;

void func_02005a54(TextState *text, int delay) {
    text->delay = delay;
}
