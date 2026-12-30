#include <nnsys/fnd_heap.h>
#include "game/object3d.h"
#include "game/main_shared.h"

extern void func_02007320(void *block);
extern int func_0200eb2c(Model *object);
extern int func_0200eaf4(void *block);
extern int func_0200e9dc(ColourTracks *group);
extern int func_0200e8c4(MatrixTracks *block);
extern int func_0200e824(TextureTracks *block);

int func_0200ec58(Object3d *object) {
    void *block;

    if (!object) {
        return 0;
    }
    block = object->paletteBackup;
    if (block) {
        func_02007320(block);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
    }
    func_0200eb2c(&object->model);
    func_0200eaf4(object->nodeAnimation);
    func_0200e9dc(object->colourTracks);
    func_0200e8c4(object->matrixTracks);
    func_0200e824(object->textureTracks);
    return 1;
}
