typedef unsigned char u8;
typedef unsigned int u32;

typedef void (*SceneStep)(void);

typedef struct MemoryState {
    u8 pad0[0x10];
    u32 unk10_0 : 1;
    u32 pending : 1;
    SceneStep start;
} MemoryState;

extern MemoryState gMemoryState;

extern void func_02005ffc(SceneStep scene);
extern void func_02007110(void);

void func_02006c24(void) {
    MemoryState *state = &gMemoryState;

    if (!state->pending) {
        return;
    }
    func_02007110();
    if (state->start != 0) {
        func_02005ffc(state->start);
    }
    state->pending = 0;
    state->start = 0;
}
