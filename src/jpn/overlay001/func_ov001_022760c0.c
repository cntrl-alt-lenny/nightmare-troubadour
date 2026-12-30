#include "../game/ov001_shared.h"

extern int (*gGfdFreeTexVramFunc)(u32 key);
extern int (*gGfdFreePlttVram)(u32 key);

void func_ov001_022760c0(Ov001_022613a4 *texture) {
    gGfdFreeTexVramFunc(texture->unk4);
    gGfdFreePlttVram(texture->unk8);
    texture->unk4 = 0;
    texture->unk8 = 0;
}
