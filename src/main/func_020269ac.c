#include "game/memory_clear.h"

typedef unsigned char u8;

typedef struct {
    const void *commands;
    int timer;
    char pad8[0x60];
} ScriptObjectState;

typedef struct {
    char pad0[0xc];
    short slot;
    u8 unkE;
    u8 flags;
} ScriptMotion;

typedef struct {
    ScriptObjectState state;
    char pad68[0x30];
    ScriptMotion motions[4];
    char padd8[0x12];
    unsigned short active : 1;
} ScriptEffect;

typedef unsigned int u32;

extern u32 data_021aab34[0x1d8];
extern int func_0202613c(ScriptEffect *o);

ScriptEffect *func_020269ac(const void *value) {
    ScriptEffect *pool = (ScriptEffect *)data_021aab34;
    ScriptEffect *slot;
    int i;

    for (i = 0; i < 8; i++) {
        if (pool[i].state.commands == 0) {
            break;
        }
    }
    if (i == 8) {
        return 0;
    }
    MI_CpuClear32(&pool[i], sizeof(*slot));
    slot = &pool[i];
    slot->state.commands = value;
    func_0202613c(slot);
    return slot;
}
