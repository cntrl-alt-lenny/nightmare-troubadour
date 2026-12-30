#include <nnsys/fnd_heap.h>
#include "../game/object3d.h"
#include "../game/main_shared.h"

extern void func_02007244(void *block);
extern int func_0200e978(Model *object);
extern int func_0200e940(void *block);
extern int func_0200e828(ColourTracks *group);
extern int func_0200e710(MatrixTracks *block);
extern int func_0200e670(TextureTracks *block);

int func_0200eaa4(Object3d *object) {
    void *block;

    if (!object) {
        return 0;
    }
    block = object->paletteBackup;
    if (block) {
        func_02007244(block);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, block);
    }
    func_0200e978(&object->model);
    func_0200e940(object->nodeAnimation);
    func_0200e828(object->colourTracks);
    func_0200e710(object->matrixTracks);
    func_0200e670(object->textureTracks);
    return 1;
}
