#include "../game/script_objects.h"
#include <nitro/mi.h>

typedef unsigned char u8;

int func_02025f94(ScriptEffect *o) {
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
