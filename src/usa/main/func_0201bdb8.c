#include "../game/sprite_load.h"
#include <nnsys/fnd_heap.h>
#include "../game/cell_animation.h"
#include "../game/main_shared.h"

extern void *func_0201be1c(const char *path);
extern void func_02007244(void *block);

void *func_0201bdb8(G2dCellBank **bank, const char *path) {
    void *file = func_0201be1c(path);

    if (file != 0) {
        if (NNS_G2dGetUnpackedCellBank(file, bank) != 0) {
            return file;
        }
        func_02007244(file);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, file);
    }
    return 0;
}
