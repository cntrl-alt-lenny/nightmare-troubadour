#include "game/memory_clear.h"

typedef struct {
    const void *unk0;
    char pad4[0xcc];
} ScriptBackground;

extern ScriptBackground data_0219beb4[8];

ScriptBackground *func_02024bb0(const void *value) {
    ScriptBackground *pool = data_0219beb4;
    ScriptBackground *slot;
    int i;

    for (i = 0; i < 8; i++) {
        if (pool[i].unk0 == 0) {
            break;
        }
    }
    if (i == 8) {
        return 0;
    }
    slot = &pool[i];
    MI_CpuClear32(slot, sizeof(ScriptBackground));
    pool[i].unk0 = value;
    return slot;
}
