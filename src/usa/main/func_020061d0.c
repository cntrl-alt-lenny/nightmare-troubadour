#include "../game/sprite_list.h"
#include "../game/main_shared.h"


extern void func_02007244(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_020061d0(int engine) {
    SpriteQueue *queue;

    switch (engine) {
    case 1:
        queue = data_02092564;
        break;
    case 2:
        queue = data_02092568;
        break;
    default:
        queue = 0;
        break;
    }
    func_02007244(queue);
    NNS_FndFreeToExpHeap(data_020956a4.unk2c, queue);
}
