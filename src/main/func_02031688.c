typedef struct {
    int isReady;
} ReadyState;

int func_02031688(ReadyState *state) {
    return state->isReady != 0;
}
