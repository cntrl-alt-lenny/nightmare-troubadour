#include "game/sprite_list.h"
#include "game/main_shared.h"


extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_020062a8(int engine) {
    SpriteQueue *queue;

    switch (engine) {
    case 1:
        queue = data_02093e24;
        break;
    case 2:
        queue = data_02093e28;
        break;
    default:
        queue = 0;
        break;
    }
    func_02007320(queue);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, queue);
}
