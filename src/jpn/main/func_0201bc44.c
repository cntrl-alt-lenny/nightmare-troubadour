#include "../game/sprite_load.h"
#include "../game/cell_animation.h"
#include "../game/main_shared.h"

extern void *func_0201bdd4(const char *path);
extern void func_02007214(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void *func_0201bc44(void **colours, const char *path) {
    void *file = func_0201bdd4(path);

    if (file != 0) {
        if (NNS_G2dGetUnpackedPaletteData(file, colours) != 0) {
            return file;
        }
        func_02007214(file);
        NNS_FndFreeToExpHeap(data_02095644.unk2c, file);
    }
    return 0;
}
