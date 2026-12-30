#include <nnsys/fnd_heap.h>
#include "../game/library_objects.h"
#include "../game/main_shared.h"
#include "../game/ov000_object.h"

extern int func_ov000_021b7594(G3dTex **p);
extern int func_ov000_021b7584(G3dTex **p);
extern int func_ov000_021b7574(G3dTex **p);
extern void func_02007244(void *p);

int func_ov000_021b7480(void *context) {
    Ov000Texture *arg0 = context;
    if (arg0->unk4 != 0 && (func_ov000_021b7594(&arg0->unk0) != 0 || func_ov000_021b7584(&arg0->unk0) != 0)) {
        void *old = arg0->unk4;
        func_02007244(old);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, old);
        arg0->unk4 = 0;
    }
    if (arg0->unk8 != 0 && func_ov000_021b7574(&arg0->unk0) != 0) {
        void *old = arg0->unk8;
        func_02007244(old);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, old);
        arg0->unk8 = 0;
    }
    return 1;
}
