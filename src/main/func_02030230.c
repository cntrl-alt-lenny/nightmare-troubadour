#include "game/sound_load.h"
void func_02030230(SoundLoadRequest *p, int a, int flags) {
    if (p == 0) {
        return;
    }
    p->unk0 = 0;
    p->unk59 = 2;
    if (p->unk18[0] == 0xffff || (flags & 0x8000)) {
        p->unk59 = 1;
    }
    p->unkc = flags;
    p->id = a;
}
