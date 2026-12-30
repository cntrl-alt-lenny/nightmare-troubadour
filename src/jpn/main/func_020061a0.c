#include "../game/sprite_list.h"
#include "../game/main_shared.h"


extern void func_02007214(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_020061a0(int engine) {
    SpriteQueue *queue;

    switch (engine) {
    case 1:
        queue = data_02092504;
        break;
    case 2:
        queue = data_02092508;
        break;
    default:
        queue = 0;
        break;
    }
    func_02007214(queue);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, queue);
}
