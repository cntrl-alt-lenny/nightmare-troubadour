#include "../game/memory.h"

typedef struct OverlayId {
    u32 id;
    int pad4;
} OverlayId;

extern OverlayId data_02067038[];

extern int FS_UnloadOverlay(int target, int id);
extern int func_020070ec(int index);
extern void DC_StoreAll(void);

void func_02007004(void) {
    MemoryState *state = &data_02093644;
    int loaded = state->unk08;
    int loaded2 = state->unk0c;
    int first = state->unk00;
    int second = state->unk04;
    int failed;

    if (state->loaded) {
        FS_UnloadOverlay(0, loaded);
        if (loaded2 != -1) {
            FS_UnloadOverlay(0, loaded2);
        }
        state->loaded = 0;
    }
    failed = func_020070ec(first) == 0;
    if (second != -1) {
        failed |= func_020070ec(second) == 0;
    }
    DC_StoreAll();
    if (failed) {
        return;
    }
    state->loaded = 1;
    state->unk08 = data_02067038[first].id;
    if (second != -1) {
        state->unk0c = data_02067038[second].id;
    } else {
        state->unk0c = -1;
    }
}
