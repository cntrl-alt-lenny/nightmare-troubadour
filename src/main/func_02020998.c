#include "game/memory_clear.h"

typedef struct {
    int id;
    char pad4[0xc];
} ScriptItem;

typedef struct {
    char pad0[0x44];
    ScriptItem items[0x100];
    char pad1044[0x2104];
} ScriptShared;

extern ScriptShared gScriptShared;

int func_02020998(void) {
    ScriptShared *shared;
    int i;

    MI_CpuClear32(shared = &gScriptShared, sizeof(gScriptShared));
    for (i = 0; i < 0x100; i++) {
        shared->items[i].id = -1;
    }
    return 1;
}
