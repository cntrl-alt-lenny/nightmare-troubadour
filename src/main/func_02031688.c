/* This tests the first word. SoundStreamPlayer.isReady is a byte at 0xc1. */
typedef struct {
    int isReady;
} ReadyState;

int func_02031688(ReadyState *state) {
    return state->isReady != 0;
}
