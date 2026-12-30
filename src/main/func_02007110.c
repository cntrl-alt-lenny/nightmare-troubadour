typedef unsigned int u32;

typedef struct OverlayId {
    u32 id;
    int pad4;
} OverlayId;

typedef struct MemoryState {
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    u32 unk10 : 1;
    u32 unk10_1 : 31;
} MemoryState;

extern MemoryState data_02094f64;
extern OverlayId data_02067cb8[];

extern int FS_UnloadOverlay(int target, int id);
extern int func_020071f8(int index);
extern void DC_StoreAll(void);

void func_02007110(void) {
    MemoryState *state = &data_02094f64;
    int loaded = state->unk8;
    int loaded2 = state->unkc;
    int first = state->unk0;
    int second = state->unk4;
    int failed;

    if (state->unk10) {
        FS_UnloadOverlay(0, loaded);
        if (loaded2 != -1) {
            FS_UnloadOverlay(0, loaded2);
        }
        state->unk10 = 0;
    }
    failed = func_020071f8(first) == 0;
    if (second != -1) {
        failed |= func_020071f8(second) == 0;
    }
    DC_StoreAll();
    if (failed) {
        return;
    }
    state->unk10 = 1;
    state->unk8 = data_02067cb8[first].id;
    if (second != -1) {
        state->unkc = data_02067cb8[second].id;
    } else {
        state->unkc = -1;
    }
}
