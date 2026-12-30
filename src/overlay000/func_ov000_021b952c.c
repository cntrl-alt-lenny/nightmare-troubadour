#include "game/library_objects.h"
#include "game/main_shared.h"
#include "game/ov000_object.h"

extern HeapInfo data_02096f64;
extern int func_ov000_021b9640(G3dTex **p);
extern int func_ov000_021b9630(G3dTex **p);
extern int func_ov000_021b9620(G3dTex **p);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);

int func_ov000_021b952c(Ov000Texture *arg0)
{
    if (arg0->unk4 != 0 && (func_ov000_021b9640(&arg0->unk0) != 0 || func_ov000_021b9630(&arg0->unk0) != 0)) {
        void *old = arg0->unk4;
        func_02007320(old);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)old);
        arg0->unk4 = 0;
    }
    if (arg0->unk8 != 0 && func_ov000_021b9620(&arg0->unk0) != 0) {
        void *old = arg0->unk8;
        func_02007320(old);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)old);
        arg0->unk8 = 0;
    }
    return 1;
}
