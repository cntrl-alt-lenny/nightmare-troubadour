#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include "../game/ov016_shared.h"

extern void func_02007214(void *p);
extern void *func_02006c8c(const char *path, int mode);

void func_ov016_0227529c(int index) {
    Ov016Work *work = &data_ov016_0227dec0;
    Ov016Record *record = &data_ov016_02277d70[work->unk898];
    const char *path = record->unk40[index];

    if (work->unk8a0 != 0) {
        void *old = work->unk8a0;

        func_02007214(old);
        NNS_FndFreeToExpHeap(data_02095644.unk2c, old);
    }
    work->unk8a0 = func_02006c8c(path, 4);
}
