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

int func_0202613c(ScriptEffect *o) {
    ScriptObjectState saved;
    int i;
    u8 *fp;

    saved = o->state;
    MI_CpuClear32(o, sizeof(*o));
    o->state = saved;
    o->active = 1;
    fp = &o->motions[0].flags;
    for (i = 0; i < 4; i++) {
        o->motions[i].slot = -1;
        *fp &= ~1;
        fp += sizeof(ScriptMotion);
    }
    return 1;
}
