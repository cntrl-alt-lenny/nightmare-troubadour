#include "game/main_shared.h"
#include "game/ov016_shared.h"

extern Ov016Work data_ov016_02269080;
extern Ov016Record data_ov016_02262f4c[];
extern HeapInfo data_02096f64;
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *o, int p);
extern void *func_02006d98(const char *path, int mode);

void func_ov016_0226045c(int index) {
    Ov016Work *work = &data_ov016_02269080;
    Ov016Record *record = &data_ov016_02262f4c[work->unk898];
    const char *path = record->unk40[index];

    if (work->unk8a0 != 0) {
        void *old = work->unk8a0;

        func_02007320(old);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, (int)old);
    }
    work->unk8a0 = func_02006d98(path, 4);
}
