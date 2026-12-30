typedef unsigned int u32;

typedef void (*SceneStep)(void);

typedef struct MemoryState {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    u32 unk10_0 : 1;
    u32 pending : 1;
    SceneStep start;
} MemoryState;

extern MemoryState data_02094f64;

void func_02006c74(int overlay, int secondOverlay, SceneStep start) {
    MemoryState *state = &data_02094f64;

    state->unk0 = overlay;
    state->unk4 = secondOverlay;
    state->pending = 1;
    state->start = start;
}
