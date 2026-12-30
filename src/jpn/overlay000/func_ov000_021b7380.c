#include <nnsys/fnd_heap.h>
#include "../game/library_objects.h"
#include "../game/main_shared.h"
#include "../game/ov000_object.h"

extern int func_ov000_021b7494(G3dTex **p);
extern int func_ov000_021b7484(G3dTex **p);
extern int func_ov000_021b7474(G3dTex **p);
extern void func_02007214(void *p);

int func_ov000_021b7380(void *context) {
    Ov000Texture *arg0 = context;
    if (arg0->unk4 != 0 && (func_ov000_021b7494(&arg0->unk0) != 0 || func_ov000_021b7484(&arg0->unk0) != 0)) {
        void *old = arg0->unk4;
        func_02007214(old);
        NNS_FndFreeToExpHeap(data_02095644.unk2c, old);
        arg0->unk4 = 0;
    }
    if (arg0->unk8 != 0 && func_ov000_021b7474(&arg0->unk0) != 0) {
        void *old = arg0->unk8;
        func_02007214(old);
        NNS_FndFreeToExpHeap(data_02095644.unk2c, old);
        arg0->unk8 = 0;
    }
    return 1;
}
