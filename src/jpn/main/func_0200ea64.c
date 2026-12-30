#include <nnsys/fnd_heap.h>
#include "../game/object3d.h"
#include "../game/main_shared.h"

extern void func_02007214(void *block);
extern int func_0200e938(Model *object);
extern int func_0200e900(void *block);
extern int func_0200e7e8(ColourTracks *group);
extern int func_0200e6d0(MatrixTracks *block);
extern int func_0200e630(TextureTracks *block);

int func_0200ea64(Object3d *object) {
    void *block;

    if (!object) {
        return 0;
    }
    block = object->paletteBackup;
    if (block) {
        func_02007214(block);
        NNS_FndFreeToExpHeap(data_02095644.unk2c, block);
    }
    func_0200e938(&object->model);
    func_0200e900(object->nodeAnimation);
    func_0200e7e8(object->colourTracks);
    func_0200e6d0(object->matrixTracks);
    func_0200e630(object->textureTracks);
    return 1;
}
