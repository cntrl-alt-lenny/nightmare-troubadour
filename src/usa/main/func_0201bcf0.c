#include "../game/sprite_load.h"
#include "../game/cell_animation.h"
#include "../game/main_shared.h"

extern void *func_0201be1c(const char *path);
extern void func_02007244(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void *func_0201bcf0(void **picture, const char *path) {
    void *file = func_0201be1c(path);

    if (file != 0) {
        if (G2d_UnpackPictureBlock(file, picture) != 0) {
            return file;
        }
        func_02007244(file);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, file);
    }
    return 0;
}
