#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include "../game/ov015_shared.h"

extern void *data_ov015_0227fd78[];
extern void func_02007214(void *p);
extern void func_ov015_022777d4(void);

int func_ov015_02277284(void) {
    Ov015Work *work = &data_ov015_0227f108;
    u32 i;
    void **files = data_ov015_0227fd78;
    void *file;
    void **blocks;
    void *block;
    u32 j;

    for (i = 0; i < 11; i++) {
        file = files[i];
        if (file != 0) {
            func_02007214(file);
            NNS_FndFreeToExpHeap(data_02095644.unk2c, file);
            files[i] = 0;
        }
    }
    blocks = work->unkC9C_;
    for (j = 0; j < 0x80; j++) {
        block = blocks[j];
        if (block != 0) {
            func_02007214(block);
            NNS_FndFreeToExpHeap(data_02095644.unk2c, block);
            blocks[j] = 0;
        }
    }
    func_ov015_022777d4();
    return 1;
}
